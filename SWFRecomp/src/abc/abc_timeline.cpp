// AVM2 static timeline tables (see abc_timeline.hpp). Byte-level tag
// reader over the decompressed stream; emission contract in
// SWFModernRuntime/include/avm2/avm2_abc.h ("Static timeline tables").

#include <algorithm>
#include <abc/abc_timeline.hpp>
#include <abc/abc_devicefont.hpp>
#include <abc/abc_glyph_flatten.hpp>

#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <sstream>
#include <array>
#include <set>
#include <vector>

#include <zlib.h>
#include <stb_image.h>
#include <jpeg_helpers.hpp>
#include <jpeg_flash.hpp>
#include <font_zones.hpp>

namespace SWFRecomp
{
namespace abc
{

namespace
{

// SWF tag codes handled here.
enum
{
	TAG_END = 0,
	TAG_SHOW_FRAME = 1,
	TAG_DEFINE_SHAPE = 2,
	TAG_PLACE_OBJECT = 4,
	TAG_REMOVE_OBJECT = 5,
	TAG_DEFINE_BITS = 6,
	TAG_JPEG_TABLES = 8,
	TAG_DEFINE_BUTTON = 7,
	TAG_SET_BACKGROUND_COLOR = 9,
	TAG_DEFINE_FONT = 10,
	TAG_DEFINE_SOUND = 14,
	TAG_DEFINE_TEXT = 11,
	TAG_DEFINE_BINARY_DATA = 87,
	TAG_DEFINE_BITS_JPEG2 = 21,
	TAG_DEFINE_SHAPE2 = 22,
	TAG_PLACE_OBJECT2 = 26,
	TAG_REMOVE_OBJECT2 = 28,
	TAG_DEFINE_SHAPE3 = 32,
	TAG_DEFINE_TEXT2 = 33,
	TAG_DEFINE_BUTTON2 = 34,
	TAG_DEFINE_BITS_JPEG3 = 35,
	TAG_DEFINE_BITS_LOSSLESS = 20,
	TAG_DEFINE_BITS_LOSSLESS2 = 36,
	TAG_DEFINE_EDIT_TEXT = 37,
	TAG_DEFINE_SPRITE = 39,
	TAG_DEFINE_FONT2 = 48,
	TAG_DEFINE_FONT_ALIGN_ZONES = 73,
	TAG_CSM_TEXT_SETTINGS = 74,
	TAG_DEFINE_FONT3 = 75,
	TAG_DEFINE_FONT4 = 91,
	TAG_FRAME_LABEL = 43,
	TAG_DEFINE_MORPH_SHAPE = 46,
	TAG_DEFINE_VIDEO_STREAM = 60,
	TAG_PLACE_OBJECT3 = 70,
	TAG_DEFINE_SHAPE4 = 83,
	TAG_DEFINE_MORPH_SHAPE2 = 84,
	TAG_DEFINE_SCENE_AND_FRAME_LABEL_DATA = 86,
	TAG_DEFINE_BITS_JPEG4 = 90,
};

struct ByteReader
{
	const uint8_t* p;
	const uint8_t* end;

	bool ok(size_t n) const { return p + n <= end; }
	uint8_t u8() { return ok(1) ? *p++ : (p = end, 0); }
	uint16_t u16()
	{
		if (!ok(2)) { p = end; return 0; }
		uint16_t v = (uint16_t) (p[0] | (p[1] << 8));
		p += 2;
		return v;
	}
	uint32_t u32()
	{
		if (!ok(4)) { p = end; return 0; }
		uint32_t v = (uint32_t) p[0] | ((uint32_t) p[1] << 8)
		           | ((uint32_t) p[2] << 16) | ((uint32_t) p[3] << 24);
		p += 4;
		return v;
	}
	uint32_t encodedU32()
	{
		uint32_t v = 0;
		for (int shift = 0; shift < 35 && ok(1); shift += 7)
		{
			uint8_t b = *p++;
			v |= (uint32_t) (b & 0x7F) << shift;
			if ((b & 0x80) == 0) break;
		}
		return v;
	}
	std::string cstr()
	{
		std::string s;
		while (ok(1) && *p != 0) s.push_back((char) *p++);
		if (ok(1)) p++;  // NUL
		return s;
	}
	void skip(size_t n) { p = (p + n <= end) ? p + n : end; }
};

struct BitReader
{
	ByteReader& r;
	uint32_t bit;  // 0..7 within *r.p

	explicit BitReader(ByteReader& br) : r(br), bit(0) {}

