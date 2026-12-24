#ifndef STROKE_OUTLINE_H
#define STROKE_OUTLINE_H

// Outline of a thick drawing-API stroke, for hit tests and paint, shared by AVM1
// (action.c) and AVM2 (avm2_display.c).
//
// Flash tests and paints a stroke as its outline, filled nonzero: the two offset
// curves of the path, joined as the line style says on the outer side of a
// corner and by a plain straight edge on the inner side. Once the half width
// passes the size of what the path goes round, the inner curve turns inside out
// and leaves a HOLE at the centre: a 255 px line round a 40 px square is not hit
// there. The triangle soup the runtimes build (line_verts) is a union and cannot
// show that.
//
// A curve is offset as a quadratic too (stroke_pts_quad).
//
// The rule gives all 100 lines of the FP32 capture (circle, square, triangle,
// open square and line, widths 4..255, both caps; regression/
// avm2_thick_stroke_hit) and all 8 of the AVM1 one (regression/
// avm1_thick_stroke), with the sample taken STROKE_PICK_DX/DY twips from the
// point. That offset is FITTED: exact ties and holes under a pixel wide need
// it, and (-6,7), (-6,8), (-5,8), (-4,8) all give 100 of 100. Even-odd winding
// misses 61 lines, an inner join through the corner itself at least 7.
//
// Built only when some contour is no wider than the line, so ordinary strokes
// keep the soup test and cost nothing.

#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "tesselator.h"
#include <stroke_snap.h>
#include <curve_flatten.h>

#define STROKE_PICK_DX (-5.0)
#define STROKE_PICK_DY (8.0)
#define STROKE_OUTLINE_PI 3.14159265358979323846

// A quadratic of the path: it goes from vertex a to vertex b of the flattened
// polyline, a < b, with its control point in pixels.
typedef struct StrokeQuad { uint32_t a, b; float cx, cy; } StrokeQuad;
typedef struct { StrokeQuad* v; uint32_t n, cap; } StrokeQuads;

static void stroke_quads_add(StrokeQuads* q, uint32_t a, uint32_t b, float cx, float cy)
{
	if (q->n == q->cap)
	{
		uint32_t nc = q->cap ? q->cap * 2 : 16;
		StrokeQuad* nv = realloc(q->v, (size_t) nc * sizeof(StrokeQuad));
		if (nv == NULL) return;   // that curve stays a polyline
		q->v = nv;
		q->cap = nc;
	}
	q->v[q->n++] = (StrokeQuad) { a, b, cx, cy };
}

typedef struct
{
	float   half_w;           // twips
	uint8_t joints;           // 0 round, 1 miter, 2 bevel
	uint8_t caps;             // 0 round, 1 none, 2 square
	float   miter;
} StrokeOutlineStyle;

static inline void stroke_outline_free(StrokeOutline* ol)
{
	free(ol->pts);
	free(ol->ends);
	memset(ol, 0, sizeof(*ol));
}

// Lyon's segment count for an arc at its 0.1 px tolerance (2 twips). Finer at
// HIGH, like the curves: under a scaled clip lyon's few chords show as a polygonal
// cap or join. 0.3 is a compromise fitted on FP32 captures: 0.1 is closer still
// under scale, but moves the unscaled rows (acid-shapes, *_drawapi_stroke_snap)
// away from Flash.
#if defined(MSAA_SAMPLES) && MSAA_SAMPLES == 1
#define STROKE_ARC_TOL_TW 2.0f
#else
#define STROKE_ARC_TOL_TW (2.0f * 0.3f)
#endif
static uint32_t stroke_arc_segments(float radius_tw, float sweep_abs)
{
	if (!(radius_tw > 0.0f) || !(sweep_abs > 0.0f)) return 1;
	float tol = STROKE_ARC_TOL_TW;
	if (tol > radius_tw) tol = radius_tw;
	float c = (radius_tw - tol) / radius_tw;
	if (c < -1.0f) c = -1.0f; else if (c > 1.0f) c = 1.0f;
	float step = 2.0f * acosf(c);
	if (!(step > 1e-6f)) return 1;
	float n_req = ceilf(sweep_abs / step);
	if (!(n_req >= 1.0f)) n_req = 1.0f;
	int subdiv = (int) lroundf(log2f(n_req));
	if (subdiv < 0) subdiv = 0;
	if (subdiv > 6) subdiv = 6;
	return 1u << subdiv;
}

