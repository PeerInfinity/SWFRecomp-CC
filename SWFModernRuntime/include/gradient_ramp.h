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
// stores it: 255 f in 1/256 units, at most 250. AVM1 cuts it (drawing_api/
// gradient_focal_point, 20 ratios on both signs), AVM2 (`nearest`) rounds it: 0.5 is
// 128, not 127 (regression/avm2_gradient_radial_spread). Anything that does not fit an
// int, NaN included, becomes INT_MIN in Flash's cast and ends at -250
// (avm1/movieclip_begin_gradient_fill passes "???"). A SWF's own FIXED8 focal
// value is used as it stands.
static float gradient_focal_from_script(double f, int nearest)
{
	double v = f * 255.0;
	if (!(v > -2147483649.0 && v < 2147483648.0)) return -250.0f / 256.0f;
	v = nearest ? rint(v) : trunc(v);
	if (v > 250.0) v = 250.0;
	if (v < -250.0) v = -250.0;
	return (float) (v / 256.0);
}

// Where Flash Player 32 puts a gradient on the target, linear or radial.
// `g` = the gradient's matrix (a, b, c, d of one ramp entry and the middle, in twips
// of the object), `w` = the object's matrix (its translation in px of the target).
// - The gradient's own translation is a whole number of twips. With reflect and
//   repeat it is scaled by 255/256.
// - The object's translation is snapped for the paint: at HIGH cut toward zero to
//   1/4 px (BitmapData.draw, both signs), at LOW rounded to a whole px, x.5 down.
//   That is a CHILD's rule: the matrix of a BitmapData.draw at LOW is itself cut
//   toward zero to a whole px (regression/avm2_gradient_focal_steps, -3.35 to 1.5),
//   which the caller does before.
// - The middle on the target, all added up, is rounded to 1/256 px, ties to even.
// - a to d become px by a single-precision product with 0.05f, not by a division.
// Evidence: regression/avm2_gradient_radial_spread (HIGH), lowq_gradient_orient_probe
// (LOW). The renderer has the same in WGSL (render_webgpu.c GRAD_WALK_VS).
typedef struct
{
	double a, b, c, d, tx, ty;
} GradientPlace;

static double gradient_object_snap(double px, int low)
{
	if (!(fabs(px) < 1.0e9)) return px;
	return low ? ceil(px - 0.5) : trunc(px * 4.0) / 4.0;
}

static void gradient_place(GradientPlace* p, const double g[6], const double w[6], int spread, int low)
{
	const double k = (spread ? 255.0 : 256.0) / 256.0 / 20.0;
	const double x = rint(g[4]) * k, y = rint(g[5]) * k;
	p->a = (float) (w[0] * g[0] + w[2] * g[1]) * 0.05f;
	p->b = (float) (w[1] * g[0] + w[3] * g[1]) * 0.05f;
	p->c = (float) (w[0] * g[2] + w[2] * g[3]) * 0.05f;
	p->d = (float) (w[1] * g[2] + w[3] * g[3]) * 0.05f;
	p->tx = rint((w[0] * x + w[2] * y + gradient_object_snap(w[4], low)) * 256.0) / 256.0;
	p->ty = rint((w[1] * x + w[3] * y + gradient_object_snap(w[5], low)) * 256.0) / 256.0;
}

// The place of the corner of pixel (px, py) inside a radial gradient whose rim is 1:
// the inverse matrix in single precision, times the pixel. The order decides the
// ties (every radial cell of the two rows above; regression/avm2_timeline_gradients).
// For AVM1's draw and, in WGSL, the renderer: the exact place, without the drift that
// gradient_radial_seek has.
static void gradient_radial_at(const GradientPlace* p, int px, int py, double* u, double* v)
{
	const float a = (float) p->a, b = (float) p->b, c = (float) p->c, d = (float) p->d;
	const float tx = (float) p->tx, ty = (float) p->ty, x = (float) px, y = (float) py;
	const float ad = a * d, bc = b * c, det = ad - bc;
	*u = *v = -1.0;
	if (det == 0.0f || det != det) return;
	const float ia = d / det, ib = -b / det, ic = -c / det, id = a / det;
	const float cy = c * ty, dx = d * tx, bx = b * tx, ay = a * ty;
	const float nu = cy - dx, nv = bx - ay, itx = nu / det, ity = nv / det;
	const float ux = ia * x, uy = ic * y, vx = ib * x, vy = id * y;
	const float us = ux + uy, vs = vx + vy, ut = us + itx, vt = vs + ity;
	*u = ut / 128.0;
	*v = vt / 128.0;
}