	uint32_t ub(uint32_t n)
	{
		uint32_t v = 0;
		for (uint32_t i = 0; i < n; i++)
		{
			if (!r.ok(1)) return v << (n - i);
			uint32_t b = (*r.p >> (7 - bit)) & 1;
			v = (v << 1) | b;
			if (++bit == 8)
			{
				bit = 0;
				r.p++;
			}
		}
		return v;
	}
	int32_t sb(uint32_t n)
	{
		uint32_t v = ub(n);
		if (n > 0 && (v & (1u << (n - 1))))
		{
			v |= ~((1u << n) - 1);
		}
		return (int32_t) v;
	}
	void align()
	{
		if (bit != 0)
		{
			bit = 0;
			r.p++;
		}
	}
};

struct Matrix
{
	float a = 1, b = 0, c = 0, d = 1;
	int32_t tx = 0, ty = 0;
};

Matrix parseMatrix(ByteReader& r)
{
	Matrix m;
	BitReader br(r);
	if (br.ub(1))
	{
		uint32_t nbits = br.ub(5);
		m.a = (float) (br.sb(nbits) / 65536.0);
		m.d = (float) (br.sb(nbits) / 65536.0);
	}
	if (br.ub(1))
	{
		uint32_t nbits = br.ub(5);
		m.b = (float) (br.sb(nbits) / 65536.0);
		m.c = (float) (br.sb(nbits) / 65536.0);
	}
	uint32_t tbits = br.ub(5);
	m.tx = br.sb(tbits);
	m.ty = br.sb(tbits);
	br.align();
	return m;
}

void skipRect(ByteReader& r, int32_t* out /* xmin xmax ymin ymax or NULL */)
{
	BitReader br(r);
	uint32_t nbits = br.ub(5);
	int32_t v[4];
	for (int i = 0; i < 4; i++) v[i] = br.sb(nbits);
	br.align();
	if (out != nullptr)
	{
		out[0] = v[0];
		out[1] = v[1];
		out[2] = v[2];
		out[3] = v[3];
	}
}

// CXFORMWITHALPHA -> Ruffle's ColorTransform layout: Fixed8 multipliers
// (256 = 1.0) and i16 addends. Absent terms keep their identity value, which
// is what makes a PlaceObject that carries a cxform with only add terms leave
// the multipliers alone.
struct CxformRec
{
	int16_t mult[4] = { 256, 256, 256, 256 };
	int16_t add[4] = { 0, 0, 0, 0 };
};

CxformRec parseCxform(ByteReader& r, bool with_alpha)
{
	CxformRec cx;
	BitReader br(r);
	uint32_t has_add = br.ub(1);
	uint32_t has_mult = br.ub(1);
	uint32_t nbits = br.ub(4);
	uint32_t terms = with_alpha ? 4 : 3;
	if (has_mult)
	{
		for (uint32_t i = 0; i < terms; i++) cx.mult[i] = (int16_t) br.sb(nbits);
	}
	if (has_add)
	{
		for (uint32_t i = 0; i < terms; i++) cx.add[i] = (int16_t) br.sb(nbits);
	}
	br.align();
	return cx;
}

// One parsed SurfaceFilterList entry, in the SWF's own fixed-point encoding
// (mirrors Avm2TagFilter). The runtime re-derives every AS-visible number from
// these bits with the same arithmetic an AS-authored filter goes through, so a
// tag-authored filter and a script-authored one quantize identically.
struct TagFilterRec
{
	uint8_t kind = 0;      // 1=blur 2=dropshadow 3=glow 4=bevel
	                       // 5=convolution 6=colormatrix 7=gradglow 8=gradbevel
	int32_t blur_x = 0, blur_y = 0, angle = 0, distance = 0;
	int16_t strength = 0;
	uint8_t quality = 0, inner = 0, knockout = 0, on_top = 0, composite = 0;
	uint32_t color = 0;  uint8_t alpha = 0;
	uint32_t color2 = 0; uint8_t alpha2 = 0;
	std::vector<float> cm;             // 20 entries (ColorMatrix)
	uint8_t conv_cols = 0, conv_rows = 0;
	std::vector<float> conv_matrix;
	float divisor = 0.0f, bias = 0.0f;
	uint8_t preserve_alpha = 0, clamp = 0;
	std::vector<uint32_t> grad_colors;
	std::vector<uint8_t> grad_alphas, grad_ratios;
};

static float readF32(ByteReader& r)
{
	uint32_t bits = r.u32();
	float f;
	memcpy(&f, &bits, 4);
	return f;
}

// RGBA -> packed 0xRRGGBB + separate alpha byte (Ruffle's swf::Color layout).
static void readRgba(ByteReader& r, uint32_t& rgb, uint8_t& a)
{
	uint8_t cr = r.u8(), cg = r.u8(), cb = r.u8();
	a = r.u8();
	rgb = ((uint32_t) cr << 16) | ((uint32_t) cg << 8) | cb;
}

// Full SurfaceFilterList parse (PlaceObject3). Bit layouts follow Ruffle's
// swf/src/read.rs read_filter + the *FilterFlags constants: DropShadow/Glow
// keep passes in bits 0-4, Bevel/Gradient in bits 0-3, Blur in bits 3-7.
void readFilterList(ByteReader& r, std::vector<TagFilterRec>& out)
{
	uint32_t n = r.u8();
	for (uint32_t i = 0; i < n && r.ok(1); i++)
	{
		uint8_t id = r.u8();
		TagFilterRec f;
		switch (id)
		{
			case 0:  // DropShadow
			{
				f.kind = 2;
				readRgba(r, f.color, f.alpha);
				f.blur_x = (int32_t) r.u32();
				f.blur_y = (int32_t) r.u32();
				f.angle = (int32_t) r.u32();
				f.distance = (int32_t) r.u32();
				f.strength = (int16_t) r.u16();
				uint8_t fl = r.u8();
				f.inner = (fl >> 7) & 1;
				f.knockout = (fl >> 6) & 1;
				f.composite = (fl >> 5) & 1;
				f.quality = fl & 0x1F;
				break;
			}
			case 1:  // Blur
			{
				f.kind = 1;
				f.blur_x = (int32_t) r.u32();
				f.blur_y = (int32_t) r.u32();
				f.quality = (uint8_t) ((r.u8() >> 3) & 0x1F);
				break;
			}
			case 2:  // Glow
			{
				f.kind = 3;
				readRgba(r, f.color, f.alpha);
				f.blur_x = (int32_t) r.u32();
				f.blur_y = (int32_t) r.u32();
				f.strength = (int16_t) r.u16();
				uint8_t fl = r.u8();
				f.inner = (fl >> 7) & 1;
				f.knockout = (fl >> 6) & 1;
				f.composite = (fl >> 5) & 1;
				f.quality = fl & 0x1F;
				break;
			}
			case 3:  // Bevel — highlight first, then shadow (the spec has it backwards)
			{
				f.kind = 4;
				readRgba(r, f.color2, f.alpha2);
				readRgba(r, f.color, f.alpha);
				f.blur_x = (int32_t) r.u32();
				f.blur_y = (int32_t) r.u32();
				f.angle = (int32_t) r.u32();
				f.distance = (int32_t) r.u32();
				f.strength = (int16_t) r.u16();
				uint8_t fl = r.u8();
				f.inner = (fl >> 7) & 1;
				f.knockout = (fl >> 6) & 1;
				f.composite = (fl >> 5) & 1;
				f.on_top = (fl >> 4) & 1;
				f.quality = fl & 0x0F;
				break;
			}
			case 4:  // GradientGlow
			case 7:  // GradientBevel
			{
				f.kind = (id == 4) ? 7 : 8;
				uint32_t nc = r.u8();
				for (uint32_t c = 0; c < nc; c++)
				{
					uint32_t rgb; uint8_t a;
					readRgba(r, rgb, a);
					f.grad_colors.push_back(rgb);
					f.grad_alphas.push_back(a);
				}
				for (uint32_t c = 0; c < nc; c++) f.grad_ratios.push_back(r.u8());
				f.blur_x = (int32_t) r.u32();
				f.blur_y = (int32_t) r.u32();
				f.angle = (int32_t) r.u32();
				f.distance = (int32_t) r.u32();
				f.strength = (int16_t) r.u16();
				uint8_t fl = r.u8();
				f.inner = (fl >> 7) & 1;
				f.knockout = (fl >> 6) & 1;
				f.composite = (fl >> 5) & 1;
				f.on_top = (fl >> 4) & 1;
				f.quality = fl & 0x0F;
				break;
			}
			case 5:  // Convolution
			{
				f.kind = 5;
				f.conv_cols = r.u8();
				f.conv_rows = r.u8();
				f.divisor = readF32(r);
				f.bias = readF32(r);
				uint32_t entries = (uint32_t) f.conv_cols * f.conv_rows;
				for (uint32_t e = 0; e < entries && r.ok(4); e++)
					f.conv_matrix.push_back(readF32(r));
				readRgba(r, f.color, f.alpha);
				uint8_t fl = r.u8();
				f.clamp = (fl >> 1) & 1;
				f.preserve_alpha = fl & 1;
				break;
			}
			case 6:  // ColorMatrix
			{
				f.kind = 6;
				for (int m = 0; m < 20; m++) f.cm.push_back(readF32(r));
				break;
			}
			default: r.p = r.end; return;   // unknown: bail on this list
		}
		if (f.kind != 0) out.push_back(std::move(f));
	}
}

// Decode a DefineBitsLossless/2 payload to PREMULTIPLIED RGBA (R,G,B,A per pixel,
// row-major), as Flash keeps it. Ported from Ruffle render/src/utils.rs decode_define_bits_lossless.
// `version` is 1 or 2; `format` is the SWF BitmapFormat byte (3 ColorMap8,
// 4 Rgb15, 5 Rgb32). `num_colors` is BitmapColorTableSize (colors - 1), only
// meaningful for format 3. `z`/`zlen` is the zlib-compressed pixel data.
// Returns false (out untouched) on any decode error.
bool decodeLossless(int version, int format, uint32_t w, uint32_t h,
                    uint32_t num_colors, const uint8_t* z, size_t zlen,
                    std::vector<uint8_t>& out)
{
	if (w == 0 || h == 0) return false;
	bool has_alpha = (version == 2);
	// Compute the expected decompressed size per format.
	size_t decomp_size = 0;
	uint32_t padded_width = w;
	uint32_t palette_bytes = 0;
	if (format == 3)
	{
		palette_bytes = (num_colors + 1) * (has_alpha ? 4u : 3u);
		padded_width = (w + 3u) & ~3u;
		decomp_size = palette_bytes + (size_t) padded_width * h;
	}
	else if (format == 4)
	{
		// Opaque in both versions of the tag. A version 2 stream may be longer than
		// its pixels (visual/define_bits_lossless2_rgb15).
		padded_width = (w + 1u) & ~1u;
		decomp_size = (size_t) padded_width * h * 2;
	}
	else if (format == 5)
	{
		decomp_size = (size_t) w * h * 4;
	}
	else
	{
		return false;
	}

	std::vector<uint8_t> d(decomp_size);
	uLongf dlen = (uLongf) decomp_size;
	int status = uncompress(d.data(), &dlen, z, (uLong) zlen);
	for (int i = 0; i < 8 && status == Z_BUF_ERROR && version == 2 && format == 4 && d.size() < ((size_t) 1 << 28); i++)
	{
		d.resize(d.size() * 2);
		dlen = (uLongf) d.size();
		status = uncompress(d.data(), &dlen, z, (uLong) zlen);
	}
	if (status != Z_OK || (size_t) dlen < decomp_size)
	{
		return false;
	}

	out.assign((size_t) w * h * 4, 0);
	size_t o = 0;
	if (format == 5)
	{
		// Stored ARGB (v2 premultiplied per spec; kept as-is, matching
		// Ruffle) — rotate_left(1): [a,r,g,b] -> [r,g,b,a].
		for (uint32_t p = 0; p < w * h; p++)
		{
			uint8_t a = d[p * 4 + 0], r = d[p * 4 + 1];
			uint8_t g = d[p * 4 + 2], b = d[p * 4 + 3];
			out[o++] = r;
			out[o++] = g;
			out[o++] = b;
			out[o++] = has_alpha ? a : 255;
		}
	}
	else if (format == 4)
	{
		size_t i = 0;
		for (uint32_t y = 0; y < h; y++)
		{
			for (uint32_t x = 0; x < w; x++)
			{
				uint16_t c = (uint16_t) ((d[i] << 8) | d[i + 1]);
				out[o++] = rgb15ToRgb((c >> 10) & 0x1F, 0);
				out[o++] = rgb15ToRgb((c >> 5) & 0x1F, 1);
				out[o++] = rgb15ToRgb(c & 0x1F, 0);
				out[o++] = 255;
				i += 2;
			}
			i += (size_t) (padded_width - w) * 2;
		}
	}
	else  // format 3, ColorMap8
	{
		size_t i = 0;
		struct Col { uint8_t r, g, b, a; };
		std::vector<Col> pal(num_colors + 1);
		for (uint32_t p = 0; p <= num_colors; p++)
		{
			Col c;
			c.r = d[i]; c.g = d[i + 1]; c.b = d[i + 2];
			c.a = has_alpha ? d[i + 3] : 255;
			pal[p] = c;
			i += has_alpha ? 4 : 3;
		}
		for (uint32_t y = 0; y < h; y++)
		{
			for (uint32_t x = 0; x < w; x++)
			{
				uint32_t e = d[i];
				Col c;
				if (e < pal.size()) c = pal[e];
				else { c.r = c.g = c.b = 0; c.a = has_alpha ? 0 : 255; }
				out[o++] = c.r;
				out[o++] = c.g;
				out[o++] = c.b;
				out[o++] = c.a;
				i += 1;
			}
			i += (size_t) (padded_width - w);
		}
	}
	return true;
}

struct BitmapAsset
{
	uint16_t char_id;
	// u32, not u16: a PNG smuggled through DefineBitsJPEG2/3 (SWF8+) can be
	// wider/taller than 65535. Mirrors Avm2BitmapData in avm2_abc.h.
	uint32_t width, height;
	uint8_t transparency;
	std::vector<uint8_t> rgba;  // empty if decode failed
};

// Decode a DefineBits / DefineBitsJPEG2/3/4 payload to PREMULTIPLIED RGBA.
//
// `img` is the image section (JPEG, or — SWF8+ — a PNG or GIF89a smuggled
// through the same tag). `tables` is the movie's JPEGTables payload, which
// plain DefineBits (tag 6) needs prepended because its own data carries no
// Huffman/quantization tables. `alpha_z` is DefineBitsJPEG3/4's zlib alpha
// plane, one byte per pixel, applied over the (always opaque) JPEG decode.
//
// Returns false if the format is unrecognised or stb refuses the data; the
// caller then leaves the character with no pixels, exactly as before.
bool decodeJpegCharacter(const uint8_t* img, size_t img_len,
                         const uint8_t* tables, size_t tables_len,
                         const uint8_t* alpha_z, size_t alpha_z_len,
                         uint32_t& out_w, uint32_t& out_h,
                         std::vector<uint8_t>& out)
{
	if (img == NULL || img_len == 0) return false;
	SWFRecomp::JpegTagFormat fmt = SWFRecomp::detectImageFormat(img, img_len);

	int w = 0, h = 0, comp = 0;
	uint8_t* pixels = NULL;
	int channels = 3;

	if (fmt == SWFRecomp::JpegTagFormat::Jpeg)
	{
		// Glue [tables][image] together, then apply the two SWF quirk fixes.
		// The tables payload ends with its own EOI, which the interior
		// EOI+SOI splice removes along with the image's leading SOI.
		std::vector<uint8_t> buf;
		buf.reserve(tables_len + img_len + 2);
		if (tables != NULL && tables_len >= 2)
		{
			buf.assign(tables, tables + tables_len);
		}
		buf.insert(buf.end(), img, img + img_len);
		size_t len = buf.size();
		buf.resize(len + 2);
		SWFRecomp::stripInvalidJpegMarkers(buf.data(), len);
		SWFRecomp::appendTrailingEoiIfMissing(buf.data(), len, buf.size());
		// s27: Flash-faithful decode (IJG ISLOW + DCT-scaled chroma), stb fallback.
		pixels = SWFRecomp::decodeJpegRgb(buf.data(), len, &w, &h, "AVM2 DefineBits*");
		comp = 3;
	}
	else if (fmt == SWFRecomp::JpegTagFormat::Png
	         || fmt == SWFRecomp::JpegTagFormat::Gif)
	{
		pixels = stbi_load_from_memory(img, (int) img_len, &w, &h, &comp, 4);
		channels = 4;
	}
	if (pixels == NULL || w <= 0 || h <= 0)
	{
		if (pixels != NULL) stbi_image_free(pixels);
		return false;
	}

	// DefineBitsJPEG3/4 alpha plane (JPEG content only — a PNG/GIF payload
	// carries its own alpha and the section is ignored, as in swf.cpp).
	std::vector<uint8_t> alpha;
	if (alpha_z != NULL && alpha_z_len > 0
	    && fmt == SWFRecomp::JpegTagFormat::Jpeg)
	{
		alpha.resize((size_t) w * h);
		uLongf alen = (uLongf) alpha.size();
		if (uncompress(alpha.data(), &alen, (const Bytef*) alpha_z,
		               (uLong) alpha_z_len) != Z_OK
		    || (size_t) alen != alpha.size())
		{
			alpha.clear();
		}
	}

	out.assign((size_t) w * h * 4, 0);
	for (size_t i = 0; i < (size_t) w * h; i++)
	{
		const uint8_t* px = pixels + i * (size_t) channels;
		const uint8_t a = !alpha.empty() ? alpha[i] : (channels == 4 ? px[3] : 0xFF);
		// A JPEG's colour is premultiplied, and Flash clamps it to the alpha
		// (Ruffle decode_define_bits_jpeg); a PNG or GIF is straight.
		for (int c = 0; c < 3; c++)
			out[i * 4 + c] = channels == 4 ? (uint8_t) straight_level(px[c], a) : std::min(px[c], a);
		out[i * 4 + 3] = a;
	}
	stbi_image_free(pixels);
	out_w = (uint32_t) w;
	out_h = (uint32_t) h;
	return true;
}

struct BinaryAsset
{
	uint16_t char_id;
	std::vector<uint8_t> bytes;
};

struct SoundAsset
{
	uint16_t char_id;
	uint8_t format, rate, sample_size, stereo;
	uint32_t sample_count;
	uint32_t data_size;
	// Full payload (all remaining tag bytes, incl. the 2-byte MP3 seek
	// prefix) — emitted so the runtime mixer can decode and play it.
	std::vector<uint8_t> payload;
};

struct TOp
{
	uint8_t kind = 0;
	uint16_t flags = 0;
	uint8_t visible = 1;
	uint16_t char_id = 0;
	uint16_t depth = 0;
	uint16_t clip_depth = 0;
	uint16_t ratio = 0;
	bool has_name = false;
	std::string name;
	Matrix mtx;
	bool has_filters = false;
	std::vector<TagFilterRec> filters;
	CxformRec cx;
	uint8_t blend_mode = 0;
	uint8_t bitmap_cache = 0;
};

// Flag bits mirror AVM2_TLF_* in avm2_abc.h.
enum
{
	TLF_HAS_CHAR = 1 << 0,
	TLF_MOVE = 1 << 1,
	TLF_HAS_MATRIX = 1 << 2,
	TLF_HAS_NAME = 1 << 3,
	TLF_HAS_CLIP_DEPTH = 1 << 4,
	TLF_HAS_RATIO = 1 << 5,
	TLF_HAS_VISIBLE = 1 << 6,
	TLF_HAS_FILTERS = 1 << 7,
	TLF_HAS_CXFORM = 1 << 8,
	TLF_HAS_BLEND = 1 << 9,
	TLF_HAS_CACHE = 1 << 10,
};

struct Timeline
{
	uint16_t char_id = 0;
	uint32_t declared_frames = 0;
	std::vector<std::vector<TOp>> frames;   // closed frames (ShowFrame)
	std::vector<TOp> current;               // ops since the last ShowFrame
	std::vector<std::pair<uint32_t, std::string>> labels;
	bool has_end_tag = false;  // stream terminated on TAG_END

	void showFrame()
	{
		frames.push_back(current);
		current.clear();
	}
	void finish()
	{
		// Trailing ops without a ShowFrame still form a (partial) frame —
		// zero-frame sprites keep frame_count 0 when there are no ops.
		if (!current.empty())
		{
			frames.push_back(current);
			current.clear();
		}
	}
};

struct CharInfo
{
	uint16_t char_id;
	uint8_t kind;  // AVM2_CHAR_*
	int32_t bounds[4] = { 0, 0, 0, 0 };
	bool has_text = false;
	std::string init_text;
	// Stroke-EXCLUSIVE box (SWF19 DefineShape4 `EdgeBounds` / DefineMorphShape2
	// `StartEdgeBounds`), which AVM2 `DisplayObject.getRect` reports where
	// `getBounds` reports `bounds` above. Absent on DefineShape1-3 and
	// DefineMorphShape1, where Ruffle (swf/src/read.rs) substitutes the shape
	// bounds — so `has_edge == false` means "fall back to bounds".
	int32_t edge[4] = { 0, 0, 0, 0 };
	bool has_edge = false;
};

// Full DefineEditText data (flag bits mirror AVM2_ETF_* in avm2_abc.h).
struct EditTextDef
{
	uint16_t char_id = 0;
	uint16_t flags = 0;
	uint16_t font_id = 0;
	bool has_font_class = false;
	std::string font_class;
	uint16_t font_height = 0;
	uint32_t color_rgba = 0;
	uint16_t max_length = 0;
	uint8_t align = 0;
	uint16_t left_margin = 0, right_margin = 0;
	// Indent is documented UI16 but is really SI16 (Ruffle swf/src/read.rs:2413
	// carries the same note): DefineEditText tags in the wild carry negative
	// indents, and reading them unsigned turns -1638px into +1638px and
	// -10px into +3267px -- which then also breaks line wrapping, because a
	// 3267px first-line indent leaves room for one glyph.
	int16_t indent = 0;
	int16_t leading = 0;
	std::string variable_name;
	bool has_text = false;
	std::string raw_text;
	// CSMTextSettings (tag 74).
	bool has_render_settings = false;
	uint8_t aa_advanced = 0;
	uint8_t grid_fit = 0;
	float cs_thickness = 0, cs_sharpness = 0;
};

// DefineFont2/3 measurement data + glyph outlines (RWK-2: the outlines feed
// the runtime CPU rasterizer behind BitmapData.draw(TextField)).
struct FontDef
{
	uint16_t font_id = 0;
	std::string name;
	bool bold = false, italic = false, has_layout = false;
	uint16_t em_square = 1024;
	int32_t ascent = 0, descent = 0, leading = 0;
	std::vector<uint16_t> codes;
	// SWF DefineFont2/3 ADVANCETABLE entries are UNSIGNED 16-bit (Ruffle
	// swf/src/read.rs:1079 `read_u16`, swf::Glyph::advance is u16). Keeping
	// them in an int16 truncated any advance >= 32768 to a negative number —
	// e.g. a upem-1000 face with a 1600-unit advance embedded at em 20480
	// lands exactly on 32768 and measured as -32px.
	std::vector<int32_t> advances;
	// Flattened contour polylines in font units (quadratic curves subdivided
	// at parse time; f32 and unrounded, like Ruffle's). Contours of glyph g
	// are contour indices [glyph_contour_start[g], glyph_contour_start[g+1]);
	// contour k's points are pair indices [k == glyph_contour_start[g] ?
	// glyph_pt_start[g] : contour_ends[k-1], contour_ends[k]) into glyph_pts.
	std::vector<float> glyph_pts;               // x,y pairs
	std::vector<uint32_t> glyph_pt_start;       // nglyphs+1
	std::vector<uint32_t> glyph_contour_ends;   // absolute pair indices
	std::vector<uint32_t> glyph_contour_start;  // nglyphs+1
	// The same outlines before flattening, for the quality=LOW scan: rows
	// {command, x, y} in path_data's commands (5 move, 2 line, 3 control,
	// 4 anchor). glyph_path_start holds row indices.
	std::vector<std::array<int32_t, 3>> glyph_path;
	std::vector<uint32_t> glyph_path_start;     // nglyphs+1
	int zones = 0;   // 1 + CSMTableHint of its DefineFontAlignZones, else 0
	std::vector<std::array<float, 3>> zone_rows;   // font_zones.hpp
	std::vector<std::array<int32_t, 3>> kerning;   // left, right, font units; sorted
};

// One placed glyph of a DefineText/2 (StaticText). Mined from the tag's
// GLYPHENTRY runs (font/color spans + per-glyph index + advance) into
// field-local twips, mirroring the AVM1 recompiler's DefineText parse
// (swf.cpp). scale is resolved at emission (text_height / font em square) so
// a DefineText that references a font defined later still scales correctly.
struct StaticGlyphDef
{
	uint16_t font_id = 0;
	uint32_t glyph = 0;
	int32_t x_twips = 0;      // pen x, field-local twips
	int32_t y_twips = 0;      // baseline y, field-local twips
	uint16_t text_height = 0; // twips; scale = text_height / em at emit
	uint32_t color = 0;       // 0xRRGGBB (straight)
};

struct StaticTextDef
{
	uint16_t char_id = 0;
	std::vector<StaticGlyphDef> glyphs;
	// Non-identity TextMatrix linear part: glyph x/y are then text-space pen
	// and the runtime composes world * matrix (Avm2StaticTextData.has_matrix).
	bool has_matrix = false;
	float m_a = 1, m_b = 0, m_c = 0, m_d = 1;
	int32_t m_tx = 0, m_ty = 0;
};

// LSB-first SWF bit reader for glyph SHAPE records.
struct GlyphBitReader
{
	const uint8_t* p;
	const uint8_t* end;
	uint32_t bit = 0;  // bits consumed in *p

