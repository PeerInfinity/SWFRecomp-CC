// AVM2 CPU shape rasterizer (T5) — see avm2_cpu_raster.h.
//
// Ported by COPY (never call) from action.c's rasterizeMovieClipToBitmap:
//   - INVERT_2D_AFFINE  (action.c:13314) — verbatim
//   - RASTER_TRI edge-coverage math (action.c:13354) — verbatim (pixel centres
//     at +0.5, sign-normalised barycentric, inside test w0,w1,w2 >= 0)
// The SOLID path reuses that coverage directly. The GRADIENT path reuses the
// coverage + barycentric-weight structure but replaces action.c's Drawing-API
// gradient math (raw +/-16384 twips space) with the shape_data convention the
// WGSL shader uses: the forward gradient matrix (uninv_mat_data) already bakes
// the [0,1] UV normalisation, so inverting its 2D affine and applying it to the
// shape-local vertex gives inv_pos.xy in [0,1] — exactly render_webgpu.c's
// vs_main. Ramp sampling, spread, and the focal formula mirror fs_main /
// sample_gradient (t*256-0.5 sampler phase). Timeline-shape ramps are stored
// sRGB-encoded (swf.cpp linearRgbLerp bakes linear->sRGB back), and the
// per-shape style never sets the is_linear_rgb bit, so NO linear->sRGB pass is
// applied here — matching the shader for timeline shapes.
//
// STORE PARITY (the tranche's central risk): final pixels are premultiplied via
// the SAME forward premul avm2_bitmap.c::premul() uses ((ch*a+127)/255), then
// source-over-blended, so BitmapData.getPixel (which un-premultiplies with
// Flash's brute-forced table) round-trips exactly. We do NOT use action.c's
// premultiplyAlpha.

#include <morph_lerp.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>
#include <math.h>
#include <stdlib.h>

#include "avm2/avm2_cpu_raster.h"
#include "../../include/gradient_ramp.h"
#include "../../include/stroke_snap.h"
#include <rendering/font_ramps.h>
#include <rendering/text_clip.h>
#ifdef SWF_AVM2
#include <avm2/avm2_abc.h>
#include <zlib.h>
#endif

// Resident recompiler geometry tables, defined in the generated draws.c and
// linked into every build (both graphics and no-graphics — see verify_output.py
// DRAWS_ARRAY_NAMES). Read directly: NO_GRAPHICS builds have no render
// `context`, and the GPU dispatch reads the very same rows.
// Declared through libswf/generated_data.h so the in-browser graphics HOST
// (-DDYNAMIC_HOST, no generated code linked) sees them as pointers.
#include <libswf/generated_data.h>
GEN_EXTERN_SHAPE_DATA;            // {x_bits(float), y_bits(float), style_packed, style_index}
GEN_EXTERN_COLOR_DATA;            // {r,g,b,a} straight, 0..1
GEN_EXTERN_UNINV_MAT_DATA;        // 16 floats/gradient: forward UV[0,1]->twips (2D affine in 4x4)
GEN_EXTERN_GRADIENT_DATA;         // 256 rows/gradient: {r,g,b,a} u8, sRGB-encoded
// T6 (DefineMorphShape): END vertices paired 1:1 with the shape_data START
// range, and END solid-fill colours indexed by the high 16 bits of style_index.
GEN_EXTERN_MORPH_END_SHAPE_DATA;  // {x,y} twips, END positions
GEN_EXTERN_MORPH_END_COLOR_DATA;  // {r,g,b,a} straight 0..1, END colours

// …and the COMBINED tables those symbols become once a loaded child movie
// contributes geometry (ng_shared.c ng_buildMovieRenderTables). The generated
// symbol then names only the ROOT's PREFIX of the table, while the vertex
// offsets and style ids reaching this file are COMBINED-table indices
// (avm2_display.c resolve_shape_geom / ng_rebase_style_word) — so reading the
// symbol directly would be an out-of-bounds read, not merely a wrong one.
// Each accessor returns NULL when nothing was combined, in which case the
// generated symbol IS the whole table and every read is exactly what it was.
extern const uint32_t (*ng_combinedShapeData(void))[4];
extern const float (*ng_combinedColorData(void))[4];
extern const float (*ng_combinedMorphEndShapeData(void))[2];
extern const float (*ng_combinedMorphEndColorData(void))[4];
extern const uint8_t (*ng_combinedGradientData(void))[4];
extern const float* ng_combinedUninvMatData(void);

static inline const uint32_t (*cpu_shape_table(void))[4]
{
	const uint32_t (*t)[4] = ng_combinedShapeData();
	return t != NULL ? t : (const uint32_t (*)[4]) shape_data;
}
static inline const float (*cpu_color_table(void))[4]
{
	const float (*t)[4] = ng_combinedColorData();
	return t != NULL ? t : (const float (*)[4]) color_data;
}
static inline const float (*cpu_morph_end_shape_table(void))[2]
{
	const float (*t)[2] = ng_combinedMorphEndShapeData();
	return t != NULL ? t : (const float (*)[2]) morph_end_shape_data;
}
static inline const float (*cpu_morph_end_color_table(void))[4]
{
	const float (*t)[4] = ng_combinedMorphEndColorData();
	return t != NULL ? t : (const float (*)[4]) morph_end_color_data;
}
static inline const uint8_t (*cpu_gradient_table(void))[4]
{
	const uint8_t (*t)[4] = ng_combinedGradientData();
	return t != NULL ? t : (const uint8_t (*)[4]) gradient_data;
}
static inline const float* cpu_uninv_mat_table(void)
{
	const float* t = ng_combinedUninvMatData();
	return t != NULL ? t : (const float*) uninv_mat_data;
}

// ---------------------------------------------------------------------------
// Store helpers — must match avm2_bitmap.c premul()/blend_over() exactly.
// ---------------------------------------------------------------------------

// Flash forward premultiply with the TRUE source alpha (avm2_bitmap.c premul()
// with transparency=1). Its inverse is the FLASH_PREMUL_FACTOR table getPixel
// uses, so an opaque pixel round-trips identically.
static inline uint32_t cpu_premul(uint32_t c)
{
	uint32_t a = (c >> 24) & 0xFF;
	uint32_t r = (((c >> 16) & 0xFF) * a + 127) / 255;
	uint32_t g = (((c >>  8) & 0xFF) * a + 127) / 255;
	uint32_t b = (( c        & 0xFF) * a + 127) / 255;
	return (a << 24) | (r << 16) | (g << 8) | b;
}

// AVM1's draw(): a solid colour is cut like a ramp entry (Flash Player 32,
// regression/avm1_draw_blend_modes).
static int g_cpu_avm1 = 0;   // avm2_cpu_raster_set_avm1
static inline uint32_t cpu_premul_solid(uint32_t c)
{
	if (!g_cpu_avm1) return cpu_premul(c);
	const uint32_t a = c >> 24, k = a + 1;
	return a << 24 | ((c >> 16 & 0xFF) * k >> 8) << 16 | ((c >> 8 & 0xFF) * k >> 8) << 8 | (c & 0xFF) * k >> 8;
}

// A gradient's ramp entry is premultiplied as floor(c * (a + 1) / 256) (Flash
// Player 32, regression/avm2_draw_translucent_gradient).
static inline uint32_t cpu_premul_ramp(uint32_t c)
{
	const uint32_t a = c >> 24;
	return (a << 24) | ((((c >> 16) & 0xFF) * (a + 1) >> 8) << 16)
	     | ((((c >> 8) & 0xFF) * (a + 1) >> 8) << 8) | ((c & 0xFF) * (a + 1) >> 8);
}

// Premultiplied source-over (avm2_bitmap.c blend_over): src on top of dest.
static inline uint32_t cpu_blend_over(uint32_t dest, uint32_t src)
{
	uint32_t sa = (src >> 24) & 0xFF, inv = 255 - sa;
	uint32_t r = ((src >> 16) & 0xFF) + (((dest >> 16) & 0xFF) * inv) / 255;
	uint32_t g = ((src >>  8) & 0xFF) + (((dest >>  8) & 0xFF) * inv) / 255;
	uint32_t b = (( src        & 0xFF)) + ((( dest        & 0xFF)) * inv) / 255;
	uint32_t a = sa + (((dest >> 24) & 0xFF) * inv) / 255;
	if (r > 255) r = 255;
	if (g > 255) g = 255;
	if (b > 255) b = 255;
	if (a > 255) a = 255;
	return (a << 24) | (r << 16) | (g << 8) | b;
}

// The same for the paint of a vector draw(), in Flash's integers:
// src + floor(dest * (256 - a) / 256), not the / 255 of the BitmapData copies.
// 0x80422424 over (160, 145, 145) is (113, 90, 90) in Flash Player 32 at both
// qualities (from_shumway/acid/acid-bitmap-draw_quality_*); / 255 gives 112.
static inline uint32_t cpu_paint_over(uint32_t dest, uint32_t src)
{
	const uint32_t inv = 256 - ((src >> 24) & 0xFF);
	uint32_t out = 0;
	for (int sh = 0; sh < 32; sh += 8)
	{
		uint32_t c = ((src >> sh) & 0xFF) + ((((dest >> sh) & 0xFF) * inv) >> 8);
		if (c > 255) c = 255;
		out |= c << sh;
	}
	return out;
}

static inline uint32_t f2b(double x)
{
	if (x <= 0.0) return 0;
	if (x >= 1.0) return 255;
	return (uint32_t) (x * 255.0 + 0.5);
}

static inline float bits_to_f(uint32_t u)
{
	float f;
	__builtin_memcpy(&f, &u, sizeof(f));
	return f;
}

// ---------------------------------------------------------------------------
// Gradient shading — mirrors render_webgpu.c fs_main / sample_gradient exactly.
// ---------------------------------------------------------------------------

// The entry number under the spread: 0 = pad, 1 = reflect, 2 = repeat. Flash wraps
// the number, not the position (render_webgpu.c spread_index).
static inline int grad_wrap(double u, uint32_t mode)
{
	const int i = (int) (u > -1.0e8 ? u < 1.0e8 ? u : 1.0e8 : -1.0e8);
	if (mode == 1) { const int k = i & 511; return k < 256 ? k : 511 - k; }
	if (mode == 2) return i & 255;
	return i < 0 ? 0 : i > 255 ? 255 : i;
}

// The SSE approximations of render_webgpu.c GRADIENT_INDEX_FNS.
static double sse_rsqrt(double x)
{
	int e;
	double m = frexp(x, &e) * 2.0;   // 1 <= m < 2
	e--;
	const int odd = e & 1;
	const double mid = (1.0 + (floor((m - 1.0) * 1024.0) + 0.5) / 1024.0) * (1 + odd);
	return ldexp(floor(8192.0 / sqrt(mid) + 0.5), -13 - (e - odd) / 2);
}

static double sse_rcp(double x)
{
	int e;
	double m = frexp(x, &e) * 2.0;
	e--;
	const double mid = 1.0 + (floor((m - 1.0) * 2048.0) + 0.5) / 2048.0;
	return ldexp(floor(8192.0 / mid + 0.5), -13 - e);
}

