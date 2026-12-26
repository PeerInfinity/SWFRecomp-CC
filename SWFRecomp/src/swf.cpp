#define _USE_MATH_DEFINES
#include <algorithm>
#include <array>
#include <map>
#include <cmath>
#include <cstring>
#include <iomanip>
#include <sstream>

#include <zlib.h>
#include <lzma.h>
#include <earcut.hpp>

#include <tesselator.h>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <jpeg_helpers.hpp>
#include <jpeg_flash.hpp>
#include <font_zones.hpp>

#define STB_TRUETYPE_IMPLEMENTATION
#include <stb_truetype.h>

#include <swf.hpp>

#include "../../SWFModernRuntime/include/gradient_ramp.h"

#include <abc/abc_devicefont.hpp>
#include <abc/abc_emit.hpp>
#include <abc/abc_timeline.hpp>
#include <abc/abc_parser.hpp>
#include <abc/abc_verifier.hpp>

// s27 w1-timers-robustness (landed w2-timers-land): a DoInitAction whose sprite is not yet
// defined (its DefineSprite comes later in the tag stream) is ignored by
// Flash until the playhead has passed the definition (gnash misc-ming
// InitActionTest2: val4/init7/init8). Top-level sprite id -> 0-based root
// frame of its DefineSprite, and the ids whose init call was emitted "late".
#include <map>
static std::map<unsigned, size_t> s27_sprite_def_frame;
static std::set<unsigned> s27_late_init_ids;

#define MIN(x, y) ((x < y) ? x : y)
#define MAX(x, y) ((x > y) ? x : y)

#define VAL(type, x) (*((type*) x))

#define CROSS(v1, v2) (v1.x*v2.y - v2.x*v1.y)

// Character-id base for THIS recompile (Config::char_id_base, set from
// `[input] char_id_base`). 0 for the main movie; a loaded CHILD movie is
// recompiled with a per-movie stride so its dictionary cannot collide with the
// parent's. Process-wide because the recompiler handles exactly one SWF per
// invocation (main.cpp); SWF's constructor sets it from the Config.
static u32 g_char_id_base = 0;

// Emit a character id through the CHARID() wrapper (see the CHARACTER ID
// WRAPPER comment in SWFModernRuntime/include/libswf/tag.h). EVERY character
// id written into generated C goes through this — call arguments and
// data-table fields (FramePlacement, SpriteFrameScriptEntry) alike — which is
// what makes ONE place (here) able to re-base a whole movie's dictionary.
// scripts/check_charid_wrapping.py derives the char-id argument positions and
// struct field indices from tag.h and fails on a bare integer literal in one
// of them; run it after adding an emission site.
//
// 0 is NOT a character id and is never re-based: it is the "no character"
// sentinel in every one of these positions — a PlaceObject2 / FramePlacement
// with char_id 0 is a Modify tag (tag.h: "Modify-only tags (char_id=0) ignore
// is_replace", and ng_loopback_entry_survives does `if (f0[k].char_id == 0)
// continue;`), tagDefineButton's hit_char_id 0 means no hit shape, and the
// empty FramePlacement / SpriteFrameScriptEntry arrays are 0-filled sentinel
// rows. Real SWF character ids start at 1. Offsetting 0 would turn every
// Modify place in a loaded child into a place of character `base` — the bug
// the harness's old per-call regex list had.
static inline std::string charId(size_t id)
{
	return "CHARID(" + std::to_string(id != 0 ? id + g_char_id_base : 0) + ")";
}

// C string-literal body for a font / export name emitted into tagInit.
static std::string escapeFontNameForC(const std::string& s)
{
	std::string out;
	for (char c : s) {
		if (c == '\\') out += "\\\\";
		else if (c == '"') out += "\\\"";
		else if (c == '\n') out += "\\n";
		else if (c == '\r') out += "\\r";
		else if (c == '\t') out += "\\t";
		else if (c == '?') out += "\\?";
		else out += c;
	}
	return out;
}

// ---------------------------------------------------------------------------
// Device font (Noto Sans) for headless glyph rendering
// ---------------------------------------------------------------------------
static stbtt_fontinfo g_device_font;
static bool g_device_font_loaded = false;
static bool g_device_font_ok = false;
static unsigned char* g_device_font_data = NULL;

static std::string g_device_font_path; // set from argv[0] or explicit path

// Allows enabling the synthesized-glyph fallback via
// SWFRECOMP_DEVICE_FONT_FALLBACK=1. Default is disabled: SWF glyphs with
// empty outlines stay empty, and the runtime renderer keeps the advance
// but draws nothing — matching how Ruffle treats embedded fonts with
// deliberately-empty glyph slots.
static bool deviceFontFallbackEnabled()
{
	static int cached = -1;
	if (cached == -1) {
		const char* v = getenv("SWFRECOMP_DEVICE_FONT_FALLBACK");
		cached = (v && (v[0] == '1' || (v[0] == 't' && v[1] == 'r') ||
			(v[0] == 'T' && v[1] == 'R') || (v[0] == 'y' && v[1] == 'e') ||
			(v[0] == 'Y' && v[1] == 'E') || (v[0] == 'o' && v[1] == 'n') ||
			(v[0] == 'O' && v[1] == 'N'))) ? 1 : 0;
	}
	return cached != 0;
}

static bool loadDeviceFont()
{
	if (g_device_font_loaded) return g_device_font_ok;
	g_device_font_loaded = true;

	// Try explicit path first, then paths relative to the binary
	std::vector<std::string> paths;
	if (!g_device_font_path.empty()) paths.push_back(g_device_font_path);
	paths.push_back("assets/NotoSans.ttf");
	paths.push_back("../assets/NotoSans.ttf");
	paths.push_back("SWFRecomp/assets/NotoSans.ttf");
	paths.push_back("../SWFRecomp/assets/NotoSans.ttf");
	// Also try relative to /proc/self/exe on Linux
	{
		char exe_path[4096];
		ssize_t len = readlink("/proc/self/exe", exe_path, sizeof(exe_path) - 1);
		if (len > 0) {
			exe_path[len] = '\0';
			std::string exe_dir(exe_path);
			size_t slash = exe_dir.rfind('/');
			if (slash != std::string::npos) {
				exe_dir = exe_dir.substr(0, slash);
				paths.push_back(exe_dir + "/../assets/NotoSans.ttf");
				paths.push_back(exe_dir + "/assets/NotoSans.ttf");
			}
		}
	}

	FILE* f = NULL;
	for (auto& p : paths) {
		f = fopen(p.c_str(), "rb");
		if (f) break;
	}
	if (!f) return false;
	fseek(f, 0, SEEK_END);
	long sz = ftell(f);
	fseek(f, 0, SEEK_SET);
	g_device_font_data = (unsigned char*)malloc(sz);
	if (fread(g_device_font_data, 1, sz, f) != (size_t)sz) {
		free(g_device_font_data);
		g_device_font_data = NULL;
		fclose(f);
		return false;
	}
	fclose(f);
	g_device_font_ok = stbtt_InitFont(&g_device_font, g_device_font_data,
		stbtt_GetFontOffsetForIndex(g_device_font_data, 0)) != 0;
	return g_device_font_ok;
}

// A device face declared by the test harness's test.toml (`[fonts.*]`,
// reached through `[default_fonts]`), loaded once per path. NULL when the file
// is missing or unparsable. See abc::resolveTestDeviceFontPath.
static const stbtt_fontinfo* loadTestDeviceFace(const std::string& path)
{
	static std::map<std::string, stbtt_fontinfo*> cache;
	auto it = cache.find(path);
	if (it != cache.end()) return it->second;
	stbtt_fontinfo* info = NULL;
	FILE* f = fopen(path.c_str(), "rb");
	if (f) {
		fseek(f, 0, SEEK_END);
		long sz = ftell(f);
		fseek(f, 0, SEEK_SET);
		unsigned char* data = sz > 0 ? (unsigned char*)malloc(sz) : NULL;
		if (data && fread(data, 1, sz, f) == (size_t)sz) {
			int off = stbtt_GetFontOffsetForIndex(data, 0);
			info = new stbtt_fontinfo();
			if (off < 0 || !stbtt_InitFont(info, data, off)) {
				delete info;
				info = NULL;
			}
		}
		if (info == NULL) free(data);  // kept alive for the face otherwise
		fclose(f);
	}
	cache[path] = info;
	return info;
}

// A PlaceObject3's ColorMatrixFilters folded into its placement colour
// transform at recompile time. Flash and Ruffle run each CM as a filter pass
// over the object, in list order, and apply the object's ColorTransform to the
// filtered result, so the effective straight-RGBA transform is
// cx ∘ CM_n ∘ … ∘ CM_1. Both are affine 4x5 maps (bias in 0..255 units), so
// they compose exactly; only the per-pass clamp is lost.
struct PlaceCmCompose
{
	double m[4][5];   // row-major, rows = R,G,B,A, cols = R,G,B,A,bias
	bool any = false;
	PlaceCmCompose()
	{
		for (int r = 0; r < 4; r++)
			for (int c = 0; c < 5; c++)
				m[r][c] = (r == c) ? 1.0 : 0.0;
	}
	// s26 w2-cm-chain-cab-edge: where the fold is NOT exact.
	//  - clamp_bites: a CM after the first receives a colour the previous
	//    pass clamped (Ruffle color_matrix.wgsl clamps every pass to [0,1]):
	//    the cumulative map so far can leave [0,1] on the unit cube.
	//    Grey 200, x2 then x0.5: Ruffle 128, the fold 200.
	//  - edge_inexact: the pass reads colour into alpha, or alpha into colour.
	//    The filter sees an AA edge pixel UNPREMULTIPLIED (coverage k in a),
	//    the fold sees the fragment's straight colour before coverage, so the
	//    two differ by k on every edge (A' = 0.5 R: Ruffle a = 0.5 k, the
	//    fold 0.5 k^2).
	//  - abias: an alpha bias > 0. s27 w2-applyfilter-cm: goes LIVE. Flash
	//    adds the bias per cache texel to the COVERAGE alpha (FP32 capture of
	//    regression/avm1_po3_cm_alpha_bias_edge: A' = 0.5 A + 64 reads 127 on
	//    a half-coverage edge, where the fold gives cov * (0.5 + 64/255)). The
	//    runtime's CM pass leaves a = 0 texels empty for such a matrix (tag.c
	//    render_filtered_core, renderer_set_cm_keep_empty), so the bias no
	//    longer paints the stage-sized layer.
	int count = 0;
	bool clamp_bites = false, edge_inexact = false, abias = false;
	bool cumulative_in_range() const
	{
		for (int r = 0; r < 4; r++)
		{
			double lo = m[r][4] / 255.0, hi = m[r][4] / 255.0;
			for (int c = 0; c < 4; c++)
			{
				if (m[r][c] < 0.0) lo += m[r][c];
				else hi += m[r][c];
			}
			if (lo < -1e-6 || hi > 1.0 + 1e-6) return false;
		}
		return true;
	}
	// The CMs go LIVE (filter passes, tagSetColorMatrixLive) instead of being
	// folded when the fold is inexact and the placement cx is the identity.
	// s27 w2-applyfilter-cm: a placement cx no longer blocks it when the
	// placed character is a SHAPE (`shape_leaf`): the runtime then draws the
	// shape with an identity cx and applies the cx as a last pass after the
	// CMs (tag.c render_filtered_core), the Flash/Ruffle order (FP32 capture
	// of regression/avm1_po3_cm_live_under_cxform: 63 = 200 -> x2 clamp ->
	// x0.5 -> cx 0.5; the fold gave 100). A sprite's children carry its cx in
	// their composed slots, so a sprite with a cx keeps the fold.
	bool live(const s32 mult[4], const s32 add[4], bool shape_leaf = false) const
	{
		if (!any || !(clamp_bites || edge_inexact || abias)) return false;
		if (shape_leaf) return true;
		for (int r = 0; r < 4; r++)
			if (mult[r] != 256 || add[r] != 0) return false;
		return true;
	}
	// this = cm ∘ this  (cm = the next ColorMatrixFilter in the list)
	void apply(const float cm[20])
	{
		if (count > 0 && !cumulative_in_range()) clamp_bites = true;
		if (cm[15] != 0.0f || cm[16] != 0.0f || cm[17] != 0.0f || cm[19] < 0.0f
		    || cm[3] != 0.0f || cm[8] != 0.0f || cm[13] != 0.0f)
			edge_inexact = true;
		if (cm[19] > 0.0f) abias = true;
		count++;
		double out[4][5];
		for (int r = 0; r < 4; r++)
		{
			for (int c = 0; c < 4; c++)
			{
				double s = 0.0;
				for (int k = 0; k < 4; k++) s += (double) cm[r * 5 + k] * m[k][c];
				out[r][c] = s;
			}
			double b = 0.0;
			for (int k = 0; k < 4; k++) b += (double) cm[r * 5 + k] * m[k][4];
			out[r][4] = b + (double) cm[r * 5 + 4];
		}
		// Element copy, not memcpy: GCC 13 -O3 misreads memcpy(m, out, sizeof m)
		// as writing 160 bytes into m[0] (-Wstringop-overflow false positive).
		for (int r = 0; r < 4; r++)
			for (int c = 0; c < 5; c++)
				m[r][c] = out[r][c];
		any = true;
	}
	// Emit cx ∘ this as one cxform (column-major 4x4 multiply + 4 adds/255).
	// cx is the placement CXFORMWITHALPHA (mult in 8.8, add in 0..255).
	void emit(std::ostream& cxform_data, const s32 mult[4], const s32 add[4]) const
	{
		cxform_data << std::fixed;
		for (int c = 0; c < 4; c++)
			for (int r = 0; r < 4; r++)
				cxform_data << "\t" << (mult[r] / 256.0) * m[r][c] << "f," << std::endl;
		for (int r = 0; r < 4; r++)
			cxform_data << "\t" << (mult[r] / 256.0) * m[r][4] + (double) add[r] << "f/255.0f," << std::endl;
		cxform_data << std::defaultfloat;
	}
};

// Emit the WHOLE PlaceObject3 filter list of a DefineSprite-nested placement, re-parsed from its raw
// bytes. The root arm collects the same list into `all_filters` and emits
// tagBeginFilterList / tagAdd* / tagEndFilterList; the sprite arm only ever
// kept the first simple filter (tagSetFilter), so every later member and every
// ColorMatrix/Convolution-only list was lost in render AND in the getter.
// The list goes into a per-site `static FilterListData` (tagBeginFilterListAt)
// instead of the runtime's root-depth-keyed table, which a nested depth would
// collide with. Field encodings are the root arm's, byte for byte.
static void emitSpriteFilterList(std::ostream& out, size_t depth,
                                 const unsigned char* p, unsigned site)
{
	auto flit = [](float v) -> std::string {
		std::ostringstream oss;
		oss << std::setprecision(9) << v;
		std::string s = oss.str();
		if (s.find('.') == std::string::npos && s.find('e') == std::string::npos
		    && s.find("inf") == std::string::npos && s.find("nan") == std::string::npos)
			s += ".0";
		s += "f";
		return s;
	};
	auto rd32 = [](const unsigned char* q) { uint32_t v; memcpy(&v, q, 4); return v; };
	auto rd16 = [](const unsigned char* q) { uint16_t v; memcpy(&v, q, 2); return v; };
	auto fx = [&](const unsigned char* q) { return (double)(int32_t) rd32(q) / 65536.0; };
	auto fl = [&](const unsigned char* q) { float v; memcpy(&v, q, 4); return v; };
	std::string d = std::to_string(depth);
	unsigned n = *p++;
	out << "\t{ static FilterListData _sfl" << site << "; tagBeginFilterListAt(app_context, "
	    << d << ", &_sfl" << site << ");" << std::endl;
	for (unsigned i = 0; i < n; i++)
	{
		unsigned id = *p++;
		switch (id)
		{
			case 0: case 2: // DropShadow / Glow
			{
				double r = p[0] / 255.0, g = p[1] / 255.0, b = p[2] / 255.0, a = p[3] / 255.0;
				p += 4;
				double bx = fx(p), by = fx(p + 4); p += 8;
				double ang = 0, dist = 0;
				if (id == 0) { ang = fx(p); dist = fx(p + 4); p += 8; }
				double str = rd16(p) / 256.0; p += 2;
				unsigned fl8 = *p++;
				unsigned q = fl8 & 0x1F; if (!q) q = 1;
				out << std::setprecision(15) << "\ttagAddSimpleFilter(app_context, " << d << ", "
				    << (id == 0 ? 2 : 3) << ", " << bx << ", " << by << ", " << q << ", "
				    << ((fl8 >> 5) & 7) << ", " << r << ", " << g << ", " << b << ", " << a << ", "
				    << str << ", " << ang << ", " << dist << ");" << std::defaultfloat << std::endl;
				break;
			}
			case 1: // Blur
			{
				double bx = fx(p), by = fx(p + 4); p += 8;
				unsigned q = (*p++ >> 3) & 0x1F; if (!q) q = 1;
				out << std::setprecision(15) << "\ttagAddSimpleFilter(app_context, " << d << ", 1, "
				    << bx << ", " << by << ", " << q << ", 0, 0, 0, 0, 0, 0, 0, 0);"
				    << std::defaultfloat << std::endl;
				break;
			}
			case 3: // Bevel: highlight first, shadow second (Ruffle order)
			{
				const unsigned char* h = p; const unsigned char* s = p + 4; p += 8;
				double bx = fx(p), by = fx(p + 4), ang = fx(p + 8), dist = fx(p + 12); p += 16;
				double str = rd16(p) / 256.0; p += 2;
				unsigned fl8 = *p++;
				unsigned q = fl8 & 0x0F; if (!q) q = 1;
				out << std::setprecision(15) << "\ttagAddSimpleFilter(app_context, " << d << ", 4, "
				    << bx << ", " << by << ", " << q << ", " << ((fl8 >> 4) & 0x0F) << ", "
				    << s[0] / 255.0 << ", " << s[1] / 255.0 << ", " << s[2] / 255.0 << ", " << s[3] / 255.0 << ", "
				    << str << ", " << ang << ", " << dist << ");" << std::endl
				    << "\ttagAddSimpleFilterHighlight(app_context, " << d << ", "
				    << h[0] / 255.0 << ", " << h[1] / 255.0 << ", " << h[2] / 255.0 << ", " << h[3] / 255.0
				    << ");" << std::defaultfloat << std::endl;
				break;
			}
			case 4: case 7: // GradientGlow / GradientBevel
			{
				unsigned nc = *p++;
				const unsigned char* cs = p; p += nc * 4;
				const unsigned char* rs = p; p += nc;
				float bx = (float) fx(p), by = (float) fx(p + 4), ang = (float) fx(p + 8), dist = (float) fx(p + 12);
				p += 16;
				float str = rd16(p) / 256.0f; p += 2;
				unsigned fl8 = *p++;
				unsigned q = fl8 & 0x0F; if (!q) q = 1;
				unsigned flags = (((fl8 >> 7) & 1) << 2) | (((fl8 >> 6) & 1) << 1) | ((fl8 >> 4) & 1);
				unsigned cnt = nc < 16 ? nc : 16;
				out << "\t{ u32 _c[] = {";
				for (unsigned k = 0; k < cnt; k++)
					out << (k ? "," : "") << (((uint32_t) cs[k*4] << 16) | ((uint32_t) cs[k*4+1] << 8) | cs[k*4+2]);
				out << (cnt ? "" : "0") << "}; float _a[] = {";
				for (unsigned k = 0; k < cnt; k++) out << (k ? "," : "") << flit(cs[k*4+3] / 255.0f);
				out << (cnt ? "" : "0") << "}; u8 _r[] = {";
				for (unsigned k = 0; k < cnt; k++) out << (k ? "," : "") << (unsigned) rs[k];
				out << (cnt ? "" : "0") << "}; tagAddGradientFilter(app_context, " << d << ", "
				    << (id == 4 ? 7 : 8) << ", " << cnt << ", _c, _a, _r, " << flit(bx) << ", " << flit(by)
				    << ", " << flit(ang) << ", " << flit(dist) << ", " << flit(str) << ", " << q << ", "
				    << flags << "); }" << std::endl;
				break;
			}
			case 5: // Convolution
			{
				unsigned mx = p[0], my = p[1]; p += 2;
				float div = fl(p), bias = fl(p + 4); p += 8;
				const unsigned char* ms = p; p += mx * my * 4;
				const unsigned char* dc = p; p += 4;
				unsigned fl8 = *p++;
				unsigned cnt = mx * my < 25 ? mx * my : 25;
				out << "\t{ float _m[] = {";
				for (unsigned k = 0; k < cnt; k++) out << (k ? "," : "") << flit(fl(ms + k * 4));
				out << (cnt ? "" : "0") << "}; tagAddConvolutionFilter(app_context, " << d << ", "
				    << mx << ", " << my << ", _m, " << flit(div) << ", " << flit(bias) << ", "
				    << (fl8 & 1) << ", " << ((fl8 >> 1) & 1) << ", " << (unsigned) dc[0] << ", "
				    << (unsigned) dc[1] << ", " << (unsigned) dc[2] << ", " << (unsigned) dc[3] << "); }"
				    << std::endl;
				break;
			}
			case 6: // ColorMatrix
			{
				out << "\t{ float _cm[] = {";
				for (int k = 0; k < 20; k++) out << (k ? "," : "") << flit(fl(p + k * 4));
				p += 80;
				out << "}; tagAddColorMatrixFilter(app_context, " << d << ", _cm); }" << std::endl;
				break;
			}
			default:
				// Unknown filter id: its size is unknown, so stop here (the
				// sprite arm's own walk has the same limitation).
				i = n;
				break;
		}
	}
	out << "\ttagEndFilterList(app_context, " << d << "); }" << std::endl;
}

// The face's units-per-em (head.unitsPerEm), recovered from stb_truetype's
// em scale. Exact for any integer upem, so the bundled 1000-upem Noto keeps
// its `swf_em / 1000` scale bit-for-bit.
static float faceUnitsPerEm(const stbtt_fontinfo* face)
{
	return (float)lroundf(1.0f / stbtt_ScaleForMappingEmToPixels(face, 1.0f));
}

// JPEG / image-data helpers for DefineBits{,JPEG2,JPEG3,JPEG4} now live in
// include/jpeg_helpers.hpp — the AVM2/ABC character scanner needs them too.

#define NOT_SHARED_LINKS(path1, path2) (std::find(path1.next_neighbors_forward.begin(), path1.next_neighbors_forward.end(), &path2) == path1.next_neighbors_forward.end() && \
										std::find(path2.next_neighbors_forward.begin(), path2.next_neighbors_forward.end(), &path1) == path2.next_neighbors_forward.end() && \
										std::find(path1.next_neighbors_backward.begin(), path1.next_neighbors_backward.end(), &path2) == path1.next_neighbors_backward.end() && \
										std::find(path2.next_neighbors_backward.begin(), path2.next_neighbors_backward.end(), &path1) == path2.next_neighbors_backward.end())

#define FRAME_WIDTH (header.frame_size.xmax - header.frame_size.xmin)
#define FRAME_HEIGHT (header.frame_size.ymax - header.frame_size.ymin)

using std::to_string;

using std::ifstream;
using std::ios_base;
using std::endl;

using Coord = s32;

using N = size_t;

using Point = std::array<Coord, 2>;

namespace SWFRecomp
{
	// ---------------------------------------------------------------------
	// Raph Levien parabola-integral quadratic flattening, ported from
	// lyon_geom 1.0.6 `src/quadratic_bezier.rs` (`FlatteningParameters::new`
	// and `t_at_iteration`) — the flattener Ruffle's tessellator runs, via
	// `FillOptions::DEFAULT_TOLERANCE / scale` in
	// `ruffle/render/src/tessellator.rs`. Ruffle's lyon path is in PIXELS;
	// we flatten in twips, so DEFAULT_TOLERANCE (0.1 px) is 2.0 twips.
	//
	// The plain-shape arm and the device-font glyph synth use this. Morph shapes keep equal-parameter
	// stepping because their two streams are paired BY INDEX and a Levien
	// schedule differs between the start and end curve.
	// ---------------------------------------------------------------------

	static const float LEVIEN_TOL_TWIPS = 2.0f;   // = lyon 0.1 px at 1:1

	// Plain-shape (DefineShape 1-4) curve tolerance in twips. Flash flattens
	// timeline curves far finer than lyon's 0.1 px at HIGH quality (s30
	// w2-stroke-geometry-land: the AVM1/AVM2 drawing-API twins landed at
	// 0.01 px; s30 w2b-stroke-timeline: this arm, 0.2 tw = 0.01 px at 1:1).
	// The recompiler does not know a test's stage quality, so the caller
	// passes it: SWFRECOMP_CURVE_TOL_TWIPS (verify_output.py sets 0.2 for a
	// non-LOW test and 2 for quality = "low", whose MSAA-1 raster and LOW
	// stroke rules were tuned on 2 tw). Unset or invalid = 2 tw, i.e. the
	// pre-s30 output byte for byte (browser / deploy builds). Embedded glyph
	// shapes (DefineFont*) always keep 2 tw: no Flash evidence, and their
	// generated code moves in ~225 text/trace rows for a 2-PNG pixel gain.
	static float shapeCurveTolTwips(bool is_font)
	{
		static float tol = -1.0f;
		if (tol < 0.0f)
		{
			const char* e = getenv("SWFRECOMP_CURVE_TOL_TWIPS");
			double v = (e != NULL) ? atof(e) : 0.0;
			tol = (v > 0.0 && v <= 64.0) ? (float) v : LEVIEN_TOL_TWIPS;
		}
		return is_font ? LEVIEN_TOL_TWIPS : tol;
	}

	struct LevienParams
	{
		u32 count;               // 0 => a single straight chord
		float integral_from;
		float integral_step;
		float inv_integral_from;
		float div_inv_integral_diff;
	};

	static float levienParabolaIntegral(float x)
	{
		const float d = 0.67f;
		return x / (1.0f - d + sqrtf(sqrtf(d*d*d*d + 0.25f*x*x)));
	}

	static float levienParabolaInvIntegral(float x)
	{
		const float b = 0.39f;
		return x * (1.0f - b + sqrtf(b*b + 0.25f*x*x));
	}

	static LevienParams levienInit(float x0, float y0, float cx, float cy,
	                               float x1, float y1, float tolerance)
	{
		LevienParams p = { 0, 0.0f, 0.0f, 0.0f, 0.0f };

		if (x0 == x1 && y0 == y1)
		{
			return p;
		}

		{
			// lyon `is_linear`
			float bx = x1 - x0, by = y1 - y0;
			float len2 = bx*bx + by*by;
			float cross = (cx - x0) * by - (cy - y0) * bx;
			if (len2 > 0.0f && (cross*cross) / len2 <= tolerance * tolerance * 4.0f)
			{
				return p;
			}
		}

		float ddx = 2.0f*cx - x0 - x1;
		float ddy = 2.0f*cy - y0 - y1;
		float crs = (x1 - x0) * ddy - (y1 - y0) * ddx;
		if (crs == 0.0f)
		{
			return p;
		}

		float inv_crs = 1.0f / crs;
		float parabola_from = ((cx - x0) * ddx + (cy - y0) * ddy) * inv_crs;
		float parabola_to   = ((x1 - cx) * ddx + (y1 - cy) * ddy) * inv_crs;
		float scale = fabsf(crs) / (sqrtf(ddx*ddx + ddy*ddy) * fabsf(parabola_to - parabola_from));

		float integral_from = levienParabolaIntegral(parabola_from);
		float integral_to   = levienParabolaIntegral(parabola_to);
		float integral_diff = integral_to - integral_from;

		float inv_integral_from = levienParabolaInvIntegral(integral_from);
		float inv_integral_to   = levienParabolaInvIntegral(integral_to);

		float count = ceilf(0.5f * fabsf(integral_diff) * sqrtf(scale / tolerance));
		if (!std::isfinite(count) || count < 1.0f)
		{
			return p;
		}
		if (count > 64.0f)
		{
			count = 64.0f;   // same shape_data growth bound as before
		}

		p.count = (u32) count;
		p.integral_from = integral_from;
		p.integral_step = integral_diff / count;
		p.inv_integral_from = inv_integral_from;
		p.div_inv_integral_diff = 1.0f / (inv_integral_to - inv_integral_from);
		return p;
	}

	static float levienT(const LevienParams& p, u32 i)
	{
		float u = levienParabolaInvIntegral(p.integral_from + p.integral_step * (float) i);
		return (u - p.inv_integral_from) * p.div_inv_integral_diff;
	}


	// Writes a buffered script file. `defs` (try-helper mode's lifted try
	// bodies, empty otherwise) are static functions that must sit at file
	// scope ahead of their caller but AFTER the leading #include block, since
	// they use the runtime's types. Empty defs reproduce the plain write.
	static void writeScriptFile(ofstream& f, const string& defs, const string& body)
	{
		if (defs.empty())
		{
			f << body;
			return;
		}
		size_t p = body.rfind("#include");
		size_t nl = (p == string::npos) ? string::npos : body.find('\n', p);
		if (nl == string::npos)
		{
			f << defs << body;
			return;
		}
		f << body.substr(0, nl + 1) << endl << defs << body.substr(nl + 1);
	}
	// Tessellate a set of contours with libtess2 under the given winding rule
	// (TESS_WINDING_ODD = SWF even-odd, the default for DefineShape/2/3 and
	// DefineShape4 without NON_ZERO_WINDING_RULE; TESS_WINDING_NONZERO otherwise).
	// libtess2 natively resolves multi-contour overlap, self-intersection, and
	// holes the way Flash/Ruffle (lyon) do — unlike earcut, which needs pre-split,
	// pre-classified, non-self-intersecting input. This matches the runtime's own
	// drawing-API tessellation (action.c). Output vertices may be NEW points (at
	// intersections), so morph_index is NOT preserved on the result — callers that
	// need per-vertex morph correspondence must keep using the earcut path.
	//
	// keep_float: feed libtess2 each vertex's unquantized position (x/y plus
	// Vertex::fx_frac/fy_frac, set by the Levien curve flattener) and keep the
	// output's sub-twip remainder too, as lyon's
	// f32 fill does in Ruffle. Both callers pass true: shape fills, and (since
	// s23 w2-glyph-levien) the device-font glyph synth.
	static const double VERTEX_FRAC_SCALE = 16384.0;

	static inline s16 vertexFrac(double exact, s32 quantized)
	{
		return (s16) std::lround((exact - (double) quantized) * VERTEX_FRAC_SCALE);
	}

	static void tessellateContours(const std::vector<std::vector<Vertex>>& contours,
	                               int winding_rule, std::vector<Tri>& tris,
	                               bool keep_float = false)
	{
		TESStesselator* tess = tessNewTess(NULL);
		if (!tess)
		{
			return;
		}

		std::vector<float> coords;
		for (const std::vector<Vertex>& c : contours)
		{
			if (c.size() < 3)
			{
				continue;
			}

			coords.clear();
			coords.reserve(c.size() * 2);
			for (const Vertex& v : c)
			{
				coords.push_back(keep_float ? (float) (v.x + v.fx_frac / VERTEX_FRAC_SCALE) : (float) v.x);
				coords.push_back(keep_float ? (float) (v.y + v.fy_frac / VERTEX_FRAC_SCALE) : (float) v.y);
			}

			tessAddContour(tess, 2, coords.data(), sizeof(float) * 2, (int) c.size());
		}

		if (!tessTesselate(tess, winding_rule, TESS_POLYGONS, 3, 2, NULL))
		{
			tessDeleteTess(tess);
			return;
		}

		const TESSreal* verts = tessGetVertices(tess);
		const TESSindex* elems = tessGetElements(tess);
		const int nelems = tessGetElementCount(tess);

		for (int i = 0; i < nelems; ++i)
		{
			const TESSindex* poly = &elems[i * 3];

			Tri t;
			bool ok = true;
			for (int j = 0; j < 3; ++j)
			{
				TESSindex idx = poly[j];
				if (idx == TESS_UNDEF)
				{
					ok = false;
					break;
				}

				t.verts[j].x = (s32) std::lround(verts[idx * 2 + 0]);
				t.verts[j].y = (s32) std::lround(verts[idx * 2 + 1]);
				t.verts[j].morph_index = -1;

				if (keep_float)
				{
					t.verts[j].fx_frac = vertexFrac(verts[idx * 2 + 0], t.verts[j].x);
					t.verts[j].fy_frac = vertexFrac(verts[idx * 2 + 1], t.verts[j].y);
				}
			}

			if (ok)
			{
				tris.push_back(t);
			}
		}

		tessDeleteTess(tess);
	}

	SWFHeader::SWFHeader()
	{
		
	}
	
	SWFHeader::SWFHeader(char* swf_buffer)
	{
		// Get the initial data (SWF is always little-endian)
		memcpy(this, swf_buffer, 8);
	}
	
	void SWFHeader::loadOtherData(char*& swf_buffer)
	{
		SWFTag rect;
		
		rect.setFieldCount(5);
		
		rect.configureNextField(SWF_FIELD_UB, 5, true);
		rect.configureNextField(SWF_FIELD_SB, 0);
		rect.configureNextField(SWF_FIELD_SB, 0);
		rect.configureNextField(SWF_FIELD_SB, 0);
		rect.configureNextField(SWF_FIELD_SB, 0);
		
		rect.parseFields(swf_buffer);
		
		frame_size.nbits = (u8) rect.fields[0].value;
		frame_size.xmin = (s32) rect.fields[1].value;
		frame_size.xmax = (s32) rect.fields[2].value;
		frame_size.ymin = (s32) rect.fields[3].value;
		frame_size.ymax = (s32) rect.fields[4].value;
		
		framerate = *((u16*) swf_buffer);
		swf_buffer += 2;
		
		frame_count = *((u16*) swf_buffer);
		swf_buffer += 2;
		
		printf("\n");
		
		printf("SWF version: %d\n", version);
		printf("Decompressed file length: %d\n", file_length);
		
		printf("\n");
		
		printf("Window dimensions:\n");
		printf("xmin: %d twips\n", frame_size.xmin);
		printf("xmax: %d twips\n", frame_size.xmax);
		printf("ymin: %d twips\n", frame_size.ymin);
		printf("ymax: %d twips\n", frame_size.ymax);
		
		printf("\n");
		
		printf("Which means resolution is %dx%d\n", (frame_size.xmax - frame_size.xmin)/20, (frame_size.ymax - frame_size.ymin)/20);
		
		printf("\n");
		
		printf("FPS: %d\n", framerate >> 8);
		printf("SWF frame count: %d\n", frame_count);
	}
	
	
	
	SWF::SWF() : null_payload_stream(&null_payload_buf)
	{
		abc_emitter = nullptr;
	}

	// Writes RecompiledABC/abc_gen.h + abc_registry.c (file list +
	// SymbolClass bindings) once every tag has been parsed. No-op for
	// AVM1 SWFs (no DoABC tag ever created the emitter).
	void SWF::finalizeAbcEmit()
	{
		if (abc_emitter != nullptr)
		{
			int abc_tag_count = abc_emitter->tagCount();
			abc_emitter->finalize(symbol_class_bindings, header.version,
			                      symbol_class_frames, abc_tag_frames);
			printf("DoABC: wrote RecompiledABC registry (%d tag(s), %zu SymbolClass binding(s))\n",
			       abc_emitter->tagCount(), symbol_class_bindings.size());
			delete abc_emitter;
			abc_emitter = nullptr;

			// Stage-5 timeline tables: an independent second pass over the
			// raw tag stream (AVM2 SWFs only — never runs for AVM1 output).
			abc::TimelineEmitInfo tinfo;
			tinfo.swf_version = header.version;
			tinfo.header_frame_count = header.frame_count;
			tinfo.frame_rate = header.framerate;
			tinfo.stage_xmin = header.frame_size.xmin;
			tinfo.stage_xmax = header.frame_size.xmax;
			tinfo.stage_ymin = header.frame_size.ymin;
			tinfo.stage_ymax = header.frame_size.ymax;
			tinfo.shape_geom = &avm2_shape_geom;
			tinfo.symbol_prefix = abc_symbol_prefix;
			tinfo.char_id_base = abc_char_id_base;
			tinfo.abc_file_count = (u32) abc_tag_count;
			tinfo.symbol_class_count =
				(u32) (symbol_class_bindings.empty() ? 0
				                                     : symbol_class_bindings.size());
			abc::emitAvm2Timeline((const uint8_t*) tags_start,
			                      (const uint8_t*) swf_buffer + header.file_length,
			                      tinfo, "RecompiledABC");
			printf("DoABC: wrote RecompiledABC/%sabc_timeline.c\n",
			       abc_symbol_prefix.c_str());
		}
	}
	
	SWF::SWF(Context& context) : num_finished_tags(0),
								 next_frame_i(0),
								 another_frame(false),
								 next_script_i(0),
								 last_queued_script(0),
								 current_tri(0),
								 current_transform(0),
								 current_color(0),
								 current_gradient(0),
								 current_bitmap_pixel(0),
								 current_bitmap(0),
								 current_glyph(0),
								 current_text(0),
								 current_cxform(0),
								 current_path_entry(0),
								 current_morph_end_vertex(0),
								 current_morph_end_color(0),
								 jpeg_tables(nullptr),
								 current_sound_byte(0),
								 current_sound_id(0),
								 has_streaming_sound(false),
								 current_video_byte(0),
							 shape_has_alpha(false),
							 shape_is_v4(false),
							 shape_is_morph2(false),
							 use_network(false),
							 is_as3(false),
							 null_payload_stream(&null_payload_buf),
							 abc_emitter(nullptr)
	{
		// Multi-SWF emission keys, carried from the config (loader-arc
		// tranche 6). Defaults ("" / 0) reproduce the main-movie output.
		abc_symbol_prefix = context.avm2_symbol_prefix;
		abc_char_id_base = context.char_id_base;
		// The tag pipeline's half of the same key: charId() adds this to every
		// character id it emits, so a child's tag-side ids and its ABC-side
		// ids are re-based by the SAME stride from the SAME config value.
		// Before this the base reached only the ABC/AVM2 emissions and the tag
		// side was re-based after the fact by the test harness, on a different
		// stride (config.hpp's `char_id_base` comment described the end state,
		// not the code).
		g_char_id_base = context.char_id_base;
		// Dead-payload skip (assessment §2.2). Only ever true together with
		// is_as3, so an AVM1 SWF's emission is untouched at any setting.
		skip_avm1_payload = context.skip_avm1_payload;
		child_movie = context.child_movie;

		// Configure reusable struct records
		//
		// Using a SWFTag without parsing the header
		// behaves exactly like a SWF struct record
		RGB.setFieldCount(3);
		RGB.configureNextField(SWF_FIELD_UI8);  // Red
		RGB.configureNextField(SWF_FIELD_UI8);  // Green
		RGB.configureNextField(SWF_FIELD_UI8);  // Blue

		RGBA.setFieldCount(4);
		RGBA.configureNextField(SWF_FIELD_UI8);  // Red
		RGBA.configureNextField(SWF_FIELD_UI8);  // Green
		RGBA.configureNextField(SWF_FIELD_UI8);  // Blue
		RGBA.configureNextField(SWF_FIELD_UI8);  // Alpha
		
		printf("Reading %s...\n", context.swf_path.c_str());
		
		ifstream swf_file(context.swf_path, ios_base::in | ios_base::binary);
		if (!swf_file.good())
		{
			EXC_ARG("SWF file `%s' not found\n", context.swf_path.c_str());
		}
		
		swf_file.seekg(0, ios_base::end);
		size_t swf_size = swf_file.tellg();
		swf_file.seekg(0, ios_base::beg);
		
		swf_buffer = new char[swf_size];
		swf_file.read(swf_buffer, swf_size);
		swf_file.close();
		
		header = SWFHeader(swf_buffer);
		
		switch (header.compression)
		{
			case 'F':
			{
				// uncompressed
				
				printf("SWF is uncompressed.\n");
				
				break;
			}
			
			case 'C':
			{
				// zlib
				
				printf("SWF is compressed with zlib. Decompressing...\n");
				
				char* swf_buffer_uncompressed = new char[header.file_length];
				memcpy(swf_buffer_uncompressed, swf_buffer, 8);
				long unsigned int swf_length_no_8 = header.file_length - 8;
				uncompress((u8*) &swf_buffer_uncompressed[8], &swf_length_no_8, const_cast<const u8*>((u8*) &swf_buffer[8]), (uLong) (swf_size - 8));
				
				delete[] swf_buffer;
				swf_buffer = swf_buffer_uncompressed;
				
				break;
			}
			
			case 'Z':
			{
				// lzma
				// Yeah, Adobe definitely screwed the format up on this one.
				// I'm not sure if they just didn't get it, or what...
				// Whatever this mangled garbage is, it's NOT REAL LZMA.
				
				printf("SWF is compressed with LZMA. Decompressing...\n");
				
				char* swf_buffer_uncompressed = new char[header.file_length];
				memcpy(swf_buffer_uncompressed, swf_buffer, 8);
				
				lzma_stream swf_lzma_stream = LZMA_STREAM_INIT;
				if (lzma_alone_decoder(&swf_lzma_stream, UINT64_MAX) != LZMA_OK)
				{
					EXC("Couldn't initialize LZMA decoding stream\n");
				}
				
				char lzma_header_swf[13];
				memcpy(&lzma_header_swf, &swf_buffer[12], 5);
				*((u64*) &lzma_header_swf[5]) = (u64) (header.file_length - 8);
				
				swf_lzma_stream.next_in = const_cast<const u8*>((u8*) lzma_header_swf);
				swf_lzma_stream.avail_in = 13;
				swf_lzma_stream.next_out = (u8*) &swf_buffer_uncompressed[8];
				swf_lzma_stream.avail_out = header.file_length - 8;
				
				lzma_ret ret = lzma_code(&swf_lzma_stream, LZMA_RUN);
				if (ret != LZMA_OK)
				{
					EXC_ARG("Couldn't successfully decode LZMA header, returned %d\n", ret);
				}
				
				swf_lzma_stream.next_in = const_cast<const u8*>((u8*) &swf_buffer[8 + 4 + 5]);
				swf_lzma_stream.avail_in = swf_size - 8 - 4 - 5;
				
				ret = lzma_code(&swf_lzma_stream, LZMA_FINISH);
				
				lzma_end(&swf_lzma_stream);
				
				delete[] swf_buffer;
				swf_buffer = swf_buffer_uncompressed;
				
				break;
			}
			
			default:
			{
				EXC("Invalid SWF compression format\n");
			}
		}
		
		swf_buffer_len = header.compression == 'F' ? swf_size : (size_t) header.file_length;

		cur_pos = swf_buffer + 8;

		header.loadOtherData(cur_pos);

		// First RECORDHEADER position, for the AVM2 timeline second pass
		// (finalizeAbcEmit); swf_buffer stays alive for the SWF's lifetime.
		tags_start = cur_pos;

		std::string width = to_string(FRAME_WIDTH/20);
		std::string height = to_string(FRAME_HEIGHT/20);
		std::string width_twips = to_string(FRAME_WIDTH);
		std::string height_twips = to_string(FRAME_HEIGHT);
		std::string swf_frame_count = to_string(header.frame_count);
		std::string frame_xmin_twips = to_string(header.frame_size.xmin);
		std::string frame_ymin_twips = to_string(header.frame_size.ymin);
		context.swf_version = header.version;

		context.constants_header << "#define FRAME_WIDTH " << width << endl
								 << "#define FRAME_HEIGHT " << height << endl
								 << "#define FRAME_WIDTH_TWIPS " << width_twips << endl
								 << "#define FRAME_HEIGHT_TWIPS " << height_twips << endl
								 << "#define FRAME_X_MIN_TWIPS " << frame_xmin_twips << endl
								 << "#define FRAME_Y_MIN_TWIPS " << frame_ymin_twips << endl
								 << "#define SWF_FRAME_COUNT " << swf_frame_count << endl
								 << "#define SWF_VERSION " << to_string((int)header.version) << endl << endl
								 << "extern const float stage_to_ndc[16];";
		
		context.constants << "#include \"constants.h\"" << endl << endl
						  << "const float stage_to_ndc[16] =" << endl
						  << "{" << endl
						  << "\t" << "1.0f/(FRAME_WIDTH_TWIPS/2.0f)," << endl
						  << "\t" << "0.0f," << endl
						  << "\t" << "0.0f," << endl
						  << "\t" << "0.0f," << endl
						  << "\t" << "0.0f," << endl
						  << "\t" << "-1.0f/(FRAME_HEIGHT_TWIPS/2.0f)," << endl
						  << "\t" << "0.0f," << endl
						  << "\t" << "0.0f," << endl
						  << "\t" << "0.0f," << endl
						  << "\t" << "0.0f," << endl
						  << "\t" << "1.0f," << endl
						  << "\t" << "0.0f," << endl
						  << "\t" << "-1.0f - (float)FRAME_X_MIN_TWIPS/(FRAME_WIDTH_TWIPS/2.0f)," << endl
						  << "\t" << "1.0f + (float)FRAME_Y_MIN_TWIPS/(FRAME_HEIGHT_TWIPS/2.0f)," << endl
						  << "\t" << "0.0f," << endl
						  << "\t" << "1.0f," << endl
						  << "};" << endl;
	}
	
	void SWF::parseMatrix(MATRIX& matrix_out)
	{
		u32 cur_byte_bits_left = 8;
		
		SWFTag matrix_tag;
		
		matrix_tag.clearFields();
		matrix_tag.setFieldCount(1);
		
		matrix_tag.configureNextField(SWF_FIELD_UB, 1);
		
		matrix_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);
		
		bool has_scale = matrix_tag.fields[0].value & 1;
		
		matrix_out.scale_x = 1;
		matrix_out.scale_y = 1;
		
		if (has_scale)
		{
			matrix_tag.clearFields();
			matrix_tag.setFieldCount(3);
			
			matrix_tag.configureNextField(SWF_FIELD_UB, 5, true);
			matrix_tag.configureNextField(SWF_FIELD_FB, 0);
			matrix_tag.configureNextField(SWF_FIELD_FB, 0);
			
			matrix_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);
			
			matrix_out.scale_x = VAL(float, &matrix_tag.fields[1].value);
			matrix_out.scale_y = VAL(float, &matrix_tag.fields[2].value);
		}
		
		matrix_tag.clearFields();
		matrix_tag.setFieldCount(1);
		
		matrix_tag.configureNextField(SWF_FIELD_UB, 1);
		
		matrix_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);
		
		bool has_rotate = matrix_tag.fields[0].value & 1;
		
		matrix_out.rotateskew_0 = 0;
		matrix_out.rotateskew_1 = 0;
		
		if (has_rotate)
		{
			matrix_tag.clearFields();
			matrix_tag.setFieldCount(3);
			
			matrix_tag.configureNextField(SWF_FIELD_UB, 5, true);
			matrix_tag.configureNextField(SWF_FIELD_FB, 0);
			matrix_tag.configureNextField(SWF_FIELD_FB, 0);
			
			matrix_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);
			
			matrix_out.rotateskew_0 = VAL(float, &matrix_tag.fields[1].value);
			matrix_out.rotateskew_1 = VAL(float, &matrix_tag.fields[2].value);
		}
		
		matrix_tag.clearFields();
		matrix_tag.setFieldCount(3);
		
		matrix_tag.configureNextField(SWF_FIELD_UB, 5, true);
		matrix_tag.configureNextField(SWF_FIELD_SB, 0);
		matrix_tag.configureNextField(SWF_FIELD_SB, 0);
		
		matrix_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);
		
		matrix_out.translate_x = (s32) matrix_tag.fields[1].value;
		matrix_out.translate_y = (s32) matrix_tag.fields[2].value;
		
		if (cur_byte_bits_left != 8)
		{
			cur_pos += 1;
		}
	}
	
	void SWF::writeFrameInitMarker(Context& context)
	{
		// Emit a unique placeholder marker that flushFrameInitPrologue
		// will later replace with the buffered DoInitAction / ImportAssets
		// calls for this frame. The id increments per-frame so different
		// frames' markers don't collide in tag_main's accumulating string.
		context.tag_main << "/*__SWFRECOMP_PROLOGUE_" << current_frame_marker_id << "__*/" << endl;
		frame_init_emitted = false;
	}

	void SWF::flushFrameInitPrologue(Context& context)
	{
		// Replace the most recently written placeholder marker in
		// context.tag_main with the accumulated init prologue body. If no
		// marker is found (e.g. helper called twice for the same frame),
		// silently no-op. Resets the buffer and bumps the marker id so
		// subsequent frames get a unique placeholder.
		if (frame_init_emitted) {
			return;
		}
		std::string s = context.tag_main.str();
		std::string marker = "/*__SWFRECOMP_PROLOGUE_" + to_string(current_frame_marker_id) + "__*/";
		size_t pos = s.find(marker);
		if (pos != std::string::npos) {
			std::string replacement = current_frame_init_actions.str();
			s.replace(pos, marker.length(), replacement);
			context.tag_main.str(s);
			context.tag_main.seekp(0, std::ios::end);
		}
		current_frame_init_actions.str("");
		current_frame_init_actions.clear();
		frame_init_emitted = true;
		current_frame_marker_id += 1;
	}

	void SWF::emitOutOfBodyJumps(Context& context, SWFAction& action,
	                             std::map<char*, std::string>& script_map)
	{
		char* file_end = swf_buffer + swf_buffer_len;
		while (!action.pending_jumps.empty())
		{
			SWFAction::OutOfBodyJump jump = action.pending_jumps.back();
			action.pending_jumps.pop_back();

			// The run is the actions from the target up to the first END byte.
			// An action that would read past the end of the file ends it too.
			char* p = jump.target;
			while (p < file_end && *p != 0)
			{
				size_t left = (size_t) (file_end - p);
				size_t size = 1;
				if ((u8) p[0] & 0x80)
				{
					if (left < 3) break;
					size = 3 + ((u8) p[1] | ((size_t) (u8) p[2] << 8));
					// DefineFunction / DefineFunction2: the header's last two
					// bytes are the size of the body that follows it.
					if (((u8) p[0] == 0x9B || (u8) p[0] == 0x8E) && size >= 5 && size <= left)
						size += (u8) p[size - 2] | ((size_t) (u8) p[size - 1] << 8);
				}
				if (size > left) break;
				p += size;
			}
			u32 body_len = (u32) (p - jump.target);
			// Zeros after the run: its END, and room for a WaitForFrame skip.
			std::vector<char> body(body_len + 300, 0);
			memcpy(body.data(), jump.target, body_len);

			context.out_script_header << endl << "void " << jump.func << "(SWFAppContext* app_context);";
			ofstream out_script_file(context.output_scripts_folder + jump.func + ".c", ios_base::out);
			std::ostringstream out_script;
			out_script << "#include <recomp.h>" << endl
					   << "#include <setjmp.h>" << endl
					   << "#include \"script_decls.h\"" << endl << endl
					   << "// Bytes at file offset " << (size_t) (jump.target - swf_buffer)
					   << ", reached by a jump out of a DoAction body" << endl
					   << "void " << jump.func << "(SWFAppContext* app_context)" << endl
					   << "{" << endl
					   << "\t" << "char str_buffer[17];" << endl << endl;

			std::vector<size_t> pool_after = action.constantPool();
			action.setConstantPool(jump.pool);
			action.abs_swf_buffer_start_ptr = jump.target;
			action.doaction_script_map_ptr = &script_map;
			action.abs_body_len = body_len;
			char* ptr = body.data();
			action.parseActions(context, ptr, out_script);
			action.abs_swf_buffer_start_ptr = nullptr;
			action.doaction_script_map_ptr = nullptr;
			action.setConstantPool(pool_after);

			out_script << "}";
			writeScriptFile(out_script_file, action.takeLiftedTryDefs(), out_script.str());
		}
	}

	void SWF::parseAllTags(Context& context)
	{
		SWFTag tag;

		context.tag_main << "#include <recomp.h>" << endl << endl
				 << "#include <out.h>" << endl
				 << "#include <sprite_frame_scripts.h>" << endl
				 << "#include \"draws.h\"" << endl
				 << "#include \"script_decls.h\"" << endl << endl
				 << "void frame_" << to_string(next_frame_i) << "(SWFAppContext* app_context)" << endl
				 << "{" << endl;
		writeFrameInitMarker(context);
		next_frame_i += 1;
		
		context.out_script_header = ofstream(context.output_scripts_folder + "out.h", ios_base::out);
		context.out_script_header << "#pragma once" << endl;
		
		context.out_script_defs = ofstream(context.output_scripts_folder + "script_defs.c", ios_base::out);
		context.out_script_defs << "#include <recomp.h>" << endl;
		context.out_script_defs << "#include \"script_decls.h\"" << endl;
		context.out_script_defs << "#include <string.h>" << endl;  // For memset
		
		context.out_script_decls = ofstream(context.output_scripts_folder + "script_decls.h", ios_base::out);
		context.out_script_decls << "#pragma once" << endl << endl
								 << "#include <stackvalue.h>" << endl
								 << "#include <variables.h>" << endl
								 << "#include <actionmodern/action.h>" << endl;
		
		// output identity matrix at transform id 0
		transform_data << "\t" << "1.0f," << endl
					   << "\t" << "0.0f," << endl
					   << "\t" << "0.0f," << endl
					   << "\t" << "0.0f," << endl
					   
					   << "\t" << "0.0f," << endl
					   << "\t" << "1.0f," << endl
					   << "\t" << "0.0f," << endl
					   << "\t" << "0.0f," << endl
					   
					   << "\t" << "0.0f," << endl
					   << "\t" << "0.0f," << endl
					   << "\t" << "1.0f," << endl
					   << "\t" << "0.0f," << endl
					   
					   << "\t" << "0.0f," << endl
					   << "\t" << "0.0f," << endl
					   << "\t" << "0.0f," << endl
					   << "\t" << "1.0f," << endl;
		
		current_transform += 1;

		// output identity cxform at id 0
		cxform_data << "\t" << "1.0f," << endl
					<< "\t" << "0.0f," << endl
					<< "\t" << "0.0f," << endl
					<< "\t" << "0.0f," << endl

					<< "\t" << "0.0f," << endl
					<< "\t" << "1.0f," << endl
					<< "\t" << "0.0f," << endl
					<< "\t" << "0.0f," << endl

					<< "\t" << "0.0f," << endl
					<< "\t" << "0.0f," << endl
					<< "\t" << "1.0f," << endl
					<< "\t" << "0.0f," << endl

					<< "\t" << "0.0f," << endl
					<< "\t" << "0.0f," << endl
					<< "\t" << "0.0f," << endl
					<< "\t" << "1.0f," << endl

					<< "\t" << "0.0f," << endl
					<< "\t" << "0.0f," << endl
					<< "\t" << "0.0f," << endl
					<< "\t" << "0.0f," << endl;

		current_cxform += 1;

		// prime the loop
		tag.code = (TagType) 1;
		
		char* swf_end = swf_buffer + header.file_length;
		while (tag.code != 0)
		{
			if (cur_pos >= swf_end)
			{
				fprintf(stderr, "Warning: cur_pos past end of SWF buffer, stopping tag parse\n");
				break;
			}
			char* tag_start = cur_pos;
			tag.parseHeader(cur_pos);
			char* tag_data_end = cur_pos + tag.length;
			try
			{
				interpretTag(context, tag);
			}
			catch (const std::exception& e)
			{
				fprintf(stderr, "Warning: tag %d failed: %s (tag_start=%ld, length=%zu)\n",
						tag.code, e.what(),
						(long)(tag_start - swf_buffer), (size_t) tag.length);
				// A throw mid-`<<` chain can set failbit on the in-flight
				// ofstream; once set, further writes to that stream become
				// silent no-ops. Reset all context-owned streams so the next
				// tag's output isn't suppressed.
				context.tag_main.clear();
				context.constants.clear();
				context.constants_header.clear();
				context.out_script_header.clear();
				context.out_script_defs.clear();
				context.out_script_decls.clear();
				context.out_draws.clear();
				context.out_draws_header.clear();
			}
			// Always advance cur_pos to the end of the tag data,
			// even if the tag handler didn't consume all bytes
			cur_pos = tag_data_end;
			tag.clearFields();
		}
		

		// If we exited the tag loop early (cur_pos past end), close the current frame function
		if (tag.code != 0)
		{
			// Flush the per-frame init prologue placeholder before any
			// trailing frame-body emissions, so a frame whose tag stream
			// was truncated still gets its DoInitActions emitted in
			// the right place.
			flushFrameInitPrologue(context);
			// Flush pending ENTER_FRAME dispatch (after RemoveObject, before DoAction)
			context.tag_main << "\t" << "tagFlushPendingEnterFrame(app_context);" << endl;
			// Phase 6: drain queued root DoAction scripts. Kind-filtered so
			// Phase 4/5 CLIP_INIT/CONSTRUCT/REGISTER_CTOR entries stay on their
			// original drain timeline (outermost tagPlaceObject2 / tagShowFrame
			// safety drain).
			// Drain DoAction scripts AND queued unload handlers together in
			// FIFO order. The interleaved order matches Flash's ActionQueue
			// model: a tag-stream-order RemoveObject2 followed by DoAction
			// fires unload first; a DoAction followed by RemoveObject2 fires
			// the script first. (See DEFERRED_CLIP_UNLOAD_PLAN.)
			context.tag_main << "\t" << "if (!catch_up_mode || g_tag_skip_mode) actionDrainAllInPriorityOrder(app_context);" << endl;
			last_queued_script = next_script_i;

			// See END_TAG handler below for rationale: a frame opened by trailing
			// tags after the last ShowFrame (`another_frame == false`) should not
			// loop, otherwise its DoActions re-fire on each iteration.
			if (next_frame_i == 1 || !another_frame)
			{
				context.tag_main << "\t" << "quit_swf = 1;" << endl;
			}
			else
			{
				context.tag_main << "\t" << "if (!manual_next_frame && is_playing && !g_tag_skip_mode)" << endl
								 << "\t" << "{" << endl
								 << "\t\t" << "next_frame = 0;" << endl
								 << "\t\t" << "manual_next_frame = 1;" << endl
								 << "\t" << "}" << endl;
			}
			context.tag_main << "}" << endl;
		}

		// Emit sprite frame function definitions (before main frame_funcs array)
		if (!sprite_definitions.str().empty())
		{
			context.tag_main << endl << sprite_definitions.str();
		}

		// frame_func typedef is already defined in swf.h, no need to redefine
		context.tag_main << endl << endl
						 << "frame_func frame_funcs[] =" << endl
						 << "{" << endl;
		
		for (size_t i = 0; i < next_frame_i; ++i)
		{
			context.tag_main << "\t" << "frame_" << to_string(i) << "," << endl;
		}
		
		// Dead-payload skip (assessment §2.2). For an AS3 SWF with the option
		// on, the AVM1-only byte payloads are emitted as the same empty
		// one-element arrays an SWF with none of that content produces: the
		// only readers are tagInit's defineBitmap / tagDefineSound and the
		// frame bodies' tagVideoFrame / tagSoundStreamBlock, none of which run
		// under runSWF_avm2 (AVM2 carries its own copies of those bytes in
		// RecompiledABC/abc_timeline.c), and those emission sites were skipped
		// in lockstep above. `avm1_payload_kept` guards the one way the two
		// halves could disagree — a FileAttributes tag arriving after a
		// payload tag, so that a reference was emitted before is_as3 was
		// known: fall back to emitting everything.
		const bool drop_payload = dropPayload() && !avm1_payload_kept;
		const size_t emit_bitmap_pixel = drop_payload ? 0 : current_bitmap_pixel;
		const size_t emit_sound_byte = drop_payload ? 0 : current_sound_byte;
		const size_t emit_video_byte = drop_payload ? 0 : current_video_byte;

		if (emit_bitmap_pixel)
		{
			tag_init << endl << "\tfinalizeBitmaps();";
		}

		context.tag_main << "};" << endl
						 << endl;

		// Generate frame label data (FrameLabelEntry typedef is in tag.h)
		context.tag_main << "// Frame labels (label -> frame number)" << endl;

		if (frame_labels.empty())
		{
			// No frame labels - create empty array
			context.tag_main << "FrameLabelEntry frame_label_data[] = { { NULL, 0 } };" << endl
							 << "size_t frame_label_count = 0;" << endl
							 << endl;
		}
		else
		{
			context.tag_main << "FrameLabelEntry frame_label_data[] =" << endl
							 << "{" << endl;

			for (const auto& pair : frame_labels)
			{
				context.tag_main << "\t{ \"" << pair.first << "\", " << to_string(pair.second) << " }," << endl;
			}

			context.tag_main << "\t{ NULL, 0 }" << endl  // Sentinel
							 << "};" << endl
							 << endl
							 << "size_t frame_label_count = " << to_string(frame_labels.size()) << ";" << endl
							 << endl;
		}

		// Phase A of GOTO_FIFO_UNIFICATION incremental plan: emit the
		// (sprite_char_id, frame_idx) → script_func* side table. Dead
		// until later phases consume it via actionGetSpriteFrameScript().
		// Sentinel-terminated; the count is also stored explicitly so the
		// runtime accessor can iterate without scanning for the sentinel.
		if (sprite_frame_scripts_count > 0)
		{
			context.tag_main << "SpriteFrameScriptEntry sprite_frame_scripts_data[] =" << endl
							 << "{" << endl
							 << sprite_frame_scripts_table.str()
							 << "\t{ " << charId(0) << ", 0, NULL }" << endl
							 << "};" << endl
							 << "size_t sprite_frame_scripts_data_count = "
							 << to_string(sprite_frame_scripts_count) << ";" << endl
							 << endl;
		}
		else
		{
			context.tag_main << "SpriteFrameScriptEntry sprite_frame_scripts_data[] = { { " << charId(0) << ", 0, NULL } };" << endl
							 << "size_t sprite_frame_scripts_data_count = 0;" << endl
							 << endl;
		}

		context.tag_main << "void tagInit(SWFAppContext* app_context)" << endl
						 << "{";
		// Phase A of GOTO_FIFO_UNIFICATION incremental plan: register the
		// side table with the runtime so actionGetSpriteFrameScript() can
		// look up scripts. Done first so any later tagInit-time code can
		// rely on the accessor.
		context.tag_main << endl << "\ttagInitSpriteFrameScripts(sprite_frame_scripts_data, sprite_frame_scripts_data_count);";
		// Emit tag definitions (sprites, exports, bitmaps, etc.)
		context.tag_main << tag_init.str();
		// Initialize variable array.
		// Top-level DoInitAction / ImportAssets are now emitted into the
		// per-frame init prologue (frame_N body), not tagInit, so
		// tag_init_scripts is unused for those. The buffer remains in the
		// SWF class as a no-op slot; if a future caller routes script
		// calls through it, they'll still land here.
		if (action.next_str_i > 0)
		{
			context.tag_main << endl << "\tinitVarArray(MAX_STRING_ID);";
		}
		context.tag_main << tag_init_scripts.str() << endl
						 << "}";
		
		context.out_draws << endl << endl;
		
		// Build text_data from deferred glyph entries
		// text_data stores global glyph indices (into glyph_data), NOT character codes.
		// The renderer does: glyph_data[2 * text_data[j]] to get shape offset/size.
		// text_char_codes stores the Unicode code point for each glyph (for TextSnapshot).
		for (auto& entry : text_glyph_entries) {
			u16 fid = entry.first;
			u32 glyph_index = entry.second;
			// Convert per-font glyph index to global glyph index
			auto base_it = font_glyph_bases.find(fid);
			u32 global_index = glyph_index;
			if (base_it != font_glyph_bases.end()) {
				global_index = (u32)base_it->second + glyph_index;
			}
			text_data << "\t" << to_string(global_index) << "," << endl;
			// Look up Unicode code point from font's code table
			u16 char_code = 0;
			auto ct_it = font_code_tables.find(fid);
			if (ct_it != font_code_tables.end() && glyph_index < ct_it->second.size()) {
				char_code = ct_it->second[glyph_index];
			}
			text_char_codes << "\t" << to_string(char_code) << "," << endl;
		}

		const size_t mat_count = current_gradient + current_bitmap_mat;
		context.out_draws << "u32 shape_data[" << to_string(current_tri ? 3*current_tri : 1) << "][4] =" << endl
						  << "{" << endl
						  << (current_tri ? shapeRows() : "\t0\n")
						  << "};" << endl
						  << endl
						  << "float transform_data[" << to_string(current_transform ? current_transform : 1) << "][16] =" << endl
						  << "{" << endl
						  << (current_transform ? transform_data.str() : "\t0\n")
						  << "};" << endl
						  << endl
						  << "float color_data[" << to_string(current_color ? current_color : 1) << "][4] =" << endl
						  << "{" << endl
						  << (current_color ? color_data.str() : "\t0\n")
						  << "};" << endl
						  << endl
						  << "float uninv_mat_data[" << to_string(mat_count ? 16*mat_count : 1) << "] =" << endl
						  << "{" << endl
						  << (mat_count ? uninv_mat_data.str() + bitmap_mat_data.str() : "\t0\n")
						  << "};" << endl
						  << endl
						  << "u8 gradient_data[" << to_string(current_gradient ? 256*current_gradient : 1) << "][4] =" << endl
						  << "{" << endl
						  << (current_gradient ? gradient_data.str() : "\t0\n")
						  << "};" << endl
						  << endl
						  << "u8 bitmap_data[" << to_string(emit_bitmap_pixel ? 4*emit_bitmap_pixel : 1) << "] =" << endl
						  << "{" << endl
						  << (emit_bitmap_pixel ? bitmap_data.str() : "\t0\n")
						  << "};" << endl
						  << endl
						  << "u32 glyph_data[" << to_string(current_glyph ? 4*current_glyph : 1) << "][1] =" << endl
						  << "{" << endl
						  << (current_glyph ? glyph_data.str() : "\t0\n")
						  << "};" << endl
						  << endl
						  << "u32 glyph_low_count = " << to_string(current_glyph) << ";" << endl
						  << "u32 glyph_low_tiers = " << to_string(GLYPH_LOW_TIERS) << ";" << endl
						  << "float glyph_low_tier[] = { " << [] { std::string t; for (float r : GLYPH_LOW_TIER) t += to_string(r) + "f, "; return t; }() << "};" << endl
						  << "u32 glyph_low_data[" << to_string(current_glyph ? current_glyph : 1) << "]["
						  << to_string(1 + 2 * GLYPH_LOW_TIERS) << "] =" << endl
						  << "{" << endl
						  << (current_glyph ? glyph_low_data.str() : "\t{ 0 }\n")
						  << "};" << endl
						  << "#if (defined(MSAA_SAMPLES) && MSAA_SAMPLES == 1) || defined(OFFSCREEN_RENDER) || (HIGH_SCAN + 0)" << endl
						  << "u32 glyph_path_index[" << to_string(current_glyph ? current_glyph : 1) << "][2] =" << endl
						  << "{" << endl
						  << (current_glyph ? glyph_path_index.str() : "\t{ 0 }\n")
						  << "};" << endl
						  << "float glyph_path_data[" << to_string(current_glyph_path ? current_glyph_path : 1) << "][3] =" << endl
						  << "{" << endl
						  << (current_glyph_path ? glyph_path_data.str() : "\t{ 0 }\n")
						  << "};" << endl
						  << "#endif" << endl
						  << endl
						  << "u32 text_data[" << to_string(current_text ? current_text : 1) << "] =" << endl
						  << "{" << endl
						  << (current_text ? text_data.str() : "\t0\n")
						  << "};" << endl
						  << endl
						  << "u16 text_char_codes[" << to_string(current_text ? current_text : 1) << "] =" << endl
						  << "{" << endl
						  << (current_text ? text_char_codes.str() : "\t0\n")
						  << "};" << endl
						  << endl
						  << "float cxform_data[" << to_string(current_cxform ? 20*current_cxform : 1) << "] =" << endl
						  << "{" << endl
						  << (current_cxform ? cxform_data.str() : "\t0\n")
						  << "};" << endl
						  << endl
						  << "float morph_end_shape_data[" << to_string(current_morph_end_vertex ? current_morph_end_vertex : 1) << "][2] =" << endl
						  << "{" << endl
						  << (current_morph_end_vertex ? morph_end_shape_data.str() : "\t0\n")
						  << "};" << endl
						  << endl
						  << "float morph_end_color_data[" << to_string(current_morph_end_color ? current_morph_end_color : 1) << "][4] =" << endl
						  << "{" << endl
						  << (current_morph_end_color ? morph_end_color_data.str() : "\t0\n")
						  << "};" << endl
						  << endl
						  << "u8 sound_data[" << to_string(emit_sound_byte ? emit_sound_byte : 1) << "] =" << endl
						  << "{" << endl
						  << (emit_sound_byte ? sound_data.str() : "\t0\n")
						  << "};" << endl
						  << endl
						  << "u8 video_data[" << to_string(emit_video_byte ? emit_video_byte : 1) << "] =" << endl
						  << "{" << endl
						  << (emit_video_byte ? video_data.str() : "\t0\n")
						  << "};" << endl
						  << endl
						  << "float path_data[" << to_string(current_path_entry ? current_path_entry : 1) << "][3] =" << endl
						  << "{" << endl
						  << (current_path_entry ? path_data.str() : "\t{0}\n")
						  << "};" << endl;

		// Timeline stroke runs + centrelines (see SWF::stroke_run_data). The
		// runtime declares these weak, so a movie without them links too.
		context.out_draws << endl
						  << "u32 stroke_run_count = " << to_string(current_stroke_run) << ";" << endl
						  << "u32 stroke_run_data[" << to_string(current_stroke_run ? current_stroke_run : 1) << "][5] =" << endl
						  << "{" << endl
						  << (current_stroke_run ? stroke_run_data.str() : "\t{0}\n")
						  << "};" << endl
						  << "u32 stroke_centre_data[" << to_string(current_stroke_centre ? current_stroke_centre : 1) << "][2] =" << endl
						  << "{" << endl
						  << (current_stroke_centre ? stroke_centre_data.str() : "\t{0}\n")
						  << "};" << endl;
		// Raw paths of the fill and stroke runs, for builds that scan them:
		// quality=LOW, and HIGH with HIGH_SCAN (stroke_snap.h; on for
		// OFFSCREEN_RENDER). See SWF::fill_run_data; weak in the runtime.
		context.out_draws << "#if (defined(MSAA_SAMPLES) && MSAA_SAMPLES == 1) || defined(OFFSCREEN_RENDER) || (HIGH_SCAN + 0)" << endl
						  << "u32 fill_run_count = " << to_string(current_fill_run) << ";" << endl
						  << "u32 fill_run_data[" << to_string(current_fill_run ? current_fill_run : 1) << "][6] =" << endl
						  << "{" << endl
						  << (current_fill_run ? fill_run_data.str() : "\t{0}\n")
						  << "};" << endl;
		context.out_draws << "u32 stroke_path_data[" << to_string(current_stroke_run ? current_stroke_run : 1) << "][5] =" << endl
						  << "{" << endl
						  << (current_stroke_run ? stroke_path_data.str() : "\t{0}\n")
						  << "};" << endl;
		if (current_morph_run)
		{
			context.out_draws << "u32 morph_run_count = " << to_string(current_morph_run) << ";" << endl
							  << "u32 morph_run_data[" << to_string(current_morph_run) << "][9] =" << endl
							  << "{" << endl << morph_run_data.str() << "};" << endl
							  << "s32 morph_paint_data[" << to_string(morph_paint_data.size()) << "] =" << endl
							  << "{";
			for (size_t i = 0; i < morph_paint_data.size(); i++)
				context.out_draws << (i % 12 ? " " : "\n\t") << to_string(morph_paint_data[i]) << ",";
			context.out_draws << endl << "};" << endl;
		}
		context.out_draws << "#endif" << endl;
		context.out_draws << "u32 stroke_run_flags[" << to_string(current_stroke_run ? current_stroke_run : 1) << "] =" << endl
						  << "{" << endl
						  << (current_stroke_run ? stroke_run_flags.str() : "\t0\n")
						  << "};" << endl
						  << "unsigned char stroke_snap_data[" << to_string(current_stroke_centre ? current_stroke_centre : 1) << "] =" << endl
						  << "{" << endl
						  << (current_stroke_centre ? stroke_snap_data.str() : "\t0\n")
						  << "};" << endl;

		// Static bitmap descriptors ({offset, size, w, h} per slot) — see
		// SWF::recordBitmapDesc. Always emitted, so a movie with no bitmaps
		// still links; the runtime keys on BITMAP_COUNT, not on this length.
		{
			size_t desc_slots = bitmap_descs.size() / 4;
			context.out_draws << endl
							  << "u32 bitmap_descs[" << to_string(desc_slots ? desc_slots : 1) << "][4] =" << endl
							  << "{" << endl;
			for (size_t i = 0; i < desc_slots; i++)
			{
				context.out_draws << "\t{ " << to_string(bitmap_descs[4*i + 0]) << ", "
								  << to_string(bitmap_descs[4*i + 1]) << ", "
								  << to_string(bitmap_descs[4*i + 2]) << ", "
								  << to_string(bitmap_descs[4*i + 3]) << " }," << endl;
			}
			if (desc_slots == 0) context.out_draws << "\t{ 0, 0, 0, 0 }," << endl;
			context.out_draws << "};" << endl;
		}

		context.out_draws_header << endl
								 << "extern u32 shape_data[" << to_string(current_tri ? 3*current_tri : 1) << "][4];" << endl
								 << "extern float transform_data[" << to_string(current_transform ? current_transform : 1) << "][16];" << endl
								 << "extern float color_data[" << to_string(current_color ? current_color : 1) << "][4];" << endl
								 << "extern float uninv_mat_data[" << to_string(mat_count ? 16*mat_count : 1) << "];" << endl
								 << "extern u8 gradient_data[" << to_string(current_gradient ? 256*current_gradient : 1) << "][4];" << endl
								 << "extern u8 bitmap_data[" << to_string(emit_bitmap_pixel ? 4*emit_bitmap_pixel : 1) << "];" << endl
								 << "extern u32 glyph_data[" << to_string(current_glyph ? 4*current_glyph : 1) << "][1];" << endl
								 << "extern u32 text_data[" << to_string(current_text ? current_text : 1) << "];" << endl
								 << "extern u16 text_char_codes[" << to_string(current_text ? current_text : 1) << "];" << endl
								 << "extern float cxform_data[" << to_string(current_cxform ? 20*current_cxform : 1) << "];" << endl
								 << "extern float morph_end_shape_data[" << to_string(current_morph_end_vertex ? current_morph_end_vertex : 1) << "][2];" << endl
								 << "extern float morph_end_color_data[" << to_string(current_morph_end_color ? current_morph_end_color : 1) << "][4];" << endl
								 << "extern u8 sound_data[" << to_string(emit_sound_byte ? emit_sound_byte : 1) << "];" << endl
								 << "extern u8 video_data[" << to_string(emit_video_byte ? emit_video_byte : 1) << "];" << endl
								 << "extern float path_data[" << to_string(current_path_entry ? current_path_entry : 1) << "][3];" << endl
								 << "extern u32 bitmap_descs[" << to_string(bitmap_descs.size() / 4 ? bitmap_descs.size() / 4 : 1) << "][4];" << endl;

		// Emit sprite forward declarations (frame_func arrays)
		if (!sprite_forward_decls.str().empty())
		{
			context.out_draws_header << endl << "// Sprite frame function forward declarations" << endl
									 << sprite_forward_decls.str();
		}
		
		size_t highest_w = 0;
		size_t highest_h = 0;
		
		for (const Vertex& v : bitmap_sizes)
		{
			if (v.x > highest_w)
			{
				highest_w = v.x;
			}
			
			if (v.y > highest_h)
			{
				highest_h = v.y;
			}
		}
		
		context.constants_header << endl << endl
								 << "#define BITMAP_COUNT " << to_string(current_bitmap) << endl
								 << "#define BITMAP_HIGHEST_W " << to_string(highest_w) << endl
								 << "#define BITMAP_HIGHEST_H " << to_string(highest_h) << endl
								 << "#define VIDEO_HIGHEST_W " << to_string(video_highest_w) << endl
								 << "#define VIDEO_HIGHEST_H " << to_string(video_highest_h) << endl
								 << "#define SWF_USE_NETWORK " << (use_network ? "1" : "0");

		// Add FRAME_COUNT to out.h for ActionCall opcode
		context.out_script_header << endl << endl
								  << "#define FRAME_COUNT " << to_string(next_frame_i);

		// Add FRAME_RATE to out.h for runtime frame timing
		context.out_script_header << endl << endl
								  << "#define FRAME_RATE " << to_string(header.framerate >> 8);

		for (unsigned id : s27_late_init_ids)
		{
			auto it = s27_sprite_def_frame.find(id);
			context.out_script_header << endl << "#define SWFRECOMP_INITDEF_" << id << " "
				<< (it == s27_sprite_def_frame.end() ? std::string("((size_t)-1)") : to_string(it->second));
		}
		context.out_script_header.close();
		context.out_script_defs.close();
		context.out_script_decls.close();
	}
	
	// A tag that gives a character its id, which is the first word of the body.
	static bool definesCharacter(int code)
	{
		switch (code)
		{
			case SWF_TAG_DEFINE_SHAPE: case SWF_TAG_DEFINE_SHAPE_2: case SWF_TAG_DEFINE_SHAPE_3: case SWF_TAG_DEFINE_SHAPE_4:
			case SWF_TAG_DEFINE_MORPH_SHAPE: case SWF_TAG_DEFINE_MORPH_SHAPE_2:
			case SWF_TAG_DEFINE_BITS: case SWF_TAG_DEFINE_BITS_JPEG2: case SWF_TAG_DEFINE_BITS_JPEG3: case SWF_TAG_DEFINE_BITS_JPEG4:
			case SWF_TAG_DEFINE_BITS_LOSSLESS: case SWF_TAG_DEFINE_BITS_LOSSLESS2:
			case SWF_TAG_DEFINE_TEXT: case SWF_TAG_DEFINE_TEXT_2: case SWF_TAG_DEFINE_EDIT_TEXT:
			case SWF_TAG_DEFINE_FONT: case SWF_TAG_DEFINE_FONT_2: case SWF_TAG_DEFINE_FONT_3:
			case SWF_TAG_DEFINE_BUTTON: case SWF_TAG_DEFINE_BUTTON_2: case SWF_TAG_DEFINE_SPRITE:
			case SWF_TAG_DEFINE_SOUND: case SWF_TAG_DEFINE_VIDEO_STREAM:
			case 87: case 91:   // DefineBinaryData, DefineFont4
				return true;
			default:
				return false;
		}
	}

	void SWF::interpretTag(Context& context, SWFTag& tag)
	{
		if (another_frame && tag.code != SWF_TAG_END_TAG)
		{
			// Replace the previous frame's prologue placeholder with its
			// accumulated DoInitAction / ImportAssets calls before
			// closing the frame, then drop a fresh placeholder for the
			// new frame.
			flushFrameInitPrologue(context);
			context.tag_main << "}" << endl << endl
							 << "void frame_" << to_string(next_frame_i) << "(SWFAppContext* app_context)" << endl
							 << "{" << endl;
			writeFrameInitMarker(context);
			next_frame_i += 1;

			another_frame = false;
		}

		// An id that is taken keeps its first definition, whatever the kinds of
		// the two (Flash Player 32, regression/avm1_taken_ids, avm2_taken_ids).
		if (definesCharacter(tag.code) && tag.length >= 2)
		{
			const u16 id = (u16) ((u8) cur_pos[0] | ((u8) cur_pos[1] << 8));
			if (!taken_ids.insert(id).second) return;
		}

		switch (tag.code)
		{
			case SWF_TAG_END_TAG:
			{
				// Flush the per-frame init prologue placeholder before any
				// of the END_TAG epilogue body emissions so the
				// DoInitActions land at the top of the final frame.
				flushFrameInitPrologue(context);
				// Flush pending ENTER_FRAME dispatch (after RemoveObject, before DoAction)
				context.tag_main << "\t" << "tagFlushPendingEnterFrame(app_context);" << endl;
				// Phase 6: drain queued root DoAction scripts before the frame
				// footer (quit_swf / next_frame scheduling). Kind-filtered so
				// Phase 4/5 entries remain owned by their own drain sites.
				// Drain DoAction scripts AND queued unload handlers together in
			// FIFO order. The interleaved order matches Flash's ActionQueue
			// model: a tag-stream-order RemoveObject2 followed by DoAction
			// fires unload first; a DoAction followed by RemoveObject2 fires
			// the script first. (See DEFERRED_CLIP_UNLOAD_PLAN.)
			context.tag_main << "\t" << "if (!catch_up_mode || g_tag_skip_mode) actionDrainAllInPriorityOrder(app_context);" << endl;
				last_queued_script = next_script_i;

				// `another_frame == false` at END_TAG means the SWF has trailing
				// tags after the last ShowFrame: the recompiler opened frame_N to
				// hold them but no ShowFrame ever closed it. Treat this dangling
				// frame as one-shot — run it once and stop, so the trailing tags
				// don't re-execute on each loop back. Mirrors Flash/Ruffle, which
				// run trailing tags only on initial play.
				if (next_frame_i == 1 || !another_frame)
				{
					context.tag_main << "\t" << "quit_swf = 1;" << endl;
				}

				else
				{
					context.tag_main << "\t" << "if (!manual_next_frame && is_playing && !g_tag_skip_mode)" << endl
									 << "\t" << "{" << endl
									 << "\t\t" << "next_frame = 0;" << endl
									 << "\t\t" << "manual_next_frame = 1;" << endl
									 << "\t" << "}" << endl;
				}

				context.tag_main << "}";

				break;
			}

			case SWF_TAG_FRAME_LABEL:
			{
				// Parse null-terminated label string
				const char* label_str = cur_pos;
				std::string label(label_str);
				// next_frame_i has already been incremented when the frame function was opened,
				// so the current frame being built is next_frame_i - 1
				// Use insert to keep first occurrence (Flash uses first label for navigation)
				frame_labels.insert({label, next_frame_i - 1});
				cur_pos += tag.length;

				break;
			}

			case SWF_TAG_SHOW_FRAME:
			{
				// Flush pending ENTER_FRAME dispatch (after RemoveObject, before DoAction)
				context.tag_main << "\t" << "tagFlushPendingEnterFrame(app_context);" << endl;
				// Phase 6: drain queued root DoAction scripts at the ShowFrame
				// boundary. Kind-filtered (AQ_KIND_SCRIPT only) so Phase 4/5
				// CLIP_INIT / CONSTRUCT / REGISTER_CTOR entries continue to
				// drain at the outermost tagPlaceObject2 / tagShowFrame safety
				// drain — preserving the Phase 5 ordering contract.
				// Drain DoAction scripts AND queued unload handlers together in
			// FIFO order. The interleaved order matches Flash's ActionQueue
			// model: a tag-stream-order RemoveObject2 followed by DoAction
			// fires unload first; a DoAction followed by RemoveObject2 fires
			// the script first. (See DEFERRED_CLIP_UNLOAD_PLAN.)
			context.tag_main << "\t" << "if (!catch_up_mode || g_tag_skip_mode) actionDrainAllInPriorityOrder(app_context);" << endl;
				last_queued_script = next_script_i;

				context.tag_main << "\t" << "tagShowFrame(app_context);" << endl;

				another_frame = true;

				break;
			}
			
			case SWF_TAG_DEFINE_BITS:
			{
				size_t new_length = tag.length;

				tag.clearFields();
				tag.setFieldCount(1);

				tag.configureNextField(SWF_FIELD_UI16);

				tag.parseFields(cur_pos);

				u16 char_id = (u16) tag.fields[0].value;
				new_length -= 2;

				// Register bitmap char_id for place-before-define tracking.
				defined_chars.insert(char_id);

				bool have_tables = (jpeg_tables != nullptr && jpeg_tables_size >= 2);

				// Strip an erroneous leading EOI+SOI (or bare SOI) from the payload
				// — matches Ruffle's glue_tables_to_jpeg behavior of stripping
				// jpeg_data[..2] when tables are present. When tables are absent
				// we only strip the erroneous EOI of FF D9 FF D8; the SOI must
				// stay to mark a valid standalone JPEG.
				if (new_length >= 4 &&
					(u8) cur_pos[0] == 0xFF &&
					(u8) cur_pos[1] == 0xD9 &&
					(u8) cur_pos[2] == 0xFF &&
					(u8) cur_pos[3] == 0xD8)
				{
					if (have_tables) { cur_pos += 4; new_length -= 4; }
					else             { cur_pos += 2; new_length -= 2; }
				}
				else if (have_tables && new_length >= 2 &&
						 (u8) cur_pos[0] == 0xFF && (u8) cur_pos[1] == 0xD8)
				{
					cur_pos += 2;
					new_length -= 2;
				}

				// Build a writable JPEG buffer. With tables: glue tables + data.
				// Without tables: treat data as self-contained. Reserve +2 bytes
				// of slack so appendTrailingEoiIfMissing can append in place.
				size_t prefix_size = have_tables ? jpeg_tables_size : 0;
				size_t jpeg_data_size = new_length + prefix_size;
				size_t jpeg_data_cap = jpeg_data_size + 2;
				u8* jpeg_data = new u8[jpeg_data_cap];

				if (have_tables)
				{
					for (size_t i = 0; i < jpeg_tables_size; ++i)
					{
						jpeg_data[i] = jpeg_tables[i];
					}
				}
				else
				{
					fprintf(stderr, "DefineBits char_id=%u: no JPEGTables available, decoding as self-contained JPEG.\n", char_id);
				}

				for (size_t i = 0; i < new_length; ++i)
				{
					jpeg_data[prefix_size + i] = (u8) cur_pos[i];
				}

				// Splice mid-stream FF D9 FF D8, then ensure trailing FF D9.
				stripInvalidJpegMarkers(jpeg_data, jpeg_data_size);
				appendTrailingEoiIfMissing(jpeg_data, jpeg_data_size, jpeg_data_cap);

				int w;
				int h;
				int comp;
				// s27: Flash-faithful decode (IJG ISLOW + DCT-scaled chroma), stb fallback.
				comp = 3;
				u8* decompressed = decodeJpegRgb(jpeg_data, jpeg_data_size, &w, &h, "DefineBits");

				if (decompressed == nullptr)
				{
					delete[] jpeg_data;
					EXC_ARG("DefineBits char_id=%u: stbi_load_from_memory failed.\n", char_id);
				}
				
				Vertex v;
				v.x = w;
				v.y = h;
				
				bitmap_sizes.push_back(v);
				
				size_t bitmap_start = current_bitmap_pixel;
				
				for (size_t i = 0; i < 3*w*h; i += 3)
				{
					payloadSink(bitmap_data) << std::hex << std::uppercase << std::setw(2)
								<< "\t0x" << (u32) decompressed[i] << "," << endl
								<< "\t0x" << (u32) decompressed[i + 1] << "," << endl
								<< "\t0x" << (u32) decompressed[i + 2] << "," << endl
								<< "\t0xFF," << endl;
					
					current_bitmap_pixel += 1;
				}
				
				char_id_to_bitmap_id[char_id] = current_bitmap;
				
				// Same four numbers as the defineBitmap call below, kept as
				// static data so a LOADED CHILD's bitmaps can be declared to
				// the renderer before its tagInit ever runs (see swf.hpp).
				recordBitmapDesc(current_bitmap, 4*bitmap_start,
				                 4*(current_bitmap_pixel - bitmap_start),
				                 (size_t) w, (size_t) h);
				
				// Dropped for an AS3 SWF under skip_avm1_payload: bitmap_data
				// is not emitted then, and tagInit — the only caller of
				// defineBitmap — is never reached on the AVM2 path.
				if (emitPayloadRef())
				{
					tag_init << endl
							 << "\tdefineBitmap(bitmap_data, "
							 << to_string(4*bitmap_start) << ", "
							 << to_string(4*(current_bitmap_pixel - bitmap_start)) << ", "
							 << to_string(w) << ", "
							 << to_string(h) << ", "
							 << charId(char_id)
							 << ");";
					tag_init << endl
							 << "\tdefineBitmapNoAlpha(" << charId(char_id) << ");";
				}
				
				current_bitmap += 1;

				stbi_image_free(decompressed);
				delete[] jpeg_data;

				cur_pos += new_length;

				break;
			}

			case SWF_TAG_DEFINE_BITS_JPEG2:
			{
				size_t new_length = tag.length;

				tag.clearFields();
				tag.setFieldCount(1);

				tag.configureNextField(SWF_FIELD_UI16);

				tag.parseFields(cur_pos);

				u16 char_id = (u16) tag.fields[0].value;
				new_length -= 2;

				// Register bitmap char_id for place-before-define tracking.
				defined_chars.insert(char_id);

				// SWF8+ DefineBitsJPEG2 can hold PNG or GIF data per the spec.
				JpegTagFormat fmt = detectImageFormat((const unsigned char*) cur_pos, new_length);

				int w = 0, h = 0, comp = 0;
				u8* decompressed = nullptr;
				u8* work_buf = nullptr;        // writable JPEG buffer (heap-owned)
				int decoded_channels = 3;      // 3 for JPEG (we synth alpha), 4 for PNG/GIF

				if (fmt == JpegTagFormat::Jpeg)
				{
					// Copy into a writable buffer with +2 bytes of slack for trailing-EOI.
					size_t cap = new_length + 2;
					work_buf = new u8[cap];
					memcpy(work_buf, cur_pos, new_length);
					size_t len = new_length;

					stripInvalidJpegMarkers(work_buf, len);
					appendTrailingEoiIfMissing(work_buf, len, cap);

					decompressed = decodeJpegRgb(work_buf, len, &w, &h, "DefineBitsJPEG2/3/4");  // s27: Flash-faithful, stb fallback
					comp = 3;
					if (decompressed == nullptr)
					{
						delete[] work_buf;
						EXC_ARG("DefineBitsJPEG2 char_id=%u: stbi_load_from_memory failed.\n", char_id);
					}
				}
				else if (fmt == JpegTagFormat::Png || fmt == JpegTagFormat::Gif)
				{
					fprintf(stderr, "DefineBitsJPEG2 char_id=%u: %s data; decoding with stb_image.\n",
							char_id, fmt == JpegTagFormat::Png ? "PNG" : "GIF");
					decompressed = stbi_load_from_memory((const u8*) cur_pos, (int) new_length, &w, &h, &comp, 4);
					decoded_channels = 4;
					if (decompressed == nullptr)
					{
						EXC_ARG("DefineBitsJPEG2 char_id=%u: stbi_load_from_memory failed on PNG/GIF.\n", char_id);
					}
				}
				else
				{
					EXC_ARG("DefineBitsJPEG2 char_id=%u: unknown image format (magic bytes do not match JPEG/PNG/GIF).\n", char_id);
				}

				Vertex v;
				v.x = w;
				v.y = h;

				bitmap_sizes.push_back(v);

				size_t bitmap_start = current_bitmap_pixel;

				bool translucent = false;
				for (size_t i = 0; i < (size_t)(w * h); ++i)
				{
					const u8* px = decompressed + (size_t) i * decoded_channels;
					u8 a = (decoded_channels == 4) ? px[3] : 0xFF;
					translucent |= a != 0xFF;
					// A PNG or GIF is straight; bitmap_data is premultiplied (straight_level).
					payloadSink(bitmap_data) << std::hex << std::uppercase << std::setw(2)
								<< "\t0x" << straight_level(px[0], a) << "," << endl
								<< "\t0x" << straight_level(px[1], a) << "," << endl
								<< "\t0x" << straight_level(px[2], a) << "," << endl
								<< "\t0x" << (u32) a << "," << endl;

					current_bitmap_pixel += 1;
				}

				char_id_to_bitmap_id[char_id] = current_bitmap;

				// Same four numbers as the defineBitmap call below, kept as
				// static data so a LOADED CHILD's bitmaps can be declared to
				// the renderer before its tagInit ever runs (see swf.hpp).
				recordBitmapDesc(current_bitmap, 4*bitmap_start,
				                 4*(current_bitmap_pixel - bitmap_start),
				                 (size_t) w, (size_t) h);

				// Dropped for an AS3 SWF under skip_avm1_payload: bitmap_data
				// is not emitted then, and tagInit — the only caller of
				// defineBitmap — is never reached on the AVM2 path.
				if (emitPayloadRef())
				{
					tag_init << endl
							 << "\tdefineBitmap(bitmap_data, "
							 << to_string(4*bitmap_start) << ", "
							 << to_string(4*(current_bitmap_pixel - bitmap_start)) << ", "
							 << to_string(w) << ", "
							 << to_string(h) << ", "
							 << charId(char_id)
							 << ");";
					if (!translucent)
						tag_init << endl
								 << "\tdefineBitmapNoAlpha(" << charId(char_id) << ");";
				}

				current_bitmap += 1;

				stbi_image_free(decompressed);
				if (work_buf != nullptr) delete[] work_buf;

				cur_pos += new_length;

				break;
			}

			case SWF_TAG_DEFINE_BITS_JPEG3:
			case SWF_TAG_DEFINE_BITS_JPEG4:
			{
				bool is_jpeg4 = (tag.code == SWF_TAG_DEFINE_BITS_JPEG4);
				size_t new_length = tag.length;

				tag.clearFields();
				tag.setFieldCount(1);

				tag.configureNextField(SWF_FIELD_UI16);

				tag.parseFields(cur_pos);

				u16 char_id = (u16) tag.fields[0].value;
				new_length -= 2;

				// Register bitmap char_id for place-before-define tracking.
				defined_chars.insert(char_id);

				tag.clearFields();
				tag.setFieldCount(1);

				tag.configureNextField(SWF_FIELD_UI32);

				tag.parseFields(cur_pos);

				u32 alpha_data_offset = (u32) tag.fields[0].value;
				new_length -= 4;

				// JPEG4 has an extra UI16 deblocking filter parameter (ignored)
				if (is_jpeg4)
				{
					tag.clearFields();
					tag.setFieldCount(1);
					tag.configureNextField(SWF_FIELD_UI16);
					tag.parseFields(cur_pos);
					// deblockParam (FIXED8) - parsed and discarded
					new_length -= 2;
				}

				// JPEG data is alpha_data_offset bytes; alpha data follows.
				const u8* jpeg_src = (const u8*) cur_pos;
				size_t jpeg_len = alpha_data_offset;

				JpegTagFormat fmt = detectImageFormat(jpeg_src, jpeg_len);
				const char* tag_name = is_jpeg4 ? "DefineBitsJPEG4" : "DefineBitsJPEG3";

				int w = 0, h = 0, comp = 0;
				u8* decompressed = nullptr;
				u8* work_buf = nullptr;
				int decoded_channels = 3;

				if (fmt == JpegTagFormat::Jpeg)
				{
					size_t cap = jpeg_len + 2;
					work_buf = new u8[cap];
					memcpy(work_buf, jpeg_src, jpeg_len);
					size_t len = jpeg_len;

					stripInvalidJpegMarkers(work_buf, len);
					appendTrailingEoiIfMissing(work_buf, len, cap);

					decompressed = decodeJpegRgb(work_buf, len, &w, &h, "DefineBitsJPEG2/3/4");  // s27: Flash-faithful, stb fallback
					comp = 3;
					if (decompressed == nullptr)
					{
						delete[] work_buf;
						EXC_ARG((std::string(tag_name) + " char_id=%u: stbi_load_from_memory failed.\n").c_str(), char_id);
					}
				}
				else if (fmt == JpegTagFormat::Png || fmt == JpegTagFormat::Gif)
				{
					fprintf(stderr, "%s char_id=%u: %s data (alpha section ignored).\n",
							tag_name, char_id, fmt == JpegTagFormat::Png ? "PNG" : "GIF");
					decompressed = stbi_load_from_memory(jpeg_src, (int) jpeg_len, &w, &h, &comp, 4);
					decoded_channels = 4;
					if (decompressed == nullptr)
					{
						EXC_ARG((std::string(tag_name) + " char_id=%u: stbi_load_from_memory failed on PNG/GIF.\n").c_str(), char_id);
					}
				}
				else
				{
					EXC_ARG((std::string(tag_name) + " char_id=%u: unknown image format.\n").c_str(), char_id);
				}

				// Decompress zlib alpha data — only for true JPEG content.
				u8* alpha_data = nullptr;
				bool have_alpha = (fmt == JpegTagFormat::Jpeg);
				if (have_alpha)
				{
					char* alpha_compressed = cur_pos + alpha_data_offset;
					size_t alpha_compressed_len = new_length - alpha_data_offset;

					uLongf alpha_size = (uLongf)(w * h);
					alpha_data = new u8[alpha_size];

					int zresult = uncompress(alpha_data, &alpha_size,
					                         (const Bytef*) alpha_compressed, (uLong) alpha_compressed_len);

					if (zresult != Z_OK)
					{
						stbi_image_free(decompressed);
						delete[] alpha_data;
						if (work_buf != nullptr) delete[] work_buf;
						fprintf(stderr, "%s char_id=%u: ZLIB alpha decompression failed (code %d).\n",
								tag_name, char_id, zresult);
						throw std::exception();
					}
				}

				Vertex v;
				v.x = w;
				v.y = h;

				bitmap_sizes.push_back(v);

				size_t bitmap_start = current_bitmap_pixel;

				for (size_t i = 0; i < (size_t)(w * h); i++)
				{
					const u8* px = decompressed + i * (size_t) decoded_channels;
					u8 a;
					if (have_alpha)            a = alpha_data[i];
					else if (decoded_channels == 4) a = px[3];
					else                       a = 0xFF;

					// bitmap_data holds premultiplied levels, as Flash keeps them. The
					// colour of a JPEG with an alpha plane is premultiplied, and Flash
					// clamps it to the alpha (Ruffle decode_define_bits_jpeg). A PNG or GIF
					// is straight (straight_level).
					u32 c0 = px[0], c1 = px[1], c2 = px[2];
					if (have_alpha)
					{
						if (c0 > a) c0 = a;
						if (c1 > a) c1 = a;
						if (c2 > a) c2 = a;
					}
					else
					{
						c0 = straight_level(c0, a);
						c1 = straight_level(c1, a);
						c2 = straight_level(c2, a);
					}

					payloadSink(bitmap_data) << std::hex << std::uppercase << std::setw(2)
								<< "\t0x" << c0 << "," << endl
								<< "\t0x" << c1 << "," << endl
								<< "\t0x" << c2 << "," << endl
								<< "\t0x" << (u32) a << "," << endl;

					current_bitmap_pixel += 1;
				}

				char_id_to_bitmap_id[char_id] = current_bitmap;

				// Same four numbers as the defineBitmap call below, kept as
				// static data so a LOADED CHILD's bitmaps can be declared to
				// the renderer before its tagInit ever runs (see swf.hpp).
				recordBitmapDesc(current_bitmap, 4*bitmap_start,
				                 4*(current_bitmap_pixel - bitmap_start),
				                 (size_t) w, (size_t) h);

				// Dropped for an AS3 SWF under skip_avm1_payload: bitmap_data
				// is not emitted then, and tagInit — the only caller of
				// defineBitmap — is never reached on the AVM2 path.
				if (emitPayloadRef())
				{
					tag_init << endl
							 << "\tdefineBitmap(bitmap_data, "
							 << to_string(4*bitmap_start) << ", "
							 << to_string(4*(current_bitmap_pixel - bitmap_start)) << ", "
							 << to_string(w) << ", "
							 << to_string(h) << ", "
							 << charId(char_id)
							 << ");";
				}

				current_bitmap += 1;

				stbi_image_free(decompressed);
				if (alpha_data != nullptr) delete[] alpha_data;
				if (work_buf != nullptr) delete[] work_buf;

				cur_pos += new_length;

				break;
			}

			case SWF_TAG_JPEG_TABLES:
			{
				// Allow a later non-empty JPEGTables to supersede an earlier
				// degenerate one (length < 2). A real duplicate is still an error.
				if (jpeg_tables != nullptr && jpeg_tables_size > 0)
				{
					EXC("More than one JPEGTables tag detected.\n");
				}

				size_t new_length = tag.length;

				// Degenerate / empty JPEGTables (Castle_Hero has one with length=0).
				// Leave tables null; DefineBits will fall back to self-contained decode.
				if (new_length < 2)
				{
					fprintf(stderr, "JPEGTables: empty tag (length=%zu); treating as no tables.\n", new_length);
					if (jpeg_tables == nullptr) { jpeg_tables_size = 0; }
					cur_pos += new_length;
					break;
				}

				if ((u8) cur_pos[0] == 0xFF &&
					(u8) cur_pos[1] == 0xD9 &&
					(u8) cur_pos[2] == 0xFF &&
					(u8) cur_pos[3] == 0xD8)
				{
					cur_pos += 2;
					new_length -= 2;
				}

				if (new_length < 2)
				{
					// Was just "FF D9 FF D8" with nothing useful — same fallback.
					fprintf(stderr, "JPEGTables: only erroneous EOI+SOI present; treating as no tables.\n");
					if (jpeg_tables == nullptr) { jpeg_tables_size = 0; }
					cur_pos += new_length;
					break;
				}

				// Free any prior degenerate-empty tables before replacing.
				if (jpeg_tables != nullptr) { delete[] jpeg_tables; jpeg_tables = nullptr; }

				jpeg_tables = new u8[new_length - 2];
				jpeg_tables_size = new_length - 2;

				for (size_t i = 0; i < new_length - 2; ++i)
				{
					jpeg_tables[i] = cur_pos[i];
				}

				// Strip any mid-stream FF D9 FF D8 within the tables prelude
				// (rare, but the same defect documented for DefineBits payloads
				// could in principle appear here too).
				stripInvalidJpegMarkers(jpeg_tables, jpeg_tables_size);

				cur_pos += new_length;

				break;
			}
			
			case SWF_TAG_DEFINE_BITS_LOSSLESS:
			{
				size_t tag_start_remaining = tag.length;

				tag.clearFields();
				tag.setFieldCount(1);

				tag.configureNextField(SWF_FIELD_UI16);

				tag.parseFields(cur_pos);

				u16 char_id = (u16) tag.fields[0].value;
				tag_start_remaining -= 2;

				// Register lossless bitmap char_id for place-before-define tracking.
				defined_chars.insert(char_id);

				tag.clearFields();
				tag.setFieldCount(3);

				tag.configureNextField(SWF_FIELD_UI8);
				tag.configureNextField(SWF_FIELD_UI16);
				tag.configureNextField(SWF_FIELD_UI16);

				tag.parseFields(cur_pos);

				u8 bitmap_format = (u8) tag.fields[0].value;
				u16 w = (u16) tag.fields[1].value;
				u16 h = (u16) tag.fields[2].value;
				tag_start_remaining -= 5;

				if (w > 8192 || h > 8192)
				{
					fprintf(stderr, "DefineBitsLossless dimensions too large (%dx%d, max 8192x8192).\n", w, h);
					throw std::exception();
				}

				// Decode per-format. All paths emit 4-byte RGBA per pixel into
				// `bitmap_data` and bump `current_bitmap_pixel` once per pixel.
				size_t expected_size = 0;
				const u8* zlib_src = (const u8*) cur_pos;
				size_t zlib_src_size = tag_start_remaining;
				u16 num_colors = 0;

				switch (bitmap_format)
				{
					case 3:
						// ColorMap8: BitmapColorTableSize (UI8) precedes zlib data.
						if (tag_start_remaining < 1)
						{
							EXC_ARG("DefineBitsLossless format 3: missing color table size byte (char_id=%u).\n", char_id);
						}
						num_colors = (u16)((u8) cur_pos[0]) + 1;
						zlib_src += 1;
						zlib_src_size -= 1;
						// palette (num_colors * 3) + indexed pixels (row-padded to 4).
						expected_size = (size_t) num_colors * 3
									  + (size_t)(((size_t) w + 3) & ~(size_t) 3) * h;
						break;

					case 4:
						// Rgb15: 2 bytes per pixel, rows padded to 4 bytes.
						expected_size = (size_t)(((size_t) w * 2 + 3) & ~(size_t) 3) * h;
						break;

					case 5:
						expected_size = (size_t) w * h * 4;
						break;

					default:
						EXC_ARG("DefineBitsLossless format %d not supported.\n", bitmap_format);
				}

				// Remaining data is ZLIB-compressed pixel data
				uLongf uncompressed_size = (uLongf) expected_size;
				u8* uncompressed = new u8[uncompressed_size];

				int zresult = uncompress(uncompressed, &uncompressed_size,
				                         (const Bytef*) zlib_src, (uLong) zlib_src_size);

				if (zresult != Z_OK)
				{
					delete[] uncompressed;
					EXC_ARG("DefineBitsLossless: ZLIB decompression failed (code %d).\n", zresult);
				}

				Vertex v;
				v.x = w;
				v.y = h;

				bitmap_sizes.push_back(v);

				size_t bitmap_start = current_bitmap_pixel;

				switch (bitmap_format)
				{
					case 3:
					{
						// ColorMap8 (Lossless1): out-of-range index → black.
						size_t row_stride = ((size_t) w + 3) & ~(size_t) 3;
						const u8* palette = uncompressed;
						const u8* pixels = uncompressed + (size_t) num_colors * 3;
						for (size_t y = 0; y < (size_t) h; ++y)
						{
							for (size_t x = 0; x < (size_t) w; ++x)
							{
								u8 idx = pixels[y * row_stride + x];
								u8 r = 0, g = 0, b = 0;
								if (idx < num_colors)
								{
									r = palette[(size_t) idx * 3 + 0];
									g = palette[(size_t) idx * 3 + 1];
									b = palette[(size_t) idx * 3 + 2];
								}
								payloadSink(bitmap_data) << std::hex << std::uppercase << std::setw(2)
											<< "\t0x" << (u32) r << "," << endl
											<< "\t0x" << (u32) g << "," << endl
											<< "\t0x" << (u32) b << "," << endl
											<< "\t0xFF," << endl;
								current_bitmap_pixel += 1;
							}
						}
						break;
					}

					case 4:
					{
						// Rgb15 (Lossless1): big-endian u16, 1pad/5R/5G/5B, widened by rgb15ToRgb.
						size_t row_stride = ((size_t) w * 2 + 3) & ~(size_t) 3;
						for (size_t y = 0; y < (size_t) h; ++y)
						{
							for (size_t x = 0; x < (size_t) w; ++x)
							{
								u8 hi = uncompressed[y * row_stride + x * 2 + 0];
								u8 lo = uncompressed[y * row_stride + x * 2 + 1];
								u16 px = ((u16) hi << 8) | (u16) lo;
								u8 r5 = (px >> 10) & 0x1F;
								u8 g5 = (px >> 5) & 0x1F;
								u8 b5 = px & 0x1F;
								u8 r = rgb15ToRgb(r5, 0), g = rgb15ToRgb(g5, 1), b = rgb15ToRgb(b5, 0);
								payloadSink(bitmap_data) << std::hex << std::uppercase << std::setw(2)
											<< "\t0x" << (u32) r << "," << endl
											<< "\t0x" << (u32) g << "," << endl
											<< "\t0x" << (u32) b << "," << endl
											<< "\t0xFF," << endl;
								current_bitmap_pixel += 1;
							}
						}
						break;
					}

					case 5:
					default:
					{
						// PIX24 = [0x00_padding, R, G, B] per pixel
						for (size_t i = 0; i < (size_t)(w * h * 4); i += 4)
						{
							payloadSink(bitmap_data) << std::hex << std::uppercase << std::setw(2)
										<< "\t0x" << (u32) uncompressed[i + 1] << "," << endl
										<< "\t0x" << (u32) uncompressed[i + 2] << "," << endl
										<< "\t0x" << (u32) uncompressed[i + 3] << "," << endl
										<< "\t0xFF," << endl;

							current_bitmap_pixel += 1;
						}
						break;
					}
				}

				delete[] uncompressed;

				char_id_to_bitmap_id[char_id] = current_bitmap;

				// Same four numbers as the defineBitmap call below, kept as
				// static data so a LOADED CHILD's bitmaps can be declared to
				// the renderer before its tagInit ever runs (see swf.hpp).
				recordBitmapDesc(current_bitmap, 4*bitmap_start,
				                 4*(current_bitmap_pixel - bitmap_start),
				                 (size_t) w, (size_t) h);

				// Dropped for an AS3 SWF under skip_avm1_payload: bitmap_data
				// is not emitted then, and tagInit — the only caller of
				// defineBitmap — is never reached on the AVM2 path.
				if (emitPayloadRef())
				{
					tag_init << endl
							 << "\tdefineBitmap(bitmap_data, "
							 << to_string(4*bitmap_start) << ", "
							 << to_string(4*(current_bitmap_pixel - bitmap_start)) << ", "
							 << to_string(w) << ", "
							 << to_string(h) << ", "
							 << charId(char_id)
							 << ");";
					tag_init << endl
							 << "\tdefineBitmapNoAlpha(" << charId(char_id) << ");";
				}

				current_bitmap += 1;

				cur_pos += tag_start_remaining;

				break;
			}

			case SWF_TAG_DEFINE_BITS_LOSSLESS2:
			{
				size_t tag_start_remaining = tag.length;

				tag.clearFields();
				tag.setFieldCount(1);

				tag.configureNextField(SWF_FIELD_UI16);

				tag.parseFields(cur_pos);

				u16 char_id = (u16) tag.fields[0].value;
				tag_start_remaining -= 2;

				// Register lossless bitmap char_id for place-before-define tracking.
				defined_chars.insert(char_id);

				tag.clearFields();
				tag.setFieldCount(3);

				tag.configureNextField(SWF_FIELD_UI8);
				tag.configureNextField(SWF_FIELD_UI16);
				tag.configureNextField(SWF_FIELD_UI16);

				tag.parseFields(cur_pos);

				u8 bitmap_format = (u8) tag.fields[0].value;
				u16 w = (u16) tag.fields[1].value;
				u16 h = (u16) tag.fields[2].value;
				tag_start_remaining -= 5;

				if (w > 8192 || h > 8192)
				{
					fprintf(stderr, "DefineBitsLossless2 dimensions too large (%dx%d, max 8192x8192).\n", w, h);
					throw std::exception();
				}

				// Decode per-format. All paths emit 4-byte RGBA per pixel.
				// Format 4 (Rgb15) is nominally invalid in DefineBitsLossless2 per
				// SWF19, but Flash Player displays it anyway — and so does Ruffle
				// (swf/src/read.rs `4 => BitmapFormat::Rgb15` with the "Despite the
				// SWF19 specs stating otherwise" comment, ruffle-rs/ruffle#24431).
				// Decode it exactly like Lossless1 Rgb15, with opaque alpha.
				size_t expected_size = 0;
				const u8* zlib_src = (const u8*) cur_pos;
				size_t zlib_src_size = tag_start_remaining;
				u16 num_colors = 0;
				// No format sets this any more (format 4 decodes for real now); the
				// placeholder path below is kept as a defensive fallback.
				bool emit_transparent_placeholder = false;

				switch (bitmap_format)
				{
					case 3:
						// ColorMap8 (alpha): BitmapColorTableSize (UI8) precedes zlib data.
						if (tag_start_remaining < 1)
						{
							EXC_ARG("DefineBitsLossless2 format 3: missing color table size byte (char_id=%u).\n", char_id);
						}
						num_colors = (u16)((u8) cur_pos[0]) + 1;
						zlib_src += 1;
						zlib_src_size -= 1;
						// palette (num_colors * 4 RGBA) + indexed pixels (row-padded to 4).
						expected_size = (size_t) num_colors * 4
									  + (size_t)(((size_t) w + 3) & ~(size_t) 3) * h;
						break;

					case 4:
						// Rgb15: big-endian u16 per pixel, rows padded to 4 bytes.
						expected_size = (size_t)(((size_t) w * 2 + 3) & ~(size_t) 3) * h;
						break;

					case 5:
						expected_size = (size_t) w * h * 4;
						break;

					default:
						EXC_ARG("DefineBitsLossless2 format %d not supported.\n", bitmap_format);
				}

				u8* uncompressed = NULL;
				if (!emit_transparent_placeholder)
				{
					uLongf cap = (uLongf) expected_size;
					uLongf uncompressed_size = 0;
					int zresult = Z_BUF_ERROR;

					// Real format-4 tags are RETAGGED, not re-encoded: the upstream
					// fixture visual/define_bits_lossless2_rgb15 was made in JPEXS by
					// flipping a format-5 tag's type byte, so its stream inflates to
					// w*h*4 = 10000 bytes while the Rgb15 pixel array only needs 5000.
					// Ruffle inflates the whole stream and then slices, so grow the
					// buffer on Z_BUF_ERROR and ignore the trailing bytes. Formats 3
					// and 5 keep the strict exact-size behavior.
					for (int attempt = 0; attempt < 8; ++attempt)
					{
						uncompressed = new u8[cap];
						uncompressed_size = cap;
						zresult = uncompress(uncompressed, &uncompressed_size,
						                     (const Bytef*) zlib_src, (uLong) zlib_src_size);
						if (zresult != Z_BUF_ERROR || bitmap_format != 4) break;
						delete[] uncompressed;
						uncompressed = NULL;
						cap *= 2;
					}

					if (zresult != Z_OK || uncompressed_size < (uLongf) expected_size)
					{
						delete[] uncompressed;
						EXC_ARG("DefineBitsLossless2: ZLIB decompression failed (code %d).\n", zresult);
					}
				}

				Vertex v;
				v.x = w;
				v.y = h;

				bitmap_sizes.push_back(v);

				size_t bitmap_start = current_bitmap_pixel;

				if (emit_transparent_placeholder)
				{
					for (size_t i = 0; i < (size_t) w * (size_t) h; ++i)
					{
						payloadSink(bitmap_data) << "\t0x0," << endl
									<< "\t0x0," << endl
									<< "\t0x0," << endl
									<< "\t0x0," << endl;
						current_bitmap_pixel += 1;
					}
				}
				else
				{
					switch (bitmap_format)
					{
						case 3:
						{
							// ColorMap8 (alpha): palette is num_colors * 4 RGBA,
							// premultiplied like the table;
							// out-of-range index → fully transparent.
							size_t row_stride = ((size_t) w + 3) & ~(size_t) 3;
							const u8* palette = uncompressed;
							const u8* pixels = uncompressed + (size_t) num_colors * 4;
							for (size_t y = 0; y < (size_t) h; ++y)
							{
								for (size_t x = 0; x < (size_t) w; ++x)
								{
									u8 idx = pixels[y * row_stride + x];
									u8 r = 0, g = 0, b = 0, a = 0;
									if (idx < num_colors)
									{
										r = palette[(size_t) idx * 4 + 0];
										g = palette[(size_t) idx * 4 + 1];
										b = palette[(size_t) idx * 4 + 2];
										a = palette[(size_t) idx * 4 + 3];
									}
									payloadSink(bitmap_data) << std::hex << std::uppercase << std::setw(2)
												<< "\t0x" << (u32) r << "," << endl
												<< "\t0x" << (u32) g << "," << endl
												<< "\t0x" << (u32) b << "," << endl
												<< "\t0x" << (u32) a << "," << endl;
									current_bitmap_pixel += 1;
								}
							}
							break;
						}

						case 4:
						{
							// Rgb15 inside DefineBitsLossless2: identical layout to
							// the Lossless1 Rgb15 branch above (big-endian u16,
							// 1pad/5R/5G/5B, widened by rgb15ToRgb), alpha forced
							// opaque — Ruffle's decode_define_bits_lossless takes
							// the same Rgb15 arm for BOTH tag versions.
							size_t row_stride = ((size_t) w * 2 + 3) & ~(size_t) 3;
							for (size_t y = 0; y < (size_t) h; ++y)
							{
								for (size_t x = 0; x < (size_t) w; ++x)
								{
									u8 hi = uncompressed[y * row_stride + x * 2 + 0];
									u8 lo = uncompressed[y * row_stride + x * 2 + 1];
									u16 px = ((u16) hi << 8) | (u16) lo;
									u8 r5 = (px >> 10) & 0x1F;
									u8 g5 = (px >> 5) & 0x1F;
									u8 b5 = px & 0x1F;
									u8 r = rgb15ToRgb(r5, 0), g = rgb15ToRgb(g5, 1), b = rgb15ToRgb(b5, 0);
									payloadSink(bitmap_data) << std::hex << std::uppercase << std::setw(2)
												<< "\t0x" << (u32) r << "," << endl
												<< "\t0x" << (u32) g << "," << endl
												<< "\t0x" << (u32) b << "," << endl
												<< "\t0xFF," << endl;
									current_bitmap_pixel += 1;
								}
							}
							break;
						}

						case 5:
						default:
						{
							// ALPHACOLORMAPDATA/ALPHARGB = [A, R, G, B] per pixel,
							// premultiplied like the table
							for (size_t i = 0; i < (size_t)(w * h * 4); i += 4)
							{
								payloadSink(bitmap_data) << std::hex << std::uppercase << std::setw(2)
											<< "\t0x" << (u32) uncompressed[i + 1] << "," << endl
											<< "\t0x" << (u32) uncompressed[i + 2] << "," << endl
											<< "\t0x" << (u32) uncompressed[i + 3] << "," << endl
											<< "\t0x" << (u32) uncompressed[i + 0] << "," << endl;

								current_bitmap_pixel += 1;
							}
							break;
						}
					}
				}

				delete[] uncompressed;

				char_id_to_bitmap_id[char_id] = current_bitmap;

				// Same four numbers as the defineBitmap call below, kept as
				// static data so a LOADED CHILD's bitmaps can be declared to
				// the renderer before its tagInit ever runs (see swf.hpp).
				recordBitmapDesc(current_bitmap, 4*bitmap_start,
				                 4*(current_bitmap_pixel - bitmap_start),
				                 (size_t) w, (size_t) h);

				// Dropped for an AS3 SWF under skip_avm1_payload: bitmap_data
				// is not emitted then, and tagInit — the only caller of
				// defineBitmap — is never reached on the AVM2 path.
				if (emitPayloadRef())
				{
					tag_init << endl
							 << "\tdefineBitmap(bitmap_data, "
							 << to_string(4*bitmap_start) << ", "
							 << to_string(4*(current_bitmap_pixel - bitmap_start)) << ", "
							 << to_string(w) << ", "
							 << to_string(h) << ", "
							 << charId(char_id)
							 << ");";
				}

				current_bitmap += 1;

				cur_pos += tag_start_remaining;

				break;
			}

			case SWF_TAG_DEFINE_SOUND:
			{
				// DefineSound: SoundId(UI16), Flags(UI8), SampleCount(UI32), SoundData(bytes)
				tag.setFieldCount(3);
				tag.configureNextField(SWF_FIELD_UI16);
				tag.configureNextField(SWF_FIELD_UI8);
				tag.configureNextField(SWF_FIELD_UI32, 32);
				tag.parseFields(cur_pos);

				u16 sound_id = (u16) tag.fields[0].value;
				u8 flags = (u8) tag.fields[1].value;
				u32 sample_count = (u32) tag.fields[2].value;

				// Register sound char_id for place-before-define tracking.
				defined_chars.insert(sound_id);

				u8 format = (flags >> 4) & 0x0F;
				u8 rate = (flags >> 2) & 0x03;
				u8 sample_size = (flags >> 1) & 0x01;
				u8 stereo = flags & 0x01;

				size_t sound_header_size = 2 + 1 + 4;
				size_t data_size = tag.length - sound_header_size;
				size_t data_offset = current_sound_byte;

				for (size_t i = 0; i < data_size; ++i)
				{
					payloadSink(sound_data) << "\t0x" << std::hex << std::uppercase << std::setw(2) << std::setfill('0')
							   << (u32)(u8)cur_pos[i] << "," << std::dec << endl;
				}
				current_sound_byte += data_size;
				cur_pos += data_size;

				// Dropped for an AS3 SWF under skip_avm1_payload (sound_data
				// is not emitted; AVM2 reads snd_N_bytes in abc_timeline.c).
				if (emitPayloadRef())
				{
					tag_init << endl << "\ttagDefineSound(app_context, "
							 << charId(sound_id) << ", "
							 << to_string(format) << ", "
							 << to_string(rate) << ", "
							 << to_string(sample_size) << ", "
							 << to_string(stereo) << ", "
							 << to_string(sample_count) << ", "
							 << "sound_data + " << to_string(data_offset) << ", "
							 << to_string(data_size) << ");";
				}

				break;
			}

			case SWF_TAG_START_SOUND:
			{
				tag.setFieldCount(1);
				tag.configureNextField(SWF_FIELD_UI16);
				tag.parseFields(cur_pos);

				u16 sound_id = (u16) tag.fields[0].value;

				tag.clearFields();
				tag.setFieldCount(1);
				tag.configureNextField(SWF_FIELD_UI8);
				tag.parseFields(cur_pos);

				u8 si_flags = (u8) tag.fields[0].value;
				bool sync_stop = (si_flags & 0x20) != 0;
				bool has_envelope = (si_flags & 0x08) != 0;
				bool has_loops = (si_flags & 0x04) != 0;
				bool has_out_point = (si_flags & 0x02) != 0;
				bool has_in_point = (si_flags & 0x01) != 0;

				u32 in_point = 0, out_point = 0, loop_count = 0;

				if (has_in_point)
				{
					tag.clearFields();
					tag.setFieldCount(1);
					tag.configureNextField(SWF_FIELD_UI32, 32);
					tag.parseFields(cur_pos);
					in_point = (u32) tag.fields[0].value;
				}
				if (has_out_point)
				{
					tag.clearFields();
					tag.setFieldCount(1);
					tag.configureNextField(SWF_FIELD_UI32, 32);
					tag.parseFields(cur_pos);
					out_point = (u32) tag.fields[0].value;
				}
				if (has_loops)
				{
					tag.clearFields();
					tag.setFieldCount(1);
					tag.configureNextField(SWF_FIELD_UI16);
					tag.parseFields(cur_pos);
					loop_count = (u32)(u16) tag.fields[0].value;
				}
				if (has_envelope)
				{
					tag.clearFields();
					tag.setFieldCount(1);
					tag.configureNextField(SWF_FIELD_UI8);
					tag.parseFields(cur_pos);
					u8 env_count = (u8) tag.fields[0].value;
					cur_pos += env_count * 8;
				}

				context.tag_main << "\t" << "tagStartSound(app_context, "
								 << charId(sound_id) << ", "
								 << (sync_stop ? "1" : "0") << ", "
								 << to_string(loop_count) << ", "
								 << to_string(in_point) << ", "
								 << to_string(out_point) << ");" << endl;

				break;
			}

			case SWF_TAG_SOUND_STREAM_HEAD:
			case SWF_TAG_SOUND_STREAM_HEAD_2:
			{
				tag.setFieldCount(3);
				tag.configureNextField(SWF_FIELD_UI8);
				tag.configureNextField(SWF_FIELD_UI8);
				tag.configureNextField(SWF_FIELD_UI16);
				tag.parseFields(cur_pos);

				u8 stream_flags = (u8) tag.fields[1].value;
				u16 avg_sample_count = (u16) tag.fields[2].value;

				u8 format = (stream_flags >> 4) & 0x0F;
				u8 rate = (stream_flags >> 2) & 0x03;
				u8 sample_size = (stream_flags >> 1) & 0x01;
				u8 stereo_flag = stream_flags & 0x01;

				if (format == 2 && tag.length > 4)
					cur_pos += 2;

				has_streaming_sound = true;

				tag_init << endl << "\ttagSoundStreamHead(app_context, "
						 << to_string(format) << ", "
						 << to_string(rate) << ", "
						 << to_string(sample_size) << ", "
						 << to_string(stereo_flag) << ", "
						 << to_string(avg_sample_count) << ");";

				break;
			}

			case SWF_TAG_SOUND_STREAM_BLOCK:
			{
				size_t data_size = tag.length;
				size_t data_offset = current_sound_byte;

				for (size_t i = 0; i < data_size; ++i)
				{
					payloadSink(sound_data) << "\t0x" << std::hex << std::uppercase << std::setw(2) << std::setfill('0')
							   << (u32)(u8)cur_pos[i] << "," << std::dec << endl;
				}
				current_sound_byte += data_size;
				cur_pos += data_size;

				// Dropped for an AS3 SWF under skip_avm1_payload: the frame
				// bodies this lands in are not run on the AVM2 path.
				if (emitPayloadRef())
				{
					context.tag_main << "\t" << "tagSoundStreamBlock(app_context, "
									 << "sound_data + " << to_string(data_offset) << ", "
									 << to_string(data_size) << ");" << endl;
				}

				break;
			}

			case SWF_TAG_DEFINE_SHAPE:
			case SWF_TAG_DEFINE_SHAPE_2:
			case SWF_TAG_DEFINE_SHAPE_3:
			case SWF_TAG_DEFINE_SHAPE_4:
			case SWF_TAG_DEFINE_MORPH_SHAPE:
			case SWF_TAG_DEFINE_MORPH_SHAPE_2:
			{
				interpretShape(context, tag);

				break;
			}

			case SWF_TAG_SET_BACKGROUND_COLOR:
			{
				RGB.parseFields(cur_pos);
				
				context.tag_main << "\t" << "tagSetBackgroundColor("
								 << to_string((u8) RGB.fields[0].value) << ", "
								 << to_string((u8) RGB.fields[1].value) << ", "
								 << to_string((u8) RGB.fields[2].value) << ");" << endl;
				
				break;
			}
			
			case SWF_TAG_DEFINE_FONT:
			case SWF_TAG_DEFINE_FONT_2:
			case SWF_TAG_DEFINE_FONT_3:
			{
				char* font_tag_start = cur_pos;
				size_t font_tag_length = tag.length;

				tag.clearFields();
				tag.setFieldCount(1);

				tag.configureNextField(SWF_FIELD_UI16);

				tag.parseFields(cur_pos);

				u16 font_id = (u16) tag.fields[0].value;

				// Register font char_id for place-before-define tracking.
				defined_chars.insert(font_id);

				font_em_square[font_id] = (tag.code == SWF_TAG_DEFINE_FONT_3) ? 20480.0f : 1024.0f;

				u16 num_entries;
				char* offset_table;
				std::vector<u32> entry_offsets;  // u32: DefineFont2/3 WideOffsets (glyph data > 64 KiB)
				bool wide_codes = false;
				bool has_layout = false;
				// DefineFont2/3 kerning table (left_code, right_code, adjustment
				// in EM units), sorted by (left << 16 | right) for the runtime's
				// binary search. Ruffle font.rs `kerning_pairs` (s25 w2-acid-text-kerning).
				std::vector<std::array<s32, 3>> kern_pairs;

				if (tag.code == SWF_TAG_DEFINE_FONT_2 || tag.code == SWF_TAG_DEFINE_FONT_3)
				{
					// DefineFont2 header: Flags(UI8), LanguageCode(UI8), FontNameLen(UI8), FontName(bytes), NumGlyphs(UI16)
					tag.clearFields();
					tag.setFieldCount(2);
					tag.configureNextField(SWF_FIELD_UI8);  // Flags
					tag.configureNextField(SWF_FIELD_UI8);  // LanguageCode
					tag.parseFields(cur_pos);

					u8 flags = (u8) tag.fields[0].value;
					has_layout = (flags & 0x80) != 0;
					bool wide_offsets = (flags & 0x08) != 0;
					wide_codes = (flags & 0x04) != 0;

					// Store bold/italic flags
					font_bold_flags[font_id] = (flags & 0x01) != 0;
					font_italic_flags[font_id] = (flags & 0x02) != 0;
					// s30 w2-rm-avm1-gnash-land: SmallText (FP32 textWidth
					// ceils each glyph advance to a whole pixel for these fonts only)
					font_smalltext_flags[font_id] = (flags & 0x20) != 0;

					// FontName
					tag.clearFields();
					tag.setFieldCount(1);
					tag.configureNextField(SWF_FIELD_UI8);  // FontNameLen
					tag.parseFields(cur_pos);

					u8 font_name_len = (u8) tag.fields[0].value;
					// Store font name
					font_names[font_id] = std::string(cur_pos, font_name_len);
					// Remove any trailing null bytes from the name
					while (!font_names[font_id].empty() && font_names[font_id].back() == '\0')
						font_names[font_id].pop_back();
					cur_pos += font_name_len;  // skip font name bytes

					// NumGlyphs
					tag.clearFields();
					tag.setFieldCount(1);
					tag.configureNextField(SWF_FIELD_UI16);
					tag.parseFields(cur_pos);

					num_entries = (u16) tag.fields[0].value;

					// Offset table starts here (NumGlyphs offsets + CodeTableOffset)
					offset_table = cur_pos;

					if (num_entries > 0)
					{
						u16 num_offsets = num_entries + 1;  // glyph offsets + CodeTableOffset

						if (wide_offsets)
						{
							tag.clearFields();
							tag.setFieldCount(num_offsets);
							for (u16 i = 0; i < num_offsets; ++i)
								tag.configureNextField(SWF_FIELD_UI32);
							tag.parseFields(cur_pos);

							for (u16 i = 0; i < num_offsets; ++i)
								entry_offsets.push_back((u32) tag.fields[i].value);
						}
						else
						{
							tag.clearFields();
							tag.setFieldCount(num_offsets);
							for (u16 i = 0; i < num_offsets; ++i)
								tag.configureNextField(SWF_FIELD_UI16);
							tag.parseFields(cur_pos);

							for (u16 i = 0; i < num_offsets; ++i)
								entry_offsets.push_back((u16) tag.fields[i].value);
						}
					}
				}
				else
				{
					// DefineFont: derive num_entries from first offset
					offset_table = cur_pos;

					tag.clearFields();
					tag.setFieldCount(1);
					tag.configureNextField(SWF_FIELD_UI16);
					tag.parseFields(cur_pos);

					entry_offsets.push_back((u16) tag.fields[0].value);
					num_entries = entry_offsets.back()/2;

					tag.clearFields();
					tag.setFieldCount(num_entries - 1);
					for (u16 i = 0; i < num_entries - 1; ++i)
						tag.configureNextField(SWF_FIELD_UI16);
					tag.parseFields(cur_pos);

					for (u16 i = 0; i < num_entries - 1; ++i)
						entry_offsets.push_back((u16) tag.fields[i].value);
				}

				// Record this font's base index in global glyph_data
				font_glyph_bases[font_id] = current_glyph;

				// Collect glyph entries — device font fallback may patch empty ones later
				std::vector<std::pair<size_t, size_t>> font_glyph_entries;
				std::vector<std::pair<size_t, size_t>> font_glyph_path_entries;
				std::vector<std::array<u32, 1 + 2 * GLYPH_LOW_TIERS>> font_glyph_low;   // see glyph_low_data
				for (u16 i = 0; i < num_entries; ++i)
				{
					size_t glyph_start = 3*current_tri;
					glyph_max_dev = 0.0f;

					cur_pos = offset_table + entry_offsets[i];
					const size_t glyph_path_start = current_glyph_path;
					interpretShape(context, tag);
					glyph_path_index << "\t{ " << glyph_path_start << "u, "
					                 << (current_glyph_path - glyph_path_start) << "u },\n";

					size_t glyph_size = 3*current_tri - glyph_start;
					font_glyph_entries.push_back({glyph_start, glyph_size});
					font_glyph_path_entries.push_back({0, 0}); // filled by device font fallback

					// s31 w1-lowq-pixels: the LOW tessellations (glyph_low_data).
					std::array<u32, 1 + 2 * GLYPH_LOW_TIERS> low{};
					const float max_dev = glyph_max_dev;
					low[0] = VAL(u32, &max_dev);
					for (u32 k = 0; glyph_size > 0 && max_dev > 0.0f && k < GLYPH_LOW_TIERS; ++k)
					{
						const size_t low_start = 3*current_tri;
						glyph_low_tol = max_dev / GLYPH_LOW_TIER[k];
						cur_pos = offset_table + entry_offsets[i];
						interpretShape(context, tag);
						low[2*k + 1] = (u32) low_start;
						low[2*k + 2] = (u32) (3*current_tri - low_start);
					}
					glyph_low_tol = -1.0f;
					font_glyph_low.push_back(low);
				}

				// Read code table for DefineFont2/3
				if ((tag.code == SWF_TAG_DEFINE_FONT_2 || tag.code == SWF_TAG_DEFINE_FONT_3) && num_entries > 0)
				{
					cur_pos = offset_table + entry_offsets[num_entries];  // jump to code table
					font_code_tables[font_id].resize(num_entries);
					for (u16 i = 0; i < num_entries; ++i)
					{
						tag.clearFields();
						tag.setFieldCount(1);
						if (wide_codes)
						{
							tag.configureNextField(SWF_FIELD_UI16);
						}
						else
						{
							tag.configureNextField(SWF_FIELD_UI8);
						}
						tag.parseFields(cur_pos);
						font_code_tables[font_id][i] = (u16) tag.fields[0].value;
					}

					// Read layout section if present
					if (has_layout && num_entries > 0)
					{
						// FontAscent(SI16), FontDescent(SI16), FontLeading(SI16)
						tag.clearFields();
						tag.setFieldCount(3);
						tag.configureNextField(SWF_FIELD_SI16);
						tag.configureNextField(SWF_FIELD_SI16);
						tag.configureNextField(SWF_FIELD_SI16);
						tag.parseFields(cur_pos);
						font_ascent[font_id] = (s16) tag.fields[0].value;
						font_descent[font_id] = (s16) tag.fields[1].value;
						font_leading[font_id] = (s16) tag.fields[2].value;

						// Advance table: num_entries UI16 values.
						// The SWF spec calls the FontAdvanceTable entries SI16,
						// but Flash and Ruffle both read them UNSIGNED
						// (Ruffle `swf/src/read.rs`, `Glyph::advance: u16`), so an
						// advance of 33000 twips must stay 33000 instead of
						// wrapping to −32536 and throwing the glyph off-screen
						// (`visual/fonts/advance_u16`). Widened to s32 on our side.
						font_advance_tables[font_id].resize(num_entries);
						for (u16 i = 0; i < num_entries; ++i)
						{
							tag.clearFields();
							tag.setFieldCount(1);
							tag.configureNextField(SWF_FIELD_UI16);
							tag.parseFields(cur_pos);
							font_advance_tables[font_id][i] = (s32) tag.fields[0].value;
						}
					}

					// Bounds table (NumGlyphs byte-aligned RECTs), then the
					// kerning table: KerningCount(UI16) + records of
					// code1/code2 (UI16 if wide codes, else UI8) + SI16 adjustment.
					if (has_layout && num_entries > 0)
					{
						const unsigned char* kp = (const unsigned char*) cur_pos;
						const unsigned char* kend = (const unsigned char*) (font_tag_start + font_tag_length);
						for (u16 i = 0; i < num_entries && kp < kend; ++i)
						{
							u32 nb = kp[0] >> 3;
							kp += (5 + 4 * nb + 7) / 8;
						}
						if (kp + 2 <= kend)
						{
							u32 kc = kp[0] | (kp[1] << 8);
							kp += 2;
							u32 code_sz = wide_codes ? 2 : 1;
							u32 rec_sz = 2 * code_sz + 2;
							for (u32 k = 0; k < kc && kp + rec_sz <= kend; ++k)
							{
								s32 l = wide_codes ? (s32) (kp[0] | (kp[1] << 8)) : (s32) kp[0];
								s32 r = wide_codes ? (s32) (kp[2] | (kp[3] << 8)) : (s32) kp[1];
								const unsigned char* ap = kp + 2 * code_sz;
								s32 adj = (s32) (s16) (ap[0] | (ap[1] << 8));
								kp += rec_sz;
								if (adj != 0)
									kern_pairs.push_back({l, r, adj});
							}
							std::stable_sort(kern_pairs.begin(), kern_pairs.end(),
								[](const std::array<s32, 3>& x, const std::array<s32, 3>& y) {
									return ((u32) x[0] << 16 | (u32) x[1]) < ((u32) y[0] << 16 | (u32) y[1]);
								});
						}
					}

					// Skip any remaining data
					cur_pos = font_tag_start + font_tag_length;
				}

				// Phase A of device-font-rendering-plan.md: zero-glyph
				// DefineFont2/3 (e.g. `_sans` with empty <glyphs/>) declares
				// a font by name only — Flash and Ruffle render it via a
				// host system font. Pre-seed ASCII 32..126 from NotoSans.ttf
				// so the device-font fallback loop below tessellates real
				// glyphs for it.
				//
				// The host font is the one Ruffle's test harness would pick: a
				// test.toml `[fonts.*]` family of that name, else the face its
				// `[default_fonts]` list gives the DefaultFont the name maps to
				// (`_sans`, `Times New Roman` -> serif, ...). Tests that declare
				// none keep the bundled Noto Sans.
				bool is_zero_glyph_synth = false;
				const stbtt_fontinfo* synth_face = &g_device_font;
				if ((tag.code == SWF_TAG_DEFINE_FONT_2 || tag.code == SWF_TAG_DEFINE_FONT_3)
				    && num_entries == 0
				    && font_names.count(font_id) && !font_names[font_id].empty()
				    && loadDeviceFont())
				{
					std::string test_face_path = abc::resolveTestDeviceFontPath(
						font_names[font_id], font_bold_flags[font_id],
						font_italic_flags[font_id]);
					if (!test_face_path.empty()) {
						const stbtt_fontinfo* tf = loadTestDeviceFace(test_face_path);
						if (tf != NULL) synth_face = tf;
					}
					int ttf_ascent_em = 0, ttf_descent_em = 0, ttf_linegap_em = 0;
					stbtt_GetFontVMetrics(synth_face, &ttf_ascent_em,
						&ttf_descent_em, &ttf_linegap_em);
					float swf_em = font_em_square.count(font_id) ? font_em_square[font_id] : 1024.0f;
					float ttf_scale = swf_em / faceUnitsPerEm(synth_face);

					const u16 SYNTH_FIRST_CP = 32;
					const u16 SYNTH_LAST_CP  = 126;
					num_entries = SYNTH_LAST_CP - SYNTH_FIRST_CP + 1;  // 95

					font_code_tables[font_id].clear();
					font_advance_tables[font_id].clear();
					font_code_tables[font_id].reserve(num_entries);
					font_advance_tables[font_id].reserve(num_entries);
					for (u16 cp = SYNTH_FIRST_CP; cp <= SYNTH_LAST_CP; cp++) {
						font_code_tables[font_id].push_back(cp);
						int adv_em = 0, lsb = 0;
						stbtt_GetCodepointHMetrics(synth_face, cp, &adv_em, &lsb);
						font_advance_tables[font_id].push_back((s32)(adv_em * ttf_scale));
					}
					// stb_truetype returns descent as a negative number; flip
					// to the positive convention used by DefineFont layout.
					font_ascent [font_id] = (s16)( ttf_ascent_em  * ttf_scale);
					font_descent[font_id] = (s16)(-ttf_descent_em * ttf_scale);
					font_leading[font_id] = (s16)( ttf_linegap_em * ttf_scale);

					// Pre-fill glyph entry tracking — the fallback loop below
					// detects second==0 and emits triangles + path data.
					font_glyph_entries.assign(num_entries, {0, 0});
					font_glyph_path_entries.assign(num_entries, {0, 0});

					is_zero_glyph_synth = true;
				}

				// Device font fallback: if glyph shapes are empty, tessellate from Noto Sans TTF.
				// Gated by SWFRECOMP_DEVICE_FONT_FALLBACK env var (default off); enable with =1
				// to restore the synthesized-glyph behaviour. With it off, deliberately-empty
				// embedded glyphs render as nothing (advance kept), matching Ruffle. The
				// zero-glyph synthesis branch above sets is_zero_glyph_synth and bypasses the
				// env-var gate: those fonts have no embedded glyphs to honour, so synthesis is
				// always the right answer.
				if (font_code_tables.count(font_id)
				    && (is_zero_glyph_synth || deviceFontFallbackEnabled())
				    && loadDeviceFont())
				{
					const stbtt_fontinfo* dev_face = is_zero_glyph_synth ? synth_face : &g_device_font;
					float swf_em = font_em_square.count(font_id) ? font_em_square[font_id] : 1024.0f;
					float ttf_scale = swf_em / faceUnitsPerEm(dev_face);

					for (u16 i = 0; i < num_entries; i++) {
						if (i >= font_code_tables[font_id].size()) continue;
						int needs_triangles = (font_glyph_entries[i].second == 0);

						u16 codepoint = font_code_tables[font_id][i];
						int ttf_glyph = stbtt_FindGlyphIndex(dev_face, codepoint);
						if (ttf_glyph <= 0) continue;

						stbtt_vertex* verts = NULL;
						int num_verts = stbtt_GetGlyphShape(dev_face, ttf_glyph, &verts);
						if (num_verts <= 0) continue;

						// Build polygon contours from TTF outline AND emit path commands.
						// Contour points are doubles holding the exact scaled TTF position:
						// Ruffle's lyon path is f32 in font_units/20 and is never quantized
						// to a twip grid, so the triangles keep the float positions too
						// (keep_float below). Truncating to the 20480-em integer grid moved
						// sub-snap ties (s23 w1-filter-label §2, the `K` pixel in glow).
						std::vector<std::vector<std::array<double, 2>>> polygon;
						std::vector<std::array<double, 2>> contour;

						// Emit glyph path header: fill1=1, non-zero winding (font glyphs)
						size_t glyph_path_start = current_path_entry;
						auto emitGP = [&](float cmd, float a, float b) {
							path_data << "\t{" << std::fixed << std::setprecision(1)
							          << cmd << "f, " << a << "f, " << b << "f},\n";
							current_path_entry++;
						};
						emitGP(1.0f, 0.0f, 1.0f);  // fill0=0, fill1=1
						emitGP(1.5f, 0.0f, 0.0f);  // no line style

						for (int v = 0; v < num_verts; v++) {
							if (verts[v].type == STBTT_vmove) {
								if (!contour.empty()) {
									polygon.push_back(contour);
									contour.clear();
								}
								// Seed the new contour with the MoveTo point. Without
								// this the contour's starting vertex is dropped — the
								// tessellator implicitly closes P_last->P1, skipping
								// P0 entirely and shaving a sliver off that corner
								// (the device-font glyph garble in PROGRESS #6). It
								// also gives curve-first contours a correct x0/y0
								// instead of defaulting to (0,0).
								contour.push_back({(double)verts[v].x * ttf_scale,
								                   -(double)verts[v].y * ttf_scale});
								// Emit MoveTo for path data
								emitGP(5.0f, verts[v].x * ttf_scale, -verts[v].y * ttf_scale);
							} else if (verts[v].type == STBTT_vline) {
								float lx = verts[v].x * ttf_scale;
								float ly = -verts[v].y * ttf_scale;
								contour.push_back({(double)verts[v].x * ttf_scale,
								                   -(double)verts[v].y * ttf_scale});
								emitGP(2.0f, lx, ly);
							} else if (verts[v].type == STBTT_vcurve) {
								// Quadratic bezier: emit raw curve for path, flatten for triangles
								float cx = verts[v].cx * ttf_scale;
								float cy = -verts[v].cy * ttf_scale;
								float x1 = verts[v].x * ttf_scale;
								float y1 = -verts[v].y * ttf_scale;
								// Path: raw quadratic curve
								emitGP(3.0f, cx, cy);
								emitGP(4.0f, x1, y1);
								// Triangulation: flatten as Ruffle does. Ruffle builds a
								// device glyph in font units as Twips (font_face.rs
								// GlyphToDrawing), so lyon sees font_units/20 and fills at
								// DEFAULT_TOLERANCE 0.1 (tessellator.rs, scale 1): the
								// Levien schedule over the TTF's own coordinates, not a
								// fixed 6 equal steps (s23 w1-filter-label §2: the comma
								// pixel in glow). The start point is the previous outline
								// point in font units (stb's x/y is every vertex's end).
								{
									// Twips::to_pixels(): (f64)twips / 20, then as f32.
									auto fu = [](float u) { return (float)((double)u / 20.0); };
									float fu_x0 = (v > 0) ? (float)verts[v-1].x : 0.0f;
									float fu_y0 = (v > 0) ? (float)verts[v-1].y : 0.0f;
									float px0 = fu(fu_x0),        py0 = fu(-fu_y0);
									float pcx = fu(verts[v].cx),  pcy = fu(-verts[v].cy);
									float px1 = fu(verts[v].x),   py1 = fu(-verts[v].y);
									LevienParams lp = levienInit(px0, py0, pcx, pcy, px1, py1, 0.1f);
									u32 n = (lp.count < 1) ? 1 : lp.count;
									double k = 20.0 * (double)ttf_scale;
									for (u32 s = 1; s <= n; s++) {
										float t = (s < lp.count) ? levienT(lp, s) : 1.0f;
										float it = 1.0f - t;
										float qx = it*it*px0 + 2*it*t*pcx + t*t*px1;
										float qy = it*it*py0 + 2*it*t*pcy + t*t*py1;
										contour.push_back({(double)qx * k, (double)qy * k});
									}
								}
							} else if (verts[v].type == STBTT_vcubic) {
								// Cubic bezier: decompose to quadratics for path, subdivide for triangles
								float x0, y0;
								if (!contour.empty()) {
									x0 = (float)contour.back()[0];
									y0 = (float)contour.back()[1];
								} else { x0 = 0; y0 = 0; }
								float cx1 = verts[v].cx * ttf_scale;
								float cy1 = -verts[v].cy * ttf_scale;
								float cx2 = verts[v].cx1 * ttf_scale;
								float cy2 = -verts[v].cy1 * ttf_scale;
								float x1 = verts[v].x * ttf_scale;
								float y1 = -verts[v].y * ttf_scale;
								// Path: approximate cubic with 2 quadratics (midpoint split)
								float mx = (cx1 + cx2) * 0.5f;
								float my = (cy1 + cy2) * 0.5f;
								float q1cx = (x0 + cx1) * 0.5f + (cx1 - x0) * 0.25f;
								float q1cy = (y0 + cy1) * 0.5f + (cy1 - y0) * 0.25f;
								// Simpler: split at t=0.5 using de Casteljau
								float h1x = (x0 + cx1) * 0.5f, h1y = (y0 + cy1) * 0.5f;
								float h2x = (cx1 + cx2) * 0.5f, h2y = (cy1 + cy2) * 0.5f;
								float h3x = (cx2 + x1) * 0.5f, h3y = (cy2 + y1) * 0.5f;
								float h12x = (h1x + h2x) * 0.5f, h12y = (h1y + h2y) * 0.5f;
								float h23x = (h2x + h3x) * 0.5f, h23y = (h2y + h3y) * 0.5f;
								float midx = (h12x + h23x) * 0.5f, midy = (h12y + h23y) * 0.5f;
								// First half: quadratic (x0,y0) ctrl(h1x,h1y) anchor(midx,midy)
								// — but quadratic can't exactly represent cubic half; use ctrl≈h12
								emitGP(3.0f, h12x, h12y);
								emitGP(4.0f, midx, midy);
								// Second half: quadratic (midx,midy) ctrl(h23x,h23y) anchor(x1,y1)
								emitGP(3.0f, h23x, h23y);
								emitGP(4.0f, x1, y1);
								// Triangulation: subdivide cubic into 8 segments
								for (int s = 1; s <= 8; s++) {
									float t = (float)s / 8.0f;
									float it = 1.0f - t;
									contour.push_back({
										(double)(it*it*it*x0 + 3*it*it*t*cx1 + 3*it*t*t*cx2 + t*t*t*x1),
										(double)(it*it*it*y0 + 3*it*it*t*cy1 + 3*it*t*t*cy2 + t*t*t*y1)
									});
								}
							}
						}
						if (!contour.empty()) polygon.push_back(contour);
						stbtt_FreeShape(dev_face, verts);

						// Always emit glyph path end marker (path data for hit testing)
						emitGP(0.0f, 0.0f, 0.0f);
						if (current_path_entry > glyph_path_start + 3)  // has actual commands beyond header
							font_glyph_path_entries[i] = {glyph_path_start, current_path_entry - glyph_path_start};

						if (polygon.empty() || polygon[0].size() < 3) continue;

						// Tessellate the glyph outline with libtess2 under the
						// non-zero winding rule (the TrueType fill convention).
						// earcut treated polygon[0] as the outer ring and every
						// other contour as a hole — wrong for any glyph whose
						// contours aren't emitted outer-first (counters of
						// 'B'/'8'/'%', accented glyphs), and intolerant of
						// self-intersection. Non-zero respects the font's own
						// contour directions regardless of order. See
						// tessellation-libtess2-migration.
						std::vector<std::vector<Vertex>> glyph_contours;
						glyph_contours.reserve(polygon.size());
						for (auto& ring : polygon) {
							std::vector<Vertex> c;
							c.reserve(ring.size());
							for (auto& pt : ring) {
								Vertex v; v.x = (s32)lround(pt[0]); v.y = (s32)lround(pt[1]); v.morph_index = -1;
								v.fx_frac = vertexFrac(pt[0], v.x); v.fy_frac = vertexFrac(pt[1], v.y);
								c.push_back(v);
							}
							glyph_contours.push_back(std::move(c));
						}

						std::vector<Tri> tris;
						tessellateContours(glyph_contours, TESS_WINDING_NONZERO, tris, /*keep_float=*/true);
						if (tris.empty()) continue;

						// Only emit triangles if the SWF didn't already provide glyph shapes
						if (needs_triangles) {
							font_glyph_entries[i].first = 3 * current_tri;
							font_glyph_entries[i].second = tris.size() * 3;

							for (Tri& t : tris) {
								for (int j = 0; j < 3; j++) {
									float x_f = (float)(t.verts[j].x + t.verts[j].fx_frac / VERTEX_FRAC_SCALE);
									float y_f = (float)(t.verts[j].y + t.verts[j].fy_frac / VERTEX_FRAC_SCALE);
									shape_data << "\t{ "
										<< std::hex << std::uppercase
										<< "0x" << VAL(u32, &x_f) << ", "
										<< "0x" << VAL(u32, &y_f) << ", "
										<< "0x00, 0x00 }," << std::dec << endl;
								}
							}
							current_tri += tris.size();
						}
					}
				}

				// Write glyph_data entries for this font (4 values per glyph:
				// tri_offset, tri_size, path_offset, path_size)
				for (u16 i = 0; i < num_entries; i++) {
					glyph_data << "\t" << to_string(font_glyph_entries[i].first) << "," << endl
							   << "\t" << to_string(font_glyph_entries[i].second) << "," << endl
							   << "\t" << to_string(font_glyph_path_entries.size() > i ? font_glyph_path_entries[i].first : 0) << "," << endl
							   << "\t" << to_string(font_glyph_path_entries.size() > i ? font_glyph_path_entries[i].second : 0) << "," << endl;
					glyph_low_data << "\t{ ";
					for (u32 k = 0; k < 1 + 2 * GLYPH_LOW_TIERS; ++k)
						glyph_low_data << to_string(font_glyph_low.size() > i ? font_glyph_low[i][k] : 0) << "u, ";
					glyph_low_data << "}," << endl;
					current_glyph += 1;
				}

				// Always skip to end of font tag data (handles 0-glyph fonts,
				// remaining bounds/kerning tables, etc.)
				cur_pos = font_tag_start + font_tag_length;

				// Emit tagDefineFontInfo for NO_GRAPHICS runtime
				if (font_names.find(font_id) != font_names.end()) {
					auto escape_for_c = [](const std::string& s) {
						std::string out;
						for (char c : s) {
							if (c == '\\') out += "\\\\";
							else if (c == '"') out += "\\\"";
							else if (c == '\n') out += "\\n";
							else if (c == '\r') out += "\\r";
							else if (c == '\t') out += "\\t";
							else out += c;
						}
						return out;
					};
					bool is_bold = font_bold_flags.count(font_id) ? font_bold_flags[font_id] : false;
					bool is_italic = font_italic_flags.count(font_id) ? font_italic_flags[font_id] : false;
					tag_init << endl
							 << "\t" << "tagDefineFontInfo("
							 << "app_context, "
							 << charId(font_id) << ", "
							 << "\"" << escape_for_c(font_names[font_id]) << "\", "
							 << (is_bold ? "1" : "0") << ", "
							 << (is_italic ? "1" : "0")
							 << ");";

					// Emit font metrics (advance table + ascent/descent/leading) if available
					if (font_advance_tables.count(font_id) && font_advance_tables[font_id].size() > 0 &&
						font_code_tables.count(font_id)) {
						auto& advances = font_advance_tables[font_id];
						auto& codes = font_code_tables[font_id];
						s16 ascent = font_ascent.count(font_id) ? font_ascent[font_id] : 0;
						s16 descent = font_descent.count(font_id) ? font_descent[font_id] : 0;
						s16 leading = font_leading.count(font_id) ? font_leading[font_id] : 0;
						float em_sq = font_em_square.count(font_id) ? font_em_square[font_id] : 1024.0f;

						// Emit static arrays for code table and advance table
						tag_init << endl
								 << "\t" << "{" << endl
								 << "\t\t" << "static const u16 font_" << font_id << "_codes[] = {";
						for (size_t i = 0; i < codes.size(); i++) {
							if (i > 0) tag_init << ",";
							tag_init << (u16)codes[i];
						}
						tag_init << "};" << endl
								 << "\t\t" << "static const s32 font_" << font_id << "_advances[] = {";
						for (size_t i = 0; i < advances.size(); i++) {
							if (i > 0) tag_init << ",";
							tag_init << advances[i];
						}
						tag_init << "};" << endl
								 << "\t\t" << "tagDefineFontMetrics("
								 << "app_context, "
								 << charId(font_id) << ", "
								 << to_string(ascent) << ", "
								 << to_string(descent) << ", "
								 << to_string(leading) << ", "
								 << to_string((int)em_sq) << ", "
								 << "font_" << font_id << "_codes, "
								 << "font_" << font_id << "_advances, "
								 << to_string(codes.size())
								 << ");" << endl;
						if (!kern_pairs.empty()) {
							tag_init << "\t\t" << "static const s32 font_" << font_id << "_kerning[] = {";
							for (size_t i = 0; i < kern_pairs.size(); i++) {
								if (i > 0) tag_init << ",";
								tag_init << kern_pairs[i][0] << "," << kern_pairs[i][1] << "," << kern_pairs[i][2];
							}
							tag_init << "};" << endl
									 << "\t\t" << "tagDefineFontKerning("
									 << charId(font_id) << ", "
									 << "font_" << font_id << "_kerning, "
									 << to_string(kern_pairs.size())
									 << ");" << endl;
						}
						if (font_smalltext_flags.count(font_id) && font_smalltext_flags[font_id])
							tag_init << "\t\t" << "tagDefineFontSmallText("
									 << charId(font_id) << ");" << endl;
						tag_init << "\t" << "}" << endl;
						// Emit glyph base index for runtime glyph rendering
						auto gb_it = font_glyph_bases.find(font_id);
						if (gb_it != font_glyph_bases.end()) {
							context.tag_main << "\t" << "tagDefineFontGlyphBase("
								 << charId(font_id) << ", "
								 << to_string(gb_it->second) << ");";
						}
					}
					else if (num_entries > 0)
					{
						// Without a layout: whose glyphs these are and their em, for "advanced" text.
						tag_init << endl << "\t" << "tagDefineFontOutlines(" << charId(font_id) << ", "
								 << to_string(font_glyph_bases[font_id]) << ", "
								 << to_string((int) (font_em_square.count(font_id) ? font_em_square[font_id] : 1024.0f)) << ");" << endl;
					}
				}

				break;
			}

			case SWF_TAG_DEFINE_TEXT:
			case SWF_TAG_DEFINE_TEXT_2:
			{
				bool text_has_alpha = (tag.code == SWF_TAG_DEFINE_TEXT_2);

				tag.clearFields();
				tag.setFieldCount(1);

				tag.configureNextField(SWF_FIELD_UI16);

				tag.parseFields(cur_pos);

				u16 char_id = (u16) tag.fields[0].value;

				// Register text char_id for place-before-define tracking.
				defined_chars.insert(char_id);

				tag.clearFields();
				tag.setFieldCount(5);

				tag.configureNextField(SWF_FIELD_UB, 5, true);
				tag.configureNextField(SWF_FIELD_SB, 0);
				tag.configureNextField(SWF_FIELD_SB, 0);
				tag.configureNextField(SWF_FIELD_SB, 0);
				tag.configureNextField(SWF_FIELD_SB, 0);

				tag.parseFields(cur_pos);

				s32 text_bounds_xmin = (s32) tag.fields[1].value;
				s32 text_bounds_xmax = (s32) tag.fields[2].value;
				s32 text_bounds_ymin = (s32) tag.fields[3].value;
				s32 text_bounds_ymax = (s32) tag.fields[4].value;

				MATRIX matrix;
				parseMatrix(matrix);

				tag.clearFields();
				tag.setFieldCount(2);

				tag.configureNextField(SWF_FIELD_UI8);
				tag.configureNextField(SWF_FIELD_UI8);

				tag.parseFields(cur_pos);

				u8 glyph_bits = (u8) tag.fields[0].value;
				u8 advance_bits = (u8) tag.fields[1].value;

				// The text "pen" position (translate_x/translate_y) PERSISTS
				// across TEXTRECORDs. Per SWF spec §11.3, a record's XOffset/
				// YOffset SET the pen (absolute, relative to the text origin);
				// when a flag is absent the pen CONTINUES from where the previous
				// record's last glyph advance left it. Declaring temp_matrix here
				// (outside the record loop, not inside it) keeps that running pen
				// alive — previously it was reset to `matrix` every record, so a
				// record with neither offset (e.g. the "scores" run after "high "
				// in Tetris's highScores_btn) snapped back to (0,0), drawing on
				// top of earlier text instead of continuing the line.
				MATRIX temp_matrix = matrix;

				// A TEXTRECORD without a font or colour keeps the previous one's.
				u16 font_id = 0;
				u16 text_height = 0;
				u8 r = 0;
				u8 g = 0;
				u8 b = 0;
				u8 record_alpha = 0;  // no colour in any record so far: 0, not opaque black (FP32)

				size_t text_record_count = 0;
				while (true)
				{
					if (++text_record_count > 10000)
					{
						fprintf(stderr, "Warning: text record parsing exceeded 10000 iterations, skipping rest\n");
						break;
					}

					tag.clearFields();
					tag.setFieldCount(1);

					tag.configureNextField(SWF_FIELD_UI8);

					tag.parseFields(cur_pos);

					u8 flags = (u8) tag.fields[0].value;

					if (flags == 0)
					{
						break;
					}

					// Per SWF File Format Spec §11.3 TEXTRECORD: bit 1 is
					// StyleFlagsHasYOffset, bit 0 is StyleFlagsHasXOffset. Field
					// data still appears X-before-Y in the byte stream when both
					// are present, so the configureNextField order below is
					// already correct — only the bit interpretation was swapped.
					// Before the fix, an SWF that set only Y_OFFSET (e.g.
					// Snake's "SNAKE" title record) had its Y value read as
					// X_OFFSET, shifting all glyphs left+up by the ascent value.
					bool has_font = (flags & 0b1000);
					bool has_color = (flags & 0b0100);
					bool has_y_offset = (flags & 0b0010);
					bool has_x_offset = (flags & 0b0001);

					u32 color_fields = text_has_alpha ? 4 : 3;
					u32 field_count = 2*has_font + color_fields*has_color + has_x_offset + has_y_offset + 1;

					tag.clearFields();
					tag.setFieldCount(field_count);

					if (has_font)
					{
						tag.configureNextField(SWF_FIELD_UI16);
					}

					if (has_color)
					{
						tag.configureNextField(SWF_FIELD_UI8);
						tag.configureNextField(SWF_FIELD_UI8);
						tag.configureNextField(SWF_FIELD_UI8);
						if (text_has_alpha)
						{
							tag.configureNextField(SWF_FIELD_UI8);
						}
					}

					if (has_x_offset)
					{
						tag.configureNextField(SWF_FIELD_SI16);
					}

					if (has_y_offset)
					{
						tag.configureNextField(SWF_FIELD_SI16);
					}

					if (has_font)
					{
						tag.configureNextField(SWF_FIELD_UI16);
					}

					tag.configureNextField(SWF_FIELD_UI8);

					tag.parseFields(cur_pos);

					size_t current_field = 0;

					s16 x_offset;
					s16 y_offset;

					u32 cxform_id = 0;

					if (has_font)
					{
						font_id = (u16) tag.fields[current_field++].value;
					}

					if (has_color)
					{
						r = (u8) tag.fields[current_field++].value;
						g = (u8) tag.fields[current_field++].value;
						b = (u8) tag.fields[current_field++].value;

						u8 a = 255;
						if (text_has_alpha)
						{
							a = (u8) tag.fields[current_field++].value;
						}
						record_alpha = a;

						cxform_id = (u32) current_cxform;

						cxform_data << "\t" << "0.0f," << endl
									<< "\t" << "0.0f," << endl
									<< "\t" << "0.0f," << endl
									<< "\t" << "0.0f," << endl

									<< "\t" << "0.0f," << endl
									<< "\t" << "0.0f," << endl
									<< "\t" << "0.0f," << endl
									<< "\t" << "0.0f," << endl

									<< "\t" << "0.0f," << endl
									<< "\t" << "0.0f," << endl
									<< "\t" << "0.0f," << endl
									<< "\t" << "0.0f," << endl

									<< "\t" << "0.0f," << endl
									<< "\t" << "0.0f," << endl
									<< "\t" << "0.0f," << endl
									<< "\t" << (a == 255 ? "1.0f" : "0.0f") << "," << endl

									<< "\t" << to_string(r) << "/255.0f," << endl
									<< "\t" << to_string(g) << "/255.0f," << endl
									<< "\t" << to_string(b) << "/255.0f," << endl
									<< "\t" << (a == 255 ? "0.0f" : to_string(a) + "/255.0f") << "," << endl;

						current_cxform += 1;
					}

					if (has_x_offset)
					{
						x_offset = (s16) tag.fields[current_field++].value;
					}

					if (has_y_offset)
					{
						y_offset = (s16) tag.fields[current_field++].value;
					}

					if (has_font)
					{
						text_height = (u16) tag.fields[current_field++].value;
						float em = 1024.0f;
						auto it = font_em_square.find(font_id);
						if (it != font_em_square.end()) em = it->second;
						temp_matrix.scale_x = ((float) text_height) / em;
						temp_matrix.scale_y = ((float) text_height) / em;
					}

					u8 glyph_count = (u8) tag.fields[current_field++].value;

					// XOffset/YOffset SET the pen absolutely relative to the text
					// origin (the base matrix translation), replacing the running
					// pen for this axis. When a flag is absent the pen continues
					// unchanged from the previous record's accumulated advance.
					if (has_x_offset)
					{
						temp_matrix.translate_x = matrix.translate_x + x_offset;
					}
					if (has_y_offset)
					{
						temp_matrix.translate_y = matrix.translate_y + y_offset;
					}

					size_t text_start = current_text;
					size_t transform_start = current_transform;

					u32 cur_byte_bits_left = 8;

					for (u8 i = 0; i < glyph_count; ++i)
					{
						tag.clearFields();
						tag.setFieldCount(2);

						tag.configureNextField(SWF_FIELD_UB, glyph_bits);
						tag.configureNextField(SWF_FIELD_SB, advance_bits);

						tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);

						u32 glyph_index = (u32) tag.fields[0].value;
						u32 advance = (u32) tag.fields[1].value;

						// Store for deferred char code lookup (font may not be parsed yet)
						text_glyph_entries.push_back({font_id, glyph_index});

						// Emit transform for glyph i at its pre-advance position,
						// then accumulate the advance for the next glyph. Previously
						// a pre-loop recompileMatrix wrote glyph 0's position and
						// each iteration wrote the POST-advance position (the next
						// glyph's start) — total glyph_count+1 transforms per record
						// with a wasted trailing entry. Inert for single-record
						// DefineText (renderer reads only glyph_count entries), but
						// in multi-record DefineText the trailing transform of
						// record N collided with the first glyph of record N+1
						// (tagDefineText accumulates text_size across records but
						// keeps a single contiguous transform_start). Snake's
						// "GAMEOVER" (GAME + OVER on two y-offsets) wrapped as
						// "GAMEO/VER" because record 1's trailing transform 174
						// became the position of record 2's first glyph "O".
						// s27 w1-text-glyph-fidelity: Ruffle text.rs render_self
						// pushes the DefineText TextMatrix, then per glyph
						// {a=d=height/em, tx/ty=pen}: the glyph matrix is
						// TextMatrix * glyph. temp_matrix keeps the pen in
						// text space (translate - TextMatrix translate) and the
						// height/em scale; compose them through the TextMatrix
						// linear part (identity TextMatrix: unchanged output).
						{
							MATRIX gm = temp_matrix;
							float gs = temp_matrix.scale_x;
							float px = (float) (temp_matrix.translate_x - matrix.translate_x);
							float py = (float) (temp_matrix.translate_y - matrix.translate_y);
							gm.scale_x = matrix.scale_x * gs;
							gm.rotateskew_0 = matrix.rotateskew_0 * gs;
							gm.rotateskew_1 = matrix.rotateskew_1 * gs;
							gm.scale_y = matrix.scale_y * gs;
							gm.translate_x = matrix.translate_x
								+ (s32) lrintf(matrix.scale_x * px + matrix.rotateskew_1 * py);
							gm.translate_y = matrix.translate_y
								+ (s32) lrintf(matrix.rotateskew_0 * px + matrix.scale_y * py);
							recompileMatrix(gm, transform_data);
						}
						current_transform += 1;

						temp_matrix.translate_x += advance;

						current_text += 1;
					}

					if (cur_byte_bits_left != 8)
					{
						cur_pos += 1;
					}

					size_t text_size = current_text - text_start;
					tag_init << endl
							 << "\t" << "tagDefineText("
							 << "app_context, "
							 << charId(char_id) << ", "
							 << to_string(text_start) << ", "
							 << to_string(text_size) << ", "
							 << to_string(transform_start) << ", "
							 << to_string(cxform_id) << ", "
							 << to_string(text_bounds_xmin) << ", "
							 << to_string(text_bounds_xmax) << ", "
							 << to_string(text_bounds_ymin) << ", "
							 << to_string(text_bounds_ymax)
							 << ");";

					// Per-record style for TextSnapshot.getTextRunInfo.
					if (text_size > 0)
					{
						char record_info[256];
						snprintf(record_info, sizeof(record_info),
							"%u, 0x%02X%02X%02X%02X, %.17g, %.17g, %.17g, %.17g",
							(unsigned) text_height, record_alpha, r, g, b,
							(double) matrix.scale_x, (double) matrix.rotateskew_0,
							(double) matrix.rotateskew_1, (double) matrix.scale_y);
						tag_init << endl
								 << "\t" << "tagTextRecordStyle("
								 << to_string(text_start) << ", "
								 << to_string(text_size) << ", "
								 << charId(font_id) << ", "
								 << record_info
								 << ");";
					}
				}

				break;
			}

			case SWF_TAG_DEFINE_EDIT_TEXT:
			{
				tag.clearFields();
				tag.setFieldCount(1);
				tag.configureNextField(SWF_FIELD_UI16);
				tag.parseFields(cur_pos);

				u16 char_id = (u16) tag.fields[0].value;

				// Register edit text char_id for place-before-define tracking.
				defined_chars.insert(char_id);

				// Bounds RECT
				tag.clearFields();
				tag.setFieldCount(5);
				tag.configureNextField(SWF_FIELD_UB, 5, true);
				tag.configureNextField(SWF_FIELD_SB, 0);
				tag.configureNextField(SWF_FIELD_SB, 0);
				tag.configureNextField(SWF_FIELD_SB, 0);
				tag.configureNextField(SWF_FIELD_SB, 0);
				tag.parseFields(cur_pos);

				s32 bounds_xmin = (s32) tag.fields[1].value;
				s32 bounds_xmax = (s32) tag.fields[2].value;
				s32 bounds_ymin = (s32) tag.fields[3].value;
				s32 bounds_ymax = (s32) tag.fields[4].value;

				// Flags (UI16, but stored as two UI8s: low byte first)
				tag.clearFields();
				tag.setFieldCount(2);
				tag.configureNextField(SWF_FIELD_UI8);
				tag.configureNextField(SWF_FIELD_UI8);
				tag.parseFields(cur_pos);

				u8 flags_lo = (u8) tag.fields[0].value;
				u8 flags_hi = (u8) tag.fields[1].value;

				bool has_text = (flags_lo & 0x80) != 0;
				bool has_text_color = (flags_lo & 0x04) != 0;
				bool has_max_length = (flags_lo & 0x02) != 0;
				bool has_font = (flags_lo & 0x01) != 0;
				bool has_layout = (flags_hi & 0x20) != 0;

				u16 font_id = 0;
				u16 font_height = 0;
				u8 r = 0, g = 0, b = 0, a = 255;
				s16 max_length = -1;
				u8 align = 0;
				u16 left_margin = 0, right_margin = 0;
				s16 indent = 0;
				s16 leading = 0;

				if (has_font)
				{
					tag.clearFields();
					tag.setFieldCount(2);
					tag.configureNextField(SWF_FIELD_UI16);  // FontID
					tag.configureNextField(SWF_FIELD_UI16);  // FontHeight
					tag.parseFields(cur_pos);
					font_id = (u16) tag.fields[0].value;
					font_height = (u16) tag.fields[1].value;
				}

				if (has_text_color)
				{
					tag.clearFields();
					tag.setFieldCount(4);
					tag.configureNextField(SWF_FIELD_UI8);  // R
					tag.configureNextField(SWF_FIELD_UI8);  // G
					tag.configureNextField(SWF_FIELD_UI8);  // B
					tag.configureNextField(SWF_FIELD_UI8);  // A
					tag.parseFields(cur_pos);
					r = (u8) tag.fields[0].value;
					g = (u8) tag.fields[1].value;
					b = (u8) tag.fields[2].value;
					a = (u8) tag.fields[3].value;
				}

				if (has_max_length)
				{
					tag.clearFields();
					tag.setFieldCount(1);
					tag.configureNextField(SWF_FIELD_UI16);
					tag.parseFields(cur_pos);
					max_length = (s16) tag.fields[0].value;
				}

				if (has_layout)
				{
					tag.clearFields();
					tag.setFieldCount(5);
					tag.configureNextField(SWF_FIELD_UI8);   // Align
					tag.configureNextField(SWF_FIELD_UI16);  // LeftMargin
					tag.configureNextField(SWF_FIELD_UI16);  // RightMargin
					tag.configureNextField(SWF_FIELD_UI16);  // Indent
					tag.configureNextField(SWF_FIELD_SI16);  // Leading
					tag.parseFields(cur_pos);
					align = (u8) tag.fields[0].value;
					left_margin = (u16) tag.fields[1].value;
					right_margin = (u16) tag.fields[2].value;
					indent = (s16) tag.fields[3].value;
					leading = (s16) tag.fields[4].value;
				}

				// VariableName (null-terminated STRING)
				std::string variable_name(cur_pos);
				while (*cur_pos != '\0') cur_pos++;
				cur_pos++;  // skip null terminator

				// InitialText (null-terminated STRING, if HasText)
				std::string initial_text;
				if (has_text)
				{
					initial_text = std::string(cur_pos);
					cur_pos += initial_text.size() + 1;  // skip string + null
				}

				// Only emit if we have font, text, and a code table
				if (has_font && has_text && !initial_text.empty() &&
					font_code_tables.find(font_id) != font_code_tables.end())
				{
					// Build reverse code table: character code → glyph index
					const auto& code_table = font_code_tables[font_id];
					std::unordered_map<u16, u16> char_to_glyph;
					for (u16 i = 0; i < code_table.size(); ++i)
					{
						char_to_glyph[code_table[i]] = i;
					}

					// Build cxform for text color
					u32 cxform_id = (u32) current_cxform;

					cxform_data << "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl

								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl

								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl

								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << (a == 255 ? "1.0f" : "0.0f") << "," << endl

								<< "\t" << to_string(r) << "/255.0f," << endl
								<< "\t" << to_string(g) << "/255.0f," << endl
								<< "\t" << to_string(b) << "/255.0f," << endl
								<< "\t" << (a == 255 ? "0.0f" : to_string(a) + "/255.0f") << "," << endl;

					current_cxform += 1;

					// Build matrix for text rendering
					MATRIX temp_matrix;
					float em = 1024.0f;
					auto it = font_em_square.find(font_id);
					if (it != font_em_square.end()) em = it->second;
					temp_matrix.scale_x = ((float) font_height) / em;
					temp_matrix.scale_y = ((float) font_height) / em;
					temp_matrix.rotateskew_0 = 0.0f;
					temp_matrix.rotateskew_1 = 0.0f;
					temp_matrix.translate_x = 0;
					temp_matrix.translate_y = 0;

					size_t text_start = current_text;
					size_t transform_start = current_transform;

					// Emit glyph indices for each character in InitialText
					for (size_t i = 0; i < initial_text.size(); ++i)
					{
						u16 char_code = (u16)(unsigned char) initial_text[i];
						auto git = char_to_glyph.find(char_code);
						if (git == char_to_glyph.end()) continue;

						u32 glyph_index = git->second;

						// Store for deferred char code lookup
						text_glyph_entries.push_back({font_id, glyph_index});

						// One transform per glyph at its pre-advance position
						// (see the DefineText loop above for the rationale on
						// dropping the pre-loop + trailing pair).
						recompileMatrix(temp_matrix, transform_data);
						current_transform += 1;

						// Advance by per-glyph width if available, otherwise full EM
						s32 advance = (s32) em;
						auto ait = font_advance_tables.find(font_id);
						if (ait != font_advance_tables.end() && glyph_index < ait->second.size())
							advance = (s32) ait->second[glyph_index];
						temp_matrix.translate_x += advance;

						current_text += 1;
					}

					size_t text_size = current_text - text_start;
					tag_init << endl
							 << "\t" << "tagDefineText("
							 << "app_context, "
							 << charId(char_id) << ", "
							 << to_string(text_start) << ", "
							 << to_string(text_size) << ", "
							 << to_string(transform_start) << ", "
							 << to_string(cxform_id) << ", "
							 << to_string(bounds_xmin) << ", "
							 << to_string(bounds_xmax) << ", "
							 << to_string(bounds_ymin) << ", "
							 << to_string(bounds_ymax)
							 << ");";
				}

				// Emit tagDefineEditTextProps for NO_GRAPHICS runtime
				{
					auto escape_for_c = [](const std::string& s) {
						std::string out;
						for (char c : s) {
							if (c == '\\') out += "\\\\";
							else if (c == '"') out += "\\\"";
							else if (c == '\n') out += "\\n";
							else if (c == '\r') out += "\\r";
							else if (c == '\t') out += "\\t";
							else out += c;
						}
						return out;
					};
					// Strip HTML tags to get plain text
					std::string plain_text;
					bool in_tag = false;
					for (char c : initial_text) {
						if (c == '<') { in_tag = true; continue; }
						if (c == '>') { in_tag = false; continue; }
						if (!in_tag) plain_text += c;
					}
					// Pack text color as 0xRRGGBB
					u32 text_color = ((u32)r << 16) | ((u32)g << 8) | (u32)b;
					// Pack flags: WordWrap|Multiline|Password|ReadOnly|NoSelect|Border|HTML|UseOutlines|AutoSize
					u16 packed_flags = 0;
					if (flags_lo & 0x40) packed_flags |= 0x0001;  // WordWrap
					if (flags_lo & 0x20) packed_flags |= 0x0002;  // Multiline
					if (flags_lo & 0x10) packed_flags |= 0x0004;  // Password
					if (flags_lo & 0x08) packed_flags |= 0x0008;  // ReadOnly
					if (flags_hi & 0x10) packed_flags |= 0x0010;  // NoSelect
					if (flags_hi & 0x08) packed_flags |= 0x0020;  // Border
					if (flags_hi & 0x02) packed_flags |= 0x0040;  // HTML
					if (flags_hi & 0x01) packed_flags |= 0x0080;  // UseOutlines
					if (flags_hi & 0x40) packed_flags |= 0x0100;  // AutoSize
					tag_init << endl
							 << "\t" << "tagDefineEditTextProps("
							 << "app_context, "
							 << charId(char_id) << ", "
							 << "\"" << escape_for_c(plain_text) << "\", "
							 << "\"" << escape_for_c(initial_text) << "\", "
							 << to_string(text_color) << ", "
							 << charId(font_id) << ", "
							 << to_string(font_height) << ", "
							 << to_string(max_length) << ", "
							 << to_string(align) << ", "
							 << to_string(left_margin) << ", "
							 << to_string(right_margin) << ", "
							 << to_string(indent) << ", "
							 << to_string(leading) << ", "
							 << "\"" << escape_for_c(variable_name) << "\", "
							 << to_string(packed_flags) << ", "
							 << to_string(bounds_xmin) << ", "
							 << to_string(bounds_xmax) << ", "
							 << to_string(bounds_ymin) << ", "
							 << to_string(bounds_ymax)
							 << ");";
				}

				break;
			}

			case SWF_TAG_DO_ACTION:
			{
				// Symmetric half of the DoABC gate below (SWF_TAG_DO_ABC):
				// an AS3 SWF's AVM1 tags are INERT. Flash picks the VM from
				// the FileAttributes AS3 bit and never runs DoAction /
				// DoInitAction bytecode in an AVM2 movie (Ruffle gates the
				// same way on movie.is_action_script_3() — avm1/mod.rs
				// run_stack_frame_for_action is only reached from an AVM1
				// movie). mixed_avm/avm1_loads_avm2_doaction loads a child
				// SWF that carries both, and its DoAction/DoInitAction
				// bodies trace "this shouldn't print".
				if (is_as3)
				{
					printf("DoAction: ignored (FileAttributes AS3 bit set — AVM2 SWF)\n");
					break;
				}
				context.out_script_header << endl << "void script_" << to_string(next_script_i) << "(SWFAppContext* app_context);";

				ofstream out_script_file(context.output_scripts_folder + "script_" + to_string(next_script_i) + ".c", ios_base::out);
				// Try-helper mode lifts try bodies into STATIC functions that must
				// sit at file scope ahead of their caller, so the function text is
				// buffered and the lifted definitions are written out first.
				std::ostringstream out_script;
				out_script << "#include <recomp.h>" << endl
						   << "#include <setjmp.h>" << endl
						   << "#include \"script_decls.h\"" << endl << endl
						   << "void script_" << next_script_i << "(SWFAppContext* app_context)" << endl
						   << "{" << endl;
				out_script << "\t" << "char str_buffer[17];" << endl << endl;
				out_script << "\t" << "actionResetRegisters();" << endl << endl;

				size_t root_script_id = next_script_i;
				next_script_i += 1;

				// Parse actions using a bounded temp buffer to prevent overrun
				// when the DoAction tag body omits the trailing END_OF_ACTIONS byte
				{
					char* tag_body_start = cur_pos;
					u32 body_len = tag.length;
					char* temp_buffer = (char*)malloc(body_len + 1);
					memcpy(temp_buffer, tag_body_start, body_len);
					temp_buffer[body_len] = 0x00; // Ensure END_OF_ACTIONS marker
					char* temp_ptr = temp_buffer;
					// Wire up cross-DoAction backward-jump support: a BranchAlways/If
					// with a negative offset that crosses this DoAction's body
					// boundary lands at an absolute SWF position. If that position
					// matches the body-start of an earlier DoAction we've already
					// compiled, emit `script_N(); return;` instead of plain return.
					action.abs_swf_buffer_start_ptr = tag_body_start;
					action.doaction_script_map_ptr = &doaction_script_map;
					action.abs_body_len = body_len;
					action.abs_file_start = swf_buffer;
					action.abs_file_end = swf_buffer + swf_buffer_len;
					action.parseActions(context, temp_ptr, out_script);
					action.abs_swf_buffer_start_ptr = nullptr;
					action.doaction_script_map_ptr = nullptr;
					// Register this DoAction's body→script mapping AFTER parsing,
					// so a self-referential backward jump within this DoAction
					// keeps using the in-buffer goto path (handled by labels).
					doaction_script_map[tag_body_start] = "script_" + to_string(root_script_id);
					free(temp_buffer);
					cur_pos = tag_body_start + body_len;
				}

				out_script << "}";
				writeScriptFile(out_script_file, action.takeLiftedTryDefs(), out_script.str());
				emitOutOfBodyJumps(context, action, doaction_script_map);

				// Phase 6: queue the root DoAction inline at this tag's
				// position. The drain at ShowFrame/EndTag pops in FIFO order,
				// fixing the DoAction-A → PlaceObject → DoAction-B ordering.
				// Gate: skip during catch-up replay, but queue during the
				// target-frame scripts-only replay (g_tag_skip_mode=1).
				context.tag_main << "\t" << "if (!catch_up_mode || g_tag_skip_mode) actionQueueScript(app_context, script_"
								 << to_string(root_script_id) << ");" << endl;

				break;
			}
			
			case SWF_TAG_DO_INIT_ACTION:
			{
				// An AS3 SWF's AVM1 tags are inert — see SWF_TAG_DO_ACTION.
				if (is_as3)
				{
					printf("DoInitAction: ignored (FileAttributes AS3 bit set — AVM2 SWF)\n");
					break;
				}
				// SpriteId (UI16) — identifies which sprite this init action belongs to
				tag.setFieldCount(1);
				tag.configureNextField(SWF_FIELD_UI16);
				tag.parseFields(cur_pos);
				u16 init_sprite_id = (u16) tag.fields[0].value;

				std::string func_name = "script_" + to_string(next_script_i);

				context.out_script_header << endl << "void " << func_name << "(SWFAppContext* app_context);";

				ofstream out_script_file(context.output_scripts_folder + func_name + ".c", ios_base::out);
				// Try-helper mode lifts try bodies into STATIC functions that must
				// sit at file scope ahead of their caller, so the function text is
				// buffered and the lifted definitions are written out first.
				std::ostringstream out_script;
				out_script << "#include <recomp.h>" << endl
						   << "#include <setjmp.h>" << endl
						   << "#include \"script_decls.h\"" << endl << endl
						   << "void " << func_name << "(SWFAppContext* app_context)" << endl
						   << "{" << endl;
				out_script << "\t" << "char str_buffer[17];" << endl << endl;
				out_script << "\t" << "actionResetRegisters();" << endl << endl;

				next_script_i += 1;

				action.parseActions(context, cur_pos, out_script);

				out_script << "}";
				writeScriptFile(out_script_file, action.takeLiftedTryDefs(), out_script.str());

				// Buffer the call into the current-frame prologue so it
				// emits at the top of frame_N's body, before any same-frame
				// PlaceObject2/DoAction. Mirrors Ruffle's preload pass.
				// Gated on (!catch_up_mode || g_tag_skip_mode) and dispatched
				// via tagDoInitActionGuarded so the per-character once-only
				// guard short-circuits during script-only target replay.
				if (defined_chars.count(init_sprite_id))
					current_frame_init_actions
						<< "\ttagDoInitActionFrame(app_context, "
						<< charId(init_sprite_id) << ", " << func_name << ");"
						<< endl;
				else
				{
					s27_late_init_ids.insert(init_sprite_id);
					current_frame_init_actions
						<< "\ttagDoInitActionFrameLate(app_context, "
						<< charId(init_sprite_id) << ", " << func_name
						<< ", SWFRECOMP_INITDEF_" << init_sprite_id << ");"
						<< endl;
				}
				// s31 w2-init-action-order: the same init at the tag's own
				// position. The runtime queues it there and ignores the
				// prologue call (SWF_INIT_AT_TAG=0: the other way round).
				if (defined_chars.count(init_sprite_id))
					context.tag_main << "\ttagDoInitActionAtTag(app_context, "
									 << charId(init_sprite_id) << ", " << func_name << ");" << endl;
				else
					context.tag_main << "\ttagDoInitActionAtTagLate(app_context, "
									 << charId(init_sprite_id) << ", " << func_name
									 << ", SWFRECOMP_INITDEF_" << init_sprite_id << ");" << endl;

				break;
			}

			case SWF_TAG_DEFINE_FONT_INFO:
			case SWF_TAG_DEFINE_FONT_INFO_2:
			{
				// FontID(UI16), FontNameLen(UI8), FontName — an additional
				// embedded-font name for an already-defined font. A FontInfo
				// for a character id not yet defined is ignored (Flash;
				// fonts/embed_name_lookup BS-BX, CO). FontInfo's own bold and
				// italic flags (the byte after the name) are passed on: they are
				// the style of a DefineFont v1 face, which has none of its own;
				// the runtime ignores them for a DefineFont2/3 face
				// (fonts/embed_name_font_info_brute_force).
				char* info_end = cur_pos + tag.length;
				if (tag.length >= 3)
				{
					u16 info_font_id = (u8)cur_pos[0] | ((u8)cur_pos[1] << 8);
					u8 info_name_len = (u8)cur_pos[2];
					if (3 + (size_t)info_name_len <= tag.length && font_em_square.count(info_font_id))
					{
						std::string info_name(cur_pos + 3, info_name_len);
						while (!info_name.empty() && info_name.back() == '\0')
							info_name.pop_back();
						u8 info_flags = (3 + (size_t)info_name_len < tag.length)
							? (u8)cur_pos[3 + info_name_len] : 0;
						tag_init << endl << "\ttagRegisterFontName(app_context, "
						         << charId(info_font_id) << ", \""
						         << escapeFontNameForC(info_name) << "\", "
						         << ((info_flags & 0x02) ? "1" : "0") << ", "
						         << ((info_flags & 0x04) ? "1" : "0") << ");";
					}
				}
				cur_pos = info_end;

				break;
			}

			case SWF_TAG_PLACE_OBJECT:
			{
				// PlaceObject (tag 4): CharacterId(UI16), Depth(UI16), Matrix, optional CXFORM (RGB only)
				char* tag_end = cur_pos + tag.length;

				tag.setFieldCount(2);
				tag.configureNextField(SWF_FIELD_UI16);
				tag.configureNextField(SWF_FIELD_UI16);
				tag.parseFields(cur_pos);

				u16 char_id = (u16) tag.fields[0].value;
				u16 depth = (u16) tag.fields[1].value;

				// PlaceObject (tag 4) always names a character, so id 0 here is
				// a real reference — route it through the video alias. Symmetry
				// only: no corpus SWF places character 0 with tag 4.
				if (char_id == 0 && video_zero_alias != 0)
				{
					char_id = video_zero_alias;
				}

				// Place-before-define: PlaceObject (tag 4) referencing a char_id
				// that has not yet been registered by an earlier DefineSprite.
				// Flash treats this as a failed placement. Degrade to char_id=0
				// so the runtime takes the "modify" path, which is a benign no-op
				// when the depth has no prior placement (the typical fuzz case).
				if (char_id != 0 && !defined_chars.count(char_id))
				{
					char_id = 0;
				}

				size_t transform_id = current_transform;
				MATRIX matrix;
				parseMatrix(matrix);
				recompileMatrix(matrix, transform_data);
				current_transform += 1;

				u32 cxform_id = 0;

				// Optional CXFORM (RGB only — 3 channels, no alpha)
				if (cur_pos < tag_end)
				{
					u32 cur_byte_bits_left = 8;
					SWFTag cxform_tag;

					cxform_tag.clearFields();
					cxform_tag.setFieldCount(3);
					cxform_tag.configureNextField(SWF_FIELD_UB, 1);
					cxform_tag.configureNextField(SWF_FIELD_UB, 1);
					cxform_tag.configureNextField(SWF_FIELD_UB, 4);
					cxform_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);

					bool has_add = cxform_tag.fields[0].value & 1;
					bool has_mult = cxform_tag.fields[1].value & 1;
					u32 nbits = (u32) cxform_tag.fields[2].value;

					// Defaults: multiply = 256 (1.0), add = 0; alpha = identity
					s32 mult_r = 256, mult_g = 256, mult_b = 256, mult_a = 256;
					s32 add_r = 0, add_g = 0, add_b = 0, add_a = 0;

					if (has_mult)
					{
						cxform_tag.clearFields();
						cxform_tag.setFieldCount(3);
						cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
						cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
						cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
						cxform_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);

						mult_r = (s32) cxform_tag.fields[0].value;
						mult_g = (s32) cxform_tag.fields[1].value;
						mult_b = (s32) cxform_tag.fields[2].value;
					}

					if (has_add)
					{
						cxform_tag.clearFields();
						cxform_tag.setFieldCount(3);
						cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
						cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
						cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
						cxform_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);

						add_r = (s32) cxform_tag.fields[0].value;
						add_g = (s32) cxform_tag.fields[1].value;
						add_b = (s32) cxform_tag.fields[2].value;
					}

					if (cur_byte_bits_left != 8)
					{
						cur_pos += 1;
					}

					cxform_id = (u32) current_cxform;

					cxform_data << "\t" << to_string(mult_r) << "/256.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << to_string(mult_g) << "/256.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << to_string(mult_b) << "/256.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << to_string(mult_a) << "/256.0f," << endl
								<< "\t" << to_string(add_r) << "/255.0f," << endl
								<< "\t" << to_string(add_g) << "/255.0f," << endl
								<< "\t" << to_string(add_b) << "/255.0f," << endl
								<< "\t" << to_string(add_a) << "/255.0f," << endl;

					current_cxform += 1;
				}

				// PlaceObject1 has no move flag — always Place (is_replace=0).
				context.tag_main << "\t" << "tagPlaceObject2(app_context, " << to_string(depth) << ", " << charId(char_id) << ", " << to_string(transform_id) << ", " << to_string(cxform_id) << ", 0, 0);" << endl;

				break;
			}

			case SWF_TAG_PLACE_OBJECT_3:
			case SWF_TAG_PLACE_OBJECT_2:
			{
				bool is_po3 = (tag.code == SWF_TAG_PLACE_OBJECT_3);

				// PlaceObject3 extra flags byte
				bool has_filter_list = false;
				bool has_blend_mode = false;
				bool has_cache_as_bitmap = false;
				bool has_visible = false;
				bool has_opaque_background = false;
				bool has_class_name = false;
				bool has_image = false;

				// PO2: flags(UI8) + depth(UI16)
				// PO3: flags(UI8) + flags2(UI8) + depth(UI16)
				tag.setFieldCount(1);
				tag.configureNextField(SWF_FIELD_UI8);
				tag.parseFields(cur_pos);
				u8 flags = (u8) tag.fields[0].value;

				if (is_po3)
				{
					tag.clearFields();
					tag.setFieldCount(1);
					tag.configureNextField(SWF_FIELD_UI8);
					tag.parseFields(cur_pos);
					u8 flags2 = (u8) tag.fields[0].value;

					// PlaceObject3 flags2 bit layout (per SWF spec / Ruffle):
					// bit 0: HasFilterList
					// bit 1: HasBlendMode
					// bit 2: HasCacheAsBitmap
					// bit 3: HasClassName
					// bit 4: HasImage
					// bit 5: HasVisible
					// bit 6: OpaqueBackground
					has_filter_list = (flags2 & 0b00000001) != 0;
					has_blend_mode = (flags2 & 0b00000010) != 0;
					has_cache_as_bitmap = (flags2 & 0b00000100) != 0;
					has_class_name = (flags2 & 0b00001000) != 0;
					has_image = (flags2 & 0b00010000) != 0;
					has_visible = (flags2 & 0b00100000) != 0;
					has_opaque_background = (flags2 & 0b01000000) != 0;
				}

				tag.clearFields();
				tag.setFieldCount(1);
				tag.configureNextField(SWF_FIELD_UI16);
				tag.parseFields(cur_pos);
				u16 depth = (u16) tag.fields[0].value;

				bool has_clip_actions = (flags & 0b10000000) != 0;
				bool has_clip_depth = (flags & 0b01000000) != 0;
				bool has_name = (flags & 0b00100000) != 0;
				bool has_ratio = (flags & 0b00010000) != 0;
				bool has_color = (flags & 0b00001000) != 0;
				bool has_matrix = (flags & 0b00000100) != 0;
				bool has_character = (flags & 0b00000010) != 0;
				bool move = (flags & 0b00000001) != 0;

				// Skip ClassName (if HasClassName or (HasImage && HasCharacter))
				if (is_po3 && (has_class_name || (has_image && has_character)))
				{
					while (*cur_pos != '\0') cur_pos++;
					cur_pos++;
				}
				
				u16 char_id = 0;

				if (has_character)
				{
					tag.clearFields();
					tag.setFieldCount(1);

					tag.configureNextField(SWF_FIELD_UI16);

					tag.parseFields(cur_pos);

					char_id = (u16) tag.fields[0].value;
				}

				// HasCharacter + CharacterId 0 is a genuine placement of
				// character 0, but the runtime reads char_id 0 as "no
				// character / modify existing". Route it through the video
				// alias so the two cases stay distinguishable. No-op unless
				// this movie's DefineVideoStream claimed id 0.
				if (has_character && char_id == 0 && video_zero_alias != 0)
				{
					char_id = video_zero_alias;
				}

				// Place-before-define: PO2/3 referencing a char_id whose
				// DefineSprite has not been encountered yet in tag-stream order.
				// Flash treats this as a failed placement (no character placed,
				// no sprite frame scripts run). Degrade to a "modify" by clearing
				// has_character and char_id; the runtime no-ops modify when the
				// depth was previously empty, which is the fuzz pattern of
				// place-then-define-later. Anything Ruffle eagerly placed in this
				// situation is a Ruffle behavior we are intentionally not
				// matching — see RUFFLE_VS_FLASH_DIFFERENCES.md.
				if (has_character && char_id != 0 && !defined_chars.count(char_id))
				{
					has_character = false;
					char_id = 0;
				}

				std::string transform_name = "transform_" + to_string(num_finished_tags);
				
				size_t transform_id = current_transform;
				
				if (has_matrix)
				{
					MATRIX matrix;
					parseMatrix(matrix);

					recompileMatrix(matrix, transform_data);
					current_transform += 1;
				}

				else
				{
					transform_id = 0;
				}

				u32 cxform_id = 0;
				// The placement cxform's raw terms, kept for composing a
				// PlaceObject3 ColorMatrixFilter into it (PlaceCmCompose).
				s32 po_cx_mult[4] = {256, 256, 256, 256};
				s32 po_cx_add[4] = {0, 0, 0, 0};

				if (has_color)
				{
					// Parse CXFORMWITHALPHA
					u32 cur_byte_bits_left = 8;
					SWFTag cxform_tag;

					// Read HasAddTerms (1 bit), HasMultTerms (1 bit), Nbits (4 bits)
					cxform_tag.clearFields();
					cxform_tag.setFieldCount(3);
					cxform_tag.configureNextField(SWF_FIELD_UB, 1);
					cxform_tag.configureNextField(SWF_FIELD_UB, 1);
					cxform_tag.configureNextField(SWF_FIELD_UB, 4);
					cxform_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);

					bool has_add = cxform_tag.fields[0].value & 1;
					bool has_mult = cxform_tag.fields[1].value & 1;
					u32 nbits = (u32) cxform_tag.fields[2].value;

					// Default multiply = 256 (1.0 in 8.8 fixed-point), default add = 0
					s32 mult_r = 256, mult_g = 256, mult_b = 256, mult_a = 256;
					s32 add_r = 0, add_g = 0, add_b = 0, add_a = 0;

					if (has_mult)
					{
						cxform_tag.clearFields();
						cxform_tag.setFieldCount(4);
						cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
						cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
						cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
						cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
						cxform_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);

						mult_r = (s32) cxform_tag.fields[0].value;
						mult_g = (s32) cxform_tag.fields[1].value;
						mult_b = (s32) cxform_tag.fields[2].value;
						mult_a = (s32) cxform_tag.fields[3].value;
					}

					if (has_add)
					{
						cxform_tag.clearFields();
						cxform_tag.setFieldCount(4);
						cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
						cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
						cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
						cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
						cxform_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);

						add_r = (s32) cxform_tag.fields[0].value;
						add_g = (s32) cxform_tag.fields[1].value;
						add_b = (s32) cxform_tag.fields[2].value;
						add_a = (s32) cxform_tag.fields[3].value;
					}

					if (cur_byte_bits_left != 8)
					{
						cur_pos += 1;
					}

					cxform_id = (u32) current_cxform;
					po_cx_mult[0] = mult_r; po_cx_mult[1] = mult_g; po_cx_mult[2] = mult_b; po_cx_mult[3] = mult_a;
					po_cx_add[0] = add_r; po_cx_add[1] = add_g; po_cx_add[2] = add_b; po_cx_add[3] = add_a;

					// Write 20-float cxform matrix: 4x4 diagonal multiply + 4 additive
					// Row 0: R multiply
					cxform_data << "\t" << to_string(mult_r) << "/256.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
					// Row 1: G multiply
								<< "\t" << "0.0f," << endl
								<< "\t" << to_string(mult_g) << "/256.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
					// Row 2: B multiply
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << to_string(mult_b) << "/256.0f," << endl
								<< "\t" << "0.0f," << endl
					// Row 3: A multiply
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << "0.0f," << endl
								<< "\t" << to_string(mult_a) << "/256.0f," << endl
					// Row 4: Additive (RGBA)
								<< "\t" << to_string(add_r) << "/255.0f," << endl
								<< "\t" << to_string(add_g) << "/255.0f," << endl
								<< "\t" << to_string(add_b) << "/255.0f," << endl
								<< "\t" << to_string(add_a) << "/255.0f," << endl;

					current_cxform += 1;
				}

				// Parse remaining optional fields
				u16 ratio_val = 0;
				if (has_ratio)
				{
					tag.clearFields();
					tag.setFieldCount(1);
					tag.configureNextField(SWF_FIELD_UI16);
					tag.parseFields(cur_pos);
					ratio_val = (u16) tag.fields[0].value;
				}
				std::string instance_name_str;
				if (has_name)
				{
					// Capture instance name (null-terminated string)
					char* name_start = cur_pos;
					while (*cur_pos != '\0') cur_pos++;
					instance_name_str = std::string(name_start, cur_pos - name_start);
					cur_pos++; // skip null terminator
				}

				u16 clip_depth_val = 0;
				if (has_clip_depth)
				{
					tag.clearFields();
					tag.setFieldCount(1);
					tag.configureNextField(SWF_FIELD_UI16);
					tag.parseFields(cur_pos);
					clip_depth_val = (u16) tag.fields[0].value;
				}

				// PlaceObject3 extra fields: FilterList, BlendMode, BitmapCache, Visible, OpaqueBackground
				u8 blend_mode_val = 0;
				bool has_color_matrix = false;
				PlaceCmCompose po_cm;

				// Filter data (first visual filter wins)
				u8 parsed_filter_type = 0;
				double parsed_blur_x = 0, parsed_blur_y = 0;
				u8 parsed_filter_quality = 1;
				u8 parsed_filter_flags = 0;
				double parsed_filter_r = 0, parsed_filter_g = 0, parsed_filter_b = 0, parsed_filter_a = 0;
				double parsed_filter_strength = 1.0;
				double parsed_filter_angle = 0, parsed_filter_distance = 0;
				double parsed_highlight_r = 0, parsed_highlight_g = 0, parsed_highlight_b = 0, parsed_highlight_a = 0;
				// Extended filter data for mc.filters getter
				u8 ext_filter_type = 0; // 5=conv, 6=cm, 7=gradglow, 8=gradbevel
				float ext_cm_matrix[20] = {0};
				u8 ext_conv_mx = 0, ext_conv_my = 0;
				float ext_conv_matrix[25] = {0};
				float ext_conv_divisor = 1, ext_conv_bias = 0;
				u8 ext_conv_preserve_alpha = 1, ext_conv_clamp = 1;
				u8 ext_conv_color_r = 0, ext_conv_color_g = 0, ext_conv_color_b = 0, ext_conv_color_a = 0;
				u8 ext_grad_count = 0;
				u32 ext_grad_colors[16] = {0};
				float ext_grad_alphas[16] = {0};
				u8 ext_grad_ratios[16] = {0};

				// Multi-filter collection for tagBeginFilterList/tagAdd*/tagEndFilterList
				struct CollectedFilter {
					u8 type; // 1=blur, 2=DS, 3=glow, 4=bevel, 5=conv, 6=cm, 7=gradglow, 8=gradbevel
					double blur_x, blur_y;
					u8 quality, flags;
					double r, g, b, a;
					double strength, angle, distance;
					double hr, hg, hb, ha;
					float cm_matrix[20];
					u8 conv_mx, conv_my;
					float conv_matrix[25];
					float conv_divisor, conv_bias;
					u8 conv_preserve_alpha, conv_clamp;
					u8 conv_color_r, conv_color_g, conv_color_b, conv_color_a;
					u8 grad_count;
					u32 grad_colors[16];
					float grad_alphas[16];
					u8 grad_ratios[16];
				};
				CollectedFilter all_filters[16];
				u8 all_filter_count = 0;

				if (is_po3 && has_filter_list)
				{
					u8 num_filters = *(u8*) cur_pos; cur_pos += 1;
					for (u8 f = 0; f < num_filters; f++)
					{
						u8 filter_id = *(u8*) cur_pos; cur_pos += 1;
						switch (filter_id)
						{
							case 0: // DropShadowFilter (23 bytes)
							{
								u8 ds_r = *(u8*)cur_pos; u8 ds_g = *(u8*)(cur_pos+1);
								u8 ds_b = *(u8*)(cur_pos+2); u8 ds_a = *(u8*)(cur_pos+3);
								cur_pos += 4;
								u32 ds_blur_x_raw; memcpy(&ds_blur_x_raw, cur_pos, 4); cur_pos += 4;
								u32 ds_blur_y_raw; memcpy(&ds_blur_y_raw, cur_pos, 4); cur_pos += 4;
								u32 ds_angle_raw; memcpy(&ds_angle_raw, cur_pos, 4); cur_pos += 4;
								u32 ds_dist_raw; memcpy(&ds_dist_raw, cur_pos, 4); cur_pos += 4;
								u16 ds_strength_raw; memcpy(&ds_strength_raw, cur_pos, 2); cur_pos += 2;
								u8 ds_flags_byte = *(u8*)cur_pos; cur_pos += 1;
								if (parsed_filter_type == 0) {
									parsed_filter_type = 2;
									parsed_filter_r = ds_r / 255.0;
									parsed_filter_g = ds_g / 255.0;
									parsed_filter_b = ds_b / 255.0;
									parsed_filter_a = ds_a / 255.0;
									parsed_blur_x = (double)(s32)ds_blur_x_raw / 65536.0;
									parsed_blur_y = (double)(s32)ds_blur_y_raw / 65536.0;
									parsed_filter_angle = (double)(s32)ds_angle_raw / 65536.0;
									parsed_filter_distance = (double)(s32)ds_dist_raw / 65536.0;
									parsed_filter_strength = (double)ds_strength_raw / 256.0;
									parsed_filter_quality = ds_flags_byte & 0x1F;  // bits 0-4
									if (parsed_filter_quality == 0) parsed_filter_quality = 1;
									parsed_filter_flags = (ds_flags_byte >> 5) & 0x07;  // bits 5-7
								}
								if (all_filter_count < 16) {
									auto& cf = all_filters[all_filter_count++];
									memset(&cf, 0, sizeof(cf));
									cf.type = 2; // DropShadow
									cf.r = ds_r / 255.0; cf.g = ds_g / 255.0; cf.b = ds_b / 255.0; cf.a = ds_a / 255.0;
									cf.blur_x = (double)(s32)ds_blur_x_raw / 65536.0;
									cf.blur_y = (double)(s32)ds_blur_y_raw / 65536.0;
									cf.angle = (double)(s32)ds_angle_raw / 65536.0;
									cf.distance = (double)(s32)ds_dist_raw / 65536.0;
									cf.strength = (double)ds_strength_raw / 256.0;
									cf.quality = ds_flags_byte & 0x1F;
									if (cf.quality == 0) cf.quality = 1;
									cf.flags = (ds_flags_byte >> 5) & 0x07;
								}
								break;
							}
							case 1: // BlurFilter (9 bytes)
							{
								u32 bl_x_raw; memcpy(&bl_x_raw, cur_pos, 4); cur_pos += 4;
								u32 bl_y_raw; memcpy(&bl_y_raw, cur_pos, 4); cur_pos += 4;
								u8 bl_flags = *(u8*)cur_pos; cur_pos += 1;
								if (parsed_filter_type == 0) {
									parsed_filter_type = 1;
									parsed_blur_x = (double)(s32)bl_x_raw / 65536.0;
									parsed_blur_y = (double)(s32)bl_y_raw / 65536.0;
									parsed_filter_quality = (bl_flags >> 3) & 0x1F;  // UB[5] = bits 7-3 (MSB first)
									if (parsed_filter_quality == 0) parsed_filter_quality = 1;
								}
								if (all_filter_count < 16) {
									auto& cf = all_filters[all_filter_count++];
									memset(&cf, 0, sizeof(cf));
									cf.type = 1; // Blur
									cf.blur_x = (double)(s32)bl_x_raw / 65536.0;
									cf.blur_y = (double)(s32)bl_y_raw / 65536.0;
									cf.quality = (bl_flags >> 3) & 0x1F;
									if (cf.quality == 0) cf.quality = 1;
								}
								break;
							}
							case 2: // GlowFilter (15 bytes)
							{
								u8 gl_r = *(u8*)cur_pos; u8 gl_g = *(u8*)(cur_pos+1);
								u8 gl_b = *(u8*)(cur_pos+2); u8 gl_a = *(u8*)(cur_pos+3);
								cur_pos += 4;
								u32 gl_blur_x_raw; memcpy(&gl_blur_x_raw, cur_pos, 4); cur_pos += 4;
								u32 gl_blur_y_raw; memcpy(&gl_blur_y_raw, cur_pos, 4); cur_pos += 4;
								u16 gl_strength_raw; memcpy(&gl_strength_raw, cur_pos, 2); cur_pos += 2;
								u8 gl_flags = *(u8*)cur_pos; cur_pos += 1;
								if (parsed_filter_type == 0) {
									parsed_filter_type = 3;
									parsed_filter_r = gl_r / 255.0;
									parsed_filter_g = gl_g / 255.0;
									parsed_filter_b = gl_b / 255.0;
									parsed_filter_a = gl_a / 255.0;
									parsed_blur_x = (double)(s32)gl_blur_x_raw / 65536.0;
									parsed_blur_y = (double)(s32)gl_blur_y_raw / 65536.0;
									parsed_filter_strength = (double)gl_strength_raw / 256.0;
									parsed_filter_quality = gl_flags & 0x1F;  // bits 0-4
									if (parsed_filter_quality == 0) parsed_filter_quality = 1;
									parsed_filter_flags = (gl_flags >> 5) & 0x07;  // bits 5-7
								}
								if (all_filter_count < 16) {
									auto& cf = all_filters[all_filter_count++];
									memset(&cf, 0, sizeof(cf));
									cf.type = 3; // Glow
									cf.r = gl_r / 255.0; cf.g = gl_g / 255.0; cf.b = gl_b / 255.0; cf.a = gl_a / 255.0;
									cf.blur_x = (double)(s32)gl_blur_x_raw / 65536.0;
									cf.blur_y = (double)(s32)gl_blur_y_raw / 65536.0;
									cf.strength = (double)gl_strength_raw / 256.0;
									cf.quality = gl_flags & 0x1F;
									if (cf.quality == 0) cf.quality = 1;
									cf.flags = (gl_flags >> 5) & 0x07;
								}
								break;
							}
							case 3: // BevelFilter (27 bytes)
							{
								// SWF stores HIGHLIGHT first, SHADOW second (spec text is wrong per Ruffle)
								u8 bv_hr = *(u8*)cur_pos; u8 bv_hg = *(u8*)(cur_pos+1);
								u8 bv_hb = *(u8*)(cur_pos+2); u8 bv_ha = *(u8*)(cur_pos+3);
								cur_pos += 4;
								u8 bv_sr = *(u8*)cur_pos; u8 bv_sg = *(u8*)(cur_pos+1);
								u8 bv_sb = *(u8*)(cur_pos+2); u8 bv_sa = *(u8*)(cur_pos+3);
								cur_pos += 4;
								u32 bv_blur_x_raw; memcpy(&bv_blur_x_raw, cur_pos, 4); cur_pos += 4;
								u32 bv_blur_y_raw; memcpy(&bv_blur_y_raw, cur_pos, 4); cur_pos += 4;
								u32 bv_angle_raw; memcpy(&bv_angle_raw, cur_pos, 4); cur_pos += 4;
								u32 bv_dist_raw; memcpy(&bv_dist_raw, cur_pos, 4); cur_pos += 4;
								u16 bv_strength_raw; memcpy(&bv_strength_raw, cur_pos, 2); cur_pos += 2;
								u8 bv_flags_byte = *(u8*)cur_pos; cur_pos += 1;
								if (parsed_filter_type == 0) {
									parsed_filter_type = 4; // bevel
									parsed_filter_r = bv_sr / 255.0;
									parsed_filter_g = bv_sg / 255.0;
									parsed_filter_b = bv_sb / 255.0;
									parsed_filter_a = bv_sa / 255.0;
									parsed_highlight_r = bv_hr / 255.0;
									parsed_highlight_g = bv_hg / 255.0;
									parsed_highlight_b = bv_hb / 255.0;
									parsed_highlight_a = bv_ha / 255.0;
									parsed_blur_x = (double)(s32)bv_blur_x_raw / 65536.0;
									parsed_blur_y = (double)(s32)bv_blur_y_raw / 65536.0;
									parsed_filter_angle = (double)(s32)bv_angle_raw / 65536.0;
									parsed_filter_distance = (double)(s32)bv_dist_raw / 65536.0;
									parsed_filter_strength = (double)bv_strength_raw / 256.0;
									parsed_filter_quality = bv_flags_byte & 0x0F;  // bits 0-3
									if (parsed_filter_quality == 0) parsed_filter_quality = 1;
									parsed_filter_flags = (bv_flags_byte >> 4) & 0x0F;  // bits 4-7
								}
								if (all_filter_count < 16) {
									auto& cf = all_filters[all_filter_count++];
									memset(&cf, 0, sizeof(cf));
									cf.type = 4; // Bevel
									cf.r = bv_sr / 255.0; cf.g = bv_sg / 255.0; cf.b = bv_sb / 255.0; cf.a = bv_sa / 255.0;
									cf.hr = bv_hr / 255.0; cf.hg = bv_hg / 255.0; cf.hb = bv_hb / 255.0; cf.ha = bv_ha / 255.0;
									cf.blur_x = (double)(s32)bv_blur_x_raw / 65536.0;
									cf.blur_y = (double)(s32)bv_blur_y_raw / 65536.0;
									cf.angle = (double)(s32)bv_angle_raw / 65536.0;
									cf.distance = (double)(s32)bv_dist_raw / 65536.0;
									cf.strength = (double)bv_strength_raw / 256.0;
									cf.quality = bv_flags_byte & 0x0F;
									if (cf.quality == 0) cf.quality = 1;
									cf.flags = (bv_flags_byte >> 4) & 0x0F;
								}
								break;
							}
							case 4: // GradientGlowFilter
							{
								u8 nc = *(u8*) cur_pos; cur_pos += 1;
								// Colors: RGBA[nc] then Ratios: UI8[nc]
								u8* color_start = (u8*)cur_pos;
								u8 last_r = 0, last_g = 0, last_b = 0, last_a = 255;
								for (u8 ci = 0; ci < nc; ci++) {
									last_r = *(u8*)(cur_pos + ci*4);
									last_g = *(u8*)(cur_pos + ci*4 + 1);
									last_b = *(u8*)(cur_pos + ci*4 + 2);
									last_a = *(u8*)(cur_pos + ci*4 + 3);
								}
								cur_pos += nc * 4; // colors
								u8* ratio_start = (u8*)cur_pos;
								cur_pos += nc;     // ratios
								u32 gg_bx; memcpy(&gg_bx, cur_pos, 4); cur_pos += 4;
								u32 gg_by; memcpy(&gg_by, cur_pos, 4); cur_pos += 4;
								u32 gg_ang; memcpy(&gg_ang, cur_pos, 4); cur_pos += 4;
								u32 gg_dist; memcpy(&gg_dist, cur_pos, 4); cur_pos += 4;
								u16 gg_str; memcpy(&gg_str, cur_pos, 2); cur_pos += 2;
								u8 gg_fl = *(u8*)cur_pos; cur_pos += 1;
								if (parsed_filter_type == 0) {
									parsed_filter_type = 3; // approximate as glow for rendering
									parsed_filter_r = last_r / 255.0;
									parsed_filter_g = last_g / 255.0;
									parsed_filter_b = last_b / 255.0;
									parsed_filter_a = last_a / 255.0;
									parsed_blur_x = (float)(s32)gg_bx / 65536.0f;
									parsed_blur_y = (float)(s32)gg_by / 65536.0f;
									parsed_filter_angle = (float)(s32)gg_ang / 65536.0f;
									parsed_filter_distance = (float)(s32)gg_dist / 65536.0f;
									parsed_filter_strength = (float)gg_str / 256.0f;
									// GradientGlow/Bevel flags: InnerShadow(7) Knockout(6) CompositeSource(5) OnTop(4) Passes(3-0)
									parsed_filter_quality = gg_fl & 0x0F;
									if (parsed_filter_quality == 0) parsed_filter_quality = 1;
									// parsed_filter_flags feeds tagSetFilter, which the renderer
									// reads with the layout of the filter TYPE it was mapped to
									// (here: glow). Bit 0 must therefore be compositeSource, not
									// onTop — an onTop-in-bit-0 encoding made every gradient glow
									// look like hideObject and drop its own source. onTop has no
									// meaning for a glow and is discarded; mc.filters reflection
									// uses the separate all_filters entry (cf.flags) below.
									u8 inner = (gg_fl >> 7) & 1;
									u8 knockout = (gg_fl >> 6) & 1;
									u8 composite_src = (gg_fl >> 5) & 1;
									parsed_filter_flags = (inner << 2) | (knockout << 1) | composite_src;
									// Store full gradient data for mc.filters
									ext_filter_type = 7; // GradientGlow
									ext_grad_count = nc < 16 ? nc : 16;
									for (u8 ci = 0; ci < ext_grad_count; ci++) {
										u8 cr = color_start[ci*4], cg = color_start[ci*4+1];
										u8 cb = color_start[ci*4+2], ca = color_start[ci*4+3];
										ext_grad_colors[ci] = ((u32)cr << 16) | ((u32)cg << 8) | cb;
										ext_grad_alphas[ci] = ca / 255.0f;
										ext_grad_ratios[ci] = ratio_start[ci];
									}
								}
								if (all_filter_count < 16) {
									auto& cf = all_filters[all_filter_count++];
									memset(&cf, 0, sizeof(cf));
									cf.type = 7; // GradientGlow
									cf.blur_x = (double)(s32)gg_bx / 65536.0;
									cf.blur_y = (double)(s32)gg_by / 65536.0;
									cf.angle = (double)(s32)gg_ang / 65536.0;
									cf.distance = (double)(s32)gg_dist / 65536.0;
									cf.strength = (double)gg_str / 256.0;
									cf.quality = gg_fl & 0x0F;
									if (cf.quality == 0) cf.quality = 1;
									u8 gg_inner = (gg_fl >> 7) & 1;
									u8 gg_knockout = (gg_fl >> 6) & 1;
									u8 gg_on_top = (gg_fl >> 4) & 1;
									cf.flags = (gg_inner << 2) | (gg_knockout << 1) | gg_on_top;
									cf.grad_count = nc < 16 ? nc : 16;
									for (u8 ci = 0; ci < cf.grad_count; ci++) {
										u8 cr = color_start[ci*4], cg = color_start[ci*4+1];
										u8 cb = color_start[ci*4+2], ca = color_start[ci*4+3];
										cf.grad_colors[ci] = ((u32)cr << 16) | ((u32)cg << 8) | cb;
										cf.grad_alphas[ci] = ca / 255.0f;
										cf.grad_ratios[ci] = ratio_start[ci];
									}
								}
								break;
							}
							case 5: // ConvolutionFilter
							{
								u8 mx = *(u8*) cur_pos; cur_pos += 1;
								u8 my = *(u8*) cur_pos; cur_pos += 1;
								float cv_divisor; memcpy(&cv_divisor, cur_pos, 4); cur_pos += 4;
								float cv_bias; memcpy(&cv_bias, cur_pos, 4); cur_pos += 4;
								u8* matrix_start = (u8*)cur_pos;
								int matrix_count = mx * my;
								cur_pos += matrix_count * 4; // matrix FLOAT[mx*my]
								u8 cv_def_r = *(u8*)cur_pos; u8 cv_def_g = *(u8*)(cur_pos+1);
								u8 cv_def_b = *(u8*)(cur_pos+2); u8 cv_def_a = *(u8*)(cur_pos+3);
								cur_pos += 4; // default color RGBA
								u8 cv_fl = *(u8*)cur_pos; cur_pos += 1;
								if (parsed_filter_type == 0) {
									parsed_filter_type = 1; // approximate as blur for rendering
									parsed_blur_x = (float)mx;
									parsed_blur_y = (float)my;
									parsed_filter_quality = 1;
									parsed_filter_strength = 1.0f;
									// Store full convolution data for mc.filters
									ext_filter_type = 5; // Convolution
									ext_conv_mx = mx;
									ext_conv_my = my;
									ext_conv_divisor = cv_divisor;
									ext_conv_bias = cv_bias;
									int n = matrix_count < 25 ? matrix_count : 25;
									for (int ci = 0; ci < n; ci++)
										memcpy(&ext_conv_matrix[ci], matrix_start + ci*4, 4);
									ext_conv_clamp = (cv_fl >> 1) & 1;
									ext_conv_preserve_alpha = cv_fl & 1;
									ext_conv_color_r = cv_def_r;
									ext_conv_color_g = cv_def_g;
									ext_conv_color_b = cv_def_b;
									ext_conv_color_a = cv_def_a;
								}
								if (all_filter_count < 16) {
									auto& cf = all_filters[all_filter_count++];
									memset(&cf, 0, sizeof(cf));
									cf.type = 5; // Convolution
									cf.conv_mx = mx; cf.conv_my = my;
									cf.conv_divisor = cv_divisor; cf.conv_bias = cv_bias;
									int cn = matrix_count < 25 ? matrix_count : 25;
									for (int ci = 0; ci < cn; ci++)
										memcpy(&cf.conv_matrix[ci], matrix_start + ci*4, 4);
									cf.conv_clamp = (cv_fl >> 1) & 1;
									cf.conv_preserve_alpha = cv_fl & 1;
									cf.conv_color_r = cv_def_r; cf.conv_color_g = cv_def_g;
									cf.conv_color_b = cv_def_b; cf.conv_color_a = cv_def_a;
								}
								break;
							}
							case 6: // ColorMatrixFilter — 20 FLOAT values (80 bytes)
							{
								// Read 20 floats (row-major 4x5: rows=R,G,B,A, cols=R,G,B,A,bias)
								float cm[20];
								memcpy(cm, cur_pos, 80);
								cur_pos += 80;

								// Store raw matrix for mc.filters getter
								if (ext_filter_type == 0) {
									ext_filter_type = 6; // ColorMatrix
									memcpy(ext_cm_matrix, cm, 80);
								}

								// Fold into the placement cxform (emitted once, after
								// the list, as cx ∘ CM_n ∘ … ∘ CM_1).
								has_color_matrix = true;
								po_cm.apply(cm);
								if (all_filter_count < 16) {
									auto& cf = all_filters[all_filter_count++];
									memset(&cf, 0, sizeof(cf));
									cf.type = 6; // ColorMatrix
									memcpy(cf.cm_matrix, cm, 80);
								}
								break;
							}
							case 7: // GradientBevelFilter
							{
								u8 nc = *(u8*) cur_pos; cur_pos += 1;
								// Colors: RGBA[nc] then Ratios: UI8[nc]
								u8* color_start = (u8*)cur_pos;
								// Use first non-transparent color as shadow, last as highlight
								u8 gb_sr = 0, gb_sg = 0, gb_sb = 0, gb_sa = 255;
								u8 gb_hr = 255, gb_hg = 255, gb_hb = 255, gb_ha = 255;
								if (nc >= 2) {
									gb_sr = *(u8*)(cur_pos); gb_sg = *(u8*)(cur_pos+1);
									gb_sb = *(u8*)(cur_pos+2); gb_sa = *(u8*)(cur_pos+3);
									u8 li = nc - 1;
									gb_hr = *(u8*)(cur_pos + li*4); gb_hg = *(u8*)(cur_pos + li*4+1);
									gb_hb = *(u8*)(cur_pos + li*4+2); gb_ha = *(u8*)(cur_pos + li*4+3);
								} else if (nc == 1) {
									gb_sr = *(u8*)cur_pos; gb_sg = *(u8*)(cur_pos+1);
									gb_sb = *(u8*)(cur_pos+2); gb_sa = *(u8*)(cur_pos+3);
								}
								cur_pos += nc * 4; // colors
								u8* ratio_start = (u8*)cur_pos;
								cur_pos += nc;     // ratios
								u32 gb_bx; memcpy(&gb_bx, cur_pos, 4); cur_pos += 4;
								u32 gb_by; memcpy(&gb_by, cur_pos, 4); cur_pos += 4;
								u32 gb_ang; memcpy(&gb_ang, cur_pos, 4); cur_pos += 4;
								u32 gb_dist; memcpy(&gb_dist, cur_pos, 4); cur_pos += 4;
								u16 gb_str; memcpy(&gb_str, cur_pos, 2); cur_pos += 2;
								u8 gb_fl = *(u8*)cur_pos; cur_pos += 1;
								if (parsed_filter_type == 0) {
									parsed_filter_type = 4; // approximate as bevel for rendering
									parsed_filter_r = gb_sr / 255.0;
									parsed_filter_g = gb_sg / 255.0;
									parsed_filter_b = gb_sb / 255.0;
									parsed_filter_a = gb_sa / 255.0;
									parsed_highlight_r = gb_hr / 255.0;
									parsed_highlight_g = gb_hg / 255.0;
									parsed_highlight_b = gb_hb / 255.0;
									parsed_highlight_a = gb_ha / 255.0;
									parsed_blur_x = (float)(s32)gb_bx / 65536.0f;
									parsed_blur_y = (float)(s32)gb_by / 65536.0f;
									parsed_filter_angle = (float)(s32)gb_ang / 65536.0f;
									parsed_filter_distance = (float)(s32)gb_dist / 65536.0f;
									parsed_filter_strength = (float)gb_str / 256.0f;
									// GradientBevel flags: InnerShadow(7) Knockout(6) CompositeSource(5) OnTop(4) Passes(3-0)
									parsed_filter_quality = gb_fl & 0x0F;
									if (parsed_filter_quality == 0) parsed_filter_quality = 1;
									// Mapped to filter type 4 (bevel), so use the BEVEL flag layout
									// the renderer decodes: bit0 onTop, bit1 compositeSource,
									// bit2 knockout, bit3 inner. (The old 3-bit glow-shaped packing
									// put knockout where compositeSource belongs.)
									u8 gb_inner = (gb_fl >> 7) & 1;
									u8 gb_knockout = (gb_fl >> 6) & 1;
									u8 gb_composite = (gb_fl >> 5) & 1;
									u8 gb_on_top = (gb_fl >> 4) & 1;
									parsed_filter_flags = (gb_inner << 3) | (gb_knockout << 2)
									                    | (gb_composite << 1) | gb_on_top;
									// Store full gradient data for mc.filters
									ext_filter_type = 8; // GradientBevel
									ext_grad_count = nc < 16 ? nc : 16;
									for (u8 ci = 0; ci < ext_grad_count; ci++) {
										u8 cr = color_start[ci*4], cg = color_start[ci*4+1];
										u8 cb = color_start[ci*4+2], ca = color_start[ci*4+3];
										ext_grad_colors[ci] = ((u32)cr << 16) | ((u32)cg << 8) | cb;
										ext_grad_alphas[ci] = ca / 255.0f;
										ext_grad_ratios[ci] = ratio_start[ci];
									}
								}
								if (all_filter_count < 16) {
									auto& cf = all_filters[all_filter_count++];
									memset(&cf, 0, sizeof(cf));
									cf.type = 8; // GradientBevel
									cf.blur_x = (double)(s32)gb_bx / 65536.0;
									cf.blur_y = (double)(s32)gb_by / 65536.0;
									cf.angle = (double)(s32)gb_ang / 65536.0;
									cf.distance = (double)(s32)gb_dist / 65536.0;
									cf.strength = (double)gb_str / 256.0;
									cf.quality = gb_fl & 0x0F;
									if (cf.quality == 0) cf.quality = 1;
									u8 gbi = (gb_fl >> 7) & 1;
									u8 gbk = (gb_fl >> 6) & 1;
									u8 gbt = (gb_fl >> 4) & 1;
									cf.flags = (gbi << 2) | (gbk << 1) | gbt;
									cf.grad_count = nc < 16 ? nc : 16;
									for (u8 ci = 0; ci < cf.grad_count; ci++) {
										u8 cr = color_start[ci*4], cg = color_start[ci*4+1];
										u8 cb = color_start[ci*4+2], ca = color_start[ci*4+3];
										cf.grad_colors[ci] = ((u32)cr << 16) | ((u32)cg << 8) | cb;
										cf.grad_alphas[ci] = ca / 255.0f;
										cf.grad_ratios[ci] = ratio_start[ci];
									}
								}
								break;
							}
						}
					}
				}

				if (is_po3 && has_blend_mode)
				{
					blend_mode_val = *(u8*) cur_pos; cur_pos += 1;
				}

				u8 cab_set = 0;
				if (is_po3 && has_cache_as_bitmap)
				{
					// PlaceObject3 BitmapCache UI8. Ruffle
					// (display_object.rs:2534) treats any non-zero value as
					// "cacheAsBitmap = true"; the flag being ABSENT leaves the
					// preference untouched, which is why this is emitted as its
					// own call rather than a tagPlaceObject* parameter.
					cab_set = (*(u8*) cur_pos != 0) ? 1u : 0u;
					cur_pos += 1;
				}

				u8 visible_val = 1;
				if (is_po3 && has_visible)
				{
					// PlaceObject3 Visible UI8. Ruffle display_object.rs:2592
					// applies it only for SWF version >= 11 (0 = hidden).
					visible_val = (*(u8*) cur_pos != 0) ? 1u : 0u;
					cur_pos += 1;
				}

				u8 opaque_bg_set = 0;
				u32 opaque_bg_rgb = 0;
				if (is_po3 && has_opaque_background)
				{
					// BackgroundColor is RGBA. Ruffle display_object.rs:2543
					// applies the field only for SWF version >= 11, and treats
					// alpha == 0 as "clear the background" — the alpha is then
					// forced to 255 for everything that survives.
					u8 bg_r = ((u8*) cur_pos)[0];
					u8 bg_g = ((u8*) cur_pos)[1];
					u8 bg_b = ((u8*) cur_pos)[2];
					u8 bg_a = ((u8*) cur_pos)[3];
					cur_pos += 4;
					if (header.version >= 11)
					{
						opaque_bg_set = (bg_a > 0) ? 1u : 0u;
						opaque_bg_rgb = ((u32) bg_r << 16) | ((u32) bg_g << 8) | (u32) bg_b;
					}
				}

				// ColorMatrixFilters: one cxform = placement cx ∘ CM_n ∘ … ∘ CM_1,
				// unless the fold is inexact (PlaceCmCompose::live): then the
				// list's type-6 members render as filter passes.
				bool cm_live = has_color_matrix && po_cm.live(po_cx_mult, po_cx_add,
					context.shape_char_ids.count(char_id) > 0);
				// s27 w2-applyfilter-cm: the cxform the placement has WITHOUT the
				// fold, restored when AS replaces the filter list
				// (tagSetColorMatrixFolded; action.c avm1ApplyRuntimeFiltersToEntry).
				u32 po_plain_cxform_id = cxform_id;
				bool cm_folded = has_color_matrix && !cm_live;
				if (has_color_matrix && !cm_live)
				{
					po_cm.emit(cxform_data, po_cx_mult, po_cx_add);
					cxform_id = (u32) current_cxform;
					current_cxform += 1;
				}

				// Parse clip actions if present
				std::string clip_actions_var;
				size_t clip_action_count = 0;

				if (has_clip_actions)
				{
					// CLIPACTIONS: Reserved(UI16), AllEventFlags(UI16 or UI32)
					tag.clearFields();
					tag.setFieldCount(1);
					tag.configureNextField(SWF_FIELD_UI16);
					tag.parseFields(cur_pos);
					// Reserved = 0, ignore

					u32 all_event_flags;
					if (header.version >= 6)
					{
						tag.clearFields();
						tag.setFieldCount(1);
						tag.configureNextField(SWF_FIELD_UI32, 32);
						tag.parseFields(cur_pos);
						all_event_flags = (u32) tag.fields[0].value;
					}
					else
					{
						tag.clearFields();
						tag.setFieldCount(1);
						tag.configureNextField(SWF_FIELD_UI16);
						tag.parseFields(cur_pos);
						all_event_flags = (u32)(u16) tag.fields[0].value;
					}

					// Parse CLIPACTIONRECORD entries
					struct ClipActionEntry { u32 event_flags; std::string func_name; };
					std::vector<ClipActionEntry> clip_entries;

					size_t clip_action_iter = 0;
					while (all_event_flags != 0)
					{
						if (++clip_action_iter > 1000)
						{
							fprintf(stderr, "Warning: clip action parsing exceeded 1000 entries, skipping rest\n");
							break;
						}

						// EventFlags (UI16 or UI32)
						u32 event_flags;
						if (header.version >= 6)
						{
							tag.clearFields();
							tag.setFieldCount(1);
							tag.configureNextField(SWF_FIELD_UI32, 32);
							tag.parseFields(cur_pos);
							event_flags = (u32) tag.fields[0].value;
						}
						else
						{
							tag.clearFields();
							tag.setFieldCount(1);
							tag.configureNextField(SWF_FIELD_UI16);
							tag.parseFields(cur_pos);
							event_flags = (u32)(u16) tag.fields[0].value;
						}

						if (event_flags == 0)
							break; // ClipActionEndFlag

						// ActionRecordSize (UI32)
						tag.clearFields();
						tag.setFieldCount(1);
						tag.configureNextField(SWF_FIELD_UI32, 32);
						tag.parseFields(cur_pos);
						u32 action_size = (u32) tag.fields[0].value;

						// Optional KeyCode (UI8) if ClipEventKeyPress is set
						if (event_flags & 0x20000) // ClipEventKeyPress
						{
							cur_pos += 1; // skip KeyCode
							action_size -= 1;
						}

						// AllEventFlags is a dispatch FILTER (Flash behavior; Ruffle
						// 8c5ca9d4d "Do not dispatch clip events not present in
						// allEventFlags"): a record's effective events are
						// event_flags & all_event_flags. Fully-masked records still
						// get parsed below (parseActions is self-terminating and
						// robust to lying ActionRecordSize values — key test
						// avm1/bad_placeobject_clipaction) but are not registered.
						// Key test: avm1/placeobject_all_event_flags.
						u32 effective_flags = event_flags & all_event_flags;

						// Generate script function for this clip action
						std::string func_name = "clip_action_" + to_string(next_script_i);
						context.out_script_header << endl << "void " << func_name << "(SWFAppContext* app_context);";

						ofstream out_script_file(context.output_scripts_folder + "script_" + to_string(next_script_i) + ".c", ios_base::out);
						// Try-helper mode lifts try bodies into STATIC functions that must
						// sit at file scope ahead of their caller, so the function text is
						// buffered and the lifted definitions are written out first.
						std::ostringstream out_script;
						out_script << "#include <recomp.h>" << endl
								   << "#include <setjmp.h>" << endl
								   << "#include \"script_decls.h\"" << endl << endl
								   << "void " << func_name << "(SWFAppContext* app_context)" << endl
								   << "{" << endl;
						out_script << "\t" << "char str_buffer[17];" << endl << endl;
						out_script << "\t" << "actionResetRegisters();" << endl << endl;
						next_script_i += 1;

						action.parseActions(context, cur_pos, out_script);
						out_script << "}";
						writeScriptFile(out_script_file, action.takeLiftedTryDefs(), out_script.str());

						if (effective_flags != 0)
							clip_entries.push_back({ effective_flags, func_name });
					}

					if (!clip_entries.empty())
					{
						clip_actions_var = "clip_actions_" + to_string(num_finished_tags);

						sprite_forward_decls << "extern ClipAction " << clip_actions_var << "[];" << endl;
						sprite_definitions << "ClipAction " << clip_actions_var << "[] =" << endl
										   << "{" << endl;
						for (auto& ca : clip_entries)
						{
							sprite_definitions << "\t" << "{ 0x" << std::hex << ca.event_flags << std::dec
											   << ", " << ca.func_name << " }," << endl;
						}
						sprite_definitions << "};" << endl << endl;

						clip_action_count = clip_entries.size();
					}
				}

				// Emit instance name BEFORE placement so g_pending_instance_name prevents
				// auto-naming and counter increment. For clip-action cases, the name is
				// already emitted before placement below (guarded by clip_action_count > 0).
				// Use `has_name` so an explicit empty name ("") is still propagated — Ming's
				// instanceNameTest distinguishes `setName("")` (target "/") from "no name"
				// (auto-named "/instanceN").
				if (has_name && clip_action_count == 0)
				{
					std::string escaped_name = "";
					for (char c : instance_name_str) {
						if (c == '"' || c == '\\') escaped_name += '\\';
						escaped_name += c;
					}
					context.tag_main << "\t" << "tagSetInstanceName(app_context, " << to_string(depth) << ", \"" << escaped_name << "\");" << endl;
				}

				// is_replace_swf: per the SWF spec, a PlaceObject2/3 tag is a "Replace"
				// when both PlaceFlagMove and PlaceFlagHasCharacter are set. Tags with
				// only PlaceFlagHasCharacter are "Place" (must fail on occupied depths
				// per Phase 3). Modify (char_id == 0) is unaffected by this flag.
				u8 is_replace_swf = (move && has_character) ? 1u : 0u;

				// Emit the place call
				if (blend_mode_val > 1)
				{
					context.tag_main << "\t" << "tagPlaceObject3(app_context, " << to_string(depth) << ", " << charId(char_id) << ", " << to_string(transform_id) << ", " << to_string(cxform_id) << ", " << to_string(clip_depth_val) << ", " << to_string(blend_mode_val) << ", " << to_string((unsigned) is_replace_swf) << ");" << endl;
				}
				else if (has_ratio && clip_action_count > 0)
				{
					// When clip actions are present, emit instance name BEFORE placement
					if (has_name)
					{
						std::string escaped_name = "";
						for (char c : instance_name_str) {
							if (c == '"' || c == '\\') escaped_name += '\\';
							escaped_name += c;
						}
						context.tag_main << "\t" << "tagSetInstanceName(app_context, " << to_string(depth) << ", \"" << escaped_name << "\");" << endl;
					}
					context.tag_main << "\t" << "tagPlaceObject2RatioWithClipActions(app_context, " << to_string(depth) << ", " << charId(char_id) << ", " << to_string(transform_id) << ", " << to_string(cxform_id) << ", " << to_string(clip_depth_val) << ", " << to_string(ratio_val) << ", " << clip_actions_var << ", " << to_string(clip_action_count) << ", " << to_string((unsigned) is_replace_swf) << ");" << endl;
				}
				else if (has_ratio)
				{
					context.tag_main << "\t" << "tagPlaceObject2Ratio(app_context, " << to_string(depth) << ", " << charId(char_id) << ", " << to_string(transform_id) << ", " << to_string(cxform_id) << ", " << to_string(clip_depth_val) << ", " << to_string(ratio_val) << ", " << to_string((unsigned) is_replace_swf) << ");" << endl;
					// Also attach clip actions if both ratio and clip actions are present
					if (clip_action_count > 0)
					{
						context.tag_main << "\t" << "tagSetClipActions(app_context, " << to_string(depth) << ", " << clip_actions_var << ", " << to_string(clip_action_count) << ");" << endl;
					}
				}
				else if (clip_action_count > 0)
				{
					// When clip actions are present, emit instance name BEFORE placement
					// so CLIP_EVENT_CONSTRUCT fires with the correct name (not auto "instanceN").
					if (has_name)
					{
						std::string escaped_name = "";
						for (char c : instance_name_str) {
							if (c == '"' || c == '\\') escaped_name += '\\';
							escaped_name += c;
						}
						context.tag_main << "\t" << "tagSetInstanceName(app_context, " << to_string(depth) << ", \"" << escaped_name << "\");" << endl;
					}
					context.tag_main << "\t" << "tagPlaceObject2WithClipActions(app_context, " << to_string(depth) << ", " << charId(char_id) << ", " << to_string(transform_id) << ", " << to_string(cxform_id) << ", " << to_string(clip_depth_val) << ", " << clip_actions_var << ", " << to_string(clip_action_count) << ", " << to_string((unsigned) is_replace_swf) << ");" << endl;
				}
				else
				{
					context.tag_main << "\t" << "tagPlaceObject2(app_context, " << to_string(depth) << ", " << charId(char_id) << ", " << to_string(transform_id) << ", " << to_string(cxform_id) << ", " << to_string(clip_depth_val) << ", " << to_string((unsigned) is_replace_swf) << ");" << endl;
				}

				// Instance name already emitted before the placement call above.

				// PlaceObject3 BackgroundColor -> DisplayObject.opaqueBackground.
				// Emitted as its own call (like tagSetFilter) so none of the
				// eight tagPlaceObject* signatures has to grow a parameter.
				if (is_po3 && has_blend_mode && blend_mode_val == 0)
				{
					context.tag_main << "\t" << "tagSetBlendZero(app_context, " << to_string(depth) << ");" << endl;
				}
				if (is_po3 && has_opaque_background)
				{
					context.tag_main << "\t" << "tagSetOpaqueBackground(app_context, "
						<< to_string(depth) << ", " << to_string((unsigned) opaque_bg_set)
						<< ", " << to_string(opaque_bg_rgb) << "u);" << endl;
				}

				// PlaceObject3 BitmapCache -> DisplayObject.cacheAsBitmap.
				// Same "own call" shape as tagSetOpaqueBackground above.
				if (is_po3 && has_cache_as_bitmap)
				{
					context.tag_main << "\t" << "tagSetCacheAsBitmap(app_context, "
						<< to_string(depth) << ", " << to_string((unsigned) cab_set)
						<< ");" << endl;
				}

				// PlaceObject3 Visible -> DisplayObject.visible (SWF >= 11).
				if (is_po3 && has_visible && header.version >= 11)
				{
					context.tag_main << "\t" << "tagSetVisible(app_context, "
						<< to_string(depth) << ", " << to_string((unsigned) visible_val)
						<< ");" << endl;
				}

				// Emit filter if parsed
				if (parsed_filter_type != 0)
				{
					context.tag_main << std::setprecision(15)
						<< "\t" << "tagSetFilter(app_context, " << to_string(depth) << ", "
						<< to_string(parsed_filter_type) << ", "
						<< parsed_blur_x << ", "
						<< parsed_blur_y << ", "
						<< to_string(parsed_filter_quality) << ", "
						<< to_string(parsed_filter_flags) << ", "
						<< parsed_filter_r << ", "
						<< parsed_filter_g << ", "
						<< parsed_filter_b << ", "
						<< parsed_filter_a << ", "
						<< parsed_filter_strength << ", "
						<< parsed_filter_angle << ", "
						<< parsed_filter_distance << ");"
						<< std::defaultfloat << endl;

					// Emit highlight color for bevel filters
					if (parsed_filter_type == 4)
					{
						context.tag_main << std::setprecision(15)
							<< "\t" << "tagSetFilterHighlight(app_context, " << to_string(depth) << ", "
							<< parsed_highlight_r << ", "
							<< parsed_highlight_g << ", "
							<< parsed_highlight_b << ", "
							<< parsed_highlight_a << ");"
							<< std::defaultfloat << endl;
					}
				}

				// Emit multi-filter list for mc.filters getter
				if (all_filter_count > 0)
				{
					// Helper: format float as C literal with guaranteed decimal point + "f" suffix
					auto flit = [](float v) -> std::string {
						std::ostringstream oss;
						oss << std::setprecision(9) << v;
						std::string s = oss.str();
						if (s.find('.') == std::string::npos && s.find('e') == std::string::npos)
							s += ".0";
						s += "f";
						return s;
					};

					context.tag_main << "\ttagBeginFilterList(app_context, "
						<< to_string(depth) << ", " << to_string(all_filter_count) << ");" << endl;

					for (u8 fi = 0; fi < all_filter_count; fi++)
					{
						auto& cf = all_filters[fi];
						if (cf.type >= 1 && cf.type <= 4) {
							// Simple filter
							context.tag_main << std::setprecision(15)
								<< "\ttagAddSimpleFilter(app_context, " << to_string(depth) << ", "
								<< to_string(cf.type) << ", "
								<< cf.blur_x << ", " << cf.blur_y << ", "
								<< to_string(cf.quality) << ", " << to_string(cf.flags) << ", "
								<< cf.r << ", " << cf.g << ", " << cf.b << ", " << cf.a << ", "
								<< cf.strength << ", " << cf.angle << ", " << cf.distance << ");"
								<< std::defaultfloat << endl;
							if (cf.type == 4) {
								context.tag_main << std::setprecision(15)
									<< "\ttagAddSimpleFilterHighlight(app_context, " << to_string(depth) << ", "
									<< cf.hr << ", " << cf.hg << ", " << cf.hb << ", " << cf.ha << ");"
									<< std::defaultfloat << endl;
							}
						}
						else if (cf.type == 6) {
							// ColorMatrixFilter
							context.tag_main << "\t{ float _cm[] = {";
							for (int i = 0; i < 20; i++) {
								if (i > 0) context.tag_main << ",";
								context.tag_main << flit(cf.cm_matrix[i]);
							}
							context.tag_main << "}; tagAddColorMatrixFilter(app_context, "
								<< to_string(depth) << ", _cm); }" << endl;
						}
						else if (cf.type == 5) {
							// ConvolutionFilter
							int n = cf.conv_mx * cf.conv_my;
							if (n > 25) n = 25;
							context.tag_main << "\t{ float _m[] = {";
							for (int i = 0; i < n; i++) {
								if (i > 0) context.tag_main << ",";
								context.tag_main << flit(cf.conv_matrix[i]);
							}
							context.tag_main << "}; tagAddConvolutionFilter(app_context, "
								<< to_string(depth) << ", "
								<< to_string(cf.conv_mx) << ", " << to_string(cf.conv_my) << ", _m, "
								<< flit(cf.conv_divisor) << ", " << flit(cf.conv_bias) << ", "
								<< to_string(cf.conv_preserve_alpha) << ", " << to_string(cf.conv_clamp) << ", "
								<< to_string(cf.conv_color_r) << ", " << to_string(cf.conv_color_g) << ", "
								<< to_string(cf.conv_color_b) << ", " << to_string(cf.conv_color_a) << "); }" << endl;
						}
						else if (cf.type == 7 || cf.type == 8) {
							// GradientGlow/GradientBevel
							context.tag_main << "\t{ u32 _c[] = {";
							for (int i = 0; i < cf.grad_count; i++) {
								if (i > 0) context.tag_main << ",";
								context.tag_main << cf.grad_colors[i];
							}
							context.tag_main << "}; float _a[] = {";
							for (int i = 0; i < cf.grad_count; i++) {
								if (i > 0) context.tag_main << ",";
								context.tag_main << flit(cf.grad_alphas[i]);
							}
							context.tag_main << "}; u8 _r[] = {";
							for (int i = 0; i < cf.grad_count; i++) {
								if (i > 0) context.tag_main << ",";
								context.tag_main << to_string(cf.grad_ratios[i]);
							}
							context.tag_main << "}; tagAddGradientFilter(app_context, "
								<< to_string(depth) << ", "
								<< to_string(cf.type) << ", "
								<< to_string(cf.grad_count) << ", _c, _a, _r, "
								<< flit((float)cf.blur_x) << ", " << flit((float)cf.blur_y) << ", "
								<< flit((float)cf.angle) << ", " << flit((float)cf.distance) << ", "
								<< flit((float)cf.strength) << ", "
								<< to_string(cf.quality) << ", " << to_string(cf.flags) << "); }" << endl;
						}
					}

					context.tag_main << "\ttagEndFilterList(app_context, " << to_string(depth) << ");" << endl;
					if (cm_live)
						context.tag_main << "\ttagSetColorMatrixLive(app_context, " << to_string(depth) << ");" << endl;
					if (cm_folded)
						context.tag_main << "\ttagSetColorMatrixFolded(app_context, " << to_string(depth)
						                 << ", " << to_string(po_plain_cxform_id) << ");" << endl;
				}

				break;
			}

			case SWF_TAG_REMOVE_OBJECT:
			{
				tag.setFieldCount(2);
				tag.configureNextField(SWF_FIELD_UI16);
				tag.configureNextField(SWF_FIELD_UI16);
				tag.parseFields(cur_pos);

				u16 char_id = (u16) tag.fields[0].value;
				u16 depth = (u16) tag.fields[1].value;

				context.tag_main << "\t" << "tagRemoveObject(app_context, " << to_string(depth) << ");" << endl;

				break;
			}

			case SWF_TAG_REMOVE_OBJECT_2:
			{
				tag.setFieldCount(1);
				tag.configureNextField(SWF_FIELD_UI16);
				tag.parseFields(cur_pos);

				u16 depth = (u16) tag.fields[0].value;

				// Always emitted inline: the runtime queues the UNLOAD at this
				// tag-stream position, and a same-frame Place at the depth is a
				// fresh clip (tag.c ng_vacate_pending_depth). Until s31 a Remove
				// directly followed by a Place at a depth with clip actions was
				// folded into one tagReplaceObject2RatioWithClipActions call, or
				// dropped when the new clip had none (FP32: regression/
				// avm1_remove_place_clip_actions).
				context.tag_main << "\t" << "tagRemoveObject2(app_context, " << to_string(depth) << ");" << endl;

				break;
			}

			case SWF_TAG_ENABLE_DEBUGGER:
			{
				cur_pos += tag.length;

				break;
			}

			case SWF_TAG_ENABLE_DEBUGGER_2:
			{
				cur_pos += tag.length;
				
				break;
			}
			
			case SWF_TAG_SCRIPT_LIMITS:
			{
				tag.setFieldCount(2);
				tag.configureNextField(SWF_FIELD_UI16);
				tag.configureNextField(SWF_FIELD_UI16);
				
				tag.parseFields(cur_pos);
				
				context.tag_main << "\t" << "tagScriptLimits("
								 << to_string((u16) tag.fields[0].value) << ", "
								 << to_string((u16) tag.fields[1].value) << ");" << endl;
				
				break;
			}
			
			case SWF_TAG_FILE_ATTRIBUTES:
			{
				tag.setFieldCount(4);
				
				tag.configureNextField(SWF_FIELD_UI8);
				tag.configureNextField(SWF_FIELD_UI8);
				tag.configureNextField(SWF_FIELD_UI8);
				tag.configureNextField(SWF_FIELD_UI8);
				
				tag.parseFields(cur_pos);
				
				u8 flags = (u8) tag.fields[0].value;

				if ((flags & 0b00001000) != 0)
				{
					// AS3 bit: the SWF's code lives in DoABC tags, which are
					// compiled into RecompiledABC/ below. Frame/DoAction
					// handling for AVM1 SWFs is unaffected — they never set
					// this bit.
					is_as3 = true;
					printf("AS3 (AVM2) SWF detected: DoABC tags will be compiled into RecompiledABC/ "
					       "(avm2-support-plan Stage 2).\n");
				}

				// Bit 0: UseNetwork
				if ((flags & 0b00000001) != 0)
				{
					use_network = true;
				}

				break;
			}
			
			case SWF_TAG_SYMBOL_CLASS:
			{
				// Read + record only (Stage 1): nothing acts on the bindings
				// until AVM2 codegen exists. char_id 0 = the root class.
				char* body_start = cur_pos;
				char* body_end = cur_pos + tag.length;
				if (cur_pos + 2 <= body_end)
				{
					u16 symbol_count = (u8) cur_pos[0] | ((u8) cur_pos[1] << 8);
					cur_pos += 2;
					for (u16 si = 0; si < symbol_count && cur_pos + 2 <= body_end; ++si)
					{
						u16 symbol_char_id = (u8) cur_pos[0] | ((u8) cur_pos[1] << 8);
						cur_pos += 2;
						std::string symbol_name;
						while (cur_pos < body_end && *cur_pos != 0)
						{
							symbol_name += *cur_pos;
							cur_pos += 1;
						}
						if (cur_pos < body_end)
						{
							cur_pos += 1;  // NUL
						}
						symbol_class_bindings.push_back({ symbol_char_id, symbol_name });
						// frame_N has already been opened when this tag is
						// interpreted, so the frame being built is
						// next_frame_i - 1 (same convention as FRAME_LABEL).
						symbol_class_frames.push_back(
							next_frame_i > 0 ? (u32) (next_frame_i - 1) : 0u);
					}
					printf("SymbolClass: recorded %zu binding(s) (no-op until AVM2 codegen)\n",
					       symbol_class_bindings.size());
				}
				cur_pos = body_start + tag.length;

				break;
			}
			
			case SWF_TAG_METADATA:
			case SWF_TAG_DEBUG_ID:
			{
				cur_pos += tag.length;
				break;
			}

			case SWF_TAG_EXPORT_ASSETS:
			{
				// DoExportAssets: Count(UI16), then Count * [Tag(UI16) + Name(STRING)]
				char* export_start = cur_pos;
				u16 export_count = (u8)cur_pos[0] | ((u8)cur_pos[1] << 8);
				cur_pos += 2;
				for (u16 ei = 0; ei < export_count; ei++)
				{
					u16 export_char_id = (u8)cur_pos[0] | ((u8)cur_pos[1] << 8);
					cur_pos += 2;
					// Name is null-terminated string
					std::string export_name(cur_pos);
					cur_pos += export_name.length() + 1;  // +1 for null terminator
					// Emit registration call in tagInit
					tag_init << endl << "\ttagRegisterExport(app_context, \"" << export_name << "\", " << charId(export_char_id) << ");";
					// FP32 (s28 export_timing probe): an export in a frame the
					// playhead has not reached yet is not attachable. Register it
					// up front (imports and font lookups still see it) but gate
					// attachMovie until this frame runs. The release goes into the
					// frame prologue in stream order with DoInitAction/ImportAssets
					// (an init action of the same frame may attach it:
					// gnash misc-ming.all/register_class/registerClassTest2).
					if (next_frame_i > 1)
					{
						tag_init << endl << "\ttagExportDeferToFrame(app_context, \"" << export_name << "\");";
						current_frame_init_actions << "\t" << "tagExportFrameReached(app_context, \"" << export_name << "\");" << endl;
					}
					// Embedded-font name registry: an export name wins over
					// every font name, and an export of a non-font hides the
					// name. An export of a not-yet-defined id is ignored.
					if (defined_chars.count(export_char_id) || font_em_square.count(export_char_id))
					{
						tag_init << endl << "\ttagRegisterFontExport(app_context, \""
						         << escapeFontNameForC(export_name) << "\", "
						         << charId(export_char_id) << ", "
						         << (font_em_square.count(export_char_id) ? "1" : "0") << ");";
					}
				}
				break;
			}

			case SWF_TAG_IMPORT_ASSETS:
			case SWF_TAG_IMPORT_ASSETS_2:
			{
				// ImportAssets / ImportAssets2: imports symbols from another SWF.
				// At runtime, the imported SWF's init function (DoInitAction scripts)
				// must be executed in the current context, and the imported character
				// definitions must be remapped to the parent's char_ids.
				// Format: URL(string) + [reserved(2) for ImportAssets2] + Count(UI16) + entries
				char* import_start = cur_pos;
				std::string import_url(cur_pos);
				cur_pos += import_url.length() + 1;  // +1 for null terminator
				if (tag.code == SWF_TAG_IMPORT_ASSETS_2) {
					cur_pos += 2;  // Skip reserved bytes
				}
				u16 import_count = (u8)cur_pos[0] | ((u8)cur_pos[1] << 8);
				cur_pos += 2;
				// Collect import entries: (local_char_id, export_name)
				struct ImportEntry { u16 char_id; std::string name; };
				std::vector<ImportEntry> imports;
				for (int i = 0; i < import_count; i++) {
					u16 char_id = (u8)cur_pos[0] | ((u8)cur_pos[1] << 8);
					cur_pos += 2;
					std::string name(cur_pos);
					cur_pos += name.length() + 1;
					imports.push_back({char_id, name});

					// ImportAssets makes char_id available in the local
					// dictionary at runtime (via tagImportCharacter). Treat
					// it as a Define for place-before-define tracking so
					// later root PlaceObject* tags referencing the imported
					// char_id aren't degraded.
					defined_chars.insert(char_id);
				}
				// The FETCH for the imported URL happens at preload time,
				// not when the frame runs: Ruffle handles ImportAssets/2
				// inside MovieClip::preload (movie_clip.rs:481/567/753),
				// which scans the whole tag stream before frame 1's
				// DoAction. tagInit() is our equivalent window
				// (libswf/swf_core.c:882, libswf/swf.c:1689), so the log
				// block lands ahead of every frame trace.
				tag_init << endl << "\tactionPreloadImportAssets(app_context, \""
				         << import_url << "\");";
				// Buffer into the current-frame prologue so imports
				// resolve at the top of frame_N's body, in stream order
				// with DoInitAction (required by do_init_action_child).
				// Gated on (!catch_up_mode || g_tag_skip_mode); the
				// runtime side is responsible for idempotency under
				// script-only replay.
				// s31 w2-init-action-order: at the tag's own position, so that the
				// imported init actions queue in stream order with DoInitAction
				// (tagDoInitActionAtTag); in the prologue when that rule is off.
				auto emit_import = [&](std::ostream& out, const char* cond) {
					out << "\tif (" << cond << "ng_init_at_tag_enabled() && (!catch_up_mode || g_tag_skip_mode)) {" << endl
					    << "\t\tactionImportAssets(app_context, \"" << import_url << "\");" << endl;
					for (auto& imp : imports)
						out << "\t\ttagImportCharacter(app_context, "
						    << charId(imp.char_id) << ", \"" << imp.name << "\");" << endl;
					out << "\t}" << endl;
				};
				emit_import(current_frame_init_actions, "!");
				emit_import(context.tag_main, "");
				break;
			}

			case SWF_TAG_CSM_TEXT_SETTINGS:
			{
				// Parse CSMTextSettings: TextID(UI16), UseFlashType(UB[2]), GridFit(UB[3]), Reserved(UB[3]), Thickness(F32), Sharpness(F32), Reserved(UI8)
				char* csm_start = cur_pos;
				// TextID (UI16, little-endian)
				u16 csm_text_id = (u8)cur_pos[0] | ((u8)cur_pos[1] << 8);
				cur_pos += 2;
				// Read packed byte: UseFlashType(2 bits MSB) | GridFit(3 bits) | Reserved(3 bits LSB)
				u8 packed = (u8)*cur_pos;
				cur_pos += 1;
				int use_flash_type = (packed >> 6) & 0x03; // top 2 bits
				int grid_fit = (packed >> 3) & 0x07; // next 3 bits
				// Thickness (F32, little-endian)
				float thickness;
				memcpy(&thickness, cur_pos, 4);
				cur_pos += 4;
				// Sharpness (F32, little-endian)
				float sharpness;
				memcpy(&sharpness, cur_pos, 4);
				cur_pos += 4;

				const char* aat = (use_flash_type == 1) ? "advanced" : "normal";
				const char* gft = "none";
				if (grid_fit == 1) gft = "pixel";
				else if (grid_fit == 2) gft = "subpixel";

				// Emit runtime call
				tag_init << "\ttagCSMTextSettings(" << charId(csm_text_id) << ", \"" << aat << "\", \"" << gft << "\", ";
				tag_init << std::fixed << thickness << "f, " << std::fixed << sharpness << "f);\n";
				tag_init << std::defaultfloat;

				// Ensure cursor is at end
				cur_pos = csm_start + tag.length;
				break;
			}

			case SWF_TAG_DEFINE_FONT_ALIGN_ZONES:
			{
				// FontID (UI16), CSMTableHint (UB[2]), then the zones of each glyph.
				if (tag.length >= 3)
				{
					const u16 zones_font_id = (u8) cur_pos[0] | ((u8) cur_pos[1] << 8);
					const auto zones = fontZonesParse((const unsigned char*) cur_pos + 3, (const unsigned char*) cur_pos + tag.length);
					const std::string call = "tagDefineFontZones(" + std::string(charId(zones_font_id)) + ", " + to_string((int) ((u8) cur_pos[2] >> 6)) + ", ";
					if (zones.empty()) tag_init << "\t" << call << "NULL, 0);" << endl;
					else
					{
						tag_init << "\t{\n\t\tstatic const float zones[][3] = ";
						fontZonesEmit(tag_init, zones);
						tag_init << ";\n\t\t" << call << "zones, " << zones.size() << ");\n\t}" << endl;
					}
				}
				cur_pos += tag.length;
				break;
			}

			case SWF_TAG_DEFINE_FONT_NAME:
			case SWF_TAG_FREE_CHARACTER:
			{
				cur_pos += tag.length;

				break;
			}

			case SWF_TAG_VIDEO_FRAME:
			{
				// VideoFrame layout: StreamID (UI16) + FrameNum (UI16) +
				// raw codec payload (rest of tag). Bake payload bytes into
				// video_data[] and emit a tagVideoFrame call inline at this
				// tag's place in the surrounding frame function so the
				// runtime decoder sees frame N's payload as part of frame
				// N's timeline execution.
				if (tag.length < 4) {
					cur_pos += tag.length;
					break;
				}
				char* tmp = cur_pos;
				tag.clearFields();
				tag.setFieldCount(2);
				tag.configureNextField(SWF_FIELD_UI16); // StreamID
				tag.configureNextField(SWF_FIELD_UI16); // FrameNum
				tag.parseFields(tmp);

				u16 vf_stream_id = (u16) tag.fields[0].value;
				u16 vf_frame_num = (u16) tag.fields[1].value;

				// Keep frame storage keyed under the same id the display
				// object asks for (see swf.hpp `video_zero_alias`) — without
				// this the object draws but every frame lookup misses.
				if (vf_stream_id == 0 && video_zero_alias != 0)
				{
					vf_stream_id = video_zero_alias;
				}

				size_t payload_size = tag.length - 4;
				size_t payload_offset = current_video_byte;
				const unsigned char* payload_bytes = (const unsigned char*)(cur_pos + 4);
				for (size_t i = 0; i < payload_size; ++i) {
					payloadSink(video_data) << "\t0x" << std::hex << std::uppercase << std::setw(2) << std::setfill('0')
					           << (u32)payload_bytes[i] << "," << std::dec << endl;
				}
				current_video_byte += payload_size;

				// Dropped for an AS3 SWF under skip_avm1_payload: video_data
				// has no AVM2 consumer at all and the frame bodies this lands
				// in are not run on the AVM2 path.
				if (emitPayloadRef())
				{
					context.tag_main << "\t" << "tagVideoFrame(app_context, "
					                 << charId(vf_stream_id) << ", "
					                 << to_string(vf_frame_num) << ", "
					                 << "video_data + " << to_string(payload_offset) << ", "
					                 << to_string(payload_size) << ");" << endl;
				}

				cur_pos += tag.length;
				break;
			}

			case SWF_TAG_DEFINE_VIDEO_STREAM:
			{
				// DefineVideoStream layout: CharacterID (UI16), NumFrames (UI16),
				// Width (UI16, pixels), Height (UI16, pixels), then a flags byte
				// (4 bits reserved + 3 bits deblocking + 1 bit smoothing), then
				// CodecID (UI8). Codec id is mandatory for the runtime to pick
				// the right decoder for VideoFrame payloads.
				if (tag.length < 10) {
					cur_pos += tag.length;
					break;
				}
				char* tmp = cur_pos;
				tag.clearFields();
				tag.setFieldCount(4);
				tag.configureNextField(SWF_FIELD_UI16); // CharacterID
				tag.configureNextField(SWF_FIELD_UI16); // NumFrames
				tag.configureNextField(SWF_FIELD_UI16); // Width
				tag.configureNextField(SWF_FIELD_UI16); // Height
				tag.parseFields(tmp); // advances tmp, not cur_pos

				u16 video_char_id = (u16) tag.fields[0].value;
				u16 video_width   = (u16) tag.fields[2].value;
				u16 video_height  = (u16) tag.fields[3].value;
				u8 video_flags    = (u8) cur_pos[8]; // reserved UB[4] | deblocking UB[3] | smoothing UB[1]
				u8 video_codec_id = (u8) cur_pos[9]; // byte after the 4 UI16s + flags byte

				// VideoFlagsDeblocking decides whether the runtime runs the
				// H.263 Annex J post-filter (swf crate `VideoDeblocking`;
				// 0 = use the picture header's own bit, 1 = off, 2 = Level1).
				// Dropping it silently deblocks streams that asked not to be
				// (visual/video/colorconversion/h263 sets 1 = off while its
				// picture header sets the bit).
				u8 video_deblocking = (u8) ((video_flags >> 1) & 0x07);

				// Character id 0 collides with the runtime's "empty depth"
				// display-list sentinel — alias it to a synthetic non-zero id
				// for the whole movie. See swf.hpp `video_zero_alias`.
				if (video_char_id == 0)
				{
					video_zero_alias = VIDEO_ZERO_ALIAS;
					video_char_id = video_zero_alias;
				}
				else if (video_char_id == VIDEO_ZERO_ALIAS)
				{
					fprintf(stderr, "WARNING: DefineVideoStream claims character id 0x%X, "
					                "which is reserved as the char-id-0 video alias\n",
					        (unsigned) VIDEO_ZERO_ALIAS);
				}

				if (video_width > video_highest_w) video_highest_w = video_width;
				if (video_height > video_highest_h) video_highest_h = video_height;

				// Register video char_id for place-before-define tracking.
				defined_chars.insert(video_char_id);

				tag_init << endl << "\ttagDefineVideoStream(app_context, "
				         << charId(video_char_id) << ", "
				         << to_string(video_width) << ", "
				         << to_string(video_height) << ", "
				         << to_string((u32)video_deblocking) << ", "
				         << to_string((u32)video_codec_id) << ");";

				cur_pos += tag.length;
				break;
			}

			case SWF_TAG_DEFINE_SPRITE:
			{
				// Save content boundary before reading any content
				char* sprite_content_end = cur_pos + tag.length;

				tag.clearFields();
				tag.setFieldCount(2);
				tag.configureNextField(SWF_FIELD_UI16); // spriteId
				tag.configureNextField(SWF_FIELD_UI16); // frameCount
				tag.parseFields(cur_pos);

				u16 sprite_id = (u16) tag.fields[0].value;
				u16 sprite_frame_count_declared = (u16) tag.fields[1].value;

				// Mark this sprite_id as defined so any subsequent PlaceObject*
				// referencing it succeeds. PlaceObject* tags that came earlier in
				// the tag stream were already degraded to no-op modifies above.
				defined_chars.insert(sprite_id);
				if (!s27_sprite_def_frame.count(sprite_id))
					s27_sprite_def_frame[sprite_id] = next_frame_i > 0 ? next_frame_i - 1 : 0;

				std::string sp = "sprite_" + to_string(sprite_id);

				// Forward declare the sprite frame_funcs array (written to draws.h)
				sprite_forward_decls << "extern frame_func " << sp << "_frame_funcs[];" << endl;

				// Save main timeline script queue state before processing sprite sub-tags
				// (sprite sub-tags create scripts with shared indices that should NOT
				// be emitted in the main timeline frame function at ShowFrame time)
				size_t saved_last_queued = last_queued_script;

				// Emit tagDefineSprite call in tagInit (before any scripts)
				// so that DoInitAction scripts can reference the sprite dictionary
				tag_init << endl << "\t" << "tagDefineSprite(app_context, "
								 << charId(sprite_id) << ", "
								 << sp << "_frame_funcs, "
								 << to_string(sprite_frame_count_declared) << ", "
								 << to_string(tag.length >= 4 ? tag.length - 4 : 0) << ");";

				// Parse sprite sub-tags and generate sprite frame functions.
				// Phase 7b: sprite DoAction is emitted INLINE at its actual SWF
				// tag position (via actionQueueScript) — no more end-of-frame
				// buffered flush. The inline position is critical: the
				// SWF-tag-order queue position determines FIFO drain order, and
				// some SWFs (e.g. clip_events) put DoAction BEFORE nested
				// PlaceObject, which must show up as SCRIPT queued BEFORE
				// nested sprite's LOAD.
				size_t sprite_frame_i = 0;
				// ShowFrame records in this DefineSprite body — Ruffle's
				// frames_loaded once floored at 1 (preload() treats a
				// ShowFrame-less clip as having one frame). Distinct from
				// sprite_frame_i, which counts generated frame FUNCTIONS and
				// is one larger when tags trail the last ShowFrame.
				size_t sprite_show_frames = 0;
				std::unordered_map<std::string, size_t> sprite_labels;
				bool sprite_another_frame = false;

				// Per-frame placement metadata for SPRITE_REWIND_IDENTITY.
				// Each entry tracks a PlaceObject2/3, PlaceObject, or RemoveObject
				// inside this sprite's frame body. Indexed by frame_idx; emitted
				// as a flat FramePlacement[] + frame_starts[] cumulative offsets
				// after sprite tag walk completes.
				struct LocalFramePlacement {
					u16 depth;
					u16 char_id;
					u16 ratio;
					u8 is_remove;
					u8 has_clip_actions;
				};
				std::vector<std::vector<LocalFramePlacement>> sprite_placements_per_frame;
				// What frame 1 shows, for a button that has this sprite as a HIT record.
				std::map<u16, HitPiece> sprite_first_frame;

				sprite_definitions << "void " << sp << "_frame_" << to_string(sprite_frame_i)
								   << "(SWFAppContext* app_context)" << endl
								   << "{" << endl;
				sprite_frame_i += 1;

				SWFTag sub_tag;
				sub_tag.code = (TagType) 1;

				while (sub_tag.code != SWF_TAG_END_TAG)
				{
					// Check boundary to avoid reading past DefineSprite content
					if (cur_pos >= sprite_content_end)
						break;

					sub_tag.parseHeader(cur_pos);


					// Open new frame function if previous was closed by ShowFrame
					if (sprite_another_frame && sub_tag.code != SWF_TAG_END_TAG)
					{
						sprite_definitions << "void " << sp << "_frame_" << to_string(sprite_frame_i)
										   << "(SWFAppContext* app_context)" << endl
										   << "{" << endl;
						sprite_frame_i += 1;
						sprite_another_frame = false;
					}

					switch (sub_tag.code)
					{
						case SWF_TAG_SHOW_FRAME:
						{
							sprite_definitions << "}" << endl << endl;
							sprite_another_frame = true;
							sprite_show_frames += 1;
							break;
						}

						case SWF_TAG_PLACE_OBJECT:
						{
							// PlaceObject (tag 4) inside sprite: CharacterId(UI16), Depth(UI16), Matrix, optional CXFORM (RGB only)
							char* sub_tag_end = cur_pos + sub_tag.length;

							sub_tag.setFieldCount(2);
							sub_tag.configureNextField(SWF_FIELD_UI16);
							sub_tag.configureNextField(SWF_FIELD_UI16);
							sub_tag.parseFields(cur_pos);

							u16 char_id = (u16) sub_tag.fields[0].value;
							u16 depth = (u16) sub_tag.fields[1].value;

							// Note: place-before-define is intentionally NOT
							// applied to sprite-internal PlaceObjects. Sprite
							// placement happens at runtime, by which point
							// any Define* tag later in the outer stream is
							// already in the dictionary. Applying the check
							// here regresses tests where a parent sprite is
							// defined first and references siblings/children
							// declared after it (e.g. AVM1
							// `placeobject_occupied_depth`,
							// `textsnapshot_available_text`, and Gnash
							// Dejagnu-driven tests where the sprite places
							// imported chars).

							size_t transform_id = current_transform;
							MATRIX matrix;
							parseMatrix(matrix);
							recompileMatrix(matrix, transform_data);
							current_transform += 1;

							u32 cxform_id = 0;

							if (cur_pos < sub_tag_end)
							{
								u32 cur_byte_bits_left = 8;
								SWFTag cxform_tag;

								cxform_tag.clearFields();
								cxform_tag.setFieldCount(3);
								cxform_tag.configureNextField(SWF_FIELD_UB, 1);
								cxform_tag.configureNextField(SWF_FIELD_UB, 1);
								cxform_tag.configureNextField(SWF_FIELD_UB, 4);
								cxform_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);

								bool has_add = cxform_tag.fields[0].value & 1;
								bool has_mult = cxform_tag.fields[1].value & 1;
								u32 nbits = (u32) cxform_tag.fields[2].value;

								s32 mult_r = 256, mult_g = 256, mult_b = 256, mult_a = 256;
								s32 add_r = 0, add_g = 0, add_b = 0, add_a = 0;

								if (has_mult)
								{
									cxform_tag.clearFields();
									cxform_tag.setFieldCount(3);
									cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
									cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
									cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
									cxform_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);

									mult_r = (s32) cxform_tag.fields[0].value;
									mult_g = (s32) cxform_tag.fields[1].value;
									mult_b = (s32) cxform_tag.fields[2].value;
								}

								if (has_add)
								{
									cxform_tag.clearFields();
									cxform_tag.setFieldCount(3);
									cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
									cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
									cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
									cxform_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);

									add_r = (s32) cxform_tag.fields[0].value;
									add_g = (s32) cxform_tag.fields[1].value;
									add_b = (s32) cxform_tag.fields[2].value;
								}

								if (cur_byte_bits_left != 8)
								{
									cur_pos += 1;
								}

								cxform_id = (u32) current_cxform;

								cxform_data << "\t" << to_string(mult_r) << "/256.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << to_string(mult_g) << "/256.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << to_string(mult_b) << "/256.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << to_string(mult_a) << "/256.0f," << endl
											<< "\t" << to_string(add_r) << "/255.0f," << endl
											<< "\t" << to_string(add_g) << "/255.0f," << endl
											<< "\t" << to_string(add_b) << "/255.0f," << endl
											<< "\t" << to_string(add_a) << "/255.0f," << endl;

								current_cxform += 1;
							}

							// PlaceObject1 in sprite frame — no move flag, always Place.
							sprite_definitions << "\t" << "tagPlaceObject2(app_context, "
											   << to_string(depth) << ", "
											   << charId(char_id) << ", "
											   << to_string(transform_id) << ", "
											   << to_string(cxform_id) << ", 0, 0);" << endl;

							{
								size_t fi = sprite_frame_i - 1;
								while (sprite_placements_per_frame.size() <= fi)
									sprite_placements_per_frame.push_back({});
								sprite_placements_per_frame[fi].push_back({depth, char_id, (u16)0, (u8)0, (u8)0});
								if (fi == 0) sprite_first_frame[depth] = { char_id, 0, matrix };
							}

							break;
						}

					case SWF_TAG_PLACE_OBJECT_3:
					case SWF_TAG_PLACE_OBJECT_2:
						{
							bool is_sprite_po3 = (sub_tag.code == SWF_TAG_PLACE_OBJECT_3);

							// PO2: flags(UI8) + depth(UI16)
							// PO3: flags(UI8) + flags2(UI8) + depth(UI16)
							sub_tag.setFieldCount(1);
							sub_tag.configureNextField(SWF_FIELD_UI8);
							sub_tag.parseFields(cur_pos);
							u8 flags = (u8) sub_tag.fields[0].value;

							// PlaceObject3 extra flags
							bool sp_has_filter_list = false;
							bool sp_has_blend_mode = false;
							bool sp_has_cache_as_bitmap = false;
							bool sp_has_visible = false;
							bool sp_has_opaque_background = false;
							bool sp_has_class_name = false;
							bool sp_has_image = false;

							if (is_sprite_po3)
							{
								sub_tag.clearFields();
								sub_tag.setFieldCount(1);
								sub_tag.configureNextField(SWF_FIELD_UI8);
								sub_tag.parseFields(cur_pos);
								u8 flags2 = (u8) sub_tag.fields[0].value;

								// PlaceObject3 flags2 bit layout (per SWF spec / Ruffle)
								sp_has_filter_list = (flags2 & 0b00000001) != 0;
								sp_has_blend_mode = (flags2 & 0b00000010) != 0;
								sp_has_cache_as_bitmap = (flags2 & 0b00000100) != 0;
								sp_has_class_name = (flags2 & 0b00001000) != 0;
								sp_has_image = (flags2 & 0b00010000) != 0;
								sp_has_visible = (flags2 & 0b00100000) != 0;
								sp_has_opaque_background = (flags2 & 0b01000000) != 0;
							}

							// Now read depth
							sub_tag.clearFields();
							sub_tag.setFieldCount(1);
							sub_tag.configureNextField(SWF_FIELD_UI16);
							sub_tag.parseFields(cur_pos);
							u16 depth = (u16) sub_tag.fields[0].value;

							bool has_clip_actions = (flags & 0b10000000) != 0;
							bool has_clip_depth = (flags & 0b01000000) != 0;
							bool has_name = (flags & 0b00100000) != 0;
							bool has_ratio = (flags & 0b00010000) != 0;
							bool has_color = (flags & 0b00001000) != 0;
							bool has_matrix = (flags & 0b00000100) != 0;
							bool has_character = (flags & 0b00000010) != 0;
							bool move = (flags & 0b00000001) != 0;

							// Skip ClassName
							if (is_sprite_po3 && (sp_has_class_name || (sp_has_image && has_character)))
							{
								while (*cur_pos != '\0') cur_pos++;
								cur_pos++;
							}

							u16 char_id = 0;
							if (has_character)
							{
								sub_tag.clearFields();
								sub_tag.setFieldCount(1);
								sub_tag.configureNextField(SWF_FIELD_UI16);
								sub_tag.parseFields(cur_pos);
								char_id = (u16) sub_tag.fields[0].value;
							}

							// Same char-id-0 video alias as the root-timeline
							// PO2/3 branch (see swf.hpp `video_zero_alias`).
							if (has_character && char_id == 0 && video_zero_alias != 0)
							{
								char_id = video_zero_alias;
							}

							// Note: place-before-define is intentionally NOT
							// applied to sprite-internal PO2/3. See the
							// SWF_TAG_PLACE_OBJECT branch above for the
							// rationale (sprite placement runs at instantiation
							// time, after the full root dictionary is built).

							size_t transform_id = current_transform;
							MATRIX sp_matrix = identityMatrix();
							if (has_matrix)
							{
								MATRIX matrix;
								parseMatrix(matrix);
								sp_matrix = matrix;
								recompileMatrix(matrix, transform_data);
								current_transform += 1;
							}
							else
							{
								transform_id = 0;
							}

							u32 cxform_id = 0;
							// Raw placement cxform terms, for composing a PlaceObject3 ColorMatrix
							// into it (PlaceCmCompose).
							s32 sp_cx_mult[4] = {256, 256, 256, 256};
							s32 sp_cx_add[4] = {0, 0, 0, 0};
							if (has_color)
							{
								// Parse CXFORMWITHALPHA
								u32 cur_byte_bits_left = 8;
								SWFTag cxform_tag;

								cxform_tag.clearFields();
								cxform_tag.setFieldCount(3);
								cxform_tag.configureNextField(SWF_FIELD_UB, 1);
								cxform_tag.configureNextField(SWF_FIELD_UB, 1);
								cxform_tag.configureNextField(SWF_FIELD_UB, 4);
								cxform_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);

								bool has_add = cxform_tag.fields[0].value & 1;
								bool has_mult = cxform_tag.fields[1].value & 1;
								u32 nbits = (u32) cxform_tag.fields[2].value;

								s32 mult_r = 256, mult_g = 256, mult_b = 256, mult_a = 256;
								s32 add_r = 0, add_g = 0, add_b = 0, add_a = 0;

								if (has_mult)
								{
									cxform_tag.clearFields();
									cxform_tag.setFieldCount(4);
									cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
									cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
									cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
									cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
									cxform_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);

									mult_r = (s32) cxform_tag.fields[0].value;
									mult_g = (s32) cxform_tag.fields[1].value;
									mult_b = (s32) cxform_tag.fields[2].value;
									mult_a = (s32) cxform_tag.fields[3].value;
								}

								if (has_add)
								{
									cxform_tag.clearFields();
									cxform_tag.setFieldCount(4);
									cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
									cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
									cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
									cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
									cxform_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);

									add_r = (s32) cxform_tag.fields[0].value;
									add_g = (s32) cxform_tag.fields[1].value;
									add_b = (s32) cxform_tag.fields[2].value;
									add_a = (s32) cxform_tag.fields[3].value;
								}

								if (cur_byte_bits_left != 8)
								{
									cur_pos += 1;
								}

								cxform_id = (u32) current_cxform;
								sp_cx_mult[0] = mult_r; sp_cx_mult[1] = mult_g; sp_cx_mult[2] = mult_b; sp_cx_mult[3] = mult_a;
								sp_cx_add[0] = add_r; sp_cx_add[1] = add_g; sp_cx_add[2] = add_b; sp_cx_add[3] = add_a;

								cxform_data << "\t" << to_string(mult_r) << "/256.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << to_string(mult_g) << "/256.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << to_string(mult_b) << "/256.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << "0.0f," << endl
											<< "\t" << to_string(mult_a) << "/256.0f," << endl
											<< "\t" << to_string(add_r) << "/255.0f," << endl
											<< "\t" << to_string(add_g) << "/255.0f," << endl
											<< "\t" << to_string(add_b) << "/255.0f," << endl
											<< "\t" << to_string(add_a) << "/255.0f," << endl;

								current_cxform += 1;
							}

							// Parse remaining optional fields
							u16 ratio_val = 0;
							if (has_ratio)
							{
								sub_tag.clearFields();
								sub_tag.setFieldCount(1);
								sub_tag.configureNextField(SWF_FIELD_UI16);
								sub_tag.parseFields(cur_pos);
								ratio_val = (u16) sub_tag.fields[0].value;
							}
							std::string sp_instance_name;
							if (has_name)
							{
								char* name_start = cur_pos;
								while (*cur_pos != '\0') cur_pos++;
								sp_instance_name = std::string(name_start, cur_pos - name_start);
								cur_pos++; // skip null terminator
							}

							u16 clip_depth_val = 0;
							if (has_clip_depth)
							{
								sub_tag.clearFields();
								sub_tag.setFieldCount(1);
								sub_tag.configureNextField(SWF_FIELD_UI16);
								sub_tag.parseFields(cur_pos);
								clip_depth_val = (u16) sub_tag.fields[0].value;
							}

							// PO3 extra fields in sprite context
							u8 sp_blend_mode_val = 0;
							u8 sp_filter_type = 0;
							float sp_blur_x = 0, sp_blur_y = 0;
							u8 sp_filter_quality = 1, sp_filter_flags = 0;
							float sp_filter_r = 0, sp_filter_g = 0, sp_filter_b = 0, sp_filter_a = 0;
							float sp_filter_strength = 1.0f, sp_filter_angle = 0, sp_filter_distance = 0;
							float sp_highlight_r = 0, sp_highlight_g = 0, sp_highlight_b = 0, sp_highlight_a = 0;
							PlaceCmCompose sp_cm;

							const unsigned char* sp_filter_list_start = NULL;
							if (is_sprite_po3 && sp_has_filter_list)
							{
								sp_filter_list_start = (const unsigned char*) cur_pos;
								u8 num_filters = *(u8*) cur_pos; cur_pos += 1;
								for (u8 f = 0; f < num_filters; f++)
								{
									u8 filter_id = *(u8*) cur_pos; cur_pos += 1;
									switch (filter_id)
									{
										case 0: // DropShadowFilter
										{
											u8 ds_r = *(u8*)cur_pos; u8 ds_g = *(u8*)(cur_pos+1);
											u8 ds_b = *(u8*)(cur_pos+2); u8 ds_a = *(u8*)(cur_pos+3);
											cur_pos += 4;
											u32 ds_bx; memcpy(&ds_bx, cur_pos, 4); cur_pos += 4;
											u32 ds_by; memcpy(&ds_by, cur_pos, 4); cur_pos += 4;
											u32 ds_ang; memcpy(&ds_ang, cur_pos, 4); cur_pos += 4;
											u32 ds_dist; memcpy(&ds_dist, cur_pos, 4); cur_pos += 4;
											u16 ds_str; memcpy(&ds_str, cur_pos, 2); cur_pos += 2;
											u8 ds_fl = *(u8*)cur_pos; cur_pos += 1;
											if (sp_filter_type == 0) {
												sp_filter_type = 2; sp_filter_r = ds_r/255.0f; sp_filter_g = ds_g/255.0f;
												sp_filter_b = ds_b/255.0f; sp_filter_a = ds_a/255.0f;
												sp_blur_x = (float)(s32)ds_bx/65536.0f; sp_blur_y = (float)(s32)ds_by/65536.0f;
												sp_filter_angle = (float)(s32)ds_ang/65536.0f; sp_filter_distance = (float)(s32)ds_dist/65536.0f;
												sp_filter_strength = (float)ds_str/256.0f;
												sp_filter_quality = ds_fl & 0x1F; if (!sp_filter_quality) sp_filter_quality = 1;
												sp_filter_flags = (ds_fl >> 5) & 0x07;
											}
											break;
										}
										case 1: // BlurFilter
										{
											u32 bl_x; memcpy(&bl_x, cur_pos, 4); cur_pos += 4;
											u32 bl_y; memcpy(&bl_y, cur_pos, 4); cur_pos += 4;
											u8 bl_fl = *(u8*)cur_pos; cur_pos += 1;
											if (sp_filter_type == 0) {
												sp_filter_type = 1; sp_blur_x = (float)(s32)bl_x/65536.0f; sp_blur_y = (float)(s32)bl_y/65536.0f;
												sp_filter_quality = (bl_fl >> 3) & 0x1F; if (!sp_filter_quality) sp_filter_quality = 1;
											}
											break;
										}
										case 2: // GlowFilter
										{
											u8 gl_r = *(u8*)cur_pos; u8 gl_g = *(u8*)(cur_pos+1);
											u8 gl_b = *(u8*)(cur_pos+2); u8 gl_a = *(u8*)(cur_pos+3);
											cur_pos += 4;
											u32 gl_bx; memcpy(&gl_bx, cur_pos, 4); cur_pos += 4;
											u32 gl_by; memcpy(&gl_by, cur_pos, 4); cur_pos += 4;
											u16 gl_str; memcpy(&gl_str, cur_pos, 2); cur_pos += 2;
											u8 gl_fl = *(u8*)cur_pos; cur_pos += 1;
											if (sp_filter_type == 0) {
												sp_filter_type = 3; sp_filter_r = gl_r/255.0f; sp_filter_g = gl_g/255.0f;
												sp_filter_b = gl_b/255.0f; sp_filter_a = gl_a/255.0f;
												sp_blur_x = (float)(s32)gl_bx/65536.0f; sp_blur_y = (float)(s32)gl_by/65536.0f;
												sp_filter_strength = (float)gl_str/256.0f;
												sp_filter_quality = gl_fl & 0x1F; if (!sp_filter_quality) sp_filter_quality = 1;
												sp_filter_flags = (gl_fl >> 5) & 0x07;
											}
											break;
										}
										case 3: // BevelFilter (27 bytes)
										{
											u8 bv_sr = *(u8*)cur_pos; u8 bv_sg = *(u8*)(cur_pos+1);
											u8 bv_sb = *(u8*)(cur_pos+2); u8 bv_sa = *(u8*)(cur_pos+3);
											cur_pos += 4;
											u8 bv_hr = *(u8*)cur_pos; u8 bv_hg = *(u8*)(cur_pos+1);
											u8 bv_hb = *(u8*)(cur_pos+2); u8 bv_ha = *(u8*)(cur_pos+3);
											cur_pos += 4;
											u32 bv_bx; memcpy(&bv_bx, cur_pos, 4); cur_pos += 4;
											u32 bv_by; memcpy(&bv_by, cur_pos, 4); cur_pos += 4;
											u32 bv_ang; memcpy(&bv_ang, cur_pos, 4); cur_pos += 4;
											u32 bv_dist; memcpy(&bv_dist, cur_pos, 4); cur_pos += 4;
											u16 bv_str; memcpy(&bv_str, cur_pos, 2); cur_pos += 2;
											u8 bv_fl = *(u8*)cur_pos; cur_pos += 1;
											if (sp_filter_type == 0) {
												sp_filter_type = 4;
												sp_filter_r = bv_sr/255.0f; sp_filter_g = bv_sg/255.0f;
												sp_filter_b = bv_sb/255.0f; sp_filter_a = bv_sa/255.0f;
												sp_highlight_r = bv_hr/255.0f; sp_highlight_g = bv_hg/255.0f;
												sp_highlight_b = bv_hb/255.0f; sp_highlight_a = bv_ha/255.0f;
												sp_blur_x = (float)(s32)bv_bx/65536.0f; sp_blur_y = (float)(s32)bv_by/65536.0f;
												sp_filter_angle = (float)(s32)bv_ang/65536.0f; sp_filter_distance = (float)(s32)bv_dist/65536.0f;
												sp_filter_strength = (float)bv_str/256.0f;
												sp_filter_quality = bv_fl & 0x0F; if (!sp_filter_quality) sp_filter_quality = 1;
												sp_filter_flags = (bv_fl >> 4) & 0x0F;
											}
											break;
										}
										case 4: // GradientGlowFilter
										{
											u8 nc = *(u8*) cur_pos; cur_pos += 1;
											u8 lr = 0, lg = 0, lb = 0, la = 255;
											for (u8 ci = 0; ci < nc; ci++) {
												lr = *(u8*)(cur_pos+ci*4); lg = *(u8*)(cur_pos+ci*4+1);
												lb = *(u8*)(cur_pos+ci*4+2); la = *(u8*)(cur_pos+ci*4+3);
											}
											cur_pos += nc * 4 + nc;
											u32 gg_bx; memcpy(&gg_bx, cur_pos, 4); cur_pos += 4;
											u32 gg_by; memcpy(&gg_by, cur_pos, 4); cur_pos += 4;
											u32 gg_ang; memcpy(&gg_ang, cur_pos, 4); cur_pos += 4;
											u32 gg_dist; memcpy(&gg_dist, cur_pos, 4); cur_pos += 4;
											u16 gg_str; memcpy(&gg_str, cur_pos, 2); cur_pos += 2;
											u8 gg_fl = *(u8*)cur_pos; cur_pos += 1;
											if (sp_filter_type == 0) {
												sp_filter_type = 3;
												sp_filter_r = lr/255.0f; sp_filter_g = lg/255.0f;
												sp_filter_b = lb/255.0f; sp_filter_a = la/255.0f;
												sp_blur_x = (float)(s32)gg_bx/65536.0f; sp_blur_y = (float)(s32)gg_by/65536.0f;
												sp_filter_angle = (float)(s32)gg_ang/65536.0f; sp_filter_distance = (float)(s32)gg_dist/65536.0f;
												sp_filter_strength = (float)gg_str/256.0f;
												sp_filter_quality = gg_fl & 0x0F; if (!sp_filter_quality) sp_filter_quality = 1;
												sp_filter_flags = (gg_fl >> 5) & 0x07;
											}
											break;
										}
										case 5: // ConvolutionFilter
										{
											u8 mx = *(u8*) cur_pos; cur_pos += 1;
											u8 my = *(u8*) cur_pos; cur_pos += 1;
											cur_pos += 8 + mx * my * 4 + 5;
											if (sp_filter_type == 0) {
												sp_filter_type = 1;
												sp_blur_x = (float)mx; sp_blur_y = (float)my;
												sp_filter_quality = 1; sp_filter_strength = 1.0f;
											}
											break;
										}
										case 6: // ColorMatrixFilter: folded into the placement
										{       // cxform after the list, as in the root arm.
											float cm[20];
											memcpy(cm, cur_pos, 80);
											cur_pos += 80;
											sp_cm.apply(cm);
											break;
										}
										case 7: // GradientBevelFilter
										{
											u8 nc = *(u8*) cur_pos; cur_pos += 1;
											u8 gb_sr = 0, gb_sg = 0, gb_sb = 0, gb_sa = 255;
											u8 gb_hr = 255, gb_hg = 255, gb_hb = 255, gb_ha = 255;
											if (nc >= 2) {
												gb_sr = *(u8*)cur_pos; gb_sg = *(u8*)(cur_pos+1);
												gb_sb = *(u8*)(cur_pos+2); gb_sa = *(u8*)(cur_pos+3);
												u8 li = nc - 1;
												gb_hr = *(u8*)(cur_pos+li*4); gb_hg = *(u8*)(cur_pos+li*4+1);
												gb_hb = *(u8*)(cur_pos+li*4+2); gb_ha = *(u8*)(cur_pos+li*4+3);
											} else if (nc == 1) {
												gb_sr = *(u8*)cur_pos; gb_sg = *(u8*)(cur_pos+1);
												gb_sb = *(u8*)(cur_pos+2); gb_sa = *(u8*)(cur_pos+3);
											}
											cur_pos += nc * 4 + nc;
											u32 gb_bx; memcpy(&gb_bx, cur_pos, 4); cur_pos += 4;
											u32 gb_by; memcpy(&gb_by, cur_pos, 4); cur_pos += 4;
											u32 gb_ang; memcpy(&gb_ang, cur_pos, 4); cur_pos += 4;
											u32 gb_dist; memcpy(&gb_dist, cur_pos, 4); cur_pos += 4;
											u16 gb_str; memcpy(&gb_str, cur_pos, 2); cur_pos += 2;
											u8 gb_fl = *(u8*)cur_pos; cur_pos += 1;
											if (sp_filter_type == 0) {
												sp_filter_type = 4;
												sp_filter_r = gb_sr/255.0f; sp_filter_g = gb_sg/255.0f;
												sp_filter_b = gb_sb/255.0f; sp_filter_a = gb_sa/255.0f;
												sp_highlight_r = gb_hr/255.0f; sp_highlight_g = gb_hg/255.0f;
												sp_highlight_b = gb_hb/255.0f; sp_highlight_a = gb_ha/255.0f;
												sp_blur_x = (float)(s32)gb_bx/65536.0f; sp_blur_y = (float)(s32)gb_by/65536.0f;
												sp_filter_angle = (float)(s32)gb_ang/65536.0f; sp_filter_distance = (float)(s32)gb_dist/65536.0f;
												sp_filter_strength = (float)gb_str/256.0f;
												sp_filter_quality = gb_fl & 0x0F; if (!sp_filter_quality) sp_filter_quality = 1;
												// Mapped to type 4: bevel flag layout (bit0 onTop,
												// bit1 compositeSource, bit2 knockout, bit3 inner).
												sp_filter_flags = (gb_fl >> 4) & 0x0F;
											}
											break;
										}
									}
								}
							}
							bool sp_cm_live = sp_cm.live(sp_cx_mult, sp_cx_add,
								context.shape_char_ids.count(char_id) > 0);
							u32 sp_plain_cxform_id = cxform_id;
							bool sp_cm_folded = sp_cm.any && !sp_cm_live;
							if (sp_cm.any && !sp_cm_live)
							{
								sp_cm.emit(cxform_data, sp_cx_mult, sp_cx_add);
								cxform_id = (u32) current_cxform;
								current_cxform += 1;
							}

							if (is_sprite_po3 && sp_has_blend_mode)
							{
								sp_blend_mode_val = *(u8*) cur_pos; cur_pos += 1;
							}

							u8 sp_cab_set = 0;
							if (is_sprite_po3 && sp_has_cache_as_bitmap)
							{
								sp_cab_set = (*(u8*) cur_pos != 0) ? 1u : 0u;
								cur_pos += 1;
							}
							u8 sp_visible_val = 1;
							if (is_sprite_po3 && sp_has_visible)
							{
								sp_visible_val = (*(u8*) cur_pos != 0) ? 1u : 0u;
								cur_pos += 1;
							}
							// PlaceObject3 BackgroundColor inside a DefineSprite.
							// The sprite arm grew the cacheAsBitmap and filter
							// twins of the root arm but never this one, so the
							// field was parsed only to be SKIPPED and
							// `visual/cache_as_bitmap/avm2_button`'s green
							// background never rendered. Same rules as the root
							// arm at :4515 (Ruffle display_object.rs:2543).
							u8 sp_opaque_bg_set = 0;
							u32 sp_opaque_bg_rgb = 0;
							if (is_sprite_po3 && sp_has_opaque_background)
							{
								u8 sp_bg_r = ((u8*) cur_pos)[0];
								u8 sp_bg_g = ((u8*) cur_pos)[1];
								u8 sp_bg_b = ((u8*) cur_pos)[2];
								u8 sp_bg_a = ((u8*) cur_pos)[3];
								cur_pos += 4;
								if (header.version >= 11)
								{
									sp_opaque_bg_set = (sp_bg_a > 0) ? 1u : 0u;
									sp_opaque_bg_rgb = ((u32) sp_bg_r << 16)
										| ((u32) sp_bg_g << 8) | (u32) sp_bg_b;
								}
							}

							// Parse clip actions if present
							std::string clip_actions_var;
							size_t clip_action_count = 0;

							if (has_clip_actions)
							{
								sub_tag.clearFields();
								sub_tag.setFieldCount(1);
								sub_tag.configureNextField(SWF_FIELD_UI16);
								sub_tag.parseFields(cur_pos);

								u32 all_event_flags;
								if (header.version >= 6)
								{
									sub_tag.clearFields();
									sub_tag.setFieldCount(1);
									sub_tag.configureNextField(SWF_FIELD_UI32, 32);
									sub_tag.parseFields(cur_pos);
									all_event_flags = (u32) sub_tag.fields[0].value;
								}
								else
								{
									sub_tag.clearFields();
									sub_tag.setFieldCount(1);
									sub_tag.configureNextField(SWF_FIELD_UI16);
									sub_tag.parseFields(cur_pos);
									all_event_flags = (u32)(u16) sub_tag.fields[0].value;
								}

								struct ClipActionEntry { u32 event_flags; std::string func_name; };
								std::vector<ClipActionEntry> clip_entries;
								size_t sprite_clip_action_count = 0;

								while (all_event_flags != 0)
								{
									if (++sprite_clip_action_count > 1000)
									{
										fprintf(stderr, "Warning: sprite clip action parsing exceeded 1000 entries, skipping rest\n");
										break;
									}

									u32 event_flags;
									if (header.version >= 6)
									{
										sub_tag.clearFields();
										sub_tag.setFieldCount(1);
										sub_tag.configureNextField(SWF_FIELD_UI32, 32);
										sub_tag.parseFields(cur_pos);
										event_flags = (u32) sub_tag.fields[0].value;
									}
									else
									{
										sub_tag.clearFields();
										sub_tag.setFieldCount(1);
										sub_tag.configureNextField(SWF_FIELD_UI16);
										sub_tag.parseFields(cur_pos);
										event_flags = (u32)(u16) sub_tag.fields[0].value;
									}

									if (event_flags == 0)
										break;

									sub_tag.clearFields();
									sub_tag.setFieldCount(1);
									sub_tag.configureNextField(SWF_FIELD_UI32, 32);
									sub_tag.parseFields(cur_pos);
									u32 action_size = (u32) sub_tag.fields[0].value;

									if (event_flags & 0x20000)
									{
										cur_pos += 1;
										action_size -= 1;
									}

									// AllEventFlags dispatch filter — see the root-level
									// PlaceObject2 CLIPACTIONS parse for rationale.
									// (Parse even fully-masked records; only skip
									// registration below.)
									u32 effective_flags = event_flags & all_event_flags;

									std::string func_name = "clip_action_" + to_string(next_script_i);
									context.out_script_header << endl << "void " << func_name << "(SWFAppContext* app_context);";

									ofstream out_script_file(context.output_scripts_folder + "script_" + to_string(next_script_i) + ".c", ios_base::out);
									// Try-helper mode lifts try bodies into STATIC functions that must
									// sit at file scope ahead of their caller, so the function text is
									// buffered and the lifted definitions are written out first.
									std::ostringstream out_script;
									out_script << "#include <recomp.h>" << endl
											   << "#include <setjmp.h>" << endl
											   << "#include \"script_decls.h\"" << endl << endl
											   << "void " << func_name << "(SWFAppContext* app_context)" << endl
											   << "{" << endl;
									out_script << "\t" << "char str_buffer[17];" << endl << endl;
									next_script_i += 1;

									action.parseActions(context, cur_pos, out_script);
									out_script << "}";
									writeScriptFile(out_script_file, action.takeLiftedTryDefs(), out_script.str());

									if (effective_flags != 0)
										clip_entries.push_back({ effective_flags, func_name });
								}

								if (!clip_entries.empty())
								{
									clip_actions_var = "clip_actions_" + to_string(num_finished_tags);

									// Use static local so the pointer survives after the frame function returns.
									// No extern forward decl needed — static locals have internal linkage.
									sprite_definitions << "static ClipAction " << clip_actions_var << "[] =" << endl
													   << "{" << endl;
									for (auto& ca : clip_entries)
									{
										sprite_definitions << "\t" << "{ 0x" << std::hex << ca.event_flags << std::dec
														   << ", " << ca.func_name << " }," << endl;
									}
									sprite_definitions << "};" << endl;

									clip_action_count = clip_entries.size();
								}
							}

							// Emit instance name BEFORE placement so g_pending_instance_name
							// prevents auto-naming. Clip-action cases also emit before placement.
							// Use `has_name` so an explicit empty name ("") propagates.
							if (has_name && clip_action_count == 0)
							{
								std::string escaped = "";
								for (char c : sp_instance_name) {
									if (c == '"' || c == '\\') escaped += '\\';
									escaped += c;
								}
								sprite_definitions << "\t" << "tagSetInstanceName(app_context, " << to_string(depth) << ", \"" << escaped << "\");" << endl;
							}

							// is_replace_swf: SWF Replace = both PlaceFlagMove and
							// PlaceFlagHasCharacter set. See main-timeline emission for full
							// rationale. Modify (char_id == 0) ignores this flag at runtime.
							u8 sp_is_replace_swf = (move && has_character) ? 1u : 0u;

							// Emit the place call
							if (sp_blend_mode_val > 1)
							{
								sprite_definitions << "\t" << "tagPlaceObject3(app_context, "
												   << to_string(depth) << ", "
												   << charId(char_id) << ", "
												   << to_string(transform_id) << ", "
												   << to_string(cxform_id) << ", "
												   << to_string(clip_depth_val) << ", "
												   << to_string(sp_blend_mode_val) << ", "
												   << to_string((unsigned) sp_is_replace_swf) << ");" << endl;
							}
							else if (has_ratio && clip_action_count > 0)
							{
								// When clip actions are present, emit instance name BEFORE placement
								if (has_name)
								{
									std::string escaped = "";
									for (char c : sp_instance_name) {
										if (c == '"' || c == '\\') escaped += '\\';
										escaped += c;
									}
									sprite_definitions << "\t" << "tagSetInstanceName(app_context, " << to_string(depth) << ", \"" << escaped << "\");" << endl;
								}
								sprite_definitions << "\t" << "tagPlaceObject2RatioWithClipActions(app_context, "
												   << to_string(depth) << ", "
												   << charId(char_id) << ", "
												   << to_string(transform_id) << ", "
												   << to_string(cxform_id) << ", "
												   << to_string(clip_depth_val) << ", "
												   << to_string(ratio_val) << ", "
												   << clip_actions_var << ", "
												   << to_string(clip_action_count) << ", "
												   << to_string((unsigned) sp_is_replace_swf) << ");" << endl;
							}
							else if (has_ratio)
							{
								sprite_definitions << "\t" << "tagPlaceObject2Ratio(app_context, "
												   << to_string(depth) << ", "
												   << charId(char_id) << ", "
												   << to_string(transform_id) << ", "
												   << to_string(cxform_id) << ", "
												   << to_string(clip_depth_val) << ", "
												   << to_string(ratio_val) << ", "
												   << to_string((unsigned) sp_is_replace_swf) << ");" << endl;
								// Also attach clip actions if both ratio and clip actions are present
								if (clip_action_count > 0)
								{
									sprite_definitions << "\t" << "tagSetClipActions(app_context, "
													   << to_string(depth) << ", "
													   << clip_actions_var << ", "
													   << to_string(clip_action_count) << ");" << endl;
								}
							}
							else if (clip_action_count > 0)
							{
								// When clip actions are present, emit instance name BEFORE placement
								if (has_name)
								{
									std::string escaped = "";
									for (char c : sp_instance_name) {
										if (c == '"' || c == '\\') escaped += '\\';
										escaped += c;
									}
									sprite_definitions << "\t" << "tagSetInstanceName(app_context, " << to_string(depth) << ", \"" << escaped << "\");" << endl;
								}
								sprite_definitions << "\t" << "tagPlaceObject2WithClipActions(app_context, "
												   << to_string(depth) << ", "
												   << charId(char_id) << ", "
												   << to_string(transform_id) << ", "
												   << to_string(cxform_id) << ", "
												   << to_string(clip_depth_val) << ", "
												   << clip_actions_var << ", "
												   << to_string(clip_action_count) << ", "
												   << to_string((unsigned) sp_is_replace_swf) << ");" << endl;
							}
							else
							{
								sprite_definitions << "\t" << "tagPlaceObject2(app_context, "
												   << to_string(depth) << ", "
												   << charId(char_id) << ", "
												   << to_string(transform_id) << ", "
												   << to_string(cxform_id) << ", "
												   << to_string(clip_depth_val) << ", "
												   << to_string((unsigned) sp_is_replace_swf) << ");" << endl;
							}

							// Instance name already emitted before the placement call above.

							// PlaceObject3 BackgroundColor -> DisplayObject.opaqueBackground.
							// Twin of the root arm's emission (~:4805).
							if (is_sprite_po3 && sp_has_blend_mode && sp_blend_mode_val == 0)
							{
								sprite_definitions << "\t" << "tagSetBlendZero(app_context, " << to_string(depth) << ");" << endl;
							}
							if (is_sprite_po3 && sp_has_opaque_background)
							{
								sprite_definitions << "\t" << "tagSetOpaqueBackground(app_context, "
									<< to_string(depth) << ", " << to_string((unsigned) sp_opaque_bg_set)
									<< ", " << to_string(sp_opaque_bg_rgb) << "u);" << endl;
							}

							// PlaceObject3 BitmapCache -> DisplayObject.cacheAsBitmap.
							if (is_sprite_po3 && sp_has_cache_as_bitmap)
							{
								sprite_definitions << "\t" << "tagSetCacheAsBitmap(app_context, "
									<< to_string(depth) << ", " << to_string((unsigned) sp_cab_set)
									<< ");" << endl;
							}

							// PlaceObject3 Visible (twin of the root arm).
							if (is_sprite_po3 && sp_has_visible && header.version >= 11)
							{
								sprite_definitions << "\t" << "tagSetVisible(app_context, "
									<< to_string(depth) << ", " << to_string((unsigned) sp_visible_val)
									<< ");" << endl;
							}

							// Emit filter if parsed
							if (sp_filter_type != 0)
							{
								sprite_definitions << std::fixed
									<< "\t" << "tagSetFilter(app_context, " << to_string(depth) << ", "
									<< to_string(sp_filter_type) << ", "
									<< sp_blur_x << "f, "
									<< sp_blur_y << "f, "
									<< to_string(sp_filter_quality) << ", "
									<< to_string(sp_filter_flags) << ", "
									<< sp_filter_r << "f, "
									<< sp_filter_g << "f, "
									<< sp_filter_b << "f, "
									<< sp_filter_a << "f, "
									<< sp_filter_strength << "f, "
									<< sp_filter_angle << "f, "
									<< sp_filter_distance << "f);"
									<< std::defaultfloat << endl;

								if (sp_filter_type == 4)
								{
									sprite_definitions << std::fixed
										<< "\t" << "tagSetFilterHighlight(app_context, " << to_string(depth) << ", "
										<< sp_highlight_r << "f, "
										<< sp_highlight_g << "f, "
										<< sp_highlight_b << "f, "
										<< sp_highlight_a << "f);"
										<< std::defaultfloat << endl;
								}
							}
							if (sp_filter_list_start != NULL)
							{
								static unsigned s_sprite_filter_site = 0;
								emitSpriteFilterList(sprite_definitions, depth,
								                     sp_filter_list_start, s_sprite_filter_site++);
								if (sp_cm_live)
									sprite_definitions << "\ttagSetColorMatrixLive(app_context, "
									                   << to_string(depth) << ");" << endl;
								if (sp_cm_folded)
									sprite_definitions << "\ttagSetColorMatrixFolded(app_context, "
									                   << to_string(depth) << ", "
									                   << to_string(sp_plain_cxform_id) << ");" << endl;
							}

							{
								size_t fi = sprite_frame_i - 1;
								while (sprite_placements_per_frame.size() <= fi)
									sprite_placements_per_frame.push_back({});
								// has_character==0 emits char_id=0 (treated as "Modify"); ratio_val==0 if !has_ratio.
								sprite_placements_per_frame[fi].push_back({
									depth,
									has_character ? char_id : (u16)0,
									has_ratio ? ratio_val : (u16)0,
									(u8)0,
									(u8)(clip_action_count > 0 ? 1 : 0)
								});
								if (fi == 0)
								{
									if (has_clip_depth)
										sprite_first_frame.erase(depth);
									else if (has_character && !(move && sprite_first_frame.count(depth)))
										sprite_first_frame[depth] = { char_id, has_ratio ? ratio_val : (u16)0, sp_matrix };
									else if (sprite_first_frame.count(depth))
									{
										HitPiece& piece = sprite_first_frame[depth];
										if (has_character) piece.char_id = char_id;
										if (has_ratio) piece.ratio = ratio_val;
										if (has_matrix) piece.matrix = sp_matrix;
									}
								}
							}

							break;
						}

						case SWF_TAG_REMOVE_OBJECT:
						{
							sub_tag.setFieldCount(2);
							sub_tag.configureNextField(SWF_FIELD_UI16);
							sub_tag.configureNextField(SWF_FIELD_UI16);
							sub_tag.parseFields(cur_pos);

							u16 char_id = (u16) sub_tag.fields[0].value;
							u16 depth = (u16) sub_tag.fields[1].value;

							sprite_definitions << "\t" << "tagRemoveObject(app_context, " << to_string(depth) << ");" << endl;

							{
								size_t fi = sprite_frame_i - 1;
								while (sprite_placements_per_frame.size() <= fi)
									sprite_placements_per_frame.push_back({});
								sprite_placements_per_frame[fi].push_back({depth, (u16)0, (u16)0, (u8)1, (u8)0});
								if (fi == 0) sprite_first_frame.erase(depth);
								(void)char_id;
							}

							break;
						}

						case SWF_TAG_REMOVE_OBJECT_2:
						{
							sub_tag.setFieldCount(1);
							sub_tag.configureNextField(SWF_FIELD_UI16);
							sub_tag.parseFields(cur_pos);

							u16 depth = (u16) sub_tag.fields[0].value;

							sprite_definitions << "\t" << "tagRemoveObject2(app_context, " << to_string(depth) << ");" << endl;

							{
								size_t fi = sprite_frame_i - 1;
								while (sprite_placements_per_frame.size() <= fi)
									sprite_placements_per_frame.push_back({});
								sprite_placements_per_frame[fi].push_back({depth, (u16)0, (u16)0, (u8)1, (u8)0});
								if (fi == 0) sprite_first_frame.erase(depth);
							}

							break;
						}

						case SWF_TAG_END_TAG:
						{
							if (!sprite_another_frame)
							{
								// Close the last frame function if ShowFrame didn't close it
								sprite_definitions << "}" << endl << endl;
							}
							break;
						}

						case SWF_TAG_FRAME_LABEL:
						{
							// Parse sprite frame label
							const char* label_str = cur_pos;
							std::string label(label_str);
							// sprite_frame_i has already been incremented after opening the frame function,
							// so the current frame being built is sprite_frame_i - 1
							sprite_labels.insert({label, sprite_frame_i - 1});
							cur_pos += sub_tag.length;
							break;
						}

						case SWF_TAG_DO_ACTION:
						{
							// An AS3 SWF's AVM1 tags are inert — see the
							// top-level SWF_TAG_DO_ACTION case. The sprite
							// sub-tag loop does NOT auto-advance cur_pos, so
							// skip past the body explicitly.
							if (is_as3)
							{
								cur_pos += sub_tag.length;
								break;
							}
							// DoAction inside sprite — create script file and emit
							// inline actionQueueScript at this tag's SWF position.
							// Phase 7b: the SWF-tag-order queue position is
							// observable — clip_events relies on sprite DoAction
							// queueing BEFORE nested PlaceObject's LOAD entries.
							std::string script_name = "script_" + to_string(next_script_i);
							context.out_script_header << endl << "void " << script_name << "(SWFAppContext* app_context);";

							ofstream sprite_out_script_file(context.output_scripts_folder + script_name + ".c", ios_base::out);
							// Try-helper mode lifts try bodies into STATIC functions that must
							// sit at file scope ahead of their caller, so the function text is
							// buffered and the lifted definitions are written out first.
							std::ostringstream sprite_out_script;
							sprite_out_script << "#include <recomp.h>" << endl
											  << "#include <setjmp.h>" << endl
											  << "#include \"script_decls.h\"" << endl << endl
											  << "void " << script_name << "(SWFAppContext* app_context)" << endl
											  << "{" << endl;
							sprite_out_script << "\t" << "char str_buffer[17];" << endl << endl;
							sprite_out_script << "\t" << "actionResetRegisters();" << endl << endl;

							next_script_i += 1;

							// Cross-DoAction backward-jump support (see main DoAction
							// case for explanation, and for the bounded copy).
							char* sprite_doaction_body_start = cur_pos;
							action.abs_swf_buffer_start_ptr = sprite_doaction_body_start;
							action.doaction_script_map_ptr = &doaction_script_map;
							action.abs_body_len = sub_tag.length;
							action.abs_file_start = swf_buffer;
							action.abs_file_end = swf_buffer + swf_buffer_len;
							std::vector<char> sprite_body(sprite_doaction_body_start,
								sprite_doaction_body_start + sub_tag.length);
							sprite_body.push_back(0x00);
							char* sprite_body_ptr = sprite_body.data();
							action.parseActions(context, sprite_body_ptr, sprite_out_script);
							cur_pos = sprite_doaction_body_start + sub_tag.length;
							action.abs_swf_buffer_start_ptr = nullptr;
							action.doaction_script_map_ptr = nullptr;
							doaction_script_map[sprite_doaction_body_start] = script_name;

							sprite_out_script << "}";
							writeScriptFile(sprite_out_script_file, action.takeLiftedTryDefs(), sprite_out_script.str());
							emitOutOfBodyJumps(context, action, doaction_script_map);

							// Phase 7b: sprite DoAction dispatch has two paths:
							//   (a) Queue: normal frame processing, target-frame
							//       scripts-only replay (g_tag_skip_mode=1), or
							//       Phase 1 eager init from tagPlaceObject2 /
							//       runtime-attach paths — EXCEPT during goto
							//       catch-up (actionGotoCatchupActive) where
							//       queueing would put sprite scripts ahead of
							//       the target frame's root DoAction in FIFO.
							//       Suppressed via scriptOnly (Phase 2 re-run)
							//       so already-queued scripts don't re-queue.
							//   (b) Synchronous fire: Phase 2 re-run of the
							//       goto-deferred sprite init path, where Phase 1
							//       didn't queue (catch-up suppressed it) so we
							//       fire inline now, after the target frame's
							//       root DoAction already drained.
							// actionQueueSpriteScript (not actionQueueScript)
							// binds the sprite's MC context at queue time so
							// drains in root context still run scripts in the
							// sprite's context.
							// Phase F (GOTO_FIFO_UNIFICATION_INCREMENTAL): unify
							// sprite-script queuing under one path. Queue when:
							//   - normal flow (!catch_up_mode), or
							//   - target-frame scripts-only replay (g_tag_skip_mode), or
							//   - Phase 1 eager init outside goto catch-up
							//     (actionEagerInitActive() && !actionGotoCatchupActive()), or
							//   - goto Phase 2 deferred re-run for a sprite that was
							//     eager-initialized under goto catch-up
							//     (actionScriptOnlyMode() && actionDeferredSpriteInitActive()
							//     && !actionAttachInitActive()).
							// The goto Phase 2 case used to sync-fire script_N
							// directly via an ELSE branch, but that ran scripts
							// before the calling drain could interleave the target
							// frame's root DoAction. Queuing lets the outer FIFO
							// drain preserve "root target then sprite eager-init"
							// ordering.
							//
							// Sync-fire is preserved for the runtime-attach Phase 2
							// re-run path (actionAttachInitActive — see
							// tag_stubs.c's aq_dispatch_pending_attach_init). attach
							// init's own ordering is set by the PAI dispatcher and
							// must not be perturbed by FIFO; default_names,
							// attach_movie, and removed_target_clip_scope rely on
							// sync-fire here.
							sprite_definitions
								<< "\t" << "if (!actionAttachInitActive() && (!catch_up_mode || g_tag_skip_mode || "
								<< "(actionEagerInitActive() && !actionGotoCatchupActive()) || "
								<< "(actionScriptOnlyMode() && actionDeferredSpriteInitActive()))) "
								<< "actionQueueSpriteScript(app_context, " << script_name << ");" << endl;
							sprite_definitions
								<< "\t" << "else if (!catch_up_mode && actionAttachInitActive() && actionScriptOnlyMode() && actionDeferredSpriteInitActive()) "
								<< script_name << "(app_context);" << endl;

							// Phase A of GOTO_FIFO_UNIFICATION incremental
							// plan: record (sprite_char_id, frame_idx) →
							// script_func mapping into a side table. Dead
							// until later phases consume it via
							// actionGetSpriteFrameScript(). sprite_frame_i
							// has been incremented past the current frame
							// at the open-frame-func site, so the current
							// frame is sprite_frame_i - 1.
							sprite_frame_scripts_table
								<< "\t{ " << charId(sprite_id) << ", "
								<< to_string(sprite_frame_i - 1) << ", "
								<< script_name << " }," << endl;
							sprite_frame_scripts_count += 1;

							break;
						}

						case SWF_TAG_DO_INIT_ACTION:
						{
							// An AS3 SWF's AVM1 tags are inert — see the
							// top-level SWF_TAG_DO_ACTION case.
							if (is_as3)
							{
								cur_pos += sub_tag.length;
								break;
							}
							// DoInitAction inside DefineSprite — parse SpriteId and emit
							// guarded call inline at this tag's SWF position.
							// Phase 7b: DoInitAction continues to fire synchronously
							// (not queued) via tagDoInitActionGuarded — it must run
							// before the sprite is constructed, not at SHOW_FRAME
							// drain time. The "prepend-to-buffer" pattern is now
							// implicit in SWF tag ordering (DoInitAction precedes
							// other DoAction tags in the stream).
							sub_tag.clearFields();
							sub_tag.setFieldCount(1);
							sub_tag.configureNextField(SWF_FIELD_UI16);
							sub_tag.parseFields(cur_pos);
							u16 init_sprite_id = (u16) sub_tag.fields[0].value;

							std::string script_name = "script_" + to_string(next_script_i);
							context.out_script_header << endl << "void " << script_name << "(SWFAppContext* app_context);";

							ofstream sprite_init_script_file(context.output_scripts_folder + script_name + ".c", ios_base::out);
							// Try-helper mode lifts try bodies into STATIC functions that must
							// sit at file scope ahead of their caller, so the function text is
							// buffered and the lifted definitions are written out first.
							std::ostringstream sprite_init_script;
							sprite_init_script << "#include <recomp.h>" << endl
											   << "#include <setjmp.h>" << endl
											   << "#include \"script_decls.h\"" << endl << endl
											   << "void " << script_name << "(SWFAppContext* app_context)" << endl
											   << "{" << endl;
							sprite_init_script << "\t" << "char str_buffer[17];" << endl << endl;
							sprite_init_script << "\t" << "actionResetRegisters();" << endl << endl;

							next_script_i += 1;

							action.parseActions(context, cur_pos, sprite_init_script);

							sprite_init_script << "}";
							writeScriptFile(sprite_init_script_file, action.takeLiftedTryDefs(), sprite_init_script.str());

							sprite_definitions << "\t" << "tagDoInitActionGuarded(app_context, " << charId(init_sprite_id) << ", " << script_name << ");" << endl;

							break;
						}

						default:
						{
							// Skip unsupported sprite sub-tags
							cur_pos += sub_tag.length;
							break;
						}
					}

					sub_tag.clearFields();
					num_finished_tags += 1;
				}

				// If loop exited by boundary (no EndTag found), close last frame function
				if (sub_tag.code != SWF_TAG_END_TAG && !sprite_another_frame)
				{
					sprite_definitions << "}" << endl << endl;
				}

				// A DefineSprite body that is not terminated by an End record is
				// malformed, and Flash does not loop such a clip — it stops on
				// its last frame. Mirrors Ruffle's `preload_progress.has_end_tag`
				// feeding `determine_next_frame` -> `NextFrame::Same` -> `stop()`
				// ("Clips without an End tag should not loop, even if they have
				// multiple frames"). Emitted only for the malformed case, so
				// generated output for well-formed SWFs is unchanged.
				if (sub_tag.code != SWF_TAG_END_TAG)
				{
					tag_init << endl << "\t" << "tagSetSpriteNoEndTag(app_context, "
									 << charId(sprite_id) << ");";
				}

				// The DefineSprite HEADER frameCount is not the playback frame
				// count. Ruffle drives the timeline off `frames_loaded`
				// (movie_clip.rs:3314) = the body's ShowFrame count floored at
				// 1, and only reports the header verbatim through
				// _totalframes. The two disagree in real corpus SWFs both ways
				// (declared 3 with one ShowFrame; declared 1 with two), and
				// when declared > the number of frame functions we generated,
				// advance_sprite_frames used to index sprite_<id>_frame_funcs
				// past its end. Emit the two real numbers whenever the header
				// does not already agree with the body, so well-formed SWFs
				// keep byte-identical generated C.
				{
					size_t sprite_loaded_frames =
							(sprite_show_frames > 0) ? sprite_show_frames : 1;
					if (sprite_frame_i != (size_t) sprite_frame_count_declared
					    || sprite_loaded_frames != sprite_frame_i)
					{
						tag_init << endl << "\t" << "tagSetSpriteFrameCounts(app_context, "
										 << charId(sprite_id) << ", "
										 << to_string(sprite_frame_i) << ", "
										 << to_string(sprite_loaded_frames) << ");";
					}
				}

				// Ensure cur_pos is past the DefineSprite content for the main loop
				cur_pos = sprite_content_end;

				// Generate sprite frame_funcs array
				sprite_definitions << "frame_func " << sp << "_frame_funcs[] =" << endl
								   << "{" << endl;
				for (size_t i = 0; i < sprite_frame_i; ++i)
				{
					sprite_definitions << "\t" << sp << "_frame_" << to_string(i) << "," << endl;
				}
				sprite_definitions << "};" << endl << endl;

				// SPRITE_REWIND_IDENTITY Phase 1: emit per-sprite per-frame
				// placement metadata (FramePlacement[] flat + frame_starts[]
				// cumulative offsets). The runtime uses this at sprite
				// loop-back to compute survives_rewind for each existing
				// display_list entry, mirroring Ruffle's run_goto. Pad
				// per-frame vector to sprite_frame_i so frame_starts has
				// length sprite_frame_i + 1 (sentinel = total count).
				while (sprite_placements_per_frame.size() < sprite_frame_i)
					sprite_placements_per_frame.push_back({});

				size_t total_placements = 0;
				for (auto& v : sprite_placements_per_frame) total_placements += v.size();

				// Use file-scope static linkage so parent + child SWFs in the
				// same compile unit (multi-SWF tests) don't collide on
				// sprite_<id>_placements / _frame_starts. tagSetSpritePlacements
				// captures the array pointers at tagInit time so internal
				// linkage is fine.
				if (total_placements > 0)
				{
					sprite_definitions << "static FramePlacement " << sp << "_placements[] =" << endl
									   << "{" << endl;
					for (size_t fi = 0; fi < sprite_frame_i; ++fi)
					{
						for (auto& p : sprite_placements_per_frame[fi])
						{
							sprite_definitions << "\t{ "
								<< to_string(p.depth) << ", "
								<< charId(p.char_id) << ", "
								<< to_string(p.ratio) << ", "
								<< to_string((u32)p.is_remove) << ", "
								<< to_string((u32)p.has_clip_actions) << " }, // frame "
								<< to_string(fi) << endl;
						}
					}
					sprite_definitions << "};" << endl;
				}
				else
				{
					// Empty sentinel so the symbol always exists.
					sprite_definitions << "static FramePlacement " << sp << "_placements[1] = { { 0, " << charId(0) << ", 0, 0, 0 } };" << endl;
				}

				sprite_definitions << "static u16 " << sp << "_frame_starts[] = {" << endl;
				size_t cumulative = 0;
				for (size_t fi = 0; fi < sprite_frame_i; ++fi)
				{
					sprite_definitions << "\t" << to_string(cumulative) << "," << endl;
					cumulative += sprite_placements_per_frame[fi].size();
				}
				sprite_definitions << "\t" << to_string(cumulative) << endl;  // sentinel = total
				sprite_definitions << "};" << endl << endl;

				tag_init << endl << "\ttagSetSpritePlacements("
						 << charId(sprite_id) << ", "
						 << sp << "_placements, "
						 << sp << "_frame_starts, "
						 << to_string(sprite_frame_i) << ");";

				hit_sprite_frames[sprite_id] = sprite_first_frame;

				// Generate per-sprite frame label table and registration call
				if (!sprite_labels.empty())
				{
					sprite_definitions << "FrameLabelEntry " << sp << "_frame_labels[] =" << endl
									   << "{" << endl;
					for (const auto& pair : sprite_labels)
					{
						sprite_definitions << "\t{ \"" << pair.first << "\", " << to_string(pair.second) << " }," << endl;
					}
					sprite_definitions << "\t{ NULL, 0 }" << endl
									   << "};" << endl << endl;

					// Register sprite labels in tagInit (after tagDefineSprite)
					tag_init << endl << "\t" << "tagSetSpriteLabels("
							 << charId(sprite_id) << ", "
							 << sp << "_frame_labels, "
							 << to_string(sprite_labels.size()) << ");";
				}

				// Restore main timeline script queue — sprite-created scripts are
				// called from sprite frame functions, not from main timeline frames.
				last_queued_script = saved_last_queued;

				break;
			}

			case SWF_TAG_DO_ABC:         // 82: Flags(UI32) + Name(STRING) + ABC data
			case SWF_TAG_DO_ABC_DEFINE:  // 72: raw ABC data
			{
				// avm2-support-plan §5: Stage 1 parses + verifies the ABC
				// block; Stage 2 emits AVM2 C (RecompiledABC/) from the
				// verified IR. Bodies that fail verification get an
				// aborting stub so the test fails honestly at run time.
				char* body_start = cur_pos;

				// Flash only executes DoABC when the FileAttributes AS3 bit
				// is set; in an AVM1 SWF the tag is inert and the DoAction
				// bytecode runs instead (Ruffle gates on
				// movie.is_action_script_3() the same way — see gnash's
				// mixed-bytecode-as2 test). Emitting here would flip the
				// whole build to the AVM2 entry point via RecompiledABC/
				// detection, silencing the SWF's real AVM1 output.
				if (!is_as3)
				{
					printf("DoABC: ignored (FileAttributes AS3 bit not set — AVM1 SWF)\n");
					cur_pos = body_start + tag.length;
					break;
				}
				const abc::u8* abc_data = (const abc::u8*) cur_pos;
				size_t abc_len = tag.length;

				// DoABC2 (82) Flags bit 0 = kDoAbcLazyInitializeFlag. Tag 72
				// (DoABCDefine) carries no flags and is always eager, matching
				// Ruffle (avm2.rs::do_abc with DoAbc2Flag::empty()).
				u8 abc_lazy = 0;
				if (tag.code == SWF_TAG_DO_ABC && abc_len >= 4)
				{
					abc_lazy = (abc_data[0] & 1) ? 1 : 0;
				}
				// frame_N is already open (see FRAME_LABEL), so the frame this
				// tag belongs to is next_frame_i - 1.
				u32 abc_frame = next_frame_i > 0 ? (u32) (next_frame_i - 1) : 0u;

				if (tag.code == SWF_TAG_DO_ABC && abc_len >= 4)
				{
					const abc::u8* p = abc_data + 4;  // skip Flags
					const abc::u8* p_end = abc_data + abc_len;
					while (p < p_end && *p != 0)
					{
						++p;  // skip Name
					}
					if (p < p_end)
					{
						++p;  // NUL
					}
					abc_data = p;
					abc_len = (size_t) (p_end - p);
				}

				abc::AbcFile abc_file;
				std::string abc_error;
				abc::AbcLoadError abc_load_error;
				// A file-level parse/validate failure is NOT a reason to drop
				// the tag: avmplus raises a catchable VerifyError at load and
				// leaves every definition the file carried undefined. Emitting
				// nothing hid that error AND the #1065s that follow from the
				// missing classes (avm2/verify_method_info_{oob,duplicate}).
				// Per-BODY verify failures already travel this way; these are
				// the same contract one level up.
				if (!abc::parseAbc(abc_data, abc_len, abc_file, abc_error,
				                   &abc_load_error))
				{
					fprintf(stderr, "DoABC: parse failed: %s\n", abc_error.c_str());
					if (abc_emitter == nullptr)
					{
						abc_emitter = new abc::AbcEmitter(
							"RecompiledABC", abc_symbol_prefix, abc_char_id_base);
					}
					abc_emitter->emitAbcLoadError(abc_load_error.message);
					// FP rejects the ABC AT LOAD: the #1027 must surface even
					// under DoABC2 LAZY_INITIALIZE (the runtime otherwise
					// holds the stub's only script back and nothing prints —
					// avm2/verify_method_info_oob).
					abc_lazy = 0;
				}
				else
				{
					abc::VerifyError verr;
					if (!abc::validateAbcFile(abc_file, verr))
					{
						fprintf(stderr, "DoABC: validation failed: %s (%s)\n",
						        verr.message.c_str(), verr.detail.c_str());
						if (abc_emitter == nullptr)
						{
							abc_emitter = new abc::AbcEmitter(
								"RecompiledABC", abc_symbol_prefix,
								abc_char_id_base);
						}
						abc_emitter->emitAbcLoadError(verr.message);
						abc_lazy = 0;  // load-time rejection: never lazy
					}
					else
					{
						size_t verify_fails = 0;
						std::vector<abc::EmitBody> bodies(abc_file.method_bodies.size());
						for (size_t bi = 0; bi < abc_file.method_bodies.size(); ++bi)
						{
							abc::VerifyError body_err;
							bodies[bi].verified = abc::verifyMethodBody(
								abc_file, (abc::u32) bi, bodies[bi].ir, body_err);
							if (!bodies[bi].verified)
							{
								verify_fails += 1;
								bodies[bi].verify_error = body_err.message;
							}
						}

						if (abc_emitter == nullptr)
						{
							abc_emitter = new abc::AbcEmitter(
								"RecompiledABC", abc_symbol_prefix,
								abc_char_id_base);
						}
						abc_emitter->emitAbcTag(abc_file, bodies);

						printf("DoABC: parsed OK (%zu classes, %zu methods, %zu bodies, "
						       "%zu verify failure(s)); emitted AVM2 C (tag %d)\n",
						       abc_file.instances.size(), abc_file.methods.size(),
						       abc_file.method_bodies.size(), verify_fails,
						       abc_emitter->tagCount() - 1);
					}
				}

				// Record (frame, lazy) for however many registry entries this
				// tag produced. Doing it by tagCount() covers all three emit
				// paths (parse error, verify error, normal) uniformly, and
				// leaves the vector empty when a path emits no entry at all.
				if (abc_emitter != nullptr)
				{
					while (abc_tag_frames.size() < (size_t) abc_emitter->tagCount())
					{
						abc_tag_frames.push_back({ abc_frame, abc_lazy });
					}
				}

				cur_pos = body_start + tag.length;

				break;
			}

			case SWF_TAG_DEFINE_BUTTON:
			case SWF_TAG_DEFINE_BUTTON_2:
			{
				bool is_button2 = (tag.code == SWF_TAG_DEFINE_BUTTON_2);
				char* tag_body_start = cur_pos;
				u32 button_tag_length = tag.length;

				tag.clearFields();
				tag.setFieldCount(1);
				tag.configureNextField(SWF_FIELD_UI16); // ButtonId
				tag.parseFields(cur_pos);

				u16 button_id = (u16) tag.fields[0].value;

				// Register button char_id for place-before-define tracking.
				defined_chars.insert(button_id);

				std::string bp = "button_" + to_string(button_id);

				u16 action_offset = 0;
				char* action_offset_pos = nullptr;
				bool track_as_menu = false;

				if (is_button2)
				{
					// Reserved (UB7), TrackAsMenu (UB1)
					tag.clearFields();
					tag.setFieldCount(1);
					tag.configureNextField(SWF_FIELD_UI8);
					tag.parseFields(cur_pos);
					track_as_menu = (tag.fields[0].value & 1) != 0;

					// ActionOffset (UI16) — byte offset from this field to first BUTTONCONDACTION
					action_offset_pos = cur_pos;
					tag.clearFields();
					tag.setFieldCount(1);
					tag.configureNextField(SWF_FIELD_UI16);
					tag.parseFields(cur_pos);
					action_offset = (u16) tag.fields[0].value;
				}

				// Collect button records by state
				// `filters`: the bytes of its filter list, or NULL; `plain_cxform_id`: without the
				// colour matrices that were folded into cxform_id.
				struct ButtonRecord { u16 char_id; u16 depth; MATRIX matrix; u32 cxform_id;
				                      u8 blend_mode; const unsigned char* filters; u32 plain_cxform_id; bool cm_live, cm_folded; };
				bool btn_has_look = false;
				std::vector<ButtonRecord> up_records, over_records, down_records;
				std::vector<HitPiece> hit_records;

				while (true)
				{
					tag.clearFields();
					tag.setFieldCount(1);
					tag.configureNextField(SWF_FIELD_UI8); // flags
					tag.parseFields(cur_pos);

					u8 flags = (u8) tag.fields[0].value;
					if (flags == 0)
						break;

					bool has_blend_mode = is_button2 && (flags & 0x20);
					bool has_filter_list = is_button2 && (flags & 0x10);

					tag.clearFields();
					tag.setFieldCount(2);
					tag.configureNextField(SWF_FIELD_UI16); // CharacterId
					tag.configureNextField(SWF_FIELD_UI16); // PlaceDepth
					tag.parseFields(cur_pos);

					u16 char_id = (u16) tag.fields[0].value;
					u16 depth = (u16) tag.fields[1].value;

					MATRIX matrix;
					parseMatrix(matrix);

					u32 rec_cxform_id = 0, rec_plain_cxform_id = 0;
					u8 rec_blend_mode = 0;
					const unsigned char* rec_filters = NULL;
					PlaceCmCompose rec_cm;
					bool rec_cm_live = false;

					if (is_button2)
					{
						// Parse CXFORMWITHALPHA
						u32 cur_byte_bits_left = 8;
						SWFTag cxform_tag;

						cxform_tag.clearFields();
						cxform_tag.setFieldCount(3);
						cxform_tag.configureNextField(SWF_FIELD_UB, 1);
						cxform_tag.configureNextField(SWF_FIELD_UB, 1);
						cxform_tag.configureNextField(SWF_FIELD_UB, 4);
						cxform_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);

						bool has_add = cxform_tag.fields[0].value & 1;
						bool has_mult = cxform_tag.fields[1].value & 1;
						u32 nbits = (u32) cxform_tag.fields[2].value;

						s32 mult_r = 256, mult_g = 256, mult_b = 256, mult_a = 256;
						s32 add_r = 0, add_g = 0, add_b = 0, add_a = 0;

						if (has_mult)
						{
							cxform_tag.clearFields();
							cxform_tag.setFieldCount(4);
							cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
							cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
							cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
							cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
							cxform_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);

							mult_r = (s32) cxform_tag.fields[0].value;
							mult_g = (s32) cxform_tag.fields[1].value;
							mult_b = (s32) cxform_tag.fields[2].value;
							mult_a = (s32) cxform_tag.fields[3].value;
						}

						if (has_add)
						{
							cxform_tag.clearFields();
							cxform_tag.setFieldCount(4);
							cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
							cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
							cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
							cxform_tag.configureNextField(SWF_FIELD_SB, nbits);
							cxform_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);

							add_r = (s32) cxform_tag.fields[0].value;
							add_g = (s32) cxform_tag.fields[1].value;
							add_b = (s32) cxform_tag.fields[2].value;
							add_a = (s32) cxform_tag.fields[3].value;
						}

						if (cur_byte_bits_left != 8)
						{
							cur_pos += 1;
						}

						// Check if cxform is non-identity
						bool is_identity = (mult_r == 256 && mult_g == 256 && mult_b == 256 && mult_a == 256 &&
											add_r == 0 && add_g == 0 && add_b == 0 && add_a == 0);

						if (!is_identity)
						{
							rec_cxform_id = (u32) current_cxform;

							cxform_data << "\t" << to_string(mult_r) << "/256.0f," << endl
										<< "\t" << "0.0f," << endl
										<< "\t" << "0.0f," << endl
										<< "\t" << "0.0f," << endl
										<< "\t" << "0.0f," << endl
										<< "\t" << to_string(mult_g) << "/256.0f," << endl
										<< "\t" << "0.0f," << endl
										<< "\t" << "0.0f," << endl
										<< "\t" << "0.0f," << endl
										<< "\t" << "0.0f," << endl
										<< "\t" << to_string(mult_b) << "/256.0f," << endl
										<< "\t" << "0.0f," << endl
										<< "\t" << "0.0f," << endl
										<< "\t" << "0.0f," << endl
										<< "\t" << "0.0f," << endl
										<< "\t" << to_string(mult_a) << "/256.0f," << endl
										<< "\t" << to_string(add_r) << "/255.0f," << endl
										<< "\t" << to_string(add_g) << "/255.0f," << endl
										<< "\t" << to_string(add_b) << "/255.0f," << endl
										<< "\t" << to_string(add_a) << "/255.0f," << endl;

							current_cxform += 1;
						}
						rec_plain_cxform_id = rec_cxform_id;

						if (has_filter_list)
						{
							rec_filters = (const unsigned char*) cur_pos;
							u8 num_filters = *(u8*) cur_pos; cur_pos += 1;
							for (u8 f = 0; f < num_filters; f++)
							{
								u8 filter_id = *(u8*) cur_pos; cur_pos += 1;
								switch (filter_id)
								{
									case 0: cur_pos += 23; break; // DropShadowFilter
									case 1: cur_pos += 9; break;  // BlurFilter
									case 2: cur_pos += 15; break; // GlowFilter
									case 3: cur_pos += 27; break; // BevelFilter
									case 4: // GradientGlowFilter
									{
										u8 nc = *(u8*) cur_pos; cur_pos += 1;
										cur_pos += nc * 5 + 19;
										break;
									}
									case 5: // ConvolutionFilter
									{
										u8 mx = *(u8*) cur_pos; cur_pos += 1;
										u8 my = *(u8*) cur_pos; cur_pos += 1;
										cur_pos += 8 + mx * my * 4 + 5;
										break;
									}
									case 6: // ColorMatrixFilter
									{
										float cm[20];
										memcpy(cm, cur_pos, 80);
										cur_pos += 80;
										rec_cm.apply(cm);
										break;
									}
									case 7: // GradientBevelFilter
									{
										u8 nc = *(u8*) cur_pos; cur_pos += 1;
										cur_pos += nc * 5 + 19;
										break;
									}
								}
							}
						}

						if (rec_cm.any)
						{
							const s32 mult[4] = { mult_r, mult_g, mult_b, mult_a }, add[4] = { add_r, add_g, add_b, add_a };
							rec_cm_live = rec_cm.live(mult, add, context.shape_char_ids.count(char_id) > 0);
							if (!rec_cm_live)
							{
								rec_cm.emit(cxform_data, mult, add);
								rec_cxform_id = (u32) current_cxform;
								current_cxform += 1;
							}
						}

						if (has_blend_mode)
						{
							rec_blend_mode = *(u8*) cur_pos;
							cur_pos += 1;
						}
						btn_has_look |= rec_filters != NULL || rec_blend_mode > 1;
					}

					ButtonRecord rec = { char_id, depth, matrix, rec_cxform_id, rec_blend_mode, rec_filters, rec_plain_cxform_id,
					                     rec_cm_live, rec_cm.any && !rec_cm_live };
					if (flags & 0x01) up_records.push_back(rec);
					if (flags & 0x02) over_records.push_back(rec);
					if (flags & 0x04) down_records.push_back(rec);
					if (flags & 0x08) hit_records.push_back({ char_id, 0, matrix });
				}

				// The hit area is the union of all HIT records. A sprite counts with
				// what its first frame shows.
				std::vector<HitPiece> hit_pieces;
				for (auto& rec : hit_records)
					expandHitRecord(rec, hit_pieces, 0);

				// A state without records shows nothing: Flash takes the previous
				// state's children off the stage and puts none on (golden
				// from_gnash/misc-ming.all/ButtonPropertiesTest, which has no OVER
				// record). It does not fall back to another state.

				// Generate per-state frame functions
				const char* state_names[] = { "up", "over", "down" };
				std::vector<ButtonRecord>* state_records[] = { &up_records, &over_records, &down_records };

				for (int s = 0; s < 3; s++)
				{
					sprite_definitions << "void " << bp << "_frame_" << state_names[s]
									   << "(SWFAppContext* app_context)" << endl
									   << "{" << endl;

					for (auto& rec : *state_records[s])
					{
						size_t transform_id = current_transform;
						recompileMatrix(rec.matrix, transform_data);
						current_transform += 1;

						// Button state record — synthesized placement, always Place.
						// The runtime's g_btn_state_active preserve branch handles
						// re-placement at occupied depths before the Phase 3 check.
						sprite_definitions << "\t" << "tagPlaceObject2(app_context, "
										   << to_string(rec.depth) << ", "
										   << charId(rec.char_id) << ", "
										   << to_string(transform_id) << ", "
										   << to_string(rec.cxform_id) << ", 0, 0);" << endl;
						// All records of such a button: a character that stands in the
						// state before stays, and takes the look of its new record.
						if (btn_has_look)
						{
							static unsigned s_button_filter_site = 0;
							if (rec.filters != NULL)
								emitSpriteFilterList(sprite_definitions, rec.depth, rec.filters, 1000000u + s_button_filter_site++);
							sprite_definitions << "\t" << "tagSetRecordLook(app_context, " << to_string(rec.depth) << ", "
							                   << to_string(rec.blend_mode) << ", " << (rec.filters != NULL ? 1 : 0) << ");" << endl;
							if (rec.cm_live)
								sprite_definitions << "\t" << "tagSetColorMatrixLive(app_context, " << to_string(rec.depth) << ");" << endl;
							if (rec.cm_folded)
								sprite_definitions << "\t" << "tagSetColorMatrixFolded(app_context, " << to_string(rec.depth) << ", "
								                   << to_string(rec.plain_cxform_id) << ");" << endl;
						}
					}

					sprite_definitions << "}" << endl << endl;
				}

				// Generate state_funcs array: [up, over, down]
				sprite_forward_decls << "extern frame_func " << bp << "_state_funcs[];" << endl;

				sprite_definitions << "frame_func " << bp << "_state_funcs[] =" << endl
								   << "{" << endl
								   << "\t" << bp << "_frame_up," << endl
								   << "\t" << bp << "_frame_over," << endl
								   << "\t" << bp << "_frame_down," << endl
								   << "};" << endl << endl;

				// Emit the hit area: the first piece goes in the tagDefineButton call,
				// a longer list in its own table.
				u32 hit_transform_id = (u32) current_transform;
				for (auto& piece : hit_pieces)
				{
					recompileMatrix(piece.matrix, transform_data);
					current_transform += 1;
				}
				bool hit_table = hit_pieces.size() > 1 || (hit_pieces.size() == 1 && hit_pieces[0].ratio != 0);
				if (hit_table)
				{
					sprite_forward_decls << "extern ButtonHitRecord " << bp << "_hits[];" << endl;
					sprite_definitions << "ButtonHitRecord " << bp << "_hits[] =" << endl
									   << "{" << endl;
					for (size_t i = 0; i < hit_pieces.size(); i++)
						sprite_definitions << "\t" << "{ " << charId(hit_pieces[i].char_id) << ", "
										   << to_string(hit_transform_id + i) << ", "
										   << to_string(hit_pieces[i].ratio) << " }," << endl;
					sprite_definitions << "};" << endl << endl;
				}

				// Parse button actions
				struct BtnAction { u16 condition; std::string func_name; };
				std::vector<BtnAction> btn_actions;

				if (!is_button2)
				{
					// DefineButton: remaining bytes are a simple ActionRecord sequence
					// firing on OverDownToOverUp (condition bit 4 = 0x0010)
					char* action_end = tag_body_start + button_tag_length;
					if (cur_pos < action_end && *(u8*)cur_pos != 0x00)
					{
						std::string func_name = bp + "_action_" + to_string(next_script_i);
						context.out_script_header << endl << "void " << func_name << "(SWFAppContext* app_context);";

						ofstream out_script_file(context.output_scripts_folder + "script_" + to_string(next_script_i) + ".c", ios_base::out);
						// Try-helper mode lifts try bodies into STATIC functions that must
						// sit at file scope ahead of their caller, so the function text is
						// buffered and the lifted definitions are written out first.
						std::ostringstream out_script;
						out_script << "#include <recomp.h>" << endl
								   << "#include <setjmp.h>" << endl
								   << "#include \"script_decls.h\"" << endl << endl
								   << "void " << func_name << "(SWFAppContext* app_context)" << endl
								   << "{" << endl;
						out_script << "\t" << "char str_buffer[17];" << endl << endl;
						out_script << "\t" << "actionResetRegisters();" << endl << endl;
						next_script_i += 1;

						action.parseActions(context, cur_pos, out_script);
						out_script << "}";
						writeScriptFile(out_script_file, action.takeLiftedTryDefs(), out_script.str());

						btn_actions.push_back({ 0x0008, func_name }); // OverDownToOverUp
					}
				}
				else if (action_offset > 0 && action_offset_pos != nullptr)
				{
					// DefineButton2: parse BUTTONCONDACTION chain
					char* action_ptr = action_offset_pos + action_offset;

					while (true)
					{
						u16 cond_action_size = *(u16*) action_ptr; action_ptr += 2;
						u16 condition = *(u16*) action_ptr; action_ptr += 2;

						std::string func_name = bp + "_action_" + to_string(next_script_i);
						context.out_script_header << endl << "void " << func_name << "(SWFAppContext* app_context);";

						ofstream out_script_file(context.output_scripts_folder + "script_" + to_string(next_script_i) + ".c", ios_base::out);
						// Try-helper mode lifts try bodies into STATIC functions that must
						// sit at file scope ahead of their caller, so the function text is
						// buffered and the lifted definitions are written out first.
						std::ostringstream out_script;
						out_script << "#include <recomp.h>" << endl
								   << "#include <setjmp.h>" << endl
								   << "#include \"script_decls.h\"" << endl << endl
								   << "void " << func_name << "(SWFAppContext* app_context)" << endl
								   << "{" << endl;
						out_script << "\t" << "char str_buffer[17];" << endl << endl;
						out_script << "\t" << "actionResetRegisters();" << endl << endl;
						next_script_i += 1;

						action.parseActions(context, action_ptr, out_script);
						out_script << "}";
						writeScriptFile(out_script_file, action.takeLiftedTryDefs(), out_script.str());

						btn_actions.push_back({ condition, func_name });

						if (cond_action_size == 0)
							break; // Last block
					}
				}
				// Generate ButtonAction array (or NULL if no actions)
				if (!btn_actions.empty())
				{
					sprite_forward_decls << "extern ButtonAction " << bp << "_actions[];" << endl;

					sprite_definitions << "ButtonAction " << bp << "_actions[] =" << endl
									   << "{" << endl;
					for (auto& ba : btn_actions)
					{
						sprite_definitions << "\t" << "{ 0x" << std::hex << ba.condition << std::dec
										   << ", " << ba.func_name << " }," << endl;
					}
					sprite_definitions << "};" << endl << endl;
				}

				// Emit tagDefineButton call
				context.tag_main << "\t" << "tagDefineButton(app_context, "
								 << charId(button_id) << ", "
								 << bp << "_state_funcs, "
								 << charId(hit_pieces.empty() ? 0 : hit_pieces[0].char_id) << ", "
								 << to_string(hit_pieces.empty() ? 0 : hit_transform_id) << ", "
								 << (btn_actions.empty() ? "NULL" : bp + "_actions") << ", "
								 << to_string(btn_actions.size()) << ");" << endl;
				if (track_as_menu)
					context.tag_main << "\t" << "tagSetButtonMenu(app_context, " << charId(button_id) << ");" << endl;
				if (hit_table)
					context.tag_main << "\t" << "tagSetButtonHits(app_context, "
									 << charId(button_id) << ", "
									 << bp << "_hits, "
									 << to_string(hit_pieces.size()) << ");" << endl;

				// Skip any remaining bytes
				cur_pos = tag_body_start + button_tag_length;

				break;
			}

			default:
			{
				fprintf(stderr, "Tag type %d not implemented.\n", tag.code);
				break;
			}
		}
		
		num_finished_tags += 1;
	}
	
	u8 rgbLerp(u8 start, u8 end, float t)
	{
		int diff = end - start;
		return (u8) (start + t*diff);
	}

	MATRIX SWF::identityMatrix()
	{
		return { 1.0f, 1.0f, 0.0f, 0.0f, 0, 0 };
	}

	// One HIT record of a button as the drawable characters it is made of. Only
	// sprites are replaced: by the characters of their first frame, with the
	// matrices composed. A mask inside such a sprite neither hits nor clips.
	void SWF::expandHitRecord(const HitPiece& rec, std::vector<HitPiece>& out, int depth)
	{
		auto it = hit_sprite_frames.find(rec.char_id);
		if (it == hit_sprite_frames.end())
		{
			out.push_back(rec);
			return;
		}
		if (depth > 16) return;
		const MATRIX& o = rec.matrix;
		for (auto& entry : it->second)
		{
			const MATRIX& i = entry.second.matrix;
			HitPiece piece = entry.second;
			piece.matrix.scale_x = o.scale_x * i.scale_x + o.rotateskew_1 * i.rotateskew_0;
			piece.matrix.rotateskew_0 = o.rotateskew_0 * i.scale_x + o.scale_y * i.rotateskew_0;
			piece.matrix.rotateskew_1 = o.scale_x * i.rotateskew_1 + o.rotateskew_1 * i.scale_y;
			piece.matrix.scale_y = o.rotateskew_0 * i.rotateskew_1 + o.scale_y * i.scale_y;
			piece.matrix.translate_x = (s32) lroundf(o.scale_x * i.translate_x + o.rotateskew_1 * i.translate_y) + o.translate_x;
			piece.matrix.translate_y = (s32) lroundf(o.rotateskew_0 * i.translate_x + o.scale_y * i.translate_y) + o.translate_y;
			expandHitRecord(piece, out, depth + 1);
		}
	}

	void SWF::recompileMatrix(MATRIX matrix, std::stringstream& out)
	{
		out << std::fixed << std::setprecision(15)
			<< "\t" << matrix.scale_x << "f," << endl
			<< "\t" << matrix.rotateskew_0 << "f," << endl
			<< "\t" << "0.0f," << endl
			<< "\t" << "0.0f," << endl

			<< "\t" << matrix.rotateskew_1 << "f," << endl
			<< "\t" << matrix.scale_y << "f," << endl
			<< "\t" << "0.0f," << endl
			<< "\t" << "0.0f," << endl

			<< "\t" << "0.0f," << endl
			<< "\t" << "0.0f," << endl
			<< "\t" << "1.0f," << endl
			<< "\t" << "0.0f," << endl

			<< "\t" << (float) matrix.translate_x << "f," << endl
			<< "\t" << (float) matrix.translate_y << "f," << endl
			<< "\t" << "0.0f," << endl
			<< "\t" << "1.0f," << endl;
	}

	// The last word of a shape_data row. A bitmap fill's high half is the number of
	// its matrix among the bitmap fills until shapeRows().
	void SWF::putStyleIndex(u8 fill_type, u32 index)
	{
		if (fill_type < FILL_BITMAP_REPEAT)
		{
			shape_data << "0x" << std::hex << std::uppercase << index;
			return;
		}
		char word[16];
		snprintf(word, sizeof(word), "0x%08X", index);
		bitmap_style_at.push_back((size_t) shape_data.tellp());
		shape_data << word;
	}

	std::string SWF::shapeRows()
	{
		std::string rows = shape_data.str();
		for (size_t at : bitmap_style_at)
		{
			u32 index = (u32) strtoul(rows.substr(at, 10).c_str(), nullptr, 16);
			index = (index & 0xFFFFu) | (((index >> 16) + (u32) current_gradient) & 0xFFFFu) << 16;
			char word[16];
			snprintf(word, sizeof(word), "0x%08X", index);
			rows.replace(at, 10, word);
		}
		return rows;
	}

	// Emit a SWF gradient MATRIX as a 4x4 forward matrix that maps normalized
	// gradient UVs in [0,1] (not SWF's native [-16384,+16384]) to shape coords.
	// The runtime's vertex shader uses the (compute-shader-inverted) matrix to
	// compute `linear_t = apply_spread(inv_pos.x, ...)` and `apply_spread` for
	// pad mode clamps to [0,1], so an un-normalized matrix collapses the entire
	// shape to the two gradient endpoints. (See render_webgpu.c
	// "normalization baked into inverse matrix" for the matching dynamic path.)
	// Bakes M_new = M_old * N^-1 where N^-1 = diag(32768,32768,1,1) with
	// translate column (-16384,-16384,0,1), equivalent to substituting
	// grad_coord = uv * 32768 - 16384 into the old forward matrix.
	void SWF::recompileGradientMatrix(MATRIX matrix, std::stringstream& out)
	{
		float new_scale_x       = 32768.0f * matrix.scale_x;
		float new_rotateskew_0  = 32768.0f * matrix.rotateskew_0;
		float new_rotateskew_1  = 32768.0f * matrix.rotateskew_1;
		float new_scale_y       = 32768.0f * matrix.scale_y;
		float new_translate_x   = -16384.0f * matrix.scale_x
		                          - 16384.0f * matrix.rotateskew_1
		                          + (float) matrix.translate_x;
		float new_translate_y   = -16384.0f * matrix.rotateskew_0
		                          - 16384.0f * matrix.scale_y
		                          + (float) matrix.translate_y;
		out << std::fixed << std::setprecision(15)
			<< "\t" << new_scale_x       << "f," << endl
			<< "\t" << new_rotateskew_0  << "f," << endl
			<< "\t" << "0.0f," << endl
			<< "\t" << "0.0f," << endl

			<< "\t" << new_rotateskew_1  << "f," << endl
			<< "\t" << new_scale_y       << "f," << endl
			<< "\t" << "0.0f," << endl
			<< "\t" << "0.0f," << endl

			<< "\t" << "0.0f," << endl
			<< "\t" << "0.0f," << endl
			<< "\t" << "1.0f," << endl
			<< "\t" << "0.0f," << endl

			<< "\t" << new_translate_x   << "f," << endl
			<< "\t" << new_translate_y   << "f," << endl
			<< "\t" << "0.0f," << endl
			<< "\t" << "1.0f," << endl;
	}
	
	FillStyle* SWF::parseFillStyles(u16 fill_style_count)
	{
		SWFTag fill_data;
		
		FillStyle* fill_styles = new FillStyle[fill_style_count]();
		
		for (u16 i = 0; i < fill_style_count; ++i)
		{
			fill_data.clearFields();
			fill_data.setFieldCount(1);
			
			fill_data.configureNextField(SWF_FIELD_UI8, 8);
			
			fill_data.parseFields(cur_pos);
			
			fill_styles[i].type = (u8) fill_data.fields[0].value;
			// Bitmap smoothing only exists from SWF 8 (Ruffle swf/src/read.rs
			// read_fill_style: `is_smoothed: self.version >= 8 && ...`). Older
			// movies wrote 0x40/0x41 for every bitmap fill and the player
			// sampled them nearest; the s16 per-fill sampler made that visible
			// (visual/define_bits_lossless2_rgb15, SWF 6, went 0 -> 5850).
			if (header.version < 8
			    && (fill_styles[i].type == FILL_BITMAP_REPEAT
			        || fill_styles[i].type == FILL_BITMAP_CLIPPED))
			{
				fill_styles[i].type |= 0x02;
			}
			
			switch (fill_styles[i].type)
			{
				case FILL_SOLID:
				{
					if (shape_has_alpha)
					{
						RGBA.parseFields(cur_pos);

						fill_styles[i].r = (u8) RGBA.fields[0].value;
						fill_styles[i].g = (u8) RGBA.fields[1].value;
						fill_styles[i].b = (u8) RGBA.fields[2].value;
						fill_styles[i].a = (u8) RGBA.fields[3].value;
					}
					else
					{
						RGB.parseFields(cur_pos);

						fill_styles[i].r = (u8) RGB.fields[0].value;
						fill_styles[i].g = (u8) RGB.fields[1].value;
						fill_styles[i].b = (u8) RGB.fields[2].value;
						fill_styles[i].a = 255;
					}

					fill_styles[i].index = current_color;

					color_data << "\t" << "{ "
							   << to_string(fill_styles[i].r) << "/255.0f, "
							   << to_string(fill_styles[i].g) << "/255.0f, "
							   << to_string(fill_styles[i].b) << "/255.0f, "
							   << to_string(fill_styles[i].a) << "/255.0f }," << endl;

					current_color += 1;

					break;
				}
				
				case FILL_GRAD_LINEAR:
				case FILL_GRAD_RADIAL:
				case FILL_GRAD_FOCAL:
				{
					MATRIX matrix;
					parseMatrix(matrix);

					recompileGradientMatrix(matrix, uninv_mat_data);

					fill_data.clearFields();
					fill_data.setFieldCount(1);

					fill_data.configureNextField(SWF_FIELD_UI8);

					fill_data.parseFields(cur_pos);

					fill_styles[i].gradient.spread_mode = (u8) ((fill_data.fields[0].value & 0b11000000) >> 6);
					fill_styles[i].gradient.interpolation_mode = (u8) ((fill_data.fields[0].value & 0b00110000) >> 4);
					fill_styles[i].gradient.num_grads = (u8) (fill_data.fields[0].value & 0b00001111);

					bool use_linear_rgb = (fill_styles[i].gradient.interpolation_mode == 1);

					for (int j = 0; j < fill_styles[i].gradient.num_grads; ++j)
					{
						fill_data.clearFields();
						fill_data.setFieldCount(1);

						fill_data.configureNextField(SWF_FIELD_UI8);

						fill_data.parseFields(cur_pos);

						fill_styles[i].gradient.records[j].ratio = (u8) fill_data.fields[0].value;

						if (shape_has_alpha)
						{
							RGBA.parseFields(cur_pos);

							fill_styles[i].gradient.records[j].r = (u8) RGBA.fields[0].value;
							fill_styles[i].gradient.records[j].g = (u8) RGBA.fields[1].value;
							fill_styles[i].gradient.records[j].b = (u8) RGBA.fields[2].value;
							fill_styles[i].gradient.records[j].a = (u8) RGBA.fields[3].value;
						}
						else
						{
							RGB.parseFields(cur_pos);

							fill_styles[i].gradient.records[j].r = (u8) RGB.fields[0].value;
							fill_styles[i].gradient.records[j].g = (u8) RGB.fields[1].value;
							fill_styles[i].gradient.records[j].b = (u8) RGB.fields[2].value;
							fill_styles[i].gradient.records[j].a = 255;
						}

					}

					// Bake the 256-row ramp with Ruffle's CommonGradient::new walk
					// (render/wgpu/src/mesh.rs)
					// (gradient_ramp.h). The old code appended rows per SEGMENT, which
					// only sums to 256 for a strictly-increasing ratio list: a duplicate
					// ratio emitted 0 rows and a decreasing one emitted 0 rows, so
					// e.g. visual/gradient_nonsequential_ratios wrote 336 rows into its
					// own 256-row texture slot and shifted every later gradient.
					{
						GradientRampStop ramp_stops[15];
						int ramp_n = (int) fill_styles[i].gradient.num_grads;
						if (ramp_n > 15) ramp_n = 15;

						for (int j = 0; j < ramp_n; ++j)
						{
							GradientRecord& gr = fill_styles[i].gradient.records[j];
							ramp_stops[j].ratio = gr.ratio;
							ramp_stops[j].r = gr.r;
							ramp_stops[j].g = gr.g;
							ramp_stops[j].b = gr.b;
							ramp_stops[j].a = gr.a;
						}

						u8 ramp[256 * 4];
						gradient_ramp_build(ramp_stops, ramp_n,
						                    use_linear_rgb ? GRADIENT_RAMP_LINEAR
						                                   : GRADIENT_RAMP_SRGB,
						                    GRADIENT_RAMP_TRUNC, ramp);

						for (int t = 0; t < 256; ++t)
						{
							gradient_data << "\t" << "{ "
							              << to_string(ramp[t * 4 + 0]) << ", "
							              << to_string(ramp[t * 4 + 1]) << ", "
							              << to_string(ramp[t * 4 + 2]) << ", "
							              << to_string(ramp[t * 4 + 3]) << " },"
							              << endl;
						}
					}

					fill_styles[i].index = current_gradient;

					// Parse focal point for FOCALGRADIENT (fill type 0x13)
					if (fill_styles[i].type == FILL_GRAD_FOCAL)
					{
						fill_data.clearFields();
						fill_data.setFieldCount(1);

						fill_data.configureNextField(SWF_FIELD_UI16);

						fill_data.parseFields(cur_pos);

						// FIXED8: signed 8.8 fixed-point, value / 256.0
						s16 focal_fixed8 = (s16) fill_data.fields[0].value;
						float focal_point = (float) focal_fixed8 / 256.0f;

						// Encode focal point in upper 16 bits of index
						// Shader decodes: focal = (style_upper - 32768) / 16384.0
						u16 focal_encoded = (u16) (focal_point * 16384.0f + 32768.0f);
						fill_styles[i].index |= ((size_t) focal_encoded << 16);
					}

					current_gradient += 1;

					break;
				}

				case FILL_BITMAP_REPEAT:
				case FILL_BITMAP_CLIPPED:
				case FILL_BITMAP_REPEAT_NONSMOOTH:
				case FILL_BITMAP_CLIPPED_NONSMOOTH:
				{
					fill_data.clearFields();
					fill_data.setFieldCount(1);
					
					fill_data.configureNextField(SWF_FIELD_UI16);
					
					fill_data.parseFields(cur_pos);
					
					u16 char_id = (u16) fill_data.fields[0].value;
					
					fill_styles[i].index = ((current_bitmap_mat & 0xFFFF) << 16) | char_id_to_bitmap_id[char_id];
					
					MATRIX matrix;
					parseMatrix(matrix);
					
					recompileMatrix(matrix, bitmap_mat_data);
					current_bitmap_mat += 1;
					
					break;
				}
			}
		}
		
		return fill_styles;
	}
	
	// A line painted with a bitmap: its number and that of its matrix, as a fill has them.
	static void lineBitmap(LineStyle& line, const FillStyle& fill)
	{
		line.fill_type = (u8) fill.type;
		line.fill_index = fill.index;
		line.a = 255;
	}

	LineStyle* SWF::parseLineStyles(u16 line_style_count)
	{
		SWFTag line_data;

		LineStyle* line_styles = new LineStyle[line_style_count]();

		for (u16 i = 0; i < line_style_count; ++i)
		{
			if (shape_is_v4)
			{
				// LINESTYLE2 format
				// Width: UI16
				line_data.clearFields();
				line_data.setFieldCount(1);

				line_data.configureNextField(SWF_FIELD_UI16, 16);

				line_data.parseFields(cur_pos);

				line_styles[i].width = (u16) line_data.fields[0].value;

				// StartCapStyle(UB2), JoinStyle(UB2), HasFillFlag(UB1),
				// NoHScaleFlag(UB1), NoVScaleFlag(UB1), PixelHintingFlag(UB1)
				line_data.clearFields();
				line_data.setFieldCount(1);

				line_data.configureNextField(SWF_FIELD_UI8, 8);

				line_data.parseFields(cur_pos);

				u8 flags1 = (u8) line_data.fields[0].value;
				u8 join_style = (flags1 >> 4) & 0x03;
				bool has_fill = (flags1 >> 3) & 0x01;

				line_styles[i].start_cap = (flags1 >> 6) & 0x03;
				line_styles[i].line_join = join_style;
				line_styles[i].scale_flags = (u8) ((flags1 & 0x01)          // pixelHinting
				                                 | (((flags1 >> 2) & 1) << 1)  // noHScale
				                                 | (((flags1 >> 1) & 1) << 2)); // noVScale

				// Reserved(UB5), NoClose(UB1), EndCapStyle(UB2)
				line_data.clearFields();
				line_data.setFieldCount(1);

				line_data.configureNextField(SWF_FIELD_UI8, 8);

				line_data.parseFields(cur_pos);

				line_styles[i].end_cap = ((u8) line_data.fields[0].value) & 0x03;

				// MiterLimitFactor: FIXED8 (only if JoinStyle == 2)
				if (join_style == 2)
				{
					line_data.clearFields();
					line_data.setFieldCount(1);

					line_data.configureNextField(SWF_FIELD_UI16, 16);

					line_data.parseFields(cur_pos);

					// FIXED8. Ruffle hands this straight to lyon's
					// with_miter_limit and degrades to a BEVEL below lyon's
					// StrokeOptions::MINIMUM_MITER_LIMIT (1.0); drawLineJoin
					// applies both rules.
					line_styles[i].miter_limit =
						((double) (u16) line_data.fields[0].value) / 256.0;
				}

				if (!has_fill)
				{
					// Color: RGBA
					RGBA.parseFields(cur_pos);

					line_styles[i].r = (u8) RGBA.fields[0].value;
					line_styles[i].g = (u8) RGBA.fields[1].value;
					line_styles[i].b = (u8) RGBA.fields[2].value;
					line_styles[i].a = (u8) RGBA.fields[3].value;
				}
				else
				{
					// FillType: FILLSTYLE. parseFillStyles already registers the
					// gradient ramp + its inverse matrix and hands back the
					// style index, so a gradient stroke only has to CARRY that
					// index — the old code kept fill[0].r/g/b/a, which a
					// gradient fill never populates, so every LINESTYLE2
					// gradient stroke became transparent black
					// (from_shumway/acid/acid-gradient-2 rendered blank).
					FillStyle* fill = parseFillStyles(1);

					line_styles[i].r = fill[0].r;
					line_styles[i].g = fill[0].g;
					line_styles[i].b = fill[0].b;
					line_styles[i].a = fill[0].a;

					if (fill[0].type == FILL_GRAD_LINEAR
					    || fill[0].type == FILL_GRAD_RADIAL
					    || fill[0].type == FILL_GRAD_FOCAL)
					{
						line_styles[i].fill_type = fill[0].type;
						line_styles[i].fill_spread_mode = fill[0].gradient.spread_mode;
						line_styles[i].fill_interp = fill[0].gradient.interpolation_mode;
						line_styles[i].fill_index = fill[0].index;
					}
					else if (fill[0].type >= FILL_BITMAP_REPEAT) lineBitmap(line_styles[i], fill[0]);

					delete[] fill;
				}
			}
			else if (shape_has_alpha)
			{
				line_data.clearFields();
				line_data.setFieldCount(5);

				line_data.configureNextField(SWF_FIELD_UI16, 16);
				line_data.configureNextField(SWF_FIELD_UI8, 8);
				line_data.configureNextField(SWF_FIELD_UI8, 8);
				line_data.configureNextField(SWF_FIELD_UI8, 8);
				line_data.configureNextField(SWF_FIELD_UI8, 8);

				line_data.parseFields(cur_pos);

				line_styles[i].width = (u16) line_data.fields[0].value;
				line_styles[i].r = (u8) line_data.fields[1].value;
				line_styles[i].g = (u8) line_data.fields[2].value;
				line_styles[i].b = (u8) line_data.fields[3].value;
				line_styles[i].a = (u8) line_data.fields[4].value;
			}
			else
			{
				line_data.clearFields();
				line_data.setFieldCount(4);

				line_data.configureNextField(SWF_FIELD_UI16, 16);
				line_data.configureNextField(SWF_FIELD_UI8, 8);
				line_data.configureNextField(SWF_FIELD_UI8, 8);
				line_data.configureNextField(SWF_FIELD_UI8, 8);

				line_data.parseFields(cur_pos);

				line_styles[i].width = (u16) line_data.fields[0].value;
				line_styles[i].r = (u8) line_data.fields[1].value;
				line_styles[i].g = (u8) line_data.fields[2].value;
				line_styles[i].b = (u8) line_data.fields[3].value;
				line_styles[i].a = 255;
			}

			line_styles[i].index = current_color;

			color_data << "\t" << "{ "
					   << to_string(line_styles[i].r) << "/255.0f, "
					   << to_string(line_styles[i].g) << "/255.0f, "
					   << to_string(line_styles[i].b) << "/255.0f, "
					   << to_string(line_styles[i].a) << "/255.0f }," << endl;

			current_color += 1;
		}

		return line_styles;
	}

	// morph_paint_data: {fill type, ...}. A colour is r | g << 8 | b << 16 | a << 24,
	// a matrix a, b, c, d (16.16) and tx, ty (twips).
	//   solid     start colour, end colour
	//   gradient  number of stops, start focal, end focal (8.8), start matrix, end
	//             matrix, then per stop: start ratio | end ratio << 8, start colour,
	//             end colour
	//   bitmap    start matrix, end matrix
	s32 SWF::morphPaintColor(u8 r, u8 g, u8 b, u8 a)
	{
		return (s32) ((u32) r | ((u32) g << 8) | ((u32) b << 16) | ((u32) a << 24));
	}

	void SWF::morphPaintMatrix(const MATRIX& m)
	{
		for (float v : { m.scale_x, m.rotateskew_0, m.rotateskew_1, m.scale_y })
			morph_paint_data.push_back((s32) llround((double) v * 65536.0));
		morph_paint_data.push_back(m.translate_x);
		morph_paint_data.push_back(m.translate_y);
	}

	FillStyle* SWF::parseMorphFillStyles(u16 fill_style_count)
	{
		SWFTag fill_data;

		FillStyle* fill_styles = new FillStyle[fill_style_count]();

		for (u16 i = 0; i < fill_style_count; ++i)
		{
			fill_data.clearFields();
			fill_data.setFieldCount(1);

			fill_data.configureNextField(SWF_FIELD_UI8, 8);

			fill_data.parseFields(cur_pos);

			fill_styles[i].type = (u8) fill_data.fields[0].value;
			// Bitmap smoothing only exists from SWF 8 (Ruffle swf/src/read.rs
			// read_fill_style: `is_smoothed: self.version >= 8 && ...`). Older
			// movies wrote 0x40/0x41 for every bitmap fill and the player
			// sampled them nearest; the s16 per-fill sampler made that visible
			// (visual/define_bits_lossless2_rgb15, SWF 6, went 0 -> 5850).
			if (header.version < 8
			    && (fill_styles[i].type == FILL_BITMAP_REPEAT
			        || fill_styles[i].type == FILL_BITMAP_CLIPPED))
			{
				fill_styles[i].type |= 0x02;
			}

			fill_styles[i].morph_paint = morph_paint_data.size();
			morph_paint_data.push_back(fill_styles[i].type);

			switch (fill_styles[i].type)
			{
				case FILL_SOLID:
				{
					// StartColor (RGBA)
					RGBA.parseFields(cur_pos);

					fill_styles[i].r = (u8) RGBA.fields[0].value;
					fill_styles[i].g = (u8) RGBA.fields[1].value;
					fill_styles[i].b = (u8) RGBA.fields[2].value;
					fill_styles[i].a = (u8) RGBA.fields[3].value;

					// EndColor (RGBA)
					RGBA.parseFields(cur_pos);

					u8 end_r = (u8) RGBA.fields[0].value;
					u8 end_g = (u8) RGBA.fields[1].value;
					u8 end_b = (u8) RGBA.fields[2].value;
					u8 end_a = (u8) RGBA.fields[3].value;

					fill_styles[i].index = current_color;
					// END colour lives in morph_end_color_data at its own counter
					// (NOT current_color): the two tables advance independently, so
					// the AVM2 morph raster needs this explicit end index.
					fill_styles[i].morph_end_index = current_morph_end_color;

					color_data << "\t" << "{ "
							   << to_string(fill_styles[i].r) << "/255.0f, "
							   << to_string(fill_styles[i].g) << "/255.0f, "
							   << to_string(fill_styles[i].b) << "/255.0f, "
							   << to_string(fill_styles[i].a) << "/255.0f }," << endl;

					current_color += 1;

					morph_end_color_data << "\t" << "{ "
							   << to_string(end_r) << "/255.0f, "
							   << to_string(end_g) << "/255.0f, "
							   << to_string(end_b) << "/255.0f, "
							   << to_string(end_a) << "/255.0f }," << endl;

					current_morph_end_color += 1;

					morph_paint_data.push_back(morphPaintColor(fill_styles[i].r, fill_styles[i].g, fill_styles[i].b, fill_styles[i].a));
					morph_paint_data.push_back(morphPaintColor(end_r, end_g, end_b, end_a));

					break;
				}

				case FILL_GRAD_LINEAR:
				case FILL_GRAD_RADIAL:
				case FILL_GRAD_FOCAL:
				{
					// StartGradientMatrix
					MATRIX matrix;
					parseMatrix(matrix);

					recompileGradientMatrix(matrix, uninv_mat_data);

					// The triangles keep the start matrix; the scan has both.
					MATRIX end_matrix;
					parseMatrix(end_matrix);

					const size_t head = morph_paint_data.size();
					morph_paint_data.insert(morph_paint_data.end(), 3, 0);
					morphPaintMatrix(matrix);
					morphPaintMatrix(end_matrix);

					// Spread mode, interpolation mode and number of stops, packed as in
					// a plain gradient (Ruffle read_morph_gradient; both tag versions)
					fill_data.clearFields();
					fill_data.setFieldCount(1);

					fill_data.configureNextField(SWF_FIELD_UI8);

					fill_data.parseFields(cur_pos);

					fill_styles[i].gradient.spread_mode = (u8) ((fill_data.fields[0].value >> 6) & 3);
					fill_styles[i].gradient.interpolation_mode = (u8) ((fill_data.fields[0].value >> 4) & 3);
					fill_styles[i].gradient.num_grads = (u8) (fill_data.fields[0].value & 15);
					const bool use_linear_rgb = fill_styles[i].gradient.interpolation_mode == 1;

					for (int j = 0; j < fill_styles[i].gradient.num_grads; ++j)
					{
						// StartRatio (UI8)
						fill_data.clearFields();
						fill_data.setFieldCount(1);

						fill_data.configureNextField(SWF_FIELD_UI8);

						fill_data.parseFields(cur_pos);

						u8 start_ratio = (u8) fill_data.fields[0].value;

						// StartColor (RGBA)
						RGBA.parseFields(cur_pos);

						fill_styles[i].gradient.records[j].ratio = start_ratio;
						fill_styles[i].gradient.records[j].r = (u8) RGBA.fields[0].value;
						fill_styles[i].gradient.records[j].g = (u8) RGBA.fields[1].value;
						fill_styles[i].gradient.records[j].b = (u8) RGBA.fields[2].value;
						fill_styles[i].gradient.records[j].a = (u8) RGBA.fields[3].value;

						const s32 start_color = morphPaintColor((u8) RGBA.fields[0].value, (u8) RGBA.fields[1].value,
						                                        (u8) RGBA.fields[2].value, (u8) RGBA.fields[3].value);

						// EndRatio (UI8), EndColor (RGBA)
						fill_data.clearFields();
						fill_data.setFieldCount(1);
						fill_data.configureNextField(SWF_FIELD_UI8);
						fill_data.parseFields(cur_pos);
						RGBA.parseFields(cur_pos);

						morph_paint_data.push_back(start_ratio | ((s32) (u8) fill_data.fields[0].value << 8));
						morph_paint_data.push_back(start_color);
						morph_paint_data.push_back(morphPaintColor((u8) RGBA.fields[0].value, (u8) RGBA.fields[1].value,
						                                           (u8) RGBA.fields[2].value, (u8) RGBA.fields[3].value));
					}

					morph_paint_data[head] = fill_styles[i].gradient.num_grads | (s32) fill_styles[i].gradient.spread_mode << 8
					                       | (s32) use_linear_rgb << 10;

					// Bake the start ramp with the same Ruffle CommonGradient walk
					// (render/wgpu/src/mesh.rs) as
					// the plain-shape path (gradient_ramp.h). The old per-segment
					// walker emitted one extra row for every additional stop at ratio
					// 255 (and none for duplicate/decreasing ratios), so the row count
					// stopped summing to 256 and every LATER gradient in the movie was
					// read from a shifted texture row: from_shumway/acid/acid-morph's
					// morph 1 (start stops 0,255,255,255,255,255,255) wrote 261 rows
					// and slid the static shapes' rainbow ramps ~3 px right. Byte-
					// identical to the old walker for strictly increasing ratios.
					{
						GradientRampStop ramp_stops[15];
						int ramp_n = (int) fill_styles[i].gradient.num_grads;

						for (int j = 0; j < ramp_n; ++j)
						{
							GradientRecord& gr = fill_styles[i].gradient.records[j];
							ramp_stops[j].ratio = gr.ratio;
							ramp_stops[j].r = gr.r;
							ramp_stops[j].g = gr.g;
							ramp_stops[j].b = gr.b;
							ramp_stops[j].a = gr.a;
						}

						u8 ramp[256 * 4];
						gradient_ramp_build(ramp_stops, ramp_n,
						                    use_linear_rgb ? GRADIENT_RAMP_LINEAR
						                                   : GRADIENT_RAMP_SRGB,
						                    GRADIENT_RAMP_TRUNC, ramp);

						for (int t = 0; t < 256; ++t)
						{
							gradient_data << "\t" << "{ "
							              << to_string(ramp[t * 4 + 0]) << ", "
							              << to_string(ramp[t * 4 + 1]) << ", "
							              << to_string(ramp[t * 4 + 2]) << ", "
							              << to_string(ramp[t * 4 + 3]) << " },"
							              << endl;
						}
					}

					fill_styles[i].index = current_gradient;

					if (fill_styles[i].type == FILL_GRAD_FOCAL)
					{
						fill_data.clearFields();
						fill_data.setFieldCount(1);

						fill_data.configureNextField(SWF_FIELD_UI16);

						fill_data.parseFields(cur_pos);

						s16 focal_fixed8 = (s16) fill_data.fields[0].value;
						float focal_point = (float) focal_fixed8 / 256.0f;

						u16 focal_encoded = (u16) (focal_point * 16384.0f + 32768.0f);
						fill_styles[i].index |= ((size_t) focal_encoded << 16);

						// EndFocalPoint (FIXED8)
						fill_data.clearFields();
						fill_data.setFieldCount(1);
						fill_data.configureNextField(SWF_FIELD_UI16);
						fill_data.parseFields(cur_pos);
						morph_paint_data[head + 1] = focal_fixed8;
						morph_paint_data[head + 2] = (s16) fill_data.fields[0].value;
					}

					current_gradient += 1;

					break;
				}

				case FILL_BITMAP_REPEAT:
				case FILL_BITMAP_CLIPPED:
				case FILL_BITMAP_REPEAT_NONSMOOTH:
				case FILL_BITMAP_CLIPPED_NONSMOOTH:
				{
					fill_data.clearFields();
					fill_data.setFieldCount(1);

					fill_data.configureNextField(SWF_FIELD_UI16);

					fill_data.parseFields(cur_pos);

					u16 char_id = (u16) fill_data.fields[0].value;

					fill_styles[i].index = ((current_bitmap_mat & 0xFFFF) << 16) | char_id_to_bitmap_id[char_id];

					// StartBitmapMatrix
					MATRIX matrix;
					parseMatrix(matrix);

					recompileMatrix(matrix, bitmap_mat_data);
					current_bitmap_mat += 1;

					// The triangles keep the start matrix; the scan has both.
					MATRIX end_matrix;
					parseMatrix(end_matrix);
					morphPaintMatrix(matrix);
					morphPaintMatrix(end_matrix);

					break;
				}
			}
		}

		return fill_styles;
	}

	LineStyle* SWF::parseMorphLineStyles(u16 line_style_count)
	{
		SWFTag line_data;

		LineStyle* line_styles = new LineStyle[line_style_count]();

		for (u16 i = 0; i < line_style_count; ++i)
		{
			// Morph END stroke colour. Every colour_data append inside a morph
			// shape must have a paired morph_end_color_data append: the runtime
			// morph lerp walks colour_data[morph_color_start + c] against
			// morph_end_color_data[c] (tag.c:6962-6971 / :3193-3202), so a line
			// style that appended to colour_data ONLY froze the stroke at its
			// start colour and shifted every later paired colour. This is the
			// colour-table twin of the start/end VERTEX lockstep enforced in
			// interpretShape. Defaults mirror the start colour, which is what a
			// non-solid / unparseable end fill degrades to.
			u8 end_r = 0;
			u8 end_g = 0;
			u8 end_b = 0;
			u8 end_a = 255;
			bool have_end_color = false;

			// StartWidth (UI16)
			line_data.clearFields();
			line_data.setFieldCount(1);

			line_data.configureNextField(SWF_FIELD_UI16, 16);

			line_data.parseFields(cur_pos);

			line_styles[i].width = (u16) line_data.fields[0].value;

			// EndWidth (UI16)
			line_data.clearFields();
			line_data.setFieldCount(1);
			line_data.configureNextField(SWF_FIELD_UI16, 16);
			line_data.parseFields(cur_pos);
			line_styles[i].end_width = (u16) line_data.fields[0].value;

			if (shape_is_morph2)
			{
				// MorphLineStyle2: caps, joins, flags
				// StartCapStyle(UB2), JoinStyle(UB2), HasFillFlag(UB1),
				// NoHScaleFlag(UB1), NoVScaleFlag(UB1), PixelHintingFlag(UB1)
				line_data.clearFields();
				line_data.setFieldCount(1);
				line_data.configureNextField(SWF_FIELD_UI8, 8);
				line_data.parseFields(cur_pos);

				u8 flags1 = (u8) line_data.fields[0].value;
				u8 join_style = (flags1 >> 4) & 0x03;
				bool has_fill = (flags1 >> 3) & 0x01;

				line_styles[i].start_cap = (flags1 >> 6) & 0x03;
				line_styles[i].line_join = join_style;
				line_styles[i].scale_flags = (u8) ((flags1 & 0x01)          // pixelHinting
				                                 | (((flags1 >> 2) & 1) << 1)  // noHScale
				                                 | (((flags1 >> 1) & 1) << 2)); // noVScale

				// Reserved(UB5), NoClose(UB1), EndCapStyle(UB2)
				line_data.clearFields();
				line_data.setFieldCount(1);
				line_data.configureNextField(SWF_FIELD_UI8, 8);
				line_data.parseFields(cur_pos);

				line_styles[i].end_cap = ((u8) line_data.fields[0].value) & 0x03;

				// MiterLimitFactor: FIXED8 (only if JoinStyle == 2)
				if (join_style == 2)
				{
					line_data.clearFields();
					line_data.setFieldCount(1);
					line_data.configureNextField(SWF_FIELD_UI16, 16);
					line_data.parseFields(cur_pos);
					line_styles[i].miter_limit = ((double) (u16) line_data.fields[0].value) / 256.0;
				}

				if (has_fill)
				{
					// MORPHFILLSTYLE: one type for both ends.
					FillStyle* fill = parseMorphFillStyles(1);

					line_styles[i].morph_paint = fill->morph_paint;
					if (fill->type == FILL_SOLID)
					{
						// parseMorphFillStyles has written the pair of colours.
						line_styles[i].r = fill->r;
						line_styles[i].g = fill->g;
						line_styles[i].b = fill->b;
						line_styles[i].a = fill->a;
						line_styles[i].index = fill->index;
						delete[] fill;
						continue;
					}
					if (fill->type == FILL_GRAD_LINEAR || fill->type == FILL_GRAD_RADIAL || fill->type == FILL_GRAD_FOCAL)
					{
						line_styles[i].fill_type = fill->type;
						line_styles[i].fill_spread_mode = fill->gradient.spread_mode;
						line_styles[i].fill_interp = fill->gradient.interpolation_mode;
						line_styles[i].fill_index = fill->index;
					}
					else lineBitmap(line_styles[i], *fill);
					line_styles[i].a = 255;
					delete[] fill;
				}
				else
				{
					// StartColor (RGBA)
					RGBA.parseFields(cur_pos);
					line_styles[i].r = (u8) RGBA.fields[0].value;
					line_styles[i].g = (u8) RGBA.fields[1].value;
					line_styles[i].b = (u8) RGBA.fields[2].value;
					line_styles[i].a = (u8) RGBA.fields[3].value;

					// EndColor (RGBA)
					RGBA.parseFields(cur_pos);
					end_r = (u8) RGBA.fields[0].value;
					end_g = (u8) RGBA.fields[1].value;
					end_b = (u8) RGBA.fields[2].value;
					end_a = (u8) RGBA.fields[3].value;
					have_end_color = true;
				}
			}
			else
			{
				// MorphLineStyle1: StartColor (RGBA)
				RGBA.parseFields(cur_pos);
				line_styles[i].r = (u8) RGBA.fields[0].value;
				line_styles[i].g = (u8) RGBA.fields[1].value;
				line_styles[i].b = (u8) RGBA.fields[2].value;
				line_styles[i].a = (u8) RGBA.fields[3].value;

				// EndColor (RGBA)
				RGBA.parseFields(cur_pos);
				end_r = (u8) RGBA.fields[0].value;
				end_g = (u8) RGBA.fields[1].value;
				end_b = (u8) RGBA.fields[2].value;
				end_a = (u8) RGBA.fields[3].value;
				have_end_color = true;
			}

			if (!have_end_color)
			{
				end_r = line_styles[i].r;
				end_g = line_styles[i].g;
				end_b = line_styles[i].b;
				end_a = line_styles[i].a;
			}

			if (have_end_color)
			{
				line_styles[i].morph_paint = morph_paint_data.size();
				morph_paint_data.push_back(FILL_SOLID);
				morph_paint_data.push_back(morphPaintColor(line_styles[i].r, line_styles[i].g, line_styles[i].b, line_styles[i].a));
				morph_paint_data.push_back(morphPaintColor(end_r, end_g, end_b, end_a));
			}

			line_styles[i].index = current_color;

			color_data << "\t" << "{ "
					   << to_string(line_styles[i].r) << "/255.0f, "
					   << to_string(line_styles[i].g) << "/255.0f, "
					   << to_string(line_styles[i].b) << "/255.0f, "
					   << to_string(line_styles[i].a) << "/255.0f }," << endl;

			current_color += 1;

			morph_end_color_data << "\t" << "{ "
					   << to_string(end_r) << "/255.0f, "
					   << to_string(end_g) << "/255.0f, "
					   << to_string(end_b) << "/255.0f, "
					   << to_string(end_a) << "/255.0f }," << endl;

			current_morph_end_color += 1;
		}

		return line_styles;
	}

	// -----------------------------------------------------------------------
	// Morph shape edge pairing (see interpretShape's morph pre-pass)
	// -----------------------------------------------------------------------
	// A DefineMorphShape carries two edge streams (StartEdges, EndEdges) whose
	// EDGE records correspond one-to-one, and our runtime lerps the start
	// shape's flattened vertices against the end shape's positions BY INDEX
	// (Vertex::morph_index -> morph_end_positions[i]). That only holds if the
	// two streams emit the same number of vertices in the same order, which the
	// historical rule ("one vertex per straight edge, six per curved edge") does
	// NOT guarantee:
	//
	//   * SWF lets a StraightEdgeRecord in one stream pair with a
	//     CurvedEdgeRecord in the other. Flash promotes the straight edge to a
	//     degenerate quadratic whose control point is the segment midpoint
	//     (~/CC/ruffle core/src/display_object/morph_shape.rs `lerp_edges`);
	//     since that degenerate quadratic evaluates to plain linear
	//     interpolation, subdividing the straight edge into the same N chords
	//     as its curved partner reproduces Flash exactly. One vertex against
	//     six does not — it desynchronises every vertex after it.
	//   * StyleChangeRecords need not appear in matching pairs. Ruffle walks
	//     whichever side has one and leaves the other side's pen where it is.
	//
	// So both streams are pre-scanned before either is parsed, the records are
	// paired the way Ruffle pairs them, and each parser is handed a per-record
	// vertex count. A shared count is also what makes adaptive subdivision
	// possible here: a curve pair takes max(N(dev_start), N(dev_end)) chords, so
	// the two sides subdivide identically and stay index-paired. (Session 13
	// shipped adaptive subdivision for plain shapes and gated morphs out for
	// exactly this reason — `w2-curve-subdiv-report.md` §2.)
	//
	// Anything unexpected in either stream (StateNewStyles, truncation) discards
	// the plan and restores the historical fixed-6 behaviour.

	struct MorphEdgeRec
	{
		u8 kind;             // 0 = StyleChange, 1 = StraightEdge, 2 = CurvedEdge
		bool emits_vertex;   // StyleChange: this record pushes a vertex
		bool emits_path;     // StyleChange: this record pushes a {5} path MoveTo
		bool implicit_start; // edge: the parser auto-creates a Path (+1 vertex) first
		float dev;           // CurvedEdge: chord deviation from its chord, twips
	};

	// Walk one morph edge stream, recording its record sequence. `end_stream`
	// selects the EndEdges grammar (its own NumFillBits/NumLineBits header, and
	// StyleChangeRecords whose only meaningful bit is StateMoveTo) instead of the
	// StartEdges one. Returns false if the stream is not a plain morph SHAPE.
	static bool scanMorphEdgeStream(SWFTag& t, char* pos, char* limit,
	                                bool end_stream, u8 fill_bits, u8 line_bits,
	                                std::vector<MorphEdgeRec>& out)
	{
		u32 bits_left = 8;

		if (end_stream)
		{
			if (pos == nullptr || pos + 1 > limit)
			{
				return false;
			}

			t.clearFields();
			t.setFieldCount(2);
			t.configureNextField(SWF_FIELD_UB, 4);
			t.configureNextField(SWF_FIELD_UB, 4);
			t.parseFields(pos);

			fill_bits = (u8) t.fields[0].value;
			line_bits = (u8) t.fields[1].value;
		}

		u32 last_fill_0 = 0, last_fill_1 = 0, last_line = 0;
		bool has_path = false;
		size_t guard = 0;

		while (true)
		{
			if (++guard > 1000000 || pos >= limit)
			{
				return false;
			}

			t.clearFields();
			t.setFieldCount(2);
			t.configureNextField(SWF_FIELD_UB, 1);
			t.configureNextField(SWF_FIELD_UB, 5);
			t.parseFieldsContinue(pos, bits_left);

			bool is_edge = ((u8) t.fields[0].value) != 0;
			u8 state_flags = (u8) t.fields[1].value;

			if (is_edge)
			{
				MorphEdgeRec r;
				r.emits_vertex = false;
				r.emits_path = false;
				r.implicit_start = !has_path;
				r.dev = 0.0f;
				has_path = true;

				bool is_straight = (state_flags & 0b10000) != 0;
				u8 num_bits = state_flags & 0xF;

				if (is_straight)
				{
					t.clearFields();
					t.setFieldCount(1);
					t.configureNextField(SWF_FIELD_UB, 1);
					t.parseFieldsContinue(pos, bits_left);

					bool is_general_line = (t.fields[0].value & 1) != 0;

					t.clearFields();
					t.setFieldCount(2);
					if (is_general_line)
					{
						t.configureNextField(SWF_FIELD_SB, num_bits + 2);
						t.configureNextField(SWF_FIELD_SB, num_bits + 2);
					}
					else
					{
						t.configureNextField(SWF_FIELD_UB, 1);
						t.configureNextField(SWF_FIELD_SB, num_bits + 2);
					}
					t.parseFieldsContinue(pos, bits_left);

					r.kind = 1;
				}

				else
				{
					t.clearFields();
					t.setFieldCount(4);
					t.configureNextField(SWF_FIELD_SB, num_bits + 2);
					t.configureNextField(SWF_FIELD_SB, num_bits + 2);
					t.configureNextField(SWF_FIELD_SB, num_bits + 2);
					t.configureNextField(SWF_FIELD_SB, num_bits + 2);
					t.parseFieldsContinue(pos, bits_left);

					// dev = |control - (current + anchor)/2| / 2, which in terms of
					// the record's deltas is |control_delta - anchor_delta| / 4. The
					// parser's y negation does not change the magnitude.
					float ddx = (float) ((s16) t.fields[0].value) - (float) ((s16) t.fields[2].value);
					float ddy = (float) ((s16) t.fields[1].value) - (float) ((s16) t.fields[3].value);
					r.dev = 0.25f * sqrtf(ddx*ddx + ddy*ddy);

					r.kind = 2;
				}

				out.push_back(r);

				continue;
			}

			if (state_flags == 0)
			{
				// EndShapeRecord
				break;
			}

			if ((state_flags & 0b10000) != 0)
			{
				// StateNewStyles cannot appear in a morph SHAPE; the stream is not
				// what we think it is.
				return false;
			}

			bool state_line_style = (state_flags & 0b01000) != 0;
			bool state_fill_style_1 = (state_flags & 0b00100) != 0;
			bool state_fill_style_0 = (state_flags & 0b00010) != 0;
			bool state_move_to = (state_flags & 0b00001) != 0;

			MorphEdgeRec r;
			r.kind = 0;
			r.implicit_start = false;
			r.dev = 0.0f;
			r.emits_path = false;

			if (end_stream)
			{
				// The EndEdges parser reads a StyleChangeRecord's MoveTo and nothing
				// else (NumFillBits/NumLineBits are 0 there); mirror it exactly so
				// the scan stays bit-aligned with the real parse.
				if (state_move_to)
				{
					t.clearFields();
					t.setFieldCount(3);
					t.configureNextField(SWF_FIELD_UB, 5, true);
					t.configureNextField(SWF_FIELD_SB, 0);
					t.configureNextField(SWF_FIELD_SB, 0);
					t.parseFieldsContinue(pos, bits_left);
				}

				r.emits_vertex = state_move_to;

				// The end stream's raw path buffer gets a {5} MoveTo for exactly
				// the records that move its pen.
				r.emits_path = state_move_to;
			}

			else
			{
				t.clearFields();
				t.setFieldCount(3*state_move_to + state_fill_style_0 + state_fill_style_1 + state_line_style);

				if (state_move_to)
				{
					t.configureNextField(SWF_FIELD_UB, 5, true);
					t.configureNextField(SWF_FIELD_SB, 0);
					t.configureNextField(SWF_FIELD_SB, 0);
				}
				if (state_fill_style_0) t.configureNextFieldExactBits(SWF_FIELD_UB, fill_bits);
				if (state_fill_style_1) t.configureNextFieldExactBits(SWF_FIELD_UB, fill_bits);
				if (state_line_style)   t.configureNextFieldExactBits(SWF_FIELD_UB, line_bits);

				t.parseFieldsContinue(pos, bits_left);

				size_t f = state_move_to ? 3 : 0;
				u32 fill_0 = last_fill_0, fill_1 = last_fill_1, line = last_line;
				if (state_fill_style_0) fill_0 = (u32) t.fields[f++].value;
				if (state_fill_style_1) fill_1 = (u32) t.fields[f++].value;
				if (state_line_style)   line   = (u32) t.fields[f++].value;

				// Mirrors the start parser's new-Path condition exactly.
				r.emits_vertex = state_move_to || (fill_0 != last_fill_0)
				              || (fill_1 != last_fill_1) || (line != last_line);

				// The raw path stream is emitted under a STRICTER condition than
				// the vertex (`swf.cpp` start parser: a pure line-style change
				// starts a Path but writes no path command), so the two pairings
				// need separate predicates. StateNewStyles cannot reach here.
				r.emits_path = r.emits_vertex
				            && (state_move_to || (fill_0 != last_fill_0) || (fill_1 != last_fill_1));

				last_fill_0 = fill_0;
				last_fill_1 = fill_1;
				last_line = line;
			}

			if (r.emits_vertex)
			{
				has_path = true;
			}

			out.push_back(r);
		}

		return true;
	}

	// Chord count for a quadratic of chord deviation `dev`, tolerance 1 twip,
	// clamped to [6, 64] — the same rule the plain-shape arm uses.
	static u32 morphChordCount(float dev)
	{
		if (dev <= 1.0f)
		{
			return 6;
		}

		float n = ceilf(sqrtf(dev));
		if (n > 64.0f)
		{
			n = 64.0f;
		}
		if (n < 6.0f)
		{
			n = 6.0f;
		}

		return (u32) n;
	}

	// Levien-scheduled twin of SWF::addCurvedEdge. Non-morph only, so no
	// morph_index bookkeeping. Truncation to integer twips is kept verbatim
	// (see the note in addCurvedEdge).
	static void addCurvedEdgeLevien(Path* path, Vertex current, Vertex control,
	                                Vertex anchor, const LevienParams& lp)
	{
		u32 n = (lp.count < 1) ? 1 : lp.count;

		for (u32 i = 1; i <= n; ++i)
		{
			float t = (i < lp.count) ? levienT(lp, i) : 1.0f;
			float u = 1.0f - t;

			Vertex v;
			float fx = u*u*current.x + 2*u*t*control.x + t*t*anchor.x;
			float fy = u*u*current.y + 2*u*t*control.y + t*t*anchor.y;
			v.x = (s32) fx;
			v.y = (s32) fy;
			v.fx_frac = vertexFrac(fx, v.x);
			v.fy_frac = vertexFrac(fy, v.y);

			path->verts.push_back(v);
		}
	}

	// Stroke geometry is built from each vertex's unquantized position and
	// emitted unrounded: Ruffle strokes an f32 path with lyon, so both the
	// flattened curve points and the offset corners carry sub-twip precision.
	// Truncating them to integer twips (up to 0.05 px of drift) moved whole
	// staircase steps of every 1 px curved stroke under quality = "low".
	struct Vertex2d
	{
		double x;
		double y;
	};

	static inline double strokeX(const Vertex& v) { return v.x + v.fx_frac / VERTEX_FRAC_SCALE; }
	static inline double strokeY(const Vertex& v) { return v.y + v.fy_frac / VERTEX_FRAC_SCALE; }

	// Round join/cap arc segment count, lyon_tessellation 1.0 stroke.rs
	// `num_arc_subdivisions`: the arc is bisected round(log2(ceil(angle/step)))
	// times, step = 2*acos(1 - tol/r). Ruffle strokes with
	// StrokeOptions::DEFAULT_TOLERANCE (0.1 px) at scale 1, i.e. 2 twips here.
	static int strokeArcSegments(double radius, double angle)
	{
		const double tolerance = std::min(2.0, radius);
		if (radius <= 0.0)
		{
			return 1;
		}
		double step = 2.0*acos((radius - tolerance)/radius);
		if (!(step > 0.0))
		{
			return 1;
		}
		double segments = ceil(fabs(angle)/step);
		if (!(segments >= 1.0))
		{
			return 1;
		}
		int subdivisions = (int) std::lround(log2(segments));
		if (subdivisions > 16)
		{
			subdivisions = 16;
		}
		return 1 << subdivisions;
	}

	static inline Vertex strokeVertex(double x, double y, s32 morph_index)
	{
		Vertex v;
		v.x = (s32) std::round(x);
		v.y = (s32) std::round(y);
		v.morph_index = morph_index;
		v.fx_frac = vertexFrac(x, v.x);
		v.fy_frac = vertexFrac(y, v.y);
		return v;
	}

	void SWF::interpretShape(Context& context, SWFTag& shape_tag)
	{
		bool is_font = (shape_tag.code == SWF_TAG_DEFINE_FONT || shape_tag.code == SWF_TAG_DEFINE_FONT_2 || shape_tag.code == SWF_TAG_DEFINE_FONT_3);
		bool is_morph = (shape_tag.code == SWF_TAG_DEFINE_MORPH_SHAPE || shape_tag.code == SWF_TAG_DEFINE_MORPH_SHAPE_2);
		bool is_morph2 = (shape_tag.code == SWF_TAG_DEFINE_MORPH_SHAPE_2);
		shape_has_alpha = (shape_tag.code == SWF_TAG_DEFINE_SHAPE_3 || shape_tag.code == SWF_TAG_DEFINE_SHAPE_4 || is_morph);
		shape_is_v4 = (shape_tag.code == SWF_TAG_DEFINE_SHAPE_4);
		shape_is_morph2 = is_morph2;
		shape_uses_nonzero_winding = false;

		switch (shape_tag.code)
		{
			case SWF_TAG_DEFINE_SHAPE:
			case SWF_TAG_DEFINE_SHAPE_2:
			case SWF_TAG_DEFINE_SHAPE_3:
			case SWF_TAG_DEFINE_SHAPE_4:
			case SWF_TAG_DEFINE_MORPH_SHAPE:
			case SWF_TAG_DEFINE_MORPH_SHAPE_2:
			case SWF_TAG_DEFINE_FONT:
			case SWF_TAG_DEFINE_FONT_2:
			case SWF_TAG_DEFINE_FONT_3:
			{
				u16 shape_id;
				u16 fill_style_count;
				std::vector<FillStyle*> all_fill_styles;
				std::vector<u16> all_fill_style_counts;
				u16 line_style_count;
				std::vector<LineStyle*> all_line_styles;
				std::vector<u16> all_line_style_counts;
				size_t morph_color_start_saved = current_color;
				size_t morph_end_color_before = current_morph_end_color;
				s32 shape_bounds_xmin = 0, shape_bounds_xmax = 0;
				s32 shape_bounds_ymin = 0, shape_bounds_ymax = 0;
				s32 morph_end_bounds_xmin = 0, morph_end_bounds_xmax = 0;
				s32 morph_end_bounds_ymin = 0, morph_end_bounds_ymax = 0;
				
				// Save position at start of tag body for morph EndEdges skip
				char* morph_tag_start = cur_pos;
				char* morph_end_edges_ptr = nullptr;

				if (!is_font)
				{
					shape_tag.clearFields();
					shape_tag.setFieldCount(6);

					shape_tag.configureNextField(SWF_FIELD_UI16, 16);
					shape_tag.configureNextField(SWF_FIELD_UB, 5, true);
					shape_tag.configureNextField(SWF_FIELD_SB, 0);
					shape_tag.configureNextField(SWF_FIELD_SB, 0);
					shape_tag.configureNextField(SWF_FIELD_SB, 0);
					shape_tag.configureNextField(SWF_FIELD_SB, 0);

					shape_tag.parseFields(cur_pos);

					shape_id = (u16) shape_tag.fields[0].value;
					shape_bounds_xmin = (s32) shape_tag.fields[2].value;
					shape_bounds_xmax = (s32) shape_tag.fields[3].value;
					shape_bounds_ymin = (s32) shape_tag.fields[4].value;
					shape_bounds_ymax = (s32) shape_tag.fields[5].value;

					// Track this char_id as a shape (SHAPE or MORPH_SHAPE) so
					// placements can tell shapes from other characters.
					context.shape_char_ids.insert(shape_id);

					// Register shape/morph/font char_id for place-before-define tracking.
					defined_chars.insert(shape_id);

					if (shape_is_v4)
					{
						// DefineShape4 has an additional EdgeBounds RECT after ShapeBounds
						shape_tag.clearFields();
						shape_tag.setFieldCount(5);

						shape_tag.configureNextField(SWF_FIELD_UB, 5, true);
						shape_tag.configureNextField(SWF_FIELD_SB, 0);
						shape_tag.configureNextField(SWF_FIELD_SB, 0);
						shape_tag.configureNextField(SWF_FIELD_SB, 0);
						shape_tag.configureNextField(SWF_FIELD_SB, 0);

						shape_tag.parseFields(cur_pos);

						// EdgeBounds parsed and ignored (used for player optimization only)

						// Flags byte: Reserved(UB5) + UsesFillWindingRule(UB1) + UsesNonScalingStrokes(UB1) + UsesScalingStrokes(UB1)
						shape_tag.clearFields();
						shape_tag.setFieldCount(1);

						shape_tag.configureNextField(SWF_FIELD_UI8, 8);

						shape_tag.parseFields(cur_pos);

						// Extract UsesFillWindingRule flag (bit 2)
						int uses_fill_winding_rule = ((int)shape_tag.fields[0].value >> 2) & 1;
						if (uses_fill_winding_rule)
						{
							shape_uses_nonzero_winding = true;
							context.tag_main << "\t" << "ng_record_char_winding(" << charId(shape_id) << ");" << endl;
						}
					}

					if (is_morph)
					{
						// DefineMorphShape: parse EndBounds RECT
						shape_tag.clearFields();
						shape_tag.setFieldCount(5);

						shape_tag.configureNextField(SWF_FIELD_UB, 5, true);
						shape_tag.configureNextField(SWF_FIELD_SB, 0);
						shape_tag.configureNextField(SWF_FIELD_SB, 0);
						shape_tag.configureNextField(SWF_FIELD_SB, 0);
						shape_tag.configureNextField(SWF_FIELD_SB, 0);

						shape_tag.parseFields(cur_pos);

						// Extract end bounds for morph interpolation
						morph_end_bounds_xmin = (s32) shape_tag.fields[1].value;
						morph_end_bounds_xmax = (s32) shape_tag.fields[2].value;
						morph_end_bounds_ymin = (s32) shape_tag.fields[3].value;
						morph_end_bounds_ymax = (s32) shape_tag.fields[4].value;

						if (is_morph2)
						{
							// DefineMorphShape2 extra fields (before Offset per SWF spec):
							// StartEdgeBounds RECT (parse and ignore)
							shape_tag.clearFields();
							shape_tag.setFieldCount(5);
							shape_tag.configureNextField(SWF_FIELD_UB, 5, true);
							shape_tag.configureNextField(SWF_FIELD_SB, 0);
							shape_tag.configureNextField(SWF_FIELD_SB, 0);
							shape_tag.configureNextField(SWF_FIELD_SB, 0);
							shape_tag.configureNextField(SWF_FIELD_SB, 0);
							shape_tag.parseFields(cur_pos);

							// EndEdgeBounds RECT (parse and ignore)
							shape_tag.clearFields();
							shape_tag.setFieldCount(5);
							shape_tag.configureNextField(SWF_FIELD_UB, 5, true);
							shape_tag.configureNextField(SWF_FIELD_SB, 0);
							shape_tag.configureNextField(SWF_FIELD_SB, 0);
							shape_tag.configureNextField(SWF_FIELD_SB, 0);
							shape_tag.configureNextField(SWF_FIELD_SB, 0);
							shape_tag.parseFields(cur_pos);

							// Flags byte: Reserved(UB6) + UsesNonScalingStrokes(UB1) + UsesScalingStrokes(UB1)
							shape_tag.clearFields();
							shape_tag.setFieldCount(1);
							shape_tag.configureNextField(SWF_FIELD_UI8, 8);
							shape_tag.parseFields(cur_pos);
							// Flags parsed and ignored
						}

						// Offset (UI32) - distance from end of Offset to EndEdges
						shape_tag.clearFields();
						shape_tag.setFieldCount(1);

						shape_tag.configureNextField(SWF_FIELD_UI32, 32);

						shape_tag.parseFields(cur_pos);

						// Offset is the byte distance from the end of this field to
						// EndEdges. The tag walk still skips EndEdges using the tag
						// length; this pointer is what lets the edge-pairing pre-pass
						// read the END stream before the START stream is parsed.
						{
							u32 end_edges_offset = (u32) shape_tag.fields[0].value;

							if (end_edges_offset != 0)
							{
								morph_end_edges_ptr = cur_pos + end_edges_offset;
							}
						}
					}

					// FILLSTYLEARRAY
					shape_tag.clearFields();
					shape_tag.setFieldCount(1);

					shape_tag.configureNextField(SWF_FIELD_UI8, 8);

					shape_tag.parseFields(cur_pos);

					fill_style_count = (u8) shape_tag.fields[0].value;

					if (fill_style_count == 0xFF)
					{
						shape_tag.clearFields();

						shape_tag.configureNextField(SWF_FIELD_UI16, 16);

						shape_tag.parseFields(cur_pos);

						fill_style_count = (u16) shape_tag.fields[0].value;
					}

					if (is_morph)
					{
						all_fill_styles.push_back(parseMorphFillStyles(fill_style_count));
					}
					else
					{
						all_fill_styles.push_back(parseFillStyles(fill_style_count));
					}
					all_fill_style_counts.push_back(fill_style_count);

					// LINESTYLEARRAY
					shape_tag.clearFields();
					shape_tag.setFieldCount(1);

					shape_tag.configureNextField(SWF_FIELD_UI8, 8);

					shape_tag.parseFields(cur_pos);

					line_style_count = (u8) shape_tag.fields[0].value;
					
					if (line_style_count == 0xFF)
					{
						shape_tag.clearFields();
						
						shape_tag.configureNextField(SWF_FIELD_UI16, 16);
						
						shape_tag.parseFields(cur_pos);
						
						line_style_count = (u16) shape_tag.fields[0].value;
					}
					
					if (is_morph)
					{
						all_line_styles.push_back(parseMorphLineStyles(line_style_count));
						all_line_style_counts.push_back(line_style_count);
					}
					else
					{
						all_line_styles.push_back(parseLineStyles(line_style_count));
						all_line_style_counts.push_back(line_style_count);
					}
				}

				else
				{
					fill_style_count = 1;
					line_style_count = 0;
					
					FillStyle* fill_style = new FillStyle[fill_style_count];

					all_fill_styles.push_back(fill_style);
					all_fill_style_counts.push_back(fill_style_count);

					fill_style->r = 0xFF;
					fill_style->g = 0xFF;
					fill_style->b = 0xFF;
					
					fill_style->type = 0x00;
					fill_style->index = current_color;
					
					color_data << "\t" << "{ "
							   << to_string(fill_style->r) << "/255.0f, "
							   << to_string(fill_style->g) << "/255.0f, "
							   << to_string(fill_style->b) << "/255.0f, "
							   << "255/255.0f }," << endl;
					
					current_color += 1;
				}
				
				shape_tag.clearFields();
				shape_tag.setFieldCount(2);
				
				shape_tag.configureNextField(SWF_FIELD_UB, 4);
				shape_tag.configureNextField(SWF_FIELD_UB, 4);
				
				shape_tag.parseFields(cur_pos);
				
				u8 fill_bits = (u8) shape_tag.fields[0].value;
				u8 line_bits = (u8) shape_tag.fields[1].value;
				
				u32 current_fill_style_list = 0;
				u32 current_line_style_list = 0;

				u32 last_fill_style_0 = 0;
				u32 last_fill_style_1 = 0;

				u32 last_line_style = 0;

				std::vector<Path> paths;
				paths.reserve(512);

				Path* current_path = nullptr;

				s32 last_x = 0;
				s32 last_y = FRAME_HEIGHT;

				u32 cur_byte_bits_left = 8;

				// Path data recording: capture raw edge commands for vector-path hit testing.
				// Format: float path_data[][3] = {cmd, param1, param2}
				// Commands:
				//   {1, fill0_idx, fill1_idx}  — StyleChange (fill styles)
				//   {1.5, line_idx, line_width} — StyleChange (line style, width in local twips)
				//   {2, x, y}                   — LineTo
				//   {3, ctrl_x, ctrl_y}         — CurveTo control (followed by anchor)
				//   {4, anchor_x, anchor_y}     — CurveTo anchor
				//   {5, x, y}                   — MoveTo
				//   {0, 0, 0}                   — End of paths for this character
				bool path_recording = !is_font;
				size_t path_start = current_path_entry;

				// For morph shapes, buffer path commands for deferred interleaved emission
				std::vector<std::array<float, 3>> morph_start_buf;
				std::vector<float> morph_end_widths_buf;
				std::vector<std::array<float, 3>> morph_end_geo_buf;

				bool glyph_path_begun = false;

				auto emitPath = [&](float cmd, float a, float b) {
					if (is_font && glyph_low_tol < 0.0f && cmd >= 2.0f)
					{
						// An outline that starts at the origin may leave its MoveTo out. The
						// scan converter (render_webgpu.c lqs_path) wants one first.
						if (!glyph_path_begun && cmd != 5.0f)
						{
							glyph_path_data << "\t{5.0f, 0.0f, 0.0f},\n";
							current_glyph_path++;
						}
						glyph_path_begun = true;
						glyph_path_data << "\t{" << std::fixed << std::setprecision(1)
						                << cmd << "f, " << a << "f, " << b << "f},\n";
						current_glyph_path++;
					}
					if (!path_recording) return;
					if (is_morph) {
						morph_start_buf.push_back({cmd, a, b});
					} else {
						path_data << "\t{" << std::fixed << std::setprecision(1)
						          << cmd << "f, " << a << "f, " << b << "f},\n";
						current_path_entry++;
					}
				};

				// ------------------------------------------------------------------
				// Morph edge-pairing pre-pass
				// ------------------------------------------------------------------
				// Scan both edge streams and pair their records the way Ruffle does
				// (see scanMorphEdgeStream above). Produces:
				//   morph_start_edge_verts[i]  vertices the START parser emits for its
				//                              i-th EDGE record
				//   morph_end_rec_verts[j]     vertices the END parser emits for its
				//                              j-th record
				//   morph_end_rec_presynth[j]  vertices the END parser must first
				//                              synthesise at its current pen, standing
				//                              in for a start-only StyleChangeRecord
				//   morph_end_tail_synth       the same, after the end stream is done
				// Every entry is 1 (the historical count) unless the pairing needs
				// otherwise, so a well-behaved morph is bit-identical to before.
				std::vector<u32> morph_start_edge_verts;
				std::vector<u32> morph_end_rec_verts;
				std::vector<u32> morph_end_rec_presynth;
				u32 morph_end_tail_synth = 0;
				bool morph_plan_ok = false;

				// ------------------------------------------------------------------
				// Morph PATH-COMMAND pairing (the second index-paired stream)
				// ------------------------------------------------------------------
				// A morph carries a second stream besides the flattened vertices: the
				// raw path-command list used by vector hit testing. `emitPath` buffers
				// the start shape's commands and the end shape's go into
				// `morph_end_geo_buf`; the emitter below walks the start buffer and
				// attaches ONE end entry (`cmd 9`) to each geometric command
				// ({5} MoveTo, {2} LineTo, {3} control, {4} anchor).
				//
				// That pairing desynchronises for exactly the same two reasons the
				// vertex stream did: a start LineTo is 1 entry while its paired end
				// CurveTo is 2, and StyleChangeRecords need not pair. The plan below
				// records, alongside the vertex plan:
				//   morph_start_edge_as_curve[i]   start straight edge i must be
				//                                  written as {3,midpoint}+{4,anchor}
				//                                  because its end partner is a curve
				//   morph_end_rec_as_curve[j]      the mirror: end straight edge j is
				//                                  written as a degenerate curve pair
				//   morph_end_rec_path_presynth[j] end-buffer entries to synthesise at
				//                                  the end pen before record j, standing
				//                                  in for unpaired start commands
				//   morph_end_rec_path_emit[j]     end MoveTo j writes its own {5}
				//   morph_end_path_tail_synth      the same, after the end stream ends
				// A degenerate quadratic (control = midpoint) is exactly the straight
				// segment, and it is also how Ruffle promotes a straight edge paired
				// with a curved one (`morph_shape.rs` lerp_edges), so the promotion is
				// geometry-preserving at both ratio 0 and ratio 1.
				std::vector<u8> morph_start_edge_as_curve;
				std::vector<u8> morph_end_rec_as_curve;
				std::vector<u32> morph_end_rec_path_presynth;
				std::vector<u8> morph_end_rec_path_emit;
				u32 morph_end_path_tail_synth = 0;

				if (is_morph && morph_end_edges_ptr != nullptr)
				{
					char* tag_limit = morph_tag_start + shape_tag.length;
					std::vector<MorphEdgeRec> start_recs;
					std::vector<MorphEdgeRec> end_recs;

					if (morph_end_edges_ptr < tag_limit
					    && scanMorphEdgeStream(shape_tag, cur_pos, tag_limit, false, fill_bits, line_bits, start_recs)
					    && scanMorphEdgeStream(shape_tag, morph_end_edges_ptr, tag_limit, true, 0, 0, end_recs))
					{
						morph_end_rec_verts.assign(end_recs.size(), 0);
						morph_end_rec_presynth.assign(end_recs.size(), 0);
						morph_end_rec_as_curve.assign(end_recs.size(), 0);
						morph_end_rec_path_presynth.assign(end_recs.size(), 0);
						morph_end_rec_path_emit.assign(end_recs.size(), 1);

						size_t i = 0, j = 0;
						u32 pending_synth = 0;
						u32 pending_path_synth = 0;

						while (i < start_recs.size() && j < end_recs.size())
						{
							const MorphEdgeRec& s = start_recs[i];
							const MorphEdgeRec& e = end_recs[j];

							if (s.kind == 0 && e.kind == 0)
							{
								// Paired StyleChangeRecords. The end side emits a vertex
								// only when the start side starts a Path; its MoveTo still
								// moves the end pen either way.
								morph_end_rec_presynth[j] = pending_synth;
								pending_synth = 0;
								morph_end_rec_verts[j] = s.emits_vertex ? 1 : 0;

								// Path stream: the start side writes a {5} under a
								// stricter condition than the vertex, and the end side
								// writes one only when it moves its pen. Reconcile the
								// two so the emitter's sequential pairing stays aligned.
								morph_end_rec_path_presynth[j] = pending_path_synth;
								pending_path_synth = 0;

								if (s.emits_path && !e.emits_path)
								{
									morph_end_rec_path_presynth[j] += 1;
								}

								morph_end_rec_path_emit[j] = (s.emits_path && e.emits_path) ? 1 : 0;

								i += 1;
								j += 1;
							}

							else if (s.kind == 0)
							{
								// Start-only StyleChangeRecord: Ruffle advances the start
								// side alone and leaves the end pen where it is, so the end
								// side stands in with a copy of its pen position.
								if (s.emits_vertex)
								{
									pending_synth += 1;
								}

								if (s.emits_path)
								{
									pending_path_synth += 1;
								}

								i += 1;
							}

							else if (e.kind == 0)
							{
								// End-only StyleChangeRecord: pen update, no vertex.
								morph_end_rec_presynth[j] = pending_synth;
								pending_synth = 0;
								morph_end_rec_verts[j] = 0;

								// ...and no path entry either: there is no start
								// command for it to pair with.
								morph_end_rec_path_presynth[j] = pending_path_synth;
								pending_path_synth = 0;
								morph_end_rec_path_emit[j] = 0;

								j += 1;
							}

							else
							{
								if (s.implicit_start)
								{
									// The start parser auto-creates a Path (one extra
									// vertex) before its first edge record.
									pending_synth += 1;
								}

								u32 n = 1;
								if (s.kind == 2 || e.kind == 2)
								{
									u32 ns = (s.kind == 2) ? morphChordCount(s.dev) : 6;
									u32 ne = (e.kind == 2) ? morphChordCount(e.dev) : 6;
									n = (ns > ne) ? ns : ne;
								}

								morph_start_edge_verts.push_back(n);
								morph_end_rec_presynth[j] = pending_synth;
								pending_synth = 0;
								morph_end_rec_verts[j] = n;

								// Path stream: an edge pair must contribute the same
								// NUMBER of geometric entries on both sides. A straight
								// edge writes 1 ({2}); a curve writes 2 ({3},{4}). When
								// the two kinds disagree, promote the straight one to a
								// degenerate curve pair.
								morph_end_rec_path_presynth[j] = pending_path_synth;
								pending_path_synth = 0;

								morph_start_edge_as_curve.push_back((s.kind == 1 && e.kind == 2) ? 1 : 0);
								morph_end_rec_as_curve[j] = (e.kind == 1 && s.kind == 2) ? 1 : 0;

								i += 1;
								j += 1;
							}
						}

						// Start records with no end counterpart keep their historical
						// single vertex; the end side pads with pen copies so the shape
						// simply holds still there instead of desynchronising.
						while (i < start_recs.size())
						{
							const MorphEdgeRec& s = start_recs[i];

							if (s.kind == 0)
							{
								if (s.emits_vertex) pending_synth += 1;
								if (s.emits_path) pending_path_synth += 1;
							}
							else
							{
								if (s.implicit_start) pending_synth += 1;
								morph_start_edge_verts.push_back(1);
								pending_synth += 1;

								// The start command keeps its own kind here (there is
								// no partner to promote against), so the end buffer
								// needs one stand-in per geometric entry it writes.
								morph_start_edge_as_curve.push_back(0);
								pending_path_synth += (s.kind == 2) ? 2 : 1;
							}

							i += 1;
						}

						morph_end_tail_synth = pending_synth;
						morph_end_path_tail_synth = pending_path_synth;
						morph_plan_ok = true;
					}
				}

				size_t morph_start_edge_ord = 0;

				s32 morph_vertex_counter = 0;

				// Emit a straight edge's vertices. One, normally — but a straight edge
				// paired with a curved edge in a morph's other stream is subdivided
				// into the same number of chords as its partner. A straight edge is a
				// degenerate quadratic (control = midpoint), so equal-parameter
				// subdivision of it is plain linear interpolation and reproduces
				// Flash's straight->curve promotion exactly.
				auto pushStraightEdge = [&](s32 target_x, s32 target_y)
				{
					u32 n = 1;

					if (morph_plan_ok && morph_start_edge_ord < morph_start_edge_verts.size())
					{
						n = morph_start_edge_verts[morph_start_edge_ord];
					}

					s32 from_x = last_x;
					s32 from_y = last_y;

					for (u32 p = 1; p <= n; ++p)
					{
						Vertex v;

						if (p == n)
						{
							v.x = target_x;
							v.y = target_y;
						}

						else
						{
							float ft = (float) p / (float) n;
							v.x = (s32) ((float) from_x + ft * (float) (target_x - from_x));
							v.y = (s32) ((float) from_y + ft * (float) (target_y - from_y));
						}

						if (is_morph) v.morph_index = morph_vertex_counter++;

						current_path->verts.push_back(v);
					}

					// The raw path stream (vector hit testing) is record-level, so
					// subdivision never reaches it — but a straight edge whose morph
					// partner is a CURVE must still be written as a two-entry curve
					// pair, or the emitter's sequential {cmd 9} attachment slides by
					// one entry for the rest of the shape. A quadratic whose control
					// point is the segment midpoint IS the segment, so this is exact.
					bool as_curve = false;

					if (morph_plan_ok && morph_start_edge_ord < morph_start_edge_as_curve.size())
					{
						as_curve = morph_start_edge_as_curve[morph_start_edge_ord] != 0;
					}

					if (as_curve)
					{
						float mid_x = 0.5f * ((float) from_x + (float) target_x);
						float mid_y = 0.5f * ((float) from_y + (float) target_y);

						emitPath(3.0f, mid_x, (float) FRAME_HEIGHT - mid_y);
						emitPath(4.0f, (float) target_x, (float) (FRAME_HEIGHT - target_y));
					}

					else
					{
						emitPath(2.0f, (float) target_x, (float) (FRAME_HEIGHT - target_y));
					}

					last_x = target_x;
					last_y = target_y;
				};

				size_t edge_iterations = 0;
				const size_t max_edge_iterations = 1000000;

				while (true)
				{
					if (++edge_iterations > max_edge_iterations)
					{
						fprintf(stderr, "Warning: shape edge parsing exceeded %zu iterations, skipping rest of shape\n", max_edge_iterations);
						break;
					}

					shape_tag.clearFields();
					shape_tag.setFieldCount(2);

					shape_tag.configureNextField(SWF_FIELD_UB, 1);
					shape_tag.configureNextField(SWF_FIELD_UB, 5);

					shape_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);

					bool is_edge_record = (u8) shape_tag.fields[0].value;
					u8 state_flags = (u8) shape_tag.fields[1].value;

					if (is_edge_record)
					{
						// Ensure a path exists (some shapes emit edges before any StyleChangeRecord)
						if (current_path == nullptr)
						{
							paths.push_back(Path());
							current_path = &paths.back();
							current_path->verts.reserve(512);
							current_path->fill_style_list = current_fill_style_list;
							current_path->line_style_list = current_line_style_list;
							current_path->fill_styles[0] = last_fill_style_0;
							current_path->fill_styles[1] = last_fill_style_1;
							current_path->line_style = last_line_style;
							current_path->self_closed = false;

							Vertex v;
							v.x = last_x;
							v.y = last_y;
							if (is_morph) v.morph_index = morph_vertex_counter++;
							current_path->verts.push_back(v);
						}

						bool is_straight_edge = (state_flags & 0b10000) != 0;
						u8 num_bits = (u8) state_flags & 0xF;
						
						if (is_straight_edge)
						{
							// StraightEdgeRecord
							
							shape_tag.clearFields();
							shape_tag.setFieldCount(1);
							
							shape_tag.configureNextField(SWF_FIELD_UB, 1);
							
							shape_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);
							
							bool is_general_line = (shape_tag.fields[0].value & 1) != 0;
							
							if (is_general_line)
							{
								shape_tag.clearFields();
								shape_tag.setFieldCount(2);
								
								shape_tag.configureNextField(SWF_FIELD_SB, num_bits + 2);
								shape_tag.configureNextField(SWF_FIELD_SB, num_bits + 2);
								
								shape_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);
								
								s32 delta_x = (s32) shape_tag.fields[0].value;
								s32 delta_y = (s32) shape_tag.fields[1].value;

								pushStraightEdge(last_x + (s32) delta_x, last_y - (s32) delta_y);
								morph_start_edge_ord += 1;

								continue;
							}

							shape_tag.clearFields();
							shape_tag.setFieldCount(2);

							shape_tag.configureNextField(SWF_FIELD_UB, 1);
							shape_tag.configureNextField(SWF_FIELD_SB, num_bits + 2);
							
							shape_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);
							
							bool is_vertical_line = (shape_tag.fields[0].value & 1) != 0;
							s32 delta = (s32) shape_tag.fields[1].value;

							s32 edge_x = last_x;
							s32 edge_y = last_y;

							if (is_vertical_line)
							{
								edge_y -= (s32) delta;
							}

							else
							{
								edge_x += (s32) delta;
							}

							pushStraightEdge(edge_x, edge_y);
							morph_start_edge_ord += 1;

							continue;
						}

						// CurvedEdgeRecord
						
						shape_tag.clearFields();
						shape_tag.setFieldCount(4);
						
						shape_tag.configureNextField(SWF_FIELD_SB, num_bits + 2);
						shape_tag.configureNextField(SWF_FIELD_SB, num_bits + 2);
						shape_tag.configureNextField(SWF_FIELD_SB, num_bits + 2);
						shape_tag.configureNextField(SWF_FIELD_SB, num_bits + 2);
						
						shape_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);
						
						s32 control_delta_x = (s32) shape_tag.fields[0].value;
						s32 control_delta_y = (s32) shape_tag.fields[1].value;
						s32 anchor_delta_x = (s32) shape_tag.fields[2].value;
						s32 anchor_delta_y = (s32) shape_tag.fields[3].value;
						
						Vertex current;
						current.x = last_x;
						current.y = last_y;
						
						Vertex control;
						control.x = last_x + control_delta_x;
						control.y = last_y - control_delta_y;
						
						Vertex anchor;
						anchor.x = control.x + anchor_delta_x;
						anchor.y = control.y - anchor_delta_y;
						
						// Adaptive flattening. The maximum deviation of a quadratic Bezier
						// from its chord is |control - (current + anchor)/2| / 2 twips
						// (attained at t = 0.5), and equal-parameter subdivision into N
						// pieces scales it by 1/N^2. Solve for the smallest N that keeps
						// the deviation under the tolerance. Clamped to [6, 64]: 6 was the
						// historical fixed count, so this only ever REFINES a curve, never
						// coarsens one; 64 bounds shape_data growth.
						//
						// Morph shapes take their count from the edge-pairing pre-pass
						// instead: their end-shape edges are flattened by a separate loop
						// below and paired with these start vertices BY INDEX
						// (morph_index), so the two counts must agree. The pre-pass gives
						// both sides max(N(dev_start), N(dev_end)), which keeps the
						// pairing exact while still refining. Without a plan (an
						// unrecognised stream) morphs fall back to the historical 6.
						// Leg-C knob: when set, the plain-shape arm uses the
						// ported lyon/Levien schedule instead of the
						// equal-parameter one, which is what Ruffle does.
						const bool curve_flatten_levien = true;
						LevienParams levien_params = { 0, 0.0f, 0.0f, 0.0f, 0.0f };
						bool levien_active = false;

						u32 num_passes = 6;
						if (is_morph)
						{
							if (morph_plan_ok && morph_start_edge_ord < morph_start_edge_verts.size())
							{
								u32 planned = morph_start_edge_verts[morph_start_edge_ord];
								if (planned > num_passes)
								{
									num_passes = planned;
								}
							}
						}
						else if (curve_flatten_levien)
						{
							levien_params = levienInit((float) current.x, (float) current.y,
							                           (float) control.x, (float) control.y,
							                           (float) anchor.x, (float) anchor.y,
							                           shapeCurveTolTwips(is_font));
							levien_active = true;
							num_passes = (levien_params.count < 1) ? 1 : levien_params.count;
							if (is_font)
							{
								float dev_x = (float) control.x - 0.5f * ((float) current.x + (float) anchor.x);
								float dev_y = (float) control.y - 0.5f * ((float) current.y + (float) anchor.y);
								float dev = 0.5f * sqrtf(dev_x*dev_x + dev_y*dev_y);
								glyph_max_dev = std::max(glyph_max_dev, dev);
								if (glyph_low_tol > 0.0f)
								{
									levien_active = false;
									num_passes = (u32) std::max(1.0f, ceilf(dev / glyph_low_tol - 1e-3f));
								}
							}
						}

						else
						{
							const float curve_flatten_tol_twips = 1.0f;   // 0.05 px at 1:1
							const u32 curve_flatten_floor = 6;            // historical fixed count

							float dev_x = (float) control.x - 0.5f * ((float) current.x + (float) anchor.x);
							float dev_y = (float) control.y - 0.5f * ((float) current.y + (float) anchor.y);
							float dev = 0.5f * sqrtf(dev_x*dev_x + dev_y*dev_y);

							num_passes = curve_flatten_floor;

							if (dev > curve_flatten_tol_twips)
							{
								float n = ceilf(sqrtf(dev / curve_flatten_tol_twips));
								if (n > 64.0f)
								{
									n = 64.0f;
								}
								if (n > (float) num_passes)
								{
									num_passes = (u32) n;
								}
							}
						}

						// Emit CurveTo path command (control + anchor, before subdivision)
						emitPath(3.0f, (float)control.x, (float)(FRAME_HEIGHT - control.y));
						emitPath(4.0f, (float)anchor.x, (float)(FRAME_HEIGHT - anchor.y));

						if (levien_active)
						{
							addCurvedEdgeLevien(current_path, current, control, anchor, levien_params);
						}

						else
						{
							addCurvedEdge(current_path, current, control, anchor, num_passes, is_morph ? &morph_vertex_counter : nullptr);
						}
						morph_start_edge_ord += 1;

						last_x = anchor.x;
						last_y = anchor.y;

						continue;
					}
					
					if (state_flags == 0)
					{
						// EndShapeRecord
						if (paths.size() > 0) paths.back().path_entry_end = current_path_entry;
						emitPath(0.0f, 0.0f, 0.0f);  // End marker for path data
						break;
					}
					
					// StyleChangeRecord
					
					// StateNewStyles is only used by DefineShape2, DefineShape3, and DefineShape4
					bool state_new_styles = (state_flags & 0b10000) != 0;
					// The LineStyle field's BITS are present whenever the flag is
					// set — glyph shapes included (Ruffle read_shape_record reads
					// them unconditionally). Fonts only ignore the VALUE; skipping
					// the bits desyncs every later record of the glyph.
					bool state_line_style_bits = (state_flags & 0b01000) != 0;
					bool state_line_style = !is_font && state_line_style_bits;
					bool state_fill_style_1 = (state_flags & 0b00100) != 0;
					bool state_fill_style_0 = (state_flags & 0b00010) != 0;
					bool state_move_to = (state_flags & 0b00001) != 0;
					
					shape_tag.clearFields();
					shape_tag.setFieldCount(3*state_move_to + state_fill_style_0 + state_fill_style_1 + state_line_style_bits);
					
					if (state_move_to)
					{
						shape_tag.configureNextField(SWF_FIELD_UB, 5, true);
						shape_tag.configureNextField(SWF_FIELD_SB, 0);
						shape_tag.configureNextField(SWF_FIELD_SB, 0);
					}
					
					if (state_fill_style_0)
					{
						shape_tag.configureNextFieldExactBits(SWF_FIELD_UB, fill_bits);
					}
					
					if (state_fill_style_1)
					{
						shape_tag.configureNextFieldExactBits(SWF_FIELD_UB, fill_bits);
					}
					
					if (state_line_style_bits)
					{
						shape_tag.configureNextFieldExactBits(SWF_FIELD_UB, line_bits);
					}
					
					shape_tag.parseFieldsContinue(cur_pos, cur_byte_bits_left);
					
					u8 move_bits;
					u32 move_delta_x;
					u32 move_delta_y;
					
					u32 fill_style_0 = last_fill_style_0;
					u32 fill_style_1 = last_fill_style_1;
					
					u32 line_style = last_line_style;
					
					bool fill_style_0_change = false;
					bool fill_style_1_change = false;
					
					bool line_style_change = false;
					
					size_t current_field = 0;
					
					if (state_move_to)
					{
						move_bits = (u8) shape_tag.fields[current_field++].value;
						move_delta_x = (u32) shape_tag.fields[current_field++].value;
						move_delta_y = (u32) shape_tag.fields[current_field++].value;
						
						last_x = move_delta_x;
						last_y = FRAME_HEIGHT - move_delta_y;
					}
					
					if (state_fill_style_0)
					{
						fill_style_0 = (u32) shape_tag.fields[current_field++].value;
						
						fill_style_0_change = fill_style_0 != last_fill_style_0;
					}
					
					if (state_fill_style_1)
					{
						fill_style_1 = (u32) shape_tag.fields[current_field++].value;
						
						fill_style_1_change = fill_style_1 != last_fill_style_1;
					}
					
					if (state_line_style)
					{
						line_style = (u32) shape_tag.fields[current_field++].value;
						
						line_style_change = line_style != last_line_style;
					}
					
					if (state_new_styles)
					{
						if (cur_byte_bits_left != 8)
						{
							cur_pos += 1;
							cur_byte_bits_left = 8;
						}
						
						// FILLSTYLEARRAY
						shape_tag.clearFields();
						shape_tag.setFieldCount(1);
						
						shape_tag.configureNextField(SWF_FIELD_UI8, 8);
						
						shape_tag.parseFields(cur_pos);
						
						u16 fill_style_count = (u8) shape_tag.fields[0].value;
						
						if (fill_style_count == 0xFF)
						{
							shape_tag.clearFields();
							
							shape_tag.configureNextField(SWF_FIELD_UI16, 16);
							
							shape_tag.parseFields(cur_pos);
							
							fill_style_count = (u16) shape_tag.fields[0].value;
						}
						
						all_fill_styles.push_back(parseFillStyles(fill_style_count));
						all_fill_style_counts.push_back(fill_style_count);

						current_fill_style_list += 1;
						
						// LINESTYLEARRAY
						shape_tag.clearFields();
						shape_tag.setFieldCount(1);
						
						shape_tag.configureNextField(SWF_FIELD_UI8, 8);
						
						shape_tag.parseFields(cur_pos);
						
						u16 line_style_count = (u8) shape_tag.fields[0].value;
						
						if (line_style_count == 0xFF)
						{
							shape_tag.clearFields();
							
							shape_tag.configureNextField(SWF_FIELD_UI16, 16);
							
							shape_tag.parseFields(cur_pos);
							
							line_style_count = (u16) shape_tag.fields[0].value;
						}

						// Sanity cap: a StateNewStyles record with absurd fill/line
						// counts almost always means the bit-stream parser lost
						// alignment (cur_pos pointing into padding or junk). Without
						// this guard, parseLineStyles/parseFillStyles loops the
						// huge count times reading past the SWF body and segfaults.
						// 8192 is well above any realistic per-shape style count.
						const u32 SHAPE_STYLE_COUNT_CAP = 8192;
						if (fill_style_count > SHAPE_STYLE_COUNT_CAP || line_style_count > SHAPE_STYLE_COUNT_CAP)
						{
							fprintf(stderr,
								"Shape %u StateNewStyles: implausible style counts "
								"(fill=%u line=%u), bit-stream parser likely lost "
								"alignment; aborting this shape.\n",
								(unsigned) shape_id,
								(unsigned) fill_style_count, (unsigned) line_style_count);
							throw std::exception();
						}

						all_line_styles.push_back(parseLineStyles(line_style_count));
						all_line_style_counts.push_back(line_style_count);

						current_line_style_list += 1;
						
						shape_tag.clearFields();
						shape_tag.setFieldCount(2);
						
						shape_tag.configureNextField(SWF_FIELD_UB, 4);
						shape_tag.configureNextField(SWF_FIELD_UB, 4);
						
						shape_tag.parseFields(cur_pos);
						
						fill_bits = (u8) shape_tag.fields[0].value;
						line_bits = (u8) shape_tag.fields[1].value;
					}
					
					if (state_new_styles || state_move_to || fill_style_0_change || fill_style_1_change || line_style_change)
					{
						if (paths.size() > 0 && paths.back().verts.size() == 1)
						{
							paths.pop_back();
						}

						if (paths.size() > 0) paths.back().path_entry_end = current_path_entry;

						paths.push_back(Path());
						current_path = &paths.back();

						current_path->verts.reserve(512);
						current_path->fill_style_list = current_fill_style_list;
						current_path->line_style_list = current_line_style_list;
						current_path->fill_styles[0] = fill_style_0;
						current_path->fill_styles[1] = fill_style_1;
						current_path->line_style = line_style;
						current_path->self_closed = false;

						Vertex v;
						v.x = last_x;
						v.y = last_y;
						if (is_morph) v.morph_index = morph_vertex_counter++;

						current_path->verts.push_back(v);

						// Emit path style change + moveto
						if (path_recording && (fill_style_0_change || fill_style_1_change || state_new_styles || state_move_to))
						{
							// s30 w1-drift-smalls: StateNewStyles starts a new
							// LAYER whose fill indices restart at 1. The CPU hit
							// tester (shape_hit_test.c, the only path_data reader)
							// must test and reset its winding here, like Ruffle's
							// shape_hit_test; marker {6, 0, 0}.
							if (state_new_styles && !is_morph) emitPath(6.0f, 0.0f, 0.0f);
							emitPath(1.0f, (float)fill_style_0, (float)fill_style_1);
							// Line style with width
							float line_width = 0.0f;
							float end_line_width = 0.0f;
							if (line_style != 0 && current_line_style_list < all_line_styles.size()) {
								LineStyle* ls = all_line_styles[current_line_style_list];
								if (line_style - 1 < line_style_count) {
									line_width = (float)ls[line_style - 1].width;
									if (is_morph) end_line_width = (float)ls[line_style - 1].end_width;
								}
							}
							emitPath(1.5f, (float)line_style, line_width);
							if (is_morph) morph_end_widths_buf.push_back(end_line_width);
							// MoveTo
							float mx = (float)last_x;
							float my = (float)(FRAME_HEIGHT - last_y);
							emitPath(5.0f, mx, my);
						}
						else if (is_morph && path_recording && line_style_change)
						{
							// The pen stays; only the line style changes.
							const bool known = line_style != 0 && line_style <= line_style_count
							                   && current_line_style_list < all_line_styles.size();
							const LineStyle* ls = known ? &all_line_styles[current_line_style_list][line_style - 1] : nullptr;
							emitPath(1.5f, (float) line_style, ls ? (float) ls->width : 0.0f);
							morph_end_widths_buf.push_back(ls ? (float) ls->end_width : 0.0f);
						}
						else if (is_font && state_move_to)
							emitPath(5.0f, (float) last_x, (float) (FRAME_HEIGHT - last_y));
						current_path->path_entry = current_path_entry;
					}

					last_fill_style_0 = fill_style_0;
					last_fill_style_1 = fill_style_1;

					last_line_style = line_style;
				}
				
				if (cur_byte_bits_left != 8)
				{
					cur_pos += 1;
				}

				// Parse end edges for morph shapes
				std::vector<Vertex> morph_end_positions;
				if (is_morph)
				{
					// End edges header: NumFillBits(4) + NumLineBits(4) = 1 byte, both 0
					shape_tag.clearFields();
					shape_tag.setFieldCount(2);
					shape_tag.configureNextField(SWF_FIELD_UB, 4);
					shape_tag.configureNextField(SWF_FIELD_UB, 4);
					shape_tag.parseFields(cur_pos);

					s32 end_last_x = 0;
					s32 end_last_y = FRAME_HEIGHT;
					u32 end_bits_left = 8;
					size_t end_edge_iterations = 0;
					size_t end_rec_ord = 0;

					// Counterpart of the start shape's pushStraightEdge: the pre-pass
					// decides how many vertices this record contributes so the two
					// streams stay index-paired.
					auto pushEndStraight = [&](s32 target_x, s32 target_y)
					{
						u32 n = 1;

						if (morph_plan_ok && end_rec_ord < morph_end_rec_verts.size())
						{
							n = morph_end_rec_verts[end_rec_ord];
						}

						s32 from_x = end_last_x;
						s32 from_y = end_last_y;

						for (u32 p = 1; p <= n; ++p)
						{
							Vertex ev;

							if (p == n)
							{
								ev.x = target_x;
								ev.y = target_y;
							}

							else
							{
								float ft = (float) p / (float) n;
								ev.x = (s32) ((float) from_x + ft * (float) (target_x - from_x));
								ev.y = (s32) ((float) from_y + ft * (float) (target_y - from_y));
							}

							morph_end_positions.push_back(ev);
						}

						// Mirror of the start side's promotion: an end straight edge
						// paired with a start CURVE writes a degenerate curve pair so
						// the two raw path streams keep the same entry count.
						if (path_recording)
						{
							bool as_curve = false;

							if (morph_plan_ok && end_rec_ord < morph_end_rec_as_curve.size())
							{
								as_curve = morph_end_rec_as_curve[end_rec_ord] != 0;
							}

							if (as_curve)
							{
								float mid_x = 0.5f * ((float) from_x + (float) target_x);
								float mid_y = 0.5f * ((float) from_y + (float) target_y);

								morph_end_geo_buf.push_back({3.0f, mid_x, (float) FRAME_HEIGHT - mid_y});
								morph_end_geo_buf.push_back({4.0f, (float) target_x, (float) (FRAME_HEIGHT - target_y)});
							}

							else
							{
								morph_end_geo_buf.push_back({2.0f, (float) target_x, (float) (FRAME_HEIGHT - target_y)});
							}
						}

						end_last_x = target_x;
						end_last_y = target_y;
					};

					while (true)
					{
						if (++end_edge_iterations > max_edge_iterations)
						{
							fprintf(stderr, "Warning: morph end-edge parsing exceeded %zu iterations, skipping rest\n", max_edge_iterations);
							break;
						}

						// Stand-ins for start-only StyleChangeRecords: the end pen has
						// not moved, so the paired end vertex is a copy of it.
						if (morph_plan_ok && end_rec_ord < morph_end_rec_presynth.size())
						{
							for (u32 k = 0; k < morph_end_rec_presynth[end_rec_ord]; ++k)
							{
								Vertex ev;
								ev.x = end_last_x;
								ev.y = end_last_y;
								morph_end_positions.push_back(ev);
							}
						}

						// Same idea for the raw path stream: an unpaired START command
						// gets an end entry that simply holds the end pen still.
						if (path_recording && morph_plan_ok
						    && end_rec_ord < morph_end_rec_path_presynth.size())
						{
							for (u32 k = 0; k < morph_end_rec_path_presynth[end_rec_ord]; ++k)
							{
								morph_end_geo_buf.push_back({5.0f, (float) end_last_x,
								                             (float) (FRAME_HEIGHT - end_last_y)});
							}
						}

						shape_tag.clearFields();
						shape_tag.setFieldCount(2);
						shape_tag.configureNextField(SWF_FIELD_UB, 1);
						shape_tag.configureNextField(SWF_FIELD_UB, 5);
						shape_tag.parseFieldsContinue(cur_pos, end_bits_left);

						bool end_is_edge = (u8) shape_tag.fields[0].value;
						u8 end_flags = (u8) shape_tag.fields[1].value;

						if (end_is_edge)
						{
							bool end_is_straight = (end_flags & 0b10000) != 0;
							u8 end_num_bits = end_flags & 0xF;

							if (end_is_straight)
							{
								shape_tag.clearFields();
								shape_tag.setFieldCount(1);
								shape_tag.configureNextField(SWF_FIELD_UB, 1);
								shape_tag.parseFieldsContinue(cur_pos, end_bits_left);

								bool end_general = (shape_tag.fields[0].value & 1) != 0;

								if (end_general)
								{
									shape_tag.clearFields();
									shape_tag.setFieldCount(2);
									shape_tag.configureNextField(SWF_FIELD_SB, end_num_bits + 2);
									shape_tag.configureNextField(SWF_FIELD_SB, end_num_bits + 2);
									shape_tag.parseFieldsContinue(cur_pos, end_bits_left);

									s32 dx = (s32) shape_tag.fields[0].value;
									s32 dy = (s32) shape_tag.fields[1].value;

									pushEndStraight(end_last_x + (s32) dx, end_last_y - (s32) dy);
								}
								else
								{
									shape_tag.clearFields();
									shape_tag.setFieldCount(2);
									shape_tag.configureNextField(SWF_FIELD_UB, 1);
									shape_tag.configureNextField(SWF_FIELD_SB, end_num_bits + 2);
									shape_tag.parseFieldsContinue(cur_pos, end_bits_left);

									bool end_vert = (shape_tag.fields[0].value & 1) != 0;
									s32 delta = (s32) shape_tag.fields[1].value;

									s32 end_target_x = end_last_x;
									s32 end_target_y = end_last_y;

									if (end_vert)
										end_target_y -= (s32) delta;
									else
										end_target_x += (s32) delta;

									pushEndStraight(end_target_x, end_target_y);
								}
							}
							else
							{
								// CurvedEdge in end shape
								shape_tag.clearFields();
								shape_tag.setFieldCount(4);
								shape_tag.configureNextField(SWF_FIELD_SB, end_num_bits + 2);
								shape_tag.configureNextField(SWF_FIELD_SB, end_num_bits + 2);
								shape_tag.configureNextField(SWF_FIELD_SB, end_num_bits + 2);
								shape_tag.configureNextField(SWF_FIELD_SB, end_num_bits + 2);
								shape_tag.parseFieldsContinue(cur_pos, end_bits_left);

								s32 cdx = (s32) shape_tag.fields[0].value;
								s32 cdy = (s32) shape_tag.fields[1].value;
								s32 adx = (s32) shape_tag.fields[2].value;
								s32 ady = (s32) shape_tag.fields[3].value;

								Vertex cur_v;
								cur_v.x = end_last_x;
								cur_v.y = end_last_y;

								Vertex ctrl;
								ctrl.x = end_last_x + cdx;
								ctrl.y = end_last_y - cdy;

								Vertex anch;
								anch.x = ctrl.x + adx;
								anch.y = ctrl.y - ady;

								// Capture raw curve for morph path hit testing
								if (path_recording) {
									morph_end_geo_buf.push_back({3.0f, (float)ctrl.x, (float)(FRAME_HEIGHT - ctrl.y)});
									morph_end_geo_buf.push_back({4.0f, (float)anch.x, (float)(FRAME_HEIGHT - anch.y)});
								}

								// Chord count comes from the edge-pairing pre-pass, which
								// gives this record and its start-shape partner the same
								// number: these vertices are paired with the start shape's
								// BY INDEX, so the two counts must agree. Falls back to the
								// historical fixed 6 when there is no plan.
								u32 passes = 6;

								if (morph_plan_ok && end_rec_ord < morph_end_rec_verts.size())
								{
									if (morph_end_rec_verts[end_rec_ord] > passes)
									{
										passes = morph_end_rec_verts[end_rec_ord];
									}
								}

								for (u32 p = 1; p <= passes; ++p)
								{
									float ft = (float) p / passes;
									float fu = 1.0f - ft;
									Vertex ev;
									ev.x = (s32)(fu*fu*cur_v.x + 2*fu*ft*ctrl.x + ft*ft*anch.x);
									ev.y = (s32)(fu*fu*cur_v.y + 2*fu*ft*ctrl.y + ft*ft*anch.y);
									morph_end_positions.push_back(ev);
								}

								end_last_x = anch.x;
								end_last_y = anch.y;
							}

							end_rec_ord += 1;

							continue;
						}

						if (end_flags == 0)
						{
							// EndShapeRecord
							break;
						}

						// StyleChangeRecord in end shape (only MoveTo)
						bool end_move = (end_flags & 0b00001) != 0;
						if (end_move)
						{
							shape_tag.clearFields();
							shape_tag.setFieldCount(3);
							shape_tag.configureNextField(SWF_FIELD_UB, 5, true);
							shape_tag.configureNextField(SWF_FIELD_SB, 0);
							shape_tag.configureNextField(SWF_FIELD_SB, 0);
							shape_tag.parseFieldsContinue(cur_pos, end_bits_left);

							end_last_x = (s32) shape_tag.fields[1].value;
							end_last_y = FRAME_HEIGHT - (s32) shape_tag.fields[2].value;

							// The pen always moves; the vertex is emitted only when the
							// paired start record starts a Path (an end-only MoveTo has no
							// start vertex to pair with).
							bool emit_end_vertex = true;

							if (morph_plan_ok && end_rec_ord < morph_end_rec_verts.size())
							{
								emit_end_vertex = (morph_end_rec_verts[end_rec_ord] != 0);
							}

							if (emit_end_vertex)
							{
								Vertex ev;
								ev.x = end_last_x;
								ev.y = end_last_y;
								morph_end_positions.push_back(ev);
							}

							// The raw path stream writes this MoveTo only when a start
							// MoveTo exists to pair it with (an end-only one has none).
							bool emit_end_path = true;

							if (morph_plan_ok && end_rec_ord < morph_end_rec_path_emit.size())
							{
								emit_end_path = morph_end_rec_path_emit[end_rec_ord] != 0;
							}

							if (path_recording && emit_end_path) morph_end_geo_buf.push_back({5.0f, (float)end_last_x, (float)(FRAME_HEIGHT - end_last_y)});
						}

						end_rec_ord += 1;
					}

					// Start records the end stream ran out of counterparts for.
					for (u32 k = 0; k < morph_end_tail_synth; ++k)
					{
						Vertex ev;
						ev.x = end_last_x;
						ev.y = end_last_y;
						morph_end_positions.push_back(ev);
					}

					if (path_recording)
					{
						for (u32 k = 0; k < morph_end_path_tail_synth; ++k)
						{
							morph_end_geo_buf.push_back({5.0f, (float) end_last_x,
							                             (float) (FRAME_HEIGHT - end_last_y)});
						}
					}

					if (end_bits_left != 8)
					{
						cur_pos += 1;
					}

					// Diagnostic: the plan predicts one end position per start vertex.
					// A mismatch means the pre-pass and the real parse disagree, which
					// would silently desynchronise the morph.
					if (morph_plan_ok && morph_end_positions.size() != (size_t) morph_vertex_counter)
					{
						fprintf(stderr,
							"Warning: morph shape %u vertex pairing mismatch "
							"(start %d, end %zu); morph interpolation may be wrong.\n",
							(unsigned) shape_id, morph_vertex_counter, morph_end_positions.size());
					}
				}

				if (current_path == nullptr)
				{
					return;
				}
				
				std::vector<Shape> shapes;
				
				std::vector<Node> nodes;
				
				constructEdges(paths, nodes);

				for (size_t i = 0; i < paths.size(); ++i)
				{
					// Phase 1: auto-close an open path with a one-sided fill so it can
					// emit fill triangles. earcut implicitly closes the contour, and
					// processShape's signed_area wraps from last vert to verts[0]. We
					// build the Shape from the open path's verts directly — paths[i].verts
					// stays unchanged so the stroke pass below still emits the polyline
					// without a synthetic closing edge. Gate on >=3 verts to skip
					// degenerate cases (R1.1).
					bool has_fill = (paths[i].fill_styles[0] != 0 || paths[i].fill_styles[1] != 0);
					bool fill_open_path = (!paths[i].self_closed && has_fill && paths[i].verts.size() >= 3);

					if (!(paths[i].self_closed || fill_open_path))
					{
						continue;
					}

					std::vector<Vertex> initial_verts;
					for (size_t k = 0; k < paths[i].verts.size(); ++k)
					{
						if (!initial_verts.empty() &&
							initial_verts.back().x == paths[i].verts[k].x &&
							initial_verts.back().y == paths[i].verts[k].y)
						{
							continue;
						}

						initial_verts.push_back(paths[i].verts[k]);
					}

					// Phase 2: split self-touching closed polygons at touch points.
					// earcut handles a single contour as if it had no self-intersections;
					// fed a figure-8 / pinched polygon it triangulates the merged shape
					// (one diagonal across the pinch + naive fan), not the SWF even-odd
					// fill of two sub-loops. Splitting at each non-consecutive vertex
					// repeat yields independent contours; the existing Phase B
					// containment pass decides hole vs fill spatially.
					//
					// Natural-closure (k=0, m=N-1) is skipped — that's just verts[0]
					// equalling the closing wrap target, not a self-touch. Both sub-loops
					// must end with >=3 verts so neither becomes a degenerate triangle.
					std::vector<std::vector<Vertex>> sub_loops;
					sub_loops.push_back(std::move(initial_verts));

					for (size_t s = 0; s < sub_loops.size(); ++s)
					{
						// Edge-edge intersection pre-pass: convert interior edge
						// crossings into vertex touches by inserting the crossing
						// point as a new vertex on both edges. The vertex-touch split
						// below then handles them. Without this, sub-loops produced
						// by the touch-vertex split can still be self-intersecting
						// (e.g. shape_test's "P-shape" sub-loop has its closing edge
						// (20,30)→(20,10) crossing (10,20)→(30,20) at (20,20)),
						// which earcut triangulates incorrectly.
						//
						// Open paths (Phase 1's case): close them with V[0] so the
						// implicit wrap-around edge participates in intersection
						// detection. earcut and processShape are agnostic to whether
						// V[N-1] equals V[0].
						{
							std::vector<Vertex>& V = sub_loops[s];
							if (!V.empty() &&
								(V.back().x != V.front().x || V.back().y != V.front().y))
							{
								V.push_back(V.front());
							}
							size_t M = V.size();
							if (M >= 4)
							{
								struct EdgeIntersection
								{
									size_t edge;
									double t;
									Vertex point;
								};
								std::vector<EdgeIntersection> intersections;
								size_t num_edges = M - 1;

								for (size_t ei = 0; ei + 2 < num_edges; ++ei)
								{
									for (size_t ej = ei + 2; ej < num_edges; ++ej)
									{
										const Vertex& a1 = V[ei];
										const Vertex& a2 = V[ei + 1];
										const Vertex& b1 = V[ej];
										const Vertex& b2 = V[ej + 1];

										s64 dx1 = (s64) a2.x - a1.x;
										s64 dy1 = (s64) a2.y - a1.y;
										s64 dx2 = (s64) b2.x - b1.x;
										s64 dy2 = (s64) b2.y - b1.y;

										s64 denom = dx1 * dy2 - dy1 * dx2;
										if (denom == 0)
										{
											continue;
										}

										s64 num_t = ((s64) b1.x - a1.x) * dy2 - ((s64) b1.y - a1.y) * dx2;
										s64 num_s = ((s64) b1.x - a1.x) * dy1 - ((s64) b1.y - a1.y) * dx1;

										// Strict interior: 0 < t < 1 and 0 < s < 1.
										// (denominator sign is folded into the comparison.)
										bool t_in = (denom > 0) ? (num_t > 0 && num_t < denom)
										                        : (num_t < 0 && num_t > denom);
										bool s_in = (denom > 0) ? (num_s > 0 && num_s < denom)
										                        : (num_s < 0 && num_s > denom);

										if (!t_in || !s_in)
										{
											continue;
										}

										double t = (double) num_t / (double) denom;
										double s_param = (double) num_s / (double) denom;

										Vertex p;
										p.x = (s32) std::lround((double) a1.x + t * (double) dx1);
										p.y = (s32) std::lround((double) a1.y + t * (double) dy1);
										p.morph_index = -1;

										intersections.push_back({ ei, t, p });
										intersections.push_back({ ej, s_param, p });
									}
								}

								if (!intersections.empty())
								{
									std::sort(intersections.begin(), intersections.end(),
										[](const EdgeIntersection& a, const EdgeIntersection& b)
										{
											if (a.edge != b.edge) return a.edge < b.edge;
											return a.t < b.t;
										});

									std::vector<Vertex> new_verts;
									new_verts.reserve(M + intersections.size());
									size_t isect_idx = 0;
									for (size_t v = 0; v < num_edges; ++v)
									{
										new_verts.push_back(V[v]);
										while (isect_idx < intersections.size() && intersections[isect_idx].edge == v)
										{
											const Vertex& p = intersections[isect_idx].point;
											if (new_verts.back().x != p.x || new_verts.back().y != p.y)
											{
												new_verts.push_back(p);
											}
											isect_idx++;
										}
									}
									new_verts.push_back(V[num_edges]);

									sub_loops[s] = std::move(new_verts);
								}
							}
						}

						while (true)
						{
							std::vector<Vertex>& V = sub_loops[s];
							size_t N = V.size();
							if (N < 6)
							{
								break;
							}

							bool found = false;
							size_t found_k = 0;
							size_t found_m = 0;
							for (size_t k = 0; k + 2 < N && !found; ++k)
							{
								for (size_t m = k + 2; m < N; ++m)
								{
									if (V[k].x != V[m].x || V[k].y != V[m].y)
									{
										continue;
									}
									if (k == 0 && m == N - 1)
									{
										continue;
									}
									size_t inner_count = m - k;
									size_t outer_count = N - (m - k);
									if (inner_count < 3 || outer_count < 3)
									{
										continue;
									}
									found_k = k;
									found_m = m;
									found = true;
									break;
								}
							}

							if (!found)
							{
								break;
							}

							std::vector<Vertex> inner(V.begin() + found_k, V.begin() + found_m + 1);
							std::vector<Vertex> outer(V.begin(), V.begin() + found_k + 1);
							outer.insert(outer.end(), V.begin() + found_m + 1, V.end());

							// `V` becomes invalid once we push (vector may reallocate);
							// finish all reads of `V` before this point.
							sub_loops[s] = std::move(outer);
							sub_loops.push_back(std::move(inner));
						}
					}

					for (auto& V : sub_loops)
					{
						shapes.push_back(Shape());
						shapes.back().closed = true;
						shapes.back().hole = false;
						shapes.back().invalid = false;
						shapes.back().nesting_depth = 0;
						shapes.back().verts = std::move(V);

						processShape(shapes.back(), paths[i].fill_styles);

						shapes.back().fill_style_list = paths[i].fill_style_list;

						if (paths[i].fill_styles[shapes.back().fill_right] == 0 && paths[i].fill_styles[!shapes.back().fill_right] != 0)
						{
							// Phase A: defer outer/hole decision to the containment pass.
							// Always flip to the non-zero fill side; the containment pass
							// below decides whether this shape is a positive fill or a hole
							// based on spatial containment + same-fill parent matching.
							shapes.back().fill_right = !shapes.back().fill_right;
							shapes.back().inner_fill = paths[i].fill_styles[shapes.back().fill_right];
						}
					}
				}
				
				std::vector<Path> path_stack;
				std::unordered_map<Node*, bool> blocked;
				std::unordered_map<Node*, std::vector<Node*>> blocked_map;
				std::vector<std::vector<Path>> closed_paths;

				// Cap cycle-expansion: an adversarial / dense shape with
				// thousands of cycles otherwise blows the per-process
				// memory limit during the downstream Phase-B O(N²) nesting
				// walk and the per-vertex emit. Castle_Hero char_id 35 hits
				// this with 24860 cycles
				// (see SWFRecompDocs/plans/defineshape4-johnson-bad-alloc.md).
				//
				// The expansion cap is matched to johnson's own cycle cap —
				// no point generating more cycles than we'll consume. 4000
				// (rather than the johnson default of 8000) was calibrated
				// empirically on Castle_Hero: 8000 still bad_alloc'd on
				// shape 3255's downstream processing under the 4 GB ulimit.
				const size_t MAX_CYCLE_EXPANSION = 4000;

				johnson(nodes, path_stack, blocked, blocked_map, closed_paths,
						/*max_iterations=*/100000, /*max_cycles=*/MAX_CYCLE_EXPANSION);

				size_t shape_cycles_start = shapes.size();
				bool cycle_expansion_bailed = false;

				// `auto&` to avoid copying each cycle (a vector<Path>) per iteration.
				for (auto& cycle : closed_paths)
				{
					if (shapes.size() - shape_cycles_start >= MAX_CYCLE_EXPANSION)
					{
						cycle_expansion_bailed = true;
						break;
					}

					shapes.push_back(Shape());
					shapes.back().closed = true;
					shapes.back().hole = false;
					shapes.back().invalid = false;
					shapes.back().nesting_depth = 0;

					for (size_t j = 0; j < cycle.size(); ++j)
					{
						size_t start = (cycle[j].backward) ? cycle[j].verts.size() - 2 : 1;
						size_t offset = (cycle[j].backward) ? -1 : 1;

						for (size_t k = start; k < cycle[j].verts.size(); k += offset)
						{
							if (shapes.back().verts.size() > 0 &&
								shapes.back().verts.back().x == cycle[j].verts[k].x &&
								shapes.back().verts.back().y == cycle[j].verts[k].y)
							{
								continue;
							}

							shapes.back().verts.push_back(cycle[j].verts[k]);
						}
					}

					processShape(shapes.back(), cycle[0].fill_styles);

					shapes.back().fill_style_list = cycle[0].fill_style_list;
				}

				if (cycle_expansion_bailed)
				{
					fprintf(stderr,
						"Warning: shape_id=%u cycle expansion bailed at %zu shapes "
						"(nodes=%zu paths=%zu closed_paths=%zu); remaining cycles dropped.\n",
						(unsigned) shape_id, MAX_CYCLE_EXPANSION,
						nodes.size(), paths.size(), closed_paths.size());
				}
				
				for (size_t i = 0; i < closed_paths.size(); ++i)
				{
					Shape& shape = shapes[shape_cycles_start + i];
					std::vector<Path>& cycle = closed_paths[i];
					
					u32 last_fill_style = fill_style_count + 1;
					
					for (size_t j = 0; j < cycle.size(); ++j)
					{
						Path& p = cycle[j];
						if (last_fill_style == fill_style_count + 1)
						{
							last_fill_style = p.fill_styles[shape.fill_right];
							continue;
						}
						
						if (last_fill_style != p.fill_styles[shape.fill_right ^ p.backward])
						{
							shape.invalid = true;
							break;
						}
					}
					
					// TODO: look for holes here too?
				}
				
				for (size_t i = 0; i < shapes.size(); ++i)
				{
					if (shapes[i].verts.size() < 3)
					{
						shapes[i].invalid = true;
					}
				}
				
				auto compareArea = [](const Shape& a, const Shape& b)
				{
					u64 width = a.max.x - a.min.x;
					u64 height = a.max.y - a.min.y;
					
					u64 area_a = width*height;
					
					width = b.max.x - b.min.x;
					height = b.max.y - b.min.y;
					
					u64 area_b = width*height;
					
					return area_a > area_b;
				};
				
				auto compareAreaPtr = [](const Shape* a, const Shape* b)
				{
					u64 width = a->max.x - a->min.x;
					u64 height = a->max.y - a->min.y;
					
					u64 area_a = width*height;
					
					width = b->max.x - b->min.x;
					height = b->max.y - b->min.y;
					
					u64 area_b = width*height;
					
					return area_a > area_b;
				};
				
				// Sort shapes by area of bounding box
				std::sort(shapes.begin(), shapes.end(), compareArea);
				
				// Phase B: even-odd nesting parity. Process shapes largest-first
				// (the sort above is by area descending). For each shape, find
				// its smallest spatial parent. If that parent has the same
				// inner_fill, this shape sits inside a same-color ring, so its
				// nesting depth is parent->depth + 1. Under the even-odd fill
				// rule (SWF default), odd-depth shapes become holes of their
				// immediate parent; even-depth shapes stay as positive fills
				// that may in turn carry their own holes (depth+1 children).
				//
				// Different-color spatial containment breaks the same-fill chain
				// and resets depth to 0 — the inner shape is a smaller filled
				// region painted on top, not a hole of the outer.
				//
				// Non-zero winding rule (DefineShape4 + UsesFillWindingRule) is
				// not implemented here; we'd need to aggregate per-path signed
				// crossings along the parent chain. Defer until a driver test
				// exercises it.
				for (size_t i = 0; i < shapes.size(); ++i)
				{
					if (shapes[i].invalid || shapes[i].hole || shapes[i].inner_fill == 0)
					{
						continue;
					}

					Shape& candidate = shapes[i];

					std::vector<Shape*> outer_candidates;

					for (size_t j = 0; j < shapes.size(); ++j)
					{
						if (i == j || shapes[j].invalid || shapes[j].inner_fill == 0)
						{
							continue;
						}

						Shape& test_shape = shapes[j];

						if (test_shape.min.x < candidate.min.x && test_shape.max.x > candidate.max.x &&
							test_shape.min.y < candidate.min.y && test_shape.max.y > candidate.max.y)
						{
							outer_candidates.push_back(&test_shape);
						}
					}

					std::vector<Shape*> final_outer_candidates;

					for (Shape* c : outer_candidates)
					{
						bool v_in_c = true;

						for (const Vertex& v : candidate.verts)
						{
							if (!isInShape(v, c))
							{
								v_in_c = false;
								break;
							}
						}

						if (v_in_c)
						{
							final_outer_candidates.push_back(c);
						}
					}

					std::sort(final_outer_candidates.begin(), final_outer_candidates.end(), compareAreaPtr);

					if (!final_outer_candidates.empty())
					{
						Shape* parent = final_outer_candidates.back();
						if (parent->inner_fill == candidate.inner_fill)
						{
							candidate.nesting_depth = parent->nesting_depth + 1;
							if (candidate.nesting_depth & 1u)
							{
								candidate.hole = true;
								parent->holes.push_back(&candidate);
							}
						}
					}
				}
				
				size_t tris_size = 0;
				// AVM2 shape-render class (Avm2ShapeGeom.renderable): every fill
				// class is drawable — solid (T1), stroke (T2, 0x80000000),
				// gradient (T3, linear/radial/focal) and, since s26
				// (w2-tail-bitmap-draw), BITMAP fills (0x40-0x43), which the AVM2
				// walk samples from the root's static bitmap upload. The flag
				// still records "has a bitmap fill" (emitted as renderable = 2)
				// because a bitmap style id is movie-local: the runtime keeps a
				// LOADED child's bitmap-fill shapes out of the walk until child
				// movies get their own static bitmap slots (resolve_shape_geom).
				// Only meaningful for non-morph, non-font DefineShapes (the ones
				// recorded into avm2_shape_geom).
				bool shape_has_bitmap_fill = false;
				size_t morph_end_start_vertex = current_morph_end_vertex;
				// Morphs: the first vertex of each fill, and of each line style (| 1 << 31).
				std::map<u32, size_t> morph_run_vertex;

				// Non-morph fills, grouped per (layer, fill id) by the directed-edge
				// fill model below and emitted by the stroke loop further down, so
				// each layer's fills and strokes interleave (see emit_layer_fills).
				struct FillGroup
				{
					u32 fsl;
					u32 inner_fill;
					std::vector<std::vector<Vertex>> contours;
				};
				std::vector<FillGroup> layer_fill_groups;

				// Only morph shapes keep the earcut path: morph needs a per-vertex
				// morph_index that libtess2 can't preserve (it invents vertices at
				// intersections). Plain DefineShape fills AND embedded DefineFont
				// glyphs go through the libtess2 path below. Embedded glyphs were
				// migrated off earcut because the earcut + spatial-containment hole
				// classification mis-cut fully-enclosed counters of stylized fonts
				// (e.g. Tetris's "Wide awake Black" title — the "e"/"r" counters
				// rendered filled, #6d/#18); libtess2 even-odd cuts enclosed
				// counters regardless of contour winding/order. Embedded glyphs use
				// even-odd (shape_uses_nonzero_winding is never set for DefineFont),
				// matching the SWF default fill rule and Ruffle's glyph rasterizer.
				// (The device-font synthesized-glyph fallback already uses libtess2,
				// commit a0e5d431d; plain shapes since 80c87edc0.)
				if (is_morph)
				{
					for (size_t i = 0; i < shapes.size(); ++i)
					{
						if (!shapes[i].invalid && shapes[i].closed && shapes[i].inner_fill != 0 && !shapes[i].hole)
						{
							// Bounds check: ensure fill_style_list and inner_fill index are valid
							if (shapes[i].fill_style_list >= all_fill_styles.size() ||
								shapes[i].inner_fill > all_fill_style_counts[shapes[i].fill_style_list])
							{
								continue;
							}

							std::vector<Tri> tris;

							fillShape(shapes[i], tris);

							if (!tris.empty())
								morph_run_vertex.emplace(shapes[i].inner_fill, 3*(current_tri + tris_size));
							tris_size += tris.size();

							for (Tri t : tris)
							{
								for (int j = 0; j < 3; ++j)
								{
									float x_f = (float) t.verts[j].x;
									float y_f = (float) (FRAME_HEIGHT - t.verts[j].y);

									FillStyle& fs = all_fill_styles[shapes[i].fill_style_list][shapes[i].inner_fill - 1];
									// Encode spread_mode in bits 8-9 of the style type for gradients
									u32 style_type_packed = (u32) fs.type;
									if (fs.type == FILL_GRAD_LINEAR || fs.type == FILL_GRAD_RADIAL || fs.type == FILL_GRAD_FOCAL)
									{
										style_type_packed |= ((u32) fs.gradient.spread_mode << 8);
						style_type_packed |= (((u32) fs.gradient.interpolation_mode & 1u) << 10);
									}

									// Morph solid fills carry the END colour index in the
									// high 16 bits of style_index (low 16 = START colour,
									// color_data). The AVM2 morph raster lerps between them
									// by placement ratio. Only morph vertices are ever read
									// through the morph path, so this never disturbs the
									// static shader (which uses the high bits only for
									// gradient focal, a deferred morph case).
									u32 style_index_packed = (u32) fs.index;
									if (fs.type == FILL_SOLID)
									{
										style_index_packed |= ((u32) fs.morph_end_index << 16);
									}

									shape_data << "\t" << "{ "
											   << std::hex << std::uppercase
											   << "0x" << VAL(u32, &x_f) << ", "
											   << "0x" << VAL(u32, &y_f) << ", "
											   << "0x" << style_type_packed << ", ";
									putStyleIndex(fs.type, style_index_packed);
									shape_data << " }," << endl;

									if (is_morph && t.verts[j].morph_index >= 0 && (size_t)t.verts[j].morph_index < morph_end_positions.size())
									{
										Vertex& end_v = morph_end_positions[t.verts[j].morph_index];
										float end_x_f = (float) end_v.x;
										float end_y_f = (float) (FRAME_HEIGHT - end_v.y);
										morph_end_shape_data << "\t" << "{ "
															 << std::dec << std::fixed << std::setprecision(1)
															 << end_x_f << "f, "
															 << end_y_f << "f"
															 << " }," << endl;
									}
									else if (is_morph)
									{
										// Fallback: use start position
										morph_end_shape_data << "\t" << "{ "
															 << std::dec << std::fixed << std::setprecision(1)
															 << x_f << "f, "
															 << y_f << "f"
															 << " }," << endl;
									}

									if (is_morph)
									{
										current_morph_end_vertex += 1;
									}
								}
							}
						}
					}
				}
				else
				{
					// Ruffle directed-edge fill model (replaces the johnson-cycle /
					// spatial-containment grouping for plain shapes + embedded glyphs;
					// `shapes` above is still built and used by the morph path). See
					// ~/CC/ruffle render/src/shape_utils.rs ShapeConverter.
					//
					// Each fill style collects the edge runs that bound it. SWF fill
					// paths are dual-sided: fill_style_1 is the positive side,
					// fill_style_0 the negative. We add fill_style_1-side runs as-is and
					// fill_style_0-side runs reversed (Path::flip), so every edge
					// bounding a given fill is directed consistently (fill always on the
					// same side). Runs sharing endpoints are then linked into closed
					// loops (PendingPath::add_segment) and tessellated even-odd by
					// default (DefineShape/2/3, and Shape4 without UsesFillWindingRule)
					// or non-zero when Shape4 sets that flag — matching Ruffle's lyon
					// fill-rule selection.
					//
					// This is what keeps a fill island whose boundary carries the fill
					// on its fill_style_0 side (the Tetris title "e"/"r" nubs, #18b) as a
					// positive fill: johnson's undirected cycle finder instead synthesizes
					// a spurious enclosing contour in the same even-odd group, and the
					// island's two same-fill crossings cancel it to empty.

					std::vector<FillGroup>& groups = layer_fill_groups;
					std::unordered_map<u64, size_t> group_index;

					auto link_same_pt = [](const Vertex& a, const Vertex& b)
					{
						return a.x == b.x && a.y == b.y;
					};
					// PendingPath::add_segment — greedily link `seg` onto an existing
					// segment of `lp` at a shared endpoint (either end may link).
					auto link_add_segment = [&](std::vector<std::vector<Vertex>>& lp,
					                            std::vector<Vertex> seg)
					{
						if (seg.size() <= 1)
						{
							return;
						}
						bool start_open = true;
						bool end_open = true;
						size_t i = 0;
						while ((start_open || end_open) && i < lp.size())
						{
							std::vector<Vertex>& other = lp[i];
							if (start_open && link_same_pt(other.back(), seg.front()))
							{
								other.insert(other.end(), seg.begin() + 1, seg.end());
								seg = std::move(other);
								lp[i] = std::move(lp.back());
								lp.pop_back();
								start_open = false;
							}
							else if (end_open && link_same_pt(seg.back(), other.front()))
							{
								std::swap(other, seg);
								other.insert(other.end(), seg.begin() + 1, seg.end());
								seg = std::move(other);
								lp[i] = std::move(lp.back());
								lp.pop_back();
								end_open = false;
							}
							else
							{
								++i;
							}
						}
						lp.push_back(std::move(seg));
					};

					// Returns the contour list for (fill_style_list, fill_id), creating
					// the group on first use; nullptr if the fill index is out of range.
					// The returned pointer is used immediately by the caller before any
					// further get_group call, so a groups reallocation can't dangle it.
					auto link_get_group = [&](u32 fsl, u32 fill_id) -> std::vector<std::vector<Vertex>>*
					{
						if (fsl >= all_fill_styles.size() || fill_id == 0 ||
							fill_id > all_fill_style_counts[fsl])
						{
							return nullptr;
						}
						u64 key = ((u64) fsl << 32) | (u64) fill_id;
						auto it = group_index.find(key);
						size_t gi;
						if (it == group_index.end())
						{
							gi = groups.size();
							group_index[key] = gi;
							groups.push_back({ fsl, fill_id, {} });
						}
						else
						{
							gi = it->second;
						}
						return &groups[gi].contours;
					};

					for (size_t i = 0; i < paths.size(); ++i)
					{
						Path& p = paths[i];
						if (p.verts.size() < 2)
						{
							continue;
						}

						if (p.fill_styles[1] != 0)
						{
							std::vector<std::vector<Vertex>>* lp =
								link_get_group(p.fill_style_list, p.fill_styles[1]);
							if (lp)
							{
								link_add_segment(*lp, p.verts);
							}
						}

						if (p.fill_styles[0] != 0)
						{
							std::vector<std::vector<Vertex>>* lp =
								link_get_group(p.fill_style_list, p.fill_styles[0]);
							if (lp)
							{
								std::vector<Vertex> rev(p.verts.rbegin(), p.verts.rend());
								link_add_segment(*lp, std::move(rev));
							}
						}
					}

					// Draw fills by ascending (fill_style_list, fill id): Ruffle draws
					// fills in style-id order within a layer, layers in order. group_index
					// is stale after this sort, but it is unused past population.
					std::sort(groups.begin(), groups.end(),
						[](const FillGroup& a, const FillGroup& b)
						{
							if (a.fsl != b.fsl) return a.fsl < b.fsl;
							return a.inner_fill < b.inner_fill;
						});

				}

				// Start positions indexed by morph_index, the inverse map of
				// morph_end_positions. The fill arm below can write an end vertex
				// absolutely (an earcut vertex IS a path vertex), but a stroke
				// vertex is an offset corner invented by drawLines/drawLineJoin/
				// drawLineCap, so its end position is
				//     stroke_vertex + (end_position - start_position)
				// of the source path vertex whose morph_index it inherited. An
				// entry keeps morph_index == -1 until it is filled, which marks it
				// as "no source vertex" (the fallback below then freezes it).
				std::vector<Vertex> morph_start_positions;

				if (is_morph && morph_vertex_counter > 0)
				{
					morph_start_positions.resize((size_t) morph_vertex_counter);

					for (size_t i = 0; i < paths.size(); ++i)
					{
						for (const Vertex& pv : paths[i].verts)
						{
							if (pv.morph_index >= 0
							    && (size_t) pv.morph_index < morph_start_positions.size())
							{
								morph_start_positions[pv.morph_index] = pv;
							}
						}
					}
				}

				// Emit the fill groups of every layer <= `layer` not yet emitted.
				// Ruffle's ShapeConverter::flush_layer draws a layer's fills (in
				// style-id order) and then its strokes, layer by layer; a stroke of
				// layer N must not cover a fill of layer N+1 (from_shumway
				// acid-clip: one DefineShape4 with three StateNewStyles layers).
				// Groups are sorted by (layer, fill id); fill_style_list and
				// line_style_list advance together on every StateNewStyles.
				const int winding_rule = shape_uses_nonzero_winding ? TESS_WINDING_NONZERO : TESS_WINDING_ODD;
				size_t next_fill_group = 0;
				auto emit_layer_fills = [&](u32 layer)
				{
					while (next_fill_group < layer_fill_groups.size()
					       && layer_fill_groups[next_fill_group].fsl <= layer)
					{
						FillGroup& g = layer_fill_groups[next_fill_group++];
						std::vector<Tri> tris;

						tessellateContours(g.contours, winding_rule, tris, true);

						if (path_recording && !is_morph && !tris.empty())
						{
							fill_run_data << "\t{ " << std::dec
							              << (size_t) 3*(current_tri + tris_size) << "u, "
							              << (size_t) 3*tris.size() << "u, "
							              << path_start << "u, "
							              << (current_path_entry - path_start) << "u, "
							              << ((g.fsl << 16) | g.inner_fill) << "u, "
							              << (shape_uses_nonzero_winding ? 1 : 0) << "u }," << endl;
							current_fill_run += 1;
						}

						tris_size += tris.size();

						FillStyle& fs = all_fill_styles[g.fsl][g.inner_fill - 1];
						// Encode spread_mode in bits 8-9 of the style type for gradients
						u32 style_type_packed = (u32) fs.type;
						if (fs.type == FILL_GRAD_LINEAR || fs.type == FILL_GRAD_RADIAL || fs.type == FILL_GRAD_FOCAL)
						{
							style_type_packed |= ((u32) fs.gradient.spread_mode << 8);
						style_type_packed |= (((u32) fs.gradient.interpolation_mode & 1u) << 10);
						}
						// A BITMAP fill (0x40-0x43) marks the shape renderable = 2
						// (see shape_has_bitmap_fill). Empty groups leave the flag
						// untouched.
						if (fs.type >= FILL_BITMAP_REPEAT && !tris.empty())
						{
							shape_has_bitmap_fill = true;
						}

						for (Tri t : tris)
						{
							for (int j = 0; j < 3; ++j)
							{
								float x_f = (float) strokeX(t.verts[j]);
								float y_f = (float) ((double) FRAME_HEIGHT - strokeY(t.verts[j]));

								shape_data << "\t" << "{ "
										   << std::hex << std::uppercase
										   << "0x" << VAL(u32, &x_f) << ", "
										   << "0x" << VAL(u32, &y_f) << ", "
										   << "0x" << style_type_packed << ", ";
								putStyleIndex(fs.type, (u32) fs.index);
								shape_data << " }," << endl;
							}
						}
					}
				};

				// Strokes draw per layer in LINE-STYLE-ID order, not record
				// order: Ruffle's ShapeConverter collects every edge of a layer
				// into one PendingPath per line style (shape_utils.rs `strokes`,
				// indexed by style id) and flush_layer emits them in index
				// order. When two styles stroke the same edge, the higher id
				// lands on top whichever record came first (N's exit-door panel,
				// char 202: a style-2 inner rect shares its right edge with the
				// style-1 outer rect defined after it). Stable, so paths of one
				// style keep their record order; layers stay ascending, which
				// emit_layer_fills requires.
				std::vector<size_t> stroke_order(paths.size());
				for (size_t k = 0; k < paths.size(); ++k) stroke_order[k] = k;
				std::stable_sort(stroke_order.begin(), stroke_order.end(),
					[&](size_t a, size_t b)
					{
						if (paths[a].line_style_list != paths[b].line_style_list)
							return paths[a].line_style_list < paths[b].line_style_list;
						return paths[a].line_style < paths[b].line_style;
					});

				for (size_t i : stroke_order)
				{
					emit_layer_fills(paths[i].line_style_list);

					// 32 bits: with an extended LINESTYLEARRAY the index can pass
					// 255 (swf/define_shape_style_count uses style 300).
					u32 line_style_i = paths[i].line_style;

					// A LineStyle index past its LINESTYLEARRAY (malformed or
					// mis-parsed record) would read off the heap array — skip
					// it like the fill path skips an out-of-range inner_fill.
					if (line_style_i != 0
					    && (paths[i].line_style_list >= all_line_styles.size()
					        || line_style_i > all_line_style_counts[paths[i].line_style_list]))
					{
						line_style_i = 0;
					}

					if (line_style_i != 0)
					{
						LineStyle line_style = all_line_styles[paths[i].line_style_list][line_style_i - 1];

						std::vector<Tri> tris;

						// s29 n-seam-caps: a closed path's seam strokes as two
						// caps (drawLinesLyon), tagged per tri so the runtime
						// can snap each cap with its own segment. Only where
						// the centre tables exist (not morphs / glyphs) and
						// for opaque solid strokes: the two caps overlap, and
						// a translucent stroke would double-blend there.
						// SWF_STROKE_SEAM_CAPS=0 at recompile time: old join.
						static const bool seam_caps_env = []
						{
							const char* e = getenv("SWF_STROKE_SEAM_CAPS");
							return !(e != NULL && e[0] == '0');
						}();
						const bool want_seam_caps = seam_caps_env && !is_morph && !is_font
						                            && line_style.fill_type == 0 && line_style.a == 255;
						std::vector<u8> seam_owner;

						drawLines(paths[i], line_style, tris, 1.0, want_seam_caps ? &seam_owner : nullptr);

						if (is_morph && !tris.empty())
							morph_run_vertex.emplace(0x80000000u | line_style_i, 3*(current_tri + tris_size));
						tris_size += tris.size();

						// The same stroke with every offset collapsed (offset_scale
						// 0) gives each emitted vertex the centreline point it was
						// offset from, so the runtime can re-expand the run to a
						// different width (vertex = centre + k*(vertex - centre))
						// when it is drawn thinner than one device pixel. Morph and
						// glyph strokes keep the frozen width.
						if (!is_morph && !is_font && !tris.empty())
						{
							std::vector<Tri> centre_tris;
							std::vector<u8> centre_owner;

							drawLines(paths[i], line_style, centre_tris, 0.0,
							          want_seam_caps ? &centre_owner : nullptr);

							if (centre_tris.size() == tris.size())
							{
								const u32 emitted_width = line_style.width < 20 ? 20 : line_style.width;

								stroke_run_data << "\t{ " << std::dec
								                << to_string(3*(current_tri + tris_size - tris.size())) << ", "
								                << to_string(3*tris.size()) << ", "
								                << to_string(current_stroke_centre) << ", "
								                << to_string((u32) line_style.width) << ", "
								                << to_string(emitted_width) << " }," << endl;

								current_stroke_run += 1;

								{
									const float sx_f = (float) strokeX(paths[i].verts[0]);
									const float sy_f = (float) ((double) FRAME_HEIGHT - strokeY(paths[i].verts[0]));
									stroke_path_data << "\t{ " << std::dec << paths[i].path_entry << "u, "
									                 << (paths[i].path_entry_end - paths[i].path_entry) << "u, 0x"
									                 << std::hex << std::uppercase << VAL(u32, &sx_f) << ", 0x"
									                 << VAL(u32, &sy_f) << std::dec << ", "
									                 << (line_style.start_cap | (line_style.end_cap << 2) | (line_style.line_join << 4)
									                     | ((u32) (line_style.miter_limit * 256.0) << 16))
									                 << "u }," << endl;
								}

								stroke_run_flags << "\t" << std::dec << (u32) line_style.scale_flags << "," << endl;

								// Axis flags of every path vertex: does it end a
								// vertical (bit 0) / horizontal (bit 1) segment?
								// Flash pixel-snaps thin axis-aligned strokes in
								// device space (s28 n-stroke-snap); the runtime
								// snaps a centre's x / y only when it carries the
								// matching flag, so curves and diagonals never
								// collapse onto the pixel grid.
								const std::vector<Vertex>& pv = paths[i].verts;
								std::vector<u8> pv_flags(pv.size(), 0);
								for (size_t k = 1; k < pv.size(); ++k)
								{
									const double x0 = strokeX(pv[k - 1]), y0 = strokeY(pv[k - 1]);
									const double x1 = strokeX(pv[k]), y1 = strokeY(pv[k]);
									u8 f = 0;
									if (x0 == x1 && y0 != y1) f = 1;
									else if (y0 == y1 && x0 != x1) f = 2;
									pv_flags[k - 1] |= f;
									pv_flags[k] |= f;
								}
								// s28 n-join-disc: bit 2 = open end (cap),
								// bit 3 = seam of a closed contour (drawLines
								// joins it; Flash caps it, and the runtime
								// places its snapped corner accordingly).
								if (pv.size() >= 2)
								{
									const bool closed = pv.size() > 2
										&& pv.back().x == pv[0].x && pv.back().y == pv[0].y;
									const u8 ef = closed ? 8 : 4;
									// An open end that another path of the same
									// line style starts or ends on is not a cap:
									// the shape's edges were split at a style
									// change and Flash strokes through the
									// junction (acid-shapes-testing grid corners).
									auto continued = [&](const Vertex& e)
									{
										for (size_t j = 0; j < paths.size(); ++j)
										{
											if (j == i || paths[j].verts.empty()
											    || paths[j].line_style != paths[i].line_style
											    || paths[j].line_style_list != paths[i].line_style_list) continue;
											const Vertex& a = paths[j].verts.front();
											const Vertex& b = paths[j].verts.back();
											if ((a.x == e.x && a.y == e.y) || (b.x == e.x && b.y == e.y)) return true;
										}
										return false;
									};
									if (closed || !continued(pv[0])) pv_flags[0] |= ef;
									if (closed || !continued(pv.back())) pv_flags[pv.size() - 1] |= ef;
								}

								// Seam-cap tris: the axis of the segment each
								// belongs to (bit 4 vertical, bit 5 horizontal),
								// plus bit 6 = seam cap (STROKE_SNAP_OWN_* /
								// _SEAM; the runtime's stroke_seam_flags).
								auto seg_own = [&](size_t a, size_t b) -> u32
								{
									const double x0 = strokeX(pv[a]), y0 = strokeY(pv[a]);
									const double x1 = strokeX(pv[b]), y1 = strokeY(pv[b]);
									if (x0 == x1 && y0 != y1) return 16;
									if (y0 == y1 && x0 != x1) return 32;
									return 0;
								};
								const u32 own_first = pv.size() >= 2 ? seg_own(0, 1) : 0;
								const u32 own_last = pv.size() >= 2 ? seg_own(pv.size() - 2, pv.size() - 1) : 0;
								const bool owners_ok = centre_owner.size() == centre_tris.size()
								                       && seam_owner == centre_owner;
								for (size_t ti = 0; ti < centre_tris.size(); ++ti)
								{
									const Tri& ct = centre_tris[ti];
									const u8 owner = owners_ok ? centre_owner[ti] : 0;
									for (int j = 0; j < 3; ++j)
									{
										float cx_f = (float) strokeX(ct.verts[j]);
										float cy_f = (float) ((double) FRAME_HEIGHT - strokeY(ct.verts[j]));

										u32 snap_f = 0;
										const double cxd = strokeX(ct.verts[j]), cyd = strokeY(ct.verts[j]);
										for (size_t k = 0; k < pv.size(); ++k)
										{
											if (strokeX(pv[k]) == cxd && strokeY(pv[k]) == cyd)
											{
												snap_f |= pv_flags[k];
											}
										}
										if (owner != 0 && cxd == strokeX(pv[0]) && cyd == strokeY(pv[0]))
										{
											snap_f |= 64u | (owner == 1 ? own_first : own_last);
										}
										stroke_snap_data << snap_f << ",";

										stroke_centre_data << "\t{ "
										                   << std::hex << std::uppercase
										                   << "0x" << VAL(u32, &cx_f) << ", "
										                   << "0x" << VAL(u32, &cy_f)
										                   << " }," << endl;
									}
								}

								stroke_snap_data << endl;
								current_stroke_centre += 3*centre_tris.size();
							}
						}

						// A LINESTYLE2 stroke whose FILLSTYLE is a gradient
						// carries the gradient's style type (+ spread mode) and
						// its gradient/inv-matrix index instead of a colour
						// index. The 0x80000000 stroke marker stays in the top
						// bit — the shader only reads `style.x & 0xFF` (and
						// bits 8-9 for the spread), while the CPU hit test reads
						// the marker bit, so both keep working.
						u32 stroke_style_packed = 0x80000000u;
						u32 stroke_style_index = (u32) line_style.index;

						if (line_style.fill_type != 0)
						{
							stroke_style_packed |= (u32) line_style.fill_type
							                     | ((u32) line_style.fill_spread_mode << 8);
							stroke_style_packed |= (((u32) line_style.fill_interp & 1u) << 10);
							stroke_style_index = (u32) line_style.fill_index;
						}

						// T2: strokes are shader-handled (0x80000000 style, shaded
						// as solids via the color index). A morph's flag stays off,
						// as with its bitmap fills.
						if (line_style.fill_type >= FILL_BITMAP_REPEAT && !is_morph && !tris.empty())
						{
							shape_has_bitmap_fill = true;
						}

						for (Tri t : tris)
						{
							for (int j = 0; j < 3; ++j)
							{
								float x_f = (float) strokeX(t.verts[j]);
								float y_f = (float) ((double) FRAME_HEIGHT - strokeY(t.verts[j]));

								shape_data << "\t" << "{ "
										   << std::hex << std::uppercase
										   << "0x" << VAL(u32, &x_f) << ", "
										   << "0x" << VAL(u32, &y_f) << ", "
										   << "0x" << stroke_style_packed << ", ";
								putStyleIndex(line_style.fill_type, stroke_style_index);
								shape_data << " }," << endl;

								// morph_end_shape_data is indexed BY the shape_data
								// index (both the AVM2 walk's
								// Avm2ShapeGeom.morph_end_offset + k and the AVM1
								// renderer's end[v*2] read entry k of this
								// character's start-vertex run), so the two arrays
								// must be appended in lockstep. This stroke loop used
								// to append to shape_data ONLY, so a morph character
								// with a stroke run contributed N start vertices and
								// 0 end vertices, which
								//   (a) shifted every LATER morph character's
								//       morph_end_offset down by N, and
								//   (b) left the last one reading past the end of the
								//       static array —
								// a live out-of-bounds read (worst corpus case,
								// from_gnash morph_test1: vert_count 90 against a
								// morph_end_shape_data[6][2], 84 entries OOB on every
								// rendered frame). Diagnosed in
								// SWFRecomp-CC-history:SWFRecompDocs/plans/session15-fanout-reports/wave1-gfx-blur-morphratio.md
								// §3.4 cause 2 and w2-morph-legb-report.md §5.
								//
								// The end position is the stroke corner translated by
								// its source path vertex's morph delta, so the outline
								// rides the morphing fill (exact for a uniform-width
								// stroke; the residual is the start/end stroke *width*
								// difference, which neither renderer interpolates
								// today). Only a corner with no usable source vertex
								// falls back to freezing at its start position.
								if (is_morph)
								{
									float end_x_f = x_f;
									float end_y_f = y_f;
									s32 mi = t.verts[j].morph_index;

									if (mi >= 0
									    && (size_t) mi < morph_end_positions.size()
									    && (size_t) mi < morph_start_positions.size()
									    && morph_start_positions[mi].morph_index >= 0)
									{
										const Vertex& start_v = morph_start_positions[mi];
										const Vertex& end_v = morph_end_positions[mi];

										end_x_f = x_f + (float) (end_v.x - start_v.x);
										// y_f is FRAME_HEIGHT - y, so the flipped
										// delta is the negated raw delta.
										end_y_f = y_f - (float) (end_v.y - start_v.y);
									}

									morph_end_shape_data << "\t" << "{ "
														 << std::dec << std::fixed << std::setprecision(1)
														 << end_x_f << "f, "
														 << end_y_f << "f"
														 << " }," << endl;

									current_morph_end_vertex += 1;
								}
							}
						}
					}
				}

				// Fills of layers with no path past them (or every layer, for a
				// shape with no paths in its last layers) still draw.
				emit_layer_fills(UINT32_MAX);

				// A morph that starts with no area has no triangles, and nothing is
				// drawn for a character without vertices. One empty triangle keeps it.
				if (is_morph && !is_font && tris_size == 0 && !morph_start_buf.empty())
				{
					for (int j = 0; j < 3; ++j)
					{
						shape_data << "\t{ 0x0, 0x0, 0x0, 0x0 }," << endl;
						morph_end_shape_data << "\t{ 0.0f, 0.0f }," << endl;
					}
					current_morph_end_vertex += 3;
					tris_size = 1;
				}

				// Lockstep assertion for the morph tables: this character's
				// morph_end_shape_data run must be exactly as long as its
				// shape_data run, or morph_end_offset + k walks off the end.
				if (is_morph && !is_font
				    && (current_morph_end_vertex - morph_end_start_vertex) != 3 * tris_size)
				{
					fprintf(stderr,
						"Warning: morph shape %u start/end vertex table mismatch "
						"(start %zu, end %zu); morph_end_offset would read out of bounds.\n",
						(unsigned) shape_id, 3 * tris_size,
						current_morph_end_vertex - morph_end_start_vertex);
				}

				if (!is_font)
				{
					if (is_morph)
					{
						size_t morph_color_count = current_morph_end_color - morph_end_color_before;
						context.tag_main << "\t" << "tagDefineMorphShape(app_context, "
										 << std::dec
										 << charId(shape_id) << ", "
										 << to_string(3*current_tri) << ", "
										 << to_string(3*tris_size) << ", "
										 << to_string(morph_end_start_vertex) << ", "
										 << to_string(morph_color_start_saved) << ", "
										 << to_string(morph_color_count) << ", "
										 << to_string(morph_end_color_before) << ", "
										 << to_string(shape_bounds_xmin) << ", "
										 << to_string(shape_bounds_xmax) << ", "
										 << to_string(shape_bounds_ymin) << ", "
										 << to_string(shape_bounds_ymax) << ", "
										 << to_string(morph_end_bounds_xmin) << ", "
										 << to_string(morph_end_bounds_xmax) << ", "
										 << to_string(morph_end_bounds_ymin) << ", "
										 << to_string(morph_end_bounds_ymax) << ");" << endl;

						// T6: record the AVM2 morph shape geom. vert_offset/count
						// index the START verts (shape_data); morph_end_offset is the
						// parallel start index into morph_end_shape_data (1:1 with the
						// shape_data range — both were appended in lockstep above). The
						// AVM2 walk lerps start<->end per placement ratio through the
						// runtime-tris path (renderer_draw_tris / avm2_cpu_raster).
						abc::Avm2ShapeGeomRec geom;
						geom.char_id = shape_id;
						// The AVM2 morph path (ratio-lerp tris) shades solids
						// only, so a bitmap-fill morph stays undrawn (0) as before.
						geom.renderable = shape_has_bitmap_fill ? 0 : 1;
						geom.vert_offset = (uint32_t) (3 * current_tri);
						geom.vert_count = (uint32_t) (3 * tris_size);
						geom.morph_end_offset = (uint32_t) morph_end_start_vertex;
						geom.is_morph = 1;
						avm2_shape_geom.push_back(geom);
					}
					else
					{
						context.tag_main << "\t" << "tagDefineShape(app_context, CHAR_TYPE_SHAPE, " << charId(shape_id) << ", " << to_string(3*current_tri) << ", " << to_string(3*tris_size) << ", " << std::dec << to_string(shape_bounds_xmin) << ", " << to_string(shape_bounds_xmax) << ", " << to_string(shape_bounds_ymin) << ", " << to_string(shape_bounds_ymax) << ");" << endl;

						// Record the same (vert_offset, vert_count) for the AVM2
						// render walk. tag_main above populates the AVM1 Character
						// dictionary, which is not linked into the AVM2 runtime;
						// finalizeAbcEmit hands this vector to the AVM2 timeline
						// emitter instead. (Harmless for AVM1 output — consumed
						// only when a DoABC tag created the emitter.)
						abc::Avm2ShapeGeomRec geom;
						geom.char_id = shape_id;
						geom.renderable = shape_has_bitmap_fill ? 2 : 1;
						geom.vert_offset = (uint32_t) (3 * current_tri);
						geom.vert_count = (uint32_t) (3 * tris_size);
						geom.morph_end_offset = 0;
						geom.is_morph = 0;
						avm2_shape_geom.push_back(geom);
					}

					// Emit interleaved morph path data (deferred from edge parsing)
					if (is_morph && path_recording && !morph_start_buf.empty()) {
						size_t end_geo_idx = 0;
						size_t end_width_idx = 0;

						// Diagnostic mirror of the vertex-pairing assertion: the plan
						// predicts one end path entry per START geometric command.
						if (morph_plan_ok) {
							size_t start_geo = 0;
							for (auto& entry : morph_start_buf) {
								float c = entry[0];
								if (c == 5.0f || c == 2.0f || c == 3.0f || c == 4.0f) start_geo++;
							}
							if (start_geo != morph_end_geo_buf.size()) {
								fprintf(stderr,
									"Warning: morph shape %u path pairing mismatch "
									"(start %zu, end %zu); morph hit testing may be wrong.\n",
									(unsigned) shape_id, start_geo, morph_end_geo_buf.size());
							}
						}

						for (auto& entry : morph_start_buf) {
							float cmd = entry[0];
							path_data << "\t{" << std::fixed << std::setprecision(1)
							          << cmd << "f, " << entry[1] << "f, " << entry[2] << "f},\n";
							current_path_entry++;

							// For STYLE_LINE (1.5), emit morph end line width
							if (cmd == 1.5f) {
								float ew = (end_width_idx < morph_end_widths_buf.size())
								         ? morph_end_widths_buf[end_width_idx++] : entry[2];
								path_data << "\t{9.0f, 0.0f, " << ew << "f},\n";
								current_path_entry++;
							}
							// For geometric entries, emit morph end coordinates
							if (cmd == 5.0f || cmd == 2.0f || cmd == 3.0f || cmd == 4.0f) {
								if (end_geo_idx < morph_end_geo_buf.size()) {
									auto& e = morph_end_geo_buf[end_geo_idx++];
									path_data << "\t{9.0f, " << e[1] << "f, " << e[2] << "f},\n";
									current_path_entry++;
								}
							}
						}

						// One run per fill, then one per line style (morph_run_data).
						std::set<u32> used;
						u32 fill0 = 0, fill1 = 0, line = 0;
						for (auto& entry : morph_start_buf)
						{
							if (entry[0] == 1.0f) { fill0 = (u32) entry[1]; fill1 = (u32) entry[2]; }
							else if (entry[0] == 1.5f) line = (u32) entry[1];
							if (entry[0] != 2.0f && entry[0] != 4.0f) continue;
							if (fill0 != fill1) { used.insert(fill0); used.insert(fill1); }
							used.insert(0x80000000u | line);
						}
						for (u32 key : used)
						{
							const bool stroke = (key & 0x80000000u) != 0;
							const u32 id = key & 0x7FFFFFFFu;
							if (id == 0 || id > (stroke ? all_line_style_counts[0] : all_fill_style_counts[0])) continue;
							const FillStyle* f = stroke ? nullptr : &all_fill_styles[0][id - 1];
							const LineStyle* l = stroke ? &all_line_styles[0][id - 1] : nullptr;
							const size_t paint = stroke ? l->morph_paint : f->morph_paint;
							const auto at = morph_run_vertex.find(key);
							morph_run_data << "\t{ " << std::dec << 3*current_tri << "u, "
							               << (at == morph_run_vertex.end() ? 0xFFFFFFFFu : (u32) at->second) << "u, "
							               << path_start << "u, " << (current_path_entry - path_start) << "u, "
							               << (key | (shape_uses_nonzero_winding ? 0x40000000u : 0u)) << "u, "
							               << paint << "u, "
							               << (stroke ? (l->width | ((u32) l->end_width << 16)) : ((u32) f->index & 0xFFFFu)) << "u, "
							               << (stroke ? (l->start_cap | (l->end_cap << 2) | (l->line_join << 4)
							                             | ((u32) (l->miter_limit * 256.0) << 16)) : 0u) << "u, "
							               << (stroke ? ((u32) l->scale_flags | (l->fill_type >= FILL_BITMAP_REPEAT ? ((u32) l->fill_index & 0xFFFFu) << 16 : 0u)) : 0u)
							               << "u }," << endl;
							current_morph_run += 1;
						}
					}

					// Record path data offset/size for vector-path hit testing
					if (path_recording && current_path_entry > path_start) {
						if (is_morph) {
							context.tag_main << "\t" << "ng_record_morph_path("
							                 << charId(shape_id) << ", "
							                 << to_string(path_start) << ", "
							                 << to_string(current_path_entry - path_start) << ");" << endl;
						} else {
							context.tag_main << "\t" << "ng_record_char_path("
							                 << charId(shape_id) << ", "
							                 << to_string(path_start) << ", "
							                 << to_string(current_path_entry - path_start) << ");" << endl;
						}
					}
				}

				current_tri += tris_size;

				break;
			}
		}
	}

	s32 pointOrientation(const Vertex& v0, const Vertex& v1, const Vertex& point)
	{
		return (v1.x - v0.x)*(point.y - v0.y) - (point.x - v0.x)*(v1.y - v0.y);
	}
	
	bool SWF::isInShape(const Vertex& v, const Shape* shape)
	{
		const Vertex* last_outer_v = nullptr;
		
		int windingNumber = 0;
		
		for (const Vertex& outer_v : shape->verts)
		{
			if (last_outer_v == nullptr)
			{
				last_outer_v = &outer_v;
				continue;
			}
			
			if (last_outer_v->y <= v.y)
			{
				if (outer_v.y > v.y && pointOrientation(*last_outer_v, outer_v, v) > 0)
				{
					windingNumber += 1;
				}
			}
			
			else
			{
				if (outer_v.y <= v.y && pointOrientation(*last_outer_v, outer_v, v) < 0)
				{
					windingNumber -= 1;
				}
			}
			
			last_outer_v = &outer_v;
		}
		
		return windingNumber != 0;
	}
	
	void SWF::addCurvedEdge(Path* path, Vertex current, Vertex control, Vertex anchor, u32 passes, s32* morph_counter)
	{
		std::vector<Vertex> left_points;
		std::vector<Vertex> right_points;

		for (u32 i = 1; i <= passes; ++i)
		{
			float t = (float) i / passes;
			float u = 1.0f - t;

			// NOTE: the truncating cast is deliberate, not an oversight — see
			// w2-curve-subdiv-report.md §"lroundf refuted". Rounding here is the
			// more "correct" operation (truncation is a systematic -0.5 twip bias)
			// but it measurably COSTS headroom on every acid-blend-2 comparison
			// we can grade at full fidelity, and adds an outlier to output.26.
			// Amended s22 (w1-stroke-staircase-report.md §5): rounding is still
			// quantization; the real fix is KEEPING the sub-twip remainder
			// (Vertex::fx_frac/fy_frac), which addCurvedEdgeLevien does for
			// non-morph shapes. This morph-only flattener stays integer.
			s32 x = (s32) (u*u*current.x + 2*u*t*control.x + t*t*anchor.x);
			s32 y = (s32) (u*u*current.y + 2*u*t*control.y + t*t*anchor.y);

			Vertex v;
			v.x = x;
			v.y = y;
			if (morph_counter != nullptr)
			{
				v.morph_index = (*morph_counter)++;
			}

			path->verts.push_back(v);
		}
	}
	
	void SWF::processShape(Shape& shape, u32* fill_styles)
	{
		s64 signed_area = 0;
		
		Vertex last_point;
		last_point.x = shape.verts[0].x;
		last_point.y = shape.verts[0].y;
		
		shape.min.x = shape.verts[0].x;
		shape.min.y = shape.verts[0].y;
		shape.max.x = shape.verts[0].x;
		shape.max.y = shape.verts[0].y;
		
		Vertex point;
		
		for (size_t k = 1; k < shape.verts.size(); ++k)
		{
			point.x = shape.verts[k].x;
			point.y = shape.verts[k].y;
			
			signed_area += CROSS(last_point, point);
			
			last_point.x = point.x;
			last_point.y = point.y;
			
			if (shape.verts[k].x < shape.min.x)
			{
				shape.min.x = shape.verts[k].x;
			}
			
			if (shape.verts[k].y < shape.min.y)
			{
				shape.min.y = shape.verts[k].y;
			}
			
			if (shape.verts[k].x > shape.max.x)
			{
				shape.max.x = shape.verts[k].x;
			}
			
			if (shape.verts[k].y > shape.max.y)
			{
				shape.max.y = shape.verts[k].y;
			}
		}
		
		point.x = shape.verts[0].x;
		point.y = shape.verts[0].y;
		
		signed_area += CROSS(last_point, point);
		
		shape.fill_right = signed_area < 0;
		
		shape.inner_fill = fill_styles[signed_area < 0];
		
		shape.got_min_max = true;
	}
	
	void SWF::constructEdges(std::vector<Path>& paths, std::vector<Node>& nodes)
	{
		nodes.reserve(2*paths.size());
		
		for (size_t i = 0; i < nodes.capacity(); ++i)
		{
			nodes.push_back(Node());
			nodes.back().used = false;
		}
		
		for (size_t i = 0; i < paths.size(); ++i)
		{
			Node* front = &nodes[2*i];
			Node* back = &nodes[2*i + 1];
			
			front->path = &paths[i];
			back->path = &paths[i];
			
			paths[i].front = front;
			paths[i].back = back;
		}
		
		for (size_t i = 0; i < paths.size(); ++i)
		{
			if (paths[i].fill_styles[0] != 0 || paths[i].fill_styles[1] != 0)
			{
				Vertex path_start;
				path_start.x = paths[i].verts[0].x;
				path_start.y = paths[i].verts[0].y;
				
				Vertex path_end;
				path_end.x = paths[i].verts.back().x;
				path_end.y = paths[i].verts.back().y;
				
				if (path_start.x == path_end.x &&
					path_start.y == path_end.y)
				{
					paths[i].self_closed = true;
					continue;
				}
				
				Node* front = paths[i].front;
				Node* back = paths[i].back;
				
				for (size_t j = 0; j < paths.size(); ++j)
				{
					if (i == j)
					{
						continue;
					}
					
					Vertex this_path_start;
					this_path_start.x = paths[j].verts[0].x;
					this_path_start.y = paths[j].verts[0].y;
					
					if (path_end.x == this_path_start.x &&
						path_end.y == this_path_start.y)
					{
						back->neighbors.push_back(paths[j].back);
					}
					
					if (path_start.x == this_path_start.x &&
						path_start.y == this_path_start.y)
					{
						front->neighbors.push_back(paths[j].back);
					}
					
					Vertex this_path_end;
					this_path_end.x = paths[j].verts.back().x;
					this_path_end.y = paths[j].verts.back().y;
					
					if (path_end.x == this_path_end.x &&
						path_end.y == this_path_end.y)
					{
						back->neighbors.push_back(paths[j].front);
					}
					
					if (path_start.x == this_path_end.x &&
						path_start.y == this_path_end.y)
					{
						front->neighbors.push_back(paths[j].front);
					}
				}
			}
		}
	}
	
	void blockInMap(Node* node, std::unordered_map<Node*, std::vector<Node*>>& blocked_map)
	{
		for (Node* neighbor : node->neighbors)
		{
			auto& blist = blocked_map[neighbor];
			if (std::find(blist.begin(), blist.end(), node) == blist.end())
			{
				blist.push_back(node);
			}
		}
	}
	
	void unblock(Node* node, std::unordered_map<Node*, bool>& blocked, std::unordered_map<Node*, std::vector<Node*>>& blocked_map)
	{
		std::vector<Node*> stack;
		stack.push_back(node);

		while (!stack.empty())
		{
			Node* current = stack.back();
			stack.pop_back();

			if (!blocked[current]) continue;
			blocked[current] = false;

			for (Node* n : blocked_map[current])
			{
				if (blocked[n])
				{
					stack.push_back(n);
				}
			}
			blocked_map[current].clear();
		}
	}
	
	bool traverseIteration(Node* path, std::vector<Path>& path_stack, std::unordered_map<Node*, bool>& blocked, std::unordered_map<Node*, std::vector<Node*>>& blocked_map, std::vector<std::vector<Path>>& closed_paths, size_t& iterations, size_t max_iterations, size_t max_cycles);

	// johnson() exit conditions: hit iteration cap OR closed-path cap.
	// Both halt new cycle discovery. The cycle-expansion loop in interpretShape
	// has its own cap that uses closed_paths.size() as the trigger.
	static inline bool johnsonShouldBail(size_t iterations, size_t max_iterations,
	                                     size_t closed_paths_size, size_t max_cycles)
	{
		return iterations >= max_iterations || closed_paths_size >= max_cycles;
	}

	bool detectCycle(Node* node, std::vector<Path>& path_stack, std::unordered_map<Node*, bool>& blocked, std::unordered_map<Node*, std::vector<Node*>>& blocked_map, std::vector<std::vector<Path>>& closed_paths, size_t& iterations, size_t max_iterations, size_t max_cycles)
	{
		if (johnsonShouldBail(iterations, max_iterations, closed_paths.size(), max_cycles)) return false;

		if (node == path_stack[0].front || node == path_stack[0].back)
		{
			std::vector<Path> cycle;

			for (size_t i = 0; i < path_stack.size(); ++i)
			{
				cycle.push_back(path_stack[i]);
			}

			closed_paths.push_back(cycle);

			return true;
		}

		if (blocked[node])
		{
			return false;
		}

		return traverseIteration(node, path_stack, blocked, blocked_map, closed_paths, iterations, max_iterations, max_cycles);
	}

	bool traverseIteration(Node* node, std::vector<Path>& path_stack, std::unordered_map<Node*, bool>& blocked, std::unordered_map<Node*, std::vector<Node*>>& blocked_map, std::vector<std::vector<Path>>& closed_paths, size_t& iterations, size_t max_iterations, size_t max_cycles)
	{
		++iterations;
		if (johnsonShouldBail(iterations, max_iterations, closed_paths.size(), max_cycles)) return false;

		path_stack.push_back(*node->path);

		path_stack.back().backward = node == node->path->front;

		blocked[node] = true;

		bool cycle_found = false;

		for (Node* neighbor : node->neighbors)
		{
			if (neighbor->used)
			{
				continue;
			}

			cycle_found |= detectCycle(neighbor, path_stack, blocked, blocked_map, closed_paths, iterations, max_iterations, max_cycles);

			if (johnsonShouldBail(iterations, max_iterations, closed_paths.size(), max_cycles)) break;
		}

		path_stack.pop_back();

		if (cycle_found)
		{
			unblock(node, blocked, blocked_map);
			return true;
		}

		blockInMap(node, blocked_map);

		return false;
	}

	void SWF::johnson(std::vector<Node>& nodes, std::vector<Path>& path_stack, std::unordered_map<Node*, bool>& blocked, std::unordered_map<Node*, std::vector<Node*>>& blocked_map, std::vector<std::vector<Path>>& closed_paths, size_t max_iterations, size_t max_cycles)
	{
		size_t iterations = 0;

		for (Node& n : nodes)
		{
			if (iterations >= max_iterations)
			{
				fprintf(stderr, "Warning: johnson cycle detection exceeded %zu iterations, skipping remaining nodes\n", max_iterations);
				break;
			}
			if (closed_paths.size() >= max_cycles)
			{
				fprintf(stderr, "Warning: johnson cycle detection exceeded %zu cycles, skipping remaining nodes\n", max_cycles);
				break;
			}

			blocked.clear();
			blocked_map.clear();

			traverseIteration(&n, path_stack, blocked, blocked_map, closed_paths, iterations, max_iterations, max_cycles);
			n.used = true;
		}
	}
	
	void SWF::fillShape(Shape& shape, std::vector<Tri>& tris)
	{
		std::vector<std::vector<std::array<Coord, 2>>> polygon;
		std::vector<std::array<Coord, 2>> shape_array;
		std::array<Coord, 2> array;

		std::vector<std::array<Coord, 2>> all_points;
		std::vector<s32> all_morph_indices;

		for (const Vertex& v : shape.verts)
		{
			array[0] = v.x;
			array[1] = v.y;

			shape_array.push_back(array);

			all_points.push_back(array);
			all_morph_indices.push_back(v.morph_index);
		}

		polygon.push_back(shape_array);

		for (const Shape* h : shape.holes)
		{
			shape_array.clear();

			for (const Vertex& v : h->verts)
			{
				array[0] = v.x;
				array[1] = v.y;

				shape_array.push_back(array);

				all_points.push_back(array);
				all_morph_indices.push_back(v.morph_index);
			}

			polygon.push_back(shape_array);
		}

		std::vector<N> indices = mapbox::earcut<N>(polygon);

		Tri t;

		for (size_t i = 0; i < indices.size(); ++i)
		{
			size_t tri_index = i % 3;

			t.verts[tri_index].x = all_points[indices[i]][0];
			t.verts[tri_index].y = all_points[indices[i]][1];
			t.verts[tri_index].morph_index = all_morph_indices[indices[i]];

			if (tri_index == 2)
			{
				tris.push_back(t);
			}
		}
	}
	
	// LINESTYLE2 join geometry. `join_style` is the SWF code (0 round, 1 bevel,
	// 2 miter) and `miter_limit` the FIXED8 MiterLimitFactor. Ruffle maps these
	// onto lyon (render/src/tessellator.rs): Round -> LineJoin::Round,
	// Bevel -> LineJoin::Bevel, Miter(limit) -> LineJoin::MiterClip with
	// with_miter_limit(limit), falling back to Bevel below lyon's
	// StrokeOptions::MINIMUM_MITER_LIMIT (1.0).
	//
	// Every shape older than DefineShape4 keeps join_style 0, for which this is
	// bit-for-bit the historical round fan.
	void drawLineJoin(const Vertex& a, const Vertex& b, const Vertex& c, double halfwidth,
	                  u8 join_style, double miter_limit, std::vector<Tri>& tris,
	                  double offset_scale = 1.0)
	{
		// `offset_scale` multiplies every offset from the source path vertex,
		// while the arc segment count keeps the unscaled `halfwidth`. 0
		// collapses each synthesised vertex onto the path vertex it was offset
		// from: that is how the stroke emission recovers the centreline.
		const double arc_halfwidth = halfwidth;
		halfwidth *= offset_scale;

		const double bx = strokeX(b), by = strokeY(b);

		Vertex2d vec_a_b;
		vec_a_b.x = bx - strokeX(a);
		vec_a_b.y = by - strokeY(a);
		
		Vertex2d vec_b_c;
		vec_b_c.x = strokeX(c) - bx;
		vec_b_c.y = strokeY(c) - by;
		
		double cross = CROSS(vec_a_b, vec_b_c);
		
		double offset = (cross < 0) ? M_PI/2 : -M_PI/2;
		
		double angle_a_b = atan2(vec_a_b.y, vec_a_b.x) + offset;
		double angle_b_c = atan2(vec_b_c.y, vec_b_c.x) + offset;
		
		int num_midpoints = 5;

		// `offset` already picks the OUTER side of the turn, so the join arc is
		// always the one of magnitude <= pi. Sorting the two raw angles is only
		// equivalent to that while they stay on the same branch of atan2: both
		// live in (-3pi/2, 3pi/2], so a corner whose two outward normals
		// straddle the branch cut yields |angle_b_c - angle_a_b| > pi and the
		// min/max sweep traces the REFLEX arc instead. That paints a redundant
		// disc on the inside of the corner and leaves the outer quadrant of the
		// join uncovered — a sub-pixel notch at every affected corner. Unwrap
		// the second angle onto the same branch first; when |diff| <= pi this
		// is a bit-for-bit no-op, so only the wrapped corners move.
		double angle_b_c_unwrapped = angle_b_c;
		double angle_diff = angle_b_c - angle_a_b;

		if (angle_diff > M_PI)
		{
			angle_b_c_unwrapped = angle_b_c - 2.0*M_PI;
		}

		else if (angle_diff < -M_PI)
		{
			angle_b_c_unwrapped = angle_b_c + 2.0*M_PI;
		}

		double start_angle = (angle_a_b < angle_b_c_unwrapped) ? angle_a_b : angle_b_c_unwrapped;
		double end_angle = (angle_a_b < angle_b_c_unwrapped) ? angle_b_c_unwrapped : angle_a_b;

		double angle_delta = (end_angle - start_angle)/num_midpoints;

		// Every vertex this join synthesises is a fixed offset from the SOURCE
		// path vertex `b`, so it inherits b's morph_index: a morph stroke then
		// rides the morphing outline instead of freezing at the start shape
		// (see the stroke arm of interpretShape's morph emission).
		//
		// The two OUTER offset corners of the corner are shared by all three
		// join styles; only what is drawn between them differs.
		Vertex p_start = strokeVertex(bx + halfwidth*cos(start_angle), by + halfwidth*sin(start_angle), b.morph_index);
		Vertex p_end = strokeVertex(bx + halfwidth*cos(end_angle), by + halfwidth*sin(end_angle), b.morph_index);

		Tri t;
		t.verts[0] = b;

		if (join_style != 0)
		{
			if (join_style == 2)
			{
				// lyon's miter normal m = (n0 + n1)/(1 + n0.n1), expressed in
				// half-width units, whose length is 1/cos(theta/2). `angle_a_b`
				// and `angle_b_c` already carry the +-pi/2 outward offset, so
				// their cos/sin ARE the two unit normals. lyon clips the tip
				// when |m| > 2*miter_limit (stroke.rs miter_limit_is_exceeded),
				// and refuses a miter below MINIMUM_MITER_LIMIT (1.0).
				double n0x = cos(angle_a_b), n0y = sin(angle_a_b);
				double n1x = cos(angle_b_c), n1y = sin(angle_b_c);
				double den = 1.0 + n0x*n1x + n0y*n1y;

				if (miter_limit >= 1.0 && den > 1e-6)
				{
					double mx = (n0x + n1x)/den;
					double my = (n0y + n1y)/den;

					if (mx*mx + my*my <= 4.0*miter_limit*miter_limit)
					{
						Vertex m_point = strokeVertex(bx + halfwidth*mx, by + halfwidth*my, b.morph_index);

						t.verts[1] = p_start;
						t.verts[2] = m_point;

						tris.push_back(t);

						t.verts[1] = m_point;
						t.verts[2] = p_end;

						tris.push_back(t);

						return;
					}
				}
			}

			// Bevel: the flat chord between the two offset corners. This is
			// also where a miter past its limit lands. lyon would draw the
			// CLIPPED wedge there instead of the chord; the two differ only on
			// corners sharper than the limit, and no corpus SWF declaring a
			// miter join has one (see the report's LINESTYLE2 scan).
			t.verts[1] = p_start;
			t.verts[2] = p_end;

			tris.push_back(t);

			return;
		}

		Vertex last_point = p_start;

		const int join_segments = strokeArcSegments(arc_halfwidth, end_angle - start_angle);
		angle_delta = (end_angle - start_angle)/join_segments;

		for (int k = 1; k < join_segments; ++k)
		{
			const double current_angle = start_angle + k*angle_delta;

			t.verts[1] = last_point;

			t.verts[2] = strokeVertex(bx + halfwidth*cos(current_angle), by + halfwidth*sin(current_angle), b.morph_index);

			tris.push_back(t);

			last_point = t.verts[2];
		}

		t.verts[1] = last_point;
		t.verts[2] = p_end;

		tris.push_back(t);
	}

	// LINESTYLE2 cap geometry (`cap_style`: 0 round, 1 none/butt, 2 square).
	// `a` is the path END being capped and `b` its inward neighbour, so
	// `angle_a_b` points INTO the stroke and the cap lives on -that direction.
	void drawLineCap(const Vertex& a, const Vertex& b, double halfwidth, u8 cap_style,
	                 std::vector<Tri>& tris, double offset_scale = 1.0)
	{
		// `offset_scale`: see drawLineJoin.
		const double arc_halfwidth = halfwidth;
		halfwidth *= offset_scale;

		// lyon's LineCap::Butt emits no geometry at all: the stroke simply ends
		// on the offset chord the segment quad already covers.
		if (cap_style == 1)
		{
			return;
		}

		const double ax = strokeX(a), ay = strokeY(a);

		Vertex2d vec_a_b;
		vec_a_b.x = strokeX(b) - ax;
		vec_a_b.y = strokeY(b) - ay;

		double angle_a_b = atan2(vec_a_b.y, vec_a_b.x);

		int num_midpoints = 5;

		double start_angle = angle_a_b + M_PI/2.0;
		double end_angle = start_angle + M_PI;

		double angle_delta = (end_angle - start_angle)/num_midpoints;

		// As in drawLineJoin: the cap fan is a fixed offset from the source path
		// vertex `a`, so it inherits a's morph_index.
		double px_start = ax + halfwidth*cos(start_angle);
		double py_start = ay + halfwidth*sin(start_angle);
		double px_end = ax + halfwidth*cos(end_angle);
		double py_end = ay + halfwidth*sin(end_angle);

		Vertex p_start = strokeVertex(px_start, py_start, a.morph_index);
		Vertex p_end = strokeVertex(px_end, py_end, a.morph_index);

		if (cap_style == 2)
		{
			// Square: extrude both offset corners by half the width along the
			// OUTWARD tangent, the quad lyon's LineCap::Square emits.
			double ux = cos(angle_a_b), uy = sin(angle_a_b);

			Vertex s_start = strokeVertex(px_start - halfwidth*ux, py_start - halfwidth*uy, a.morph_index);
			Vertex s_end = strokeVertex(px_end - halfwidth*ux, py_end - halfwidth*uy, a.morph_index);

			Tri sq;
			sq.verts[0] = p_start;
			sq.verts[1] = p_end;
			sq.verts[2] = s_end;

			tris.push_back(sq);

			sq.verts[1] = s_end;
			sq.verts[2] = s_start;

			tris.push_back(sq);

			return;
		}

		Vertex last_point = p_start;

		Tri t;
		t.verts[0] = a;

		const int cap_segments = strokeArcSegments(arc_halfwidth, end_angle - start_angle);
		angle_delta = (end_angle - start_angle)/cap_segments;

		for (int k = 1; k < cap_segments; ++k)
		{
			const double current_angle = start_angle + k*angle_delta;

			t.verts[1] = last_point;

			t.verts[2] = strokeVertex(ax + halfwidth*cos(current_angle), ay + halfwidth*sin(current_angle), a.morph_index);

			tris.push_back(t);

			last_point = t.verts[2];
		}

		t.verts[1] = last_point;
		t.verts[2] = p_end;

		tris.push_back(t);
	}

	// lyon_tessellation 1.0.15 stroke join model (the tessellator Ruffle
	// strokes with, render/src/tessellator.rs). Each edge is a quad between
	// per-vertex SIDE POINTS, and a join's side points are lyon's:
	//  - a vertex inside a flattened curve (`flattened_step`): ONE miter vertex
	//    on each side, position +- normal*hw, no join geometry;
	//  - a vertex joining two SWF edges (`compute_join_side_positions_fixed_
	//    width`): the inner (back) side is the single miter vertex, the outer
	//    (front) side keeps both perpendicular offsets, joined by the interior
	//    triangle plus the round arc / bevel; an unclipped miter puts a single
	//    vertex on both sides; a sharp fold falls back to the old overlapping
	//    quads + fan.
	// The previous builder overlapped two perpendicular-offset quads at every
	// vertex, so the inner side of each join bulged by a sliver past lyon's
	// miter point: invisible except on exact pixel-centre ties, which at
	// quality = "low" flip whole pixels (doubleAndRegister (106,23)).
	// Computed in y-down (lyon's frame) so the edge diagonal and the side
	// choice mirror lyon's; a Levien point is recognised by its nonzero
	// sub-twip remainder (SWF anchors are whole twips).
	namespace
	{
		struct LyonSide
		{
			double prev_x, prev_y, next_x, next_y;
		};
	}

	bool SWF::drawLinesLyon(const Path& path, const LineStyle& style, std::vector<Tri>& tris,
	                        double offset_scale, std::vector<u8>* seam_owner)
	{
		u16 width = style.width;
		const u8 join_style = style.line_join;
		const double miter_limit = style.miter_limit;

		// A line of width 0 is 1 px wide too (Ruffle's max(1.0); FP32 LOW:
		// regression/lowq_sample_point_probe).
		if (width < 20)
		{
			width = 20;
		}

		const size_t n = path.verts.size();
		if (n < 2)
		{
			return false;
		}

		const double hw = width/2.0;
		const double ohw = hw*offset_scale;
		const bool loop = n > 2 && path.verts.back().x == path.verts[0].x
		                  && path.verts.back().y == path.verts[0].y
		                  && path.verts.back().fx_frac == path.verts[0].fx_frac
		                  && path.verts.back().fy_frac == path.verts[0].fy_frac;
		// s29 n-seam-caps: Flash CAPS a closed contour's seam, it never joins
		// it (n-join-disc §1.3). Measured with round caps + round joins, where
		// the unsnapped geometry is the same either way; other styles keep the
		// join. The seam then strokes as an open path's two ends.
		const bool seam_caps = loop && seam_owner != nullptr && join_style == 0
		                       && style.start_cap == 0 && style.end_cap == 0;
		const bool closed = loop && !seam_caps;

		// y-down positions
		std::vector<double> px(n), py(n);
		for (size_t i = 0; i < n; ++i)
		{
			px[i] = strokeX(path.verts[i]);
			py[i] = -strokeY(path.verts[i]);
		}

		// Edge k = verts[k] -> verts[k+1]; reject zero-length edges (fall back).
		const size_t ne = n - 1;
		std::vector<double> tx(ne), ty(ne), len(ne);
		for (size_t k = 0; k < ne; ++k)
		{
			double dx = px[k + 1] - px[k], dy = py[k + 1] - py[k];
			double l = sqrt(dx*dx + dy*dy);
			if (!(l > 0.0))
			{
				return false;
			}
			tx[k] = dx/l; ty[k] = dy/l; len[k] = l;
		}

		// side points (y-down), index 0 = POSITIVE, 1 = NEGATIVE
		std::vector<LyonSide> sp[2];
		sp[0].resize(n); sp[1].resize(n);
		std::vector<u8> join_kind(n, 0);   // 0 none/end, 1 curve, 2 edge join, 3 fold
		std::vector<int> front_side(n, 0);
		std::vector<u8> front_single(n, 0);

		auto setPerp = [&](size_t i, long prev_e, long next_e)
		{
			for (int s = 0; s < 2; ++s)
			{
				const double sg = s == 0 ? 1.0 : -1.0;
				size_t pe = prev_e >= 0 ? (size_t) prev_e : (size_t) next_e;
				size_t ne_ = next_e >= 0 ? (size_t) next_e : (size_t) prev_e;
				sp[s][i].prev_x = px[i] + sg*(-ty[pe])*ohw;
				sp[s][i].prev_y = py[i] + sg*(tx[pe])*ohw;
				sp[s][i].next_x = px[i] + sg*(-ty[ne_])*ohw;
				sp[s][i].next_y = py[i] + sg*(tx[ne_])*ohw;
			}
		};

		const size_t last_join = closed ? n - 1 : n - 1;
		for (size_t i = 0; i < n; ++i)
		{
			long pe, nx_e;
			if (i == 0)
			{
				pe = closed ? (long) ne - 1 : -1;
				nx_e = 0;
			}
			else if (i == n - 1)
			{
				pe = (long) ne - 1;
				nx_e = -1;
			}
			else
			{
				pe = (long) i - 1;
				nx_e = (long) i;
			}
			setPerp(i, pe, nx_e);
			if (pe < 0 || nx_e < 0 || (closed && i == n - 1))
			{
				continue;
			}
			(void) last_join;

			const double t0x = tx[pe], t0y = ty[pe], t1x = tx[nx_e], t1y = ty[nx_e];
			// lyon math_utils::compute_normal
			double nmx, nmy;
			{
				const double n1x = -t0y, n1y = t0x;
				double vx = t0x + t1x, vy = t0y + t1y;
				if (vx*vx + vy*vy < 1e-4)
				{
					nmx = 0.0; nmy = 0.0;
				}
				else
				{
					double l = sqrt(vx*vx + vy*vy);
					double tgx = vx/l, tgy = vy/l;
					double nx_ = -tgy, ny_ = tgx;
					double inv_len = nx_*n1x + ny_*n1y;
					if (fabs(inv_len) < 1e-4)
					{
						nmx = n1x; nmy = n1y;
					}
					else
					{
						nmx = nx_/inv_len; nmy = ny_/inv_len;
					}
				}
			}

			const Vertex& v = path.verts[i];
			const bool curve_interior = (v.fx_frac != 0 || v.fy_frac != 0);

			if (curve_interior)
			{
				join_kind[i] = 1;
				for (int s = 0; s < 2; ++s)
				{
					const double sg = s == 0 ? 1.0 : -1.0;
					double mx = px[i] + sg*nmx*ohw, my = py[i] + sg*nmy*ohw;
					sp[s][i] = { mx, my, mx, my };
				}
				continue;
			}

			const double cross = t0x*t1y - t0y*t1x;
			const int front = cross >= 0.0 ? 1 : 0;
			const int back = 1 - front;
			const double fsg = front == 0 ? 1.0 : -1.0;
			const double fnx = fsg*nmx, fny = fsg*nmy;
			const bool unclipped_miter = join_style == 2 && miter_limit >= 1.0
			                             && !(fnx*fnx + fny*fny > miter_limit*miter_limit*4.0);
			bool fold = false;
			if (!unclipped_miter && (t1x*t0x + t1y*t0y) < 0.0)
			{
				const double ex = fnx*hw, ey = fny*hw;
				double d_next = ex*(-t1x) + ey*(-t1y) - len[nx_e];
				double d_prev = ex*t0x + ey*t0y - len[pe];
				if (std::min(d_next, d_prev) > 0.0 || (nmx*nmx + nmy*nmy) < 1e-5)
				{
					fold = true;
				}
			}
			if (fold)
			{
				join_kind[i] = 3;
				continue;
			}
			join_kind[i] = 2;
			front_side[i] = front;
			{
				const double bsg = back == 0 ? 1.0 : -1.0;
				double mx = px[i] + bsg*nmx*ohw, my = py[i] + bsg*nmy*ohw;
				sp[back][i] = { mx, my, mx, my };
			}
			if (unclipped_miter)
			{
				double mx = px[i] + fsg*nmx*ohw, my = py[i] + fsg*nmy*ohw;
				sp[front][i] = { mx, my, mx, my };
				front_single[i] = 1;
			}
		}
		if (closed)
		{
			sp[0][n - 1] = sp[0][0];
			sp[1][n - 1] = sp[1][0];
		}

		auto V = [&](double x, double y, const Vertex& src) -> Vertex
		{
			return strokeVertex(x, -y, src.morph_index);
		};

		const size_t tris0 = tris.size();
		// Edges (lyon add_edge_triangles): (p0_neg, p0_pos, p1_pos), (p0_neg, p1_pos, p1_neg)
		for (size_t k = 0; k < ne; ++k)
		{
			const Vertex& a = path.verts[k];
			const Vertex& b = path.verts[k + 1];
			Vertex p0_pos = V(sp[0][k].next_x, sp[0][k].next_y, a);
			Vertex p0_neg = V(sp[1][k].next_x, sp[1][k].next_y, a);
			Vertex p1_pos = V(sp[0][k + 1].prev_x, sp[0][k + 1].prev_y, b);
			Vertex p1_neg = V(sp[1][k + 1].prev_x, sp[1][k + 1].prev_y, b);
			Tri t;
			t.verts[0] = p0_neg; t.verts[1] = p0_pos; t.verts[2] = p1_pos;
			tris.push_back(t);
			t.verts[0] = p0_neg; t.verts[1] = p1_pos; t.verts[2] = p1_neg;
			tris.push_back(t);
		}

		// Joins
		for (size_t i = 0; i < n; ++i)
		{
			if (closed && i == n - 1)
			{
				continue;
			}
			if (join_kind[i] == 3)
			{
				const Vertex& a = path.verts[i == 0 ? n - 2 : i - 1];
				const Vertex& c = path.verts[i + 1];
				drawLineJoin(a, path.verts[i], c, hw, join_style, miter_limit, tris, offset_scale);
				continue;
			}
			if (join_kind[i] != 2 || front_single[i])
			{
				continue;
			}
			const Vertex& b = path.verts[i];
			const int f = front_side[i];
			const int bk = 1 - f;
			Vertex fp = V(sp[f][i].prev_x, sp[f][i].prev_y, b);
			Vertex fn_ = V(sp[f][i].next_x, sp[f][i].next_y, b);
			Vertex bs = V(sp[bk][i].prev_x, sp[bk][i].prev_y, b);
			Tri t;
			t.verts[0] = bs; t.verts[1] = fp; t.verts[2] = fn_;
			tris.push_back(t);
			if (join_style == 0)
			{
				// Angles from the unit side normals (not the offset points), so
				// the offset_scale = 0 centre pass keeps the same arc count.
				const size_t pe_i = (i == 0) ? ne - 1 : i - 1;
				const size_t ne_i = i;
				const double sgf = f == 0 ? 1.0 : -1.0;
				double a0 = atan2(sgf*tx[pe_i], sgf*(-ty[pe_i]));
				double a1 = atan2(sgf*tx[ne_i], sgf*(-ty[ne_i]));
				double d = a1 - a0;
				while (d > M_PI) d -= 2.0*M_PI;
				while (d < -M_PI) d += 2.0*M_PI;
				const int segs = strokeArcSegments(hw, fabs(d));
				Vertex last = fp;
				for (int s = 1; s < segs; ++s)
				{
					double ang = a0 + d*s/segs;
					Vertex m = V(px[i] + ohw*cos(ang), py[i] + ohw*sin(ang), b);
					t.verts[0] = fp; t.verts[1] = last; t.verts[2] = m;
					if (s > 1) tris.push_back(t);
					last = m;
				}
				if (segs > 1)
				{
					t.verts[0] = fp; t.verts[1] = last; t.verts[2] = fn_;
					tris.push_back(t);
				}
			}
		}

		const size_t tris_caps = tris.size();
		size_t tris_cap2 = tris_caps;
		if (!closed)
		{
			drawLineCap(path.verts[0], path.verts[1], hw, style.start_cap, tris, offset_scale);
			tris_cap2 = tris.size();
			drawLineCap(path.verts.back(), path.verts[n - 2], hw, style.end_cap, tris, offset_scale);
		}
		if (seam_owner != nullptr)
		{
			seam_owner->resize(tris.size(), 0);
			if (seam_caps)
			{
				for (size_t q = tris0; q < tris.size(); ++q)
				{
					const size_t r = q - tris0;
					u8 o = 0;
					if (q >= tris_cap2) o = 2;
					else if (q >= tris_caps) o = 1;
					else if (r < 2) o = 1;
					else if (r >= 2*(ne - 1) && r < 2*ne) o = 2;
					(*seam_owner)[q] = o;
				}
			}
		}
		return true;
	}

	void SWF::drawLines(const Path& path, const LineStyle& style, std::vector<Tri>& tris,
	                    double offset_scale, std::vector<u8>* seam_owner)
	{
		u16 width = style.width;

		// lyon's join model (Ruffle tessellates strokes with lyon); the
		// per-segment quad builder below remains the fallback for lyon
		// "fold" joins and degenerate edges.
		{
			std::vector<Tri> lyon_tris;
			std::vector<u8> lyon_owner;
			if (drawLinesLyon(path, style, lyon_tris, offset_scale,
			                  seam_owner != nullptr ? &lyon_owner : nullptr))
			{
				tris.insert(tris.end(), lyon_tris.begin(), lyon_tris.end());
				if (seam_owner != nullptr)
				{
					seam_owner->insert(seam_owner->end(), lyon_owner.begin(), lyon_owner.end());
				}
				return;
			}
		}
		// The fallback builder joins the seam: no seam-cap tris.
		struct SeamOwnerPad
		{
			std::vector<u8>* o; const std::vector<Tri>& t;
			~SeamOwnerPad() { if (o != nullptr) o->resize(t.size(), 0); }
		} seam_owner_pad { seam_owner, tris };

		// LINESTYLE2 cap/join words. Pre-v4 shapes leave these at 0, which is
		// the round-everything geometry this builder has always drawn.
		const u8 join_style = style.line_join;
		const double miter_limit = style.miter_limit;

		if (width < 20)
		{
			width = 20;
		}
		
		double halfwidth = width/2.0;
		const double off_hw = halfwidth*offset_scale;
		
		Vertex last_v = path.verts[0];
		
		for (size_t i = 1; i < path.verts.size(); ++i)
		{
			const Vertex& v = path.verts[i];
			
			Tri t;
			
			const double lx = strokeX(last_v), ly = strokeY(last_v);
			const double vx = strokeX(v), vy = strokeY(v);
			double angle = atan2(vy - ly, vx - lx) - M_PI/2.0;
			
			if (i > 1)
			{
				const Vertex& last_last_v = path.verts[i - 2];
				
				drawLineJoin(last_last_v, last_v, v, halfwidth, join_style, miter_limit, tris, offset_scale);
			}
			
			// Each offset corner inherits the morph_index of the source path
			// vertex it was offset from (see drawLineJoin).
			t.verts[0] = strokeVertex(lx + off_hw*cos(angle), ly + off_hw*sin(angle), last_v.morph_index);
			t.verts[2] = strokeVertex(vx + off_hw*cos(angle), vy + off_hw*sin(angle), v.morph_index);

			angle += M_PI;

			t.verts[1] = strokeVertex(lx + off_hw*cos(angle), ly + off_hw*sin(angle), last_v.morph_index);

			tris.push_back(t);

			t.verts[0] = strokeVertex(vx + off_hw*cos(angle), vy + off_hw*sin(angle), v.morph_index);

			tris.push_back(t);
			
			last_v = v;
		}
		
		if (path.verts.size() > 2 &&
			path.verts.back().x == path.verts[0].x &&
			path.verts.back().y == path.verts[0].y)
		{
			const Vertex& a = path.verts[path.verts.size() - 2];
			const Vertex& b = path.verts[0];
			const Vertex& c = path.verts[1];
			
			drawLineJoin(a, b, c, halfwidth, join_style, miter_limit, tris, offset_scale);
		}

		else
		{
			// verts[0] is the path START (StartCapStyle), verts.back() its END
			// (EndCapStyle) — lyon caps the two ends independently too.
			drawLineCap(path.verts[0], path.verts[1], halfwidth, style.start_cap, tris, offset_scale);
			drawLineCap(path.verts.back(), path.verts[path.verts.size() - 2], halfwidth,
			            style.end_cap, tris, offset_scale);
		}
	}
};