// How Flash Player 32 walks a RADIAL or FOCAL ramp along a scanline. With r = 1 / (1 - f^2),
// q = u - f and v the place of a pixel (rim 1), the entry is
//   256 (f q r + sqrt(D)),  D = q^2 r^2 + v^2 r   (f = 0: 256 sqrt(u^2 + v^2)),
// and Flash steps D by its two differences and f q r by one, all in single precision:
// - the inverse matrix (with its translation) is single precision;
// - from it, the start value and the steps are computed in double and rounded once
//   (r^2 is rounded first);
// - the sums are single precision, and they drift: up to 0.38 of an entry after 256 px,
//   which is what an exact formula misses far from the middle;
// - after 256 pixels a new span starts, as for a linear ramp.
// The unit is 128 per rim, any power of two gives the same.
// Every pixel of regression/avm2_gradient_radial_spread and the radial and focal cells
// of lowq_gradient_orient_probe, and all but one of the 36,864 radial and focal pixels of
// avm2_gradient_focal_steps (a radial value that is exactly x.5 in single precision).
typedef struct
{
	float ia, ib, ic, id, tx, ty;
	double f, r;
	int x0, y, k;                 // the pixel the sums stand at: x0 + k, k < 256
	float D, dD, ddD, B, dB;
} GradientRadial;

static void gradient_radial_init(GradientRadial* g, const GradientPlace* p, double f)
{
	const float a = (float) p->a, b = (float) p->b, c = (float) p->c, d = (float) p->d;
	const float ad = a * d, bc = b * c, det = ad - bc;
	memset(g, 0, sizeof(*g));
	g->tx = g->ty = -128.0f;
	g->k = -1;
	// A SWF may hold a focal point on the rim, where r has no value.
	g->f = f > 255.0 / 256.0 ? 255.0 / 256.0 : f < -255.0 / 256.0 ? -255.0 / 256.0 : f;
	g->r = 1.0 / (1.0 - g->f * g->f);
	if (det == 0.0f || det != det) return;
	g->ia = d / det; g->ib = -b / det; g->ic = -c / det; g->id = a / det;
	g->tx = (float) -((double) g->ia * (float) p->tx + (double) g->ic * (float) p->ty);
	g->ty = (float) -((double) g->ib * (float) p->tx + (double) g->id * (float) p->ty);
}

// Moves the sums to pixel px of the span that starts at (x0, y).
static void gradient_radial_seek(GradientRadial* g, int x0, int y, int px)
{
	const int k = (px - x0) & 255;
	x0 = px - k;
	if (g->k < 0 || g->x0 != x0 || g->y != y || g->k > k)
	{
		const double i = g->ia, j = g->ib, f = g->f, r = g->r;
		const double q = i * x0 + (double) g->ic * y + g->tx - f * 128.0;
		const double v = j * x0 + (double) g->id * y + g->ty;
		const float r2 = (float) (r * r);
		g->D = (float) (q * q * r2 + v * v * r);
		g->dD = (float) (i * (2.0 * q + i) * r2 + j * (2.0 * v + j) * r);
		g->ddD = (float) (2.0 * (i * i * r * r + j * j * r));
		g->B = (float) (f * q * r);
		g->dB = (float) (f * i * r);
		g->x0 = x0; g->y = y; g->k = 0;
	}
	for (; g->k < k; g->k++)
	{
		g->D += g->dD;
		g->dD += g->ddD;
		g->B += g->dB;
	}
}

// How Flash Player 32 walks a LINEAR ramp along a scanline, straight or turned, in
// AVM1 and AVM2, on the stage and in BitmapData.draw, at LOW and at HIGH.
// (a, b, c, d) = one ramp entry along the gradient's x and y in device px,
// (tx, ty) = its middle in device px, both from gradient_place. The unit is 1/32768 of a ramp entry (1/256
// of a gradient twip):
// - the inverse matrix is single precision: ia = d / det, ic = -c / det and
//   it = -(ia * tx + ic * ty), every operation rounded to 32 bits;
// - after that, ia and ic are rounded to 16.16 numbers in gradient twips (to the
//   nearest 1/256 of the unit), and it to the nearest unit;
// - a span starts at round(ia * x0 + ic * y), half away from zero, plus
//   it, which rounds half to even; (x0, y) = the corner of its first pixel;
// - every pixel after that adds floor(ia); after 256 pixels the next span starts.
// This decides which entry
// a pixel exactly between two reads. Every pixel of regression/avm1_turned_gradient_ties,
// avm2_turned_gradient_ties, avm2_gradient_spread_ties, avm2_gradient_wide_ties, the linear cells of
// avm2_gradient_radial_spread and lowq_gradient_orient_probe (its linear cells) agrees, the 1,612 ties of
// avm2_gradient_ties, and the turned reflect ramp of gradients/gradients.
typedef struct
{
	double ia, ic, it, step;
} GradientWalk;

static void gradient_walk_init(GradientWalk* w, const GradientPlace* p)
{
	const float a = (float) p->a, b = (float) p->b, c = (float) p->c, d = (float) p->d;
	const float tx = (float) p->tx, ty = (float) p->ty;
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
// ramp whose rim is 1 (gradient_radial_at). Every lookup reads ONE entry. Used for AVM1's BitmapData.draw readback,
// whose goldens are Windows recordings: Windows cuts the distance of a radial,
// Linux rounds it (the renderer follows Linux, render_webgpu.c
// GRADIENT_INDEX_FNS).
static int gradient_radial_entry(double x, double y, int type, int spread, double focal)
{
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
