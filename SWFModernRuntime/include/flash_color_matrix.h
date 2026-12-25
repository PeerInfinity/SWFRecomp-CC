#ifndef FLASH_COLOR_MATRIX_H
#define FLASH_COLOR_MATRIX_H

#include <math.h>
#include <stdint.h>

// Flash's brute-forced un-premultiply factors (Ruffle core/src/bitmap/bitmap_data.rs
// FLASH_PREMUL_FACTOR). unmultiply(c) = (c * factor + 0x8000) >> 16.
static const uint32_t FLASH_PREMUL_FACTOR[256] = {
	0, 16678912, 8339456, 5559638, 4169728, 3335783, 2779819, 2386603, 2086230,
	1855488, 1667892, 1518251, 1391151, 1285234, 1193302, 1111928, 1043895,
	981113, 927744, 879275, 834621, 795535, 759126, 726358, 695839, 668183,
	642538, 618737, 596651, 576171, 555964, 538706, 522104, 506319, 490557,
	477321, 464038, 451353, 439544, 428244, 417582, 407500, 397768, 388535,
	379630, 371117, 363179, 355235, 348050, 340965, 334052, 327038, 321269,
	315077, 309159, 303586, 298189, 293092, 287981, 283080, 278251, 273892,
	269268, 265179, 261087, 256971, 253160, 249322, 245508, 242164, 238575,
	235245, 231859, 228848, 225785, 222712, 219616, 216827, 213985, 211432,
	208835, 206075, 203750, 201196, 198895, 196223, 194301, 191987, 189686,
	187636, 185559, 183426, 181453, 179444, 177638, 175855, 174054, 171948,
	170489, 168695, 166889, 165365, 163519, 162045, 160508, 158970, 157429,
	156150, 154610, 153081, 151803, 150511, 148986, 147709, 146420, 145116,
	143868, 142586, 141545, 140277, 139194, 137957, 136954, 135676, 134652,
	133621, 132604, 131577, 130552, 129527, 128508, 127476, 126451, 125432,
	124670, 123645, 122818, 121847, 121082, 120060, 119288, 118263, 117502,
	116720, 115967, 115195, 114424, 113655, 112893, 112125, 111356, 110563,
	109811, 109048, 108287, 107766, 107004, 106236, 105724, 104953, 104434,
	103676, 102904, 102375, 101879, 101119, 100604, 99834, 99321, 98813, 98112,
	97533, 97019, 96509, 95994, 95486, 94713, 94185, 93689, 93179, 92667,
	92149, 91643, 91129, 90621, 90068, 89597, 89342, 88829, 88318, 87804,
	87294, 87034, 86523, 85994, 85499, 85245, 84732, 84222, 83956, 83450,
	82937, 82685, 82173, 81840, 81405, 80889, 80638, 80127, 79862, 79354,
	79103, 78590, 78332, 78077, 77565, 77308, 76795, 76541, 76284, 75766,
	75518, 75262, 74748, 74493, 74238, 73691, 73470, 73214, 72959, 72447,
	72189, 71935, 71671, 71166, 70911, 70651, 70399, 70140, 69886, 69615,
	69116, 68861, 68603, 68350, 68093, 67839, 67576, 67326, 67070, 66813,
	66556, 66302, 66046, 65791, 65408,
};

// The arithmetic of Flash's ColorMatrixFilter on a pixel that is not transparent
// (Flash Player 32: visual/filters/color_matrix*, avm2/bitmapdata_applyfilter_
// colormatrix). render_webgpu.c color_matrix_wgsl is the same in WGSL.
//
//   straight = min(255, ceil(premultiplied * factor / 65536))
//   out      = the matrix, see below
//   stored   = floor(out * alpha / 255)
//
// Pixels go in pairs, at an even x and the next. Where both are painted the matrix
// runs in fixed point: coefficients in 1/2048, each product and the offset cut to
// 1/8, the sum rounded. A pixel whose partner is transparent goes alone, in
// floating point, and is rounded to nearest. Several fixed-point layouts fit the
// captures; this one has the widths of a 16-bit multiply-high.
static inline int32_t flash_cm_coef(float m)
{
	const double v = floor((double) m * 2048.0 + 0.5);
	return (int32_t) (v < -8000000.0 ? -8000000.0 : v > 8000000.0 ? 8000000.0 : v);
}

// One row of the matrix over s = { r, g, b, a } (straight, 0..255).
static inline uint32_t flash_cm_row(const uint32_t s[4], const float row[5], int alone)
{
	double v;
	if (alone)
	{
		v = (double) row[4];
		for (int c = 0; c < 4; c++) v += (double) row[c] * s[c];
		v = floor(v + 0.5);
	}
	else
	{
		v = floor((double) row[4] * 8.0);
		for (int c = 0; c < 4; c++) v += floor((double) flash_cm_coef(row[c]) * s[c] / 256.0);
		v = floor((v + 4.0) / 8.0);
	}
	return v > 0.0 ? (v < 255.0 ? (uint32_t) v : 255u) : 0u;
}

static inline int flash_cm_is_identity(const float m[20])
{
	for (int i = 0; i < 20; i++) if (m[i] != (i % 6 == 0 ? 1.0f : 0.0f)) return 0;
	return 1;
}

// A premultiplied pixel as getPixel32 gives it. A level above its alpha is not limited:
// c * 255 / a, rounded, does not fit in 8 bits and is OR-ed into the channel above
// (Flash Player 32: regression/avm*_translucent_bitmap_*, red = alpha + 60).
static inline uint32_t flash_unmul_pixel(uint32_t c)
{
	const uint32_t a = c >> 24;
	if (a == 0) return 0;
	uint32_t out = c & 0xFF000000u;
	for (int k = 0; k < 24; k += 8)
	{
		const uint32_t v = (c >> k) & 0xFF;
		out |= (v > a ? (v * 255u + a / 2) / a : (v * FLASH_PREMUL_FACTOR[a] + 0x8000) >> 16) << k;
	}
	return out;
}

// perlinNoise in a transparent bitmap: each channel limited to the alpha. getPixel32 gives
// ff for those above it and leaves the alpha alone (FP32: regression/avm2_bitmap_points).
static inline uint32_t flash_limit_to_alpha(uint32_t c)
{
	const uint32_t a = c >> 24;
	uint32_t out = c & 0xFF000000u;
	for (int k = 0; k < 24; k += 8)
	{
		const uint32_t v = (c >> k) & 0xFF;
		out |= (v < a ? v : a) << k;
	}
	return out;
}

static inline uint32_t flash_cm_unmul(uint32_t p, uint32_t factor)
{
	const uint32_t s = (uint32_t) (((uint64_t) p * factor + 0xFFFF) >> 16);
	return s > 255 ? 255 : s;
}

#endif
