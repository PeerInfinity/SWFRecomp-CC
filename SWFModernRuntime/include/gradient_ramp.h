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

// How Flash Player 32 walks a LINEAR ramp along a scanline, straight or turned, in
// AVM1 and AVM2, on the stage and in BitmapData.draw, at LOW and at HIGH.
// (a, b, c, d) = one ramp entry along the gradient's x and y in device TWIPS,
// (tx, ty) = its middle in device px. The unit is 1/32768 of a ramp entry (1/256
// of a gradient twip):
// - a to d become px by a single-precision product with 0.05f, not by a division;
// - the inverse matrix is single precision: ia = d / det, ic = -c / det and
//   it = -(ia * tx + ic * ty), every operation rounded to 32 bits;
// - after that, ia and ic are rounded to 16.16 numbers in gradient twips (to the
//   nearest 1/256 of the unit), and it to the nearest unit;
// - a span starts at round(ia * x0 + ic * y), half away from zero, plus
//   it, which rounds half to even; (x0, y) = the corner of its first pixel;
// - every pixel after that adds floor(ia); after 256 pixels the next span starts.
// The translation comes through gradient_linear_translate. This decides which entry
// a pixel exactly between two reads. Every pixel of regression/avm1_turned_gradient_ties,
// avm2_turned_gradient_ties, avm2_gradient_spread_ties, avm2_gradient_wide_ties and
// lowq_gradient_orient_probe (its linear cells) agrees, the 1,612 ties of
// avm2_gradient_ties, and the turned reflect ramp of gradients/gradients.
typedef struct
{
	double ia, ic, it, step;
} GradientWalk;

static void gradient_walk_init(GradientWalk* w, double a_, double b_, double c_, double d_,
                               double tx_, double ty_)
{
	const float a = (float) a_ * 0.05f, b = (float) b_ * 0.05f, c = (float) c_ * 0.05f, d = (float) d_ * 0.05f;
	const float tx = (float) tx_, ty = (float) ty_;
	const float ad = a * d, bc = b * c, det = ad - bc;
	w->ia = w->ic = w->it = w->step = 0.0;
	if (det == 0.0f || det != det) return;
	const float ia = d / det, ic = -c / det;
	const float px = ia * tx, py = ic * ty, it = -(px + py);
	w->ia = rint((double) ia * 8388608.0) / 256.0;
	w->ic = rint((double) ic * 8388608.0) / 256.0;
	w->it = rint((double) it * 32768.0) + 128.0 * 32768.0;
	w->step = floor(w->ia);
}

// The entry, before the spread, of the pixel `k` px into the span that starts at (x0, y).
static double gradient_walk_at(const GradientWalk* w, int x0, int y, int k)
{
	x0 += k & ~255;
	k &= 255;
	return floor((round(w->ia * x0 + w->ic * y) + w->it + w->step * k) / 32768.0);
}

// The middle of a LINEAR gradient, one coordinate in twips: whole twips, times
// 255/256 when it reflects or repeats, then to the nearest 1/256 px. This comes
// before the object's own matrix.
static double gradient_linear_translate(double twips, int spread)
{
	return rint(rint(twips) * (spread ? 255.0 : 256.0) / 20.0) * (20.0 / 256.0);
}

// The spread wraps the entry number: 0 pad, 1 reflect, 2 repeat.
static int gradient_spread_entry(double u, int spread)
{
	if (!(u > -1.0e8)) u = -1.0e8;
	if (u > 1.0e8) u = 1.0e8;
	int i = (int) floor(u);
	if (spread == 1) { i &= 511; return i < 256 ? i : 511 - i; }
	if (spread == 2) return i & 255;
	return i < 0 ? 0 : i > 255 ? 255 : i;
}

// The ramp entry Flash Player 32 paints at gradient position (x, y) of a RADIAL
// ramp, in units where the gradient square is [-128, 128]. Every lookup reads ONE
// entry. Used for AVM1's BitmapData.draw readback,
// whose goldens are Windows recordings: Windows cuts the distance of a radial,
// Linux rounds it (the renderer follows Linux, render_webgpu.c
// GRADIENT_INDEX_FNS).
static int gradient_radial_entry(double x, double y, int type, int spread, double focal)
{
	x /= 128.0;
	y /= 128.0;
	double u = sqrt(x * x + y * y) * 256.0;
	if (type == 0x13 && focal != 0.0)
	{
		double dx = focal - x, l = sqrt(dx * dx + y * y);
		double denom = l > 0.0
			? sqrt(fmax(1.0 - focal * focal * y * y / (l * l), 0.0)) + focal * dx / l : 1.0;
		u = fabs(denom) < 0.00001 ? 0.0 : l / denom * 256.0;
	}
	return gradient_spread_entry(u, spread);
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
