#ifndef RENDERING_TEXT_CLIP_H
#define RENDERING_TEXT_CLIP_H

#include <math.h>
#include <rendering/root_version.h>

// What cuts the letters of a text field (Flash Player 32, versions 8 and 13 and AVM2, LOW and HIGH;
// regression/avm1_field_edges_*, avm2_field_edges_*). A field's box alone cuts nothing: letters may
// stand out of it on every side, turned or not. Only
//  - a text wider than the field (but not with autoSize) is cut, at the field less its 2 px gutter on all four sides, and so is device
//    text of any width (visual/fonts/font_lookup_as3 at the left; the other sides are not measured);
//  - "advanced" letters are cut 3 px outside the field;
//  - a field too small for its gutters shows no letter;
//  - a field drawn through a bitmap (cacheAsBitmap or a filter, its own or a parent's) is cut 1 px outside.
// (A line that does not fit whole is left out by the layout, not cut.)
enum { TEXT_CLIP_NONE = 0, TEXT_CLIP_VIEW, TEXT_CLIP_ADVANCED, TEXT_CLIP_BITMAP, TEXT_CLIP_ALL };

// r: x, y, w, h of the field in twips; becomes the clip. Returns its kind.
// too_wide: or device text.
static inline int text_clip_place(int r[4], int too_wide, int advanced)
{
	if (r[2] < 80 || r[3] < 80 || (too_wide && (r[2] == 80 || r[3] == 80))) return TEXT_CLIP_ALL;
	if (!too_wide && !advanced) return TEXT_CLIP_NONE;
	const int d = too_wide ? 40 : -60;
	r[0] += d;
	r[1] += d;
	r[2] -= 2 * d;
	r[3] -= 2 * d;
	return too_wide ? TEXT_CLIP_VIEW : TEXT_CLIP_ADVANCED;
}

// One edge of the clip, in px, of an upright field. At LOW it goes to whole px as the place of the field
// does, and the field's box goes with it. At HIGH Flash cuts through the pixel; a caller that clips by
// whole px (draw()) takes the nearest, a half outward.
static inline double text_clip_edge(double v, int far_side, int high)
{
	if (!high) return flash_text_place(v, 1);
	v = floor(v * 1024.0 + 0.5) / 1024.0;
	return far_side ? floor(v + 0.5) : ceil(v - 0.5);
}

// An input field keeps room for the caret: its text counts as too wide earlier. Flash Player 32 cuts a 28 px
// text in 36 px of room and not in 38 (12 px letters); whether the size of the font matters is not known.
#define TEXT_CLIP_INPUT_ROOM 180

// The clip of a field drawn through a bitmap: r (field twips) placed by w (stage twips), as x0, y0, x1, y1 in
// stage twips. dtw = one px in twips. An AVM1 movie below version 13 has one px more at the far sides at HIGH.
static inline void text_clip_bitmap(const double w[6], const int r[4], double dtw, int high, int avm1, float out[4])
{
	double lo[2] = { 1e30, 1e30 }, hi[2] = { -1e30, -1e30 };
	for (int i = 0; i < 4; i++)
	{
		const double x = r[0] + (i & 1 ? r[2] : 0), y = r[1] + (i & 2 ? r[3] : 0);
		const double p[2] = { (w[0] * x + w[2] * y + w[4]) / dtw, (w[1] * x + w[3] * y + w[5]) / dtw };
		for (int k = 0; k < 2; k++)
		{
			if (p[k] < lo[k]) lo[k] = p[k];
			if (p[k] > hi[k]) hi[k] = p[k];
		}
	}
	const int upright = w[1] == 0.0 && w[2] == 0.0;
	const int more = high && avm1 && flash_own_version() < 13;
	for (int k = 0; k < 2; k++)
	{
		const double a = high && upright ? floor(lo[k] + 1e-3) : nearbyint(lo[k]);
		const double b = upright ? a + nearbyint(hi[k] - lo[k]) : nearbyint(hi[k]);
		out[k] = (float) ((a - 1.0) * dtw);
		out[2 + k] = (float) ((b + 1.0 + more) * dtw);
	}
}

// Static text is not cut by the bounds of its tag (r, as x, y, w, h in twips) but for two cases
// (regression/avm1_text_bounds_*, avm2_text_bounds_*): "advanced" text ends 3 px outside them, and text that is
// itself cached as a bitmap or filtered ends at them, in whole px: this gives those, as text_clip_bitmap.
#define TEXT_CLIP_ADVANCED_MARGIN 60
static inline void text_clip_static_bitmap(const double w[6], const int r[4], double dtw, int high, int avm1, float out[4])
{
	double lo[2] = { 1e30, 1e30 }, hi[2] = { -1e30, -1e30 };
	for (int i = 0; i < 4; i++)
	{
		const double x = r[0] + (i & 1 ? r[2] : 0), y = r[1] + (i & 2 ? r[3] : 0);
		const double p[2] = { (w[0] * x + w[2] * y + w[4]) / dtw, (w[1] * x + w[3] * y + w[5]) / dtw };
		for (int k = 0; k < 2; k++)
		{
			if (p[k] < lo[k]) lo[k] = p[k];
			if (p[k] > hi[k]) hi[k] = p[k];
		}
	}
	const int more = high && avm1 && flash_own_version() < 13;
	for (int k = 0; k < 2; k++)
	{
		out[k] = (float) ((high ? floor(lo[k] + 1e-3) : nearbyint(lo[k])) * dtw);
		out[2 + k] = (float) ((high ? ceil(hi[k] - 1e-3) + more : nearbyint(hi[k])) * dtw);
	}
}

#endif