// v: the points; c: the path vertex each one was offset from, as (x, y, its
// STROKE_SNAP_* flags). Path vertices are such triples too.
typedef struct { float *v, *c; uint32_t n, cap; int oom; } StrokePts;

static void stroke_pts_add(StrokePts* o, const double* cen, double x, double y)
{
	if (o->oom) return;
	if (o->n == o->cap)
	{
		uint32_t nc = o->cap ? o->cap * 2 : 64;
		float* nv = realloc(o->v, (size_t) nc * 2 * sizeof(float));
		if (nv != NULL) o->v = nv;
		float* ncen = realloc(o->c, (size_t) nc * 3 * sizeof(float));
		if (ncen != NULL) o->c = ncen;
		if (nv == NULL || ncen == NULL) { o->oom = 1; return; }
		o->cap = nc;
	}
	o->v[o->n * 2] = (float) x;
	o->v[o->n * 2 + 1] = (float) y;
	for (int k = 0; k < 3; k++) o->c[o->n * 3 + k] = (float) cen[k];
	o->n++;
}

// The inner points of an arc round `cen` from direction a0 through `sweep`.
static void stroke_pts_arc(StrokePts* o, const double* cen, double a0, double sweep,
                        double h)
{
	uint32_t n = stroke_arc_segments((float) h, (float) fabs(sweep));
	for (uint32_t i = 1; i < n; i++)
	{
		double a = a0 + sweep * (double) i / (double) n;
		stroke_pts_add(o, cen, cen[0] + h * cos(a), cen[1] + h * sin(a));
	}
}

// A path vertex: its place in twips, its STROKE_SNAP_* flags, and, when a
// quadratic ends here, that curve's control point.
typedef struct { double p[3], c[2]; int quad; } StrokeVert;

static double stroke_unit(double* dx, double* dy)
{
	double l = sqrt(*dx * *dx + *dy * *dy);
	if (l > 0.0) { *dx /= l; *dy /= l; }
	return l;
}

// The direction in which the edge a -> b leaves a, and the one it reaches b in.
static void stroke_edge_dirs(const StrokeVert* a, const StrokeVert* b, double d0[2],
                             double d1[2])
{
	for (int k = 0; k < 2; k++) d0[k] = d1[k] = b->p[k] - a->p[k];
	if (b->quad)
	{
		double c0[2] = { b->c[0] - a->p[0], b->c[1] - a->p[1] };
		double c1[2] = { b->p[0] - b->c[0], b->p[1] - b->c[1] };
		if (c0[0] != 0.0 || c0[1] != 0.0) { d0[0] = c0[0]; d0[1] = c0[1]; }
		if (c1[0] != 0.0 || c1[1] != 0.0) { d1[0] = c1[0]; d1[1] = c1[1]; }
	}
	stroke_unit(&d0[0], &d0[1]);
	stroke_unit(&d1[0], &d1[1]);
}

// Flash's quick length.
static double stroke_fast_len(double x, double y)
{
	x = fabs(x); y = fabs(y);
	return x > y ? x + y * 0.5 : y + x * 0.5;
}

// The points between the ends e0 and e1 of the offset of the quadratic a -> b.
// Flash scales the arm of the control point at one end by the ratio of the
// chords' lengths. A length has no sign, so an offset that has turned inside out
// bows the wrong way; that gives the hole of a thick circle its corners (FP32
// capture, regression/avm2_thick_curve_paint). The end is the one with the
// longer arm by the quick length, else b.
static void stroke_pts_quad(StrokePts* o, const StrokeVert* a, const StrokeVert* b,
                            const double e0[2], const double e1[2])
{
	double chord = hypot(b->p[0] - a->p[0], b->p[1] - a->p[1]);
	double k = hypot(e1[0] - e0[0], e1[1] - e0[1]) / chord;
	double ax = b->c[0] - a->p[0], ay = b->c[1] - a->p[1];
	double bx = b->c[0] - b->p[0], by = b->c[1] - b->p[1];
	double cx = e1[0] + bx * k, cy = e1[1] + by * k;
	if (stroke_fast_len(ax, ay) > stroke_fast_len(bx, by))
	{
		cx = e0[0] + ax * k;
		cy = e0[1] + ay * k;
	}
	CurveFlatten f = curve_flatten_init((float) e0[0], (float) e0[1], (float) cx,
	                                    (float) cy, (float) e1[0], (float) e1[1], 0.4f);
	for (int i = 1; i < f.count; i++)
	{
		double t = curve_flatten_t(&f, i), u = 1.0 - t;
		double cen[3] = { u * u * a->p[0] + 2 * u * t * b->c[0] + t * t * b->p[0],
		                  u * u * a->p[1] + 2 * u * t * b->c[1] + t * t * b->p[1], 0.0 };
		stroke_pts_add(o, cen, u * u * e0[0] + 2 * u * t * cx + t * t * e1[0],
		               u * u * e0[1] + 2 * u * t * cy + t * t * e1[1]);
	}
}

