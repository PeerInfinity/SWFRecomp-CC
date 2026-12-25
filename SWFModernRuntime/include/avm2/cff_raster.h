// renderingMode "cff" of flash.text.engine: a glyph of a DefineFont4 face as 8-bit
// coverage. Flash draws it alike at every stage quality: horizontal stems hinted, the
// pen on a quarter pixel, exact area coverage of flattened curves, then a contrast curve
// (FP32 captures textline_shaping, textline_normal).
//
// The hinter is written from Adobe's algorithm for CFF rasterisation: alignment zones as
// in the "Adobe Type 1 Font Format" (chapter 5) and Technical Notes 5176 and 5177, and
// the hint map that Adobe published with its CFF engine (FreeType 2.4.12 and later,
// src/psaux/psblues.c and pshints.c, where the constants come from). Only y is hinted.
// Differences: floating point for 16.16, no stem darkening (Flash shows none), no
// language group 1 (CJK) em box.
//
// Static; include it from one file (avm2_text.c).
#pragma once

#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <avm2/avm2_abc.h>

enum { CFF_MAX_EDGES = 192, CFF_MAX_STEMS = 96, CFF_MAX_ZONES = 12 };
enum { CFF_PAIR_BOTTOM = 1, CFF_PAIR_TOP = 2, CFF_GHOST_BOTTOM = 4, CFF_GHOST_TOP = 8,
       CFF_LOCKED = 16, CFF_SYNTHETIC = 32 };

typedef struct { double cs, ds, scale; int flags, stem; } CffEdge;
typedef struct { double bottom, top, flat; int is_bottom; } CffZone;   // flat: device
typedef struct
{
	CffZone zone[CFF_MAX_ZONES];
	int zones, no_overshoot;
	double shift, fuzz;
} CffBlues;
typedef struct { CffEdge edge[CFF_MAX_EDGES]; int count; double scale; } CffMap;
typedef struct { double lo, hi, ds_lo, ds_hi; int used; } CffStem;

static double cff_round(double v) { return floor(v + 0.5); }

static void cff_blues_init(CffBlues* b, const Avm2CffPrivate* p, double scale)
{
	memset(b, 0, sizeof(*b));
	b->shift = p->blue_shift;
	b->fuzz = p->blue_fuzz;
	double flat[CFF_MAX_ZONES], tallest = 0;
	for (int k = 0; k + 1 < p->blue_count + p->other_count && b->zones < CFF_MAX_ZONES; k += 2)
	{
		const int other = k >= p->blue_count;
		const float* v = other ? p->other_blues + (k - p->blue_count) : p->blues + k;
		if (v[0] > v[1]) continue;
		CffZone* z = &b->zone[b->zones];
		z->bottom = v[0];
		z->top = v[1];
		z->is_bottom = other || k == 0;
		tallest = fmax(tallest, z->top - z->bottom);
		flat[b->zones++] = z->is_bottom ? z->top : z->bottom;
	}
	// A family zone less than a pixel away takes over.
	for (int i = 0; i < b->zones; i++)
	{
		double best = 1e30, own = flat[i];
		for (int k = 0; k + 1 < p->family_count + p->family_other_count; k += 2)
		{
			const int other = k >= p->family_count;
			const float* v = other ? p->family_other + (k - p->family_count) : p->family_blues + k;
			if ((other || k == 0) != b->zone[i].is_bottom) continue;
			const double f = b->zone[i].is_bottom ? v[1] : v[0], d = fabs(own - f);
			if (d < best && d < 1.0 / scale) { best = d; flat[i] = f; }
			if (d == 0) break;
		}
	}
	double blue_scale = p->blue_scale, boost = 0;
	if (tallest > 0 && blue_scale > 1.0 / tallest) blue_scale = 1.0 / tallest;
	if (scale < blue_scale)
	{
		// Small sizes: no overshoot, and the flat edges lean outward.
		b->no_overshoot = 1;
		boost = fmin(0.6 - 0.6 * scale / blue_scale, 0x7FFF / 65536.0);
	}
	for (int i = 0; i < b->zones; i++)
		b->zone[i].flat = cff_round(flat[i] * scale + (b->zone[i].is_bottom ? -boost : boost));
}

