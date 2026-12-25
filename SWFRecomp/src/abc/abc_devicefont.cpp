// Device fonts declared in a Ruffle test.toml -> generated Avm2FontData rows.
// See include/abc/abc_devicefont.hpp for why this lives in the recompiler.

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <strings.h>
#include <unistd.h>
#include <iterator>
#include <map>
#include <string>
#include <vector>

#include <toml++/toml.hpp>
#include <stb_truetype.h>

#include <abc/abc_cff_hints.hpp>
#include <abc/abc_devicefont.hpp>
#include <abc/abc_glyph_flatten.hpp>

namespace SWFRecomp
{
namespace abc
{

namespace
{

struct KernPair
{
	uint16_t left, right;
	int16_t value;
};

struct DeviceFaceDef
{
	std::string key;      // the `[fonts.KEY]` table name (font_sorts refers to it)
	std::string family;
	bool bold = false, italic = false;
	uint16_t em_square = 1000;
	int32_t ascent = 0, descent = 0, leading = 0;  // font units, descent positive
	std::vector<uint16_t> codes;
	std::vector<int32_t> advances;
	std::vector<KernPair> kerns;
	std::vector<uint32_t> fallback;  // indices into the emitted device table
	// Outline-only face with a NULL name (the with_default_font Noto, see
	// appendDefaultFontOutlines): invisible to every by-name device lookup.
	bool hidden = false;
	// Flattened glyph outlines in the face's own font units, y NEGATED
	// (Ruffle font_face.rs GlyphToDrawing emits `-y`), indexed exactly like
	// `codes`/`advances` (see appendGlyphOutline). Flattened points are f32
	// and unrounded, as in Ruffle (abc_glyph_flatten.hpp glyphQuadSample).
	std::vector<float> glyph_pts;               // x,y pairs
	std::vector<uint32_t> glyph_pt_start;       // nglyphs+1
	std::vector<uint32_t> glyph_contour_ends;   // absolute pair indices
	std::vector<uint32_t> glyph_contour_start;  // nglyphs+1
	// Glyphs without a code (the ligatures of a DefineFont4 face): their
	// outlines and advances follow those of `codes`, in this order.
	std::vector<int> extra_glyphs;
	std::vector<int> glyph_ids;                 // the font's glyph of every outline
};

// --- glyph outlines ---------------------------------------------------------
// Ruffle builds a device glyph as a flash Drawing straight from the TTF
// outline (core/src/font/font_face.rs `GlyphToDrawing`): every move/line
// point and every quadratic control/anchor is TRUNCATED to an integer
// (`x as i32`, `-y as i32` — y negated), read as twips, and the Drawing is
// then tessellated like any glyph shape: lyon's Levien flattening at
// FillOptions::DEFAULT_TOLERANCE (0.1 px = 2.0 units, since a glyph
// coordinate is one twip at scale 1), NonZero fill. The embedded-font
// pipeline (abc_timeline.cpp parseGlyphShape) does the same flattening on
// DefineFont2/3 shapes, so both share abc_glyph_flatten.hpp and the runtime
// consumes the result through the same Avm2FontData outline arrays.

// Accumulates one glyph's contours into fd in the runtime's layout.
struct OutlineSink
{
	DeviceFaceDef& fd;
	std::vector<float> cur;    // x,y pairs of the open contour
	int32_t px = 0, py = 0;    // pen, already truncated + y-negated

	explicit OutlineSink(DeviceFaceDef& f) : fd(f) {}

	// Ruffle's truncation of a ttf_parser coordinate (y already negated).
	static int32_t tw(double v) { return (int32_t) v; }