// One side of a path, `dir` = +1 or -1, walked forwards. `v` holds n vertices
// with no two neighbours equal; closed: the last joins the first.
static void stroke_pts_side(StrokePts* o, const StrokeVert* v, uint32_t n, int closed,
                            double h, int dir, uint8_t joints, double miter)
{
	uint32_t segs = closed ? n : n - 1;
	for (uint32_t i = 0; i < segs; i++)
	{
		const StrokeVert *a = &v[i], *b = &v[(i + 1) % n];
		double d0[2], d1[2], f0[2], f1[2];
		stroke_edge_dirs(a, b, d0, d1);
		const double nx = -d1[1] * dir, ny = d1[0] * dir;
		const double e0[2] = { a->p[0] - d0[1] * dir * h, a->p[1] + d0[0] * dir * h };
		const double e1[2] = { b->p[0] + nx * h, b->p[1] + ny * h };
		stroke_pts_add(o, a->p, e0[0], e0[1]);
		if (b->quad) stroke_pts_quad(o, a, b, e0, e1);
		stroke_pts_add(o, b->p, e1[0], e1[1]);
		if (!closed && i + 1 == segs) break;
		stroke_edge_dirs(b, &v[(i + 2) % n], f0, f1);
		double cross = d1[0] * f0[1] - d1[1] * f0[0], dot = d1[0] * f0[0] + d1[1] * f0[1];
		// The inner side, or straight on: the next point follows directly.
		if (cross * dir >= 0.0 && !(cross == 0.0 && dot < 0.0 && dir < 0)) continue;
		if (joints == 0)
			stroke_pts_arc(o, b->p, atan2(ny, nx), atan2(cross, dot), h);
		else if (joints == 1 && 2.0 <= miter * miter * (1.0 + dot))
		{
			double mx = nx - f0[1] * dir, my = ny + f0[0] * dir, k = h / (1.0 + dot);
			stroke_pts_add(o, b->p, b->p[0] + mx * k, b->p[1] + my * k);
		}
	}
}

// Adds the vertex that ends an edge from the last one. A quadratic that turns by
// more than a right angle is cut in halves first (FP32 captures: one of 92
// degrees is, regression/avm2_cubic_split; one of 90 is not, avm2_curve_split).
static uint32_t stroke_add_vert(StrokeVert* v, uint32_t n, double x, double y,
                                const double* c, int depth)
{
	if (c != NULL && depth > 0)
	{
		const double* p = v[n - 1].p;
		const double ax = c[0] - p[0], ay = c[1] - p[1], bx = x - c[0], by = y - c[1];
		if (ax * bx + ay * by < -1e-3 * (fabs(ax) + fabs(ay)) * (fabs(bx) + fabs(by)))
		{
			const double c0[2] = { (p[0] + c[0]) / 2, (p[1] + c[1]) / 2 };
			const double c1[2] = { (c[0] + x) / 2, (c[1] + y) / 2 };
			n = stroke_add_vert(v, n, (c0[0] + c1[0]) / 2, (c0[1] + c1[1]) / 2, c0, depth - 1);
			return stroke_add_vert(v, n, x, y, c1, depth - 1);
		}
	}
	StrokeVert* w = &v[n];
	memset(w, 0, sizeof(*w));
	w->p[0] = x;
	w->p[1] = y;
	if (c != NULL && hypot(x - v[n - 1].p[0], y - v[n - 1].p[1]) > 0.01)
	{
		w->quad = 1;
		w->c[0] = c[0];
		w->c[1] = c[1];
	}
	return n + 1;
}
#define STROKE_QUAD_DEPTH 3