// Moves a stem whose edge lies in an alignment zone; 1 = it did.
static int cff_blues_capture(const CffBlues* b, CffEdge* lo, CffEdge* hi)
{
	double move = 0;
	int hit = 0;
	for (int i = 0; i < b->zones && !hit; i++)
	{
		const CffZone* z = &b->zone[i];
		const CffEdge* e = z->is_bottom ? lo : hi;
		if (e->flags == 0 || e->cs < z->bottom - b->fuzz || e->cs > z->top + b->fuzz) continue;
		double to = cff_round(e->ds);
		if (b->no_overshoot) to = z->flat;
		else if (z->is_bottom) { if (z->top - e->cs >= b->shift) to = fmin(to, z->flat - 1); }
		else if (e->cs - z->bottom >= b->shift) to = fmax(to, z->flat + 1);
		move = to - e->ds;
		hit = 1;
	}
	if (!hit) return 0;
	if (lo->flags) { lo->ds += move; lo->flags |= CFF_LOCKED; }
	if (hi->flags) { hi->ds += move; hi->flags |= CFF_LOCKED; }
	return 1;
}

static double cff_map(const CffMap* m, double cs)
{
	if (m->count == 0) return cs * m->scale;
	int i = 0;
	while (i < m->count - 1 && cs >= m->edge[i + 1].cs) i++;
	const CffEdge* e = &m->edge[i];
	return (cs - e->cs) * (i == 0 && cs < e->cs ? m->scale : e->scale) + e->ds;
}

static void cff_edge(CffEdge* e, const CffStem* s, int stem, double scale, int bottom)
{
	const double w = s->hi - s->lo;
	memset(e, 0, sizeof(*e));
	if (w == -21) { if (bottom) { e->cs = s->hi; e->flags = CFF_GHOST_BOTTOM; } }
	else if (w == -20) { if (!bottom) { e->cs = s->lo; e->flags = CFF_GHOST_TOP; } }
	else
	{
		e->cs = (w < 0) == bottom ? s->hi : s->lo;
		e->flags = bottom ? CFF_PAIR_BOTTOM : CFF_PAIR_TOP;
	}
	e->scale = scale;
	e->stem = stem;
	e->ds = e->cs * scale;
	if (e->flags && s->used)
	{
		e->ds = bottom ? s->ds_lo : s->ds_hi;
		e->flags |= CFF_LOCKED;
	}
}

static void cff_insert(CffMap* m, const CffMap* initial, CffEdge lo, CffEdge hi)
{
	const int pair = lo.flags != 0 && hi.flags != 0;
	CffEdge* a = lo.flags ? &lo : &hi;
	if (a->flags == 0 || (pair && hi.cs < lo.cs)) return;
	int at = 0;
	while (at < m->count && m->edge[at].cs < a->cs) at++;
	if (at < m->count
	    && (m->edge[at].cs == a->cs || (pair && m->edge[at].cs <= hi.cs) || (m->edge[at].flags & CFF_PAIR_TOP)))
		return;
	if (initial != NULL && !(a->flags & CFF_LOCKED))
	{
		if (pair)
		{
			const double mid = cff_map(initial, (lo.cs + hi.cs) / 2), half = (hi.cs - lo.cs) / 2 * m->scale;
			lo.ds = mid - half;
			hi.ds = mid + half;
		}
		else a->ds = cff_map(initial, a->cs);
	}
	if (at > 0 && a->ds < m->edge[at - 1].ds) return;
	if (at < m->count && (pair ? hi.ds : a->ds) > m->edge[at].ds) return;
	if (m->count + 1 + pair > CFF_MAX_EDGES) return;
	memmove(&m->edge[at + 1 + pair], &m->edge[at], (size_t) (m->count - at) * sizeof(CffEdge));
	m->edge[at] = *a;
	if (pair) m->edge[at + 1] = hi;
	m->count += 1 + pair;
}

