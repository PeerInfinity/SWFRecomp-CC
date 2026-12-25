#pragma once
// DefineMorphShape: one value between its two ends. Flash Player 32 takes the
// ratio as 16.16 and ROUNDS: 255 -> 0 and 0 -> 255 at 32768 are both 128
// (regression/avm2_morph; the four middle frames of from_gnash morph_test1).
// Ruffle cuts colours (core/src/display_object/morph_shape.rs lerp_color), so
// its own golden of visual/cache_as_bitmap/morph has one level less than Flash.
#include <math.h>

static inline double morph_lerp(double start, double end, unsigned ratio)
{
	if (ratio >= 65535u) return floor(end + 0.5);
	return floor((start * (65536.0 - ratio) + end * ratio) / 65536.0 + 0.5);
}

// A colour kept as u8 / 255.
static inline float morph_lerp_unorm(float start, float end, unsigned ratio)
{
	return (float) (morph_lerp(floor(start * 255.0 + 0.5), floor(end * 255.0 + 0.5), ratio) / 255.0);
}
