#ifndef PIXEL_DISSOLVE_H
#define PIXEL_DISSOLVE_H

// The order in which BitmapData.pixelDissolve visits an area, shared by AVM1
// and AVM2. Flash uses the shift register of "A Digital Dissolve Effect" (Mike
// Morton, Graphics Gems, 1990): the state is the column in its low bits and the
// row above them, a state outside the area is passed over, and the state comes
// back to the script as the next randomSeed. FP32 captures: regression/
// avm2_pixel_dissolve_order (2 x 2 and 3 x 3, every line) and the golden of
// avm1/bitmap_data_thorough/pixelDissolve (2 x 2, 60 calls). An area whose
// register is five bits or more was not captured; its feedback term is the
// table's.

#include <stdint.h>

typedef struct
{
	uint32_t state, mask, w, h;
	uint32_t col_bits;
	uint32_t left;      // pixels still to visit after (0, 0)
} PixelDissolve;

static inline uint32_t pixel_dissolve_bits(uint32_t size)
{
	uint32_t bits = 0;
	for (uint32_t v = size - 1; v > 0; v >>= 1) bits++;
	return bits;
}

// Returns 0 for an area less than two pixels wide or high: Flash writes nothing
// there, not even the first pixel, and returns the seed as it came. Otherwise
// the caller writes pixel (0, 0) and then every pixel pixel_dissolve_next gives.
static inline int pixel_dissolve_init(PixelDissolve* d, int32_t w, int32_t h,
                                      int32_t seed, int32_t num_pixels)
{
	static const uint32_t masks[33] = {
		0, 0, 0x3, 0x6, 0xC, 0x14, 0x30, 0x60, 0xB8, 0x110, 0x240, 0x500,
		0xCA0, 0x1B00, 0x3500, 0x6000, 0xB400, 0x12000, 0x20400, 0x72000,
		0x90000, 0x140000, 0x300000, 0x420000, 0xD80000, 0x1200000, 0x3880000,
		0x7200000, 0x9000000, 0x14000000, 0x32800000, 0x48000000, 0xA3000000,
	};
	if (w < 2 || h < 2) return 0;
	d->w = (uint32_t) w;
	d->h = (uint32_t) h;
	d->col_bits = pixel_dissolve_bits(d->w);
	uint32_t bits = d->col_bits + pixel_dissolve_bits(d->h);
	if (bits > 32) return 0;
	d->mask = masks[bits];
	// 0 is the one state the register never leaves, so it stands for another.
	d->state = seed != 0 ? (uint32_t) seed : d->mask;
	// The count is unsigned: AVM1 passes -1 on as 4294967295, which stalls
	// Flash. The order repeats after w * h - 1 pixels, so go round once and add
	// only what is left over.
	uint64_t period = (uint64_t) d->w * d->h - 1, n = (uint32_t) num_pixels;
	if (n > period) n = period + (n - period) % period;
	d->left = (uint32_t) n;
	return 1;
}

static inline uint32_t pixel_dissolve_step(const PixelDissolve* d, uint32_t s)
{
	return (s >> 1) ^ ((s & 1u) ? d->mask : 0u);
}

// The next pixel of the area; 0 when done. A seed outside the area can run into
// state 0 (7 on 2 x 2): Flash then writes no more.
static inline int pixel_dissolve_next(PixelDissolve* d, uint32_t* x, uint32_t* y)
{
	if (d->left == 0) return 0;
	while (d->state != 0)
	{
		uint32_t s = d->state;
		*x = s & ((1u << d->col_bits) - 1u);
		*y = s >> d->col_bits;
		d->state = pixel_dissolve_step(d, s);
		if (*x < d->w && *y < d->h)
		{
			d->left--;
			return 1;
		}
	}
	return 0;
}

#endif