// Puts one edge of every free stem on a pixel row, by the smaller move that keeps half a
// pixel to its neighbours; a stem that could not take its best move is tried again, up.
static void cff_adjust(CffMap* m)
{
	struct { int j; double up; } again[CFF_MAX_EDGES];
	int retry = 0;
	const double gap = 0.5;
	CffEdge* e = m->edge;
	for (int i = 0; i < m->count; i++)
	{
		const int pair = (e[i].flags & (CFF_PAIR_BOTTOM | CFF_PAIR_TOP)) != 0 && i + 1 < m->count;
		const int j = i + pair;
		if (!(e[i].flags & CFF_LOCKED))
		{
			const double fd = e[i].ds - floor(e[i].ds), fu = e[j].ds - floor(e[j].ds);
			const double up = fmin(fd == 0 ? 0 : 1 - fd, fu == 0 ? 0 : 1 - fu), down = fmax(-fd, -fu);
			const int room_down = i == 0 || e[i - 1].ds <= e[i].ds + down - gap;
			double move;
			int save = 0;
			if (j >= m->count - 1 || e[j + 1].ds >= e[j].ds + up + gap)
				move = room_down && -down < up ? down : up;
			else if (room_down) { move = down; save = up < -down; }
			else { move = 0; save = 1; }
			if (save && j < m->count - 1 && !(e[j + 1].flags & CFF_LOCKED))
			{
				again[retry].j = j;
				again[retry++].up = up - move;
			}
			e[i].ds += move;
			if (pair) e[j].ds += move;
		}
		if (i > 0 && e[i].cs != e[i - 1].cs) e[i - 1].scale = (e[i].ds - e[i - 1].ds) / (e[i].cs - e[i - 1].cs);
		if (pair)
		{
			if (e[j].cs != e[i].cs) e[i].scale = (e[j].ds - e[i].ds) / (e[j].cs - e[i].cs);
			i++;
		}
	}
	while (retry-- > 0)
	{
		const int j = again[retry].j;
		if (j >= m->count - 1 || e[j + 1].ds < e[j].ds + again[retry].up + gap) continue;
		e[j].ds += again[retry].up;
		if (j > 0 && (e[j].flags & (CFF_PAIR_BOTTOM | CFF_PAIR_TOP))) e[j - 1].ds += again[retry].up;
	}
}

// The map of the stems in `mask`. initial == NULL makes the initial map: captured stems only.
static void cff_build(CffMap* m, const CffMap* initial, const CffBlues* b, CffStem* st, int n,
                      uint32_t mask, double scale)
{
	m->count = 0;
	m->scale = scale;
	uint8_t left[CFF_MAX_STEMS];
	for (int i = 0; i < n; i++)
	{
		left[i] = i >= 32 || (mask >> i & 1);
		if (!left[i]) continue;
		CffEdge lo, hi;
		cff_edge(&lo, &st[i], i, scale, 1);
		cff_edge(&hi, &st[i], i, scale, 0);
		if (((lo.flags | hi.flags) & CFF_LOCKED) || cff_blues_capture(b, &lo, &hi))
		{
			cff_insert(m, initial, lo, hi);
			left[i] = 0;
		}
	}
	if (initial == NULL)
	{
		if (m->count == 0 || m->edge[0].cs > 0 || m->edge[m->count - 1].cs < 0)
		{
			CffEdge zero = { 0, 0, scale, CFF_GHOST_BOTTOM | CFF_LOCKED | CFF_SYNTHETIC, 0 }, none;
			memset(&none, 0, sizeof(none));
			cff_insert(m, NULL, zero, none);
		}
	}
	else
		for (int i = 0; i < n; i++)
		{
			if (!left[i]) continue;
			CffEdge lo, hi;
			cff_edge(&lo, &st[i], i, scale, 1);
			cff_edge(&hi, &st[i], i, scale, 0);
			cff_insert(m, initial, lo, hi);
		}
	cff_adjust(m);
	if (initial == NULL) return;
	for (int i = 0; i < m->count; i++)
	{
		const CffEdge* e = &m->edge[i];
		if (e->flags & CFF_SYNTHETIC) continue;
		if (e->flags & (CFF_PAIR_TOP | CFF_GHOST_TOP)) st[e->stem].ds_hi = e->ds;
		else st[e->stem].ds_lo = e->ds;
		st[e->stem].used = 1;
	}
}