	uint32_t ub(uint32_t n)
	{
		uint32_t v = 0;
		for (uint32_t i = 0; i < n; i++)
		{
			if (p >= end) return v << (n - i);
			v = (v << 1) | ((*p >> (7 - bit)) & 1);
			if (++bit == 8) { bit = 0; p++; }
		}
		return v;
	}
	int32_t sb(uint32_t n)
	{
		uint32_t v = ub(n);
		if (n > 0 && (v & (1u << (n - 1)))) v |= ~((1u << n) - 1);
		return (int32_t) v;
	}
};

// Raph Levien glyph flattening (lyon Levien schedule at Ruffle's glyph
// tolerance) lives in abc/abc_glyph_flatten.hpp, shared with the device-font
// outline emitter so both glyph pipelines flatten identically.

// Parse one glyph SHAPE (no styles): flatten contours into fd. Quadratic
// curves are subdivided on lyon's adaptive Levien schedule at Ruffle's own
// glyph tolerance (abc_glyph_flatten.hpp). This used to be a fixed 8
// equal-parameter chords on the reasoning that "glyphs render at text sizes,
// where that is well under half a pixel of error" — at a 20480-em face and a
// 96 px text height that left ~0.11 device px, which is what the AVM2 text
// image comparisons were losing run-edge pixels to.
static void parseGlyphShape(const uint8_t* p, const uint8_t* end, FontDef& fd)
{
	GlyphBitReader r{p, end};
	uint32_t fill_bits = r.ub(4);
	uint32_t line_bits = r.ub(4);
	int32_t px = 0, py = 0;
	std::vector<float> cur;  // x,y pairs of the open contour
	auto raw = [&](int32_t cmd, int32_t x, int32_t y) {
		fd.glyph_path.push_back({ { cmd, x, y } });
	};
	auto start = [&]() {
		if (!cur.empty()) return;
		cur.push_back((float) px);
		cur.push_back((float) py);
		raw(5, px, py);
	};

	auto flush = [&]() {
		if (cur.size() >= 6)  // a fillable contour needs >= 3 points
		{
			fd.glyph_pts.insert(fd.glyph_pts.end(), cur.begin(), cur.end());
			fd.glyph_contour_ends.push_back((uint32_t) (fd.glyph_pts.size() / 2));
		}
		cur.clear();
	};

	for (;;)
	{
		if (r.p >= r.end) break;
		if (r.ub(1) == 0)  // non-edge record
		{
			uint32_t flags = r.ub(5);
			if (flags == 0) break;  // EndShapeRecord
			if (flags & 0x10) break;  // StateNewStyles: invalid in a glyph
			if (flags & 0x01)  // MoveTo (absolute)
			{
				uint32_t nb = r.ub(5);
				px = r.sb(nb);
				py = r.sb(nb);
				flush();
			}
			if (flags & 0x02) r.ub(fill_bits);  // FillStyle0
			if (flags & 0x04) r.ub(fill_bits);  // FillStyle1
			if (flags & 0x08) r.ub(line_bits);  // LineStyle
		}
		else if (r.ub(1))  // straight edge
		{
			uint32_t nb = r.ub(4) + 2;
			int32_t dx = 0, dy = 0;
			if (r.ub(1)) { dx = r.sb(nb); dy = r.sb(nb); }
			else if (r.ub(1)) dy = r.sb(nb);
			else dx = r.sb(nb);
			start();
			px += dx;
			py += dy;
			cur.push_back((float) px);
			cur.push_back((float) py);
			raw(2, px, py);
		}
		else  // curved edge (quadratic)
		{
			uint32_t nb = r.ub(4) + 2;
			int32_t cdx = r.sb(nb), cdy = r.sb(nb);
			int32_t adx = r.sb(nb), ady = r.sb(nb);
			float x0 = (float) px, y0 = (float) py;
			float cx = (float) (px + cdx), cy = (float) (py + cdy);
			float ax = (float) (px + cdx + adx), ay = (float) (py + cdy + ady);
			start();
			// Ruffle flattens a glyph outline with lyon's Levien schedule at
			// FillOptions::DEFAULT_TOLERANCE (0.1 px = 2.0 glyph units, since
			// register_shape tessellates glyphs at scale 1.0 and reads a glyph
			// coordinate as one twip).  The old fixed 8 equal-parameter chords
			// left up to dev/64 of error, ~30x the integer-unit quantisation on
			// a 20480-em face, and that error is what the AVM2 text image tests
			// were losing run-edge pixels to.
			// The flattened points stay f32 and unrounded, as in Ruffle
			// (glyphQuadSample).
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
			raw(3, px + cdx, py + cdy);
			px += cdx + adx;
			py += cdy + ady;
			raw(4, px, py);
		}
	}
	flush();
}

struct ButtonRec
{
	uint16_t char_id;
	uint16_t depth;
	uint8_t state_flags;
	Matrix mtx;
	CxformRec cx;
	std::vector<TagFilterRec> filters;
	uint8_t blend_mode = 0;
};

struct ButtonDef
{
	uint16_t char_id;
	bool track_as_menu = false;
	std::vector<ButtonRec> records;
};

struct Scanner
{
	std::vector<Timeline> timelines;
	std::vector<CharInfo> chars;
	std::vector<ButtonDef> buttons;
	std::vector<EditTextDef> edittexts;
	std::vector<FontDef> fonts;
	// DefineFont4 (CFF / EMBEDDED_CFF) faces: name, style and the OpenType
	// OS/2 typo ascender/descender + head unitsPerEm, for flash.text.engine
	// TextLine metrics (s24 w2-avm2-small-natives). Glyphs are not decoded.
	struct Cff4Def { std::string name; bool bold, italic; int asc, desc, upem; std::vector<std::pair<uint32_t, uint32_t>> adv;
		// s27: the FontData blob and FontID, for the glyph outlines
		// (abc_devicefont.cpp emitCff4OutlineFont -> Avm2Cff4FontData.outlines).
		uint16_t font_id = 0; std::vector<uint8_t> data; };
	std::vector<Cff4Def> cff4;
	std::vector<StaticTextDef> statictexts;
	std::vector<BitmapAsset> bitmaps;
	// JPEGTables (tag 8) payload: the shared tables a plain DefineBits needs.
	std::vector<uint8_t> jpeg_tables;
	std::vector<BinaryAsset> binaries;
	std::vector<SoundAsset> sounds;
	struct CsmSettings
	{
		uint16_t char_id;
		uint8_t aa_advanced, grid_fit;
		float thickness, sharpness;
	};
	std::vector<CsmSettings> csm;
	std::vector<std::pair<uint32_t, std::string>> scenes;  // (offset, name)
	std::vector<std::pair<uint32_t, std::string>> scene_labels;
	uint32_t bg_color = 0xFFFFFF;
	bool bg_seen = false;

	void parsePlace(ByteReader r, int tag_code, Timeline& tl)
	{
		TOp op;
		op.kind = 0;
		if (tag_code == TAG_PLACE_OBJECT)
		{
			op.char_id = r.u16();
			op.depth = r.u16();
			op.mtx = parseMatrix(r);
			op.flags = TLF_HAS_CHAR | TLF_HAS_MATRIX;
			// PlaceObject (v1) carries a trailing CXFORM only when the tag
			// body has bytes left (Ruffle read.rs read_place_object).
			if (r.ok(1))
			{
				op.cx = parseCxform(r, false);
				op.flags |= TLF_HAS_CXFORM;
			}
			tl.current.push_back(op);
			return;
		}
		bool is_po3 = (tag_code == TAG_PLACE_OBJECT3);
		uint8_t flags = r.u8();
		uint8_t flags2 = is_po3 ? r.u8() : 0;
		bool has_clip_actions = (flags & 0x80) != 0;
		bool has_clip_depth = (flags & 0x40) != 0;
		bool has_name = (flags & 0x20) != 0;
		bool has_ratio = (flags & 0x10) != 0;
		bool has_color = (flags & 0x08) != 0;
		bool has_matrix = (flags & 0x04) != 0;
		bool has_char = (flags & 0x02) != 0;
		bool move = (flags & 0x01) != 0;
		bool has_filters = (flags2 & 0x01) != 0;
		bool has_blend = (flags2 & 0x02) != 0;
		bool has_cache = (flags2 & 0x04) != 0;
		bool has_class_name = (flags2 & 0x08) != 0;
		bool has_image = (flags2 & 0x10) != 0;
		bool has_visible = (flags2 & 0x20) != 0;
		bool has_bg = (flags2 & 0x40) != 0;
		(void) has_clip_actions;

		op.depth = r.u16();
		// ClassName present iff HAS_CLASS_NAME, or an image with NO character
		// id (Ruffle read.rs:1911 — the SWF19 spec's "HasImage && HasChar"
		// wording is wrong; a bitmap placed by id has no className).
		if (is_po3 && (has_class_name || (has_image && !has_char)))
		{
			r.cstr();
		}
		if (has_char)
		{
			op.char_id = r.u16();
			op.flags |= TLF_HAS_CHAR;
		}
		if (move) op.flags |= TLF_MOVE;
		if (has_matrix)
		{
			op.mtx = parseMatrix(r);
			op.flags |= TLF_HAS_MATRIX;
		}
		if (has_color)
		{
			op.cx = parseCxform(r, true);
			op.flags |= TLF_HAS_CXFORM;
		}
		if (has_ratio)
		{
			op.ratio = r.u16();
			op.flags |= TLF_HAS_RATIO;
		}
		if (has_name)
		{
			op.name = r.cstr();
			op.has_name = true;
			op.flags |= TLF_HAS_NAME;
		}
		if (has_clip_depth)
		{
			op.clip_depth = r.u16();
			op.flags |= TLF_HAS_CLIP_DEPTH;
		}
		if (is_po3)
		{
			if (has_filters)
			{
				// An empty list is meaningful (it CLEARS the depth's filters),
				// so the flag rides on the op, not on a non-zero count.
				readFilterList(r, op.filters);
				op.has_filters = true;
				op.flags |= TLF_HAS_FILTERS;
			}
			if (has_blend)
			{
				op.blend_mode = r.u8();
				op.flags |= TLF_HAS_BLEND;
			}
			if (has_cache)
			{
				op.bitmap_cache = r.u8();
				op.flags |= TLF_HAS_CACHE;
			}
			if (has_visible)
			{
				op.visible = r.u8();
				op.flags |= TLF_HAS_VISIBLE;
			}
			if (has_bg) r.u32();
		}
		tl.current.push_back(op);
	}

	void parseButton(ByteReader r, int tag_code)
	{
		ButtonDef bd;
		bd.char_id = r.u16();
		if (tag_code == TAG_DEFINE_BUTTON2)
		{
			bd.track_as_menu = (r.u8() & 1) != 0;
			r.u16();  // action offset
		}
		while (r.ok(1))
		{
			uint8_t rec_flags = r.u8();
			if (rec_flags == 0) break;
			ButtonRec rec;
			rec.state_flags = rec_flags & 0x0F;
			rec.char_id = r.u16();
			rec.depth = r.u16();
			rec.mtx = parseMatrix(r);
			if (tag_code == TAG_DEFINE_BUTTON2)
			{
				rec.cx = parseCxform(r, true);
				if (rec_flags & 0x10) readFilterList(r, rec.filters);
				if (rec_flags & 0x20) rec.blend_mode = r.u8();
			}
			bd.records.push_back(rec);
		}
		buttons.push_back(bd);
	}

	// `edge_kind` selects how the tag's stroke-exclusive EdgeBounds RECT is
	// reached, per SWF19: 0 = the tag has none (DefineShape1-3,
	// DefineMorphShape1, DefineVideoStream); 1 = DefineShape4, where EdgeBounds
	// directly follows ShapeBounds; 2 = DefineMorphShape2, where StartBounds is
	// followed by EndBounds and only then by StartEdgeBounds. Reading further
	// into `r` is free — it is a by-value cursor the caller discards.
	void defineChar(ByteReader r, uint8_t kind, bool has_rect_bounds,
	                int edge_kind = 0)
	{
		CharInfo ci;
		ci.char_id = r.u16();
		ci.kind = kind;
		if (has_rect_bounds)
		{
			skipRect(r, ci.bounds);
			if (edge_kind == 2) skipRect(r, nullptr);  // EndBounds
			if (edge_kind != 0)
			{
				skipRect(r, ci.edge);
				ci.has_edge = true;
			}
		}
		chars.push_back(ci);
	}