	void flush()
	{
		if (cur.size() >= 6)  // a fillable contour needs >= 3 points
		{
			fd.glyph_pts.insert(fd.glyph_pts.end(), cur.begin(), cur.end());
			fd.glyph_contour_ends.push_back((uint32_t) (fd.glyph_pts.size() / 2));
		}
		cur.clear();
	}
	void start()
	{
		if (cur.empty()) { cur.push_back((float) px); cur.push_back((float) py); }
	}
	void moveTo(double x, double y)
	{
		flush();
		px = tw(x);
		py = tw(-y);
	}
	void lineTo(double x, double y)
	{
		start();
		px = tw(x);
		py = tw(-y);
		cur.push_back((float) px);
		cur.push_back((float) py);
	}
	void quadTo(double cxf, double cyf, double axf, double ayf)
	{
		start();
		// Flatten the TRUNCATED curve (Ruffle truncates before lyon sees it);
		// the flattened points stay f32, exactly as the embedded-glyph path.
		float x0 = (float) px, y0 = (float) py;
		float cx = (float) tw(cxf), cy = (float) tw(-cyf);
		float ax = (float) tw(axf), ay = (float) tw(-ayf);
		GlyphLevienParams lp = glyphLevienInit(x0, y0, cx, cy, ax, ay,
		                                       GLYPH_LEVIEN_TOL);
		for (uint32_t k = 1; k < lp.count; k++)
		{
			float qx, qy;
			glyphQuadSample(x0, y0, cx, cy, ax, ay, glyphLevienT(lp, k),
			                &qx, &qy);
			cur.push_back(qx);
			cur.push_back(qy);
		}
		cur.push_back(ax);
		cur.push_back(ay);
		px = tw(axf);
		py = tw(-ayf);
	}
	void cubicTo(double c1xf, double c1yf, double c2xf, double c2yf,
	             double axf, double ayf)
	{
		// CFF faces only (TrueType outlines are quadratic). Split the
		// truncated cubic into quadratics at the midpoint-of-thirds and reuse
		// the Levien flattener; exact lyon cubic parity is not attempted
		// (no corpus test declares a CFF device face).
		start();
		double x0 = px, y0 = py;
		double c1x = tw(c1xf), c1y = tw(-c1yf);
		double c2x = tw(c2xf), c2y = tw(-c2yf);
		double ax = tw(axf), ay = tw(-ayf);
		const int N = 8;
		double lx = x0, ly = y0;
		for (int k = 1; k <= N; k++)
		{
			double t0 = (double) (k - 1) / N, t1 = (double) k / N;
			auto bez = [&](double t, double* ox, double* oy) {
				double u = 1.0 - t;
				*ox = u*u*u*x0 + 3.0*u*u*t*c1x + 3.0*u*t*t*c2x + t*t*t*ax;
				*oy = u*u*u*y0 + 3.0*u*u*t*c1y + 3.0*u*t*t*c2y + t*t*t*ay;
			};
			double ex, ey, mx, my;
			bez(t1, &ex, &ey);
			bez(0.5 * (t0 + t1), &mx, &my);
			// Quadratic through (lx,ly), (mx,my) at t=.5, (ex,ey).
			double qcx = 2.0 * mx - 0.5 * (lx + ex);
			double qcy = 2.0 * my - 0.5 * (ly + ey);
			GlyphLevienParams lp = glyphLevienInit((float) lx, (float) ly,
			                                       (float) qcx, (float) qcy,
			                                       (float) ex, (float) ey,
			                                       GLYPH_LEVIEN_TOL);
			uint32_t nseg = (lp.count < 1) ? 1 : lp.count;
			for (uint32_t j = 1; j <= nseg; j++)
			{
				double t = (j < lp.count) ? (double) glyphLevienT(lp, j) : 1.0;
				double u = 1.0 - t;
				cur.push_back((float) (u*u*lx + 2.0*u*t*qcx + t*t*ex));
				cur.push_back((float) (u*u*ly + 2.0*u*t*qcy + t*t*ey));
			}
			lx = ex;
			ly = ey;
		}
		px = (int32_t) ax;
		py = (int32_t) ay;
	}
};

// Flatten one TTF glyph outline into fd's contour arrays (font units).
void appendGlyphOutline(const stbtt_fontinfo* info, int g, DeviceFaceDef& fd)
{
	stbtt_vertex* verts = NULL;
	int nv = stbtt_GetGlyphShape(info, g, &verts);
	if (nv <= 0)
	{
		if (verts != NULL) stbtt_FreeShape(info, verts);
		return;
	}
	OutlineSink sink(fd);
	for (int i = 0; i < nv; i++)
	{
		const stbtt_vertex& v = verts[i];
		switch (v.type)
		{
		case STBTT_vmove:  sink.moveTo(v.x, v.y); break;
		case STBTT_vline:  sink.lineTo(v.x, v.y); break;
		case STBTT_vcurve: sink.quadTo(v.cx, v.cy, v.x, v.y); break;
		case STBTT_vcubic: sink.cubicTo(v.cx, v.cy, v.cx1, v.cy1, v.x, v.y); break;
		default: break;
		}
	}
	sink.flush();
	stbtt_FreeShape(info, verts);
}

// Outline size control. A full-BMP face (thousands of glyphs at ~0.4 KB of
// generated C each) would bloat every test that declares one, so outlines
// are emitted for Latin + Latin-1 + Latin Extended-A/B + IPA only; any
// higher codepoint keeps its metrics but an empty contour range and so
// renders blank (the pre-outline behaviour for every glyph).
const int DEVFONT_OUTLINE_MAX_CP = 0x2FF;

// --- minimal big-endian TrueType table directory reader -------------------
// stb_truetype exposes hhea + OS/2 typo metrics but not unitsPerEm,
// OS/2.version, fsSelection or the usWin* pair, and its table finder is
// static. ttf_parser's vertical-metrics ladder (lib.rs:1499-1585) needs all
// of them, so read the directory directly.

uint16_t beU16(const uint8_t* p) { return (uint16_t) ((p[0] << 8) | p[1]); }
int16_t beS16(const uint8_t* p) { return (int16_t) beU16(p); }
uint32_t beU32(const uint8_t* p)
{
	return ((uint32_t) p[0] << 24) | ((uint32_t) p[1] << 16)
	       | ((uint32_t) p[2] << 8) | (uint32_t) p[3];
}

// Returns the offset of `tag` within `data`, or 0 when absent.
uint32_t findTable(const std::vector<uint8_t>& data, uint32_t font_start,
                   const char* tag)
{
	if (data.size() < font_start + 12) return 0;
	const uint8_t* base = data.data() + font_start;
	uint32_t num = beU16(base + 4);
	for (uint32_t i = 0; i < num; i++)
	{
		size_t rec = font_start + 12 + (size_t) i * 16;
		if (rec + 16 > data.size()) return 0;
		const uint8_t* r = data.data() + rec;
		if (memcmp(r, tag, 4) == 0)
		{
			uint32_t off = beU32(r + 8);
			return off < data.size() ? off : 0;
		}
	}
	return 0;
}

// ttf_parser Face::ascender/descender/line_gap (lib.rs:1499-1585): OS/2 typo
// metrics win outright when OS/2 >= v4 sets fsSelection bit 7
// (USE_TYPO_METRICS); otherwise hhea wins UNLESS its value is 0, in which case
// it falls back to OS/2 typo and then to the usWin pair. The zero-fallback arm
// is not academic: several corpus TestFonts ship `hhea.descender = 0` with
// `OS/2.sTypoDescender = -200`.
void readVMetrics(const std::vector<uint8_t>& data, uint32_t font_start,
                  int32_t* ascent, int32_t* descent, int32_t* leading,
                  uint16_t* upem, bool hhea_only)
{
	*ascent = *descent = *leading = 0;
	*upem = 1000;

	uint32_t head = findTable(data, font_start, "head");
	if (head != 0 && head + 20 <= data.size())
	{
		uint16_t u = beU16(data.data() + head + 18);
		if (u != 0) *upem = u;
	}

	int32_t hhea_asc = 0, hhea_desc = 0, hhea_gap = 0;
	uint32_t hhea = findTable(data, font_start, "hhea");
	if (hhea != 0 && hhea + 12 <= data.size())
	{
		hhea_asc = beS16(data.data() + hhea + 4);
		hhea_desc = beS16(data.data() + hhea + 6);
		hhea_gap = beS16(data.data() + hhea + 8);
	}

	bool has_os2 = false, use_typo = false;
	int32_t typo_asc = 0, typo_desc = 0, typo_gap = 0;
	int32_t win_asc = 0, win_desc = 0;
	uint32_t os2 = findTable(data, font_start, "OS/2");
	if (os2 != 0 && os2 + 78 <= data.size())
	{
		has_os2 = true;
		const uint8_t* t = data.data() + os2;
		uint16_t version = beU16(t + 0);
		uint16_t fs_selection = beU16(t + 62);
		typo_asc = beS16(t + 68);
		typo_desc = beS16(t + 70);
		typo_gap = beS16(t + 72);
		win_asc = (int32_t) beU16(t + 74);
		win_desc = (int32_t) beU16(t + 76);
		use_typo = version >= 4 && (fs_selection & 0x80) != 0;
	}

	// A device face, as Flash measures it: hhea as it stands, whatever
	// USE_TYPO_METRICS says and even with a zero descender
	// (fonts/device_font_no_ink); OS/2 only when hhea has neither.
	if (hhea_only && (hhea_asc != 0 || hhea_desc != 0))
	{
		*ascent = hhea_asc;
		*descent = -hhea_desc;
		*leading = hhea_gap;
		return;
	}

	if (has_os2 && use_typo)
	{
		*ascent = typo_asc;
		*descent = -typo_desc;
		*leading = typo_gap;
		return;
	}

	int32_t asc = hhea_asc;
	if (asc == 0 && has_os2)
	{
		asc = typo_asc;
		if (asc == 0) asc = win_asc;
	}
	int32_t desc = hhea_desc;
	if (desc == 0 && has_os2)
	{
		desc = typo_desc;
		if (desc == 0) desc = -win_desc;
	}
	int32_t gap = hhea_gap;
	if ((hhea_asc == 0 || hhea_desc == 0) && has_os2)
	{
		gap = (typo_asc != 0 || typo_desc != 0) ? typo_gap : 0;
	}

	*ascent = asc;
	// Ruffle FontFace::new stores `descender: -face.descender()`, i.e. the
	// positive-down convention Avm2FontData uses.
	*descent = -desc;
	*leading = gap;
}

bool readFile(const std::string& path, std::vector<uint8_t>& out)
{
	FILE* f = fopen(path.c_str(), "rb");
	if (f == NULL) return false;
	fseek(f, 0, SEEK_END);
	long sz = ftell(f);
	fseek(f, 0, SEEK_SET);
	if (sz <= 0) { fclose(f); return false; }
	out.resize((size_t) sz);
	bool ok = fread(out.data(), 1, (size_t) sz, f) == (size_t) sz;
	fclose(f);
	return ok;
}

std::string cEsc(const std::string& s)
{
	std::string r;
	for (char c : s)
	{
		if (c == '"' || c == '\\') { r += '\\'; r += c; }
		else if ((unsigned char) c < 0x20) { char b[8]; snprintf(b, sizeof(b), "\\%03o", c); r += b; }
		else r += c;
	}
	return r;
}

// Loads one declared face. Returns false when the TTF is missing/unparsable.
bool loadFaceData(const std::vector<uint8_t>& data, DeviceFaceDef& fd,
                  const std::vector<uint16_t>* only_codes,
                  bool hhea_only = false);

bool loadFace(const std::string& path, DeviceFaceDef& fd,
              const std::vector<uint16_t>* only_codes = NULL,
              bool hhea_only = false)
{
	std::vector<uint8_t> data;
	if (!readFile(path, data)) return false;
	return loadFaceData(data, fd, only_codes, hhea_only);
}

// The in-memory body of loadFace: an OpenType/TrueType file already read into
// `data` (a test.toml device face, or a DefineFont4 FontData blob).
bool loadFaceData(const std::vector<uint8_t>& data, DeviceFaceDef& fd,
                  const std::vector<uint16_t>* only_codes, bool hhea_only)
{
	int font_start = stbtt_GetFontOffsetForIndex(data.data(), 0);
	if (font_start < 0) return false;
	stbtt_fontinfo info;
	if (stbtt_InitFont(&info, data.data(), font_start) == 0) return false;

	int32_t asc = 0, desc = 0, gap = 0;
	uint16_t upem = 1000;
	readVMetrics(data, (uint32_t) font_start, &asc, &desc, &gap, &upem, hhea_only);
	fd.em_square = upem;
	fd.ascent = asc;
	fd.descent = desc;
	fd.leading = gap;

	// Ruffle resolves glyphs on demand through the cmap, so every mapped
	// codepoint is available. The generated tables are flat, so materialise
	// the BMP range once. Glyph 0 (.notdef) is never a cmap hit for a sane
	// font; codepoints below 0x20 are not laid out.
	std::vector<std::pair<int, uint16_t>> glyph_to_code;
	std::vector<int> glyph_ids;  // parallel to fd.codes (outline emission order)
	std::vector<int> cps;
	if (only_codes != NULL)
		cps.assign(only_codes->begin(), only_codes->end());
	else
		for (int cp = 0x20; cp <= 0xFFFF; cp++) cps.push_back(cp);
	for (int cp : cps)
	{
		int g = stbtt_FindGlyphIndex(&info, cp);
		if (g <= 0) continue;
		int adv = 0, lsb = 0;
		stbtt_GetGlyphHMetrics(&info, g, &adv, &lsb);
		fd.codes.push_back((uint16_t) cp);
		fd.advances.push_back((int32_t) adv);
		glyph_ids.push_back(g);
		glyph_to_code.push_back({ g, (uint16_t) cp });
	}
	if (fd.codes.empty()) return false;
	for (int g : fd.extra_glyphs)
	{
		int adv = 0, lsb = 0;
		stbtt_GetGlyphHMetrics(&info, g, &adv, &lsb);
		fd.advances.push_back((int32_t) adv);
		glyph_ids.push_back(g);
	}

	fd.glyph_ids = glyph_ids;
	// Glyph outlines, in the same index space as codes/advances. Emitted
	// only when at least one glyph has ink; otherwise the outline pointers
	// stay NULL and the runtime treats the face as metrics-only.
	{
		for (size_t i = 0; i < glyph_ids.size(); i++)
		{
			fd.glyph_pt_start.push_back((uint32_t) (fd.glyph_pts.size() / 2));
			fd.glyph_contour_start.push_back(
				(uint32_t) fd.glyph_contour_ends.size());
			if (i < fd.codes.size() && fd.codes[i] > DEVFONT_OUTLINE_MAX_CP) continue;
			appendGlyphOutline(&info, glyph_ids[i], fd);
		}
		fd.glyph_pt_start.push_back((uint32_t) (fd.glyph_pts.size() / 2));
		fd.glyph_contour_start.push_back((uint32_t) fd.glyph_contour_ends.size());
		if (fd.glyph_pts.empty())
		{
			fd.glyph_pt_start.clear();
			fd.glyph_contour_ends.clear();
			fd.glyph_contour_start.clear();
		}
	}

	// Kerning. Ruffle reads the `kern` table ONLY (font.rs:261-269, 327-340) —
	// never GPOS — so use stbtt_GetKerningTable (kern, horizontal, format 0)
	// rather than stbtt_GetGlyphKernAdvance, which prefers GPOS when present.
	int nkern = stbtt_GetKerningTableLength(&info);
	if (nkern > 0)
	{
		std::vector<stbtt_kerningentry> tbl((size_t) nkern);
		nkern = stbtt_GetKerningTable(&info, tbl.data(), nkern);
		std::sort(glyph_to_code.begin(), glyph_to_code.end());
		for (int i = 0; i < nkern; i++)
		{
			if (tbl[i].advance == 0) continue;
			auto findCode = [&](int g, uint16_t* out) {
				auto it = std::lower_bound(
					glyph_to_code.begin(), glyph_to_code.end(),
					std::make_pair(g, (uint16_t) 0));
				if (it == glyph_to_code.end() || it->first != g) return false;
				*out = it->second;
				return true;
			};
			uint16_t lc = 0, rc = 0;
			if (!findCode(tbl[i].glyph1, &lc)) continue;
			if (!findCode(tbl[i].glyph2, &rc)) continue;
			KernPair kp;
			kp.left = lc;
			kp.right = rc;
			kp.value = (int16_t) tbl[i].advance;
			fd.kerns.push_back(kp);
		}
	}
	return true;
}

}  // namespace

// --- with_default_font (Ruffle's bundled Noto Sans) ---------------------------
// Ruffle's test harness registers core/assets/notosans.subset.ttf.gz as the
// device face "Noto Sans" behind every DefaultFont when a test.toml sets
// `[player_options] with_default_font = true` (core/src/player.rs, the
// `default_font` block). SWFRecomp/assets/NotoSans.ttf is byte-identical to
// that subset (s19). The runtime lays such text out with its baked,
// metrics-only `noto_device_font` (avm2_text.c) and so drew nothing.
//
// This emits ONLY the glyph outlines, as a NULL-named row appended to the
// device table: no by-name lookup can see it (find_device_font skips NULL
// names), so no layout number changes, and the runtime borrows its shapes
// for the baked face exactly like the A1b embedded-twin borrow. The
// codepoints mirror the baked face's `noto_codes[]` in avm2_text.c — a glyph
// the layout cannot place is never drawn, so emitting more is dead weight.
// Keep the two lists in sync.
const uint16_t DEFAULT_FONT_CODES[] = {
	32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49,
	50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67,
	68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85,
	86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102,
	103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116,
	117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 160, 710, 732, 8211,
	8212, 8216, 8217, 8218, 8220, 8221, 8222, 8224, 8225, 8226, 8230, 8240,
	8249, 8250, 8364, 8482,
};

// Same search order as swf.cpp loadDeviceFont (cwd-relative, then relative
// to the executable).
std::string findDefaultFontPath()
{
	std::vector<std::string> paths = {
		"assets/NotoSans.ttf", "../assets/NotoSans.ttf",
		"SWFRecomp/assets/NotoSans.ttf", "../SWFRecomp/assets/NotoSans.ttf",
	};
	char exe_path[4096];
	ssize_t len = readlink("/proc/self/exe", exe_path, sizeof(exe_path) - 1);
	if (len > 0)
	{
		exe_path[len] = '\0';
		std::string exe_dir(exe_path);
		size_t slash = exe_dir.rfind('/');
		if (slash != std::string::npos)
		{
			exe_dir = exe_dir.substr(0, slash);
			paths.push_back(exe_dir + "/../assets/NotoSans.ttf");
			paths.push_back(exe_dir + "/assets/NotoSans.ttf");
		}
	}
	for (const auto& p : paths)
	{
		FILE* f = fopen(p.c_str(), "rb");
		if (f != NULL) { fclose(f); return p; }
	}
	return "";
}

void appendDefaultFontOutlines(std::vector<DeviceFaceDef>& faces)
{
	std::string path = findDefaultFontPath();
	if (path.empty()) return;
	std::vector<uint16_t> codes(std::begin(DEFAULT_FONT_CODES),
	                            std::end(DEFAULT_FONT_CODES));
	DeviceFaceDef fd;
	fd.family = "Noto Sans";
	fd.hidden = true;
	if (!loadFace(path, fd, &codes) || fd.glyph_pts.empty()) return;
	fd.kerns.clear();  // shapes only: layout never reads this row
	faces.push_back(std::move(fd));
}

// --- [default_fonts] ----------------------------------------------------------
// Ruffle's test harness maps each DefaultFont to an ordered list of device
// family names (tests/framework/src/options/font.rs DefaultFontsOptions ->
// Player::set_default_font). The TOML key of each list and the name the
// layout recognises for it (core/src/font.rs:102 DefaultFont::from_name).
struct DefaultFontKey
{
	const char* toml_key;
	const char* alias;
};
const DefaultFontKey DEFAULT_FONT_KEYS[] = {
	{ "sans", "_sans" },
	{ "serif", "_serif" },
	{ "typewriter", "_typewriter" },
	{ "japanese_gothic", "_\xE3\x82\xB4\xE3\x82\xB7\xE3\x83\x83\xE3\x82\xAF" },  // _ゴシック
	{ "japanese_gothic_mono", "_\xE7\xAD\x89\xE5\xB9\x85" },                       // _等幅
	{ "japanese_mincho", "_\xE6\x98\x8E\xE6\x9C\x9D" },                            // _明朝
};
const size_t DEFAULT_FONT_KEY_COUNT = sizeof(DEFAULT_FONT_KEYS) / sizeof(DEFAULT_FONT_KEYS[0]);

// The family names listed under `[default_fonts] <toml_key>`, in order.
std::vector<std::string> defaultFontFamilies(const toml::table& tbl, const char* toml_key)
{
	std::vector<std::string> names;
	if (const toml::table* df = tbl["default_fonts"].as_table())
	{
		if (const toml::array* arr = (*df)[toml_key].as_array())
		{
			for (const auto& e : *arr)
			{
				std::string n = std::string(e.value_or(""));
				if (!n.empty()) names.push_back(n);
			}
		}
	}
	return names;
}

// FontMap::find's bold/italic compatibility ladder (ruffle core/src/
// library.rs:788-845), the same order the runtime's find_device_font_ladder
// runs: exact; if bold XOR italic, bold-italic, regular, the other one; else
// (bold-italic only) regular, then bold, italic, (regular only) bold-italic.
// `has(b, i)` probes one style. Returns the index of the matching style in
// {regular, bold, italic, bold-italic} order, or -1.
template <typename Has>
int styleLadder(bool bold, bool italic, Has has)
{
	auto idx = [](bool b, bool i) { return (b ? 1 : 0) + (i ? 2 : 0); };
	if (has(bold, italic)) return idx(bold, italic);
	if (bold != italic)
	{
		if (has(true, true)) return idx(true, true);
		if (has(false, false)) return idx(false, false);
		if (has(!bold, !italic)) return idx(!bold, !italic);
		return -1;
	}
	if (bold && italic && has(false, false)) return idx(false, false);
	if (has(true, false)) return idx(true, false);
	if (has(false, true)) return idx(false, true);
	if (!bold && !italic && has(true, true)) return idx(true, true);
	return -1;
}

void collectDefaultFontAliases(const toml::table& tbl,
                            const std::vector<DeviceFaceDef>& faces,
                            std::vector<std::pair<std::string, size_t>>& aliases)
{
	for (size_t k = 0; k < DEFAULT_FONT_KEY_COUNT; k++)
	{
		for (const std::string& fam : defaultFontFamilies(tbl, DEFAULT_FONT_KEYS[k].toml_key))
		{
			for (size_t i = 0; i < faces.size(); i++)
			{
				if (!faces[i].hidden
				    && strcasecmp(faces[i].family.c_str(), fam.c_str()) == 0)
					aliases.push_back({ DEFAULT_FONT_KEYS[k].alias, i });
			}
		}
	}
}

// Parses ./test.toml into the device face rows both VMs' emitters share.
// `aliases` are the [default_fonts] rows named `_sans`/`_serif`/... that share
// a declared face's tables, so the runtime resolves a DefaultFont exactly like
// any other device family (avm2_text.c find_device_font_list).
static void collectDeviceFonts(std::vector<DeviceFaceDef>& faces,
                               std::vector<std::pair<std::string, size_t>>& aliases)
{
	toml::table tbl;
	bool have_toml = false;
	try
	{
		tbl = toml::parse_file("test.toml");
		have_toml = true;
	}
	catch (...)
	{
		have_toml = false;
	}

	if (have_toml)
	{
		if (const toml::table* fonts = tbl["fonts"].as_table())
		{
			for (const auto& kv : *fonts)
			{
				const toml::table* ft = kv.second.as_table();
				if (ft == NULL) continue;
				DeviceFaceDef fd;
				fd.key = std::string(kv.first.str());
				fd.family = std::string((*ft)["family"].value_or(""));
				std::string path = std::string((*ft)["path"].value_or(""));
				fd.bold = (*ft)["bold"].value_or(false);
				fd.italic = (*ft)["italic"].value_or(false);
				if (fd.family.empty() || path.empty()) continue;
				if (!loadFace(path, fd, NULL, true))
				{
					fprintf(stderr, "SWFRecomp: device font '%s' (%s) could not "
					        "be loaded; ignoring\n", fd.family.c_str(),
					        path.c_str());
					continue;
				}
				faces.push_back(std::move(fd));
			}
		}

		// [font_sorts.KEY] { family, bold, italic, sort = [font keys] } is the
		// per-family glyph fallback chain (Ruffle test.rs::font_sorts +
		// FontSet: sort[0] is the MAIN face, the rest are fallbacks).
		if (const toml::table* sorts = tbl["font_sorts"].as_table())
		{
			for (const auto& kv : *sorts)
			{
				const toml::table* st = kv.second.as_table();
				if (st == NULL) continue;
				std::string family = std::string((*st)["family"].value_or(""));
				bool bold = (*st)["bold"].value_or(false);
				bool italic = (*st)["italic"].value_or(false);
				const toml::array* arr = (*st)["sort"].as_array();
				if (family.empty() || arr == NULL) continue;
				std::vector<uint32_t> chain;
				for (const auto& e : *arr)
				{
					std::string key = std::string(e.value_or(""));
					for (size_t i = 0; i < faces.size(); i++)
					{
						if (faces[i].key == key) { chain.push_back((uint32_t) i); break; }
					}
				}
				if (chain.empty()) continue;
				// The chain is attached to the face the query resolves to.
				for (auto& f : faces)
				{
					if (f.bold == bold && f.italic == italic
					    && strcasecmp(f.family.c_str(), family.c_str()) == 0)
						f.fallback = chain;
				}
			}
		}

		collectDefaultFontAliases(tbl, faces, aliases);

		// Appended LAST so the font_sorts indices above stay valid.
		if (const toml::table* po = tbl["player_options"].as_table())
		{
			if ((*po)["with_default_font"].value_or(false))
				appendDefaultFontOutlines(faces);
		}
	}
}

void emitDeviceFonts(std::ostream& out)
{
	std::vector<DeviceFaceDef> faces;
	std::vector<std::pair<std::string, size_t>> aliases;
	collectDeviceFonts(faces, aliases);

	out << "\n// Device fonts declared by the test harness (test.toml [fonts.*]).\n";
	for (size_t i = 0; i < faces.size(); i++)
	{
		const DeviceFaceDef& fd = faces[i];
		out << "static const uint16_t devfont_" << i << "_codes[] = { ";
		for (auto c : fd.codes) out << c << ", ";
		out << "};\n";
		out << "static const int32_t devfont_" << i << "_advances[] = { ";
		for (auto a : fd.advances) out << a << ", ";
		out << "};\n";
		if (!fd.kerns.empty())
		{
			out << "static const uint16_t devfont_" << i << "_kern_left[] = { ";
			for (auto& k : fd.kerns) out << k.left << ", ";
			out << "};\n";
			out << "static const uint16_t devfont_" << i << "_kern_right[] = { ";
			for (auto& k : fd.kerns) out << k.right << ", ";
			out << "};\n";
			out << "static const int16_t devfont_" << i << "_kern_value[] = { ";
			for (auto& k : fd.kerns) out << k.value << ", ";
			out << "};\n";
		}
		if (!fd.glyph_pts.empty())
		{
			out << "static const float devfont_" << i << "_pts[] = { ";
			glyphEmitPts(out, fd.glyph_pts);
			out << "};\n";
			out << "static const uint32_t devfont_" << i << "_pt_start[] = { ";
			for (auto v : fd.glyph_pt_start) out << v << ", ";
			out << "};\n";
			out << "static const uint32_t devfont_" << i << "_contour_ends[] = { ";
			for (auto v : fd.glyph_contour_ends) out << v << ", ";
			out << "};\n";
			out << "static const uint32_t devfont_" << i << "_contour_start[] = { ";
			for (auto v : fd.glyph_contour_start) out << v << ", ";
			out << "};\n";
		}
		if (!fd.fallback.empty())
		{
			out << "static const uint32_t devfont_" << i << "_fallback[] = { ";
			for (auto v : fd.fallback) out << v << ", ";
			out << "};\n";
		}
	}
	if (!faces.empty())
	{
		out << "const Avm2FontData avm2_generated_device_fonts[] = {\n";
		for (size_t row = 0; row < faces.size() + aliases.size(); row++)
		{
			size_t i = row < faces.size() ? row : aliases[row - faces.size()].second;
			const DeviceFaceDef& fd = faces[i];
			std::string n = std::to_string(i);
			if (row >= faces.size())
				out << "\t{ 0, \"" << cEsc(aliases[row - faces.size()].first) << "\", ";
			else if (fd.hidden)
				out << "\t{ 0, NULL, ";
			else
				out << "\t{ 0, \"" << cEsc(fd.family) << "\", ";
			out
			    << (fd.bold ? 1 : 0) << ", " << (fd.italic ? 1 : 0)
			    << ", 1, " << fd.em_square << ", "
			    << fd.ascent << ", " << fd.descent << ", " << fd.leading << ", "
			    << fd.codes.size()
			    << ", devfont_" << n << "_codes, devfont_" << n << "_advances,";
			if (fd.glyph_pts.empty())
				out << " NULL, NULL, NULL, NULL, ";
			else
				out << " devfont_" << n << "_pts, devfont_" << n << "_pt_start,"
				    << " devfont_" << n << "_contour_ends, devfont_" << n
				    << "_contour_start, ";
			if (fd.kerns.empty())
				out << "NULL, NULL, NULL, 0, ";
			else
				out << "devfont_" << n << "_kern_left, devfont_" << n
				    << "_kern_right, devfont_" << n << "_kern_value, "
				    << fd.kerns.size() << ", ";
			if (fd.fallback.empty())
				out << "NULL, 0 },\n";
			else
				out << "devfont_" << n << "_fallback, " << fd.fallback.size()
				    << " },\n";
		}
		out << "};\n";
	}
	else
	{
		out << "const Avm2FontData avm2_generated_device_fonts[1];\n";
	}
	out << "const uint32_t avm2_generated_device_font_count = " << faces.size() + aliases.size()
	    << ";\n\n";
}

bool emitAvm1DeviceFonts(std::ostream& out)
{
	std::vector<DeviceFaceDef> faces;
	std::vector<std::pair<std::string, size_t>> aliases;
	collectDeviceFonts(faces, aliases);

	// Same rows, same order as emitDeviceFonts (faces, then [default_fonts]
	// aliases). Hidden faces (the outline-only with_default_font Noto) have no
	// name, so no by-name lookup can reach them: skip them. AVM1 measures
	// with codes + advances + vertical metrics only (the glyph renderer draws
	// nothing for these metrics-only slots, as for the baked-in Noto).
	std::vector<size_t> rows;
	std::vector<std::string> names;
	for (size_t i = 0; i < faces.size(); i++)
	{
		if (faces[i].hidden) continue;
		rows.push_back(i);
		names.push_back(faces[i].family);
	}
	for (const auto& a : aliases)
	{
		rows.push_back(a.second);
		names.push_back(a.first);
	}
	if (rows.empty()) return false;

	out << "// AVM1 device fonts declared by the test harness (test.toml [fonts.*]).\n"
	    << "// Registered into the runtime's ng_fonts table (ng_shared.c\n"
	    << "// ng_register_device_font); see abc_devicefont.hpp.\n"
	    << "#include <stddef.h>\n#include <stdint.h>\n\n"
	    << "void ng_register_device_font(const char* name, int bold, int italic,\n"
	    << "    int em_square, int ascent, int descent, int leading,\n"
	    << "    const uint16_t* codes, const int32_t* advances, size_t glyph_count);\n\n";
	std::vector<bool> emitted(faces.size(), false);
	for (size_t i : rows)
	{
		if (emitted[i]) continue;
		emitted[i] = true;
		const DeviceFaceDef& fd = faces[i];
		out << "static const uint16_t avm1_devfont_" << i << "_codes[] = { ";
		for (auto c : fd.codes) out << c << ", ";
		out << "};\n";
		out << "static const int32_t avm1_devfont_" << i << "_advances[] = { ";
		for (auto a : fd.advances) out << a << ", ";
		out << "};\n";
	}
	out << "\nvoid ng_generated_register_device_fonts(void)\n{\n";
	for (size_t r = 0; r < rows.size(); r++)
	{
		const DeviceFaceDef& fd = faces[rows[r]];
		std::string n = std::to_string(rows[r]);
		out << "\tng_register_device_font(\"" << cEsc(names[r]) << "\", "
		    << (fd.bold ? 1 : 0) << ", " << (fd.italic ? 1 : 0) << ", "
		    << fd.em_square << ", " << fd.ascent << ", " << fd.descent << ", "
		    << fd.leading << ", avm1_devfont_" << n << "_codes, avm1_devfont_"
		    << n << "_advances, " << fd.codes.size() << ");\n";
	}
	out << "}\n";
	return true;
}

// DefineFont4 (EMBEDDED_CFF) glyph outlines (s27 w2-avm2-text-tail). The
// FontData blob is a whole OpenType file (CFF outlines, `OTTO`); stb_truetype
// decodes its charstrings (STBTT_vcubic) and the device-face path above
// flattens them exactly like a test.toml CFF face. Emitted as a standalone
// `static const Avm2FontData <sym>` that NO font lookup can reach (it is not a
// row of avm2_generated_fonts / _device_fonts): the only reference is the
// trailing `outlines` field of its Avm2Cff4FontData row, so no layout, metric
// or enumeration result changes. It is the glyph source for the FTE TextLine
// render arc.
// The hints of the face's charstrings -> `static const Avm2CffFace <sym>_cff`. False,
// writing nothing, when a charstring cannot be read: "cff" is then drawn as "normal".
static bool emitCffFace(std::ostream& out, const std::vector<uint8_t>& data,
                        const std::vector<int>& glyph_ids, const std::string& sym)
{
	const int at = stbtt_GetFontOffsetForIndex(data.data(), 0);
	stbtt_fontinfo info;
	if (at < 0 || stbtt_InitFont(&info, data.data(), at) == 0) return false;
	cffhints::Reader reader(info);
	if (!reader.ok) return false;
	std::vector<cffhints::Glyph> glyphs(glyph_ids.size());
	bool one = true;
	for (size_t i = 0; i < glyph_ids.size(); i++)
	{
		if (!reader.glyph((uint32_t) glyph_ids[i], glyphs[i]) || glyphs[i].priv > 255) return false;
		one = one && glyphs[i].priv == 0;
	}
	auto starts = [&](const char* name, size_t (*size)(const cffhints::Glyph&)) {
		size_t sum = 0;
		out << "static const uint32_t " << sym << "_" << name << "[] = { 0, ";
		for (auto& g : glyphs) out << (sum += size(g)) << ", ";
		out << "};\n";
		return sum;
	};
	const std::streamsize digits = out.precision(9);
	starts("path_start", [](const cffhints::Glyph& g) { return g.path.size(); });
	out << "static const float " << sym << "_path[][3] = { ";
	for (auto& g : glyphs)
		for (auto& r : g.path) out << "{" << r[0] << "," << r[1] << "," << r[2] << "}, ";
	out << "{0,0,0} };\n";
	starts("stem_start", [](const cffhints::Glyph& g) { return g.stems.size(); });
	out << "static const float " << sym << "_stems[][2] = { ";
	for (auto& g : glyphs)
		for (auto& r : g.stems) out << "{" << r[0] << "," << r[1] << "}, ";
	out << "{0,0} };\n";
	starts("mask_start", [](const cffhints::Glyph& g) { return g.masks.size(); });
	out << "static const uint32_t " << sym << "_masks[][3] = { ";
	for (auto& g : glyphs)
		for (auto& r : g.masks) out << "{" << r[0] << "," << r[1] << "u," << r[2] << "}, ";
	out << "{0,0,0} };\n";
	if (!one)
	{
		out << "static const uint8_t " << sym << "_private_of[] = { ";
		for (auto& g : glyphs) out << g.priv << ", ";
		out << "};\n";
	}
	out << "static const Avm2CffPrivate " << sym << "_privates[] = {";
	for (auto& p : reader.privs)
	{
		std::string counts;
		for (auto& l : { std::make_pair(&p.blues, 14), std::make_pair(&p.other_blues, 10),
		                 std::make_pair(&p.family_blues, 14), std::make_pair(&p.family_other, 10) })
		{
			const size_t n = std::min(l.first->size(), (size_t) l.second);
			out << (l.first == &p.blues ? " { {" : " {");
			for (size_t i = 0; i < n; i++) out << (i ? "," : "") << (*l.first)[i];
			out << (n ? "}," : "0},");
			counts += " " + std::to_string(n) + ",";
		}
		out << counts << " " << p.blue_scale << ", " << p.blue_shift << ", " << p.blue_fuzz << " },";
	}
	out << " };\nstatic const Avm2CffFace " << sym << "_cff = { " << sym << "_path, " << sym << "_path_start, "
	    << sym << "_stems, " << sym << "_stem_start, " << sym << "_masks, " << sym << "_mask_start, " << sym
	    << "_privates, " << (one ? "NULL" : sym + "_private_of") << " };\n";
	out.precision(digits);
	return true;
}

bool emitCff4OutlineFont(std::ostream& out, const std::vector<uint8_t>& data,
                         const std::string& sym, uint16_t font_id,
                         const std::string& name, bool bold, bool italic,
                         const std::vector<int>& extra_glyphs)
{
	DeviceFaceDef fd;
	fd.extra_glyphs = extra_glyphs;
	fd.family = name;
	fd.bold = bold;
	fd.italic = italic;
	if (!loadFaceData(data, fd, NULL)) return false;
	if (fd.glyph_pts.empty()) return false;
	out << "static const uint16_t " << sym << "_codes[] = { ";
	for (auto c : fd.codes) out << c << ", ";
	out << "};\n";
	out << "static const int32_t " << sym << "_advances[] = { ";
	for (auto a : fd.advances) out << a << ", ";
	out << "};\n";
	out << "static const float " << sym << "_pts[] = { ";
	glyphEmitPts(out, fd.glyph_pts);
	out << "};\n";
	out << "static const uint32_t " << sym << "_pt_start[] = { ";
	for (auto v : fd.glyph_pt_start) out << v << ", ";
	out << "};\n";
	out << "static const uint32_t " << sym << "_contour_ends[] = { ";
	for (auto v : fd.glyph_contour_ends) out << v << ", ";
	out << "};\n";
	out << "static const uint32_t " << sym << "_contour_start[] = { ";
	for (auto v : fd.glyph_contour_start) out << v << ", ";
	out << "};\n";
	const bool cff = emitCffFace(out, data, fd.glyph_ids, sym);
	out << "static const Avm2FontData " << sym << " = { " << font_id << ", \""
	    << cEsc(name) << "\", " << (bold ? 1 : 0) << ", " << (italic ? 1 : 0)
	    << ", 1, " << fd.em_square << ", " << fd.ascent << ", " << fd.descent
	    << ", " << fd.leading << ", " << fd.codes.size() << ", " << sym
	    << "_codes, " << sym << "_advances, " << sym << "_pts, " << sym
	    << "_pt_start, " << sym << "_contour_ends, " << sym
	    << "_contour_start, NULL, NULL, NULL, 0, NULL, 0";
	if (cff)
		out << ", .glyph_path = " << sym << "_path, .glyph_path_start = " << sym << "_path_start, .cff = &" << sym << "_cff";
	out << " };\n";
	return true;
}

// --- DefineFont4 shaping ------------------------------------------------------
// What Flash's text engine takes from the face's OpenType layout tables for Latin
// text: ligatures (GSUB, lookup type 4) and pair kerning (GPOS, lookup type 2, both
// formats; the `kern` table when the face has no GPOS kerning). The features are
// those of the default language of script `latn`, else `DFLT`. Everything is read
// with bounds checks: Flash's own subsetter leaves offsets that point outside the
// tables (visual/definefont4).
namespace {

struct OtTable
{
	const std::vector<uint8_t>& d;
	uint32_t u16(size_t o) const { return o + 2 <= d.size() ? beU16(d.data() + o) : 0; }
	uint32_t u32(size_t o) const { return o + 4 <= d.size() ? beU32(d.data() + o) : 0; }
	bool has(size_t o, size_t n) const { return o <= d.size() && n <= d.size() - o; }
	// Coverage index of glyph g, -1 = not covered.
	int coverage(size_t o, uint32_t g) const
	{
		const uint32_t n = u16(o + 2);
		for (uint32_t i = 0; i < n; i++)
		{
			if (u16(o) == 1)
			{
				if (!has(o + 4 + 2 * i, 2)) return -1;
				if (u16(o + 4 + 2 * i) == g) return (int) i;
			}
			else
			{
				const size_t r = o + 4 + 6 * (size_t) i;
				if (!has(r, 6)) return -1;
				if (g >= u16(r) && g <= u16(r + 2)) return (int) (u16(r + 4) + g - u16(r));
			}
		}
		return -1;
	}
	uint32_t glyph_class(size_t o, uint32_t g) const
	{
		if (u16(o) == 1)
		{
			const uint32_t first = u16(o + 2);
			return g >= first && g - first < u16(o + 4) ? u16(o + 6 + 2 * (size_t) (g - first)) : 0;
		}
		const uint32_t n = u16(o + 2);
		for (uint32_t i = 0; i < n; i++)
		{
			const size_t r = o + 4 + 6 * (size_t) i;
			if (!has(r, 6)) return 0;
			if (g >= u16(r) && g <= u16(r + 2)) return u16(r + 4);
		}
		return 0;
	}
};

// (lookup index, level) of the features in `want` ({tag, level}), by lookup index.
std::vector<std::pair<uint32_t, int>> otLookups(const OtTable& t, size_t base,
                                                const std::vector<std::pair<const char*, int>>& want)
{
	std::vector<std::pair<uint32_t, int>> r;
	if (base == 0) return r;
	const size_t scripts = base + t.u16(base + 4), features = base + t.u16(base + 6);
	size_t latn = 0, dflt = 0;
	for (uint32_t i = 0; i < t.u16(scripts); i++)
	{
		const size_t rec = scripts + 2 + 6 * (size_t) i;
		if (!t.has(rec, 6)) break;
		if (memcmp(t.d.data() + rec, "latn", 4) == 0) latn = scripts + t.u16(rec + 4);
		if (memcmp(t.d.data() + rec, "DFLT", 4) == 0) dflt = scripts + t.u16(rec + 4);
	}
	const size_t script = latn ? latn : dflt;
	if (script == 0 || t.u16(script) == 0) return r;
	const size_t lang = script + t.u16(script);
	for (uint32_t i = 0; i < t.u16(lang + 4); i++)
	{
		const uint32_t fi = t.u16(lang + 6 + 2 * (size_t) i);
		const size_t rec = features + 2 + 6 * (size_t) fi;
		if (fi >= t.u16(features) || !t.has(rec, 6)) continue;
		for (auto& w : want)
		{
			if (memcmp(t.d.data() + rec, w.first, 4) != 0) continue;
			const size_t f = features + t.u16(rec + 4);
			for (uint32_t k = 0; k < t.u16(f + 2) && t.has(f + 4 + 2 * (size_t) k, 2); k++)
				r.push_back({ t.u16(f + 4 + 2 * (size_t) k), w.second });
		}
	}
	std::sort(r.begin(), r.end());
	r.erase(std::unique(r.begin(), r.end(), [](auto& a, auto& b) { return a.first == b.first; }), r.end());
	return r;
}

// The subtables of lookup `li` that have type `type`, extension subtables resolved.
std::vector<size_t> otSubtables(const OtTable& t, size_t base, uint32_t li, uint32_t type, uint32_t ext)
{
	std::vector<size_t> r;
	const size_t lookups = base + t.u16(base + 8);
	if (li >= t.u16(lookups)) return r;
	const size_t l = lookups + t.u16(lookups + 2 + 2 * (size_t) li);
	for (uint32_t k = 0; k < t.u16(l + 4); k++)
	{
		size_t s = l + t.u16(l + 6 + 2 * (size_t) k);
		uint32_t ty = t.u16(l);
		if (ty == ext) { ty = t.u16(s + 2); s += t.u32(s + 4); }
		if (ty == type && t.has(s, 6)) r.push_back(s);
	}
	return r;
}

struct Ligature { int level; uint32_t result; std::vector<uint32_t> parts; };

std::vector<Ligature> otLigatures(const OtTable& t, size_t gsub)
{
	std::vector<Ligature> r;
	for (auto& lk : otLookups(t, gsub, { { "rlig", 1 }, { "liga", 2 }, { "clig", 2 }, { "dlig", 3 }, { "hlig", 4 } }))
		for (size_t s : otSubtables(t, gsub, lk.first, 4, 7))
		{
			const size_t cov = s + t.u16(s + 2);
			std::map<int, uint32_t> first;   // coverage index -> glyph
			for (uint32_t i = 0; i < t.u16(cov + 2); i++)
			{
				if (t.u16(cov) == 1) first[(int) i] = t.u16(cov + 4 + 2 * (size_t) i);
				else
				{
					const size_t rec = cov + 4 + 6 * (size_t) i;
					if (!t.has(rec, 6)) break;
					for (uint32_t c = t.u16(rec); c <= t.u16(rec + 2); c++)
						first[(int) (t.u16(rec + 4) + c - t.u16(rec))] = c;
				}
			}
			for (auto& f : first)
			{
				if (f.first >= (int) t.u16(s + 4)) continue;
				const size_t set = s + t.u16(s + 6 + 2 * (size_t) f.first);
				for (uint32_t z = 0; z < t.u16(set); z++)
				{
					const size_t lg = set + t.u16(set + 2 + 2 * (size_t) z);
					const uint32_t n = t.u16(lg + 2);
					if (n < 2 || n > 16 || !t.has(lg, 4 + 2 * (size_t) (n - 1))) continue;
					Ligature l { lk.second, t.u16(lg), { f.second } };
					for (uint32_t k = 0; k + 1 < n; k++) l.parts.push_back(t.u16(lg + 4 + 2 * (size_t) k));
					r.push_back(l);
				}
			}
		}
	return r;
}

// The kerning of `left` before each glyph of `right`, added to `row`.
void otKernRow(const OtTable& t, const std::vector<std::vector<size_t>>& lookups, uint32_t left,
               const std::vector<uint32_t>& right, std::vector<int16_t>& row)
{
	for (auto& subs : lookups)
	{
		std::vector<char> done(right.size(), 0);   // the first subtable that matches wins
		for (size_t s : subs)
		{
			const int ci = t.coverage(s + t.u16(s + 2), left);
			if (ci < 0) continue;
			const uint32_t v1 = t.u16(s + 4), v2 = t.u16(s + 6);
			const uint32_t n1 = 2 * (uint32_t) __builtin_popcount(v1), n2 = 2 * (uint32_t) __builtin_popcount(v2);
			const uint32_t xadv = 2 * (uint32_t) __builtin_popcount(v1 & 3u);
			if (t.u16(s) == 1)
			{
				// The pair set count is not trusted: Flash kerns a face whose lookup says 0
				// and holds three sets (FP32, textline_normal: ab +1000 of GPOS, not +800 of `kern`).
				const uint32_t off = t.u16(s + 10 + 2 * (size_t) ci);
				if (off < 10 || !t.has(s + off, 2)) continue;
				const size_t set = s + off;
				std::map<uint32_t, int16_t> pair;
				for (uint32_t k = 0; k < t.u16(set); k++)
				{
					const size_t p = set + 2 + (size_t) k * (2 + n1 + n2);
					if (!t.has(p, 2 + n1 + n2)) break;
					pair.insert({ t.u16(p), (v1 & 4u) ? (int16_t) t.u16(p + 2 + xadv) : (int16_t) 0 });
				}
				for (size_t i = 0; i < right.size(); i++)
				{
					auto it = pair.find(right[i]);
					if (done[i] || it == pair.end()) continue;
					row[i] = (int16_t) (row[i] + it->second);
					done[i] = 1;
				}
			}
			else if (t.u16(s) == 2)
			{
				const uint32_t c1 = t.glyph_class(s + t.u16(s + 8), left), c2n = t.u16(s + 14);
				if (c1 >= t.u16(s + 12)) continue;
				const size_t recs = s + 16 + (size_t) c1 * c2n * (n1 + n2);
				for (size_t i = 0; i < right.size(); i++)
				{
					if (done[i]) continue;
					const uint32_t c2 = t.glyph_class(s + t.u16(s + 10), right[i]);
					const size_t p = recs + (size_t) c2 * (n1 + n2);
					if (c2 >= c2n || !t.has(p, n1 + n2)) continue;
					if (v1 & 4u) row[i] = (int16_t) (row[i] + (int16_t) t.u16(p + xadv));
					done[i] = 1;
				}
			}
		}
	}
}

}  // namespace

bool emitCff4Shaping(std::ostream& out, const std::vector<uint8_t>& data,
                     const std::string& sym, const std::vector<uint32_t>& codes,
                     std::vector<int>* extra_glyphs)
{
	extra_glyphs->clear();
	const int font_start = stbtt_GetFontOffsetForIndex(data.data(), 0);
	stbtt_fontinfo info;
	if (font_start < 0 || stbtt_InitFont(&info, data.data(), font_start) == 0) return false;
	const OtTable t { data };

	// Slots: the distinct glyphs that text can reach, from 1 (0 = none).
	std::map<uint32_t, uint32_t> slot_of;
	std::vector<uint32_t> glyph_of;
	auto slot = [&](uint32_t g) {
		auto it = slot_of.insert({ g, (uint32_t) glyph_of.size() + 1 });
		if (it.second) glyph_of.push_back(g);
		return it.first->second;
	};
	std::vector<uint32_t> code_slot;
	uint32_t outlines = 0;   // the codes loadFaceData gives an outline row
	for (uint32_t c : codes)
	{
		const int g = stbtt_FindGlyphIndex(&info, (int) c);
		code_slot.push_back(g > 0 ? slot((uint32_t) g) : 0);
		if (g > 0 && c >= 0x20 && c <= 0xFFFF) outlines++;
	}

	std::vector<Ligature> ligs;
	for (auto& l : otLigatures(t, findTable(data, (uint32_t) font_start, "GSUB")))
	{
		bool reach = l.result != 0 && (int) l.result < info.numGlyphs;
		for (uint32_t p : l.parts) reach = reach && slot_of.count(p) != 0;
		if (reach) ligs.push_back(l);
	}
	std::vector<uint32_t> lig_rows;
	for (auto& l : ligs)
	{
		size_t at = 0;
		while (at < extra_glyphs->size() && (*extra_glyphs)[at] != (int) l.result) at++;
		if (at == extra_glyphs->size()) extra_glyphs->push_back((int) l.result);
		int adv = 0, lsb = 0;
		stbtt_GetGlyphHMetrics(&info, (int) l.result, &adv, &lsb);
		lig_rows.insert(lig_rows.end(), { (uint32_t) l.level, slot(l.result), (uint32_t) adv,
		                                  outlines + (uint32_t) at, (uint32_t) l.parts.size() });
		for (uint32_t p : l.parts) lig_rows.push_back(slot_of[p]);
	}

	// Kerning, as a matrix over classes of glyphs that kern alike.
	const size_t gpos = findTable(data, (uint32_t) font_start, "GPOS");
	std::vector<std::vector<size_t>> lookups;
	for (auto& lk : otLookups(t, gpos, { { "kern", 0 } }))
		lookups.push_back(otSubtables(t, gpos, lk.first, 2, 9));
	std::map<std::pair<uint32_t, uint32_t>, int16_t> table;
	if (lookups.empty())
	{
		const int n = stbtt_GetKerningTableLength(&info);
		std::vector<stbtt_kerningentry> tbl((size_t) (n > 0 ? n : 0));
		const int got = n > 0 ? stbtt_GetKerningTable(&info, tbl.data(), n) : 0;
		for (int i = 0; i < got; i++)
			table[{ (uint32_t) tbl[i].glyph1, (uint32_t) tbl[i].glyph2 }] = (int16_t) tbl[i].advance;
	}
	const size_t ns = glyph_of.size();
	std::map<std::vector<int16_t>, uint32_t> row_ids;
	std::vector<std::vector<int16_t>> rows;
	std::vector<uint32_t> left(ns + 1, 0), right(ns + 1, 0);
	auto row_id = [&](const std::vector<int16_t>& row) {
		auto it = row_ids.insert({ row, (uint32_t) rows.size() });
		if (it.second) rows.push_back(row);
		return it.first->second;
	};
	row_id(std::vector<int16_t>(ns, 0));
	if (!lookups.empty() || !table.empty())
		for (size_t i = 0; i < ns; i++)
		{
			std::vector<int16_t> row(ns, 0);
			otKernRow(t, lookups, glyph_of[i], glyph_of, row);
			for (auto it = table.lower_bound({ glyph_of[i], 0 }); it != table.end() && it->first.first == glyph_of[i]; ++it)
			{
				auto r = slot_of.find(it->first.second);
				if (r != slot_of.end()) row[r->second - 1] = it->second;
			}
			left[i + 1] = row_id(row);
		}
	std::map<std::vector<int16_t>, uint32_t> col_ids;
	std::vector<std::vector<int16_t>> cols;
	const bool kerns = rows.size() > 1;
	if (kerns)
	{
		col_ids[std::vector<int16_t>(rows.size(), 0)] = 0;
		cols.push_back(std::vector<int16_t>(rows.size(), 0));
		for (size_t j = 0; j < ns; j++)
		{
			std::vector<int16_t> col;
			for (auto& r : rows) col.push_back(r[j]);
			auto it = col_ids.insert({ col, (uint32_t) cols.size() });
			if (it.second) cols.push_back(col);
			right[j + 1] = it.first->second;
		}
	}
	if (ligs.empty() && !kerns) return false;

	auto array = [&](const char* type, const char* name, const std::vector<uint32_t>& v) {
		out << "static const " << type << " " << sym << "_" << name << "[] = { ";
		for (uint32_t x : v) out << x << ", ";
		out << "};\n";
	};
	array("uint16_t", "slots", code_slot);
	if (!ligs.empty()) array("uint16_t", "ligatures", lig_rows);
	if (kerns)
	{
		array("uint16_t", "kern_left", left);
		array("uint16_t", "kern_right", right);
		out << "static const int16_t " << sym << "_kern[] = { ";
		for (size_t r = 0; r < rows.size(); r++)
			for (auto& c : cols) out << c[r] << ", ";
		out << "};\n";
	}
	out << "static const Avm2Cff4Shaping " << sym << " = { " << sym << "_slots, ";
	if (ligs.empty()) out << "NULL, 0, ";
	else out << sym << "_ligatures, " << ligs.size() << ", ";
	if (kerns) out << sym << "_kern_left, " << sym << "_kern_right, " << sym << "_kern, " << cols.size() << " };\n";
	else out << "NULL, NULL, NULL, 0 };\n";
	return true;
}

std::string resolveTestDeviceFontPath(const std::string& name, bool bold, bool italic)
{
	toml::table tbl;
	try
	{
		tbl = toml::parse_file("test.toml");
	}
	catch (...)
	{
		return "";
	}

	struct Face { std::string family, path; bool bold, italic; };
	std::vector<Face> faces;
	if (const toml::table* fonts = tbl["fonts"].as_table())
	{
		for (const auto& kv : *fonts)
		{
			const toml::table* ft = kv.second.as_table();
			if (ft == NULL) continue;
			Face f;
			f.family = std::string((*ft)["family"].value_or(""));
			f.path = std::string((*ft)["path"].value_or(""));
			f.bold = (*ft)["bold"].value_or(false);
			f.italic = (*ft)["italic"].value_or(false);
			if (f.family.empty() || f.path.empty()) continue;
			FILE* fp = fopen(f.path.c_str(), "rb");
			if (fp == NULL) continue;
			fclose(fp);
			faces.push_back(f);
		}
	}
	if (faces.empty()) return "";

	auto find = [&](const std::string& family, bool b, bool i) -> const Face* {
		for (const Face& f : faces)
		{
			if (f.bold == b && f.italic == i
			    && strcasecmp(f.family.c_str(), family.c_str()) == 0)
				return &f;
		}
		return NULL;
	};
	auto ladder = [&](const std::string& family) -> const Face* {
		int s = styleLadder(bold, italic, [&](bool b, bool i) {
			return find(family, b, i) != NULL;
		});
		return s < 0 ? NULL : find(family, (s & 1) != 0, (s & 2) != 0);
	};

	// layout.rs:573: a DefaultFont name (`_sans`, ...) goes straight to its
	// list; any other name is first tried as a device family (layout.rs:589).
	size_t cls = DEFAULT_FONT_KEY_COUNT;
	for (size_t k = 0; k < DEFAULT_FONT_KEY_COUNT; k++)
		if (name == DEFAULT_FONT_KEYS[k].alias) cls = k;
	if (cls == DEFAULT_FONT_KEY_COUNT)
	{
		if (const Face* f = ladder(name)) return f->path;
		// layout.rs:611-625: the well-known aliases, else Sans (like Flash).
		if (name == "Times New Roman") cls = 1;
		else if (name == "Arial") cls = 0;
		else if (name == "Consolas" || name == "Courier" || name == "Courier New"
		         || name == "NSimSun") cls = 2;
		else if (name.find("Ming") != std::string::npos
		         || name.find("\xE6\x98\x8E") != std::string::npos) cls = 5;  // 明
		else cls = 0;
	}

	// library.rs:460 default_font: the first listed family with the exact
	// style, then the first with a compatible one.
	std::vector<std::string> fams = defaultFontFamilies(tbl, DEFAULT_FONT_KEYS[cls].toml_key);
	for (const std::string& fam : fams)
		if (const Face* f = find(fam, bold, italic)) return f->path;
	for (const std::string& fam : fams)
		if (const Face* f = ladder(fam)) return f->path;
	return "";
}

}  // namespace abc
}  // namespace SWFRecomp