// The glyph's rows in device px, y down, pen at 0: out = {command, x, y}, as many as the
// path has. sx, sy: px a font unit.
static void cff_hint_path(const Avm2CffFace* f, uint32_t g, double sx, double sy, int hint, double (*out)[3])
{
	const uint32_t a = f->path_start[g], b = f->path_start[g + 1];
	static CffMap initial, map;
	CffStem st[CFF_MAX_STEMS];
	int n = 0;
	for (uint32_t i = f->stem_start[g]; i < f->stem_start[g + 1] && n < CFF_MAX_STEMS; i++, n++)
	{
		memset(&st[n], 0, sizeof(st[n]));
		st[n].lo = f->stems[i][0];
		st[n].hi = f->stems[i][1];
	}
	CffBlues blues;
	if (hint)
	{
		cff_blues_init(&blues, &f->privates[f->glyph_private != NULL ? f->glyph_private[g] : 0], sy);
		cff_build(&initial, NULL, &blues, st, n, ~0u, sy);
	}
	uint32_t k = f->mask_start[g];
	const uint32_t ke = f->mask_start[g + 1];
	int built = 0;
	for (uint32_t i = a; i < b; i++)
	{
		if (hint)
		{
			int fresh = !built;
			uint32_t mask = ~0u;
			for (; k < ke && f->masks[k][0] <= i - a; k++)
			{
				if (f->masks[k][2]) cff_build(&map, &initial, &blues, st, n, f->masks[k][1], sy);
				else { mask = f->masks[k][1]; fresh = 1; }
			}
			if (fresh) cff_build(&map, &initial, &blues, st, n, mask, sy);
			built = 1;
		}
		out[i - a][0] = f->path[i][0];
		out[i - a][1] = f->path[i][1] * sx;
		out[i - a][2] = hint ? -cff_map(&map, -(double) f->path[i][2]) : f->path[i][2] * sy;
	}
}

typedef struct
{
	double (*pt)[2];
	uint32_t n, cap;
	uint32_t* start;    // contour i = points [start[i], start[i + 1])
	uint32_t contours, ccap;
} CffPoly;

static int cff_poly_add(CffPoly* p, double x, double y)
{
	if (p->n == p->cap)
	{
		const uint32_t cap = p->cap ? p->cap * 2 : 256;
		void* q = realloc(p->pt, (size_t) cap * sizeof(*p->pt));
		if (q == NULL) return 0;
		p->pt = (double (*)[2]) q;
		p->cap = cap;
	}
	p->pt[p->n][0] = x;
	p->pt[p->n++][1] = y;
	return 1;
}

// A cubic is halved until both controls are this near (px, each axis) to the chord's thirds.
#define CFF_FLAT 0.2
static int cff_cubic(CffPoly* p, const double* a, const double* b, const double* c, const double* d, int depth)
{
	double far = 0;
	for (int z = 0; z < 2; z++)
		far = fmax(far, fmax(fabs(b[z] - (2 * a[z] + d[z]) / 3), fabs(c[z] - (a[z] + 2 * d[z]) / 3)));
	if (far <= CFF_FLAT || depth > 8) return cff_poly_add(p, d[0], d[1]);
	double ab[2], bc[2], cd[2], l[2], r[2], m[2];
	for (int z = 0; z < 2; z++)
	{
		ab[z] = (a[z] + b[z]) / 2; bc[z] = (b[z] + c[z]) / 2; cd[z] = (c[z] + d[z]) / 2;
		l[z] = (ab[z] + bc[z]) / 2; r[z] = (bc[z] + cd[z]) / 2; m[z] = (l[z] + r[z]) / 2;
	}
	return cff_cubic(p, a, ab, l, m, depth + 1) && cff_cubic(p, m, r, cd, d, depth + 1);
}

