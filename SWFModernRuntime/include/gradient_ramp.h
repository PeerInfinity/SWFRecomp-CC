#ifndef GRADIENT_RAMP_H
#define GRADIENT_RAMP_H

// Single source of truth for the 256-row RGBA8 gradient ramp WALK. It started as
// a port of Ruffle's `render/wgpu/src/mesh.rs::CommonGradient::new`; Flash Player
// 32 differs at the first record and on decreasing ratios (gradient_ramp_build).
//
// Why this exists: we used to have three near-identical *segment-walking*
// builders (recompiler `SWFRecomp/src/swf.cpp::parseFillStyles`, AVM1
// `action.c::drawingGenerateGradientRamp`, AVM2 `avm2_display.c::gfx_gen_ramp`),
// each of which iterated `for ratio in [stop[s-1].ratio, stop[s].ratio]`. That
// is only equivalent to Ruffle for a STRICTLY INCREASING ratio list. SWF does
// not require that, and Ruffle never sorts the records, so:
//
//   * Duplicate ratios: Ruffle's cursor advances at most ONE record per texel
//     and pins the interpolation factor to 0 when `last.ratio == next.ratio`,
//     so k stops sharing a ratio render as k consecutive 1-pixel bands and
//     every later segment starts k-1 texels further along. The segment walkers
//     emitted zero rows (recompiler) or one wrong-coloured row (runtime).
//   * Decreasing ratios: the cursor still advances one step, one texel per
//     record. The segment walkers emitted nothing at all — and the recompiler's row count
//     then no longer summed to 256, which silently shifted every later
//     gradient off its own texture row (`gradient_nonsequential_ratios` emitted
//     336 rows into a 256-row slot).
//
// Building the whole ramp with a single texel-indexed loop makes the "exactly
// 256 rows per gradient" invariant structural instead of a property that has to
// be re-argued at every call site.
//
// Investigation and measurements:
// SWFRecomp-CC-history:SWFRecompDocs/plans/session16-fanout-reports/w2-gfx-gradient-report.md.

#include <math.h>
#include <string.h>

typedef struct
{
	unsigned char ratio;
	unsigned char r, g, b, a;
} GradientRampStop;

// Interpolation space of the three COLOUR channels. Either way the ramp comes out
// in sRGB: nothing that reads it converts.
#define GRADIENT_RAMP_SRGB   0
#define GRADIENT_RAMP_LINEAR 1 // interpolationMethod "linearRGB", as Flash Player 32 builds it (below)

// Rounding for the SRGB colour path and for the alpha channel (alpha is never
// colour-space converted — Ruffle lerps `color.a` raw).
#define GRADIENT_RAMP_TRUNC 0
#define GRADIENT_RAMP_ROUND 1

static unsigned char gradient_ramp_clamp_u8(float v)
{
	if (v <= 0.0f) return 0;
	if (v >= 255.0f) return 255;
	return (unsigned char) v;
}

// Flash Player 32's linearRGB ramp: both endpoints cut to 8-bit linear light, the
// interpolation cut to 8 bits, and the way back to sRGB cut again. Exact on every
// entry FP32 shows in avm1/movieclip_begin_gradient_fill, drawing_api/
// gradient_focal_point and gradients/focal_radial. The arithmetic is double on
// purpose: full scale comes back as 254, in Flash too.
static unsigned char gradient_ramp_to_linear_u8(unsigned char c)
{
	double v = c / 255.0;
	v = v <= 0.04045 ? v / 12.92 : pow((v + 0.055) / 1.055, 2.4);
	return (unsigned char) (v * 255.0);
}

static unsigned char gradient_ramp_from_linear_u8(unsigned char c)
{
	double v = c / 255.0;
	v = v <= 0.0031308 ? v * 12.92 : 1.055 * pow(v, 1.0 / 2.4) - 0.055;
	return (unsigned char) (v * 255.0);
}

static unsigned char gradient_ramp_chan(unsigned char start, unsigned char end,
                                        float t, int space, int rounding)
{
	float v;
	if (space == GRADIENT_RAMP_LINEAR)
	{
		start = gradient_ramp_to_linear_u8(start);
		end = gradient_ramp_to_linear_u8(end);
		v = (float) start + t * ((float) end - (float) start);
		return gradient_ramp_from_linear_u8(gradient_ramp_clamp_u8(v));
	}
	v = (float) start + t * ((float) end - (float) start);
	if (rounding == GRADIENT_RAMP_ROUND) v += 0.5f;
	return gradient_ramp_clamp_u8(v);
}

