#pragma once

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// Drawing-API stroke snapping (s28 n-drawapi-stroke-snap).
//
// Flash Player 32 rasterises EVERY stroke, timeline or runtime, by one device-
// space rule (pinned with the Flash oracle, SWFRecompDocs/plans/
// SWFRecomp-CC-history:SWFRecompDocs/plans/n-stroke-snap-report.md §1):
//   u = round(4 * device width)              width in quarter pixels
//   pixelHinting: SNAP, W = max(1, u / 4)
//   else:         SNAP when u <= 4 (W = 1), u == 8 (W = 2), u == 12 (W = 3);
//                 otherwise AA at width 2*floor(u/2)/4 (min 1 px)
// Snapped, exactly axis-aligned segments cover whole pixels; positions are
// quantised to the quarter-pixel grid.
//
// Timeline strokes get it from render_webgpu.c hairline_restage, fed by the
// recompiler's centre tables. Drawing-API strokes (AVM1 action.c, AVM2
// avm2_display.c) are tessellated at run time, so their stroke builders record
// the same inputs themselves: a triangle "soup" of segment quads + join/cap
// fans whose every vertex is centre + offset, the centre being a polyline
// vertex, and per vertex the axis flags of that polyline vertex. The renderer
// (render_webgpu_stroke_snap) rebuilds the soup in device space.
//
// The two drawing APIs differ only in the declared width (measured):
//   AVM1 lineStyle(t): t truncated to whole pixels   (1.5 -> 1, 2.25 -> 2)
//   AVM2 lineStyle(t): t rounded to whole pixels     (1.2 -> 1, 1.5 -> 2)

// Per-vertex axis flags (same bits as the recompiler's stroke_snap_data).
#define STROKE_SNAP_VERT 1u   // centre ends an exactly vertical segment (x snaps)
#define STROKE_SNAP_HORZ 2u   // centre ends an exactly horizontal one (y snaps)
// s28 n-join-disc: where the centre sits on its contour (Flash caps a closed
// contour's seam instead of joining it; render_webgpu.c stroke_snap_place).
#define STROKE_SNAP_END   4u   // an open end of the polyline (cap)
#define STROKE_SNAP_CLOSE 8u   // the seam vertex of a closed contour
// s29 n-seam-caps: the builders emit a closed contour's seam as TWO CAPS (one
// per adjacent segment) instead of a join, as Flash draws it. Every vertex of
// a seam cap, and of a seam-side segment-quad end, carries SEAM plus the axis
// of the segment it belongs to (OWN_V / OWN_H; neither = a diagonal). The low
// bits keep the seam's corner flags (both segments' axes | CLOSE), so the
// runtime can place it either as that segment's cap (HIGH, W = 1..3:
// stroke_seam_flags) or as the old snapped corner (LOW, W >= 4, kill switch
// SWF_STROKE_SEAM_CAPS=0). For round caps + round joins the unsnapped geometry
// is identical.
#define STROKE_SNAP_OWN_V 16u
#define STROKE_SNAP_OWN_H 32u
#define STROKE_SNAP_SEAM  64u

// Line flags (same bits as the recompiler's stroke_run_flags).
#define STROKE_FLAG_PIXEL_HINTING 1u
#define STROKE_FLAG_NO_HSCALE     2u
#define STROKE_FLAG_NO_VSCALE     4u

// The outline of a thick stroke (stroke_outline.h): closed contours in local
// twips, one after another.
typedef struct
{
	float*    pts;
	uint32_t* ends;           // end index of each contour
	uint32_t  n, count;
	uint8_t   hole;           // painted from the outline (stroke_outline_paint)
} StrokeOutline;

typedef struct StrokeSnapSrc {
	const float* xy;            // soup, local twips, n vertices
	const float* cen;           // per-vertex centre, local twips
	const unsigned char* sf;    // per-vertex STROKE_SNAP_* flags
	unsigned n;
	double decl_twips;          // declared width in local twips (0 = hairline)
	double emitted_twips;       // full width the soup was built at, local twips
	unsigned flags;             // STROKE_FLAG_*
	unsigned long long gen;     // unique id of this soup (cache key); 0 = uncached
	// Optional post-pass on the restaged copy (the translucent-stroke union).
	// Receives a malloc'd array it may replace (free the old one).
	void (*post)(float** xy, unsigned* n);
} StrokeSnapSrc;

