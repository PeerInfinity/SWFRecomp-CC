// Device text drawn the way Flash Player 32 on Linux draws it: FreeType's
// default hinted, antialiased bitmap of each glyph (FT_LOAD_DEFAULT,
// FT_RENDER_MODE_NORMAL), placed with its pen on a whole device pixel, at every
// stage quality. FP32's captures of visual/fonts/device-font (Tinos, 30 px) and
// from_shumway/flash_text_TextField (Liberation Sans, 12 px) hold these bitmaps
// byte for byte.
//
// Graded builds only: verify_output.py adds this file, and links libfreetype, for
// a test whose test.toml says `device_font_renderer = "freetype"`. Everywhere else
// its functions are absent (weak references in rendering/device_freetype.h).
//
// SWF_DEVICE_FT_FONTS lists the faces of the test's [fonts.*] tables, one a line:
// family TAB bold TAB italic TAB path.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include <ft2build.h>
#include FT_FREETYPE_H

#include <common.h>
#include <rendering/device_freetype.h>

typedef struct { char family[128]; int bold, italic; FT_Face face; } DeviceFtFace;
static FT_Library ft_lib;
static DeviceFtFace ft_faces[32];
static int ft_face_n = -1;

static void ft_load_list(void)
{
	ft_face_n = 0;
	const char* s = getenv("SWF_DEVICE_FT_FONTS");
	if (s == NULL || FT_Init_FreeType(&ft_lib) != 0) return;
	while (*s != 0 && ft_face_n < 32)
	{
		const char* end = strchr(s, '\n');
		const size_t n = end != NULL ? (size_t) (end - s) : strlen(s);
		char line[4096];
		DeviceFtFace* f = &ft_faces[ft_face_n];
		int at = 0;
		if (n < sizeof(line))
		{
			memcpy(line, s, n);
			line[n] = 0;
			if (sscanf(line, "%127[^\t]\t%d\t%d\t%n", f->family, &f->bold, &f->italic, &at) == 3 && at > 0
			    && FT_New_Face(ft_lib, line + at, 0, &f->face) == 0)
				ft_face_n++;
		}
		s = end != NULL ? end + 1 : s + n;
	}
}

static FT_Face ft_find(const char* family, int bold, int italic)
{
	if (ft_face_n < 0) ft_load_list();
	for (int i = 0; i < ft_face_n; i++)
		if (family != NULL && strcasecmp(ft_faces[i].family, family) == 0
		    && ft_faces[i].bold == bold && ft_faces[i].italic == italic)
			return ft_faces[i].face;
	return NULL;
}

int device_ft_has_face(const char* family, int bold, int italic)
{
	return ft_find(family, bold, italic) != NULL;
}

static int ft_size(FT_Face face, float px)
{
	return FT_Set_Char_Size(face, (FT_F26Dot6) (px * 64.0f + 0.5f), 0, 0, 0) == 0;
}

int device_ft_advance(const char* family, int bold, int italic, uint32_t code, float size_px)
{
	FT_Face face = ft_find(family, bold, italic);
	if (face == NULL || !ft_size(face, size_px)) return -1;
	const FT_UInt gi = FT_Get_Char_Index(face, code);
	if (gi == 0 || FT_Load_Glyph(face, gi, FT_LOAD_DEFAULT | FT_LOAD_NO_BITMAP) != 0) return -1;
	return (int) ((face->glyph->advance.x + 32) >> 6);
}

#ifndef NO_GRAPHICS
#include <rendering/renderer.h>
extern RenderContext* context;

// The run list of one colour: runs of equal coverage.
static float* run_xywh;
static u16* run_level;
static u32 run_n, run_cap;

static int run_push(float x, float y, float w, float h, int level)
{
	if (run_n == run_cap)
	{
		const u32 cap = run_cap != 0 ? run_cap * 2 : 4096;
		float* a = (float*) realloc(run_xywh, (size_t) cap * 4 * sizeof(float));
		if (a == NULL) return 0;
		run_xywh = a;
		u16* b = (u16*) realloc(run_level, (size_t) cap * sizeof(u16));
		if (b == NULL) return 0;
		run_level = b;
		run_cap = cap;
	}
	float* r = &run_xywh[4 * (size_t) run_n];
	r[0] = x; r[1] = y; r[2] = w; r[3] = h;
	run_level[run_n++] = (u16) level;
	return 1;
}

static void run_flush(uint32_t rgb, uint32_t cxid)
{
	// One palette entry for each level in use: a frame has room for 4,096.
	static float pal[256][4];
	u16 slot[256];
	u32 n_pal = 0;
	memset(slot, 0xFF, sizeof(slot));
	for (u32 i = 0; i < run_n; i++)
	{
		const u16 a = run_level[i];
		if (slot[a] == 0xFFFF)
		{
			pal[n_pal][0] = (float) ((rgb >> 16) & 0xFF) / 255.0f;
			pal[n_pal][1] = (float) ((rgb >> 8) & 0xFF) / 255.0f;
			pal[n_pal][2] = (float) (rgb & 0xFF) / 255.0f;
			pal[n_pal][3] = (float) a / 255.0f;
			slot[a] = (u16) n_pal++;
		}
		run_level[i] = slot[a];
	}
	if (run_n > 0) (void) renderer_draw_cov_runs(context, run_xywh, run_level, run_n, &pal[0][0], n_pal, 0, cxid);
	run_n = 0;
}

void device_ft_draw(const DeviceFtGlyph* g, uint32_t n, float stage_scale, uint32_t cxid)
{
	const float q = 20.0f / stage_scale;   // one device px, in stage twips
	run_n = 0;
	for (uint32_t i = 0; i < n; i++)
	{
		FT_Face face = ft_find(g[i].family, g[i].bold, g[i].italic);
		if (face == NULL) continue;
		if (i > 0 && g[i].rgb != g[i - 1].rgb) run_flush(g[i - 1].rgb, cxid);
		if (!ft_size(face, g[i].size_px)) continue;
		const FT_UInt gi = FT_Get_Char_Index(face, g[i].code);
		if (gi == 0 || FT_Load_Glyph(face, gi, FT_LOAD_DEFAULT | FT_LOAD_NO_BITMAP | FT_LOAD_RENDER) != 0) continue;
		const FT_GlyphSlot s = face->glyph;
		if (s->bitmap.pixel_mode != FT_PIXEL_MODE_GRAY) continue;
		for (unsigned r = 0; r < s->bitmap.rows; r++)
		{
			const unsigned char* row = s->bitmap.buffer + (long) r * s->bitmap.pitch;
			for (unsigned c = 0; c < s->bitmap.width; )
			{
				unsigned e = c + 1;
				while (e < s->bitmap.width && row[e] == row[c]) e++;
				if (row[c] != 0)
					run_push((float) (g[i].x + s->bitmap_left + (int) c) * q,
					         (float) (g[i].y - s->bitmap_top + (int) r) * q,
					         (float) (e - c) * q, q, row[c]);
				c = e;
			}
		}
	}
	if (n > 0) run_flush(g[n - 1].rgb, cxid);
}
#endif