static uint32_t ramp_argb(const uint8_t* c)
{
	return ((uint32_t) c[3] << 24) | ((uint32_t) c[0] << 16) | ((uint32_t) c[1] << 8) | c[2];
}

// ---------------------------------------------------------------------------
// Triangle coverage (ported verbatim from action.c RASTER_TRI). Calls back into
// a shader lambda per covered pixel. `solid_argb` non-zero-flag path avoids the
// per-pixel barycentric for the common solid/stroke case.
// ---------------------------------------------------------------------------

typedef struct {
	uint32_t* buf;
	int W, H;
	// gradient params (unused for solid)
	uint32_t style_type, style_id, spread;
	double focal_z, node_alpha;
	// inverted 2D affine (shape twips -> UV[0,1])
	double ia, ib, ic, id, itx, ity;
	GradientPlace place; // cpu_grad_init
	GradientWalk walk;   // a linear ramp
	GradientRadial radial;
	int span_x0;         // where its spans start, unless g_spans knows it row by row
	int by_row;
	// shape-local vertices (for the barycentric interpolation of a bitmap fill)
	double sx0, sy0, sx1, sy1, sx2, sy2;
	// solid colour (straight ARGB, node-alpha already applied)
	uint32_t solid_argb;
	int is_gradient;
	// Runtime gradient (T4): when `ramp` is non-NULL the gradient is shaded from
	// this 256*4 RGBA8 buffer instead of the static gradient_data row; inv2d is
	// pre-normalised (shape-local twips -> UV[0,1]).
	const uint8_t* ramp;
	// Bitmap fill (0x40-0x43, s26 w2-tail-bitmap-draw). Straight RGBA8
	// texels; (ia..ity) map shape twips -> bitmap px.
	const uint8_t* bmp;
	int bmp_w, bmp_h, bmp_repeat, bmp_smooth;
	// Flash mipmap (s27 w2b-jpeg-refine): when > 0, `bmp` is the 2^bmp_mip
	// box-reduced level (cpu_bmp_mip_level), u/v are scaled by bmp_mip_scale
	// and the bilinear weights TRUNCATE (measured on gnash BitmapDataDraw).
	int bmp_mip;
	double bmp_mip_scale;
} RasterCtx;

static int g_cpu_aa = 0;   // avm2_cpu_raster_set_aa: 0 LOW, 1 HIGH, 2 MEDIUM
static int g_cpu_radial_cut = 0;      // avm2_cpu_raster_set_radial_cut

// The place of the gradient whose inverse (local twips -> [0,1]) is in R, for an
// object at w (local twips -> target twips). The inverse is double, so inverting
// it again gives the matrix that was set, to the last bit of a float.
static void cpu_grad_init(RasterCtx* R, const double w[6])
{
	const double det = R->ia * R->id - R->ib * R->ic, e = 1.0 / 256.0;
	memset(&R->place, 0, sizeof(R->place));
	if (det != 0.0)
	{
		const double a = R->id / det, b = -R->ib / det, c = -R->ic / det, d = R->ia / det;
		const double u = 0.5 - R->itx, v = 0.5 - R->ity;
		const double g[6] = { a * e, b * e, c * e, d * e, a * u + c * v, b * u + d * v };
		gradient_place(&R->place, g, (const double[6]) { w[0], w[1], w[2], w[3],
		               w[4] / 20.0, w[5] / 20.0 },
		               (int) R->spread, !g_cpu_aa);
	}
	if (R->style_type == 0x10) gradient_walk_init(&R->walk, &R->place);
	else gradient_radial_init(&R->radial, &R->place, R->style_type == 0x13 ? R->focal_z : 0.0);
}

// The first pixel of a triangle run on every row of the target.
static struct { int* x0; int n, cap; } g_spans;

static int cpu_spans_begin(int H)
{
	if (g_spans.cap < H)
	{
		int* p = (int*) realloc(g_spans.x0, (size_t) H * sizeof(int));
		if (p == NULL) return 0;
		g_spans.x0 = p; g_spans.cap = H;
	}
	g_spans.n = H;
	for (int y = 0; y < H; y++) g_spans.x0[y] = INT_MAX;
	return 1;
}

static void cpu_spans_add(const double x[3], const double y[3])
{
	for (int i = 0; i < 3; i++)
	{
		const int j = (i + 1) % 3, lo = y[i] <= y[j] ? i : j, hi = lo == i ? j : i;
		if (!(y[lo] > -1e9 && y[hi] < 1e9 && fabs(x[lo]) < 1e9 && fabs(x[hi]) < 1e9)) continue;
		const double dx = y[hi] > y[lo] ? (x[hi] - x[lo]) / (y[hi] - y[lo]) : 0.0;
		int r1 = (int) ceil(y[hi]);
		if (r1 > g_spans.n) r1 = g_spans.n;
		for (int r = y[lo] > 0.0 ? (int) floor(y[lo]) : 0; r < r1; r++)
		{
			const double xa = x[lo] + (fmax(r, y[lo]) - y[lo]) * dx, xb = x[lo] + (fmin(r + 1, y[hi]) - y[lo]) * dx;
			const int v = (int) floor(fmin(xa, xb) + 1e-6);
			if (v < g_spans.x0[r]) g_spans.x0[r] = v;
		}
	}
}

// The straight ARGB of a gradient at pixel (px, py): ONE ramp entry, read at the
// pixel's top-left corner as Flash does at every quality (Flash Player 32, the map
// of visual/filters/displacement_map and BitmapData.draw of linear, radial and focal
// ramps; render_webgpu.c GRADIENT_INDEX_FNS).
// part = a pixel covered in part, at HIGH: there Flash cuts the distance of a padded
// radial ramp, the SSE one is for whole spans (regression/avm2_draw_blurred_brush).
static uint32_t grad_color(RasterCtx* R, int px, int py, int part)
{
	double u;
	int x0 = R->by_row ? g_spans.x0[py] : R->span_x0;
	if (x0 < 0) x0 = 0;
	if (x0 > px) x0 = px;
	if (R->style_type == 0x10)
		u = gradient_walk_at(&R->walk, x0, py, px - x0);
	else if (g_cpu_radial_cut)
	{
		double gx, gy;
		gradient_radial_at(&R->place, px, py, &gx, &gy);
		return ramp_argb((R->ramp != NULL ? R->ramp : cpu_gradient_table()[R->style_id * 256u])
			+ 4 * gradient_radial_entry(gx, gy, (int) R->style_type, (int) R->spread, R->focal_z));
	}
	else
	{
		gradient_radial_seek(&R->radial, x0, py, px);
		const float D = R->radial.D > 0.0f ? R->radial.D : 0.0f, r2 = 4.0f * D;
		if (R->style_type == 0x12 && R->spread == 0)
			u = part ? floor(sqrt(r2)) : rint(sse_rcp(sse_rsqrt(r2 < 64.0f ? 64.0 : r2 > 1.0e6f ? 1.0e6 : r2)));
		else
		{
			const float t = R->radial.B + sqrtf(D);
			u = rint(2.0 * t);
		}
	}
	return ramp_argb((R->ramp != NULL ? R->ramp : cpu_gradient_table()[R->style_id * 256u]) + 4 * grad_wrap(u, R->spread));
}

// libswf/tag.c (declared in libswf/tag.h, which this TU does not include).
int ng_getBitmapByIndex(uint32_t idx, const uint8_t** out_pixels,
                        uint32_t* out_width, uint32_t* out_height);
int ng_childBitmap(uint32_t slot, uint32_t* nth, const void** tables, const uint8_t** pixels,
                   uint32_t* width, uint32_t* height);

#ifdef SWF_AVM2
// AVM2 embedded bitmap `i` (emission order = the recompiler's bitmap-fill style
// id; a loaded child's come after the root's) as premultiplied RGBA. A zlib-DEFLATEd
// table entry (z_len != 0) is inflated once and cached for the run; the GPU static-bitmap upload (avm2_display.c
// avm2_render_init) and the CPU bitmap-fill arm below share the cache.
const uint8_t* avm2_cpu_raster_embedded_rgba(uint32_t i, uint32_t* out_w, uint32_t* out_h)
{
	static const uint8_t** s_px = NULL;
	static uint32_t s_n = 0;
	const Avm2BitmapData* eb;
	if (i < avm2_generated_bitmap_count) eb = &avm2_generated_bitmaps[i];
	else
	{
		uint32_t nth;
		const void* tables;
		const uint8_t* px;
		if (!ng_childBitmap(i, &nth, &tables, &px, out_w, out_h) || tables == NULL) return NULL;
		const Avm2MovieTables* t = (const Avm2MovieTables*) tables;
		if (nth >= t->bitmap_count) return NULL;
		eb = &t->bitmaps[nth];
	}
	if (eb->rgba == NULL || eb->width == 0 || eb->height == 0) return NULL;
	*out_w = eb->width; *out_h = eb->height;
	if (eb->z_len == 0) return eb->rgba;
	if (i >= s_n)
	{
		const uint32_t cap = i + 1 > avm2_generated_bitmap_count ? i + 1 : avm2_generated_bitmap_count;
		const uint8_t** grown = (const uint8_t**) realloc((void*) s_px, cap * sizeof(*s_px));
		if (grown == NULL) return NULL;
		for (uint32_t k = s_n; k < cap; k++) grown[k] = NULL;
		s_px = grown; s_n = cap;
	}
	if (s_px[i] == NULL)
	{
		uLongf n = (uLongf) eb->width * eb->height * 4;
		uint8_t* d = (uint8_t*) malloc(n);
		if (d != NULL && uncompress(d, &n, eb->rgba, eb->z_len) != Z_OK)
		{ free(d); d = NULL; }
		s_px[i] = d;   // a failed inflate is retried next call (rare)
	}
	return s_px[i];
}
#endif

static inline uint32_t bmp_texel(const RasterCtx* R, int x, int y)
{
	if (R->bmp_repeat) {
		x %= R->bmp_w; if (x < 0) x += R->bmp_w;
		y %= R->bmp_h; if (y < 0) y += R->bmp_h;
	} else {
		if (x < 0) x = 0; if (x >= R->bmp_w) x = R->bmp_w - 1;
		if (y < 0) y = 0; if (y >= R->bmp_h) y = R->bmp_h - 1;
	}
	const uint8_t* p = R->bmp + ((size_t) y * R->bmp_w + x) * 4;
	return ((uint32_t) p[3] << 24) | ((uint32_t) p[0] << 16) | ((uint32_t) p[1] << 8) | p[2];
}