// The focal ratio of beginGradientFill / lineGradientStyle, as Flash Player 32
// stores it: floor(255 f) in 1/256 units, at most 250 (drawing_api/
// gradient_focal_point, 20 ratios on both signs). Anything that does not fit an
// int, NaN included, becomes INT_MIN in Flash's cast and ends at -250
// (avm1/movieclip_begin_gradient_fill passes "???"). A SWF's own FIXED8 focal
// value is used as it stands.
static float gradient_focal_from_script(double f)
{
	double v = f * 255.0;
	if (!(v > -2147483649.0 && v < 2147483648.0)) return -250.0f / 256.0f;
	v = v < 0.0 ? ceil(v) : floor(v);
	if (v > 250.0) v = 250.0;
	if (v < -250.0) v = -250.0;
	return (float) (v / 256.0);
}

// The ramp entry Flash Player 32 paints at gradient position (x, y), in units
// where the gradient square is [-128, 128], so a linear ramp moves one entry per
// unit. Every lookup reads ONE entry; the spread (0 pad, 1 reflect, 2 repeat)
// wraps the entry number, not the position. Used for BitmapData.draw readback,
// whose goldens are Windows recordings: Windows cuts the distance of a radial,
// Linux rounds it (the renderer follows Linux, render_webgpu.c
// GRADIENT_INDEX_FNS).
static int gradient_ramp_entry(double x, double y, int type, int spread, double focal)
{
	double u = x + 128.0;
	if (type != 0x10)
	{
		x /= 128.0;
		y /= 128.0;
		u = sqrt(x * x + y * y) * 256.0;
		if (type == 0x13 && focal != 0.0)
		{
			double dx = focal - x, l = sqrt(dx * dx + y * y);
			double denom = l > 0.0
				? sqrt(fmax(1.0 - focal * focal * y * y / (l * l), 0.0)) + focal * dx / l : 1.0;
			u = fabs(denom) < 0.00001 ? 0.0 : l / denom * 256.0;
		}
	}
	if (!(u > -1.0e8)) u = -1.0e8;
	if (u > 1.0e8) u = 1.0e8;
	int i = (int) floor(u);
	if (spread == 1) { i &= 511; return i < 256 ? i : 511 - i; }
	if (spread == 2) return i & 255;
	return i < 0 ? 0 : i > 255 ? 255 : i;
}

// Build the 256-row RGBA8 ramp for `stops[0..n)` into `out` (256 * 4 bytes).
// `stops` is used in FILE ORDER — never sort it, Ruffle does not.
static void gradient_ramp_build(const GradientRampStop* stops, int n,
                                int space, int rounding, unsigned char* out)
{
	int t;
	int last = -1;

	if (n <= 0)
	{
		memset(out, 0, 256 * 4);
		return;
	}

	for (t = 0; t < 256; ++t)
	{
		const GradientRampStop* ls;
		const GradientRampStop* ns;
		float a;

		// The cursor advances by at most one record per texel, and it starts
		// BEFORE the first one: with ratios 50, 50 entry 51 still has the first
		// colour (FP32: avm1/movieclip_begin_gradient_fill, visual/
		// gradient_same_ratios; Ruffle starts at the first record).
		if (last + 1 < n && t > (int) stops[last + 1].ratio) last += 1;
		ls = &stops[last < 0 ? 0 : last];
		ns = &stops[last < 0 ? 0 : last + 1 < n ? last + 1 : n - 1];

		if (t <= (int) ls->ratio || ls->ratio >= ns->ratio)
		{
			// Before the first record, or a duplicate or decreasing ratio: a
			// full stop of this record's colour (visual/
			// gradient_nonsequential_ratios).
			a = 0.0f;
		}
		else if (t > (int) ns->ratio)
		{
			a = 1.0f;
		}
		else
		{
			a = ((float) t - (float) ls->ratio)
			    / ((float) ns->ratio - (float) ls->ratio);
		}

		out[t * 4 + 0] = gradient_ramp_chan(ls->r, ns->r, a, space, rounding);
		out[t * 4 + 1] = gradient_ramp_chan(ls->g, ns->g, a, space, rounding);
		out[t * 4 + 2] = gradient_ramp_chan(ls->b, ns->b, a, space, rounding);
		out[t * 4 + 3] = gradient_ramp_chan(ls->a, ns->a, a,
		                                    GRADIENT_RAMP_SRGB, rounding);
	}
}

#endif // GRADIENT_RAMP_H