	// DefineText/2: register the placeable StaticText character (bounds) AND
	// mine its GLYPHENTRY runs into field-local glyph placements, mirroring the
	// AVM1 recompiler's DefineText parse (swf.cpp). The AVM2/ABC path previously
	// kept only the bounds; the placements feed the same glyph raster/tessellation
	// as EditText. The text-record pen (x/y) and font/height/color spans PERSIST
	// across TEXTRECORDs per SWF spec §11.3; an XOffset/YOffset sets the pen
	// absolutely relative to the text-matrix origin, a glyph advance moves it.
	void parseDefineText(ByteReader body, bool has_alpha)
	{
		CharInfo ci;
		ci.char_id = body.u16();
		ci.kind = 3;  // TEXT
		skipRect(body, ci.bounds);
		chars.push_back(ci);

		StaticTextDef st;
		st.char_id = ci.char_id;

		Matrix m = parseMatrix(body);
		int32_t base_tx = m.tx, base_ty = m.ty;
		// A scaled/rotated TextMatrix: keep the pen in text space and hand the
		// whole matrix to the runtime (glyph = T * {height/em, pen}, Ruffle
		// text.rs render_self). The translation-only case keeps the legacy
		// baked-in T.t, so its generated tables are byte-identical.
		if (m.a != 1.0f || m.b != 0.0f || m.c != 0.0f || m.d != 1.0f)
		{
			st.has_matrix = true;
			st.m_a = m.a;
			st.m_b = m.b;
			st.m_c = m.c;
			st.m_d = m.d;
			st.m_tx = m.tx;
			st.m_ty = m.ty;
			base_tx = 0;
			base_ty = 0;
		}
		uint8_t glyph_bits = body.u8();
		uint8_t advance_bits = body.u8();

		// Running text-record state (persists across records).
		int32_t pen_x = base_tx, pen_y = base_ty;
		uint16_t font_id = 0;
		uint16_t text_height = 0;
		uint32_t color = 0;  // 0xRRGGBB, SWF default black

		size_t guard = 0;
		while (body.ok(1))
		{
			if (++guard > 10000) break;
			uint8_t flags = body.u8();
			if (flags == 0) break;  // end of TEXTRECORDs
			bool has_font = (flags & 0x08) != 0;
			bool has_color = (flags & 0x04) != 0;
			bool has_y = (flags & 0x02) != 0;
			bool has_x = (flags & 0x01) != 0;

			if (has_font) font_id = body.u16();
			if (has_color)
			{
				uint8_t r = body.u8(), g = body.u8(), b = body.u8();
				const uint32_t clear = has_alpha ? 255u - body.u8() : 0u;   // DefineText2; 0 = opaque
				color = clear << 24 | ((uint32_t) r << 16) | ((uint32_t) g << 8) | b;
			}
			if (has_x) pen_x = base_tx + (int16_t) body.u16();
			if (has_y) pen_y = base_ty + (int16_t) body.u16();
			if (has_font) text_height = body.u16();  // twips
			uint8_t glyph_count = body.u8();

			BitReader gr(body);
			for (uint8_t i = 0; i < glyph_count; i++)
			{
				uint32_t glyph = gr.ub(glyph_bits);
				int32_t advance = gr.sb(advance_bits);
				StaticGlyphDef gp;
				gp.font_id = font_id;
				gp.glyph = glyph;
				gp.x_twips = pen_x;
				gp.y_twips = pen_y;
				gp.text_height = text_height;
				gp.color = color;
				st.glyphs.push_back(gp);
				pen_x += advance;
			}
			gr.align();  // GLYPHENTRY run is bit-packed; realign for next record
		}

		if (!st.glyphs.empty()) statictexts.push_back(st);
	}

	// Scan one tag stream (main or sprite body) into `tl`. Returns after
	// TAG_END or when the reader is exhausted.
	void scanStream(ByteReader& r, Timeline& tl, bool is_root)
	{
		while (r.ok(2))
		{
			uint16_t cl = r.u16();
			uint16_t code = cl >> 6;
			uint32_t len = cl & 0x3F;
			if (len == 0x3F) len = r.u32();
			if (!r.ok(len)) break;
			ByteReader body = { r.p, r.p + len };
			r.skip(len);

			switch (code)
			{
				case TAG_END:
					tl.has_end_tag = true;
					return;
				case TAG_SHOW_FRAME:
					tl.showFrame();
					break;
				case TAG_PLACE_OBJECT:
				case TAG_PLACE_OBJECT2:
				case TAG_PLACE_OBJECT3:
					parsePlace(body, code, tl);
					break;
				case TAG_REMOVE_OBJECT:
				case TAG_REMOVE_OBJECT2:
				{
					TOp op;
					op.kind = 1;
					if (code == TAG_REMOVE_OBJECT) body.u16();  // char id
					op.depth = body.u16();
					tl.current.push_back(op);
					break;
				}
				case TAG_FRAME_LABEL:
				{
					std::string label = body.cstr();
					tl.labels.push_back({ (uint32_t) tl.frames.size(), label });
					break;
				}
				default:
					if (is_root) defineTag(body, code);
					break;
			}
		}
	}

	// A tag that gives a character its id, which is the first word of the body.
	static bool definesCharacter(uint16_t code)
	{
		switch (code)
		{
			case TAG_DEFINE_SHAPE: case TAG_DEFINE_SHAPE2: case TAG_DEFINE_SHAPE3: case TAG_DEFINE_SHAPE4:
			case TAG_DEFINE_MORPH_SHAPE: case TAG_DEFINE_MORPH_SHAPE2:
			case TAG_DEFINE_BITS: case TAG_DEFINE_BITS_JPEG2: case TAG_DEFINE_BITS_JPEG3: case TAG_DEFINE_BITS_JPEG4:
			case TAG_DEFINE_BITS_LOSSLESS: case TAG_DEFINE_BITS_LOSSLESS2:
			case TAG_DEFINE_TEXT: case TAG_DEFINE_TEXT2: case TAG_DEFINE_EDIT_TEXT:
			case TAG_DEFINE_FONT: case TAG_DEFINE_FONT2: case TAG_DEFINE_FONT3: case TAG_DEFINE_FONT4:
			case TAG_DEFINE_BUTTON: case TAG_DEFINE_BUTTON2: case TAG_DEFINE_SPRITE:
			case TAG_DEFINE_SOUND: case TAG_DEFINE_VIDEO_STREAM: case TAG_DEFINE_BINARY_DATA:
				return true;
			default:
				return false;
		}
	}

	std::set<uint16_t> taken_ids;