// Flash blends "cff" text in a space of gamma 1.8, per channel and in whole levels:
// cff_out[b + ((f - b) * c >> 8)] with f, b the levels of the ink and of what is below it
// through cff_lin, c the coverage. An ink with an alpha is mixed with what is below first,
// in plain levels. FP32, textline_cff_color: 12 colours on white and on black give one
// coverage at every px. render_webgpu.c fs_text is the same on the stage.
static uint8_t cff_lin[256], cff_out[256];
static void cff_tables(void)
{
	if (cff_lin[255] != 0) return;
	for (int i = 0; i < 256; i++)
	{
		cff_lin[i] = (uint8_t) (255 * pow(i / 255.0, 1.8) + 0.5);
		cff_out[i] = (uint8_t) (255 * pow(i / 255.0, 1 / 1.8) + 0.5);
	}
}
// f over the opaque level b; ink = 0..256.
static uint32_t cff_mix(uint32_t f, uint32_t b, uint32_t c, uint32_t ink)
{
	cff_tables();
	const int below = cff_lin[b], mixed = cff_lin[b - (b * ink >> 8) + (f * ink >> 8)];
	const int v = (mixed - below) * (int) c;
	return cff_out[below + (v >= 0 ? v >> 8 : -((-v + 255) >> 8))];
}

// Into a surface with an alpha (a transparent BitmapData, a LAYER, a filter, a cached
// bitmap) there is nothing opaque to mix with. The coverage then takes one of seven
// curves, by the brightness .3 r + .6 g + .1 b of the premultiplied ink: they change at
// .1, .3, .5, .6, .7 and .8. Exact for the 112 inks of textline_cff_steps (FP32).
static void cff_curve(uint32_t rgb, uint32_t ink, uint8_t out[256])
{
	static const double gamma[7] = { 1.8, 1.6, 1.1, 1.1, 1.22, 1.36, 1.525 };
	static const uint32_t bound[6] = { 1, 3, 5, 6, 7, 8 };   // tenths
	const uint32_t lum = (3 * (rgb >> 16 & 0xFF) + 6 * (rgb >> 8 & 0xFF) + (rgb & 0xFF)) * ink;
	int k = 0;
	while (k < 6 && lum >= bound[k] * 255 * 256) k++;
	for (int c = 0; c < 256; c++)
		out[c] = (uint8_t) (255 * (k < 3 ? 1 - pow(1 - c / 255.0, 1 / gamma[k]) : pow(c / 255.0, 1 / gamma[k])) + 0.5);
}

typedef struct { int x, y, w, h; uint8_t* a; } CffCover;   // a: w * h, malloc'ed, NULL = no ink

