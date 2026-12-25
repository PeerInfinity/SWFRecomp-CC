// The parts of a CFF font program that stb_truetype drops: the horizontal stems
// and hint masks of its Type 2 charstrings, and the alignment zones of its
// Private dict. Adobe Technical Notes 5176 (CFF) and 5177 (Type 2 charstrings).
// Header-only; used by abc_devicefont.cpp for DefineFont4 faces.
#pragma once

#include <array>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <vector>

#include <stb_truetype.h>

namespace cffhints
{
struct Private
{
	std::vector<double> blues, other_blues, family_blues, family_other;
	double blue_scale = 0.039625, blue_shift = 7, blue_fuzz = 1;
	bool operator==(const Private& o) const
	{
		return blues == o.blues && other_blues == o.other_blues && family_blues == o.family_blues
		       && family_other == o.family_other && blue_scale == o.blue_scale
		       && blue_shift == o.blue_shift && blue_fuzz == o.blue_fuzz;
	}
};
struct Glyph
{
	// {5 move, 2 line, 6 control (two), 4 anchor; x; -y}, closed contours.
	std::vector<std::array<double, 3>> path;
	std::vector<std::array<double, 2>> stems;     // horizontal: bottom, top as declared
	// {path row it comes before, bits of `stems` 0..31, 1 = cntrmask}
	std::vector<std::array<uint32_t, 3>> masks;
	uint32_t priv = 0;                            // row of Face.privs
};
struct Span { const uint8_t* p = nullptr; size_t n = 0; };

inline Span whole(const stbtt__buf& b) { return { b.data, b.size > 0 ? (size_t) b.size : 0 }; }

inline Span indexGet(const Span& s, uint32_t i)
{
	auto be = [&](size_t o, int w) { uint32_t v = 0; while (w-- > 0) { v = v << 8 | (o < s.n ? s.p[o] : 0); o++; } return v; };
	const uint32_t count = be(0, 2);
	const int w = (int) be(2, 1);
	if (i >= count || w < 1 || w > 4) return {};
	const size_t a = be(3 + (size_t) i * w, w), b = be(3 + (size_t) (i + 1) * w, w);
	const size_t base = 2 + (size_t) (count + 1) * w;
	if (a < 1 || b < a || base + b > s.n) return {};
	return { s.p + base + a, b - a };
}
inline uint32_t indexCount(const Span& s) { return s.n >= 2 ? (uint32_t) (s.p[0] << 8 | s.p[1]) : 0; }

// The operands of `key` (12 << 8 | second byte for the two-byte operators).
inline std::vector<double> dictGet(const Span& s, uint32_t key)
{
	std::vector<double> v;
	for (size_t i = 0; i < s.n; )
	{
		const uint8_t b = s.p[i++];
		auto at = [&](size_t o) { return o < s.n ? (int) s.p[o] : 0; };
		if (b <= 21)
		{
			uint32_t op = b;
			if (b == 12) op = 12u << 8 | (uint32_t) at(i++);
			if (op == key) return v;
			v.clear();
		}
		else if (b == 28) { v.push_back((int16_t) (at(i) << 8 | at(i + 1))); i += 2; }
		else if (b == 29) { v.push_back((int32_t) ((uint32_t) at(i) << 24 | (uint32_t) at(i + 1) << 16 | (uint32_t) at(i + 2) << 8 | (uint32_t) at(i + 3))); i += 4; }
		else if (b == 30)
		{
			static const char* const nib[16] = { "0","1","2","3","4","5","6","7","8","9",".","E","E-","","-","" };
			std::string t;
			for (bool end = false; !end && i < s.n; i++)
				for (int k : { s.p[i] >> 4, s.p[i] & 15 })
				{
					if (k == 15) { end = true; break; }
					t += nib[k];
				}
			v.push_back(strtod(t.c_str(), nullptr));
		}
		else if (b >= 32 && b <= 246) v.push_back((int) b - 139);
		else if (b >= 247 && b <= 250) v.push_back(((int) b - 247) * 256 + at(i++) + 108);
		else if (b >= 251 && b <= 254) v.push_back(-((int) b - 251) * 256 - at(i++) - 108);
	}
	return {};
}

class Reader
{
public:
	explicit Reader(const stbtt_fontinfo& info)
		: cff(whole(info.cff)), charstrings(whole(info.charstrings)), gsubrs(whole(info.gsubrs)),
		  fontdicts(whole(info.fontdicts)), fdselect(whole(info.fdselect))
	{
		if (cff.n < 4 || charstrings.n == 0) return;
		if (fontdicts.n > 0)
			for (uint32_t i = 0; i < indexCount(fontdicts); i++) addPrivate(indexGet(fontdicts, i));
		else
		{
			Span rest { cff.p + cff.p[2], cff.p[2] <= cff.n ? cff.n - cff.p[2] : 0 };
			const size_t names = indexSize(rest);
			if (names < rest.n) addPrivate(indexGet({ rest.p + names, rest.n - names }, 0));
		}
		ok = !privs.empty();
	}
	bool ok = false;
	std::vector<Private> privs;