// The cap at `end` of a path that reaches it in direction (dx, dy).
static void stroke_pts_cap(StrokePts* o, const double* end, double dx, double dy, double h,
                           uint8_t caps)
{
	if (caps == 0) stroke_pts_arc(o, end, atan2(dx, -dy), -STROKE_OUTLINE_PI, h);
	else if (caps == 2)
	{
		stroke_pts_add(o, end, end[0] + (dx - dy) * h, end[1] + (dy + dx) * h);
		stroke_pts_add(o, end, end[0] + (dx + dy) * h, end[1] + (dy - dx) * h);
	}
}

// Appends the points of `o` from `from` on in reverse order.
static void stroke_pts_reverse(StrokePts* o, uint32_t from)
{
	for (uint32_t i = from, j = o->n; i + 1 < j; i++)
	{
		j--;
		for (int k = 0; k < 2; k++)
		{
			float t = o->v[i * 2 + k];
			o->v[i * 2 + k] = o->v[j * 2 + k];
			o->v[j * 2 + k] = t;
		}
		for (int k = 0; k < 3; k++)
		{
			float t = o->c[i * 3 + k];
			o->c[i * 3 + k] = o->c[j * 3 + k];
			o->c[j * 3 + k] = t;
		}
	}
}

// Nonzero fill of `count` contours: `xy` holds their points, stride floats
// apart, and ends[] where each one stops. Returns malloc'd triangles.
static float* stroke_fill_contours(const float* xy, uint32_t stride, const uint32_t* ends,
                                uint32_t count, uint32_t* out_n)
{
	*out_n = 0;
	TESStesselator* tess = tessNewTess(NULL);
	if (tess == NULL) return NULL;
	float* out = NULL;
	for (uint32_t c = 0, s = 0; c < count; s = ends[c++])
		if (ends[c] >= s + 3)
			tessAddContour(tess, 2, xy + (size_t) s * stride,
			               (int) (stride * sizeof(float)), (int) (ends[c] - s));
	if (tessTesselate(tess, TESS_WINDING_NONZERO, TESS_POLYGONS, 3, 2, NULL)
	    && tessGetElementCount(tess) > 0)
	{
		const TESSreal* v = tessGetVertices(tess);
		const TESSindex* el = tessGetElements(tess);
		uint32_t n = (uint32_t) tessGetElementCount(tess) * 3;
		out = malloc((size_t) n * 2 * sizeof(float));
		for (uint32_t i = 0; out != NULL && i < n; i++)
		{
			out[i * 2] = (float) v[el[i] * 2];
			out[i * 2 + 1] = (float) v[el[i] * 2 + 1];
		}
		if (out != NULL) *out_n = n;
	}
	tessDeleteTess(tess);
	return out;
}

static double stroke_tris_area(const float* v, uint32_t n)
{
	double a = 0.0;
	for (uint32_t t = 0; t + 3 <= n; t += 3, v += 6)
		a += fabs((double) (v[2] - v[0]) * (v[5] - v[1])
		          - (double) (v[4] - v[0]) * (v[3] - v[1])) * 0.5;
	return a;
}