// Flash Player mipmaps a SMOOTHED bitmap that is drawn minified: it box-reduces
// the bitmap by 2 per level while both dimensions are even (Adobe: "use even
// dimensions, ideally powers of two, for mipmapping"), each channel the
// TRUNCATED mean of the 2x2 texels, and samples the chosen level bilinearly
// with truncating weights. Measured (s27 w2b-jpeg-refine) on
// from_gnash/misc-ming.all/BitmapDataDraw line 284: the 170x170 JPEG (IJG v7+
// Flash decode) drawn through a 0x40 fill at 1.25 x 2.5 texels/pixel reads
// 0x014400 in Flash Player 15 and 32 only as level 1 (85x85) + truncating
// bilinear; full-res bilinear gives 0x004600 / 0x014700, rounding variants
// 0x024401 / 0x034402. Level = floor(log2(max texels per pixel)), the GPU LOD
// rule, capped by the evenness chain. Cache: a few levels, keyed by the source
// texel pointer + size (timeline / embedded bitmaps live for the whole run).
#define CPU_BMP_MIP_CACHE 8
static const uint8_t* cpu_bmp_mip_level(const uint8_t* src, int w, int h, int level,
                                        int* out_w, int* out_h)
{
	static struct { const uint8_t* src; int w, h, level, ow, oh; uint8_t* px; } cache[CPU_BMP_MIP_CACHE];
	static int next = 0;
	for (int i = 0; i < CPU_BMP_MIP_CACHE; i++)
		if (cache[i].px != NULL && cache[i].src == src && cache[i].w == w && cache[i].h == h
		    && cache[i].level == level)
		{ *out_w = cache[i].ow; *out_h = cache[i].oh; return cache[i].px; }
	const uint8_t* cur = src;
	uint8_t* owned = NULL;
	int cw = w, ch = h;
	for (int l = 0; l < level; l++)
	{
		int nw = cw / 2, nh = ch / 2;
		uint8_t* d = (uint8_t*) malloc((size_t) nw * nh * 4);
		if (d == NULL) { free(owned); return NULL; }
		for (int y = 0; y < nh; y++)
			for (int x = 0; x < nw; x++)
			{
				const uint8_t* a = cur + ((size_t) (2 * y) * cw + 2 * x) * 4;
				const uint8_t* b = a + (size_t) cw * 4;
				uint8_t* o = d + ((size_t) y * nw + x) * 4;
				for (int k = 0; k < 4; k++)
					o[k] = (uint8_t) ((a[k] + a[4 + k] + b[k] + b[4 + k]) >> 2);
			}
		free(owned);
		owned = d; cur = d; cw = nw; ch = nh;
	}
	int slot = next; next = (next + 1) % CPU_BMP_MIP_CACHE;
	free(cache[slot].px);
	cache[slot].src = src; cache[slot].w = w; cache[slot].h = h; cache[slot].level = level;
	cache[slot].ow = cw; cache[slot].oh = ch; cache[slot].px = owned;
	*out_w = cw; *out_h = ch;
	return owned;
}

// Pick the Flash mip level for a smoothed bitmap fill and swap it into R.
// (ja,jb,jc,jd): d(u,v)/d(device x,y) in source texels.
static void cpu_bmp_apply_mip(RasterCtx* R, double ja, double jb, double jc, double jd)
{
	R->bmp_mip = 0; R->bmp_mip_scale = 1.0;
	if (!R->bmp_smooth) return;
	double lx = sqrt(ja * ja + jb * jb), ly = sqrt(jc * jc + jd * jd);
	double m = lx > ly ? lx : ly;
	if (!(m >= 2.0)) return;
	int level = 0, w = R->bmp_w, h = R->bmp_h;
	while (m >= 2.0 && (w & 1) == 0 && (h & 1) == 0 && w >= 2 && h >= 2)
	{ level++; m *= 0.5; w >>= 1; h >>= 1; }
	if (level == 0) return;
	int ow, oh;
	const uint8_t* px = cpu_bmp_mip_level(R->bmp, R->bmp_w, R->bmp_h, level, &ow, &oh);
	if (px == NULL) return;
	R->bmp = px; R->bmp_w = ow; R->bmp_h = oh;
	R->bmp_mip = level; R->bmp_mip_scale = 1.0 / (double) (1 << level);
}

// The premultiplied colour of a bitmap fill: the tables hold premultiplied levels.
static uint32_t bmp_sample(const RasterCtx* R, double u, double v)
{
	uint32_t c;
	if (R->bmp_mip > 0) { u *= R->bmp_mip_scale; v *= R->bmp_mip_scale; }
	if (!R->bmp_smooth) {
		// Nearest: a pixel centre on (or within float noise of) a texel
		// boundary takes the UPPER texel (floor of the exact coordinate), as
		// Flash Player does. avm2/pixelbender_dithering (y scale exactly 1.5
		// px/texel, so every third row is a tie) against its Flash Player
		// golden (upstream 5128d3943, limit 32500): ties-to-lower 34301
		// outliers, exact floor 9416, ties-to-upper 9413. (s26 chose
		// ties-to-lower against the old Ruffle-made golden, 8614 vs 20153:
		// Ruffle's GPU nearest sampler rounds these ties down; Flash doesn't.)
		c = bmp_texel(R, (int) floor(u + 1e-6), (int) floor(v + 1e-6));
	} else {
		double fu = u - 0.5, fv = v - 0.5;
		int x0 = (int) floor(fu), y0 = (int) floor(fv);
		double tx = fu - x0, ty = fv - y0;
		uint32_t q[4] = { bmp_texel(R, x0, y0), bmp_texel(R, x0 + 1, y0),
		                  bmp_texel(R, x0, y0 + 1), bmp_texel(R, x0 + 1, y0 + 1) };
		double acc[4] = { 0, 0, 0, 0 };
		double wq[4] = { (1 - tx) * (1 - ty), tx * (1 - ty), (1 - tx) * ty, tx * ty };
		for (int k = 0; k < 4; k++)
			for (int ch = 0; ch < 4; ch++)
				acc[ch] += wq[k] * (double) ((q[k] >> (24 - 8 * ch)) & 0xFF);
		c = 0;
		// Cut, but not by the noise of the weights: opaque stays opaque.
		double rnd = R->bmp_mip > 0 ? 1e-6 : 0.5;
		for (int ch = 0; ch < 4; ch++) {
			uint32_t b = (uint32_t) (acc[ch] + rnd); if (b > 255) b = 255;
			c |= b << (24 - 8 * ch);
		}
	}
	if (R->node_alpha < 0.999) {
		const uint32_t f = (uint32_t) (255.0 * R->node_alpha + 0.5);
		uint32_t s = 0;
		for (int k = 0; k < 32; k += 8) s |= (((c >> k) & 0xFF) * f + 127) / 255 << k;
		c = s;
	}
	return c;
}

// ---------------------------------------------------------------------------
// 4x-sample anti-aliasing for BitmapData.draw().
//
// Used by draw() at every stage quality but LOW. The
// from_shumway/acid/acid-bitmap-draw_quality_low golden, once taken as proof of
// antialiasing at LOW, is a HIGH recording: Flash Player 32 at LOW differs from it.
// Ruffle's draw() goes through its GPU pipeline at 4x MSAA, so this is a CPU
// MSAA: each entry point (one shape / one Graphics fill or stroke path / one
// morph) rasterises into a 4-sample plane covering its own bounding box,
// seeded from the target, and resolves it back once. Coverage is decided per
// sample at the standard Vulkan/D3D 4x positions (the same table the Stage3D
// CPU rasteriser uses, avm2_stage3d.c S3D_SAMPLE_XY); shading stays at the
// pixel centre, as a GPU does without sample-rate shading. Per-call planes keep
// triangles of ONE shape seamless (no conflation across its own tessellation),
// while separate shapes composite one after another, as Flash's do.
// Off by default: only bd_draw turns it on, so the AVM2_CPU_DUMP frame path
// and every other caller are byte-unchanged.
// ---------------------------------------------------------------------------

int avm2_cpu_raster_set_aa(int on)
{
	int prev = g_cpu_aa;
	g_cpu_aa = on;
	return prev;
}

static const double CPU_AA_XY[4][2] = {
	{ 0.375, 0.125 }, { 0.875, 0.375 },
	{ 0.125, 0.625 }, { 0.625, 0.875 },
};

// The open sample plane: (sw x sh x 4) premultiplied samples whose (0,0) is
// target pixel (sx_org, sy_org) of `buf`. raster_tri routes into it when its
// target is `buf`.
static struct {
	uint32_t* samples;
	uint32_t* buf;
	int W, sx_org, sy_org, sw, sh;
} g_aa_plane;

// Open the sample plane for device-pixel bounds [x0,x1) x [y0,y1) (clamped to
// the target). Leaves it closed (aliased path) when AA is off, the box is
// empty, or the allocation fails.
static void cpu_aa_begin(uint32_t* buf, int W, int H,
                         double x0, double y0, double x1, double y1)
{
	g_aa_plane.samples = NULL;
	if (!g_cpu_aa) return;
	// Clamp in double first: a huge or non-finite transform must not reach an
	// int conversion (NaN fails every comparison and is caught by the last test).
	if (x0 < 0.0) x0 = 0.0;
	if (y0 < 0.0) y0 = 0.0;
	if (x1 > (double) W) x1 = (double) W;
	if (y1 > (double) H) y1 = (double) H;
	if (!(x1 > x0 && y1 > y0)) return;
	int ix0 = (int) floor(x0), iy0 = (int) floor(y0);
	int ix1 = (int) ceil(x1), iy1 = (int) ceil(y1);
	if (ix1 <= ix0 || iy1 <= iy0) return;
	int sw = ix1 - ix0, sh = iy1 - iy0;
	uint32_t* p = (uint32_t*) malloc((size_t) sw * (size_t) sh * 4 * sizeof(uint32_t));
	if (p == NULL) return;
	for (int y = 0; y < sh; y++)
	{
		const uint32_t* row = buf + (size_t) (iy0 + y) * W + ix0;
		uint32_t* srow = p + (size_t) y * sw * 4;
		for (int x = 0; x < sw; x++)
			srow[4 * x] = srow[4 * x + 1] = srow[4 * x + 2] = srow[4 * x + 3] = row[x];
	}
	g_aa_plane.samples = p;
	g_aa_plane.buf = buf;
	g_aa_plane.W = W;
	g_aa_plane.sx_org = ix0;
	g_aa_plane.sy_org = iy0;
	g_aa_plane.sw = sw;
	g_aa_plane.sh = sh;
}

// Resolve: per channel, the rounded mean of the 4 samples. A pixel no triangle
// touched has 4 equal samples, so it is written back unchanged.
static void cpu_aa_end(void)
{
	if (g_aa_plane.samples == NULL) return;
	for (int y = 0; y < g_aa_plane.sh; y++)
	{
		uint32_t* row = g_aa_plane.buf + (size_t) (g_aa_plane.sy_org + y) * g_aa_plane.W
		              + g_aa_plane.sx_org;
		const uint32_t* srow = g_aa_plane.samples + (size_t) y * g_aa_plane.sw * 4;
		for (int x = 0; x < g_aa_plane.sw; x++)
		{
			const uint32_t* q = srow + 4 * x;
			if (q[0] == q[1] && q[0] == q[2] && q[0] == q[3])
			{
				row[x] = q[0];
				continue;
			}
			uint32_t out = 0;
			for (int sh = 0; sh < 32; sh += 8)
			{
				uint32_t sum = ((q[0] >> sh) & 0xFF) + ((q[1] >> sh) & 0xFF)
				             + ((q[2] >> sh) & 0xFF) + ((q[3] >> sh) & 0xFF);
				out |= ((sum + 2) >> 2) << sh;
			}
			row[x] = out;
		}
	}
	free(g_aa_plane.samples);
	g_aa_plane.samples = NULL;
}