	bool glyph(uint32_t gid, Glyph& g)
	{
		const Span cs = indexGet(charstrings, gid);
		if (!ok || cs.p == nullptr) return false;
		g = Glyph();
		g.priv = fdOf(gid);
		if (g.priv >= privs.size()) return false;
		out = &g; stack.clear(); x = y = 0; nstems = 0; width_seen = open = ended = false; ops = 0;
		if (!run(cs, 0)) return false;
		close();
		return true;
	}

private:
	Span cff, charstrings, gsubrs, fontdicts, fdselect;
	std::vector<Span> subrs;
	Glyph* out = nullptr;
	std::vector<double> stack;
	double x = 0, y = 0, sx = 0, sy = 0;
	uint32_t nstems = 0, ops = 0;
	bool width_seen = false, open = false, ended = false;

	static size_t indexSize(const Span& s)
	{
		const uint32_t c = indexCount(s);
		if (c == 0) return 2;
		if (s.n < 3) return s.n;
		const int w = s.p[2];
		size_t o = 3 + (size_t) c * w, v = 0;
		for (int k = 0; k < w && o < s.n; k++) v = v << 8 | s.p[o++];
		return 2 + ((size_t) c + 1) * w + v;
	}
	void addPrivate(const Span& dict)
	{
		Private p;
		Span sub;
		const std::vector<double> loc = dictGet(dict, 18);
		if (loc.size() == 2 && loc[0] >= 0 && loc[1] >= 0 && loc[0] + loc[1] <= (double) cff.n)
		{
			const Span d { cff.p + (size_t) loc[1], (size_t) loc[0] };
			auto deltas = [&](uint32_t key) {
				std::vector<double> v = dictGet(d, key);
				for (size_t i = 1; i < v.size(); i++) v[i] += v[i - 1];
				if (v.size() & 1) v.pop_back();
				return v;
			};
			auto one = [&](uint32_t key, double& to) { const std::vector<double> v = dictGet(d, key); if (!v.empty()) to = v[0]; };
			p.blues = deltas(6);
			p.other_blues = deltas(7);
			p.family_blues = deltas(8);
			p.family_other = deltas(9);
			one(12u << 8 | 9, p.blue_scale);
			one(12u << 8 | 10, p.blue_shift);
			one(12u << 8 | 11, p.blue_fuzz);
			double so = 0;
			one(19, so);
			if (so > 0 && loc[1] + so < (double) cff.n)
				sub = { cff.p + (size_t) (loc[1] + so), cff.n - (size_t) (loc[1] + so) };
		}
		privs.push_back(p);
		subrs.push_back(sub);
	}
	uint32_t fdOf(uint32_t gid) const
	{
		if (fdselect.n == 0) return 0;
		auto u16 = [&](size_t o) { return o + 2 <= fdselect.n ? (uint32_t) (fdselect.p[o] << 8 | fdselect.p[o + 1]) : 0xFFFFFFu; };
		if (fdselect.p[0] == 0) return 1 + (size_t) gid < fdselect.n ? fdselect.p[1 + gid] : 0;
		if (fdselect.p[0] == 3)
			for (uint32_t i = 0, n = u16(1); i < n; i++)
				if (gid >= u16(3 + 3 * (size_t) i) && gid < u16(6 + 3 * (size_t) i))
					return 5 + 3 * (size_t) i < fdselect.n ? fdselect.p[5 + 3 * i] : 0;
		return 0;
	}
	void row(double c, double px, double py) { out->path.push_back({ c, px, -py }); }
	void close()
	{
		if (open && (x != sx || y != sy)) row(2, sx, sy);
		open = false;
	}
	void move(double dx, double dy)
	{
		close();
		x += dx; y += dy; sx = x; sy = y;
		row(5, x, y);
		open = true;
	}
	void line(double dx, double dy) { x += dx; y += dy; row(2, x, y); }
	void curve(double a, double b, double c, double d, double e, double f)
	{
		row(6, x + a, y + b);
		row(6, x + a + c, y + b + d);
		x += a + c + e; y += b + d + f;
		row(4, x, y);
	}
	// The first operator that clears the stack may carry the width in front.
	size_t width(size_t want, bool even)
	{
		if (width_seen) return 0;
		width_seen = true;
		return even ? stack.size() & 1 : stack.size() > want ? 1 : 0;
	}
	void stemRow(bool horizontal)
	{
		size_t i = width(0, true);
		for (double at = 0; i + 1 < stack.size(); i += 2)
		{
			const double a = at + stack[i], b = a + stack[i + 1];
			if (horizontal) out->stems.push_back({ a, b });
			at = b;
			nstems++;
		}
		stack.clear();
	}
	bool run(const Span& s, int depth)
	{
		if (depth > 10) return false;
		std::vector<double>& a = stack;
		for (size_t i = 0; i < s.n && !ended; )
		{
			if (++ops > 200000 || a.size() > 192) return false;
			const uint8_t b = s.p[i++];
			auto at = [&](size_t o) { return o < s.n ? (int) s.p[o] : 0; };
			if (b >= 32 || b == 28)
			{
				if (b == 28) { a.push_back((int16_t) (at(i) << 8 | at(i + 1))); i += 2; }
				else if (b <= 246) a.push_back((int) b - 139);
				else if (b <= 250) a.push_back(((int) b - 247) * 256 + at(i++) + 108);
				else if (b <= 254) a.push_back(-((int) b - 251) * 256 - at(i++) - 108);
				else
				{
					a.push_back((int32_t) ((uint32_t) at(i) << 24 | (uint32_t) at(i + 1) << 16 | (uint32_t) at(i + 2) << 8 | (uint32_t) at(i + 3)) / 65536.0);
					i += 4;
				}
				continue;
			}
			const size_t n = a.size();
			switch (b)
			{
			case 1: case 18: stemRow(true); break;
			case 3: case 23: stemRow(false); break;
			case 19: case 20:
			{
				// Operands left over are vertical stems.
				stemRow(false);
				uint32_t bits = 0;
				const size_t len = (nstems + 7) / 8;
				for (size_t k = 0; k < 4; k++) bits |= (uint32_t) (k < len ? at(i + k) : 0) << (24 - 8 * k);
				uint32_t rev = 0;    // bit k = stem k
				for (int k = 0; k < 32; k++) rev |= (bits >> (31 - k) & 1u) << k;
				i += len;
				out->masks.push_back({ (uint32_t) out->path.size(), rev, b == 20 ? 1u : 0u });
				break;
			}
			case 21: { const size_t w = width(2, false); if (n < w + 2) return false; move(a[n - 2], a[n - 1]); a.clear(); break; }
			case 22: { width(1, false); if (n < 1) return false; move(a[n - 1], 0); a.clear(); break; }
			case 4:  { width(1, false); if (n < 1) return false; move(0, a[n - 1]); a.clear(); break; }
			case 5:  for (size_t k = 0; k + 1 < n; k += 2) line(a[k], a[k + 1]); a.clear(); break;
			case 6: case 7:
				for (size_t k = 0; k < n; k++) { if ((k & 1) == (b == 7)) line(a[k], 0); else line(0, a[k]); }
				a.clear(); break;
			case 8:  for (size_t k = 0; k + 5 < n; k += 6) curve(a[k], a[k+1], a[k+2], a[k+3], a[k+4], a[k+5]); a.clear(); break;
			case 24:
			{
				size_t k = 0;
				for (; k + 7 < n; k += 6) curve(a[k], a[k+1], a[k+2], a[k+3], a[k+4], a[k+5]);
				if (k + 1 < n) line(a[k], a[k + 1]);
				a.clear(); break;
			}
			case 25:
			{
				size_t k = 0;
				for (; k + 7 < n; k += 2) line(a[k], a[k + 1]);
				if (k + 5 < n) curve(a[k], a[k+1], a[k+2], a[k+3], a[k+4], a[k+5]);
				a.clear(); break;
			}
			case 26:
			{
				size_t k = n & 1; double d = k ? a[0] : 0;
				for (; k + 3 < n; k += 4) { curve(d, a[k], a[k+1], a[k+2], 0, a[k+3]); d = 0; }
				a.clear(); break;
			}
			case 27:
			{
				size_t k = n & 1; double d = k ? a[0] : 0;
				for (; k + 3 < n; k += 4) { curve(a[k], d, a[k+1], a[k+2], a[k+3], 0); d = 0; }
				a.clear(); break;
			}
			case 30: case 31:
			{
				bool h = b == 31;
				for (size_t k = 0; k + 3 < n; k += 4, h = !h)
				{
					const double last = n - k == 5 ? a[k + 4] : 0;
					if (h) curve(a[k], 0, a[k+1], a[k+2], last, a[k+3]);
					else curve(0, a[k], a[k+1], a[k+2], a[k+3], last);
				}
				a.clear(); break;
			}
			case 10: case 29:
			{
				if (n == 0) return false;
				const Span set = b == 29 ? gsubrs : subrs[out->priv];
				const uint32_t c = indexCount(set);
				const double v = a.back() + (c < 1240 ? 107 : c < 33900 ? 1131 : 32768);
				a.pop_back();
				if (v < 0 || v >= c) return false;
				const Span sub = indexGet(set, (uint32_t) v);
				if (sub.p == nullptr || !run(sub, depth + 1)) return false;
				break;
			}
			case 11: return true;
			case 14: ended = true; break;
			case 12:
			{
				const int e = at(i++);
				if (e == 34 && n >= 7)
				{
					curve(a[0], 0, a[1], a[2], a[3], 0);
					curve(a[4], 0, a[5], -a[2], a[6], 0);
				}
				else if (e == 35 && n >= 12)
				{
					curve(a[0], a[1], a[2], a[3], a[4], a[5]);
					curve(a[6], a[7], a[8], a[9], a[10], a[11]);
				}
				else if (e == 36 && n >= 9)
				{
					curve(a[0], a[1], a[2], a[3], a[4], 0);
					curve(a[5], 0, a[6], a[7], a[8], -(a[1] + a[3] + a[7]));
				}
				else if (e == 37 && n >= 11)
				{
					const double dx = a[0] + a[2] + a[4] + a[6] + a[8], dy = a[1] + a[3] + a[5] + a[7] + a[9];
					const bool h = std::fabs(dx) > std::fabs(dy);
					curve(a[0], a[1], a[2], a[3], a[4], a[5]);
					curve(a[6], a[7], a[8], a[9], h ? a[10] : -dx, h ? -dy : a[10]);
				}
				else return false;   // arithmetic: no face of the corpus has it
				a.clear(); break;
			}
			default: return false;
			}
		}
		return true;
	}
};
}  // namespace cffhints