	void defineTag(ByteReader body, uint16_t code)
	{
		// An id that is taken keeps its first definition, whatever the kinds of
		// the two (Flash Player 32, regression/avm2_taken_ids).
		if (definesCharacter(code) && body.ok(2))
		{
			const uint16_t id = (uint16_t) (body.p[0] | (body.p[1] << 8));
			if (!taken_ids.insert(id).second) return;
		}

		switch (code)
		{
			case TAG_SET_BACKGROUND_COLOR:
			{
				uint32_t rr = body.u8(), gg = body.u8(), bb = body.u8();
				// FP keeps only the FIRST SetBackgroundColor.
				if (!bg_seen)
				{
					bg_color = (rr << 16) | (gg << 8) | bb;
					bg_seen = true;
				}
				break;
			}
			case TAG_DEFINE_SHAPE:
			case TAG_DEFINE_SHAPE2:
			case TAG_DEFINE_SHAPE3:
			case TAG_DEFINE_SHAPE4:
				defineChar(body, 0 /* SHAPE */, true,
				           code == TAG_DEFINE_SHAPE4 ? 1 : 0);
				break;
			case TAG_DEFINE_MORPH_SHAPE:
			case TAG_DEFINE_MORPH_SHAPE2:
				defineChar(body, 6 /* MORPHSHAPE */, true,
				           code == TAG_DEFINE_MORPH_SHAPE2 ? 2 : 0);
				break;
			case TAG_DEFINE_TEXT:
			case TAG_DEFINE_TEXT2:
				parseDefineText(body, code == TAG_DEFINE_TEXT2);
				break;
			case TAG_DEFINE_EDIT_TEXT:
			{
				CharInfo ci;
				EditTextDef et;
				ci.char_id = body.u16();
				et.char_id = ci.char_id;
				ci.kind = 4;  // EDITTEXT
				skipRect(body, ci.bounds);
				uint8_t f1 = body.u8();
				uint8_t f2 = body.u8();
				bool has_text = (f1 & 0x80) != 0;
				bool has_text_color = (f1 & 0x04) != 0;
				bool has_max_length = (f1 & 0x02) != 0;
				bool has_font = (f1 & 0x01) != 0;
				bool has_font_class = (f2 & 0x80) != 0;
				bool has_layout = (f2 & 0x20) != 0;
				// Flag bits mirror AVM2_ETF_* (avm2_abc.h).
				if (f1 & 0x40) et.flags |= 1 << 0;   // word wrap
				if (f1 & 0x20) et.flags |= 1 << 1;   // multiline
				if (f1 & 0x10) et.flags |= 1 << 2;   // password
				if (f1 & 0x08) et.flags |= 1 << 3;   // read only
				if (f2 & 0x40) et.flags |= 1 << 4;   // auto size
				if (f2 & 0x10) et.flags |= 1 << 5;   // no select
				if (f2 & 0x08) et.flags |= 1 << 6;   // border
				if (f2 & 0x04) et.flags |= 1 << 7;   // was static
				if (f2 & 0x02) et.flags |= 1 << 8;   // html
				if (f2 & 0x01) et.flags |= 1 << 9;   // use outlines
				if (has_font) et.flags |= 1 << 10;
				if (has_font_class) et.flags |= 1 << 11;
				if (has_text_color) et.flags |= 1 << 12;
				if (has_max_length) et.flags |= 1 << 13;
				if (has_layout) et.flags |= 1 << 14;
				if (has_text) et.flags |= 1 << 15;
				if (has_font) et.font_id = body.u16();
				if (has_font_class)
				{
					et.has_font_class = true;
					et.font_class = body.cstr();
				}
				if (has_font) et.font_height = body.u16();
				if (has_text_color)
				{
					uint32_t rr = body.u8(), gg = body.u8(), bb = body.u8(),
					         aa = body.u8();
					et.color_rgba = (rr << 24) | (gg << 16) | (bb << 8) | aa;
				}
				if (has_max_length) et.max_length = body.u16();
				if (has_layout)
				{
					et.align = body.u8();
					et.left_margin = body.u16();
					et.right_margin = body.u16();
					et.indent = (int16_t) body.u16();
					et.leading = (int16_t) body.u16();
				}
				et.variable_name = body.cstr();
				if (has_text)
				{
					et.has_text = true;
					et.raw_text = std::string();  // filled below alongside ci
				}
				if (has_text)
				{
					ci.has_text = true;
					std::string raw = body.cstr();
					et.raw_text = raw;
					bool is_html = (f2 & 0x02) != 0;
					if (!is_html)
					{
						ci.init_text = raw;
					}
					else
					{
						// TextField.text returns the PLAIN text: tags
						// stripped, </p> becomes a newline, basic
						// entities decoded.
						std::string out;
						for (size_t i = 0; i < raw.size(); )
						{
							if (raw[i] == '<')
							{
								size_t close = raw.find('>', i);
								std::string tag = raw.substr(i + 1,
									close == std::string::npos ? std::string::npos
									                           : close - i - 1);
								if (tag == "/p" || tag == "/P") out += '\n';
								i = (close == std::string::npos) ? raw.size()
								                                 : close + 1;
							}
							else if (raw.compare(i, 5, "&amp;") == 0)
							{
								out += '&';
								i += 5;
							}
							else if (raw.compare(i, 4, "&lt;") == 0)
							{
								out += '<';
								i += 4;
							}
							else if (raw.compare(i, 4, "&gt;") == 0)
							{
								out += '>';
								i += 4;
							}
							else if (raw.compare(i, 6, "&quot;") == 0)
							{
								out += '"';
								i += 6;
							}
							else if (raw.compare(i, 6, "&apos;") == 0)
							{
								out += '\'';
								i += 6;
							}
							else
							{
								out += raw[i++];
							}
						}
						ci.init_text = out;
					}
				}
				chars.push_back(ci);
				edittexts.push_back(et);
				break;
			}
			case TAG_DEFINE_FONT_ALIGN_ZONES:
			{
				const uint16_t font_id = body.u16();
				const int hint = body.u8() >> 6;
				const auto rows = fontZonesParse(body.p, body.end);
				for (auto& f : fonts)
					if (f.font_id == font_id) { f.zones = 1 + hint; f.zone_rows = rows; }
				break;
			}
			case TAG_CSM_TEXT_SETTINGS:
			{
				uint16_t text_id = body.u16();
				uint8_t bits = body.u8();
				uint8_t use_flash_type = (bits >> 6) & 0x3;
				uint8_t grid = (bits >> 3) & 0x7;
				uint32_t th = body.u32();
				uint32_t sh = body.u32();
				CsmSettings cs;
				cs.char_id = text_id;
				cs.aa_advanced = use_flash_type != 0;
				cs.grid_fit = grid > 2 ? 0 : (uint8_t) grid;
				memcpy(&cs.thickness, &th, 4);
				memcpy(&cs.sharpness, &sh, 4);
				csm.push_back(cs);
				break;
			}
			case TAG_DEFINE_FONT4:
			{
				// SWF 10 spec: FontID u16; flags u8 (reserved:5, HasFontData,
				// Italic, Bold); FontName (NUL-terminated); FontData = an
				// OpenType/CFF file. Walk its table directory for OS/2
				// sTypoAscender/sTypoDescender (offsets 68/70) and head
				// unitsPerEm (offset 18). A face without font data or
				// without a head table is skipped (runtime keeps 12 / 3).
				Scanner::Cff4Def cd;
				cd.font_id = body.u16();
				uint8_t fl = body.u8();
				cd.italic = (fl & 0x02) != 0;
				cd.bold = (fl & 0x01) != 0;
				while (body.p < body.end && *body.p != 0) cd.name += (char) *body.p++;
				if (body.p < body.end) body.p++;
				const uint8_t* f = body.p;
				size_t flen = (size_t) (body.end - body.p);
				auto be16 = [&](size_t o) -> uint32_t { return o + 2 <= flen ? ((uint32_t) f[o] << 8) | f[o + 1] : 0; };
				auto be32 = [&](size_t o) -> uint32_t { return o + 4 <= flen ? (be16(o) << 16) | be16(o + 2) : 0; };
				cd.asc = cd.desc = 0; cd.upem = 0;
				uint32_t nt = (fl & 0x04) ? be16(4) : 0;
				size_t hhea = 0, hmtx = 0, cmap = 0;
				for (uint32_t t = 0; t < nt; t++)
				{
					size_t rec = 12 + 16 * (size_t) t;
					if (rec + 16 > flen) break;
					uint32_t off = be32(rec + 8);
					if (memcmp(f + rec, "OS/2", 4) == 0)
					{
						cd.asc = (int16_t) be16((size_t) off + 68);
						cd.desc = (int16_t) be16((size_t) off + 70);
					}
					else if (memcmp(f + rec, "head", 4) == 0)
						cd.upem = (int) be16((size_t) off + 18);
					else if (memcmp(f + rec, "hhea", 4) == 0) hhea = off;
					else if (memcmp(f + rec, "hmtx", 4) == 0) hmtx = off;
					else if (memcmp(f + rec, "cmap", 4) == 0) cmap = off;
				}
				// cmap (format 12, else format 4) -> glyph -> hmtx advance, for
				// TextLine logical widths. Absent tables leave adv empty.
				if (hhea && hmtx && cmap)
				{
					uint32_t nhm = be16(hhea + 34);
					auto advance_of = [&](uint32_t g) -> uint32_t {
						if (nhm == 0) return 0;
						uint32_t i = g < nhm ? g : nhm - 1;
						return be16(hmtx + 4 * (size_t) i);
					};
					size_t sub4 = 0, sub12 = 0;
					uint32_t nsub = be16(cmap + 2);
					for (uint32_t k = 0; k < nsub; k++)
					{
						size_t r = cmap + 4 + 8 * (size_t) k;
						uint32_t pid = be16(r), eid = be16(r + 2);
						size_t so = cmap + be32(r + 4);
						uint32_t fmt = be16(so);
						if (fmt == 12 && (pid == 0 || (pid == 3 && eid == 10))) sub12 = so;
						else if (fmt == 4 && (pid == 0 || (pid == 3 && eid == 1)) && !sub4) sub4 = so;
					}
					if (sub12)
					{
						uint32_t ng = be32(sub12 + 12);
						for (uint32_t k = 0; k < ng && k < 65536; k++)
						{
							size_t g = sub12 + 16 + 12 * (size_t) k;
							uint32_t c0 = be32(g), c1 = be32(g + 4), g0 = be32(g + 8);
							for (uint32_t c = c0; c <= c1 && c - c0 < 65536; c++)
								cd.adv.push_back({ c, advance_of(g0 + (c - c0)) });
						}
					}
					else if (sub4)
					{
						uint32_t segx2 = be16(sub4 + 6);
						size_t ends = sub4 + 14, starts = ends + segx2 + 2;
						size_t deltas = starts + segx2, ros = deltas + segx2;
						for (uint32_t k = 0; k < segx2 / 2; k++)
						{
							uint32_t e = be16(ends + 2 * k), st = be16(starts + 2 * k);
							uint32_t d = be16(deltas + 2 * k), ro = be16(ros + 2 * k);
							for (uint32_t c = st; c <= e && c != 0xFFFF; c++)
							{
								uint32_t g;
								if (ro == 0) g = (c + d) & 0xFFFF;
								else
								{
									g = be16(ros + 2 * k + ro + 2 * (size_t) (c - st));
									if (g != 0) g = (g + d) & 0xFFFF;
								}
								if (g != 0) cd.adv.push_back({ c, advance_of(g) });
							}
						}
					}
					std::sort(cd.adv.begin(), cd.adv.end());
				}
				if (fl & 0x04) cd.data.assign(f, f + flen);
				if (cd.upem > 0) cff4.push_back(cd);
				break;
			}
			case TAG_DEFINE_FONT2:
			case TAG_DEFINE_FONT3:
			{
				FontDef fd;
				fd.font_id = body.u16();
				uint8_t fflags = body.u8();
				bool font_has_layout = (fflags & 0x80) != 0;
				bool wide_offsets = (fflags & 0x08) != 0;
				bool wide_codes = (fflags & 0x04) != 0;
				fd.italic = (fflags & 0x02) != 0;
				fd.bold = (fflags & 0x01) != 0;
				fd.has_layout = font_has_layout;
				fd.em_square = (code == TAG_DEFINE_FONT3) ? 20480 : 1024;
				body.u8();  // language code
				uint8_t name_len = body.u8();
				for (uint8_t i = 0; i < name_len; i++)
				{
					char c = (char) body.u8();
					if (c != '\0') fd.name += c;
				}
				uint16_t nglyphs = body.u16();
				// Offset table start is the reference point for the glyph
				// offsets and the code-table offset. A 0-glyph device font
				// omits the remaining tables (Ruffle read.rs).
				const uint8_t* offtab = body.p;
				uint32_t code_table_off = 0;
				std::vector<uint32_t> glyph_offsets;
				if (nglyphs > 0)
				{
					glyph_offsets.reserve(nglyphs);
					for (uint16_t i = 0; i < nglyphs; i++)
					{
						glyph_offsets.push_back(wide_offsets ? body.u32()
						                                     : body.u16());
					}
					code_table_off = wide_offsets ? body.u32() : body.u16();
				}
				// The glyph offset table is NOT guaranteed to be sorted: SWFs
				// exist whose DefineFont3 offsets are deliberately out of
				// order, and Ruffle simply seeks to each offset and reads
				// shape records until the EndShapeRecord, with no end bound at
				// all (read.rs:1050). parseGlyphShape stops at the
				// EndShapeRecord too, so the g1 below is only a safety bound —
				// but taking it as glyph_offsets[i + 1] silently DROPS every
				// glyph whose successor offset is smaller. Use the smallest
				// offset strictly greater than g0 instead; on a sorted table
				// that is exactly glyph_offsets[i + 1] / code_table_off, so
				// the blast radius outside out-of-order fonts is nil.
				bool offsets_sorted = true;
				for (uint16_t i = 0; i + 1 < nglyphs; i++)
				{
					if (glyph_offsets[i + 1] <= glyph_offsets[i])
					{
						offsets_sorted = false;
						break;
					}
				}
				// Parse each glyph SHAPE into flattened contour outlines
				// (the CPU rasterizer behind BitmapData.draw(TextField)).
				for (uint16_t i = 0; i < nglyphs; i++)
				{
					fd.glyph_pt_start.push_back(
						(uint32_t) (fd.glyph_pts.size() / 2));
					fd.glyph_contour_start.push_back(
						(uint32_t) (fd.glyph_contour_ends.size()));
					fd.glyph_path_start.push_back((uint32_t) fd.glyph_path.size());
					uint32_t g0 = glyph_offsets[i];
					uint32_t g1;
					if (offsets_sorted)
					{
						g1 = i + 1 < nglyphs ? glyph_offsets[i + 1]
						                     : code_table_off;
					}
					else
					{
						g1 = (uint32_t) (body.end - offtab);
						if (code_table_off > g0 && code_table_off < g1)
						{
							g1 = code_table_off;
						}
						for (uint16_t j = 0; j < nglyphs; j++)
						{
							uint32_t o = glyph_offsets[j];
							if (o > g0 && o < g1) g1 = o;
						}
					}
					if (g1 <= g0 || offtab + g1 > body.end) continue;
					parseGlyphShape(offtab + g0, offtab + g1, fd);
				}
				fd.glyph_pt_start.push_back((uint32_t) (fd.glyph_pts.size() / 2));
				fd.glyph_contour_start.push_back(
					(uint32_t) (fd.glyph_contour_ends.size()));
				fd.glyph_path_start.push_back((uint32_t) fd.glyph_path.size());
				// Jump to the code table.
				if (nglyphs > 0 && offtab + code_table_off <= body.end)
				{
					body.p = offtab + code_table_off;
					for (uint16_t i = 0; i < nglyphs; i++)
					{
						fd.codes.push_back(wide_codes || code == TAG_DEFINE_FONT3
						                   ? body.u16() : body.u8());
					}
					if (font_has_layout)
					{
						fd.ascent = body.u16();
						fd.descent = body.u16();
						fd.leading = (int16_t) body.u16();
						for (uint16_t i = 0; i < nglyphs; i++)
						{
							fd.advances.push_back((int32_t) body.u16());
						}
						// Skip the glyph bounds; the kerning table follows them.
						for (uint16_t i = 0; i < nglyphs && body.p < body.end; i++)
							body.p += (5 + 4 * (*body.p >> 3) + 7) / 8;
						const bool wide = wide_codes || code == TAG_DEFINE_FONT3;
						const uint32_t pairs = body.p < body.end ? body.u16() : 0;
						for (uint32_t i = 0; i < pairs && body.end - body.p >= (wide ? 6 : 4); i++)
						{
							const int32_t l = wide ? body.u16() : body.u8(), r = wide ? body.u16() : body.u8();
							const int32_t units = (int16_t) body.u16();
							if (units != 0) fd.kerning.push_back({ l, r, units });
						}
						std::stable_sort(fd.kerning.begin(), fd.kerning.end(),
							[](const std::array<int32_t, 3>& a, const std::array<int32_t, 3>& b)
							{ return a[0] != b[0] ? a[0] < b[0] : a[1] < b[1]; });
					}
				}
				fonts.push_back(fd);
				// Fonts are not placeable characters: no CharInfo entry.
				break;
			}
			case TAG_DEFINE_BITS:
			case TAG_DEFINE_BITS_JPEG2:
			case TAG_DEFINE_BITS_JPEG3:
			case TAG_DEFINE_BITS_JPEG4:
			{
				// These used to register the character and drop its pixels, so
				// every AVM2 movie with a JPEG-embedded asset read
				// `bitmapData == null`. Decode at recompile time, like the
				// lossless path and like the AVM1 recompiler already does.
				CharInfo ci;
				ci.char_id = body.u16();
				ci.kind = 5;  // BITMAP
				uint32_t alpha_off = 0;
				if (code == TAG_DEFINE_BITS_JPEG3 || code == TAG_DEFINE_BITS_JPEG4)
				{
					alpha_off = body.u32();
					if (code == TAG_DEFINE_BITS_JPEG4) body.u16();  // DeblockParam
				}
				const uint8_t* img = (const uint8_t*) body.p;
				size_t avail = (size_t) (body.end - body.p);
				size_t img_len = avail;
				const uint8_t* alpha_z = NULL;
				size_t alpha_z_len = 0;
				if (alpha_off != 0 && alpha_off <= avail)
				{
					img_len = alpha_off;
					alpha_z = img + alpha_off;
					alpha_z_len = avail - alpha_off;
				}
				BitmapAsset ba;
				ba.char_id = ci.char_id;
				ba.width = 0;
				ba.height = 0;
				ba.transparency = (code == TAG_DEFINE_BITS_JPEG3
				                   || code == TAG_DEFINE_BITS_JPEG4) ? 1 : 0;
				uint32_t w = 0, h = 0;
				if (decodeJpegCharacter(img, img_len,
				                        jpeg_tables.empty() ? NULL : jpeg_tables.data(),
				                        jpeg_tables.size(), alpha_z, alpha_z_len,
				                        w, h, ba.rgba))
				{
					ba.width = w;
					ba.height = h;
					ci.bounds[0] = 0;
					ci.bounds[1] = (int32_t) w * 20;
					ci.bounds[2] = 0;
					ci.bounds[3] = (int32_t) h * 20;
					bitmaps.push_back(ba);
				}
				else
				{
					fprintf(stderr, "AVM2 recompiler: DefineBits char_id=%u: "
					        "image decode failed; no pixel data emitted.\n",
					        ci.char_id);
				}
				chars.push_back(ci);
				break;
			}
			case TAG_JPEG_TABLES:
				// Shared Huffman/quantization tables for plain DefineBits.
				jpeg_tables.assign(body.p, body.end);
				break;
			case TAG_DEFINE_BITS_LOSSLESS:
			case TAG_DEFINE_BITS_LOSSLESS2:
			{
				CharInfo ci;
				ci.char_id = body.u16();
				ci.kind = 5;  // BITMAP
				uint8_t format = body.u8();
				int32_t w = body.u16();
				int32_t h = body.u16();
				ci.bounds[0] = 0;
				ci.bounds[1] = w * 20;
				ci.bounds[2] = 0;
				ci.bounds[3] = h * 20;
				chars.push_back(ci);
				int version = (code == TAG_DEFINE_BITS_LOSSLESS2) ? 2 : 1;
				uint32_t num_colors = 0;
				if (format == 3) num_colors = body.u8();  // BitmapColorTableSize
				BitmapAsset ba;
				ba.char_id = ci.char_id;
				ba.width = (uint32_t) w;
				ba.height = (uint32_t) h;
				ba.transparency = (version == 2) ? 1 : 0;
				// Remaining body bytes are the zlib-compressed pixel data.
				if (body.p < body.end)
				{
					decodeLossless(version, format, (uint32_t) w, (uint32_t) h,
					               num_colors, body.p,
					               (size_t) (body.end - body.p), ba.rgba);
				}
				bitmaps.push_back(ba);
				break;
			}
			case TAG_DEFINE_BINARY_DATA:
			{
				BinaryAsset ba;
				ba.char_id = body.u16();
				body.u32();  // reserved (always 0)
				if (body.p < body.end)
				{
					ba.bytes.assign(body.p, body.end);
				}
				binaries.push_back(ba);
				// Not a placeable character, but record a CharInfo so
				// SymbolClass binding resolution can classify it.
				CharInfo ci;
				ci.char_id = ba.char_id;
				ci.kind = 8;  // OTHER
				chars.push_back(ci);
				break;
			}
			case TAG_DEFINE_SOUND:
			{
				SoundAsset sa;
				sa.char_id = body.u16();
				uint8_t bits = body.u8();
				sa.format = (bits >> 4) & 0x0F;
				sa.rate = (bits >> 2) & 0x03;
				sa.sample_size = (bits >> 1) & 0x01;
				sa.stereo = bits & 0x01;
				sa.sample_count = body.u32();
				// Payload = the remaining tag bytes; Ruffle's SoundInstance
				// size excludes the 2-byte MP3 seek-samples prefix.
				{
					size_t payload = (size_t) (body.end - body.p);
					if (sa.format == 2 && payload >= 2) payload -= 2;
					sa.data_size = (uint32_t) payload;
				}
				if (body.p < body.end)
				{
					sa.payload.assign(body.p, body.end);
				}
				sounds.push_back(sa);
				break;
			}
			case TAG_DEFINE_VIDEO_STREAM:
				defineChar(body, 7 /* VIDEO */, false);
				break;
			case TAG_DEFINE_BUTTON:
			case TAG_DEFINE_BUTTON2:
			{
				CharInfo ci;
				ci.char_id = (uint16_t) (body.p[0] | (body.p[1] << 8));
				ci.kind = 2;  // BUTTON
				chars.push_back(ci);
				parseButton(body, code);
				break;
			}
			case TAG_DEFINE_SPRITE:
			{
				Timeline sub;
				sub.char_id = body.u16();
				sub.declared_frames = body.u16();
				scanStream(body, sub, false);
				sub.finish();
				CharInfo ci;
				ci.char_id = sub.char_id;
				ci.kind = 1;  // SPRITE
				chars.push_back(ci);
				timelines.push_back(sub);
				break;
			}
			case TAG_DEFINE_SCENE_AND_FRAME_LABEL_DATA:
			{
				uint32_t nscenes = body.encodedU32();
				for (uint32_t i = 0; i < nscenes; i++)
				{
					uint32_t off = body.encodedU32();
					std::string name = body.cstr();
					scenes.push_back({ off, name });
				}
				uint32_t nlabels = body.encodedU32();
				for (uint32_t i = 0; i < nlabels; i++)
				{
					uint32_t frame = body.encodedU32();
					std::string label = body.cstr();
					scene_labels.push_back({ frame, label });
				}
				break;
			}
			default:
				break;
		}
	}
};

std::string cEscape(const std::string& s)
{
	std::string out;
	for (char ch : s)
	{
		unsigned char u = (unsigned char) ch;
		if (ch == '"' || ch == '\\')
		{
			out.push_back('\\');
			out.push_back(ch);
		}
		else if (u < 0x20 || u == 0x7F)
		{
			char buf[8];
			snprintf(buf, sizeof(buf), "\\%03o", u);
			out += buf;
		}
		else
		{
			out.push_back(ch);
		}
	}
	return out;
}

std::string fmtFloat(float f)
{
	// %.9g alone can produce "1", which is not a float literal with an f
	// suffix appended; ensure a decimal point or exponent first.
	char buf[64];
	snprintf(buf, sizeof(buf), "%.9g", (double) f);
	if (strchr(buf, '.') == nullptr && strchr(buf, 'e') == nullptr
	    && strchr(buf, 'n') == nullptr /* nan/inf */)
	{
		strcat(buf, ".0");
	}
	strcat(buf, "f");
	return buf;
}

// The table `base` of a filter list, and what its members point to.
void emitTagFilters(std::ostream& out, const std::string& base, const std::vector<TagFilterRec>& filters)
{
	for (size_t fi = 0; fi < filters.size(); fi++)
	{
		const TagFilterRec& fr = filters[fi];
		std::string sfx = base + "_" + std::to_string(fi);
		if (!fr.cm.empty())
		{
			out << "static const float " << sfx << "_cm[] = {";
			for (size_t k = 0; k < fr.cm.size(); k++)
				out << (k ? ", " : " ") << fmtFloat(fr.cm[k]);
			out << " };\n";
		}
		if (!fr.conv_matrix.empty())
		{
			out << "static const float " << sfx << "_cv[] = {";
			for (size_t k = 0; k < fr.conv_matrix.size(); k++)
				out << (k ? ", " : " ") << fmtFloat(fr.conv_matrix[k]);
			out << " };\n";
		}
		if (!fr.grad_colors.empty())
		{
			out << "static const uint32_t " << sfx << "_gc[] = {";
			for (size_t k = 0; k < fr.grad_colors.size(); k++)
				out << (k ? ", " : " ") << fr.grad_colors[k] << "u";
			out << " };\n";
			out << "static const uint8_t " << sfx << "_ga[] = {";
			for (size_t k = 0; k < fr.grad_alphas.size(); k++)
				out << (k ? ", " : " ") << (int) fr.grad_alphas[k];
			out << " };\n";
			out << "static const uint8_t " << sfx << "_gr[] = {";
			for (size_t k = 0; k < fr.grad_ratios.size(); k++)
				out << (k ? ", " : " ") << (int) fr.grad_ratios[k];
			out << " };\n";
		}
	}
	out << "static const Avm2TagFilter " << base << "[] = {\n";
	for (size_t fi = 0; fi < filters.size(); fi++)
	{
		const TagFilterRec& fr = filters[fi];
		std::string sfx = base + "_" + std::to_string(fi);
		out << "\t{ " << (int) fr.kind
		    << ", " << fr.blur_x << ", " << fr.blur_y
		    << ", " << fr.angle << ", " << fr.distance
		    << ", " << (int) fr.strength << ", " << (int) fr.quality
		    << ", " << (int) fr.inner << ", " << (int) fr.knockout
		    << ", " << (int) fr.on_top << ", " << (int) fr.composite
		    << ", " << fr.color << "u, " << (int) fr.alpha
		    << ", " << fr.color2 << "u, " << (int) fr.alpha2
		    << ", " << (fr.cm.empty() ? std::string("NULL")
		                              : sfx + "_cm")
		    << ", " << (int) fr.conv_cols << ", " << (int) fr.conv_rows
		    << ", " << (fr.conv_matrix.empty() ? std::string("NULL")
		                                       : sfx + "_cv")
		    << ", " << fr.conv_matrix.size()
		    << ", " << fmtFloat(fr.divisor) << ", " << fmtFloat(fr.bias)
		    << ", " << (int) fr.preserve_alpha << ", " << (int) fr.clamp
		    << ", " << fr.grad_colors.size()
		    << ", " << (fr.grad_colors.empty() ? std::string("NULL")
		                                       : sfx + "_gc")
		    << ", " << (fr.grad_colors.empty() ? std::string("NULL")
		                                       : sfx + "_ga")
		    << ", " << (fr.grad_colors.empty() ? std::string("NULL")
		                                       : sfx + "_gr")
		    << " },\n";
	}
	out << "};\n";
}

}  // namespace

// Shift every character id in the scanned tables by `base` (loader-arc
// tranche 6). Char ids are movie-local in the SWF but the runtime's lookup
// tables and g_symbol_map are keyed by the bare id, so a child movie's ids are
// made globally unique here, at emission — the same trick the AVM1 pipeline
// plays with movie_id * 1000. Every id-valued field belongs in this function;
// a new one that is missed silently resolves to the PARENT's character.
//
// TOp.char_id is only meaningful with TLF_HAS_CHAR (a plain move op leaves it
// 0 and the runtime never reads it), so shifting it unconditionally would turn
// those zeros into `base` — harmless today, but the gate keeps the emitted
// tables readable and diffable against a base-0 run.
static void offsetCharIds(Scanner& sc, uint32_t base)
{
	if (base == 0) return;
	auto shift = [base](uint16_t& id) { id = (uint16_t) (id + base); };
	for (Timeline& tl : sc.timelines)
	{
		shift(tl.char_id);
		for (auto& frame : tl.frames)
			for (TOp& op : frame)
				if (op.flags & TLF_HAS_CHAR) shift(op.char_id);
	}
	for (CharInfo& c : sc.chars) shift(c.char_id);
	for (ButtonDef& b : sc.buttons)
	{
		shift(b.char_id);
		for (ButtonRec& r : b.records) shift(r.char_id);
	}
	for (EditTextDef& e : sc.edittexts)
	{
		shift(e.char_id);
		// font_id references a DefineFont character; shifted on both sides.
		if (!e.has_font_class) shift(e.font_id);
	}
	for (FontDef& f : sc.fonts) shift(f.font_id);
	for (StaticTextDef& t : sc.statictexts)
	{
		shift(t.char_id);
		for (StaticGlyphDef& g : t.glyphs) shift(g.font_id);
	}
	for (BitmapAsset& b : sc.bitmaps) shift(b.char_id);
	for (BinaryAsset& b : sc.binaries) shift(b.char_id);
	for (SoundAsset& s : sc.sounds) shift(s.char_id);
	for (auto& c : sc.csm) shift(c.char_id);
}

void emitAvm2Timeline(const uint8_t* tags_start, const uint8_t* end,
                      const TimelineEmitInfo& info,
                      const std::string& output_folder)
{
	Scanner sc;
	Timeline root;
	root.char_id = 0;
	root.declared_frames = info.header_frame_count;
	ByteReader r = { tags_start, end };
	sc.scanStream(r, root, true);
	root.finish();
	// Root goes first; sprites follow in definition order.
	sc.timelines.insert(sc.timelines.begin(), root);
	// Root frame labels: when DefineSceneAndFrameLabelData exists (any
	// scenes), plain FrameLabel tags are IGNORED — even if the scene data
	// carries zero labels (Ruffle movie_clip.rs frame_label gate;
	// movieclip_currentlabels_dupes2).
	if (!sc.scenes.empty())
	{
		sc.timelines[0].labels = sc.scene_labels;
	}

	// Child movie: shift every char id out of the parent's range. No-op at
	// base 0, which is the main movie.
	offsetCharIds(sc, info.char_id_base);
	std::vector<Avm2ShapeGeomRec> shifted_geom;
	if (info.char_id_base != 0 && info.shape_geom != nullptr)
	{
		shifted_geom = *info.shape_geom;
		for (Avm2ShapeGeomRec& g : shifted_geom)
			g.char_id = (uint16_t) (g.char_id + info.char_id_base);
	}
	const std::vector<Avm2ShapeGeomRec>* geom_src =
		info.char_id_base != 0 && info.shape_geom != nullptr ? &shifted_geom
		                                                     : info.shape_geom;

	// Counts the per-movie aggregate needs as compile-time CONSTANTS: the
	// emitted `const uint32_t …_count` objects are not constant expressions in
	// C, so a static initializer cannot name them.
	uint32_t agg_static_glyph_count = 0;
	uint32_t agg_shape_geom_count = 0;

	std::ostringstream out;
	out << "// Generated by SWFRecomp (abc_timeline.cpp). Do not edit.\n";
	out << "#include \"" << info.symbol_prefix << "abc_gen.h\"\n\n";

	for (size_t t = 0; t < sc.timelines.size(); t++)
	{
		const Timeline& tl = sc.timelines[t];
		size_t total_ops = 0;
		for (auto& f : tl.frames) total_ops += f.size();
		// SurfaceFilterList payloads first: each op that carries a non-empty
		// list gets its own tables, named by (timeline, op index).
		{
			size_t op_index = 0;
			for (auto& f : tl.frames)
			{
				for (auto& op : f)
				{
					size_t oi = op_index++;
					if (!op.has_filters || op.filters.empty()) continue;
					std::string base = "tlf_" + std::to_string(t) + "_"
					                 + std::to_string(oi);
					emitTagFilters(out, base, op.filters);
				}
			}
		}
		if (total_ops > 0)
		{
			out << "static const Avm2TimelineOp tl_" << t << "_ops[] = {\n";
			size_t op_index = 0;
			for (auto& f : tl.frames)
			{
				for (auto& op : f)
				{
					size_t oi = op_index++;
					std::string flist = (op.has_filters && !op.filters.empty())
						? ("tlf_" + std::to_string(t) + "_" + std::to_string(oi))
						: std::string("NULL");
					out << "\t{ " << (int) op.kind << ", " << (int) op.flags
					    << ", " << (int) op.visible << ", " << op.char_id
					    << ", " << op.depth << ", " << op.clip_depth << ", "
					    << op.ratio << ", "
					    << (op.has_name ? ("\"" + cEscape(op.name) + "\"")
					                    : std::string("NULL"))
					    << ", " << fmtFloat(op.mtx.a) << ", " << fmtFloat(op.mtx.b)
					    << ", " << fmtFloat(op.mtx.c) << ", " << fmtFloat(op.mtx.d)
					    << ", " << op.mtx.tx << ", " << op.mtx.ty
					    << ", " << op.filters.size() << ", " << flist
					    << ", " << op.cx.mult[0] << ", " << op.cx.mult[1]
					    << ", " << op.cx.mult[2] << ", " << op.cx.mult[3]
					    << ", " << op.cx.add[0] << ", " << op.cx.add[1]
					    << ", " << op.cx.add[2] << ", " << op.cx.add[3]
					    << ", " << (int) op.blend_mode
					    << ", " << (int) op.bitmap_cache << " },\n";
				}
			}
			out << "};\n";
		}
		out << "static const uint32_t tl_" << t << "_starts[] = { ";
		uint32_t acc = 0;
		out << acc;
		for (auto& f : tl.frames)
		{
			acc += (uint32_t) f.size();
			out << ", " << acc;
		}
		out << " };\n";
		if (!tl.labels.empty())
		{
			out << "static const Avm2FrameLabelData tl_" << t << "_labels[] = {\n";
			for (auto& l : tl.labels)
			{
				out << "\t{ " << l.first << ", \"" << cEscape(l.second) << "\" },\n";
			}
			out << "};\n";
		}
	}

	out << "\nconst Avm2TimelineData avm2_generated_timelines[] = {\n";
	for (size_t t = 0; t < sc.timelines.size(); t++)
	{
		const Timeline& tl = sc.timelines[t];
		size_t total_ops = 0;
		for (auto& f : tl.frames) total_ops += f.size();
		out << "\t{ " << tl.char_id << ", " << tl.frames.size() << ", "
		    << tl.declared_frames << ", "
		    << (total_ops > 0 ? ("tl_" + std::to_string(t) + "_ops")
		                      : std::string("NULL"))
		    << ", tl_" << t << "_starts, " << tl.labels.size() << ", "
		    << (!tl.labels.empty() ? ("tl_" + std::to_string(t) + "_labels")
		                           : std::string("NULL"));
		// Trailing no_end_tag: emitted ONLY when set, so the generated C of
		// every End-terminated timeline (all but a handful) is unchanged.
		if (!tl.has_end_tag) out << ", 1";
		out << " },\n";
	}
	out << "};\n";
	out << "const uint32_t avm2_generated_timeline_count = "
	    << sc.timelines.size() << ";\n\n";

	if (!sc.chars.empty())
	{
		out << "const Avm2CharInfo avm2_generated_chars[] = {\n";
		for (auto& ci : sc.chars)
		{
			out << "\t{ " << ci.char_id << ", " << (int) ci.kind << ", "
			    << ci.bounds[0] << ", " << ci.bounds[1] << ", " << ci.bounds[2]
			    << ", " << ci.bounds[3] << ", "
			    << (ci.has_text ? ("\"" + cEscape(ci.init_text) + "\"")
			                    : std::string("NULL"))
			    << ", " << ci.edge[0] << ", " << ci.edge[1] << ", "
			    << ci.edge[2] << ", " << ci.edge[3] << ", "
			    << (ci.has_edge ? 1 : 0)
			    << " },\n";
		}
		out << "};\n";
	}
	else
	{
		out << "const Avm2CharInfo avm2_generated_chars[1];\n";
	}
	out << "const uint32_t avm2_generated_char_count = " << sc.chars.size()
	    << ";\n\n";

	// Shape geometry table (char_id -> shape_data vertex range), from the
	// recompiler's tessellation pass. Drives the AVM2 shape render walk
	// (renderer_draw_shape). Present only when the caller recorded shapes.
	{
		const std::vector<Avm2ShapeGeomRec> empty_geom;
		const std::vector<Avm2ShapeGeomRec>& geom =
			geom_src != nullptr ? *geom_src : empty_geom;
		if (!geom.empty())
		{
			out << "const Avm2ShapeGeom avm2_generated_shape_geom[] = {\n";
			for (auto& g : geom)
			{
				out << "\t{ " << g.char_id << ", " << (int) g.renderable << ", "
				    << g.vert_offset << ", " << g.vert_count << ", "
				    << g.morph_end_offset << ", " << (int) g.is_morph << " },\n";
			}
			out << "};\n";
		}
		else
		{
			out << "const Avm2ShapeGeom avm2_generated_shape_geom[1];\n";
		}
		agg_shape_geom_count = (uint32_t) geom.size();
		out << "const uint32_t avm2_generated_shape_geom_count = "
		    << geom.size() << ";\n\n";
	}

	if (!sc.scenes.empty())
	{
		out << "const Avm2SceneData avm2_generated_scenes[] = {\n";
		for (auto& s : sc.scenes)
		{
			out << "\t{ \"" << cEscape(s.second) << "\", " << s.first << " },\n";
		}
		out << "};\n";
	}
	else
	{
		out << "const Avm2SceneData avm2_generated_scenes[1];\n";
	}
	out << "const uint32_t avm2_generated_scene_count = " << sc.scenes.size()
	    << ";\n\n";

	for (size_t i = 0; i < sc.buttons.size(); i++)
	{
		const ButtonDef& bd = sc.buttons[i];
		if (bd.records.empty()) continue;
		for (size_t k = 0; k < bd.records.size(); k++)
			if (!bd.records[k].filters.empty())
				emitTagFilters(out, "btnf_" + std::to_string(i) + "_" + std::to_string(k), bd.records[k].filters);
		out << "static const Avm2ButtonRecordData btn_" << i << "_recs[] = {\n";
		for (auto& rec : bd.records)
		{
			out << "\t{ " << rec.char_id << ", " << rec.depth << ", "
			    << (int) rec.state_flags << ", 1, " << fmtFloat(rec.mtx.a)
			    << ", " << fmtFloat(rec.mtx.b) << ", " << fmtFloat(rec.mtx.c)
			    << ", " << fmtFloat(rec.mtx.d) << ", " << rec.mtx.tx << ", "
			    << rec.mtx.ty;
			const CxformRec none;
			if (memcmp(&rec.cx, &none, sizeof(none)) != 0)
			{
				out << ", 1, { ";
				for (int16_t v : rec.cx.mult) out << v << ", ";
				out << "}, { ";
				for (int16_t v : rec.cx.add) out << v << ", ";
				out << "}";
			}
			if (rec.blend_mode != 0) out << ", .blend_mode = " << (int) rec.blend_mode;
			if (!rec.filters.empty())
				out << ", .filter_count = " << rec.filters.size() << ", .filters = btnf_" << i << "_" << (&rec - bd.records.data());
			out << " },\n";
		}
		out << "};\n";
	}
	if (!sc.buttons.empty())
	{
		out << "const Avm2ButtonData avm2_generated_buttons[] = {\n";
		for (size_t i = 0; i < sc.buttons.size(); i++)
		{
			const ButtonDef& bd = sc.buttons[i];
			out << "\t{ " << bd.char_id << ", " << bd.records.size() << ", "
			    << (bd.records.empty() ? std::string("NULL")
			                           : ("btn_" + std::to_string(i) + "_recs"))
			    << ", " << (bd.track_as_menu ? 1 : 0) << " },\n";
		}
		out << "};\n";
	}
	else
	{
		out << "const Avm2ButtonData avm2_generated_buttons[1];\n";
	}
	out << "const uint32_t avm2_generated_button_count = " << sc.buttons.size()
	    << ";\n\n";

	for (auto& cs : sc.csm)
	{
		for (auto& et : sc.edittexts)
		{
			if (et.char_id == cs.char_id)
			{
				et.has_render_settings = true;
				et.aa_advanced = cs.aa_advanced;
				et.grid_fit = cs.grid_fit;
				et.cs_thickness = cs.thickness;
				et.cs_sharpness = cs.sharpness;
			}
		}
	}
	if (!sc.edittexts.empty())
	{
		out << "const Avm2EditTextData avm2_generated_edittexts[] = {\n";
		for (auto& et : sc.edittexts)
		{
			out << "\t{ " << et.char_id << ", " << et.flags << ", "
			    << et.font_id << ", "
			    << (et.has_font_class ? ("\"" + cEscape(et.font_class) + "\"")
			                          : std::string("NULL"))
			    << ", " << et.font_height << ", 0x" << std::hex
			    << et.color_rgba << std::dec << "u, " << et.max_length << ", "
			    << (int) et.align << ", " << et.left_margin << ", "
			    << et.right_margin << ", " << et.indent << ", " << et.leading
			    << ", "
			    << (!et.variable_name.empty()
			        ? ("\"" + cEscape(et.variable_name) + "\"")
			        : std::string("NULL"))
			    << ", "
			    << (et.has_text ? ("\"" + cEscape(et.raw_text) + "\"")
			                    : std::string("NULL"))
			    << ", " << (et.has_render_settings ? 1 : 0) << ", "
			    << (int) et.aa_advanced << ", " << (int) et.grid_fit << ", "
			    << fmtFloat(et.cs_thickness) << ", " << fmtFloat(et.cs_sharpness)
			    << " },\n";
		}
		out << "};\n";
	}
	else
	{
		out << "const Avm2EditTextData avm2_generated_edittexts[1];\n";
	}
	out << "const uint32_t avm2_generated_edittext_count = "
	    << sc.edittexts.size() << ";\n\n";

	for (size_t i = 0; i < sc.fonts.size(); i++)
	{
		const FontDef& fd = sc.fonts[i];
		if (!fd.codes.empty())
		{
			out << "static const uint16_t font_" << i << "_codes[] = { ";
			for (auto c : fd.codes) out << c << ", ";
			out << "};\n";
		}
		if (!fd.advances.empty())
		{
			out << "static const int32_t font_" << i << "_advances[] = { ";
			for (auto a : fd.advances) out << a << ", ";
			out << "};\n";
		}
		if (!fd.kerning.empty())
		{
			static const char* const part[] = { "uint16_t", "left", "uint16_t", "right", "int16_t", "value" };
			for (int c = 0; c < 3; c++)
			{
				out << "static const " << part[2 * c] << " font_" << i << "_kern_" << part[2 * c + 1] << "[] = { ";
				for (auto& k : fd.kerning) out << k[c] << ", ";
				out << "};\n";
			}
		}
		if (!fd.glyph_pts.empty())
		{
			out << "static const float font_" << i << "_pts[] = { ";
			glyphEmitPts(out, fd.glyph_pts);
			out << "};\n";
			out << "static const uint32_t font_" << i << "_pt_start[] = { ";
			for (auto v : fd.glyph_pt_start) out << v << ", ";
			out << "};\n";
			out << "static const uint32_t font_" << i << "_contour_ends[] = { ";
			for (auto v : fd.glyph_contour_ends) out << v << ", ";
			out << "};\n";
			out << "static const uint32_t font_" << i << "_contour_start[] = { ";
			for (auto v : fd.glyph_contour_start) out << v << ", ";
			out << "};\n";
			out << "#if (defined(MSAA_SAMPLES) && MSAA_SAMPLES == 1) || defined(OFFSCREEN_RENDER) || (HIGH_SCAN + 0)\n"
			    << "static const float font_" << i << "_path[][3] = { ";
			for (auto& v : fd.glyph_path)
				out << "{" << v[0] << "," << v[1] << "," << v[2] << "}, ";
			out << "};\n";
			out << "static const uint32_t font_" << i << "_path_start[] = { ";
			for (auto v : fd.glyph_path_start) out << v << ", ";
			out << "};\n";
			if (!fd.zone_rows.empty())
			{
				out << "static const float font_" << i << "_zones[][3] = ";
				fontZonesEmit(out, fd.zone_rows);
				out << ";\n";
			}
			out << "#endif\n";
		}
	}
	if (!sc.fonts.empty())
	{
		out << "const Avm2FontData avm2_generated_fonts[] = {\n";
		for (size_t i = 0; i < sc.fonts.size(); i++)
		{
			const FontDef& fd = sc.fonts[i];
			out << "\t{ " << fd.font_id << ", \"" << cEscape(fd.name) << "\", "
			    << (fd.bold ? 1 : 0) << ", " << (fd.italic ? 1 : 0) << ", "
			    << (fd.has_layout ? 1 : 0) << ", " << fd.em_square << ", "
			    << fd.ascent << ", " << fd.descent << ", " << fd.leading << ", "
			    << fd.codes.size() << ", "
			    << (fd.codes.empty() ? std::string("NULL")
			                         : ("font_" + std::to_string(i) + "_codes"))
			    << ", "
			    << (fd.advances.empty()
			        ? std::string("NULL")
			        : ("font_" + std::to_string(i) + "_advances"));
			const std::string f = "font_" + std::to_string(i) + "_kern_";
			const std::string kern = fd.kerning.empty() ? "" : ", .kern_left = " + f + "left, .kern_right = " + f + "right, .kern_value = "
				+ f + "value, .kern_count = " + std::to_string(fd.kerning.size());
			if (fd.glyph_pts.empty())
			{
				out << ", NULL, NULL, NULL, NULL" << kern << " },\n";
			}
			else
			{
				out << ", font_" << i << "_pts, font_" << i << "_pt_start"
				    << ", font_" << i << "_contour_ends"
				    << ", font_" << i << "_contour_start" << kern << "\n"
				    << "#if (defined(MSAA_SAMPLES) && MSAA_SAMPLES == 1) || defined(OFFSCREEN_RENDER) || (HIGH_SCAN + 0)\n"
				    << "\t, .glyph_path = font_" << i << "_path"
				    << ", .glyph_path_start = font_" << i << "_path_start"
				    << ", .zones = " << fd.zones;
				if (!fd.zone_rows.empty())
					out << ", .zone_rows = font_" << i << "_zones, .zone_count = " << fd.zone_rows.size();
				out << "\n"
				    << "#endif\n\t},\n";
			}
		}
		out << "};\n";
	}
	else
	{
		out << "const Avm2FontData avm2_generated_fonts[1];\n";
	}
	out << "const uint32_t avm2_generated_font_count = " << sc.fonts.size()
	    << ";\n\n";

	// Device fonts declared in the test harness's test.toml (B9). Player-level
	// state, so only the main movie emits them — a child movie's tables are
	// symbol-prefixed and would otherwise duplicate the registry.
	if (info.symbol_prefix.empty())
	{
		emitDeviceFonts(out);
		// DefineFont4 typo metrics (Avm2Cff4FontData, avm2_abc.h). Main
		// movie only, like the device fonts: TextLine reads one player-level
		// table. An empty table still defines both symbols.
		out << "\n// DefineFont4 (CFF) faces: name, bold, italic, typo ascender, typo descender, unitsPerEm, advances.\n";
		for (size_t ci = 0; ci < sc.cff4.size(); ci++)
		{
			if (sc.cff4[ci].adv.empty()) continue;
			out << "static const uint32_t avm2_cff4_adv_" << ci << "[] = {";
			size_t n = 0;
			for (auto& a : sc.cff4[ci].adv)
			{
				out << (n++ % 8 == 0 ? "\n\t" : " ") << a.first << ", " << a.second << ",";
			}
			out << "\n};\n";
		}
		std::vector<bool> cff4_has_outlines(sc.cff4.size(), false), cff4_has_shaping(sc.cff4.size(), false);
		for (size_t ci = 0; ci < sc.cff4.size(); ci++)
		{
			auto& c = sc.cff4[ci];
			if (c.data.empty()) continue;
			std::vector<uint32_t> codes;
			for (auto& a : c.adv) codes.push_back(a.first);
			std::vector<int> ligature_glyphs;
			if (!codes.empty())
				cff4_has_shaping[ci] = emitCff4Shaping(
					out, c.data, "avm2_cff4_shaping_" + std::to_string(ci), codes, &ligature_glyphs);
			cff4_has_outlines[ci] = emitCff4OutlineFont(
				out, c.data, "avm2_cff4_outline_" + std::to_string(ci),
				c.font_id, c.name, c.bold, c.italic, ligature_glyphs);
		}
		out << "const Avm2Cff4FontData avm2_generated_cff4_fonts[] = {";
		for (size_t ci = 0; ci < sc.cff4.size(); ci++)
		{
			auto& c = sc.cff4[ci];
			out << " { \"";
			for (unsigned char ch : c.name)
			{
				if (ch == '"' || ch == '\\') out << '\\' << (char) ch;
				else if (ch < 0x20 || ch >= 0x7f)
				{
					char esc[8];
					snprintf(esc, sizeof(esc), "\\%03o", ch);
					out << esc;
				}
				else out << (char) ch;
			}
			out << "\", " << (int) c.bold << ", " << (int) c.italic << ", " << c.asc << ", "
			    << c.desc << ", " << c.upem << ", ";
			if (c.adv.empty()) out << "0, 0";
			else out << "avm2_cff4_adv_" << ci << ", " << c.adv.size();
			if (cff4_has_outlines[ci]) out << ", &avm2_cff4_outline_" << ci;
			if (cff4_has_shaping[ci])
				out << (cff4_has_outlines[ci] ? "" : ", NULL") << ", &avm2_cff4_shaping_" << ci;
			out << " },";
		}
		if (sc.cff4.empty()) out << " { 0, 0, 0, 0, 0, 0 }";
		out << " };\nconst uint32_t avm2_generated_cff4_font_count = " << sc.cff4.size() << ";\n";
	}

	// Static text (DefineText/2): a flat glyph-placement table + per-char range
	// (mirrors avm2_generated_shape_geom). scale resolves HERE (text_height /
	// font em square) with all fonts known, so a DefineText that references a
	// font defined after it still scales correctly. char_id -> StaticText range;
	// the runtime resolves font_id -> avm2_generated_fonts at collect-time.
	{
		std::vector<uint32_t> st_start(sc.statictexts.size());
		std::vector<uint32_t> st_count(sc.statictexts.size());
		uint32_t total = 0;
		// (captured below for the per-movie aggregate)
		for (size_t i = 0; i < sc.statictexts.size(); i++)
		{
			st_start[i] = total;
			st_count[i] = (uint32_t) sc.statictexts[i].glyphs.size();
			total += st_count[i];
		}
		if (total > 0)
		{
			out << "const Avm2StaticGlyph avm2_generated_static_glyphs[] = {\n";
			for (auto& st : sc.statictexts)
			{
				for (auto& g : st.glyphs)
				{
					float em = 1024.0f;
					for (auto& fd : sc.fonts)
						if (fd.font_id == g.font_id)
						{
							em = (float) fd.em_square;
							break;
						}
					float scale = em != 0.0f
						? (float) g.text_height / em : 0.0f;
					out << "\t{ " << g.font_id << ", " << g.glyph << ", "
					    << g.x_twips << ", " << g.y_twips << ", "
					    << fmtFloat(scale) << ", 0x" << std::hex << g.color
					    << std::dec << "u },\n";
				}
			}
			out << "};\n";
		}
		else
		{
			out << "const Avm2StaticGlyph avm2_generated_static_glyphs[1];\n";
		}
		agg_static_glyph_count = total;
		out << "const uint32_t avm2_generated_static_glyph_count = " << total
		    << ";\n\n";

		if (!sc.statictexts.empty())
		{
			out << "const Avm2StaticTextData avm2_generated_statictexts[] = {\n";
			for (size_t i = 0; i < sc.statictexts.size(); i++)
			{
				const StaticTextDef& sd = sc.statictexts[i];
				out << "\t{ " << sd.char_id << ", "
				    << st_start[i] << ", " << st_count[i];
				if (sd.has_matrix)
					out << ", 1u, " << fmtFloat(sd.m_a) << ", "
					    << fmtFloat(sd.m_b) << ", " << fmtFloat(sd.m_c) << ", "
					    << fmtFloat(sd.m_d) << ", " << sd.m_tx << ", "
					    << sd.m_ty;
				for (auto& cs : sc.csm)
				{
					if (cs.char_id != sd.char_id || !cs.aa_advanced) continue;
					out << ", .aa_advanced = " << 1 + (int) cs.grid_fit << ", .thickness = " << fmtFloat(cs.thickness)
					    << ", .sharpness = " << fmtFloat(cs.sharpness);
					break;
				}
				out << " },\n";
			}
			out << "};\n";
		}
		else
		{
			out << "const Avm2StaticTextData avm2_generated_statictexts[1];\n";
		}
		out << "const uint32_t avm2_generated_statictext_count = "
		    << sc.statictexts.size() << ";\n\n";
	}

	// Embedded bitmaps: straight RGBA, zlib-DEFLATE-compressed at recompile
	// time (raw RGBA is ~46 MB for a real game). The runtime inflates on
	// BitmapData construction (avm2_bitmap.c bd_seed_embedded). A blob that
	// fails to compress or does not shrink is emitted raw (z_len 0).
	std::vector<uint32_t> bmp_zlen(sc.bitmaps.size(), 0);
	for (size_t i = 0; i < sc.bitmaps.size(); i++)
	{
		const BitmapAsset& ba = sc.bitmaps[i];
		if (ba.rgba.empty()) continue;
		uLongf bound = compressBound((uLong) ba.rgba.size());
		std::vector<uint8_t> z(bound);
		uLongf zlen = bound;
		bool ok = compress2(z.data(), &zlen, ba.rgba.data(),
		                    (uLong) ba.rgba.size(), 9) == Z_OK
		          && (size_t) zlen < ba.rgba.size();
		const uint8_t* emit = ok ? z.data() : ba.rgba.data();
		size_t emit_len = ok ? (size_t) zlen : ba.rgba.size();
		bmp_zlen[i] = ok ? (uint32_t) zlen : 0;
		out << "static const uint8_t bmp_" << i << "_rgba[] = {";
		for (size_t k = 0; k < emit_len; k++)
		{
			if ((k & 31) == 0) out << "\n\t";
			out << (int) emit[k] << ",";
		}
		out << "\n};\n";
	}
	if (!sc.bitmaps.empty())
	{
		out << "const Avm2BitmapData avm2_generated_bitmaps[] = {\n";
		for (size_t i = 0; i < sc.bitmaps.size(); i++)
		{
			const BitmapAsset& ba = sc.bitmaps[i];
			out << "\t{ " << ba.char_id << ", " << ba.width << ", " << ba.height
			    << ", " << (int) ba.transparency << ", "
			    << (ba.rgba.empty() ? std::string("NULL")
			                        : ("bmp_" + std::to_string(i) + "_rgba"))
			    << ", " << bmp_zlen[i] << " },\n";
		}
		out << "};\n";
	}
	else
	{
		out << "const Avm2BitmapData avm2_generated_bitmaps[1];\n";
	}
	out << "const uint32_t avm2_generated_bitmap_count = " << sc.bitmaps.size()
	    << ";\n\n";

	// Embedded binary data (DefineBinaryData).
	for (size_t i = 0; i < sc.binaries.size(); i++)
	{
		const BinaryAsset& ba = sc.binaries[i];
		if (ba.bytes.empty()) continue;
		out << "static const uint8_t bin_" << i << "_bytes[] = {";
		for (size_t k = 0; k < ba.bytes.size(); k++)
		{
			if ((k & 31) == 0) out << "\n\t";
			out << (int) ba.bytes[k] << ",";
		}
		out << "\n};\n";
	}
	if (!sc.binaries.empty())
	{
		out << "const Avm2BinaryData avm2_generated_binaries[] = {\n";
		for (size_t i = 0; i < sc.binaries.size(); i++)
		{
			const BinaryAsset& ba = sc.binaries[i];
			out << "\t{ " << ba.char_id << ", " << ba.bytes.size() << ", "
			    << (ba.bytes.empty() ? std::string("NULL")
			                         : ("bin_" + std::to_string(i) + "_bytes"))
			    << " },\n";
		}
		out << "};\n";
	}
	else
	{
		out << "const Avm2BinaryData avm2_generated_binaries[1];\n";
	}
	out << "const uint32_t avm2_generated_binary_count = " << sc.binaries.size()
	    << ";\n\n";

	// Embedded sounds: metadata + full payload bytes (MP3 stays compressed;
	// the runtime mixer decodes on play, so no recompile-time zlib needed).
	for (size_t i = 0; i < sc.sounds.size(); i++)
	{
		const SoundAsset& sa = sc.sounds[i];
		if (sa.payload.empty()) continue;
		out << "static const uint8_t snd_" << i << "_bytes[] = {";
		for (size_t k = 0; k < sa.payload.size(); k++)
		{
			if ((k & 31) == 0) out << "\n\t";
			out << (int) sa.payload[k] << ",";
		}
		out << "\n};\n";
	}
	if (!sc.sounds.empty())
	{
		out << "const Avm2SoundData avm2_generated_sounds[] = {\n";
		for (size_t i = 0; i < sc.sounds.size(); i++)
		{
			const SoundAsset& sa = sc.sounds[i];
			out << "\t{ " << sa.char_id << ", " << (int) sa.format << ", "
			    << (int) sa.rate << ", " << (int) sa.sample_size << ", "
			    << (int) sa.stereo << ", " << sa.sample_count << ", "
			    << sa.data_size << ", "
			    << (sa.payload.empty() ? std::string("NULL")
			                           : ("snd_" + std::to_string(i) + "_bytes"))
			    << ", " << sa.payload.size() << " },\n";
		}
		out << "};\n";
	}
	else
	{
		out << "const Avm2SoundData avm2_generated_sounds[1];\n";
	}
	out << "const uint32_t avm2_generated_sound_count = " << sc.sounds.size()
	    << ";\n\n";

	out << "const int32_t avm2_generated_stage_rect[4] = { "
	    << info.stage_xmin << ", " << info.stage_xmax << ", " << info.stage_ymin
	    << ", " << info.stage_ymax << " };\n";
	out << "const uint16_t avm2_generated_frame_rate = " << info.frame_rate
	    << ";\n";
	out << "const uint16_t avm2_generated_header_frames = "
	    << info.header_frame_count << ";\n";
	out << "const uint32_t avm2_generated_bg_color = 0x";
	char hexbuf[16];
	snprintf(hexbuf, sizeof(hexbuf), "%06X", sc.bg_color);
	out << hexbuf << ";\n";

	std::string text = out.str();

	// Child movie: rename every exported symbol, then bundle them. The rename
	// is a single literal substitution over this emitter's OWN output, where
	// `avm2_generated_` occurs only as the exported-name stem (and in a couple
	// of comments naming those symbols, which is harmless). Nothing is emitted
	// with the prefix already applied, so the pass cannot double-apply.
	if (!info.symbol_prefix.empty())
	{
		const std::string stem = "avm2_generated_";
		const std::string repl = info.symbol_prefix + stem;
		std::string renamed;
		renamed.reserve(text.size() + 64);
		size_t pos = 0;
		for (;;)
		{
			size_t hit = text.find(stem, pos);
			if (hit == std::string::npos) break;
			renamed.append(text, pos, hit - pos);
			renamed += repl;
			pos = hit + stem.size();
		}
		renamed.append(text, pos, std::string::npos);
		text.swap(renamed);
	}

	// The per-movie aggregate (loader-arc tranche 6 for children, tranche 8 for
	// the main movie). A CHILD's is appended to its own prefixed timeline file,
	// exactly as it has been since tranche 6. The MAIN movie's goes in a file of
	// its own so that every other byte of RecompiledABC/ stays what it was —
	// self-loading (loader_loadbytes_url) needs the main movie to be presentable
	// as a child, and nothing else may notice.
	const std::string& p = info.symbol_prefix;
	std::string agg;
	agg += "// --- per-movie aggregate (loader-arc tranche 6) ---\n";
	// The abc registry's symbols live in <prefix>abc_registry.c, which neither
	// file includes — declare them here.
	agg += "extern const Avm2AbcFileData* const " + p
	     + "avm2_generated_abc_files[];\n";
	agg += "extern const Avm2SymbolClassBinding " + p
	     + "avm2_generated_symbol_classes[];\n";
	agg += "\n";
	agg += "const Avm2MovieTables " + p + "avm2_movie_tables = {\n";
	auto row = [&](const char* name, size_t count)
	{
		agg += "\t" + p + "avm2_generated_" + name + ", "
		     + std::to_string(count) + ",\n";
	};
	row("abc_files", info.abc_file_count);
	row("symbol_classes", info.symbol_class_count);
	row("timelines", sc.timelines.size());
	row("chars", sc.chars.size());
	row("shape_geom", agg_shape_geom_count);
	row("scenes", sc.scenes.size());
	row("buttons", sc.buttons.size());
	row("edittexts", sc.edittexts.size());
	row("fonts", sc.fonts.size());
	row("static_glyphs", agg_static_glyph_count);
	row("statictexts", sc.statictexts.size());
	row("bitmaps", sc.bitmaps.size());
	row("binaries", sc.binaries.size());
	row("sounds", sc.sounds.size());
	agg += "\t" + p + "avm2_generated_stage_rect,\n";
	agg += "\t" + std::to_string(info.frame_rate) + ",\n";
	agg += "\t" + std::to_string(info.header_frame_count) + ",\n";
	char bgbuf[16];
	snprintf(bgbuf, sizeof(bgbuf), "0x%06X", sc.bg_color);
	agg += "\t" + std::string(bgbuf) + ",\n";
	agg += "\t" + std::to_string(info.char_id_base) + ",\n";
	agg += "\t" + std::to_string((unsigned) info.swf_version) + ",\n";
	agg += "};\n";

	if (!p.empty())
	{
		text += "\n" + agg;
	}

	std::ofstream f(output_folder + "/" + p + "abc_timeline.c");
	f << text;

	if (p.empty())
	{
		// A standalone TU, so it has to name the tables it points at: the
		// timeline file above defines them, this one only borrows them.
		static const char* const kTableDecls[] = {
			"const Avm2TimelineData avm2_generated_timelines[]",
			"const Avm2CharInfo avm2_generated_chars[]",
			"const Avm2ShapeGeom avm2_generated_shape_geom[]",
			"const Avm2SceneData avm2_generated_scenes[]",
			"const Avm2ButtonData avm2_generated_buttons[]",
			"const Avm2EditTextData avm2_generated_edittexts[]",
			"const Avm2FontData avm2_generated_fonts[]",
			"const Avm2StaticGlyph avm2_generated_static_glyphs[]",
			"const Avm2StaticTextData avm2_generated_statictexts[]",
			"const Avm2BitmapData avm2_generated_bitmaps[]",
			"const Avm2BinaryData avm2_generated_binaries[]",
			"const Avm2SoundData avm2_generated_sounds[]",
			"const int32_t avm2_generated_stage_rect[4]",
		};
		std::string main_tables;
		main_tables += "// Generated by SWFRecomp (abc_timeline.cpp). Do not edit.\n";
		main_tables += "#include \"abc_gen.h\"\n\n";
		for (const char* d : kTableDecls)
			main_tables += "extern " + std::string(d) + ";\n";
		main_tables += "\n" + agg;
		std::ofstream mf(output_folder + "/avm2_movie_tables.c");
		mf << main_tables;
	}
}

}  // namespace abc
}  // namespace SWFRecomp