// 1 = done (c->a may be NULL: no ink), 0 = too large or out of memory. dx, dy: the pen's
// part of a pixel. turn: applied to the hinted outline, NULL = none. c->a is the plain
// coverage; c->x, c->y are relative to the pen's whole pixel.
static int cff_cover(const Avm2CffFace* f, uint32_t g, double sx, double sy, int hint,
                     const double* turn, double dx, double dy, CffCover* c)
{
	memset(c, 0, sizeof(*c));
	const uint32_t n = f->path_start[g + 1] - f->path_start[g];
	if (n == 0) return 1;
	double (*row)[3] = (double (*)[3]) malloc((size_t) n * sizeof(*row));
	if (row == NULL) return 0;
	cff_hint_path(f, g, sx, sy, hint, row);
	for (uint32_t i = 0; i < n; i++)
	{
		const double x = row[i][1], y = row[i][2];
		row[i][1] = (turn != NULL ? turn[0] * x + turn[2] * y : x) + dx;
		row[i][2] = (turn != NULL ? turn[1] * x + turn[3] * y : y) + dy;
	}
	CffPoly p;
	memset(&p, 0, sizeof(p));
	int ok = 1;
	uint32_t open = 0;
	double cur[2] = { 0, 0 };
	float* acc = NULL;
	p.start = (uint32_t*) malloc(((size_t) n + 1) * sizeof(uint32_t));
	if (p.start == NULL) ok = 0;
	for (uint32_t i = 0; i < n && ok; i++)
	{
		double q[2] = { row[i][1], row[i][2] };
		if (row[i][0] == 5) { p.start[p.contours++] = p.n; open = 1; ok = cff_poly_add(&p, q[0], q[1]); }
		else if (row[i][0] == 6 && i + 2 < n)
		{
			const double c1[2] = { row[i + 1][1], row[i + 1][2] }, e[2] = { row[i + 2][1], row[i + 2][2] };
			ok = open && cff_cubic(&p, cur, q, c1, e, 0);
			q[0] = e[0]; q[1] = e[1];
			i += 2;
		}
		else ok = open && cff_poly_add(&p, q[0], q[1]);
		cur[0] = q[0]; cur[1] = q[1];
	}
	free(row);
	if (ok && p.n > 0)
	{
		p.start[p.contours] = p.n;
		double x0 = 1e30, y0 = 1e30, x1 = -1e30, y1 = -1e30;
		for (uint32_t i = 0; i < p.n; i++)
		{
			x0 = fmin(x0, p.pt[i][0]); x1 = fmax(x1, p.pt[i][0]);
			y0 = fmin(y0, p.pt[i][1]); y1 = fmax(y1, p.pt[i][1]);
		}
		if (!(x1 - x0 < 4096 && y1 - y0 < 4096 && fabs(x0) < 1e6 && fabs(y0) < 1e6)) ok = 0;
		else
		{
			c->x = (int) floor(x0); c->y = (int) floor(y0);
			c->w = (int) floor(x1) + 1 - c->x; c->h = (int) ceil(y1) - c->y;
			if (c->h > 0)
			{
				acc = (float*) calloc((size_t) (c->w + 2) * (size_t) c->h, sizeof(float));
				c->a = (uint8_t*) malloc((size_t) c->w * (size_t) c->h);
				ok = acc != NULL && c->a != NULL;
			}
		}
	}
	if (ok && acc != NULL)
	{
		// Signed area to the right of every edge, summed along the row.
		for (uint32_t k = 0; k < p.contours; k++)
			for (uint32_t i = p.start[k]; i < p.start[k + 1]; i++)
			{
				const double* s = p.pt[i];
				const double* e = p.pt[i + 1 < p.start[k + 1] ? i + 1 : p.start[k]];
				double sign = 1;
				if (s[1] == e[1]) continue;
				if (s[1] > e[1]) { const double* t = s; s = e; e = t; sign = -1; }
				const double ax = s[0] - c->x, ay = s[1] - c->y, slope = (e[0] - s[0]) / (e[1] - s[1]), by = e[1] - c->y;
				for (int r = (int) floor(ay); r < c->h && r < by; r++)
				{
					const double t = fmax(ay, r), u = fmin(by, r + 1.0);
					if (u <= t) continue;
					double l = ax + (t - ay) * slope, h = ax + (u - ay) * slope;
					if (l > h) { const double z = l; l = h; h = z; }
					float* d = acc + (size_t) r * (size_t) (c->w + 2);
					const double dy = (u - t) * sign;
					int cl = (int) floor(l), ch = (int) floor(h);
					if (cl < 0) cl = 0;
					if (ch > c->w - 1) ch = c->w - 1;
					for (int x = cl; x <= ch; x++)
					{
						const double lo = fmax(l, x), hi = fmin(h, x + 1.0);
						const double part = h > l ? dy * (hi - lo) / (h - l) : dy;
						const double in = part * (x + 1 - (h > l ? (lo + hi) / 2 : l));
						d[x] += (float) in;
						d[x + 1] += (float) (part - in);
					}
				}
			}
		for (int r = 0; r < c->h; r++)
		{
			double sum = 0;
			for (int x = 0; x < c->w; x++)
			{
				sum += acc[(size_t) r * (size_t) (c->w + 2) + (size_t) x];
				const double v = fmin(fabs(sum), 1.0);
				c->a[(size_t) r * (size_t) c->w + (size_t) x] = (uint8_t) (255 * v + 0.5);
			}
		}
	}
	free(acc);
	free(p.pt);
	free(p.start);
	if (!ok) { free(c->a); c->a = NULL; }
	return ok;
}