static inline void cpu_aa_grow_pt(double b[4], double x, double y)
{
	if (x < b[0]) b[0] = x;
	if (y < b[1]) b[1] = y;
	if (x > b[2]) b[2] = x;
	if (y > b[3]) b[3] = y;
}

// Edge ownership for a sample exactly ON an edge: the edge vector (in the
// sign-normalised winding) decides, antisymmetrically, so of two triangles
// sharing an edge exactly one covers the sample — no double blend of a
// translucent fill along its own tessellation.
static inline int cpu_aa_edge_owns(double ex, double ey)
{
	return ey > 0.0 || (ey == 0.0 && ex > 0.0);
}

// Direct3D/Vulkan top-left rule for the single-sample path, in the
// sgn-normalised (screen-clockwise) winding: left edges run upward (ey < 0),
// top edges run rightward (ey == 0, ex > 0).
static inline int cpu_tl_edge_owns(double ex, double ey)
{
	return ey < 0.0 || (ey == 0.0 && ex > 0.0);
}

static void raster_tri_aa(RasterCtx* R,
                          double ax, double ay, double bx, double by,
                          double cx, double cy)
{
	double tx_min = ax < bx ? ax : bx; if (cx < tx_min) tx_min = cx;
	double tx_max = ax > bx ? ax : bx; if (cx > tx_max) tx_max = cx;
	double ty_min = ay < by ? ay : by; if (cy < ty_min) ty_min = cy;
	double ty_max = ay > by ? ay : by; if (cy > ty_max) ty_max = cy;
	int ox = g_aa_plane.sx_org, oy = g_aa_plane.sy_org, sw = g_aa_plane.sw;
	double pxmax = (double) (ox + sw - 1), pymax = (double) (oy + g_aa_plane.sh - 1);
	tx_min = fmax(floor(tx_min) - 1.0, (double) ox);
	ty_min = fmax(floor(ty_min) - 1.0, (double) oy);
	tx_max = fmin(ceil(tx_max), pxmax);
	ty_max = fmin(ceil(ty_max), pymax);
	if (!(tx_max >= tx_min && ty_max >= ty_min)) return;
	int xlo = (int) tx_min, xhi = (int) tx_max;
	int ylo = (int) ty_min, yhi = (int) ty_max;
	double sgnd = (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
	if (sgnd == 0.0) return;
	double abs_area = sgnd > 0 ? sgnd : -sgnd;
	double sgn = sgnd > 0 ? 1.0 : -1.0;
	double inv_area = 1.0 / abs_area;
	int own0 = cpu_aa_edge_owns((bx - ax) * sgn, (by - ay) * sgn);
	int own1 = cpu_aa_edge_owns((cx - bx) * sgn, (cy - by) * sgn);
	int own2 = cpu_aa_edge_owns((ax - cx) * sgn, (ay - cy) * sgn);

	for (int py = ylo; py <= yhi; py++)
	{
		uint32_t* srow = g_aa_plane.samples + (size_t) (py - oy) * sw * 4;
		for (int px = xlo; px <= xhi; px++)
		{
			int mask = 0;
			for (int s = 0; s < 4; s++)
			{
				double qx = (double) px + CPU_AA_XY[s][0];
				double qy = (double) py + CPU_AA_XY[s][1];
				double w0 = ((bx - ax) * (qy - ay) - (by - ay) * (qx - ax)) * sgn;
				double w1 = ((cx - bx) * (qy - by) - (cy - by) * (qx - bx)) * sgn;
				double w2 = ((ax - cx) * (qy - cy) - (ay - cy) * (qx - cx)) * sgn;
				if (w0 < 0 || w1 < 0 || w2 < 0) continue;
				if ((w0 == 0 && !own0) || (w1 == 0 && !own1) || (w2 == 0 && !own2))
					continue;
				mask |= 1 << s;
			}
			if (mask == 0) continue;

			uint32_t straight = 0, pm;
			if (R->bmp != NULL)
			{
				double qx = (double) px + 0.5, qy = (double) py + 0.5;
				double w0 = ((bx - ax) * (qy - ay) - (by - ay) * (qx - ax)) * sgn;
				double w1 = ((cx - bx) * (qy - by) - (cy - by) * (qx - bx)) * sgn;
				double w2 = ((ax - cx) * (qy - cy) - (ay - cy) * (qx - cx)) * sgn;
				double aA = w1 * inv_area, aB = w2 * inv_area, aC = w0 * inv_area;
				double sx = aA * R->sx0 + aB * R->sx1 + aC * R->sx2;
				double sy = aA * R->sy0 + aB * R->sy1 + aC * R->sy2;
				pm = bmp_sample(R, R->ia * sx + R->ic * sy + R->itx,
				                R->ib * sx + R->id * sy + R->ity);
			}
			else if (!R->is_gradient)
				straight = R->solid_argb;
			else
			{
				uint32_t sampled = grad_color(R, px, py, 0);
				if (R->node_alpha < 0.999)
				{
					uint32_t sa = (uint32_t) (((sampled >> 24) & 0xFF)
					                          * R->node_alpha + 0.5);
					sampled = (sampled & 0x00FFFFFFu) | (sa << 24);
				}
				straight = sampled;
			}
			if (R->bmp == NULL) pm = R->is_gradient ? cpu_premul_ramp(straight) : cpu_premul_solid(straight);
			uint32_t* q = srow + (size_t) (px - ox) * 4;
			for (int s = 0; s < 4; s++)
				if (mask & (1 << s)) q[s] = cpu_paint_over(q[s], pm);
		}
	}
}

static void raster_tri(RasterCtx* R,
                       double ax, double ay, double bx, double by,
                       double cx, double cy)
{
	if (g_aa_plane.samples != NULL && g_aa_plane.buf == R->buf)
	{
		raster_tri_aa(R, ax, ay, bx, by, cx, cy);
		return;
	}
	uint32_t* buf = R->buf;
	int W = R->W, H = R->H;
	double tx_min = ax < bx ? ax : bx; if (cx < tx_min) tx_min = cx;
	double tx_max = ax > bx ? ax : bx; if (cx > tx_max) tx_max = cx;
	double ty_min = ay < by ? ay : by; if (cy < ty_min) ty_min = cy;
	double ty_max = ay > by ? ay : by; if (cy > ty_max) ty_max = cy;
	int xlo = (int) floor(tx_min - 0.5); if (xlo < 0) xlo = 0;
	int xhi = (int) ceil (tx_max - 0.5); if (xhi > W - 1) xhi = W - 1;
	int ylo = (int) floor(ty_min - 0.5); if (ylo < 0) ylo = 0;
	int yhi = (int) ceil (ty_max - 0.5); if (yhi > H - 1) yhi = H - 1;
	if (xhi < xlo || yhi < ylo) return;
	double sgnd = (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
	if (sgnd == 0.0) return;
	double abs_area = sgnd > 0 ? sgnd : -sgnd;
	double sgn = sgnd > 0 ? 1.0 : -1.0;
	double inv_area = 1.0 / abs_area;
	// Same top-left ownership as raster_tri_aa / the GPU: a pixel centre
	// exactly on an edge belongs to one of the two triangles sharing it.
	int own0 = cpu_tl_edge_owns((bx - ax) * sgn, (by - ay) * sgn);
	int own1 = cpu_tl_edge_owns((cx - bx) * sgn, (cy - by) * sgn);
	int own2 = cpu_tl_edge_owns((ax - cx) * sgn, (ay - cy) * sgn);

	for (int py = ylo; py <= yhi; py++)
	{
		double qy = (double) py + 0.5;
		uint32_t* row = buf + (size_t) py * W;
		for (int px = xlo; px <= xhi; px++)
		{
			double qx = (double) px + 0.5;
			double w0 = ((bx - ax) * (qy - ay) - (by - ay) * (qx - ax)) * sgn;
			double w1 = ((cx - bx) * (qy - by) - (cy - by) * (qx - bx)) * sgn;
			double w2 = ((ax - cx) * (qy - cy) - (ay - cy) * (qx - cx)) * sgn;
			if (w0 < 0 || w1 < 0 || w2 < 0) continue;
			if ((w0 == 0 && !own0) || (w1 == 0 && !own1) || (w2 == 0 && !own2))
				continue;

			uint32_t straight = 0, pm;
			if (R->bmp != NULL)
			{
				double aA = w1 * inv_area, aB = w2 * inv_area, aC = w0 * inv_area;
				double sx = aA * R->sx0 + aB * R->sx1 + aC * R->sx2;
				double sy = aA * R->sy0 + aB * R->sy1 + aC * R->sy2;
				pm = bmp_sample(R, R->ia * sx + R->ic * sy + R->itx,
				                R->ib * sx + R->id * sy + R->ity);
			}
			else if (!R->is_gradient)
			{
				straight = R->solid_argb;
			}
			else
			{
				uint32_t sampled = grad_color(R, px, py, 0);
				if (R->node_alpha < 0.999)
				{
					uint32_t sa = (uint32_t) (((sampled >> 24) & 0xFF)
					                          * R->node_alpha + 0.5);
					sampled = (sampled & 0x00FFFFFFu) | (sa << 24);
				}
				straight = sampled;
			}
			if (R->bmp == NULL) pm = R->is_gradient ? cpu_premul_ramp(straight) : cpu_premul_solid(straight);
			row[px] = cpu_paint_over(row[px], pm);
		}
	}
}

// ---------------------------------------------------------------------------
// Entry point.
// ---------------------------------------------------------------------------
#if ((defined(MSAA_SAMPLES) && MSAA_SAMPLES == 1) || HIGH_SCAN) && !defined(NO_GRAPHICS)
#define CPU_LOWQ_SCAN 1
extern int render_webgpu_draw_scan_path(const float (*path)[3], uint32_t n, int nonzero, double decl_twips,
                                        uint32_t flags, uint32_t style, const double w[6], int W, int H, int high,
                                        const int (**rects)[5]);
extern int render_webgpu_draw_scan_run(uint32_t vert, uint32_t* run_n, int* layer, const double w[6], int W, int H,
                                       int high, const int (**rects)[5]);
extern int render_webgpu_draw_scan_glyphs(const float (*path)[3], uint32_t n, const double w[6], int W, int H, int high, int light,
                                          const int (**rects)[5]);
#endif

static struct { const float (*path)[3]; unsigned n, flags, style; int nonzero; double decl; } g_lowq_path;

void avm2_cpu_raster_lowq_path(const float (*path)[3], unsigned n, int nonzero,
                               double decl_twips, unsigned flags, unsigned style)
{
	g_lowq_path.path = n ? path : NULL;
	g_lowq_path.n = n;
	g_lowq_path.nonzero = nonzero;
	g_lowq_path.decl = decl_twips;
	g_lowq_path.flags = flags;
	g_lowq_path.style = style;
}

#ifdef CPU_LOWQ_SCAN
// ---------------------------------------------------------------------------
// draw() at HIGH: render_webgpu.c's hqs_* on the CPU. The spans are on the 4 x 4
// grid. Inside one object each of a pixel's 16 sub-pixels belongs to the topmost
// path; the 16 premultiplied colours are averaged and cut to a whole level, and
// the result goes over the target (Flash Player 32, regression/
// avm2_draw_blurred_brush). A translucent path over earlier ones starts anew.
// ---------------------------------------------------------------------------
typedef struct { RasterCtx R; double inv[6]; size_t a, b; int run_x0, run_x1; uint32_t pm; } HighItem;
static struct
{
	int open, crops;                    // crops = scrollRects open: what they hold is one object
	HighItem* it; int n, cap;
	int (*rect)[4]; size_t rn, rcap;    // quarter px
	uint16_t* own; size_t own_cap;      // the owner of each sub-pixel of a band, + 1
} g_high;
#define HIGH_BAND 32   // px rows composed at once

// The premultiplied colour of an item at a pixel, painted as raster_tri_aa does;
// part = other paths, or none, have some of its sub-pixels.
static uint32_t cpu_high_shade(HighItem* e, int px, int py, int part)
{
	RasterCtx* R = &e->R;
	if (R->bmp == NULL && !R->is_gradient) return e->pm;
	if (R->bmp != NULL)
	{
		const double dx = 20.0 * (px + 0.5) - e->inv[4], dy = 20.0 * (py + 0.5) - e->inv[5];
		const double sx = e->inv[0] * dx + e->inv[2] * dy, sy = e->inv[1] * dx + e->inv[3] * dy;
		return bmp_sample(R, R->ia * sx + R->ic * sy + R->itx, R->ib * sx + R->id * sy + R->ity);
	}
	// A span counts from its own first pixel.
	if (e->run_x1 != px) e->run_x0 = px;
	e->run_x1 = px + 1;
	R->by_row = 0;
	R->span_x0 = e->run_x0;
	uint32_t c = grad_color(R, px, py, part);
	if (R->node_alpha < 0.999)
		c = (c & 0x00FFFFFFu) | (uint32_t) ((c >> 24) * R->node_alpha + 0.5) << 24;
	return cpu_premul_ramp(c);
}

// Paints what waits.
static void cpu_high_flush(void)
{
	const int n = g_high.n;
	g_high.n = 0;
	if (n == 0) return;
	uint32_t* buf = g_high.it[0].R.buf;
	const int W = g_high.it[0].R.W;
	int x0 = INT_MAX, y0 = INT_MAX, x1 = 0, y1 = 0;
	for (size_t i = 0; i < g_high.rn; i++)
	{
		const int* r = g_high.rect[i];
		if (r[0] < x0) x0 = r[0];
		if (r[1] < y0) y0 = r[1];
		if (r[2] > x1) x1 = r[2];
		if (r[3] > y1) y1 = r[3];
	}
	g_high.rn = 0;
	if (x1 <= x0 || y1 <= y0) return;
	x0 >>= 2; y0 >>= 2; x1 = (x1 + 3) >> 2; y1 = (y1 + 3) >> 2;
	const size_t w = (size_t) (x1 - x0), stride = 4 * w, need = stride * 4 * HIGH_BAND;
	if (g_high.own_cap < need)
	{
		uint16_t* p = (uint16_t*) realloc(g_high.own, need * sizeof(uint16_t));
		if (p == NULL) return;
		g_high.own = p;
		g_high.own_cap = need;
	}
	for (int band = y0; band < y1; band += HIGH_BAND)
	{
		const int rows = y1 - band < HIGH_BAND ? y1 - band : HIGH_BAND;
		memset(g_high.own, 0, stride * 4 * (size_t) rows * sizeof(uint16_t));
		for (int i = 0; i < n; i++)
			for (size_t j = g_high.it[i].a; j < g_high.it[i].b; j++)
			{
				const int* r = g_high.rect[j];
				const int a = r[1] > 4 * band ? r[1] : 4 * band, b = r[3] < 4 * (band + rows) ? r[3] : 4 * (band + rows);
				for (int y = a; y < b; y++)
				{
					uint16_t* o = g_high.own + stride * (size_t) (y - 4 * band) - 4 * x0;
					for (int x = r[0]; x < r[2]; x++) o[x] = (uint16_t) (i + 1);
				}
			}
		for (int y = 0; y < rows; y++)
		{
			const uint16_t* o = g_high.own + stride * 4 * (size_t) y;
			uint32_t* row = buf + (size_t) (band + y) * W;
			for (int i = 0; i < n; i++) g_high.it[i].run_x1 = INT_MIN;
			for (int x = x0; x < x1; x++, o += 4)
			{
				uint32_t sum[4] = { 0, 0, 0, 0 };
				uint16_t left[16];
				int any = 0;
				for (int s = 0; s < 4; s++) memcpy(left + 4 * s, o + stride * (size_t) s, 4 * sizeof(uint16_t));
				for (int s = 0; s < 16; s++)
				{
					const uint16_t who = left[s];
					if (who == 0) continue;
					uint32_t k = 0;
					for (int q = s; q < 16; q++) if (left[q] == who) { k++; left[q] = 0; }
					const uint32_t c = cpu_high_shade(&g_high.it[who - 1], x, band + y, k < 16);
					for (int ch = 0; ch < 4; ch++) sum[ch] += k * ((c >> (8 * ch)) & 0xFF);
					any = 1;
				}
				if (!any) continue;
				const uint32_t c = sum[0] >> 4 | sum[1] >> 4 << 8 | sum[2] >> 4 << 16 | sum[3] >> 4 << 24;
				if (c != 0) row[x] = cpu_paint_over(row[x], c);
			}
		}
	}
}

static int cpu_high_opaque(const RasterCtx* R)
{
	if (R->bmp != NULL || R->node_alpha < 0.999) return 0;
	if (!R->is_gradient) return R->solid_argb >> 24 == 255;
	const uint8_t* ramp = R->ramp != NULL ? R->ramp : cpu_gradient_table()[R->style_id * 256];
	for (int i = 0; i < 256; i++) if (ramp[4 * i + 3] != 255) return 0;
	return 1;
}

// Takes a path's spans; over = they may lie on those of the paths before.
// 0 = no memory, or a singular matrix.
static int cpu_high_add(const RasterCtx* R, const int (*rects)[5], int n, const double w[6], int over)
{
	const double det = w[0] * w[3] - w[1] * w[2];
	if (det == 0.0) return 0;
	if (g_high.n != 0 && (g_high.n == 0xFFFE || g_high.it[0].R.buf != R->buf || (over && !cpu_high_opaque(R)))) cpu_high_flush();
	if (g_high.n == g_high.cap)
	{
		const int cap = g_high.cap ? 2 * g_high.cap : 16;
		HighItem* p = (HighItem*) realloc(g_high.it, (size_t) cap * sizeof(HighItem));
		if (p == NULL) return 0;
		g_high.it = p;
		g_high.cap = cap;
	}
	if (g_high.rcap < g_high.rn + (size_t) n)
	{
		const size_t cap = 2 * (g_high.rn + (size_t) n);
		void* p = realloc(g_high.rect, cap * sizeof(*g_high.rect));
		if (p == NULL) return 0;
		g_high.rect = p;
		g_high.rcap = cap;
	}
	HighItem* e = &g_high.it[g_high.n];
	e->R = *R;
	e->inv[0] = w[3] / det; e->inv[1] = -w[1] / det;
	e->inv[2] = -w[2] / det; e->inv[3] = w[0] / det;
	e->inv[4] = w[4]; e->inv[5] = w[5];
	e->pm = R->bmp == NULL && !R->is_gradient ? cpu_premul_solid(R->solid_argb) : 0;
	e->a = g_high.rn;
	for (int i = 0; i < n; i++)
	{
		int* r = g_high.rect[g_high.rn];
		r[0] = rects[i][0] > 0 ? rects[i][0] : 0;
		r[1] = rects[i][1] > 0 ? rects[i][1] : 0;
		r[2] = rects[i][2] < 4 * R->W ? rects[i][2] : 4 * R->W;
		r[3] = rects[i][3] < 4 * R->H ? rects[i][3] : 4 * R->H;
		if (r[2] > r[0] && r[3] > r[1]) g_high.rn++;
	}
	e->b = g_high.rn;
	g_high.n++;
	return 1;
}

// Paints pixel rects {x0, y0, x1, y1, unused} with R; w maps local twips -> target twips.
static void cpu_lowq_rects(RasterCtx* R, const int (*rects)[5], int n, const double w[6])
{
	const double det = w[0] * w[3] - w[1] * w[2];
	R->by_row = 0;
	for (int i = 0; i < n; i++)
	{
		R->span_x0 = rects[i][0] > 0 ? rects[i][0] : 0;
		const double x[4] = { rects[i][0], rects[i][2], rects[i][2], rects[i][0] };
		const double y[4] = { rects[i][1], rects[i][1], rects[i][3], rects[i][3] };
		double lx[4], ly[4];
		for (int j = 0; j < 4; j++)
		{
			const double dx = 20.0 * x[j] - w[4], dy = 20.0 * y[j] - w[5];
			lx[j] = ( w[3] * dx - w[2] * dy) / det;
			ly[j] = (-w[1] * dx + w[0] * dy) / det;
		}
		for (int t = 1; t < 3; t++)
		{
			R->sx0 = lx[0]; R->sy0 = ly[0];
			R->sx1 = lx[t]; R->sy1 = ly[t];
			R->sx2 = lx[t + 1]; R->sy2 = ly[t + 1];
			raster_tri(R, x[0], y[0], x[t], y[t], x[t + 1], y[t + 1]);
		}
	}
}
#endif

double avm2_cpu_raster_scroll(double px)
{
	const double z = g_cpu_aa == 2 ? 2.0 : 4.0;
	return g_cpu_aa == 0 ? px : ceil(nearbyint(px * z) / z);
}

double avm2_cpu_raster_cut(double px)
{
	const double z = g_cpu_aa == 0 ? 1.0 : g_cpu_aa == 2 ? 2.0 : 4.0;
	return trunc(px * z) / z;
}

void avm2_cpu_raster_set_avm1(int on)
{
	g_cpu_avm1 = on;
#ifdef CPU_LOWQ_SCAN
	extern int g_draw_scan_fixed;   // render_webgpu.c
	g_draw_scan_fixed = on;
#endif
}

void avm2_cpu_raster_set_radial_cut(int on)
{
	g_cpu_radial_cut = on;
}

int avm2_cpu_raster_text_box(const double w[6], const double field[4], int W, int H, int box[4])
{
	box[0] = box[1] = 0;
	box[2] = W; box[3] = H;
	if (w[1] != 0.0 || w[2] != 0.0 || w[0] <= 0.0 || w[3] <= 0.0) return 1;
	for (int i = 0; i < 4; i++)
	{
		const double v = (w[i & 1 ? 3 : 0] * field[i] + w[4 + (i & 1)]) / 20.0;
		const double e = text_clip_edge(v, i >= 2, g_cpu_aa);
		box[i] = (int) fmin(fmax(e, 0.0), i & 1 ? H : W);
	}
	return 0;
}

void avm2_cpu_raster_text_layer(uint32_t* buf, const uint32_t* layer, int W, int H, const double w[6], const double field[4])
{
	const double det = w[0] * w[3] - w[1] * w[2];
	avm2_cpu_raster_sync();
	if (det == 0.0) return;
	for (int y = 0; y < H; y++)
		for (int x = 0; x < W; x++)
		{
			const size_t i = (size_t) y * W + x;
			if (layer[i] == 0) continue;
			const double ex = 20.0 * (x + 0.5) - w[4], ey = 20.0 * (y + 0.5) - w[5];
			const double lx = (w[3] * ex - w[2] * ey) / det, ly = (w[0] * ey - w[1] * ex) / det;
			if (lx >= field[0] && lx < field[2] && ly >= field[1] && ly < field[3]) buf[i] = cpu_paint_over(buf[i], layer[i]);
		}
}

// One run of glyphs of one colour, scanned as the stage does. The runs of one text
// object are one shape at HIGH: they wait for avm2_cpu_raster_group(0).
int avm2_cpu_raster_glyphs(uint32_t* buf, int W, int H, const float (*path)[3], uint32_t n,
                           uint32_t argb, const double w[6], const int clip[4])
{
#ifdef CPU_LOWQ_SCAN
	if (!edge_scan_on()) return 0;
	if (buf == NULL || W <= 0 || H <= 0) return 1;
	const int (*rects)[5] = NULL;
	const double a = (double) (argb >> 24) / 255.0;
	const int light = font_ramp_light(a * (argb >> 16 & 255), a * (argb >> 8 & 255), a * (argb & 255));
	const int m = render_webgpu_draw_scan_glyphs(path, n, w, W, H, g_cpu_aa, light, &rects);
	if (m < 0) return 0;
	const int c[4] = { clip != NULL && clip[0] > 0 ? clip[0] : 0, clip != NULL && clip[1] > 0 ? clip[1] : 0,
	                   clip != NULL && clip[2] < W ? clip[2] : W, clip != NULL && clip[3] < H ? clip[3] : H };
	const uint32_t pm = cpu_premul_solid(argb);
	int (*fine)[5] = g_cpu_aa ? (int (*)[5]) malloc(((size_t) m + 1) * sizeof(*fine)) : NULL;
	if (g_cpu_aa && fine == NULL) return 0;
	int fine_n = 0;
	for (int i = 0; i < m; i++)
	{
		const int z = g_cpu_aa && rects[i][4] == 0 ? 4 : 1;
		const int x0 = rects[i][0] > z * c[0] ? rects[i][0] : z * c[0], y0 = rects[i][1] > z * c[1] ? rects[i][1] : z * c[1];
		const int x1 = rects[i][2] < z * c[2] ? rects[i][2] : z * c[2], y1 = rects[i][3] < z * c[3] ? rects[i][3] : z * c[3];
		if (x1 <= x0 || y1 <= y0) continue;
		if (z == 4)
		{
			fine[fine_n][0] = x0; fine[fine_n][1] = y0;
			fine[fine_n][2] = x1; fine[fine_n][3] = y1;
			fine[fine_n++][4] = 0;
			continue;
		}
		uint32_t src = pm;
		const int l = rects[i][4] < 0 ? 257 + rects[i][4] : 0;   // "advanced": the level, of 256
		if (l != 0)
			src = cpu_premul_solid((argb & 0xFFFFFFu) | ((argb >> 24) * (uint32_t) (l - (l >= 128)) + 127) / 255 << 24);
		for (int y = y0; y < y1; y++)
			for (int x = x0; x < x1; x++)
			{
				uint32_t* to = &buf[(size_t) y * W + x];
				if (l == 0 || argb >> 24 != 255 || *to >> 24 != 255) { *to = cpu_paint_over(*to, src); continue; }
				uint32_t out = 0xFF000000u;   // opaque on opaque: as on the stage (render_webgpu.c fs_over)
				for (int c8 = 0; c8 < 24; c8 += 8)
				{
					const int g = (int) (*to >> c8 & 255), k = (int) (argb >> c8 & 255);
					out |= (uint32_t) (g + ((k - g + (g == 255)) * l >> 8)) << c8;
				}
				*to = out;
			}
	}
	int ok = 1;
	if (fine_n > 0)
	{
		RasterCtx R;
		memset(&R, 0, sizeof(R));
		R.buf = buf; R.W = W; R.H = H;
		R.node_alpha = 1.0;
		R.solid_argb = argb;
		ok = cpu_high_add(&R, (const int (*)[5]) fine, fine_n, w, 1);
	}
	free(fine);
	return ok;
#else
	(void) buf; (void) W; (void) H; (void) path; (void) n; (void) argb; (void) w; (void) clip;
	return 0;
#endif
}

void avm2_cpu_raster_shape(uint32_t* buf, int W, int H, int transparent,
                           uint32_t vert_offset, uint32_t vert_count,
                           double wa, double wb, double wc, double wd,
                           double wtx, double wty, double node_alpha)
{
	(void) transparent;  // blending uses true source alpha; see header note.
	if (buf == NULL || W <= 0 || H <= 0 || vert_count < 3) return;
	if (node_alpha <= 0.0) return;

	const uint32_t (*sd)[4] = cpu_shape_table();
	const float (*cd)[4] = cpu_color_table();
	uint32_t span_style = 0, span_packed = 0;
	int span_rows = 0;
	double bb[4] = { 1e30, 1e30, -1e30, -1e30 };
	if (g_cpu_aa)
	{
		for (uint32_t j = vert_offset; j < vert_offset + vert_count; j++)
		{
			double x = (double) bits_to_f(sd[j][0]), y = (double) bits_to_f(sd[j][1]);
			double d[2] = { (wa * x + wc * y + wtx) / 20.0, (wb * x + wd * y + wty) / 20.0 };
			cpu_aa_grow_pt(bb, d[0], d[1]);
		}
#ifdef CPU_LOWQ_SCAN
		if (!edge_scan_on())
#endif
		cpu_aa_begin(buf, W, H, bb[0] - 1.0, bb[1] - 1.0, bb[2] + 1.0, bb[3] + 1.0);
	}
#ifdef CPU_LOWQ_SCAN
	int last_layer = -1;
#endif
	for (uint32_t t = 0; t + 3 <= vert_count; t += 3)
	{
		uint32_t i0 = vert_offset + t;
		uint32_t style_packed = sd[i0][2];
		uint32_t style_index  = sd[i0][3];
		uint32_t style_type   = style_packed & 0xFFu;

		// Solid (0x00, incl. strokes), gradients (0x10/0x12/0x13) and bitmap
		// fills (0x40-0x43); anything else is skipped.
		int is_grad = ((style_type & 0xF0u) == 0x10u);
		int is_bmp = ((style_type & 0xF0u) == 0x40u);
		if (style_type != 0x00u && !is_grad && !is_bmp) continue;

#ifdef CPU_LOWQ_SCAN
		// The whole run that starts here is painted from its path.
		const double w[6] = { wa, wb, wc, wd, wtx, wty };
		const int (*rects)[5] = NULL;
		uint32_t run_n = 0;
		int layer = -1;
		int rect_n = edge_scan_on() ? render_webgpu_draw_scan_run(i0, &run_n, &layer, w, W, H, g_cpu_aa, &rects) : -1;
		if (t + run_n > vert_count) rect_n = -1;
		#define CPU_PAINT() do { \
			if (rect_n >= 0 && !g_cpu_aa) { cpu_lowq_rects(&R, rects, rect_n, w); t += run_n - 3; } \
			else if (rect_n >= 0 && (cpu_aa_end(), cpu_high_add(&R, rects, rect_n, w, layer < 0 || layer != last_layer))) \
			{ last_layer = layer; t += run_n - 3; } \
			else \
			{ \
				if (g_cpu_aa && g_aa_plane.samples == NULL) \
				{ cpu_high_flush(); cpu_aa_begin(buf, W, H, bb[0] - 1.0, bb[1] - 1.0, bb[2] + 1.0, bb[3] + 1.0); } \
				raster_tri(&R, dX[0], dY[0], dX[1], dY[1], dX[2], dY[2]); \
			} } while (0)
#else
		#define CPU_PAINT() raster_tri(&R, dX[0], dY[0], dX[1], dY[1], dX[2], dY[2])
#endif

		// Shape-local twips vertices.
		double sx[3], sy[3], dX[3], dY[3];
		for (int k = 0; k < 3; k++)
		{
			uint32_t j = i0 + (uint32_t) k;
			sx[k] = (double) bits_to_f(sd[j][0]);
			sy[k] = (double) bits_to_f(sd[j][1]);
			// world (local twips -> target twips), then /20 -> device pixels.
			dX[k] = (wa * sx[k] + wc * sy[k] + wtx) / 20.0;
			dY[k] = (wb * sx[k] + wd * sy[k] + wty) / 20.0;
		}

		RasterCtx R;
		R.buf = buf; R.W = W; R.H = H;
		R.node_alpha = node_alpha;
		R.ramp = NULL;   // static path: use gradient_data row
		R.bmp = NULL; R.bmp_mip = 0;

		if (is_bmp)
		{
			uint32_t bid = style_index & 0xFFFFu;
			uint32_t mid = (style_index >> 16) & 0xFFFFu;
			const uint8_t* bp; uint32_t bw, bh;
			int _ok = 0;
#ifdef SWF_AVM2
			// AVM2 never runs defineBitmap: the style id indexes the
			// embedded-bitmap tables in emission order.
			bp = avm2_cpu_raster_embedded_rgba(bid, &bw, &bh);
			_ok = bp != NULL;
#endif
			if (!_ok) _ok = ng_getBitmapByIndex(bid, &bp, &bw, &bh);
			if (!_ok || bw == 0 || bh == 0) continue;
			R.bmp = bp; R.bmp_w = (int) bw; R.bmp_h = (int) bh;
			R.bmp_repeat = (style_type == 0x40u || style_type == 0x42u);
			R.bmp_smooth = (style_type == 0x40u || style_type == 0x41u);
			R.is_gradient = 0;
			R.sx0 = sx[0]; R.sy0 = sy[0];
			R.sx1 = sx[1]; R.sy1 = sy[1];
			R.sx2 = sx[2]; R.sy2 = sy[2];
			const float* m = cpu_uninv_mat_table() + (size_t) mid * 16;
			double _ia = m[0], _ib = m[1], _ic = m[4], _id = m[5];
			double _itx = m[12], _ity = m[13];
			double _det = _ia * _id - _ib * _ic;
			if (_det == 0.0) continue;
			double _inv = 1.0 / _det;
			R.ia =  _id * _inv;  R.ib = -_ib * _inv;
			R.ic = -_ic * _inv;  R.id =  _ia * _inv;
			R.itx = (_ic * _ity - _id * _itx) * _inv;
			R.ity = (_ib * _itx - _ia * _ity) * _inv;
			// texels per device pixel: B (bitmap<-shape) * 20 * inv(W).
			{
				double wdet = wa * wd - wb * wc;
				R.bmp_mip = 0; R.bmp_mip_scale = 1.0;
				if (wdet != 0.0)
				{
					double k = 20.0 / wdet;
					double sxx = wd * k, sxy = -wb * k, syx = -wc * k, syy = wa * k;
					cpu_bmp_apply_mip(&R, R.ia * sxx + R.ic * sxy, R.ib * sxx + R.id * sxy,
					                  R.ia * syx + R.ic * syy, R.ib * syx + R.id * syy);
				}
			}
			CPU_PAINT();
			continue;
		}

		if (!is_grad)
		{
			uint32_t id = style_index & 0xFFFFu;
			double r = cd[id][0], g = cd[id][1];
			double b = cd[id][2], a = cd[id][3] * node_alpha;
			R.is_gradient = 0;
			R.solid_argb = (f2b(a) << 24) | (f2b(r) << 16) | (f2b(g) << 8) | f2b(b);
			CPU_PAINT();
			continue;
		}

		// Gradient.
		uint32_t id = style_index & 0xFFFFu;
		uint32_t style_upper = (style_index >> 16) & 0xFFFFu;
		R.is_gradient = 1;
		R.style_type = style_type;
		R.style_id = id;
		if (style_type >= 0x10u && style_type <= 0x13u && (style_index != span_style || style_packed != span_packed))
		{
			// The run of triangles with this fill.
			span_rows = cpu_spans_begin(H);
			for (uint32_t j = i0; span_rows && j + 3 <= vert_offset + vert_count && sd[j][2] == style_packed && sd[j][3] == style_index; j += 3)
			{
				double X[3], Y[3];
				for (int k = 0; k < 3; k++)
				{
					const double x = bits_to_f(sd[j + k][0]), y = bits_to_f(sd[j + k][1]);
					X[k] = (wa * x + wc * y + wtx) / 20.0;
					Y[k] = (wb * x + wd * y + wty) / 20.0;
				}
				cpu_spans_add(X, Y);
			}
			span_style = style_index; span_packed = style_packed;
		}
		R.span_x0 = 0;
		R.by_row = span_rows;
		R.spread = (style_packed >> 8) & 0x3u;
		R.focal_z = (style_type == 0x13u)
		            ? ((double) style_upper - 32768.0) / 16384.0 : 0.0;
		R.sx0 = sx[0]; R.sy0 = sy[0];
		R.sx1 = sx[1]; R.sy1 = sy[1];
		R.sx2 = sx[2]; R.sy2 = sy[2];

		// INVERT_2D_AFFINE(uninv_mat_data + id*16) — verbatim from action.c.
		const float* m = cpu_uninv_mat_table() + (size_t) id * 16;
		double _ia = m[0],  _ib = m[1];
		double _ic = m[4],  _id = m[5];
		double _itx = m[12], _ity = m[13];
		double _det = _ia * _id - _ib * _ic;
		if (_det == 0.0)
		{
			R.ia = R.ib = R.ic = R.id = R.itx = R.ity = 0.0;
		}
		else
		{
			double _inv = 1.0 / _det;
			R.ia =  _id * _inv;  R.ib = -_ib * _inv;
			R.ic = -_ic * _inv;  R.id =  _ia * _inv;
			R.itx = (_ic * _ity - _id * _itx) * _inv;
			R.ity = (_ib * _itx - _ia * _ity) * _inv;
		}
		cpu_grad_init(&R, (const double[6]) { wa, wb, wc, wd, wtx, wty });
		CPU_PAINT();
	}
	#undef CPU_PAINT
	cpu_aa_end();
#ifdef CPU_LOWQ_SCAN
	cpu_high_flush();
#endif
}

// T4 Part B — rasterize an explicit runtime triangle list with a fill
// descriptor (see avm2_cpu_raster.h). Solid or runtime-ramp gradient; reuses the
// shared raster_tri coverage + shading.
void avm2_cpu_raster_tris(uint32_t* buf, int W, int H, int transparent,
                          const float* xy_twips, uint32_t vert_count,
                          const Avm2GfxFill* fill,
                          double wa, double wb, double wc, double wd,
                          double wtx, double wty, double node_alpha)
{
	(void) transparent;
	if (buf == NULL || W <= 0 || H <= 0 || xy_twips == NULL || fill == NULL) return;
	if (vert_count < 3 || node_alpha <= 0.0) return;

	RasterCtx R;
	R.buf = buf; R.W = W; R.H = H;
	R.node_alpha = node_alpha;
	R.ramp = NULL; R.bmp = NULL; R.bmp_mip = 0;

	if (fill->kind == 2)
	{
		R.is_gradient = 1;
		R.style_type = fill->grad_type;
		R.style_id = 0;
		R.spread = fill->spread;
		R.focal_z = (fill->grad_type == 0x13) ? fill->focal : 0.0;
		R.ramp = fill->ramp;
		R.ia = fill->inv2d[0]; R.ib = fill->inv2d[1];
		R.ic = fill->inv2d[2]; R.id = fill->inv2d[3];
		R.itx = fill->inv2d[4]; R.ity = fill->inv2d[5];
		cpu_grad_init(&R, (const double[6]) { wa, wb, wc, wd, wtx, wty });
		R.span_x0 = 0;
		R.by_row = cpu_spans_begin(H);
		for (uint32_t j = 0; R.by_row && j + 3 <= vert_count; j += 3)
		{
			double X[3], Y[3];
			for (int k = 0; k < 3; k++)
			{
				const double x = xy_twips[(j + k) * 2], y = xy_twips[(j + k) * 2 + 1];
				X[k] = (wa * x + wc * y + wtx) / 20.0;
				Y[k] = (wb * x + wd * y + wty) / 20.0;
			}
			cpu_spans_add(X, Y);
		}
	}
	else
	{
		double a = (double) fill->a * node_alpha;
		R.is_gradient = 0;
		R.solid_argb = (f2b(a) << 24) | (f2b(fill->r) << 16)
		             | (f2b(fill->g) << 8) | f2b(fill->b);
	}

#ifdef CPU_LOWQ_SCAN
	if (g_lowq_path.path != NULL && edge_scan_on())
	{
		const double w[6] = { wa, wb, wc, wd, wtx, wty };
		const int (*rects)[5] = NULL;
		const int n = render_webgpu_draw_scan_path(g_lowq_path.path, g_lowq_path.n, g_lowq_path.nonzero,
		                                           g_lowq_path.decl, g_lowq_path.flags, g_lowq_path.style,
		                                           w, W, H, g_cpu_aa, &rects);
		g_lowq_path.path = NULL;
		if (n >= 0 && !g_cpu_aa)
		{
			cpu_lowq_rects(&R, rects, n, w);
			return;
		}
		if (n >= 0 && cpu_high_add(&R, rects, n, w, 1))
		{
			if (!g_high.open) cpu_high_flush();
			return;
		}
	}
	cpu_high_flush();
#endif
	g_lowq_path.path = NULL;
	if (g_cpu_aa)
	{
		double bb[4] = { 1e30, 1e30, -1e30, -1e30 };
		for (uint32_t j = 0; j < vert_count; j++)
		{
			double x = xy_twips[j * 2], y = xy_twips[j * 2 + 1];
			cpu_aa_grow_pt(bb, (wa * x + wc * y + wtx) / 20.0, (wb * x + wd * y + wty) / 20.0);
		}
		cpu_aa_begin(buf, W, H, bb[0] - 1.0, bb[1] - 1.0, bb[2] + 1.0, bb[3] + 1.0);
	}
	for (uint32_t t = 0; t + 3 <= vert_count; t += 3)
	{
		double sx[3], sy[3], dX[3], dY[3];
		for (int k = 0; k < 3; k++)
		{
			sx[k] = xy_twips[(t + k) * 2];
			sy[k] = xy_twips[(t + k) * 2 + 1];
			dX[k] = (wa * sx[k] + wc * sy[k] + wtx) / 20.0;
			dY[k] = (wb * sx[k] + wd * sy[k] + wty) / 20.0;
		}
		if (R.is_gradient)
		{
			R.sx0 = sx[0]; R.sy0 = sy[0]; R.sx1 = sx[1]; R.sy1 = sy[1];
			R.sx2 = sx[2]; R.sy2 = sy[2];
		}
		raster_tri(&R, dX[0], dY[0], dX[1], dY[1], dX[2], dY[2]);
	}
	cpu_aa_end();
}

// T6 — rasterize a DefineMorphShape at placement `ratio` (0..1). Each START
// vertex (shape_data[vert_offset + n]) is paired 1:1 with its END vertex
// (morph_end_shape_data[morph_end_offset + n]); position = lerp(start, end,
// ratio). SOLID fills lerp colour too: color_data[low16] (start) ->
// morph_end_color_data[high16] (end). Gradient / stroke morph is deferred (see
// SWFRecomp-CC-history:SWFRecompDocs/plans/avm2-vector-rendering-plan.md T6 RESULT) — those triangles are skipped.
// Mirrors avm2_cpu_raster_shape's coverage + store path (the CPU twin of the
// GPU avm2_render_morph).
void avm2_cpu_raster_morph(uint32_t* buf, int W, int H, int transparent,
                           uint32_t vert_offset, uint32_t vert_count,
                           uint32_t morph_end_offset, double ratio,
                           double wa, double wb, double wc, double wd,
                           double wtx, double wty, double node_alpha)
{
	avm2_cpu_raster_sync();
	(void) transparent;
	if (buf == NULL || W <= 0 || H <= 0 || vert_count < 3) return;
	if (node_alpha <= 0.0) return;
	if (ratio < 0.0) ratio = 0.0; else if (ratio > 1.0) ratio = 1.0;
	// Ruffle core/src/display_object/morph_shape.rs weights: b weights END, a weights START (a+b=1).
	double b_w = ratio, a_w = 1.0 - ratio;

	const uint32_t (*sd)[4] = cpu_shape_table();
	const float (*cd)[4] = cpu_color_table();
	const float (*med)[2] = cpu_morph_end_shape_table();
	const float (*mecd)[4] = cpu_morph_end_color_table();
	// Rare in draw(): the plane simply spans the whole target.
	cpu_aa_begin(buf, W, H, 0.0, 0.0, (double) W, (double) H);
	for (uint32_t t = 0; t + 3 <= vert_count; t += 3)
	{
		uint32_t i0 = vert_offset + t;
		uint32_t style_packed = sd[i0][2];
		uint32_t style_index  = sd[i0][3];
		uint32_t style_type   = style_packed & 0xFFu;

		// Solid morph only this tranche (gradient/stroke morph deferred).
		if (style_type != 0x00u) continue;

		double dX[3], dY[3];
		for (int k = 0; k < 3; k++)
		{
			uint32_t sj = i0 + (uint32_t) k;
			uint32_t ej = morph_end_offset + t + (uint32_t) k;
			double sxs = (double) bits_to_f(sd[sj][0]);
			double sys = (double) bits_to_f(sd[sj][1]);
			double sxe = (double) med[ej][0];
			double sye = (double) med[ej][1];
			// Ruffle lerp_twips: round(start*a + end*b) to integer twips.
			double sx = floor(sxs * a_w + sxe * b_w + 0.5);
			double sy = floor(sys * a_w + sye * b_w + 0.5);
			dX[k] = (wa * sx + wc * sy + wtx) / 20.0;
			dY[k] = (wb * sx + wd * sy + wty) / 20.0;
		}

		// color_data / morph_end_color_data hold the u8 SWF colour / 255. Rounded, as on
		// the stage (morph_lerp.h; Flash Player 32 traces 800080 in regression/avm2_morph).
		const unsigned r16 = (unsigned) (ratio * 65535.0 + 0.5);
		uint32_t sid = style_index & 0xFFFFu;
		uint32_t eid = (style_index >> 16) & 0xFFFFu;
		uint32_t cr = (uint32_t) morph_lerp(f2b(cd[sid][0]), f2b(mecd[eid][0]), r16);
		uint32_t cg = (uint32_t) morph_lerp(f2b(cd[sid][1]), f2b(mecd[eid][1]), r16);
		uint32_t cb = (uint32_t) morph_lerp(f2b(cd[sid][2]), f2b(mecd[eid][2]), r16);
		uint32_t ca = (uint32_t) morph_lerp(f2b(cd[sid][3]), f2b(mecd[eid][3]), r16);
		// node_alpha scales the (straight) alpha, matching the solid shape path.
		uint32_t a_out = f2b((double) ca / 255.0 * node_alpha);

		RasterCtx R;
		R.buf = buf; R.W = W; R.H = H;
		R.node_alpha = node_alpha;
		R.ramp = NULL; R.bmp = NULL; R.bmp_mip = 0;
		R.is_gradient = 0;
		R.solid_argb = (a_out << 24) | (cr << 16) | (cg << 8) | cb;
		raster_tri(&R, dX[0], dY[0], dX[1], dY[1], dX[2], dY[2]);
	}
	cpu_aa_end();
}

// ---------------------------------------------------------------------------
// s27 w2-draw-cx-text: CPU TextField box (background + 1px border) for
// BitmapData.draw(), shared by AVM2 (avm2_bitmap.c text_raster_core / the
// draw walk) and AVM1 (action.c rasterizeMovieClipToBitmap). See the header.
// Device-font rule (Ruffle draw_device_text_box, core/src/display_object/edit_text.rs:2845-2910, the
// same snapping avm2_render_textbox's device arm uses): the transformed corners
// are rounded to whole pixels, the background fills [x0,x0+w) x [y0,y0+h), and
// the border is four independent 1px lines whose bottom-right corner pixel no
// line inks. A non-axis-aligned box is filled by pixel-centre coverage of the
// transformed quad (its border is not drawn: no corpus row needs it).
// ---------------------------------------------------------------------------
static void cpu_box_px(uint32_t* buf, int W, int H, int transparent,
                       int x, int y, uint32_t src_pm)
{
	if (x < 0 || y < 0 || x >= W || y >= H) return;
	size_t off = (size_t) y * (size_t) W + (size_t) x;
	uint32_t o = cpu_blend_over(buf[off], src_pm);
	if (!transparent) o |= 0xFF000000u;
	buf[off] = o;
}

void avm2_cpu_raster_textbox(uint32_t* buf, int W, int H, int transparent,
                             double ma, double mb, double mc, double md,
                             double mtx, double mty,
                             double x, double y, double w, double h,
                             int has_bg, uint32_t bg_rgb,
                             int has_border, uint32_t border_rgb,
                             double node_alpha)
{
	if (buf == NULL || W <= 0 || H <= 0 || node_alpha <= 0.0) return;
	if (!has_bg && !has_border) return;
	if (!isfinite(ma) || !isfinite(mb) || !isfinite(mc) || !isfinite(md)
	    || !isfinite(mtx) || !isfinite(mty)) return;
	uint32_t a8 = f2b(node_alpha);
	uint32_t bg_pm = cpu_premul((a8 << 24) | (bg_rgb & 0xFFFFFFu));
	uint32_t bc_pm = cpu_premul((a8 << 24) | (border_rgb & 0xFFFFFFu));
	const double EPS = 1e-9;
	if (fabs(mb) < EPS && fabs(mc) < EPS && ma > 0.0 && md > 0.0)
	{
		double fx0 = ma * x + mtx, fy0 = md * y + mty;
		double fx1 = ma * (x + w) + mtx, fy1 = md * (y + h) + mty;
		int iw = (int) nearbyint(fx1 - fx0), ih = (int) nearbyint(fy1 - fy0);
		int x0 = (int) nearbyint(fx0), y0 = (int) nearbyint(fy0);
#ifdef CPU_LOWQ_SCAN
		if (g_high.crops > 0 && g_cpu_aa && iw >= 0 && ih >= 0)   // the same pixels, one object with the rest
		{
			const int rects[5][5] = { { x0, y0, x0 + iw, y0 + ih }, { x0, y0, x0 + iw + 1, y0 + 1 }, { x0, y0 + ih, x0 + iw, y0 + ih + 1 },
			                          { x0, y0 + 1, x0 + 1, y0 + ih + 1 }, { x0 + iw, y0 + 1, x0 + iw + 1, y0 + ih } };
			const double id[6] = { 1, 0, 0, 1, 0, 0 };
			int ok = 1;
			for (int i = has_bg ? 0 : 1; ok && i < (has_border ? 5 : 1); i++)
			{
				RasterCtx R;
				int q[1][5] = { { 0 } };
				memset(&R, 0, sizeof(R));
				R.buf = buf; R.W = W; R.H = H;
				R.node_alpha = 1.0;
				R.solid_argb = (a8 << 24) | ((i == 0 ? bg_rgb : border_rgb) & 0xFFFFFFu);
				for (int j = 0; j < 4; j++) q[0][j] = 4 * rects[i][j];
				ok = cpu_high_add(&R, (const int (*)[5]) q, 1, id, 1);
			}
			if (ok) return;
		}
#endif
		avm2_cpu_raster_sync();
		if (has_bg)
		{
			int ya = y0 < 0 ? 0 : y0, yb = y0 + ih > H ? H : y0 + ih;
			int xa = x0 < 0 ? 0 : x0, xb = x0 + iw > W ? W : x0 + iw;
			for (int py = ya; py < yb; py++)
				for (int px = xa; px < xb; px++)
					cpu_box_px(buf, W, H, transparent, px, py, bg_pm);
		}
		if (has_border)
		{
			for (int px = x0; px <= x0 + iw; px++)          // top (keeps TR)
				cpu_box_px(buf, W, H, transparent, px, y0, bc_pm);
			for (int px = x0; px < x0 + iw; px++)           // bottom (no BR)
				cpu_box_px(buf, W, H, transparent, px, y0 + ih, bc_pm);
			for (int py = y0 + 1; py <= y0 + ih; py++)      // left (keeps BL)
				cpu_box_px(buf, W, H, transparent, x0, py, bc_pm);
			for (int py = y0 + 1; py < y0 + ih; py++)       // right (no BR)
				cpu_box_px(buf, W, H, transparent, x0 + iw, py, bc_pm);
		}
		return;
	}
	if (!has_bg) return;
	avm2_cpu_raster_sync();
	double det = ma * md - mb * mc;
	if (det == 0.0) return;
	double ia = md / det, ib = -mb / det, ic = -mc / det, id = ma / det;
	double cxs[4] = { x, x + w, x, x + w }, cys[4] = { y, y, y + h, y + h };
	double minx = 1e30, miny = 1e30, maxx = -1e30, maxy = -1e30;
	for (int k = 0; k < 4; k++)
	{
		double px = ma * cxs[k] + mc * cys[k] + mtx;
		double py = mb * cxs[k] + md * cys[k] + mty;
		if (px < minx) minx = px;
		if (px > maxx) maxx = px;
		if (py < miny) miny = py;
		if (py > maxy) maxy = py;
	}
	int px0 = (int) floor(minx), px1 = (int) ceil(maxx);
	int py0 = (int) floor(miny), py1 = (int) ceil(maxy);
	if (px0 < 0) px0 = 0;
	if (py0 < 0) py0 = 0;
	if (px1 > W) px1 = W;
	if (py1 > H) py1 = H;
	for (int py = py0; py < py1; py++)
		for (int px = px0; px < px1; px++)
		{
			double ex = px + 0.5 - mtx, ey = py + 0.5 - mty;
			double lx = ia * ex + ic * ey, ly = ib * ex + id * ey;
			if (lx < x || lx >= x + w || ly < y || ly >= y + h) continue;
			cpu_box_px(buf, W, H, transparent, px, py, bg_pm);
		}
}

void avm2_cpu_raster_sync(void)
{
#ifdef CPU_LOWQ_SCAN
	cpu_high_flush();
#endif
}

void avm2_cpu_raster_group(int open)
{
#ifdef CPU_LOWQ_SCAN
	if (g_high.crops > 0 || !edge_scan_on()) return;   // one object, all of it
	if (!open) cpu_high_flush();
	g_high.open = open;
#else
	(void) open;
#endif
}

// Paints what waits, and opens (1) or closes (-1) a crop.
static void cpu_crop_flush(int d)
{
#ifdef CPU_LOWQ_SCAN
	if (!edge_scan_on()) return;
	cpu_high_flush();
	g_high.crops += d;
	g_high.open = g_high.crops > 0;
#else
	(void) d;
#endif
}

int avm2_cpu_raster_crop_begin(CpuRasterCrop* crop, const uint32_t* buf, int W, int H,
                               const double m[6], double w, double h)
{
	const size_t n = (size_t) W * (size_t) H;
	cpu_crop_flush(0);
	crop->keep = (uint32_t*) malloc(n * sizeof(uint32_t));
	crop->cover = (uint32_t*) calloc(n, sizeof(uint32_t));
	if (crop->keep == NULL || crop->cover == NULL)
	{
		free(crop->keep);
		free(crop->cover);
		return 0;
	}
	memcpy(crop->keep, buf, n * sizeof(uint32_t));
	if (w > 0.0 && h > 0.0)
	{
		const float x1 = (float) w, y1 = (float) h;
		const float path[5][3] = { { 5, 0, 0 }, { 2, x1, 0 }, { 2, x1, y1 }, { 2, 0, y1 }, { 2, 0, 0 } };
		const float tris[12] = { 0, 0, x1, 0, x1, y1, 0, 0, x1, y1, 0, y1 };
		Avm2GfxFill f;
		memset(&f, 0, sizeof(f));
		f.kind = 1;
		f.r = f.g = f.b = f.a = 1.0f;
		avm2_cpu_raster_lowq_path(path, 5, 0, -1.0, 0, 6);
		avm2_cpu_raster_tris(crop->cover, W, H, 1, tris, 6, &f, m[0], m[1], m[2], m[3], m[4], m[5], 1.0);
	}
	cpu_crop_flush(1);
	return 1;
}

void avm2_cpu_raster_crop_end(CpuRasterCrop* crop, uint32_t* buf, int W, int H)
{
	cpu_crop_flush(-1);
	for (size_t i = 0, n = (size_t) W * (size_t) H; i < n; i++)
	{
		// Flash cuts each of a pixel's 16 sub-pixels and averages: whole levels, floored.
		const int k = ((int) (crop->cover[i] >> 24) * 16 + 127) / 255;
		if (k == 16) continue;
		const uint32_t o = crop->keep[i], c = buf[i];
		uint32_t out = 0;
		for (int sh = 0; sh < 32; sh += 8)
		{
			const int ov = (int) (o >> sh & 0xFF), cv = (int) (c >> sh & 0xFF);
			out |= (uint32_t) ((ov * (16 - k) + cv * k) >> 4) << sh;
		}
		buf[i] = out;
	}
	free(crop->keep);
	free(crop->cover);
}