// s31 w3-low-residues, s32 w4-high-raster: the renderer scan-
// converts drawing-API fills and strokes from their RAW commands
// (render_webgpu.c lowq_scan, hqs_*), so each finalized path keeps them: rows of
// { 5, x, y } moveTo, { 2, x, y } lineTo, { 3, x, y } control + { 4, x, y }
// anchor, local twips (the path_data commands of a timeline shape).
// HIGH_SCAN: how HIGH scans (render_webgpu.c, hqs_*): 0 = not at all, 1 = as
// Flash does, 2 = the same for speed. Off in real-time builds: -DHIGH_SCAN=2
// (for the generated files too) turns it on there.
#ifndef HIGH_SCAN
#ifdef OFFSCREEN_RENDER
#define HIGH_SCAN 1
#else
#define HIGH_SCAN 0
#endif
#endif
// HIGH_SCENE: whether the objects of a scene share the sub-pixels of HIGH_SCAN
// (render_webgpu.c, scn_*), as in Flash. 0 = not built in, 1 = on, 2 = built in, and on
// only when SWF_HIGH_SCENE=1 at the start: CPU work on every painted pixel, so that is
// what real-time builds with the scan have. Nothing without HIGH_SCAN.
#ifndef HIGH_SCENE
#ifdef OFFSCREEN_RENDER
#define HIGH_SCENE 1
#elif HIGH_SCAN
#define HIGH_SCENE 2
#else
#define HIGH_SCENE 0
#endif
#endif
// EXACT_BLEND: whether translucent paint and layers are blended in Flash's integers:
// at LOW every translucent draw (render_webgpu.c, over_*), at every quality colour
// transforms, LAYER, SCREEN, blend modes inside a layer and cached clips. It copies
// what is below. Values as HIGH_SCENE's, the start setting is SWF_EXACT_BLEND.
#ifndef EXACT_BLEND
#ifdef OFFSCREEN_RENDER
#define EXACT_BLEND 1
#elif HIGH_SCAN
#define EXACT_BLEND 2
#else
#define EXACT_BLEND 0
#endif
#endif
#if (defined(MSAA_SAMPLES) && MSAA_SAMPLES == 1) || HIGH_SCAN
#define LOWQ_RAW_PATH 1
#endif
// Whether this run takes the scan at all: always at LOW, at HIGH what SWF_HIGH_SCAN says
// at the start (the page's "Edges" switch; unset = the build's HIGH_SCAN). A browser build
// holds both ways of drawing edges, so what HIGH_SCAN compiles in asks here first, and
// with 0 the run is that of a build without it.
static inline int edge_scan_on(void)
{
#if defined(MSAA_SAMPLES) && MSAA_SAMPLES == 1
	return 1;
#elif HIGH_SCAN
	static int on = -1;
	if (on < 0)
	{
		const char* e = getenv("SWF_HIGH_SCAN");
		on = e == NULL || e[0] == '\0' || atoi(e) != 0;
	}
	return on;
#else
	return 0;
#endif
}
// Whether this run blends exactly: see EXACT_BLEND. At 2 never without the scan ("Fast").
static inline int exact_blend_on(void)
{
#if EXACT_BLEND
	static int on = -1;
	if (on < 0)
	{
		const char* e = getenv("SWF_EXACT_BLEND");
		on = e != NULL && e[0] != '\0' ? atoi(e) != 0 : EXACT_BLEND == 1;
		if (EXACT_BLEND == 2 && !edge_scan_on()) on = 0;
	}
	return on;
#else
	return 0;
#endif
}
typedef struct LowqRawPath {
	float (*v)[3];
	unsigned n, cap;
	float sx, sy;               // start of the open contour
} LowqRawPath;

static inline void lowq_raw_add(LowqRawPath* p, float cmd, float x, float y)
{
#ifdef LOWQ_RAW_PATH
	if (!edge_scan_on()) return;
	if (p->n == p->cap)
	{
		const unsigned cap = p->cap ? p->cap * 2 : 16;
		float (*v)[3] = (float (*)[3]) realloc(p->v, cap * sizeof(*v));
		if (v == NULL) return;
		p->v = v;
		p->cap = cap;
	}
	if (cmd == 5.0f) { p->sx = x; p->sy = y; }
	p->v[p->n][0] = cmd; p->v[p->n][1] = x; p->v[p->n][2] = y;
	p->n++;
#else
	(void) p; (void) cmd; (void) x; (void) y;
#endif
}

// Closes the open contour with a line (none if it already ends at its start).
static inline void lowq_raw_close(LowqRawPath* p)
{
	if (p->n == 0) return;
	const float* e = p->v[p->n - 1];
	if (e[0] != 5.0f && (e[1] != p->sx || e[2] != p->sy)) lowq_raw_add(p, 2.0f, p->sx, p->sy);
}

static inline void lowq_raw_free(LowqRawPath* p)
{
	free(p->v);
	p->v = NULL;
	p->n = p->cap = 0;
}

static inline void lowq_raw_dup(LowqRawPath* p)
{
	float (*v)[3] = p->n ? (float (*)[3]) malloc(p->n * sizeof(*v)) : NULL;
	if (v != NULL) memcpy(v, p->v, p->n * sizeof(*v));
	else p->n = 0;
	p->v = v;
	p->cap = p->n;
}

// Soup generation ids (cache keys must never repeat). The counter is per
// translation unit, so each caller passes its own tag (AVM1 1, AVM2 2) into
// the top byte.
static inline unsigned long long stroke_snap_next_gen(unsigned tag)
{
	static unsigned long long g = 0;
	return (++g & 0x00FFFFFFFFFFFFFFull) | ((unsigned long long) tag << 56);
}

// AS3 LineScaleMode string -> STROKE_FLAG_NO_* bits ("none" = both,
// "vertical" = scale vertically only = no H scale, "horizontal" = no V
// scale). AVM1 lineStyle's noScale names mean the opposite and are swapped
// by the caller (action.c drawingParseLineFlags).
static inline unsigned stroke_scale_mode_flags(const char* s, int n)
{
	if (s == NULL) return 0;
	if (n == 4 && s[0] == 'n' && s[1] == 'o' && s[2] == 'n' && s[3] == 'e')
		return STROKE_FLAG_NO_HSCALE | STROKE_FLAG_NO_VSCALE;
	if (n == 8 && s[0] == 'v') return STROKE_FLAG_NO_HSCALE;
	if (n == 10 && s[0] == 'h') return STROKE_FLAG_NO_VSCALE;
	return 0;
}