// Do the triangles v[0 .. n) cover a hole of the outline that is over a square pixel?
// Comparing areas alone misses one where the triangles fall short elsewhere (the
// loop of regression/avm2_cubic_split).
static int stroke_hole_covered(const StrokeOutline* ol, const float* v, uint32_t n)
{
	TESStesselator* tess = tessNewTess(NULL);
	if (tess == NULL) return 0;
	int found = 0;
	for (uint32_t c = 0, s = 0; c < ol->count; s = ol->ends[c++])
		if (ol->ends[c] >= s + 3)
			tessAddContour(tess, 2, ol->pts + (size_t) s * 2, (int) (2 * sizeof(float)),
			               (int) (ol->ends[c] - s));
	if (tessTesselate(tess, TESS_WINDING_NONZERO, TESS_BOUNDARY_CONTOURS, 0, 2, NULL))
	{
		const TESSreal* p = tessGetVertices(tess);
		const TESSindex* el = tessGetElements(tess);
		const int count = tessGetElementCount(tess);
		// A hole runs the other way round than the largest contour.
		double big = 0.0;
		for (int pass = 0; pass < 2 && !found; pass++)
			for (int i = 0; i < count && !found; i++)
			{
				const TESSreal* q = p + (size_t) el[i * 2] * 2;
				const uint32_t m = (uint32_t) el[i * 2 + 1];
				double a = 0.0;
				for (uint32_t j = 0, k = m - 1; j < m; k = j++)
					a += 0.5 * ((double) (q[k * 2] - q[0]) * (q[j * 2 + 1] - q[1])
					            - (double) (q[j * 2] - q[0]) * (q[k * 2 + 1] - q[1]));
				if (pass == 0) { if (fabs(a) > fabs(big)) big = a; continue; }
				if (a * big >= 0.0 || fabs(a) <= 400.0) continue;
				// The middle of the hole's largest triangle.
				uint32_t hn = 0;
				float* h = stroke_fill_contours((const float*) q, 2, &m, 1, &hn);
				double best = 0.0, x = 0.0, y = 0.0;
				for (uint32_t j = 0; h != NULL && j + 3 <= hn; j += 3)
				{
					const float* t = h + (size_t) j * 2;
					const double b = stroke_tris_area(t, 3);
					if (b > best) { best = b; x = (t[0] + t[2] + t[4]) / 3.0; y = (t[1] + t[3] + t[5]) / 3.0; }
				}
				free(h);
				for (uint32_t j = 0; best > 0.0 && j + 3 <= n && !found; j += 3)
				{
					const float* t = v + (size_t) j * 2;
					int neg = 0, pos = 0;
					for (int e = 0; e < 3; e++)
					{
						const float *u = t + e * 2, *w = t + (e + 1) % 3 * 2;
						const double z = (w[0] - u[0]) * (y - u[1]) - (w[1] - u[1]) * (x - u[0]);
						if (z < 0.0) neg = 1; else if (z > 0.0) pos = 1;
					}
					found = neg != pos;
				}
			}
	}
	tessDeleteTess(tess);
	return found;
}

// StrokeSnapSrc.post for a stroke with a painted hole: the last `n` triples of
// the restaged soup are the outline's points; fill those instead.
static void stroke_outline_post(const StrokeOutline* ol, float** verts_io, unsigned* count_io)
{
	if (ol == NULL || *verts_io == NULL || *count_io < ol->n * 3) return;
	uint32_t n = 0;
	float* out = stroke_fill_contours(*verts_io + (size_t) (*count_io - ol->n * 3) * 2, 6,
	                               ol->ends, ol->count, &n);
	if (out == NULL) return;
	free(*verts_io);
	*verts_io = out;
	*count_io = n;
}

// A stroke as the runtimes hold it: its triangles, and the soup with each
// vertex's centre and snap flags (stroke_snap.h; NULL when there is none).
typedef struct
{
	float**   verts;
	uint32_t* vert_count;
	float   **soup, **soup_cen;
	uint8_t** soup_sf;
	uint32_t* soup_n;
	void (*unite)(float** verts, unsigned* count);   // nonzero union of triangles
} StrokeOutlineTarget;

