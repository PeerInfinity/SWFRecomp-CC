#pragma once
#include <array>
#include <cmath>
#include <cstdint>
#include <ostream>
#include <vector>

// The ZONETABLE of a DefineFontAlignZones: one ZONERECORD per glyph as {left edge, width of the
// zone at the right, height}, all in em; 0 = no such zone (its mask bit is off).
// A FLOAT16 here is m / 1024 * 2^(e - 16), without the hidden bit (Flash Player 32: with it every
// zone of Futura Medium lies off its stems by up to a factor of 2).
inline float fontZoneHalf(const unsigned char* p)
{
	const unsigned v = p[0] | p[1] << 8;
	const float m = std::ldexp((float) (v & 1023), (int) (v >> 10 & 31) - 26);
	return v & 0x8000 ? -m : m;
}

// p = the first ZONERECORD: a count (2), then left edge, base line, width at the right, height (not
// two pairs of place and range, as the SWF specification has it), then the mask. Empty when no glyph has a zone: Flash treats the font as one without.
inline std::vector<std::array<float, 3>> fontZonesParse(const unsigned char* p, const unsigned char* end)
{
	std::vector<std::array<float, 3>> out;
	bool any = false;
	while (p < end)
	{
		const unsigned n = *p++;
		if (end - p < (std::ptrdiff_t) (4 * n + 1)) break;
		const unsigned char mask = p[4 * n];
		std::array<float, 3> z = { 0.0f, 0.0f, 0.0f };
		if (n == 2 && (mask & 1)) { z[0] = fontZoneHalf(p); z[1] = fontZoneHalf(p + 4); }
		if (n == 2 && (mask & 2)) z[2] = fontZoneHalf(p + 6);   // p + 2, the base line, is 0 in every font seen
		any = any || z[0] != 0.0f || z[1] != 0.0f || z[2] != 0.0f;
		out.push_back(z);
		p += 4 * n + 1;
	}
	if (!any) out.clear();
	return out;
}

// { {a, b, c}, ... } with every digit of a float.
inline void fontZonesEmit(std::ostream& out, const std::vector<std::array<float, 3>>& zones)
{
	const auto old = out.precision(9);
	out << "{ ";
	for (auto& z : zones) out << "{" << z[0] << "," << z[1] << "," << z[2] << "}, ";
	out << "}";
	out.precision(old);
}