// Flash paints the outline it hit-tests, hole included (FP32 captures,
// regression/avm2_thick_stroke_paint, avm1_thick_stroke). When the outline
// leaves out part of what the soup covers, paint it: the triangles become its
// fill, and each of its points joins the soup as a one-centre triple, so that
// the device-space stroke rule moves it as it moves the join and cap points
// (stroke_outline_post). A stroke without a hole keeps the soup, and its pixels.
// `cen`: StrokePts.c.
static void stroke_outline_paint(StrokeOutline* ol, const float* cen,
                                 const StrokeOutlineTarget* t)
{
	uint32_t n = 0;
	float* fill = stroke_fill_contours(ol->pts, 2, ol->ends, ol->count, &n);
	if (fill == NULL) return;
	unsigned un = *t->vert_count;
	float* whole = malloc((size_t) un * 2 * sizeof(float));
	if (whole != NULL) memcpy(whole, *t->verts, (size_t) un * 2 * sizeof(float));
	t->unite(&whole, &un);
	// Over a tenth of a square pixel (400 square twips), and past f32 noise.
	double full = whole != NULL ? stroke_tris_area(whole, un) : 0.0;
	free(whole);
	if (!(full - stroke_tris_area(fill, n) > 40.0 + full * 1e-5)
	    && !stroke_hole_covered(ol, *t->verts, *t->vert_count)) { free(fill); return; }
	free(*t->verts);
	*t->verts = fill;
	*t->vert_count = n;
	if (*t->soup == NULL) return;
	const uint32_t n0 = *t->soup_n, n1 = n0 + ol->n * 3;
	float* xy = realloc(*t->soup, (size_t) n1 * 2 * sizeof(float));
	if (xy != NULL) *t->soup = xy;
	float* sc = realloc(*t->soup_cen, (size_t) n1 * 2 * sizeof(float));
	if (sc != NULL) *t->soup_cen = sc;
	uint8_t* sf = realloc(*t->soup_sf, n1);
	if (sf != NULL) *t->soup_sf = sf;
	if (xy == NULL || sc == NULL || sf == NULL) { *t->soup_n = 0; return; }
	for (uint32_t i = 0; i < ol->n; i++)
	{
		const float* c = &cen[i * 3];
		for (uint32_t k = n0 + i * 3; k < n0 + i * 3 + 3; k++)
		{
			xy[k * 2] = ol->pts[i * 2];
			xy[k * 2 + 1] = ol->pts[i * 2 + 1];
			sc[k * 2] = c[0]; sc[k * 2 + 1] = c[1];
			sf[k] = (uint8_t) c[2];
		}
	}
	*t->soup_n = n1;
	ol->hole = 1;
}

// Build the outline of the contours in `poly` (pixels). `filled` closes an open
// contour, except the first with keep_first and the last with keep_last. With
// `t`, paint it as well. `quads`: the curves `poly` was flattened from, in order
// (NULL: none). Returns 0, `ol` empty, when no contour is thick enough.
static int stroke_outline_build(StrokeOutline* ol, const float* poly,
                                uint32_t poly_count, const uint32_t* cstarts,
                                uint32_t ccount, int filled, int keep_first,
                                int keep_last, const StrokeQuads* quads,
                                const StrokeOutlineStyle* st,
                                const StrokeOutlineTarget* t)
{
	const float half_w = st->half_w;
	memset(ol, 0, sizeof(*ol));
	if (poly == NULL) return 0;
	int wide = 0;
	for (uint32_t ci = 0; ci < ccount && !wide; ci++)
	{
		uint32_t cs = cstarts[ci], ce = ci + 1 < ccount ? cstarts[ci + 1] : poly_count;
		if (ce < cs + 3) continue;
		float x0 = poly[cs * 2], x1 = x0, y0 = poly[cs * 2 + 1], y1 = y0;
		for (uint32_t i = cs + 1; i < ce; i++)
		{
			float x = poly[i * 2], y = poly[i * 2 + 1];
			if (x < x0) x0 = x; else if (x > x1) x1 = x;
			if (y < y0) y0 = y; else if (y > y1) y1 = y;
		}
		float side = 20.0f * (x1 - x0 < y1 - y0 ? x1 - x0 : y1 - y0);
		wide = side > 0.0f && 2.0f * half_w >= side;
	}
	if (!wide) return 0;
	const double h = half_w, miter = st->miter > 0.0f ? st->miter : 3.0;
	StrokePts o = { 0 };
	const uint32_t nq = quads != NULL ? quads->n : 0;
	uint32_t qi = 0;
	StrokeVert* v = malloc(((size_t) poly_count + ((size_t) nq << STROKE_QUAD_DEPTH))
	                       * sizeof(StrokeVert));
	uint32_t* ends = malloc((size_t) ccount * 2 * sizeof(uint32_t));
	uint32_t ne = 0;
	for (uint32_t ci = 0; v != NULL && ends != NULL && ci < ccount; ci++)
	{
		uint32_t cs = cstarts[ci], ce = ci + 1 < ccount ? cstarts[ci + 1] : poly_count;
		uint32_t n = 0;
		for (uint32_t i = cs; i < ce; i++)
		{
			double c[2], *cp = NULL;
			while (qi < nq && quads->v[qi].a + 1 < i) qi++;
			if (n > 0 && qi < nq && quads->v[qi].a + 1 == i && quads->v[qi].b < ce)
			{
				const StrokeQuad* q = &quads->v[qi];
				const float *p = &poly[q->a * 2], *e = &poly[q->b * 2];
				if (hypot(e[0] - p[0], e[1] - p[1]) > 0.001)
				{
					c[0] = q->cx * 20.0;
					c[1] = q->cy * 20.0;
					cp = c;
					i = q->b;
				}
			}
			double x = poly[i * 2] * 20.0, y = poly[i * 2 + 1] * 20.0;
			if (n > 0 && fabs(v[n - 1].p[0] - x) < 0.01 && fabs(v[n - 1].p[1] - y) < 0.01)
				continue;
			n = stroke_add_vert(v, n, x, y, cp, STROKE_QUAD_DEPTH);
		}
		// Closed by the path itself, or by the open fill (the soup builders).
		int closed = 0;
		if (n >= 3 && fabs(v[n - 1].p[0] - v[0].p[0]) < 0.2
		    && fabs(v[n - 1].p[1] - v[0].p[1]) < 0.2)
		{
			closed = 1;
			n--;
			v[0].quad = v[n].quad;
			v[0].c[0] = v[n].c[0];
			v[0].c[1] = v[n].c[1];
		}
		else if (n >= 3 && filled && !(keep_first && ci == 0)
		         && !(keep_last && ce == poly_count))
			closed = 1;
		if (n < 2) continue;
		// The device-space snap flags, as the soup builders give them.
		for (uint32_t i = 0; i + (closed ? 0 : 1) < n; i++)
		{
			StrokeVert *a = &v[i], *b = &v[(i + 1) % n];
			int f = b->quad ? 0 : a->p[0] == b->p[0] ? STROKE_SNAP_VERT
			        : a->p[1] == b->p[1] ? STROKE_SNAP_HORZ : 0;
			a->p[2] = (int) a->p[2] | f;
			b->p[2] = (int) b->p[2] | f;
		}
		v[0].p[2] = (int) v[0].p[2] | (closed ? STROKE_SNAP_CLOSE : STROKE_SNAP_END);
		if (!closed) v[n - 1].p[2] = (int) v[n - 1].p[2] | STROKE_SNAP_END;
		double d0[2], d1[2], skip[2];
		stroke_edge_dirs(&v[0], &v[1], d0, skip);
		stroke_edge_dirs(&v[n - 2], &v[n - 1], skip, d1);
		stroke_pts_side(&o, v, n, closed, h, 1, st->joints, miter);
		if (closed) ends[ne++] = o.n;
		else stroke_pts_cap(&o, v[n - 1].p, d1[0], d1[1], h, st->caps);
		uint32_t back = o.n;
		stroke_pts_side(&o, v, n, closed, h, -1, st->joints, miter);
		if (!o.oom) stroke_pts_reverse(&o, back);
		if (!closed) stroke_pts_cap(&o, v[0].p, -d0[0], -d0[1], h, st->caps);
		ends[ne++] = o.n;
	}
	free(v);
	if (o.oom || ne == 0) { free(o.v); free(o.c); free(ends); return 0; }
	ol->pts = o.v;
	ol->n = o.n;
	ol->ends = ends;
	ol->count = ne;
	if (t != NULL && *t->verts != NULL) stroke_outline_paint(ol, o.c, t);
	free(o.c);
	return 1;
}

// Is (x, y), a point in local twips moved by the pick offset, in the outline?
static int stroke_outline_contains(const StrokeOutline* ol, double x, double y)
{
	int w = 0;
	uint32_t s = 0;
	for (uint32_t c = 0; c < ol->count; s = ol->ends[c++])
	{
		uint32_t e = ol->ends[c];
		for (uint32_t i = s; i < e; i++)
		{
			const float* a = &ol->pts[i * 2];
			const float* b = &ol->pts[(i + 1 < e ? i + 1 : s) * 2];
			double cr = ((double) b[0] - a[0]) * (y - a[1])
			            - ((double) b[1] - a[1]) * (x - a[0]);
			if (a[1] <= y && y < b[1] && cr >= 0.0) w++;
			else if (b[1] <= y && y < a[1] && cr <= 0.0) w--;
		}
	}
	return w != 0;
}

#endif
