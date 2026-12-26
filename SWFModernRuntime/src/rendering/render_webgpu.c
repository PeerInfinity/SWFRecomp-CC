// WebGPU rendering backend for SWFModernRuntime.
// Implements the same API surface as flashbang.c using the standardized
// webgpu.h C API. Works for both native (Dawn/wgpu-native) and WASM (emdawnwebgpu).

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <limits.h>
#include <math.h>

#include <common.h>
#include <render_webgpu.h>
#include <rendering/root_version.h>
#include <rendering/text_clip.h>
#include <rendering/font_ramps.h>
#include <stroke_snap.h>
#include <flash_color_matrix.h>
#include <swf.h>
#include <heap.h>

// Renderer-mode flag. Set when the renderer must run without a window
// surface — no SDL, no JS canvas. The --mode=graphics native build uses
// offscreen rendering with the same swf.c frame loop the browser runs.
#ifdef OFFSCREEN_RENDER
// Offscreen mode: no SDL, no Emscripten — render to a buffer for capture.
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#elif !defined(__EMSCRIPTEN__)
#include <SDL3/SDL.h>
#include "sdl3webgpu.h"
#else
#include <emscripten.h>
#include <emscripten/html5.h>
#endif

// Helper: convert C string to WGPUStringView for descriptor labels.
#define WGPU_LABEL(s) ((WGPUStringView){.data = (s), .length = WGPU_STRLEN})

// Console/stderr diagnostic line (see the definition next to the bitmap pools:
// browser console via emscripten_log, native stderr under SWF_WARN_BITMAP_CAP).
static void bitmap_pool_log(const char* fmt, ...);
// Browser-only init/allocation trace: one line per GPU buffer and init step,
// so a device loss on a real GPU can be placed (Dawn's own message only names
// the allocation that failed AFTER the device was already gone).
#if defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)
#define RENDER_INIT_LOG(...) bitmap_pool_log(__VA_ARGS__)
#else
#define RENDER_INIT_LOG(...) do { } while (0)
#endif

// ---------------------------------------------------------------------------
// Antialiasing sample count. Flash's Stage.quality selects the AA level; Ruffle
// maps StageQuality::Low -> 1 sample, Medium -> 2, High/Best -> 4
// (ruffle/render/src/quality.rs). The test harness passes -DMSAA_SAMPLES=N per
// test from [player_options].with_renderer.quality so low-quality goldens (which
// Ruffle renders with NO antialiasing at all) are graded against a matching
// render. Unset — browser, every game/demo build, and every quality != "low"
// test — keeps the historical 4x, so those paths are bit-identical.
//
// At MSAA_SAMPLES == 1 the multisample colour targets have no resolve step: the
// passes render straight into the single-sample destination (see the guarded
// attachment pairs in begin_pass / resume_pass / begin_offscreen_pass).
// Must live outside the OFFSCREEN_RENDER / __EMSCRIPTEN__ include block above.
// ---------------------------------------------------------------------------
#ifndef MSAA_SAMPLES
#define MSAA_SAMPLES 4
#endif

// ---------------------------------------------------------------------------
// Browser-WASM render perf counters (per close_pass): writeBuffer call/byte
// count + draw-call count + queue-submit time, published to JS via
// swf_render_stats(...) on window.__swfRender for the Ruffle-vs-SWFRecomp
// comparison harness (tools/divergence/perf/). These are the cross-backend-real
// levers (unlike wall-clock frame time, which on SwiftShader is GPU-emulation
// bound). Gated to __EMSCRIPTEN__ && !OFFSCREEN_RENDER so native / offscreen
// (the CI suites) compile byte-identically — not CI-observable.
// ---------------------------------------------------------------------------
#if defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)
static unsigned long g_perf_wb_calls = 0;
static unsigned long g_perf_wb_bytes = 0;
static unsigned long g_perf_draw_calls = 0;
static unsigned long g_perf_wt_calls = 0;
static unsigned long g_perf_wt_bytes = 0;
// Count + forward to the real API. The parenthesised callee name is NOT a
// macro invocation (not followed by '('), so this does not recurse.
#define wgpuQueueWriteBuffer(q, b, o, d, s) \
	do { g_perf_wb_calls++; g_perf_wb_bytes += (unsigned long)(s); FRAME_DIGEST_U64(o); FRAME_DIGEST_BYTES(d, s); \
	     (wgpuQueueWriteBuffer)(q, b, o, d, s); } while (0)
#define wgpuQueueWriteTexture(q, d, data, sz, l, e) \
	do { g_perf_wt_calls++; g_perf_wt_bytes += (unsigned long)(sz); FRAME_DIGEST_BYTES(data, sz); \
	     (wgpuQueueWriteTexture)(q, d, data, sz, l, e); } while (0)
#define wgpuRenderPassEncoderDraw(p, vc, ic, fv, fi) \
	do { g_perf_draw_calls++; FRAME_DIGEST_DRAW(vc, ic, fv, fi); (wgpuRenderPassEncoderDraw)(p, vc, ic, fv, fi); } while (0)

EM_JS(void, swf_render_stats, (double wb_calls, double wb_bytes, double draws, double submit_ms, double wt_calls, double wt_bytes), {
	var R = globalThis.__swfRender;
	if (!R) R = globalThis.__swfRender = { wb: [], bytes: [], draws: [], submit: [], wt: [], wtbytes: [], cap: 240, i: 0 };
	var push = function(k, v) { if (R[k].length < R.cap) R[k].push(v); else R[k][R.i] = v; };
	push('wb', wb_calls); push('bytes', wb_bytes); push('draws', draws); push('submit', submit_ms);
	push('wt', wt_calls); push('wtbytes', wt_bytes);
	if (R.wb.length >= R.cap) R.i = (R.i + 1) % R.cap;
});
#elif defined(RENDER_COUNTERS)
// -DRENDER_COUNTERS (native measurement builds only, SWFRECOMP_EXTRA_DEFINES): one stderr
// line per frame with what the renderer handed to WebGPU, and the bytes per buffer. kept,
// scan = shapes and texts found in hqs_kept, and scanned; near = kept, but from another place;
// part, whole = how often the scene was gone over again (scn_replay).
// RENDER_NULL=1 in the environment picks Dawn's null backend (no rasteriser), so that
// callgrind sees the CPU work of the renderer and of Dawn's front end only. Its counts
// start after frame RENDER_CG_FROM (default 4): SWFRECOMP_EXTRA_DEFINES also needs -DRENDER_CALLGRIND.
#ifdef RENDER_CALLGRIND
#include <valgrind/callgrind.h>
#endif
enum { RC_WB, RC_WB_BYTES, RC_WT, RC_WT_BYTES, RC_DRAW, RC_VERTS, RC_PIPE, RC_BIND, RC_VBUF, RC_PASS, RC_COPY, RC_COPY_PX, RC_NEW_BG, RC_KEPT, RC_SCAN, RC_NEAR, RC_PART, RC_WHOLE, RC_N };
static unsigned long g_rc[RC_N];
static struct { WGPUBuffer buf; const char* label; unsigned long calls, bytes; } g_rc_buf[24];
static void rc_buffer(WGPUBuffer buf, const char* label, size_t bytes)
{
	int i = 0;
	while (i < 23 && g_rc_buf[i].buf != NULL && g_rc_buf[i].buf != buf) i++;
	if (g_rc_buf[i].buf == NULL) { g_rc_buf[i].buf = buf; g_rc_buf[i].label = label ? label : "other"; }
	if (bytes) { g_rc_buf[i].calls++; g_rc_buf[i].bytes += bytes; }
}
static void rc_flush(void)
{
	static int frame = 0;
	static const char* const name[RC_N] = { "wb", "wbB", "wt", "wtB", "draw", "verts", "pipe", "bind", "vbuf", "pass", "copy", "copyPx", "newbg", "kept", "scan", "near", "part", "whole" };
	fprintf(stderr, "RC %d", frame++);
	for (int i = 0; i < RC_N; i++) fprintf(stderr, " %s=%lu", name[i], g_rc[i]);
	for (int i = 0; i < 24; i++)
	{
		if (g_rc_buf[i].bytes) fprintf(stderr, " %s=%lu/%lu", g_rc_buf[i].label, g_rc_buf[i].calls, g_rc_buf[i].bytes);
		g_rc_buf[i].calls = g_rc_buf[i].bytes = 0;
	}
	fputc('\n', stderr);
	memset(g_rc, 0, sizeof(g_rc));
#ifdef RENDER_CALLGRIND
	if (frame == (getenv("RENDER_CG_FROM") ? atoi(getenv("RENDER_CG_FROM")) : 4)) { CALLGRIND_ZERO_STATS; }
#endif
}
#define wgpuQueueWriteBuffer(q, b, o, d, s) \
	do { g_rc[RC_WB]++; g_rc[RC_WB_BYTES] += (s); rc_buffer(b, NULL, s); (wgpuQueueWriteBuffer)(q, b, o, d, s); } while (0)
#define wgpuQueueWriteTexture(q, d, data, sz, l, e) \
	do { g_rc[RC_WT]++; g_rc[RC_WT_BYTES] += (sz); (wgpuQueueWriteTexture)(q, d, data, sz, l, e); } while (0)
#define wgpuRenderPassEncoderDraw(p, vc, ic, fv, fi) \
	do { g_rc[RC_DRAW]++; g_rc[RC_VERTS] += (vc) * (ic); (wgpuRenderPassEncoderDraw)(p, vc, ic, fv, fi); } while (0)
#define wgpuRenderPassEncoderSetPipeline(p, x) \
	do { g_rc[RC_PIPE]++; (wgpuRenderPassEncoderSetPipeline)(p, x); } while (0)
#define wgpuRenderPassEncoderSetBindGroup(p, i, g, n, o) \
	do { g_rc[RC_BIND]++; (wgpuRenderPassEncoderSetBindGroup)(p, i, g, n, o); } while (0)
#define wgpuRenderPassEncoderSetVertexBuffer(p, i, b, o, n) \
	do { g_rc[RC_VBUF]++; (wgpuRenderPassEncoderSetVertexBuffer)(p, i, b, o, n); } while (0)
#define wgpuCommandEncoderBeginRenderPass(e, d) (g_rc[RC_PASS]++, (wgpuCommandEncoderBeginRenderPass)(e, d))
#define wgpuDeviceCreateBindGroup(e, d) (g_rc[RC_NEW_BG]++, (wgpuDeviceCreateBindGroup)(e, d))
#define wgpuCommandEncoderCopyTextureToTexture(e, a, b, x) \
	do { g_rc[RC_COPY]++; g_rc[RC_COPY_PX] += (unsigned long) (x)->width * (x)->height; (wgpuCommandEncoderCopyTextureToTexture)(e, a, b, x); } while (0)
#endif

// ---------------------------------------------------------------------------
// up_*: buffer writes, collected during a frame and sent by render_webgpu_close_pass.
// A write to a registered buffer lands in its CPU copy; the 256-byte (vertices: 4 KB)
// blocks it changed are sent once, neighbours less than UP_GAP bytes apart in one call.
// The frame has one submit, and a queue write takes effect before the submit however
// early it was made, so the last write to a place wins, as it did before.
// The copy equals the GPU's buffer outside the marked blocks (both start as zeros), so
// with up_diff a write that changes nothing marks nothing. That is on in the browser;
// native builds count every write as a change unless SWF_PARTIAL_UPLOAD=1.
// The dynamic vertices and colours use their staging arrays as the copy (`from` = where
// that region starts); a write in front of it goes straight to the queue.
// Every wgpuQueueWriteBuffer below this block goes through up_write.
// ---------------------------------------------------------------------------
#define UP_MAX 16
#define UP_GAP 4096u
typedef struct { WGPUBuffer buf; u8* now; u8* dirty; size_t from, size, lo, hi; u32 shift; int owned; } UpBuf;
static UpBuf g_up[UP_MAX];
static int g_up_n = 0;
static int up_diff = 0;
static u32 g_up_frame = 1;      // frames closed so far, + 1

static UpBuf* up_find(WGPUBuffer buf)
{
	for (int i = 0; i < g_up_n; i++)
		if (g_up[i].buf == buf) return &g_up[i];
	return NULL;
}

// now = NULL: a zeroed copy is made. Without memory the buffer keeps its direct writes.
static UpBuf* up_register(WGPUBuffer buf, void* now, size_t from, size_t size, u32 shift)
{
	if (g_up_n == UP_MAX || buf == NULL || size == 0) return NULL;
	UpBuf u = { buf, (u8*) now, NULL, from, size, 1, 0, shift, now == NULL };
	u.dirty = (u8*) calloc((size >> shift) + 1, 1);
	if (now == NULL) u.now = (u8*) calloc(size, 1);
	if (u.dirty == NULL || u.now == NULL)
	{
		free(u.dirty);
		if (u.owned) free(u.now);
		return NULL;
	}
	g_up[g_up_n] = u;
	return &g_up[g_up_n++];
}

static void up_free(void)
{
	for (int i = 0; i < g_up_n; i++)
	{
		free(g_up[i].dirty);
		if (g_up[i].owned) free(g_up[i].now);
	}
	memset(g_up, 0, sizeof(g_up));
	g_up_n = 0;
}

// Bytes [at, at + n) of the copy differ from the GPU's.
static inline void up_mark(UpBuf* u, size_t at, size_t n)
{
	const size_t a = at >> u->shift, b = (at + n - 1) >> u->shift;
	memset(u->dirty + a, 1, b - a + 1);
	if (u->lo > u->hi) { u->lo = a; u->hi = b; return; }
	if (a < u->lo) u->lo = a;
	if (b > u->hi) u->hi = b;
}

static void up_write(WGPUQueue queue, WGPUBuffer buf, uint64_t offset, const void* data, size_t n)
{
	UpBuf* u = up_find(buf);
	if (n == 0) return;
	if (u == NULL || offset < u->from || offset - u->from + n > u->size)
	{
		wgpuQueueWriteBuffer(queue, buf, offset, data, n);
		return;
	}
	const size_t at = (size_t) offset - u->from;
	if (up_diff && memcmp(u->now + at, data, n) == 0) return;
	memcpy(u->now + at, data, n);
	up_mark(u, at, n);
}

static void up_flush_one(WGPUQueue queue, UpBuf* u)
{
	const size_t gap = UP_GAP >> u->shift;
	size_t b = u->lo;
	while (b <= u->hi)
	{
		if (!u->dirty[b]) { b++; continue; }
		size_t last = b;
		for (size_t e = b + 1; e <= u->hi && e - last <= gap + 1; e++)
			if (u->dirty[e]) last = e;
		const size_t at = b << u->shift;
		size_t end = (last + 1) << u->shift;
		if (end > u->size) end = u->size;
		wgpuQueueWriteBuffer(queue, u->buf, (uint64_t) (u->from + at), u->now + at, end - at);
		b = last + 1;
	}
	if (u->lo <= u->hi) memset(u->dirty + u->lo, 0, u->hi - u->lo + 1);
	u->lo = 1; u->hi = 0;
}

static void up_flush(WGPUQueue queue)
{
	for (int i = 0; i < g_up_n; i++) up_flush_one(queue, &g_up[i]);
	g_up_frame++;
}
#undef wgpuQueueWriteBuffer
#define wgpuQueueWriteBuffer(q, b, o, d, s) up_write(q, b, o, d, s)

// ---------------------------------------------------------------------------
// rp_*: the state of the open render pass. A pipeline, bind group or stencil reference
// is sent only when a draw needs another one than the last draw did. The vertex buffer
// is bound once per pass; a draw names its first vertex instead (the vertex shader of a
// mesh draw does not read vertex_index). A mesh draw that goes on where the last one
// ended, with the same state and instance, is made longer instead of sent: the triangles
// come in the same order, so blending and the stencil see the same thing.
// Every pass call below this block goes through here. A mesh draw is a Draw with a
// SetVertexBuffer of its own in front of it; any other Draw makes its own vertices.
// ---------------------------------------------------------------------------
#define RP_GROUPS 4   // WebGPU's own limit (maxBindGroups)
// The scene's sub-pixels at HIGH (scn_*) follow the draws and passes from here.
#define SCN (MSAA_SAMPLES != 1 && HIGH_SCAN && HIGH_SCENE)
#if SCN
static WebGPURenderContext* scn_ctx = NULL;
static int scn_own = 0;                // the draw is one that scn_* follows by itself
static int scn_scissor[4], scn_scissor_on = 0;
static void scn_note_draw(WGPURenderPassEncoder p);
static void scn_note_end(WGPURenderPassEncoder p);
#endif
static struct
{
	WGPURenderPassEncoder pass;
	WGPURenderPipeline pipe, pipe_set;      // wanted, and what the pass has
	WGPUBindGroup group[RP_GROUPS], group_set[RP_GROUPS];
	u32 ref, ref_set;
	WGPUBuffer vb, vb_set;                  // vb != NULL: the next Draw is a mesh draw
	u32 vb_first;
	u32 first, n, instance;                 // the draw not sent yet, n = 0: none
} g_rp;

static void rp_send(void)
{
	if (g_rp.n == 0) return;
	const u32 n = g_rp.n;
	g_rp.n = 0;
	wgpuRenderPassEncoderDraw(g_rp.pass, n, 1, g_rp.first, g_rp.instance);
}

static inline void rp_on(WGPURenderPassEncoder p)
{
	if (g_rp.pass == p) return;
	memset(&g_rp, 0, sizeof(g_rp));
	g_rp.pass = p;
#if SCN
	scn_scissor_on = 0;
#endif
}

static void mark_note_draw(WGPURenderPipeline pipe);
#if EXACT_BLEND
static void cnt_note_draw(u32 n, u32 instances, u32 first, u32 instance);
#endif
static void rp_draw(WGPURenderPassEncoder p, u32 n, u32 instances, u32 first, u32 instance)
{
	rp_on(p);
	mark_note_draw(g_rp.pipe);
#if EXACT_BLEND
	cnt_note_draw(n, instances, first, instance);
#endif
#if SCN
	if (!scn_own) scn_note_draw(p);
#endif
	const int mesh = g_rp.vb != NULL;
	int same = g_rp.pipe == g_rp.pipe_set && g_rp.ref == g_rp.ref_set && (!mesh || g_rp.vb == g_rp.vb_set);
	for (int i = 0; i < RP_GROUPS; i++) same &= g_rp.group[i] == g_rp.group_set[i];
	if (mesh) first += g_rp.vb_first;
	if (mesh && same && g_rp.n != 0 && instances == 1 && instance == g_rp.instance && first == g_rp.first + g_rp.n)
	{
		g_rp.n += n;
		g_rp.vb = NULL;
		return;
	}
	rp_send();
	if (!same)
	{
		if (g_rp.pipe != g_rp.pipe_set) wgpuRenderPassEncoderSetPipeline(p, g_rp.pipe);
		if (g_rp.ref != g_rp.ref_set) wgpuRenderPassEncoderSetStencilReference(p, g_rp.ref);
		for (u32 i = 0; i < RP_GROUPS; i++)
			if (g_rp.group[i] != g_rp.group_set[i] && g_rp.group[i] != NULL)
				wgpuRenderPassEncoderSetBindGroup(p, i, g_rp.group[i], 0, NULL);
		if (mesh && g_rp.vb != g_rp.vb_set)
		{
			wgpuRenderPassEncoderSetVertexBuffer(p, 0, g_rp.vb, 0, WGPU_WHOLE_SIZE);
			g_rp.vb_set = g_rp.vb;
		}
		g_rp.pipe_set = g_rp.pipe;
		g_rp.ref_set = g_rp.ref;
		memcpy(g_rp.group_set, g_rp.group, sizeof(g_rp.group));
	}
	g_rp.vb = NULL;
	if (mesh && instances == 1) { g_rp.first = first; g_rp.n = n; g_rp.instance = instance; }
	else wgpuRenderPassEncoderDraw(p, n, instances, first, instance);
}

static void rp_vertices(WGPURenderPassEncoder p, WGPUBuffer buf, uint64_t offset)
{
	rp_on(p);
	assert(offset % 16 == 0);
	g_rp.vb = buf;
	g_rp.vb_first = (u32) (offset / 16);
}

static void rp_scissor(WGPURenderPassEncoder p, u32 x, u32 y, u32 w, u32 h)
{
	rp_on(p);
	rp_send();
	wgpuRenderPassEncoderSetScissorRect(p, x, y, w, h);
#if SCN
	scn_scissor[0] = (int) x; scn_scissor[1] = (int) y; scn_scissor[2] = (int) (x + w); scn_scissor[3] = (int) (y + h);
	scn_scissor_on = 1;
#endif
}

// For one draw of a layer's quad: what scn_* follows is not cut by it.
static void rp_scissor_own(WGPURenderPassEncoder p, u32 x, u32 y, u32 w, u32 h)
{
	rp_on(p);
	rp_send();
	wgpuRenderPassEncoderSetScissorRect(p, x, y, w, h);
}

static void rp_end(WGPURenderPassEncoder p)
{
	rp_on(p);
#if SCN
	scn_note_end(p);
#endif
	rp_send();
	memset(&g_rp, 0, sizeof(g_rp));
	wgpuRenderPassEncoderEnd(p);
}

// A new group can get the address of a released one: it must be set all the same.
static void rp_group_release(WGPUBindGroup bg)
{
	for (int i = 0; i < RP_GROUPS; i++)
		if (g_rp.group_set[i] == bg) g_rp.group_set[i] = NULL;
	wgpuBindGroupRelease(bg);
}

// Which part of the two stage-sized layers that pad_finish fills can hold something:
// all that is outside is transparent. Any other pass or copy into the texture ends that.
static struct { WGPUTexture tex; WGPUTextureView view; u32 x0, y0, x1, y1; } g_kept_rect[2];

static WGPURenderPassEncoder rp_begin(WGPUCommandEncoder e, const WGPURenderPassDescriptor* d)
{
	for (size_t k = 0; k < d->colorAttachmentCount; k++)
		for (int i = 0; i < 2; i++)
			if (g_kept_rect[i].tex != NULL && (d->colorAttachments[k].view == g_kept_rect[i].view
			                                   || d->colorAttachments[k].resolveTarget == g_kept_rect[i].view))
				g_kept_rect[i].tex = NULL;
	return wgpuCommandEncoderBeginRenderPass(e, d);
}

static void rp_copy(WGPUCommandEncoder e, const WGPUTexelCopyTextureInfo* from, const WGPUTexelCopyTextureInfo* to,
                    const WGPUExtent3D* size)
{
	for (int i = 0; i < 2; i++)
		if (g_kept_rect[i].tex == to->texture) g_kept_rect[i].tex = NULL;
	wgpuCommandEncoderCopyTextureToTexture(e, from, to, size);
}
#undef wgpuCommandEncoderBeginRenderPass
#undef wgpuCommandEncoderCopyTextureToTexture
#define wgpuCommandEncoderBeginRenderPass(e, d) rp_begin(e, d)
#define wgpuCommandEncoderCopyTextureToTexture(e, a, b, x) rp_copy(e, a, b, x)
#undef wgpuRenderPassEncoderDraw
#undef wgpuRenderPassEncoderSetPipeline
#undef wgpuRenderPassEncoderSetBindGroup
#undef wgpuRenderPassEncoderSetVertexBuffer
#define wgpuRenderPassEncoderDraw(p, vc, ic, fv, fi) rp_draw(p, vc, ic, fv, fi)
#define wgpuRenderPassEncoderSetPipeline(p, x) do { rp_on(p); g_rp.pipe = (x); } while (0)
#define wgpuRenderPassEncoderSetStencilReference(p, r) do { rp_on(p); g_rp.ref = (r); } while (0)
#define wgpuRenderPassEncoderSetBindGroup(p, i, g, n, o) do { rp_on(p); g_rp.group[i] = (g); } while (0)
#define wgpuRenderPassEncoderSetVertexBuffer(p, i, b, o, n) rp_vertices(p, b, o)
#define wgpuRenderPassEncoderSetScissorRect(p, x, y, w, h) rp_scissor(p, x, y, w, h)
#define wgpuRenderPassEncoderEnd(p) rp_end(p)
#define wgpuBindGroupRelease(g) rp_group_release(g)

// ---------------------------------------------------------------------------
// Embedded WGSL shader sources
// ---------------------------------------------------------------------------

// s31 w1-lowq-pixels: WGSL `stage * transform * pos` multiplies the MATRICES
// first, and stage * transform rounds a huge translation to f32 after scaling
// it, so geometry drawn back near the origin (visual/mask_far_translation:
// x = +-1e8 px, FP32) lost its remainder. transform * pos cancels the two
// exactly, so take that order when the translation is past 1e7 twips (where an
// f32 ulp reaches a twip); every other draw keeps its bits.
#define FAR_TRANSLATION_FIX(S) \
"  if (max(abs(transform[3].x), abs(transform[3].y)) > 1.0e7) { out.position = " S " * (transform * pos); }\n"

// s28 w2-lowq-sample-point: Flash Player's quality=LOW vector rasteriser
// (Flash 32 captures: SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/w1-local-oracles/
// w1-avm2-vector-flash/lowq_sample_point.low.png and
// SWFRecomp-CC-history:SWFRecompDocs/plans/n-stroke-snap-captures/fill_edges/flash_low.png; regression fixtures
// lowq_sample_point_probe and lowq_fill_edges).
// - Slanted edges cross a scanline at its TOP (sample (x + 0.5, y)), while
//   the rows a horizontal edge covers follow the pixel-centre rule, an exact
//   .5 included (y = 5.25 / 5.5 cover row 5, y = 5.55 starts at row 6).
//   GPU equivalent (1 sample): move each vector vertex to
//   y' = min(y, ceil(y - 0.5)) + 0.5 in device px. Integer vertices get the
//   plain +0.5 shift (the top sample); a vertex in the upper half of a pixel
//   is pulled onto the pixel line first, so its horizontal edge keeps the
//   centre-rule row. x keeps the GPU centre rule (ties included).
// - Only solid / gradient fills (strokes are solid fills) move. Bitmap fills
//   and Bitmap quads keep the GPU rule (probe row 3: a Bitmap at x.5 / y.5
//   starts on the floor pixel), and so do draws flagged in the transform's
//   z column (transform[2].w != 0: a scrollRect crop or an unfiltered
//   cacheAsBitmap subtree, tag.c; the column multiplies z = 0, so the flag
//   moves nothing).
// - Gradient paint is fixed in screen space and evaluated at the pixel's
//   top-left corner with the object's translation snapped (lq_paint below;
//   s28 lowq-corner-rule).
// The target size W x H rides in the stage matrix's unused z column
// (m[8], m[9], lowq_put_target; m[11] = the paint snap flag); vs_main resets
// the column to (0, 0, 1, 0)
// before using the matrix, so the projection itself is unchanged.
// Everything here is preprocessor-dead at MSAA_SAMPLES != 1.
#if MSAA_SAMPLES == 1
#ifndef LOWQ_VS_COND
#define LOWQ_VS_COND "(in.style.x & 0x1000u) == 0u && transform[2].w == 0.0"
#endif
// s30 w2-lowq-land (w1-lowq-residues prototype C + the x half): Flash LOW
// resolves an exact pixel-centre tie of a VERTEX (geometry, not translation)
// as exclusive at the top / left edge and inclusive at the bottom / right
// edge (regression/lowq_tsnap_tie_probe row 5 c6 / c7: rect 5.5..25.5 covers
// rows 6..25 in Flash, 6..24 under the GPU rule; from_gnash morph_test1's
// 1-twip outline). = vertex biased by +eps (1/256 px, the lavapipe subpixel
// step) before the LOW snap. eps rides the stage matrix's free m[10]
// (lowq_put_target; a negative m[10] also biases x). Kill switches
// SWF_LOWQ_TIE_EPS=0 (off), SWF_LOWQ_TIE_EPS_X=0 (y only). Glyph / text soups
// (render_webgpu_draw_text_tris, style bit 16) are exempt: text rows moved
// away from their FP32 goldens under the bias (visual/edittext/edittext_underline).
// So is a bitmap-cached subtree whose blit snap moved it (transform m[10] >= 2,
// tag.c cab_tie_exempt): that snap shifts Flash's cache-space geometry onto
// manufactured ties (visual/cache_as_bitmap/scroll_rect).
#ifndef LOWQ_SNAP_X
#define LOWQ_SNAP_X "d.x + lq_ex"
#endif
#ifndef LOWQ_SNAP_Y
#define LOWQ_SNAP_Y "min(d.y + lq_ey, ceil(d.y + lq_ey - 0.5)) + 0.5"
#endif
// s28 lowq-corner-rule: gradient paint (lowq_gradient_orient_probe, Flash 32
// LOW captures; lowq-corner-rule-report.md). The paint is fixed in screen
// space (vertex snapping moves no paint) and Flash evaluates it
//   - at the pixel's TOP-LEFT corner (every linear orientation, mirror, skew
//     and placement; radials too),
//   - with the object's device-px translation T rounded half-down,
//     ceil(T - 0.5) (a placement at x.5 paints as if at x, x.75 as x + 1;
//     lowq-corner-rule/sweep_placement). Main pass only (stage m[11] = 1,
//     lowq_put_target): inside a blend / filter layer the snap moved
//     visual/blend_modes/* and filters/bevel_* AWAY from Flash (add 3978 ->
//     5347, bevel_full 87305 -> 92572 channels), so layers paint unsnapped,
// so lq_paint is the local position of (centre - 0.5 - snap) for this
// vertex's screen position. Reflect / repeat spreads add a further term in
// the gradient branch (LOWQ_SPREAD_FIX).
// Style bit 0x8000 (opaqueBackground rect, render_webgpu_draw_rect_ex with
// RECT_LOWQ_OUTWARD): Flash LOW fills device pixels floor(min) .. ceil(max)
// INCLUSIVE (visual/opaque_background: bounds 272.5..487.5 x 59.5..329.45
// cover 272..488 x 59..330); bits 0x2000 / 0x4000 mark the vertex as the
// rect's max x / max y. Axis-aligned, unflipped transforms only.
#define LOWQ_VS_POSITION \
"  var lq_stage = stage_transform.matrix;\n" \
"  let lq_wh = lq_stage[2].xy;\n" \
"  let lq_snap_t = lq_stage[2].w;\n" \
"  let lq_eps = lq_stage[2].z;\n" \
"  let lq_ey = select(abs(lq_eps), 0.0, (in.style.x & 0x10000u) != 0u || transform[2].z > 1.5);\n" \
"  let lq_ex = select(0.0, lq_ey, lq_eps < 0.0 && (in.style.x & 0x20000u) == 0u);\n" \
"  lq_stage[2] = vec4f(0.0, 0.0, 1.0, 0.0);\n" \
"  out.position = lq_stage * transform * pos;\n" FAR_TRANSLATION_FIX("lq_stage") \
"  var lq_paint = pos;\n" \
"  var grad_dx = vec2f(0.0);\n" \
"  if (lq_wh.x > 0.0) {\n" \
"    let p = out.position;\n" \
"    let d = vec2f((p.x / p.w * 0.5 + 0.5) * lq_wh.x, (0.5 - p.y / p.w * 0.5) * lq_wh.y);\n" \
"    var q = d;\n" \
"    if (" LOWQ_VS_COND ") {\n" \
"      q = vec2f(" LOWQ_SNAP_X ", " LOWQ_SNAP_Y ");\n" \
"      out.position = vec4f((q.x / lq_wh.x * 2.0 - 1.0) * p.w, (1.0 - q.y / lq_wh.y * 2.0) * p.w, p.z, p.w);\n" \
"    }\n" \
"    let lq_m = lq_stage * transform;\n" \
"    let a00 = lq_m[0].x * 0.5 * lq_wh.x; let a10 = -lq_m[0].y * 0.5 * lq_wh.y;\n" \
"    let a01 = lq_m[1].x * 0.5 * lq_wh.x; let a11 = -lq_m[1].y * 0.5 * lq_wh.y;\n" \
"    let det = a00 * a11 - a01 * a10;\n" \
"    if ((in.style.x & 0x8000u) != 0u && a10 == 0.0 && a01 == 0.0 && a00 > 0.0 && a11 > 0.0) {\n" \
"      q = vec2f(select(floor(d.x + 0.001), ceil(d.x - 0.001) + 1.0, (in.style.x & 0x2000u) != 0u),\n" \
"                select(floor(d.y + 0.001), ceil(d.y - 0.001) + 1.0, (in.style.x & 0x4000u) != 0u));\n" \
"      out.position = vec4f((q.x / lq_wh.x * 2.0 - 1.0) * p.w, (1.0 - q.y / lq_wh.y * 2.0) * p.w, p.z, p.w);\n" \
"    }\n" \
"    if (abs(det) > 1e-12) {\n" \
"      let lq_o4 = lq_m * vec4f(0.0, 0.0, 0.0, 1.0);\n" \
"      let lq_o = vec2f((lq_o4.x / lq_o4.w * 0.5 + 0.5) * lq_wh.x, (0.5 - lq_o4.y / lq_o4.w * 0.5) * lq_wh.y);\n" \
"      let pp = q - d - 0.5 - lq_snap_t * (ceil(lq_o - 0.5) - lq_o);\n" \
"      let dp = (q - d) * p.w;\n" \
"      let dq = pp * p.w;\n" \
"      grad_dx = vec2f(a11, -a10) / det;\n" \
"      lq_paint = vec4f(pos.x + (a11 * dq.x - a01 * dq.y) / det, pos.y + (a00 * dq.y - a10 * dq.x) / det, 0.0, 1.0);\n" \
"      pos = vec4f(pos.x + (a11 * dp.x - a01 * dp.y) / det, pos.y + (a00 * dp.y - a10 * dp.x) / det, 0.0, 1.0);\n" \
"    }\n" \
"  }\n"
#define LOWQ_PAINT_POS "lq_paint"
#define LOWQ_BMP_POS "pos"
#else
// s31 w2-high-sample-bias: Flash Player's quality=HIGH vector rasteriser.
// Flash samples 4 x 4 points per pixel, columns at x + (k + 0.5) / 4 and rows
// at y + j / 4 (j = 0..3). Before that it rounds every path point (corners and
// curve control points, not the points a curve is flattened into) to the
// nearest 1/4 device px; the display list has already snapped each level's
// translation to the same grid (tag.c lowq_tsnap_*). A CPU model with all of
// it is 198 levels from FP32 over the whole of from_shumway/acid/acid-child
// (94 875 before).
// GPU equivalent:
// - A vertex on a whole twip is a path point: round it. A flattened curve
//   point, or a stroke vertex the CPU has placed, is not on a whole twip.
// - Flash's rows sit 1/8 px above the MSAA rows (1/8, 3/8, 5/8, 7/8), so the
//   geometry moves DOWN. Any shift up to 1/8 px gives the rows of a horizontal
//   edge on the 1/4-px grid. 1/8 px is closest to Flash in total, but
//   with 4 samples it costs budgets: two samples sit at almost the same height
//   along a shallow slope and flip together (acid-blend-2). 13/256 px keeps
//   most of the gain without that.
// Text soups (style bit 16) are exempt: a glyph's points round from its pen, not
// from the origin. hqs_glyph_run does that; a soup is what it did not take.
// The paint stays where it was on screen (hq_paint): only the edges move. A
// bitmap fill's paint follows the 1/4-px translation snap at every scale
// (regression/avm2_bitmap_paint_snap, FP32).
// A gradient is read at the pixel's top-left corner, as at LOW (hq_grad; the
// goldens of visual/gradient_same_ratios and gradient_nonsequential_ratios are
// FP32 at HIGH).
// Device px: the target size W x H rides in the stage matrix's free z column
// (high_put_target; it multiplies z = 0), 0 = off (SWF_HIGH_QGRID=0).
#define LOWQ_VS_POSITION "  out.position = stage_transform.matrix * transform * pos;\n" FAR_TRANSLATION_FIX("stage_transform.matrix") \
"  var hq_paint = pos;\n" \
"  var hq_grad = pos;\n" \
"  var grad_dx = vec2f(0.0);\n" \
"  let hq_wh = stage_transform.matrix[2].xy;\n" \
"  if (hq_wh.x > 0.0 && (in.style.x & 0x10000u) == 0u) {\n" \
"    let p = out.position;\n" \
"    let d = vec2f((p.x / p.w * 0.5 + 0.5) * hq_wh.x, (0.5 - p.y / p.w * 0.5) * hq_wh.y);\n" \
"    var q = d;\n" \
"    if ((in.style.x & 0x80000u) != 0u) { q = floor(d + 0.5); }\n" \
"    else {\n" \
"      if (all(fract(pos.xy) == vec2f(0.0))) { q = floor(d * 4.0 + 0.5) * 0.25; }\n" \
"      q.y += 0.05078125;\n" \
"    }\n" \
"    out.position = vec4f((q.x / hq_wh.x * 2.0 - 1.0) * p.w, (1.0 - q.y / hq_wh.y * 2.0) * p.w, p.z, p.w);\n" \
"    let hq_m = stage_transform.matrix * transform;\n" \
"    let det = hq_m[0].x * hq_m[1].y - hq_m[1].x * hq_m[0].y;\n" \
"    if (abs(det) > 1e-20) {\n" \
"      let dq = vec2f((q.x - d.x) / hq_wh.x, -(q.y - d.y) / hq_wh.y) * 2.0 * p.w;\n" \
"      hq_paint = vec4f(pos.x + (hq_m[1].y * dq.x - hq_m[1].x * dq.y) / det, pos.y + (hq_m[0].x * dq.y - hq_m[0].y * dq.x) / det, 0.0, 1.0);\n" \
"      grad_dx = vec2f(hq_m[1].y, -hq_m[0].y) * 2.0 / (hq_wh.x * det);\n" \
"      let dg = dq - vec2f(1.0 / hq_wh.x, -1.0 / hq_wh.y) * p.w;\n" \
"      hq_grad = vec4f(pos.x + (hq_m[1].y * dg.x - hq_m[1].x * dg.y) / det, pos.y + (hq_m[0].x * dg.y - hq_m[0].y * dg.x) / det, 0.0, 1.0);\n" \
"    }\n" \
"  }\n" \

#define LOWQ_PAINT_POS "hq_grad"
#define LOWQ_BMP_POS "hq_paint"
#endif
// Shader text for a run that blends exactly and for one that does not
// (exact_blend_on): create_shader keeps one. Not inside an HQ_PICK.
#define EB_PICK(on, off) "\x04" on "\x05" off "\x06"
// s32 w4-high-raster: rects of the HIGH scan (hqs_*). Style bit 0x80000 = on
// whole pixels already; bits 20 to 30 = coverage in 1/1024 (0 = full), carried
// to the fragment stage in the upper half of v_cxform_id; fill type 1 = the
// colour itself (RGBA8) in style.y.
#if MSAA_SAMPLES != 1 && HIGH_SCAN
// Shader text for a run with the scan and for one without (edge_scan_on):
// create_shader keeps one of the two. They do not nest.
#define HQ_PICK(on, off) "\x01" on "\x02" off "\x03"
#define HQS_VS HQ_PICK("  if (out.v_style_type == 0x01u) { out.v_args = unpack4x8unorm(in.style.y); out.v_style_type = 0u; }\n" \
"  out.v_cxform_id = cxform_id | (((in.style.x >> 20u) & 0xFFFu) << 16u) | ((in.style.x & 0x80000u) << 9u);\n", "  out.v_cxform_id = cxform_id;\n")
#define HQS_CXFORM_ID HQ_PICK("(in.v_cxform_id & 0xFFFFu)", "in.v_cxform_id")
// Bands (style bits 0x80000 and 0x20000; hqs_band): one quad for many pixel rows
// of a shape. The shader counts the sub-pixels itself, from the span ends of the
// 4 sub-rows. These lie in the vertex buffer (hqd), behind the vertices:
//   header  x = the style word y of the paint
//           y = slots a row | bit 31: a slot table follows
//           z = width | height << 16, px
//           w = left edge in the spans' unit | (from here to the rows) << 17
//   table   per slot: 0, R, G, B
//   rows    per pixel row and slot: left | right << 16 of sub-rows 0 to 3
// style.y of the 6 vertices = the header's place; bits 0x2000 and 0x4000 = the
// right and lower corners.
#define HQS_BUFFER_USAGE (edge_scan_on() ? WGPUBufferUsage_Storage : 0)
#define HQS_BINDINGS 1
#define HQS_DATA HQ_PICK("@group(0) @binding(5) var<storage, read> hqd: array<vec4u>;\n", "")
#define HQS_FS_DATA HQS_DATA
#define HQS_IO HQ_PICK("  @location(7) @interpolate(flat) v_band: vec4i,\n", "")
#define HQS_STYLE_Y HQ_PICK("hq_sy", "in.style.y")
#define HQS_VS_HEAD HQ_PICK("  let hq_is_band = (in.style.x & 0xA0000u) == 0xA0000u;\n" \
"  var hq_sy = in.style.y;\n" \
"  if (hq_is_band) {\n" \
"    let h0 = hqd[in.style.y]; hq_sy = h0.x;\n" \
"    if ((h0.y & 0x40000000u) != 0u) { hq_sy = hqd[in.style.y + 1u + (h0.y & 0xFFu) + ((in.style.x >> 20u) & 0x1Fu)].x; }\n" \
"  }\n", "")
#define HQS_VS_BAND HQ_PICK("  out.v_band = vec4i(0);\n" \
"  if (hq_is_band) {\n" \
"    let h = hqd[in.style.y]; let p = out.position;\n" \
"    let c = vec2i(select(0, i32(h.z & 0xFFFFu), (in.style.x & 0x2000u) != 0u), select(0, i32(h.z >> 16u), (in.style.x & 0x4000u) != 0u));\n" \
"    let o = vec2i(floor(vec2f((p.x / p.w * 0.5 + 0.5) * hq_wh.x, (0.5 - p.y / p.w * 0.5) * hq_wh.y) + 0.5)) - c;\n" \
"    let k = i32(h.y & 0xFFu); let at = i32(in.style.y);\n" \
"    out.v_band = vec4i(at + i32(h.w >> 17u) - o.y * k, i32(h.w & 0x1FFFFu) - 4 * o.x, i32((h.y & 0x40FF00FFu) | (((in.style.x >> 20u) & 0x1Fu) << 8u)), select(0, at + 1, (h.y >> 31u) != 0u));\n" \
"  }\n", "")
#define HQS_FS_BAND HQ_PICK("  var hq_cov = (in.v_cxform_id >> 16u) & 0x7FFu;\n" \
"  var hq_flat = in.v_args;\n" \
"  var hq_x0 = in.v_mip_step.z;\n" \
"  if (in.v_band.z != 0) {\n" \
"    let px = vec2i(floor(in.position.xy)); let x = 4 * px.x + in.v_band.y;\n" \
"    let k = in.v_band.z & 0xFF; let row = in.v_band.x + px.y * k;\n" \
"    if ((in.v_band.z & 0x40000000) == 0) {\n" \
"    var all = 0u; var sum = vec3u(0u);\n" \
"    for (var s = 0; s < k; s++) {\n" \
"      let r = hqd[row + s];\n" \
"      let c = clamp(vec4i(r >> vec4u(16u)) - x, vec4i(0), vec4i(4)) - clamp(vec4i(r & vec4u(0xFFFFu)) - x, vec4i(0), vec4i(4));\n" \
"      let n = u32(c.x + c.y + c.z + c.w);\n" \
"      if (n == 0u) { continue; }\n" \
"      all += n;\n" \
"      if (in.v_band.w != 0) { sum += n * hqd[in.v_band.w + s].yzw; }\n" \
"    }\n" \
"    if (all == 0u) { discard; }\n" \
"    if (in.v_band.w != 0) { let m = sum / max(all, 1u); hq_flat = unpack4x8unorm(m.x | (m.y << 8u) | (m.z << 16u) | 0xFF000000u); }\n" \
"    hq_cov = select(all * 64u, hq_cov, all >= 16u);\n" \
"    } else {\n" \
"      let me = u32(in.v_band.z >> 8u) & 0xFFu; let g = u32(in.v_band.z >> 16u) & 0xFFu;\n" \
"      var n: array<u32, 17>; var all = 0u; var sum = vec3u(0u); var flat = true;\n" \
"      for (var s = 0; s < k; s++) {\n" \
"        let r = hqd[row + s];\n" \
"        let c = clamp(vec4i(r >> vec4u(16u)) - x, vec4i(0), vec4i(4)) - clamp(vec4i(r & vec4u(0xFFFFu)) - x, vec4i(0), vec4i(4));\n" \
"        let q = u32(c.x + c.y + c.z + c.w);\n" \
"        if (q == 0u) { continue; }\n" \
"        let t = hqd[in.v_band.w + s];\n" \
"        n[t.x & 0xFFu] += q; all += q; sum += q * t.yzw;\n" \
"        flat = flat && (t.x & 0x100u) != 0u;\n" \
"      }\n" \
"      var first = 99u; var many = false; var later = 0u;\n" \
"      for (var j = 0u; j < g; j++) {\n" \
"        if (n[j] != 0u) { if (first == 99u) { first = j; } else { many = true; } }\n" \
"        if (j > me) { later += n[j]; }\n" \
"      }\n" \
"      if (many && flat) {\n" \
"        if (me != first) { discard; }\n" \
"        let m = sum / all; hq_flat = unpack4x8unorm(m.x | (m.y << 8u) | (m.z << 16u) | 0xFF000000u);\n" \
"        hq_cov = select(all * 64u, 0u, all >= 16u);\n" \
"      } else {\n" \
"        if (n[me] == 0u) { discard; }\n" \
"        let left = 16u - later; let cv = (2048u * n[me] + left) / (2u * left);\n" \
"        hq_cov = select(cv, 0u, cv >= 1024u);\n" \
"      }\n" \
"      if ((in.v_style_type & 0xFFu) == 0x10u && in.v_mip_size.y == 1u) { hq_x0 = hqs_run_x0(row, k, in.v_band.w, x) - (in.v_band.y >> 2u); }\n" \
"    }\n" \
"  }\n", "")
// Where the rect of hqs_compose that holds pixel x (in the spans' unit) would start,
// in the spans' px: the last place left of it where the owners of the 16 sub-pixels
// change. Such a place is one of the ends of a span or the pixel after it.
#define HQS_RUN_FN \
HQ_PICK("fn hqs_sig(row: i32, k: i32, tab: i32, p: i32) -> vec4u {\n" \
"  var o = vec4u(0u);\n" \
"  for (var s = 0; s < k; s++) {\n" \
"    let r = hqd[row + s];\n" \
"    let lo = vec4u(clamp(vec4i(r & vec4u(0xFFFFu)) - 4 * p, vec4i(0), vec4i(4)));\n" \
"    let hi = vec4u(clamp(vec4i(r >> vec4u(16u)) - 4 * p, vec4i(0), vec4i(4)));\n" \
"    let b = ((vec4u(1u) << hi) - vec4u(1u)) & ~((vec4u(1u) << lo) - vec4u(1u));\n" \
"    let w = (b & vec4u(1u)) | ((b & vec4u(2u)) << vec4u(4u)) | ((b & vec4u(4u)) << vec4u(8u)) | ((b & vec4u(8u)) << vec4u(12u));\n" \
"    o += w * ((hqd[tab + s].x & 0xFFu) + 1u);\n" \
"  }\n" \
"  return o;\n" \
"}\n" \
"fn hqs_run_x0(row: i32, k: i32, tab: i32, x: i32) -> i32 {\n" \
"  var lim = (x >> 2u) + 1;\n" \
"  for (var t = 0; t < 64; t++) {\n" \
"    var b = -2147483647;\n" \
"    for (var s = 0; s < k; s++) {\n" \
"      let r = hqd[row + s];\n" \
"      let l = vec4i(r & vec4u(0xFFFFu)); let e = vec4i(r >> vec4u(16u)); let ok = l < e;\n" \
"      let lo = vec4i(-2147483647);\n" \
"      var c = select(lo, l >> vec4u(2u), ok & ((l >> vec4u(2u)) < vec4i(lim)));\n" \
"      c = max(c, select(lo, (l + 3) >> vec4u(2u), ok & (((l + 3) >> vec4u(2u)) < vec4i(lim))));\n" \
"      c = max(c, select(lo, e >> vec4u(2u), ok & ((e >> vec4u(2u)) < vec4i(lim))));\n" \
"      c = max(c, select(lo, (e + 3) >> vec4u(2u), ok & (((e + 3) >> vec4u(2u)) < vec4i(lim))));\n" \
"      b = max(b, max(max(c.x, c.y), max(c.z, c.w)));\n" \
"    }\n" \
"    if (b == -2147483647) { return lim; }\n" \
"    if (any(hqs_sig(row, k, tab, b - 1) != hqs_sig(row, k, tab, b))) { return b; }\n" \
"    lim = b;\n" \
"  }\n" \
"  return lim;\n" \
"}\n", "")
#define HQS_WALK HQ_PICK("vec4i(in.v_mip_step.xy, hq_x0, in.v_mip_step.w)", "in.v_mip_step")
#define HQS_FS_SOLID HQ_PICK("hq_flat", "in.v_args")
// Flash cuts the average of paint and ground to a whole level; the blend unit cuts
// neither, and rounds. So the alpha goes up to a whole level, and the paint's share
// is what is missing over the colour of the stage (stage matrix [2].z, RGB8;
// high_put_ground): exact there, at most one level off over anything else.
// Style bit 31 = the target is a transparent layer: there both are cut, and a paint is
// stored as c * (a + 1) >> 8 (Flash Player 32, regression/blend_levels_high).
// A dynamic bitmap (pools 8 and up) is premultiplied: all of it is scaled.
// A coverage of 1024 + l is a px of "advanced" text of level l; its rule: see fs_over.
#define HQS_FS_STAGE HQ_PICK("@group(1) @binding(0) var<uniform> hq_stage: mat4x4f;\n", "")
#define HQS_FS \
HQ_PICK("  if (hq_cov != 0u) { paint_cov = min(f32(hq_cov) / 1024.0, 1.0); }\n" \
"  if (hq_cov > 1024u) { paint_cov = f32(hq_cov - 1024u) / 255.0; }\n" \
"  if (hq_cov != 0u && color.a > 0.0) {\n" \
"    let hq_l = i32(hq_cov) - 1024;\n" \
"    let cov = select(f32(hq_cov) / 1024.0, f32(hq_l - select(0, 1, hq_l >= 128)) / 255.0, hq_l > 0);\n" \
"    if ((in.v_style_type & 0xF0u) == 0x40u && (in.v_style_id >> 16u) >= 8u) { return color * cov; }\n" \
"    let a = floor(color.a * 255.0 + 0.01) * cov;\n" \
"    let hq_a = max(select(ceil(a - 0.01), floor(a + 0.01), (in.v_cxform_id & 0x8000000u) != 0u), 1.0);\n" \
"    let hq_p = floor(color.a * 255.0 + 0.01);\n" \
"    var hq_c = floor(color.rgb * a + 0.01);\n" \
"    if ((in.v_style_type & 0xF0u) != 0x40u) { hq_c = floor(floor(round(color.rgb * 255.0) * (hq_p + 1.0) / 256.0) * cov + 0.01); }\n" \
"    if ((in.v_cxform_id & 0x8000000u) == 0u) {\n" \
"      let g = vec3f((vec3u(u32(hq_stage[2].z)) >> vec3u(16u, 8u, 0u)) & vec3u(255u));\n" \
"      hq_c = clamp(floor(color.rgb * a + g * (1.0 - a / 255.0) + 0.01) - round(g * (255.0 - hq_a) / 255.0), vec3f(0.0), vec3f(hq_a));\n" \
"      if (hq_l > 0 && hq_p == 255.0) {\n" \
"        let gi = vec3i(g); let to = gi + (((vec3i(round(color.rgb * 255.0)) - gi + select(vec3i(0), vec3i(1), gi == vec3i(255))) * hq_l) >> vec3u(8u));\n" \
"        hq_c = clamp(vec3f(to) - round(g * (255.0 - hq_a) / 255.0), vec3f(0.0), vec3f(hq_a));\n" \
"      }\n" \
"    }\n" \
"    color = vec4f(hq_c / hq_a, hq_a / 255.0);\n" \
"    paint_cov = min(hq_a / hq_p, 1.0);\n" \
"  }\n" \
"  else if ((in.v_cxform_id & 0x18000000u) == 0x18000000u && color.a > 0.0 && (in.v_style_type & 0xF0u) != 0x40u) {\n" \
"    let hq_p = floor(color.a * 255.0 + 0.01);\n" \
"    color = vec4f(floor(round(color.rgb * 255.0) * (hq_p + 1.0) / 256.0) / max(hq_p, 1.0), color.a);\n" \
"  }\n", "")
#else
#define HQS_VS "  out.v_cxform_id = cxform_id;\n"
#define HQS_CXFORM_ID "in.v_cxform_id"
#define HQS_FS ""
#define HQS_DATA ""
#define HQS_BUFFER_USAGE 0
#define HQS_BINDINGS 0
#define HQS_FS_DATA ""
#define HQS_IO ""
#define HQS_STYLE_Y "in.style.y"
#define HQS_VS_HEAD ""
#define HQS_VS_BAND ""
#define HQS_FS_BAND ""
#define HQS_RUN_FN ""
#define HQS_WALK "in.v_mip_step"
#define HQS_FS_SOLID "in.v_args"
#define HQS_FS_STAGE ""
#endif
// Masks at HIGH (hqm_*): the open mask's coverage, 0 to 16 per pixel; a 1 x 1
// texture = no mask. Style bit 0x80000 = cut on the CPU already (bit 28 of
// v_cxform_id). hqm_uv is for a quad over the whole target.
#if MSAA_SAMPLES != 1 && HIGH_SCAN
#define HQM 1
#define HQM_WGSL(group) HQ_PICK("@group(" group ") @binding(0) var hqm_tex: texture_2d<f32>;\n" \
"fn hqm_at(p: vec2i) -> f32 {\n" \
"  if (all(textureDimensions(hqm_tex) == vec2u(1u))) { return 1.0; }\n" \
"  return round(textureLoad(hqm_tex, p, 0).r * 255.0) / 16.0;\n" \
"}\n" \
"fn hqm_uv(uv: vec2f) -> f32 { return hqm_at(vec2i(uv * vec2f(textureDimensions(hqm_tex)))); }\n", "")
#define HQM_FS HQ_PICK("  if ((in.v_cxform_id & 0x10000000u) == 0u) {\n" \
"    let m = hqm_at(vec2i(in.position.xy));\n" \
"    paint_cov = paint_cov * m;\n" \
"    if ((in.v_style_type & 0xF0u) == 0x40u && (in.v_style_id >> 16u) >= 8u) { color = color * m; }\n" \
"    else { color.a = color.a * m; }\n" \
"  }\n", "")
#define HQM_CUT(c) HQ_PICK("(", "") c HQ_PICK(") * hqm_uv(uv)", "")
#define HQM_ALPHA HQ_PICK("vec4f(c.rgb, 1.0 - hqm_uv(uv) * (1.0 - c.a))", "c")
#define HQM_MIX(v) HQ_PICK("mix(dst, ", "") v HQ_PICK(", hqm_uv(uv))", "")
#define HQM_LAYOUTS (edge_scan_on() ? 2 : 1)   // groups of a compositing pipeline: its own, the mask
#define HQM_BIND_NONE(ctx) do { if (edge_scan_on()) hqm_bind_none(ctx); } while (0)
#define HQM_TAKE(ctx, offset, n, xf, cx) hqm_take(ctx, offset, n, xf, cx)
#define HQM_BIND(pass, group, bg) do { if (edge_scan_on()) wgpuRenderPassEncoderSetBindGroup(pass, group, bg, 0, NULL); } while (0)
#else
#define HQM 0
#define HQM_WGSL(group) ""
#define HQM_FS ""
#define HQM_CUT(c) c
#define HQM_ALPHA "c"
#define HQM_MIX(v) v
#define HQM_LAYOUTS 1
#define hqm_bgl NULL
#define HQM_BIND_NONE(ctx) ((void) 0)
#define HQM_TAKE(ctx, offset, n, xf, cx) 0
#define HQM_BIND(pass, group, bg) ((void) 0)
#endif
#if HQM
// Masks at HIGH (before render_webgpu_draw_shape).
struct HqmMask;
static const struct HqmMask* hqm_now = NULL;   // what cuts the content painted now
static int hqm_collecting = 0;                 // the masker's draws are being collected
static u32 hqm_base = 0;                       // clip levels parked by the passes around the open one
static WGPUBindGroupLayout hqm_bgl = NULL;
static void hqm_init(WebGPURenderContext* ctx);
static void hqm_bind_none(WebGPURenderContext* ctx);
static void hqm_replay(WebGPURenderContext* ctx);
#endif
// Reflect / repeat gradients: Flash uses the gradient matrix's translation
// scaled by 255/256 (shape-local; the law fits every spread cell of the probe
// pixel-exact, from 0.03 to 40 ramp entries, and gradients/gradients' reflect
// field: +1.52 entries). inv_mats maps local -> [0,1]^2 with the gradient
// origin at 0.5, so the shift is (0.5 - M * 0) / 256. Pad fills: no term.
#define LOWQ_SPREAD_FIX \
"    if (spread_mode != 0u) {\n" \
"      let lq_c = inv_mats[out.v_style_id][3].xy;\n" \
"      inv_pos = vec4f(inv_pos.xy + (vec2f(0.5) - lq_c) / 256.0, inv_pos.zw);\n" \
"    }\n"

// Flash's sampler for bitmaps, at both qualities: bitmap fills (0x40 to 0x43)
// and AVM2 Bitmap objects. Fitted on FP32 captures (SWFRecomp-CC-history:
// SWFRecompDocs/plans/session31-fanout-reports/w3-local-oracles/minified-bitmap/;
// fixtures regression/avm2_minified_bitmap_*, avm1_minified_bitmap_timeline_high,
// avm2_bitmap_objects_*; enlarged fills: session33-fanout-reports, wave-3-captures/morph
// and w4-enlarged-bitmap-report.md; fixtures regression/avm*_enlarged_bitmap_*).
// - (A, C) and (B, D) = texels stepped per device px along x and y, for u and
//   v; wu = hypot(A, C), wv = hypot(B, D). Level = floor(log2(min(wu, wv))),
//   0 when enlarged, capped by how often both sizes halve evenly (bitmap_mip_cap).
// - Mip texel = floor(sum of 2 x 2 texels / 4) per channel, level by level;
//   built at upload (bitmap_write_mips).
// - LOW, and unsmoothed bitmaps at HIGH: the nearest texel of the level. HIGH
//   smoothed: bilinear inside the level, shrunk or enlarged, in whole numbers
//   (bilinear_flash). The weights f and g are the top 8 fraction bits of the position,
//   cut. Flash has two formulas and they round differently: inside the bitmap a lerp
//   along each row and one between the rows, each cut to 8 bits; near its border four
//   weights in 1/256, three cut and the fourth the rest of 256. A clamped fill takes the
//   first one for four pixels at a time, where all four samples lie in [1, size - 1);
//   the pixels before such a group go one by one (bilinear_walk, which counts them from
//   where the row enters that region). Repeating fills: always the first one; Flash
//   leaves it for a few pixels at the seam, at most 2 levels apart.
// - The origin is the object's translation as the display list snapped it: whole
//   px at LOW, 1/4 px at HIGH, level by level.
// - Each step (texels per px) is rounded to 16.16 at full size, then divided by
//   2^level and truncated toward zero. That step multiplies the absolute px
//   position, the exact one the origin. This decides which texel an exact tie
//   reads, so the fragment stage works in 16.16 integers:
//   u = step * (px + 0.5 - origin) + base.
// - The sample is the pixel centre moved by (wu - |A| - |C|) / 2 texels in u and
//   likewise in v; by (wu - ||A| - |C||) / 2 where A and C are both negative (the
//   200-degree cells of avm2_turned_bitmap_*). That is 0 for an axis-aligned bitmap.
// - Edge rules of Bitmap objects: see BITMAP_OBJ_FNS.
// This path serves draws whose slot.z has bit 8: every fill, and every Bitmap object
// that is not copied 1:1 (draw_bitmap_object). Video keeps slot.z = 0 (no capture).
// Kill switch: SWF_BITMAP_MIP=0.
// LOW: bits 20 to 27 of a solid fill's style word = 256 - the level of its pixel, of 256
// ("advanced" text, lowq_scan_advanced). v_mip_size is free for solid fills.
#if MSAA_SAMPLES == 1
#define LOWQ_LOST_VS "    out.v_mip_size = vec2u((in.style.x >> 20u) & 0xFFu, 0u);\n"
#define LOWQ_LOST_FS "  if (ftype == 0x00u && in.v_mip_size.x != 0u) { color.a *= f32(256u - in.v_mip_size.x - select(0u, 1u, in.v_mip_size.x <= 128u)) / 255.0; }\n"
#else
#define LOWQ_LOST_VS ""
#define LOWQ_LOST_FS ""
#endif
#if MSAA_SAMPLES == 1
#define BITMAP_MIP_BIAS "0.0"
#else
// In 1/65536 texel. Fitted on one cell of ties (avm2_minified_bitmap_timeline_high,
// 0x42 at .45 px), which accepts 1.2 to 1.8; every other capture is indifferent.
#define BITMAP_MIP_BIAS "1.5"
#endif
#define BITMAP_MIP_SNAP_FN \
"fn mip_snap(s: vec2f) -> vec2f {\n" \
"  let r = round(s);\n" \
"  return select(s, r, abs(s - r) <= abs(s) * 3e-7);\n" \
"}\n"
#define BITMAP_MIP_VS \
"    let mip_wh = stage_transform.matrix[2].xy;\n" \
/* A perspective transform (AVM2 rotationX / Y) is not affine: plain samplers. */ \
"    if (mip_wh.x > 0.0 && (slot.z & 0x100u) != 0u && transform[0].w == 0.0 && transform[1].w == 0.0) {\n" \
"      let im = inv_mats[style_upper];\n" \
"      let sm = stage_transform.matrix;\n" \
"      let ax = vec2f((sm[0].x * transform[0].x + sm[1].x * transform[0].y) * mip_wh.x, -(sm[0].y * transform[0].x + sm[1].y * transform[0].y) * mip_wh.y) * 0.5;\n" \
"      let ay = vec2f((sm[0].x * transform[1].x + sm[1].x * transform[1].y) * mip_wh.x, -(sm[0].y * transform[1].x + sm[1].y * transform[1].y) * mip_wh.y) * 0.5;\n" \
"      let md = ax.x * ay.y - ay.x * ax.y;\n" \
"      let mi = im[0].x * im[1].y - im[1].x * im[0].y;\n" \
"      if (abs(md) > 1e-12 && mi != 0.0) {\n" \
"        let jx = (im[0].xy * ay.y - im[1].xy * ax.y) / md;\n" \
"        let jy = (im[1].xy * ax.x - im[0].xy * ay.x) / md;\n" \
"        let wmin = min(length(vec2f(jx.x, jy.x)), length(vec2f(jx.y, jy.y))) * 1.0001;\n" \
"        let reach = (abs(jx) * mip_wh.x + abs(jy) * mip_wh.y) * 2.0 + abs(im[3].xy);\n" \
"        if (max(reach.x, reach.y) < 32000.0) {\n" \
"          let lv = min(u32(max(floor(log2(wmin)), 0.0)), slot.z & 0xFu);\n" \
/* Device px per texel along u and v, in 1/80 of a 16.16 unit: placement and \
   twip-scaled fill matrices are whole there, so f32 noise is snapped away. */ \
"          let su = mip_snap((ax * im[1].y - ay * im[0].y) / mi * 5242880.0);\n" \
"          let sv = mip_snap((ay * im[0].x - ax * im[1].x) / mi * 5242880.0);\n" \
"          let sd = su.x * sv.y - sv.x * su.y;\n" \
"          if (sd != 0.0 && max(max(abs(su.x), abs(su.y)), max(abs(sv.x), abs(sv.y))) < 1.0e9) {\n" \
"            let o4 = sm * vec4f(transform[3].xy, 0.0, 1.0);\n" \
"            let o = vec2f(o4.x * 0.5 + 0.5, 0.5 - o4.y * 0.5) * mip_wh;\n" \
"            let o16 = round(o * 16.0);\n" \
"            let ex = vec2f(sv.y, -su.y) / sd * 343597383680.0;\n" \
"            let ey = vec2f(-sv.x, su.x) / sd * 343597383680.0;\n" \
"            let fx = vec2i(round(ex)); let fy = vec2i(round(ey));\n" \
/* rx = ex - fx and ry = ey - fy, exact: the i32 products wrap at 2^32, which \
   leaves the small remainder of (rounded inverse * matrix - 80 * 2^32). An f32 \
   difference is off by several units after the origin multiplies it. */ \
"            let iu = vec2i(round(su)); let iv = vec2i(round(sv));\n" \
"            let du = su - round(su); let dv = sv - round(sv);\n" \
"            let ru = vec2f(fx * iu.x + fy * iu.y) + vec2f(fx) * du.x + vec2f(fy) * du.y;\n" \
"            let rv = vec2f(fx * iv.x + fy * iv.y) + vec2f(fx) * dv.x + vec2f(fy) * dv.y;\n" \
"            let rx = -(ru * ex.x + rv * ex.y) / 343597383680.0;\n" \
"            let ry = -(ru * ey.x + rv * ey.y) / 343597383680.0;\n" \
/* The step inside the level; i32 division truncates toward zero, as Flash does. */ \
"            let ki = i32(1u << lv); let k = f32(ki);\n" \
"            let lx = fx / ki; let ly = fy / ki;\n" \
"            let ww = vec2f(length(vec2f(ex.x, ey.x)), length(vec2f(ex.y, ey.y)));\n" \
"            let off = select(abs(ex) + abs(ey), abs(abs(ex) - abs(ey)), (ex < vec2f(0.0)) & (ey < vec2f(0.0)));\n" \
"            let base = (im[3].xy * 65536.0 + (ww - off) * 0.5\n" \
"                      - ((rx + vec2f(fx - lx * ki)) * o16.x + (ry + vec2f(fy - ly * ki)) * o16.y) / 16.0) / k + " BITMAP_MIP_BIAS ";\n" \
"            out.v_mip_step = vec4i(lx, ly);\n" \
"            out.v_mip_base = vec4i(vec2i(o16), vec2i(round(base)));\n" \
"            out.v_mip_size = sizes.xy >> vec2u(lv);\n" \
"            out.v_style_type = out.v_style_type | 0x200u | (lv << 10u) | ((slot.z & 0xFC00u) << 8u);\n" \
"          }\n" \
"        }\n" \
"      }\n" \
"    }\n"
#if MSAA_SAMPLES != 1
#define BITMAP_MIP_SMOOTH "(style & 2u) == 0u"
#define HQ_REPEAT_FN \
"fn hq_repeat_bilinear(pool: u32, xy: vec2f, ratio: vec2f, layer: i32) -> vec4f {\n" \
"  let bd = max(round(ratio * vec2f(pool_dims(pool))), vec2f(1.0));\n" \
"  let p = xy * bd - vec2f(0.5); let f = p - floor(p);\n" \
"  let t0 = floor(p) - floor(floor(p) / bd) * bd;\n" \
"  let t1 = select(t0 + vec2f(1.0), vec2f(0.0), t0 + vec2f(1.0) >= bd);\n" \
"  return bilinear_cut(pool, vec2i(t0), vec2i(t1), f, layer, 0u);\n" \
"}\n"
// A magnified repeating fill (0x40) wraps at the tile seam and is cut to 8 bits
// (regression/avm2_bitmap_paint_snap, FP32).
#define HQ_REPEAT_FS "      color = hq_repeat_bilinear(in.v_style_id >> 16u, in.v_args.xy, bm_ratio, i32(in.v_style_id & 0xFFFFu));\n"
#define HQ_CLAMP_FS "      color = sample_bitmap(in.v_style_id >> 16u, uv, i32(in.v_style_id & 0xFFFFu), true);\n"
#else
#define BITMAP_MIP_SMOOTH "false"
#define HQ_REPEAT_FN ""
// Flash LOW never smooths, enlarged or not (regression/avm2_bitmap_objects_low).
// Bit 14: a smoothed quad, at LOW only the turned (3D) Bitmap, still filtered; no
// LOW capture of one exists.
#define HQ_REPEAT_FS \
"      color = bitmap_nearest_repeat(in.v_style_id >> 16u, in.v_args.xy, bm_ratio, i32(in.v_style_id & 0xFFFFu));\n"
#define HQ_CLAMP_FS \
"      if ((in.v_style_type & 0x4000u) != 0u) { color = sample_bitmap(in.v_style_id >> 16u, uv, i32(in.v_style_id & 0xFFFFu), true); }\n" \
"      else { color = bitmap_nearest_clamp(in.v_style_id >> 16u, uv, i32(in.v_style_id & 0xFFFFu)); }\n"
#endif
// Edge rules of Bitmap objects at HIGH, on top of the sampler. Mip word (slot.z) bits,
// set by render_webgpu_draw_bitmap_object; v_style_type carries them 8 bits higher.
// Exact on FP32 captures (regression/avm2_turned_bitmap_*, avm1_loaded_image_*,
// avm1_attach_bitmap_*, avm2_bitmap_objects_*).
// - COVER: a turned bitmap. The four corners round to 1/4 px and coverage counts 4 x 4
//   points per pixel, at x + (k + 1/2) / 4 and y + j / 4. The quad is drawn larger and
//   the shader does the counting, because 4 MSAA samples give a quarter of the levels.
// - BLACK: with COVER, a pixel not wholly covered is black (unsmoothed attachBitmap).
// - OUTSIDE: a sample outside the bitmap is black (the same, not turned: a pixel centre
//   exactly on the left or top edge).
// - A shrunk, smoothed bitmap does not blend where one of the two texels is the first
//   or lies past the last. POINT (attachBitmap): Flash takes the upper left texel of
//   the four. MEAN (AVM2 Bitmap): the mean over the pixel's area, measured from there.
#define BITMAP_OBJ_COVER   0x0400u
#define BITMAP_OBJ_BLACK   0x0800u
#define BITMAP_OBJ_OUTSIDE 0x1000u
#define BITMAP_OBJ_POINT   0x2000u
#define BITMAP_OBJ_MEAN    0x4000u
#if MSAA_SAMPLES != 1
// v_args = corners 1 and 3 (px); corner 0 is v_mip_base.xy (1/16 px); corner 2 is
// corner 1 + 3 - 0 plus the small difference in the upper half of v_mip_size (1/4 px).
#define BITMAP_OBJ_VS \
"    if ((out.v_style_type & 0x40000u) != 0u) {\n" \
"      let om = stage_transform.matrix * transform; let ow = stage_transform.matrix[2].xy;\n" \
"      let im = inv_mats[style_upper];\n" \
"      let p0 = -im[3].xy / vec2f(im[0].x, im[1].y); let p2 = (content - im[3].xy) / vec2f(im[0].x, im[1].y);\n" \
"      let oa = vec4f(p0, p2.x, p0.y); let ob = vec4f(p2, p0.x, p2.y);\n" \
"      let c0 = obj_corner(om, ow, oa.xy); let c1 = obj_corner(om, ow, oa.zw);\n" \
"      let c2 = obj_corner(om, ow, ob.xy); let c3 = obj_corner(om, ow, ob.zw);\n" \
"      out.v_args = vec4f(c1, c3);\n" \
"      out.v_mip_size = out.v_mip_size | (vec2u(clamp((c2 - c1 - c3 + c0) * 4.0 + 8.0, vec2f(0.0), vec2f(15.0))) << vec2u(16u));\n" \
/* No integer path, so nothing counts: back to the bitmap's own edges. */ \
"    } else if ((slot.z & 0x400u) != 0u) {\n" \
"      let im = inv_mats[style_upper]; let t = clamp(inv_pos.xy, vec2f(0.0), content);\n" \
"      out.position = stage_transform.matrix * transform * vec4f((t - im[3].xy) / vec2f(im[0].x, im[1].y), 0.0, 1.0);\n" \
"      out.v_args = vec4f(t / padded, out.v_args.zw);\n" \
"    }\n"
#define BITMAP_OBJ_CORNER_FN \
"fn obj_corner(m: mat4x4f, wh: vec2f, p: vec2f) -> vec2f {\n" \
"  let o = m * vec4f(p, 0.0, 1.0);\n" \
"  return floor(vec2f(o.x * 0.5 + 0.5, 0.5 - o.y * 0.5) * wh * 4.0 + 0.5) * 0.25;\n" \
"}\n"
#define BITMAP_OBJ_FNS \
"fn obj_cover(in: FragmentInput) -> f32 {\n" \
"  let px = floor(in.position.xy);\n" \
"  let c0 = floor(vec2f(in.v_mip_base.xy) * 0.25 + 0.5) * 0.25;\n" \
"  let c1 = round(in.v_args.xy * 4.0) * 0.25; let c3 = round(in.v_args.zw * 4.0) * 0.25;\n" \
"  let c2 = c1 + c3 - c0 + (vec2f(in.v_mip_size >> vec2u(16u)) - 8.0) * 0.25;\n" \
"  var c = array<vec2f, 5>(c0 - px, c1 - px, c2 - px, c3 - px, c0 - px);\n" \
"  var n = 0.0;\n" \
"  for (var j = 0; j < 4; j++) {\n" \
"    let y = f32(j) * 0.25; var l = 1e9; var r = -1e9;\n" \
"    for (var i = 0; i < 4; i++) {\n" \
"      var a = c[i]; var b = c[i + 1];\n" \
"      if (a.y > b.y) { let t = a; a = b; b = t; }\n" \
"      if (a.y <= y && y < b.y) { let x = a.x + (y - a.y) * (b.x - a.x) / (b.y - a.y); l = min(l, x); r = max(r, x); }\n" \
"    }\n" \
"    n += max(clamp(ceil(r * 4.0 - 0.5), 0.0, 4.0) - clamp(ceil(l * 4.0 - 0.5), 0.0, 4.0), 0.0);\n" \
"  }\n" \
"  return n / 16.0;\n" \
"}\n" \
"fn obj_border(in: FragmentInput, w: vec2i, n: vec2i, pool: u32, layer: i32, lv: u32) -> vec4f {\n" \
"  let i = w >> vec2u(16u);\n" \
"  if ((in.v_style_type & 0x200000u) != 0u) { return pool_texel_lv(pool, clamp(i, vec2i(0), n - vec2i(1)), layer, lv); }\n" \
"  let s = vec2f(abs(in.v_mip_step.xy) + abs(in.v_mip_step.zw)) / 65536.0;\n" \
"  let f = vec2f(w & vec2i(65535)) / 65536.0; var c = vec4f(0.0);\n" \
"  for (var y = 0; y < 4; y++) {\n" \
"    let hy = max(min(f32(y) + 1.0, f.y + s.y) - max(f32(y), f.y), 0.0);\n" \
"    for (var x = 0; x < 4; x++) {\n" \
"      let hx = max(min(f32(x) + 1.0, f.x + s.x) - max(f32(x), f.x), 0.0);\n" \
"      if (hx * hy > 0.0) { c += pool_texel_lv(pool, clamp(i + vec2i(x, y), vec2i(0), n - vec2i(1)), layer, lv) * hx * hy; }\n" \
"    }\n" \
"  }\n" \
"  return floor(c / (s.x * s.y) * 255.0 + 0.01) / 255.0;\n" \
"}\n"
#define BITMAP_OBJ_FS \
"  var cover = 1.0;\n" \
"  if ((in.v_style_type & 0x40200u) == 0x40200u) {\n" \
"    cover = obj_cover(in);\n" \
"    if (cover <= 0.0) { discard; }\n" \
"  }\n"
#define BITMAP_OBJ_BLACK_FS "  if (cover < 1.0 && (in.v_style_type & 0x80000u) != 0u) { color = vec4f(0.0, 0.0, 0.0, 1.0); }\n"
// Flash cuts the blend to 8 bits, the GPU rounds it.
#define BITMAP_OBJ_OUT "  if (cover < 1.0) { color = color * cover - vec4f(vec3f(0.47 / 255.0), 0.0); }\n"
#else   // LOW: the scan converts the outline (draw_bitmap_quad), nothing is smoothed
#define BITMAP_OBJ_VS ""
#define BITMAP_OBJ_CORNER_FN ""
#define BITMAP_OBJ_FNS "fn obj_border(in: FragmentInput, w: vec2i, n: vec2i, pool: u32, layer: i32, lv: u32) -> vec4f { return vec4f(0.0); }\n"
#define BITMAP_OBJ_FS ""
#define BITMAP_OBJ_BLACK_FS ""
#define BITMAP_OBJ_OUT ""
#endif
#define BITMAP_MIP_FNS \
"fn bilinear_cut(pool: u32, i0: vec2i, i1: vec2i, f: vec2f, layer: i32, lv: u32) -> vec4f {\n" \
"  let a = vec4u(pool_texel_lv(pool, i0, layer, lv) * 255.0 + 0.5); let b = vec4u(pool_texel_lv(pool, vec2i(i1.x, i0.y), layer, lv) * 255.0 + 0.5);\n" \
"  let c = vec4u(pool_texel_lv(pool, vec2i(i0.x, i1.y), layer, lv) * 255.0 + 0.5); let d = vec4u(pool_texel_lv(pool, i1, layer, lv) * 255.0 + 0.5);\n" \
"  let k = min(vec2u(f * 256.0), vec2u(255u)); let j = 256u - k;\n" \
"  return vec4f((((a * j.x + b * k.x) >> vec4u(8u)) * j.y + ((c * j.x + d * k.x) >> vec4u(8u)) * k.y) >> vec4u(8u)) / 255.0;\n" \
"}\n" \
HQ_REPEAT_FN \
"fn level_at(pool: u32, ij: vec2i, layer: i32, lv: u32) -> vec4u {\n" \
"  return vec4u(round(pool_texel_lv(pool, ij, layer, lv) * 255.0));\n" \
"}\n" \
"fn bilinear_walk(w: vec2i, st: vec4i, n: vec2i, rep: bool) -> bool {\n" \
"  if (rep) { return true; }\n" \
"  let hi = (n - vec2i(1)) * 65536 - vec2i(1);\n" \
"  if (any(w < vec2i(65536)) || any(w > hi)) { return false; }\n" \
"  var m = 1 << 20;\n" \
"  if (st.x != 0) { m = min(m, select((hi.x - w.x) / -st.x, (w.x - 65536) / st.x, st.x > 0)); }\n" \
"  if (st.y != 0) { m = min(m, select((hi.y - w.y) / -st.y, (w.y - 65536) / st.y, st.y > 0)); }\n" \
"  let e = w + st.xy * (3 - (m & 3));\n" \
"  return all(e >= vec2i(65536)) && all(e <= hi);\n" \
"}\n" \
"fn bilinear_flash(pool: u32, i0: vec2i, i1: vec2i, w: vec2i, walk: bool, layer: i32, lv: u32) -> vec4f {\n" \
"  let a = level_at(pool, i0, layer, lv); let b = level_at(pool, vec2i(i1.x, i0.y), layer, lv);\n" \
"  let c = level_at(pool, vec2i(i0.x, i1.y), layer, lv); let d = level_at(pool, i1, layer, lv);\n" \
"  let f = vec2u((w >> vec2u(8u)) & vec2i(255)); let g = vec2u(256u) - f;\n" \
"  var o = vec4u(0u);\n" \
"  if (walk) { o = (((a * g.x + b * f.x) >> vec4u(8u)) * g.y + ((c * g.x + d * f.x) >> vec4u(8u)) * f.y) >> vec4u(8u); }\n" \
"  else {\n" \
"    let wa = (g.x * g.y) >> 8u; let wb = (f.x * g.y) >> 8u; let wc = (g.x * f.y) >> 8u;\n" \
"    o = (a * wa + b * wb + c * wc + d * (256u - wa - wb - wc)) >> vec4u(8u);\n" \
"  }\n" \
"  return vec4f(o) / 255.0;\n" \
"}\n" \
"fn mip_index(i: vec2i, n: vec2i, rep: bool) -> vec2i {\n" \
"  if (rep) { return ((i % n) + n) % n; }\n" \
"  return clamp(i, vec2i(0), n - vec2i(1));\n" \
"}\n" \
BITMAP_OBJ_FNS \
"fn mip_sample(in: FragmentInput) -> vec4f {\n" \
"  let style = in.v_style_type; let pool = in.v_style_id >> 16u; let layer = i32(in.v_style_id & 0xFFFFu);\n" \
"  let lv = (style >> 10u) & 15u; let n = max(vec2i(in.v_mip_size & vec2u(0xFFFFu)), vec2i(1)); let rep = (style & 1u) == 0u;\n" \
"  let q = vec2i(floor(in.position.xy)) * 16 + vec2i(8) - in.v_mip_base.xy;\n" \
"  let qi = q >> vec2u(4u); let qf = q & vec2i(15);\n" \
"  let u = in.v_mip_step.xy * qi.x + in.v_mip_step.zw * qi.y + ((in.v_mip_step.xy * qf.x + in.v_mip_step.zw * qf.y) >> vec2u(4u)) + in.v_mip_base.zw;\n" \
"  if (" BITMAP_MIP_SMOOTH ") {\n" \
"    let w = u - vec2i(32768); let i = w >> vec2u(16u);\n" \
"    if ((style & 0x600000u) != 0u && (any(i <= vec2i(0)) || any(i >= n - vec2i(1)))) { return obj_border(in, w, n, pool, layer, lv); }\n" \
"    return bilinear_flash(pool, mip_index(i, n, rep), mip_index(i + vec2i(1), n, rep), w, bilinear_walk(w, in.v_mip_step, n, rep), layer, lv);\n" \
"  }\n" \
"  let t = u >> vec2u(16u);\n" \
"  if ((style & 0x100000u) != 0u && (any(t < vec2i(0)) || any(t >= n))) { return vec4f(0.0, 0.0, 0.0, 1.0); }\n" \
"  return pool_texel_lv(pool, mip_index(t, n, rep), layer, lv);\n" \
"}\n"
#define BITMAP_MIP_FS "  if ((in.v_style_type & 0x200u) != 0u) { color = mip_sample(in); } else\n"

// The walk of a linear ramp along a span (gradient_ramp.h gradient_walk_init has the
// rule), for the pixel rects of the LOW and HIGH scans: there the first vertex of
// both triangles is the rect's top-left corner, so a flat varying knows where the
// span starts. v_mip_step = the inverse's two steps to the right and down (f32
// bits), the span's first px and the translation, in 1/32768 entry; v_mip_size.y =
// 1 marks it. The forward matrix rides in the free z and w of inv_mats
// (grad_forward): entry vectors in columns 0 and 1, the middle in column 3.
// Triangles that no scan made keep the estimate of grad_tie.
// Radial and focal ramps (v_mip_size.y = 2) need no span, only the inverse
// (gradient_radial_at): v_mip_step = its a to d, v_mip_base.xy = its translation, in
// entries, all f32 bits. An interpolated position is too coarse for the ties.
// At HIGH a rect starts where the mixture of the 16 sub-pixels changes, so inside
// a slanted edge the walk starts up to a few px late.
#if MSAA_SAMPLES == 1
#define GRAD_WALK_RECT "0x1000u"
#define GRAD_WALK_SNAP " + sm[2].w * (ceil(oo - 0.5) - oo)"
#else
#define GRAD_WALK_RECT "0x80000u"
#define GRAD_WALK_SNAP ""
#endif
#define GRAD_WALK_VS_FN \
"fn gw_snap(v: vec2f, k: f32) -> vec2f { let r = round(v * k) / k; return select(v, r, abs(v - r) < vec2f(2e-4)); }\n"
#define GRAD_WALK_VS \
"    let gw_wh = stage_transform.matrix[2].xy;\n" \
"    if ((out.v_style_type != 0x10u || (in.style.x & " GRAD_WALK_RECT ") != 0u) && gw_wh.x > 0.0 && transform[0].w == 0.0 && transform[1].w == 0.0) {\n" \
"      let sm = stage_transform.matrix; let gm = inv_mats[out.v_style_id];\n" \
"      let s = gw_snap(vec2f(sm[0].x, -sm[1].y) * gw_wh * 10.0, 1024.0);\n" \
"      let o = gw_snap((vec2f(sm[3].x, -sm[3].y) + 1.0) * gw_wh * 0.5, 64.0);\n" \
"      let gx = (transform[0].xy * gm[0].z + transform[1].xy * gm[0].w) * s * 0.05;\n" \
"      let gy = (transform[0].xy * gm[1].z + transform[1].xy * gm[1].w) * s * 0.05;\n" \
"      let gt = round(gm[3].zw) * select(0.99609375, 1.0, spread_mode == 0u);\n" \
"      let oo = transform[3].xy * s / 20.0 + o;\n" \
"      let t = round(((transform[0].xy * gt.x + transform[1].xy * gt.y + transform[3].xy) * s / 20.0 + o" GRAD_WALK_SNAP ") * 256.0) / 256.0;\n" \
"      let gd = gx.x * gy.y - gx.y * gy.x;\n" \
"      if (gd != 0.0 && out.v_style_type != 0x10u) {\n" \
"        let im = vec4f(gy.y, -gx.y, -gy.x, gx.x) / gd;\n" \
"        out.v_mip_step = bitcast<vec4i>(im);\n" \
"        out.v_mip_base = vec4i(bitcast<vec2i>(vec2f(gy.x * t.y - gy.y * t.x, gx.y * t.x - gx.x * t.y) / gd), vec2i(0));\n" \
"        out.v_mip_size = vec2u(0u, 2u);\n" \
"      } else if (gd != 0.0) {\n" \
"        let ia = gy.y / gd; let ic = -gy.x / gd;\n" \
"        let it = -(ia * t.x + ic * t.y);\n" \
"        if (abs(it) + (abs(ia) * gw_wh.x + abs(ic) * gw_wh.y) * 2.0 < 60000.0) {\n" \
"          let x0 = i32(floor((out.position.x / out.position.w * 0.5 + 0.5) * gw_wh.x + 0.5));\n" \
"          out.v_mip_step = vec4i(bitcast<i32>(round(ia * 8388608.0) / 256.0), bitcast<i32>(round(ic * 8388608.0) / 256.0), x0, i32(round(it * 32768.0)) + 4194304);\n" \
"          out.v_mip_size = vec2u(0u, 1u);\n" \
"        }\n" \
"      }\n" \
"    }\n"
// ia * x0 + ic * y in whole numbers and fractions apart, because f32 cannot hold it;
// rounded half away from zero.
#define GRAD_WALK_FN \
"fn walk_t(w: vec4i, px: vec2i, mode: f32) -> f32 {\n" \
"  let a = bitcast<f32>(w.x); let c = bitcast<f32>(w.y);\n" \
"  let ai = floor(a); let ci = floor(c);\n" \
"  let k = px.x - w.z; let x0 = w.z + (k & -256);\n" \
"  let f = (a - ai) * f32(x0) + (c - ci) * f32(px.y);\n" \
"  let r = i32(ai) * x0 + i32(ci) * px.y + i32(floor(f));\n" \
"  let q = fract(f);\n" \
"  let up = q > 0.5 || (q == 0.5 && r >= 0);\n" \
"  let u = r + select(0, 1, up) + w.w + i32(ai) * (k & 255);\n" \
"  return spread_index(f32(u >> 15u), mode);\n" \
"}\n" \
"fn radial_pos(args: vec2f, m: vec4i, t: vec2i, how: u32, px: vec2f) -> vec2f {\n" \
"  if (how != 2u) { return args * 512.0 - 256.0; }\n" \
"  let g = bitcast<vec4f>(m);\n" \
"  return 2.0 * (g.xy * px.x + g.zw * px.y + bitcast<vec2f>(t));\n" \
"}\n"

// quality=LOW: a translucent ramp entry painted into a filtered object's own
// bitmap is premultiplied as c * (a + 1) >> 8 (Flash Player 32,
// visual/filters/bevel*: a white -> black radial ramp with alpha 0 -> 255). The
// blend unit computes round(c * a / 255) from 8-bit c, so the fragment stage
// hands it the c that lands on Flash's level. Style bit 0x40000 marks a fill of a
// filter surface (lowq_scan_style); a ramp painted straight on the stage is left alone.
#if MSAA_SAMPLES == 1
#define LOWQ_PREMUL_VS "    if ((in.style.x & 0x40000u) != 0u) { out.v_style_type = out.v_style_type | 0x800u; }\n"
#define LOWQ_PREMUL_FS \
"  if ((in.v_style_type & 0xF0u) == 0x10u && (in.v_style_type & 0x800u) != 0u && color.a > 0.0) {\n" \
"    let a = max(u32(round(color.a * 255.0)), 1u);\n" \
"    let q = (vec3u(round(color.rgb * 255.0)) * (a + 1u)) >> vec3u(8u);\n" \
"    color = vec4f(vec3f((q * 255u + a / 2u) / a) / 255.0, color.a);\n" \
"  }\n"
#else
#define LOWQ_PREMUL_VS ""
#define LOWQ_PREMUL_FS ""
#endif

static const char* vertex_wgsl =
"@group(0) @binding(0) var<storage, read> transforms: array<mat4x4f>;\n"
"@group(0) @binding(1) var<storage, read> colors: array<vec4f>;\n"
"@group(0) @binding(2) var<storage, read> inv_mats: array<mat4x4f>;\n"
// bitmap_sizes: 4 u32 per texture-array layer — {content_w, content_h,
// padded_w, padded_h}. `content` is the bitmap's OWN size (the repeat period,
// per Ruffle's swf_bitmap_to_gl_matrix, render/src/tessellator.rs:356-383);
// `padded` is the shared layer size, which is the max over every bitmap in the
// movie and so is generally LARGER. Tiling on `padded` is what left transparent
// gaps in from_shumway/acid/acid-bitmap-fill.
"@group(0) @binding(3) var<storage, read> bitmap_sizes: array<vec4u>;\n"
HQS_DATA
"\n"
"struct StageTransform { matrix: mat4x4f };\n"
"@group(1) @binding(0) var<uniform> stage_transform: StageTransform;\n"
"\n"
"struct TransformID { id: u32 };\n"
"@group(1) @binding(1) var<uniform> current_transform: TransformID;\n"
"\n"
"struct VertexInput {\n"
"  @location(0) position: vec2f,\n"
"  @location(1) style: vec2u,\n"
"};\n"
"struct VertexOutput {\n"
"  @builtin(position) position: vec4f,\n"
"  @location(0) @interpolate(flat) v_style_type: u32,\n"
"  @location(1) @interpolate(flat) v_style_id: u32,\n"
"  @location(2) v_args: vec4f,\n"
"  @location(3) @interpolate(flat) v_cxform_id: u32,\n"
"  @location(4) @interpolate(flat) v_mip_step: vec4i,\n"
"  @location(5) @interpolate(flat) v_mip_base: vec4i,\n"
"  @location(6) @interpolate(flat) v_mip_size: vec2u,\n"
HQS_IO
"};\n"
"\n"
BITMAP_MIP_SNAP_FN
BITMAP_OBJ_CORNER_FN
GRAD_WALK_VS_FN
"@vertex\n"
"fn vs_main(in: VertexInput, @builtin(instance_index) instance_id: u32) -> VertexOutput {\n"
"  var out: VertexOutput;\n"
"  let transform_id = instance_id & 0xFFFFu;\n"
"  let cxform_id = instance_id >> 16u;\n"
"  let transform = transforms[transform_id];\n"
"  var pos = vec4f(in.position, 0.0, 1.0);\n"
HQS_VS_HEAD
"  let spread_mode = (in.style.x >> 8u) & 0x3u;\n"
"  out.v_style_type = in.style.x & 0xFFu;\n"
"  out.v_style_id = " HQS_STYLE_Y " & 0xFFFFu;\n"
"  let style_upper = (" HQS_STYLE_Y " >> 16u) & 0xFFFFu;\n"
LOWQ_VS_POSITION
"  if (out.v_style_type == 0x00u) {\n"
"    out.v_args = colors[out.v_style_id];\n"
LOWQ_LOST_VS
"  } else if ((out.v_style_type & 0xF0u) == 0x10u) {\n"
"    var inv_pos = inv_mats[out.v_style_id] * " LOWQ_PAINT_POS ";\n"
LOWQ_SPREAD_FIX
// Flash steps a linear ramp along a scanline in fixed point and cuts the step.
// Off the scans' rects (GRAD_WALK_VS) the span is not known: there
// a position exactly between two entries reads the upper one only when the
// step (entries per device px) is a round binary number: 2^-12 is as fine as
// f32 can tell. Bit 2 of v_args.w = "reads the lower one" (linear_t).
"    let grad_step = (inv_mats[out.v_style_id] * vec4f(grad_dx, 0.0, 0.0)).x * 1048576.0;\n"
"    let grad_tie = select(4.0, 0.0, abs(grad_step - round(grad_step)) < 0.03);\n"
"    var focal_z = 0.0;\n"
"    if (out.v_style_type == 0x13u) {\n"
"      focal_z = clamp((f32(style_upper) - 32768.0) / 16384.0, -0.9765625, 0.9765625);\n"
"    }\n"
"    out.v_args = vec4f(inv_pos.xy, focal_z, f32(spread_mode) + grad_tie);\n"
GRAD_WALK_VS
LOWQ_PREMUL_VS
"  } else if ((out.v_style_type & 0xF0u) == 0x40u) {\n"
"    let inv_pos = inv_mats[style_upper] * " LOWQ_BMP_POS ";\n"
"    let sizes = bitmap_sizes[out.v_style_id * 2u];\n"
"    let slot = bitmap_sizes[out.v_style_id * 2u + 1u];\n"
"    let content = vec2f(f32(sizes.x), f32(sizes.y));\n"
"    let padded = vec2f(f32(sizes.z), f32(sizes.w));\n"
// The vertex carries a bitmap SLOT (static bitmap index, or a per-frame
// dynamic slot); the second vec4u of its table entry says which texture POOL
// holds it and at which layer (see "Bitmap texture pools" in the C code).
// Re-pack that as pool<<16 | layer for the fragment stage.
"    out.v_style_id = (slot.y & 0xFFFFu) | ((slot.x & 0xFFu) << 16u);\n"
// Style-word bit 11 (dynamic beginBitmapFill, clipped): clamp the fill to the
// bitmap's own content instead of reading the rest of the pool layer, which a
// previous frame may have written. Forwarded as bit 8 of v_style_type; the
// fragment stage compares the fill type on the low byte only.
"    out.v_style_type = out.v_style_type | ((in.style.x >> 3u) & 0x100u) | ((in.style.x << 2u) & 0x4000u);\n"
BITMAP_MIP_VS
// Repeating fills (0x40/0x42) tile on the bitmap's own size: v_args.xy is the
// position in TILE units, v_args.zw scales one tile back into layer UV. The
// clipped arm (0x41/0x43) keeps the old expression character-for-character so
// the patch is provably a no-op for every non-repeating bitmap fill.
"    if ((out.v_style_type & 0x1u) == 0u) {\n"
"      out.v_args = vec4f(inv_pos.x / content.x, inv_pos.y / content.y, content.x / padded.x, content.y / padded.y);\n"
"    } else if ((out.v_style_type & 0x100u) != 0u) {\n"
"      out.v_args = vec4f(inv_pos.x / padded.x, inv_pos.y / padded.y, content.x / padded.x, content.y / padded.y);\n"
"    } else {\n"
"      out.v_args = vec4f(inv_pos.x / padded.x, inv_pos.y / padded.y, 1.0, 1.0);\n"
"    }\n"
BITMAP_OBJ_VS
"  } else {\n"
"    out.v_args = vec4f(0.0);\n"
"  }\n"
HQS_VS
HQS_VS_BAND
"  return out;\n"
"}\n";

// Flash Player reads ONE of a gradient ramp's 256 entries, at LOW and at HIGH.
// With t in 1/256 units:
// - linear: floor(256 t);
// - radial with a reflect / repeat spread, and focal: round(256 t), ties to even;
// - radial with a pad spread: Linux Flash takes the distance as
//   rcpps(rsqrtps(r^2)), the SSE approximations (12 bits), rounds it to even and
//   never goes below entry 8. Both approximations have a closed form on Intel:
//   the operand's top mantissa bits pick a bin, the result is that of the bin's
//   middle rounded to 1/8192 (checked on all 393216 operands tried).
// The spread then wraps the ENTRY, not t. Fitted on Linux FP32 pictures of
// acid-gradient (0 pixels off on both unrotated fills), gradient_focal_point and
// regression/lowq_gradient_orient_probe; Windows cuts where Linux rounds.
// The 0.0005 settles exact ties of a linear ramp (grad_tie in the vertex stage).
#define GRADIENT_INDEX_FNS \
"fn sse_rsqrt(x: f32) -> f32 {\n" \
"  let b = bitcast<u32>(x);\n" \
"  let e = i32(b >> 23u) - 127;\n" \
"  let odd = e & 1;\n" \
"  let mid = (1.0 + (f32((b & 0x7FFFFFu) >> 13u) + 0.5) / 1024.0) * f32(1 + odd);\n" \
"  return ldexp(floor(8192.0 / sqrt(mid) + 0.5), -13 - (e - odd) / 2);\n" \
"}\n" \
"fn sse_rcp(x: f32) -> f32 {\n" \
"  let b = bitcast<u32>(x);\n" \
"  let e = i32(b >> 23u) - 127;\n" \
"  let mid = 1.0 + (f32((b & 0x7FFFFFu) >> 12u) + 0.5) / 2048.0;\n" \
"  return ldexp(floor(8192.0 / mid + 0.5), -13 - e);\n" \
"}\n" \
"fn spread_index(u: f32, mode: f32) -> f32 {\n" \
"  let m = u32(mode + 0.5) & 0x3u;\n" \
"  let i = i32(clamp(u, -1.0e8, 1.0e8));\n" \
"  if (m == 1u) { let r = i & 511; return (f32(min(r, 511 - r)) + 0.5) / 256.0; }\n" \
"  if (m == 2u) { return (f32(i & 255) + 0.5) / 256.0; }\n" \
"  return (f32(clamp(i, 0, 255)) + 0.5) / 256.0;\n" \
"}\n" \
"fn linear_t(v_args: vec4f) -> f32 { return spread_index(floor(v_args.x * 256.0 + select(0.0005, -0.0005, v_args.w > 3.5)), v_args.w); }\n" \
"fn radial_t(p: vec2f, mode: f32) -> f32 {\n" \
"  if ((u32(mode + 0.5) & 0x3u) != 0u) { return spread_index(round(sqrt(dot(p, p))), mode); }\n" \
"  let r2 = clamp(dot(p, p), 64.0, 1.0e6);\n" \
"  return spread_index(round(sse_rcp(sse_rsqrt(r2))), 0.0);\n" \
"}\n"

// Flash cuts what a colour transform gives to whole levels: 255 at 50 % is 127 (Flash
// Player 32, regression/cached_groups_{low,high}).
#if EXACT_BLEND
#define CXFORM_OUT(v) EB_PICK("  if (cxform_id == 0u) { return " v "; }\n  return floor(" v " * 255.0 + 0.01) / 255.0;\n", "  return " v ";\n")
#else
#define CXFORM_OUT(v) "  return " v ";\n"
#endif
// A level above its alpha (DefineBitsLossless2 can hold one) adds its excess to the
// ground (Flash Player 32: regression/avm*_translucent_bitmap_*). Straight colours cannot
// say that to the blend unit, so a drawing with such a bitmap is blended premultiplied.
#if MSAA_SAMPLES != 1
#define FILL_PREMUL 1
#define FILL_PREMUL_FS \
"@fragment\n" \
"fn fs_fill_premul(in: FragmentInput) -> @location(0) vec4f {\n" \
"  let c = shade_main(in);\n" \
"  if ((in.v_style_type & 0xF0u) == 0x40u) {\n" \
"    if ((in.v_style_id >> 16u) >= 8u) { return c; }\n" \
"    if (c.a <= 0.0) { return " FILL_PREMUL_CUT "; }\n" \
"  }\n" \
"  return vec4f(c.rgb * c.a, c.a);\n" \
"}\n"
#if HQM
#define FILL_PREMUL_CUT HQ_PICK("c * hqm_at(vec2i(in.position.xy))", "c")
#else
#define FILL_PREMUL_CUT "c"
#endif
static struct
{
	WGPURenderPipeline pipeline[2];   // [stencil test]
	int wanted;                       // a static bitmap has a level above its alpha
} g_fill_premul;
#else
#define FILL_PREMUL 0
#define FILL_PREMUL_FS ""
#endif
static const char* fragment_wgsl =
HQM_WGSL("3")
"@group(0) @binding(4) var<storage, read> cxforms: array<vec4f>;\n"
HQS_FS_DATA
HQS_FS_STAGE
"\n"
"@group(2) @binding(0) var gradient_tex: texture_2d<f32>;\n"
"@group(2) @binding(1) var gradient_samp: sampler;\n"
"@group(2) @binding(2) var bitmap_samp: sampler;\n"
// Smoothed bitmap fills (SWF fill types 0x40 / 0x41) sample through a LINEAR
// sampler; non-smoothed ones (0x42 / 0x43) keep the Nearest sampler above. The
// bit lives in the fill-type byte itself and the recompiler emits that byte
// verbatim as the vertex style type, so the split costs one extra sampler
// binding and no plumbing. A GLOBAL linear sampler is REFUTED: it takes
// from_shumway/acid/acid-blend (a 0x43 non-smoothed fill) from 101 outliers to
// 1961 against a 348 budget (w1 gfx-vram section 4.2).
"@group(2) @binding(3) var bitmap_samp_linear: sampler;\n"
// Bitmap texture POOLS (BITMAP_POOL_COUNT of them, bindings 4..15): each is a
// texture_2d_array whose layers are all the same size, but the size differs
// per pool, so a movie's bitmaps no longer share one (widest x tallest)
// envelope. Empty pools are bound to the 1x1 dummy array. The pool index
// travels in the upper 16 bits of v_style_id, the layer in the lower 16.
"@group(2) @binding(4) var bitmap_pool0: texture_2d_array<f32>;\n"
"@group(2) @binding(5) var bitmap_pool1: texture_2d_array<f32>;\n"
"@group(2) @binding(6) var bitmap_pool2: texture_2d_array<f32>;\n"
"@group(2) @binding(7) var bitmap_pool3: texture_2d_array<f32>;\n"
"@group(2) @binding(8) var bitmap_pool4: texture_2d_array<f32>;\n"
"@group(2) @binding(9) var bitmap_pool5: texture_2d_array<f32>;\n"
"@group(2) @binding(10) var bitmap_pool6: texture_2d_array<f32>;\n"
"@group(2) @binding(11) var bitmap_pool7: texture_2d_array<f32>;\n"
"@group(2) @binding(12) var bitmap_pool8: texture_2d_array<f32>;\n"
"@group(2) @binding(13) var bitmap_pool9: texture_2d_array<f32>;\n"
"@group(2) @binding(14) var bitmap_pool10: texture_2d_array<f32>;\n"
"@group(2) @binding(15) var bitmap_pool11: texture_2d_array<f32>;\n"
"\n"
"struct FragmentInput {\n"
"  @builtin(position) position: vec4f,\n"
"  @location(0) @interpolate(flat) v_style_type: u32,\n"
"  @location(1) @interpolate(flat) v_style_id: u32,\n"
"  @location(2) v_args: vec4f,\n"
"  @location(3) @interpolate(flat) v_cxform_id: u32,\n"
"  @location(4) @interpolate(flat) v_mip_step: vec4i,\n"
"  @location(5) @interpolate(flat) v_mip_base: vec4i,\n"
"  @location(6) @interpolate(flat) v_mip_size: vec2u,\n"
HQS_IO
"};\n"
"\n"
GRADIENT_INDEX_FNS
GRAD_WALK_FN
HQS_RUN_FN
"fn focal_radial_t(p: vec2f, f: f32, mode: f32) -> f32 {\n"
"  // Match Ruffle's focal gradient formula exactly (render/wgpu/shaders/gradient.wgsl)\n"
"  let uv = p / 256.0;\n"
"  var d = vec2f(f, 0.0) - uv;\n"
"  let l = length(d);\n"
"  if (l < 0.00001) { return 0.0; }\n"
"  d = d / l;\n"
"  let denom = sqrt(max(1.0 - f * f * d.y * d.y, 0.0)) + f * d.x;\n"
"  if (abs(denom) < 0.00001) { return 0.0; }\n"
"  return spread_index(round(l / denom * 256.0), mode);\n"
"}\n"
"\n"
"fn apply_cxform(color: vec4f, cxform_id: u32) -> vec4f {\n"
"  let ci = cxform_id * 5u;\n"
"  let mult = mat4x4f(cxforms[ci], cxforms[ci+1u], cxforms[ci+2u], cxforms[ci+3u]);\n"
"  let add = cxforms[ci+4u];\n"
CXFORM_OUT("clamp(mult * color + add, vec4f(0.0), max(color, vec4f(1.0)))")   // see fill_level
"}\n"
// The level of a texel stored at alpha 0: no offset, only the factors, that of alpha too.
"fn cxform_level(c: vec3f, cxform_id: u32) -> vec3f {\n"
"  let ci = cxform_id * 5u;\n"
"  return clamp(c * vec3f(cxforms[ci].x, cxforms[ci+1u].y, cxforms[ci+2u].z) * cxforms[ci+3u].w, vec3f(0.0), vec3f(1.0));\n"
"}\n"
"\n"
"// Read a gradient ramp (256x1) stored as `row` of the packed 256xN gradient\n"
"// texture. textureLoad takes exact integer coordinates, so no neighbouring\n"
"// entry or ramp bleeds in. `t` is the middle of the entry (spread_index).\n"
"fn sample_gradient(t: f32, row: i32) -> vec4f {\n"
"  return textureLoad(gradient_tex, vec2i(i32(clamp(t, 0.0, 0.999) * 256.0), row), 0);\n"
"}\n"
"\n"
// Sample one bitmap pool at (uv, layer). WGSL cannot index a binding by a
// runtime value, so this is a switch; textureSampleLevel with an explicit LOD
// has no uniformity requirement, so being inside a non-uniform branch is fine.
// Every pool holds premultiplied texels and every sampler returns them so. Where the
// hardware sample of a static bitmap is translucent, the 2 x 2 bilinear is done by
// hand: the hardware's weights are too coarse for it.
"fn static_texel(pool: u32, ij: vec2i, layer: i32) -> vec4f {\n"
"  switch (pool) {\n"
"    case 0u: { return textureLoad(bitmap_pool0, ij, layer, 0); }\n"
"    case 1u: { return textureLoad(bitmap_pool1, ij, layer, 0); }\n"
"    case 2u: { return textureLoad(bitmap_pool2, ij, layer, 0); }\n"
"    case 3u: { return textureLoad(bitmap_pool3, ij, layer, 0); }\n"
"    case 4u: { return textureLoad(bitmap_pool4, ij, layer, 0); }\n"
"    case 5u: { return textureLoad(bitmap_pool5, ij, layer, 0); }\n"
"    case 6u: { return textureLoad(bitmap_pool6, ij, layer, 0); }\n"
"    case 7u: { return textureLoad(bitmap_pool7, ij, layer, 0); }\n"
"    default: { return vec4f(0.0); }\n"
"  }\n"
"}\n"
"fn static_dims(pool: u32) -> vec2i {\n"
"  switch (pool) {\n"
"    case 0u: { return vec2i(textureDimensions(bitmap_pool0)); }\n"
"    case 1u: { return vec2i(textureDimensions(bitmap_pool1)); }\n"
"    case 2u: { return vec2i(textureDimensions(bitmap_pool2)); }\n"
"    case 3u: { return vec2i(textureDimensions(bitmap_pool3)); }\n"
"    case 4u: { return vec2i(textureDimensions(bitmap_pool4)); }\n"
"    case 5u: { return vec2i(textureDimensions(bitmap_pool5)); }\n"
"    case 6u: { return vec2i(textureDimensions(bitmap_pool6)); }\n"
"    case 7u: { return vec2i(textureDimensions(bitmap_pool7)); }\n"
"    default: { return vec2i(1, 1); }\n"
"  }\n"
"}\n"
"fn static_bilinear(pool: u32, uv: vec2f, layer: i32) -> vec4f {\n"
"  let dim = static_dims(pool);\n"
"  let p = uv * vec2f(dim) - vec2f(0.5);\n"
"  let i0 = vec2i(floor(p));\n"
"  let f = p - floor(p);\n"
"  let mx = dim - vec2i(1);\n"
"  let a = static_texel(pool, clamp(i0, vec2i(0), mx), layer);\n"
"  let b = static_texel(pool, clamp(i0 + vec2i(1, 0), vec2i(0), mx), layer);\n"
"  let c = static_texel(pool, clamp(i0 + vec2i(0, 1), vec2i(0), mx), layer);\n"
"  let d = static_texel(pool, clamp(i0 + vec2i(1, 1), vec2i(0), mx), layer);\n"
"  return mix(mix(a, b, f.x), mix(c, d, f.x), f.y);\n"
"}\n"
// s27 w2b-jpeg-refine: NON-smoothed bitmap fills (0x42 / 0x43) take the
// texel floor(coord + TIE) by textureLoad instead of the hardware Nearest
// sampler. A pixel centre that falls exactly on a texel boundary (scale 1.5,
// 3, ...) is a tie; the hardware resolves it from the interpolated UV, which
// lands a hair on either side of the boundary (lavapipe: neither rule). Flash
// takes the UPPER texel: its draw() capture of the s27 fixture
// regression/avm1_bitmap_nearest_tie_stage (scale exactly 1.5, 80 tie pixels)
// equals the ties-up prediction at 0 px, and the CPU nearest sampler
// (avm2_cpu_raster.c bmp_sample) already uses ties-up against the Flash golden
// of avm2/pixelbender_dithering. NEAREST_TIE is in texels and deliberately
// tiny: bias 0 reproduces the hardware sampler bit-for-bit; 1e-4 already
// settles the fixture; 1e-3 also moves from_shumway/acid/acid-blend's
// periodic NEAR-tie columns (4 -> 275 outliers vs its Ruffle golden), where
// Flash's behaviour is unmeasured. The moved set is monotone in the bias.
"fn pool_texel_lv(pool: u32, ij: vec2i, layer: i32, lv: u32) -> vec4f {\n"
"  switch (pool) {\n"
"    case 0u: { return textureLoad(bitmap_pool0, ij, layer, lv); }\n"
"    case 1u: { return textureLoad(bitmap_pool1, ij, layer, lv); }\n"
"    case 2u: { return textureLoad(bitmap_pool2, ij, layer, lv); }\n"
"    case 3u: { return textureLoad(bitmap_pool3, ij, layer, lv); }\n"
"    case 4u: { return textureLoad(bitmap_pool4, ij, layer, lv); }\n"
"    case 5u: { return textureLoad(bitmap_pool5, ij, layer, lv); }\n"
"    case 6u: { return textureLoad(bitmap_pool6, ij, layer, lv); }\n"
"    case 7u: { return textureLoad(bitmap_pool7, ij, layer, lv); }\n"
"    case 8u: { return textureLoad(bitmap_pool8, ij, layer, lv); }\n"
"    case 9u: { return textureLoad(bitmap_pool9, ij, layer, lv); }\n"
"    case 10u: { return textureLoad(bitmap_pool10, ij, layer, lv); }\n"
"    case 11u: { return textureLoad(bitmap_pool11, ij, layer, lv); }\n"
"    default: { return vec4f(0.0); }\n"
"  }\n"
"}\n"
"fn pool_texel(pool: u32, ij: vec2i, layer: i32) -> vec4f { return pool_texel_lv(pool, ij, layer, 0u); }\n"
"fn pool_dims(pool: u32) -> vec2i {\n"
"  switch (pool) {\n"
"    case 8u: { return vec2i(textureDimensions(bitmap_pool8)); }\n"
"    case 9u: { return vec2i(textureDimensions(bitmap_pool9)); }\n"
"    case 10u: { return vec2i(textureDimensions(bitmap_pool10)); }\n"
"    case 11u: { return vec2i(textureDimensions(bitmap_pool11)); }\n"
"    default: { return static_dims(pool); }\n"
"  }\n"
"}\n"
"const NEAREST_TIE: f32 = 1e-5;\n"
// 0x42: xy counts bitmap repeats; ratio = bitmap / layer size.
"fn bitmap_nearest_repeat(pool: u32, xy: vec2f, ratio: vec2f, layer: i32) -> vec4f {\n"
"  let dim = vec2f(pool_dims(pool));\n"
"  let bd = max(round(ratio * dim), vec2f(1.0));\n"
"  let t = floor(xy * bd + vec2f(NEAREST_TIE));\n"
"  let w = t - floor(t / bd) * bd;\n"
"  return pool_texel(pool, clamp(vec2i(w), vec2i(0), vec2i(dim) - vec2i(1)), layer);\n"
"}\n"
// 0x43: uv is layer-normalised; clamp-to-edge like the Nearest sampler.
"fn bitmap_nearest_clamp(pool: u32, uv: vec2f, layer: i32) -> vec4f {\n"
"  let dim = pool_dims(pool);\n"
"  let t = floor(uv * vec2f(dim) + vec2f(NEAREST_TIE));\n"
"  return pool_texel(pool, clamp(vec2i(t), vec2i(0), dim - vec2i(1)), layer);\n"
"}\n"
BITMAP_MIP_FNS
"fn sample_bitmap(pool: u32, uv: vec2f, layer: i32, smoothed: bool) -> vec4f {\n"
"  var c = vec4f(0.0);\n"
"  if (smoothed) {\n"
"    switch (pool) {\n"
"      case 0u: { c = textureSampleLevel(bitmap_pool0, bitmap_samp_linear, uv, layer, 0.0); }\n"
"      case 1u: { c = textureSampleLevel(bitmap_pool1, bitmap_samp_linear, uv, layer, 0.0); }\n"
"      case 2u: { c = textureSampleLevel(bitmap_pool2, bitmap_samp_linear, uv, layer, 0.0); }\n"
"      case 3u: { c = textureSampleLevel(bitmap_pool3, bitmap_samp_linear, uv, layer, 0.0); }\n"
"      case 4u: { c = textureSampleLevel(bitmap_pool4, bitmap_samp_linear, uv, layer, 0.0); }\n"
"      case 5u: { c = textureSampleLevel(bitmap_pool5, bitmap_samp_linear, uv, layer, 0.0); }\n"
"      case 6u: { c = textureSampleLevel(bitmap_pool6, bitmap_samp_linear, uv, layer, 0.0); }\n"
"      case 7u: { c = textureSampleLevel(bitmap_pool7, bitmap_samp_linear, uv, layer, 0.0); }\n"
"      case 8u: { c = textureSampleLevel(bitmap_pool8, bitmap_samp_linear, uv, layer, 0.0); }\n"
"      case 9u: { c = textureSampleLevel(bitmap_pool9, bitmap_samp_linear, uv, layer, 0.0); }\n"
"      case 10u: { c = textureSampleLevel(bitmap_pool10, bitmap_samp_linear, uv, layer, 0.0); }\n"
"      case 11u: { c = textureSampleLevel(bitmap_pool11, bitmap_samp_linear, uv, layer, 0.0); }\n"
"      default: {}\n"
"    }\n"
"  } else {\n"
"    switch (pool) {\n"
"      case 0u: { c = textureSampleLevel(bitmap_pool0, bitmap_samp, uv, layer, 0.0); }\n"
"      case 1u: { c = textureSampleLevel(bitmap_pool1, bitmap_samp, uv, layer, 0.0); }\n"
"      case 2u: { c = textureSampleLevel(bitmap_pool2, bitmap_samp, uv, layer, 0.0); }\n"
"      case 3u: { c = textureSampleLevel(bitmap_pool3, bitmap_samp, uv, layer, 0.0); }\n"
"      case 4u: { c = textureSampleLevel(bitmap_pool4, bitmap_samp, uv, layer, 0.0); }\n"
"      case 5u: { c = textureSampleLevel(bitmap_pool5, bitmap_samp, uv, layer, 0.0); }\n"
"      case 6u: { c = textureSampleLevel(bitmap_pool6, bitmap_samp, uv, layer, 0.0); }\n"
"      case 7u: { c = textureSampleLevel(bitmap_pool7, bitmap_samp, uv, layer, 0.0); }\n"
"      case 8u: { c = textureSampleLevel(bitmap_pool8, bitmap_samp, uv, layer, 0.0); }\n"
"      case 9u: { c = textureSampleLevel(bitmap_pool9, bitmap_samp, uv, layer, 0.0); }\n"
"      case 10u: { c = textureSampleLevel(bitmap_pool10, bitmap_samp, uv, layer, 0.0); }\n"
"      case 11u: { c = textureSampleLevel(bitmap_pool11, bitmap_samp, uv, layer, 0.0); }\n"
"      default: {}\n"
"    }\n"
"  }\n"
"  if (smoothed && pool < 8u && c.a < 0.999) { c = static_bilinear(pool, uv, layer); }\n"
"  return c;\n"
"}\n"
"\n"
// How much of the pixel the paint covers, for fs_alpha_mark. The target's own samples are not in it.
"var<private> paint_cov: f32 = 1.0;\n"
"fn shade_main(in: FragmentInput) -> vec4f {\n"
"  // Compute ONLY the texture sample the fill type actually needs, so a solid-colour\n"
"  // fragment does zero texture ops (the common case for fill-heavy/high-overdraw\n"
"  // content). Two WGSL facts make this legal inside non-uniform branches:\n"
"  //   - textureLoad has no uniform-control-flow requirement (the gradient ramp\n"
"  //     samples already use it), so sample_gradient can move into its branch as-is.\n"
"  //   - textureSampleLevel(..., 0.0) takes an explicit LOD => no implicit derivatives\n"
"  //     => also legal in non-uniform flow. Bitmaps here are single-level, so LOD 0.0\n"
"  //     reads the same texels textureSample would (which only ever sampled level 0).\n"
"  // The old per-fill OOB layer guard (select(0, v_style_id, is_*)) is no longer needed:\n"
"  // a texture is only sampled inside its own branch, where v_style_id is a valid layer.\n"
"  // Gradients are packed one ramp per ROW of a 256xN 2D texture (not array layers —\n"
"  // avoids the 256 maxTextureArrayLayers cap on some adapters); the row is selected\n"
"  // with textureLoad (exact, no V-filter bleed); see sample_gradient.\n"
// Low byte = SWF fill type; bit 8 = clamp-to-content flag (bitmap fills only).
"  let ftype = in.v_style_type & 0xFFu;\n"
"  var color: vec4f;\n"
HQS_FS_BAND
BITMAP_OBJ_FS
BITMAP_MIP_FS
"  if (ftype == 0x00u) {\n"
"    color = " HQS_FS_SOLID ";\n"
"  } else if (ftype == 0x10u) {\n"
"    if (in.v_mip_size.y == 1u) { color = sample_gradient(walk_t(" HQS_WALK ", vec2i(floor(in.position.xy)), in.v_args.w), i32(in.v_style_id)); }\n"
"    else { color = sample_gradient(linear_t(in.v_args), i32(in.v_style_id)); }\n"
"  } else if (ftype == 0x12u) {\n"
"    color = sample_gradient(radial_t(radial_pos(in.v_args.xy, in.v_mip_step, in.v_mip_base.xy, in.v_mip_size.y, floor(in.position.xy)), in.v_args.w), i32(in.v_style_id));\n"
"  } else if (ftype == 0x13u) {\n"
"    color = sample_gradient(focal_radial_t(radial_pos(in.v_args.xy, in.v_mip_step, in.v_mip_base.xy, in.v_mip_size.y, floor(in.position.xy)), in.v_args.z, in.v_args.w), i32(in.v_style_id));\n"
"  } else if (ftype == 0x40u || ftype == 0x42u) {\n"
"    let bm_ratio = max(in.v_args.zw, vec2f(0.001));\n"
"    if (ftype == 0x42u) {\n"
"      color = bitmap_nearest_repeat(in.v_style_id >> 16u, in.v_args.xy, bm_ratio, i32(in.v_style_id & 0xFFFFu));\n"
"    } else {\n"
HQ_REPEAT_FS
"    }\n"
"  } else if (ftype == 0x41u || ftype == 0x43u) {\n"
"    var uv = in.v_args.xy;\n"
"    if ((in.v_style_type & 0x100u) != 0u) { uv = clamp(uv, vec2f(0.0), in.v_args.zw); }\n"
"    if (ftype == 0x43u) {\n"
"      color = bitmap_nearest_clamp(in.v_style_id >> 16u, uv, i32(in.v_style_id & 0xFFFFu));\n"
"    } else {\n"
HQ_CLAMP_FS
"    }\n"
"  } else {\n"
"    color = vec4f(0.0);\n"
"  }\n"
// The straight colour of a static bitmap's fill. A level above its alpha gives more than 1.
"  if ((in.v_style_type & 0xF0u) == 0x40u && (in.v_style_id >> 16u) < 8u && color.a > 0.0) { color = vec4f(color.rgb / color.a, color.a); }\n"
"  // Ruffle's bitmap shader (render/wgpu/shaders/bitmap.wgsl) guards the whole\n"
"  // colour-transform step with `if (color.a > 0.0)`: a FULLY TRANSPARENT texel\n"
"  // is left exactly as it is, so an additive alpha term cannot conjure ink out\n"
"  // of nothing. color.wgsl (solid fills, gradients) has no such guard, hence\n"
"  // the bitmap-only test here. s17 P3: cab_mask_transform's masker is a bitmap\n"
"  // whose last column is alpha 0 under a ColorTransform with alphaOffset 64 —\n"
"  // without the guard that column masked at 25 percent instead of 0.\n"
BITMAP_OBJ_BLACK_FS
"  if ((in.v_style_type & 0xF0u) == 0x40u && color.a <= 0.0) { return vec4f(cxform_level(color.rgb, " HQS_CXFORM_ID "), color.a); }\n"
"  color = apply_cxform(color, " HQS_CXFORM_ID ");\n"
// Only a texel stored at alpha 0 has a level there (above); any other paint has none.
"  if (color.a <= 0.0 && ((in.v_style_type & 0xF0u) != 0x40u || (in.v_style_id >> 16u) < 8u)) { color = vec4f(0.0); }\n"
LOWQ_LOST_FS
HQS_FS
LOWQ_PREMUL_FS
BITMAP_OBJ_OUT
HQM_FS
"  return color;\n"
"}\n"
"\n"
"@fragment\n"
"fn fs_main(in: FragmentInput) -> @location(0) vec4f { return shade_main(in); }\n"
"\n"
FILL_PREMUL_FS
// s25 layer groups: ruffle's alpha/erase blend shaders (render/wgpu/shaders/blend/{alpha,erase}.wgsl) `discard` where the
// child's (8-bit) layer alpha is 0, leaving the group untouched there.
"@fragment\n"
"fn fs_alpha_layer(in: FragmentInput) -> @location(0) vec4f {\n"
"  let c = shade_main(in);\n"
"  if (c.a * 255.0 < 0.5) { discard; }\n"
"  return c;\n"
"}\n"
// An ALPHA child layer (child_layer_wgsl fs_alpha): red = how much of the pixel the child
// painted, paint of alpha 0 and a bitmap's transparent texels included (FP32,
// regression/avm1_child_alpha_high). Blended by the red itself (g_alpha_mark_pipeline).
"@fragment\n"
"fn fs_alpha_mark(in: FragmentInput) -> @location(0) vec4f {\n"
"  let c = shade_main(in);\n"
"  return vec4f(paint_cov, 0.0, 0.0, c.a);\n"
"}\n"
// Only whether it paints: cnt_flag counts it in the stencil.
"@fragment\n"
"fn fs_count(in: FragmentInput) -> @location(0) vec4f {\n"
"  let c = shade_main(in);\n"
"  if (c.a * 255.0 < 0.5) { discard; }\n"
"  return c;\n"
"}\n"
;

#if MSAA_SAMPLES == 1 && EXACT_BLEND
#define OVER_ON 1
// quality=LOW: Flash blends stored + ((below * (256 - a)) >> 8), where the blend
// unit rounds below * (255 - a) / 255 (Flash Player 32: see over_draw). `stored` is
// floor(c * (a + 1) / 256) for a ramp entry, round(c * a / 255) for all else.
// Appended to fragment_wgsl; over_tex = the target as it was.
static const char* over_wgsl =
"@group(3) @binding(0) var over_tex: texture_2d<f32>;\n"
"fn flash_over(p: vec3u, a: u32, at: vec4f) -> vec4f {\n"
"  let d = vec4u(round(textureLoad(over_tex, vec2i(at.xy), 0) * 255.0));\n"
"  return vec4f(min(vec4u(p, a) + ((d * (256u - a)) >> vec4u(8u)), vec4u(255u))) / 255.0;\n"
"}\n"
// The stored level of a solid paint or of a bitmap's texel. More than 1 = the texel's level
// is above its alpha, and is taken as it is; at alpha 0 the colour is still that level.
"fn fill_level(c: vec4f, k: vec3u, a: u32) -> vec3u {\n"
"  if (a == 0u) { return select(vec3u(0u), k, c.a <= 0.0); }\n"
"  return select((k * a + 127u) / 255u, vec3u(round(c.rgb * c.a * 255.0)), k > vec3u(255u));\n"
"}\n"
"@fragment\n"
"fn fs_over(in: FragmentInput) -> @location(0) vec4f {\n"
"  let c = shade_main(in);\n"
"  let a = u32(round(c.a * 255.0));\n"
"  let k = vec3u(round(c.rgb * 255.0));\n"
// "Advanced" text of level l: ground + ((colour - ground) l >> 8), and white ground counts as 254 (Flash
// Player 32, regression/avm2_text_ramps_colors, _white: every px of 70 colours on white and on black).
"  let l = i32(256u - in.v_mip_size.x);\n"
"  if ((in.v_style_type & 0xFFu) == 0u && in.v_mip_size.x != 0u && i32(a) >= l - select(0, 1, l >= 128)) {\n"
"    let g = vec3i(round(textureLoad(over_tex, vec2i(in.position.xy), 0).rgb * 255.0));\n"
"    return vec4f(vec3f(g + (((vec3i(k) - g + select(vec3i(0), vec3i(1), g == vec3i(255))) * l) >> vec3u(8u))) / 255.0, 1.0);\n"
"  }\n"
"  if ((in.v_style_type & 0xF0u) == 0x10u && (in.v_style_type & 0x800u) == 0u) { return flash_over((k * (a + 1u)) >> vec3u(8u), a, in.position); }\n"
"  return flash_over(fill_level(c, k, a), a, in.position);\n"
"}\n"
// In a layer, which starts transparent, solid paint is stored as a ramp entry is (Flash
// Player 32, regression/blend_levels: exact in all ten modes; on the stage it is rounded).
// Its alpha is cut (regression/group_alpha_cab: 255 at 50 % is 127).
"@fragment\n"
"fn fs_over_layer(in: FragmentInput) -> @location(0) vec4f {\n"
"  let c = shade_main(in);\n"
"  let a = u32(floor(c.a * 255.0 + 0.01));\n"
"  let k = vec3u(round(c.rgb * 255.0));\n"
"  if ((in.v_style_type & 0xF0u) == 0x40u) { return flash_over(fill_level(c, k, a), a, in.position); }\n"
"  return flash_over((k * (a + 1u)) >> vec3u(8u), a, in.position);\n"
"}\n"
// The same for the blend unit, when no more copies are taken: the ground is rounded.
"@fragment\n"
"fn fs_layer_paint(in: FragmentInput) -> @location(0) vec4f {\n"
"  let c = shade_main(in);\n"
"  let a = u32(floor(c.a * 255.0 + 0.01));\n"
"  let k = vec3u(round(c.rgb * 255.0));\n"
"  if ((in.v_style_type & 0xF0u) == 0x40u) { return vec4f(c.rgb * c.a, c.a); }\n"
"  return vec4f(vec4u((k * (a + 1u)) >> vec3u(8u), a)) / 255.0;\n"
"}\n"
"@fragment\n"
"fn fs_over_premul(in: FragmentInput) -> @location(0) vec4f {\n"
"  let c = shade_main(in);\n"
"  return flash_over(vec3u(round(c.rgb * 255.0)), u32(round(c.a * 255.0)), in.position);\n"
"}\n";
#else
#define OVER_ON 0
#endif

static const char* compute_wgsl =
"@group(0) @binding(0) var<storage, read> gradmats: array<mat4x4f>;\n"
"@group(1) @binding(0) var<storage, read_write> inv_gradmats: array<mat4x4f>;\n"
"\n"
"fn mat4_inverse(m: mat4x4f) -> mat4x4f {\n"
"  let a00 = m[0][0]; let a01 = m[0][1]; let a02 = m[0][2]; let a03 = m[0][3];\n"
"  let a10 = m[1][0]; let a11 = m[1][1]; let a12 = m[1][2]; let a13 = m[1][3];\n"
"  let a20 = m[2][0]; let a21 = m[2][1]; let a22 = m[2][2]; let a23 = m[2][3];\n"
"  let a30 = m[3][0]; let a31 = m[3][1]; let a32 = m[3][2]; let a33 = m[3][3];\n"
"  let s0 = a00*a11 - a10*a01; let s1 = a00*a12 - a10*a02;\n"
"  let s2 = a00*a13 - a10*a03; let s3 = a01*a12 - a11*a02;\n"
"  let s4 = a01*a13 - a11*a03; let s5 = a02*a13 - a12*a03;\n"
"  let c5 = a22*a33 - a32*a23; let c4 = a21*a33 - a31*a23;\n"
"  let c3 = a21*a32 - a31*a22; let c2 = a20*a33 - a30*a23;\n"
"  let c1 = a20*a32 - a30*a22; let c0 = a20*a31 - a30*a21;\n"
"  let det = s0*c5 - s1*c4 + s2*c3 + s3*c2 - s4*c1 + s5*c0;\n"
"  let inv_det = 1.0 / det;\n"
"  return mat4x4f(\n"
"    vec4f( (a11*c5-a12*c4+a13*c3)*inv_det, (-a01*c5+a02*c4-a03*c3)*inv_det,\n"
"           (a31*s5-a32*s4+a33*s3)*inv_det, (-a21*s5+a22*s4-a23*s3)*inv_det),\n"
"    vec4f((-a10*c5+a12*c2-a13*c1)*inv_det, ( a00*c5-a02*c2+a03*c1)*inv_det,\n"
"          (-a30*s5+a32*s2-a33*s1)*inv_det, ( a20*s5-a22*s2+a23*s1)*inv_det),\n"
"    vec4f( (a10*c4-a11*c2+a13*c0)*inv_det, (-a00*c4+a01*c2-a03*c0)*inv_det,\n"
"           (a30*s4-a31*s2+a33*s0)*inv_det, (-a20*s4+a21*s2-a23*s0)*inv_det),\n"
"    vec4f((-a10*c3+a11*c1-a12*c0)*inv_det, ( a00*c3-a01*c1+a02*c0)*inv_det,\n"
"          (-a30*s3+a31*s1-a32*s0)*inv_det, ( a20*s3-a21*s1+a22*s0)*inv_det),\n"
"  );\n"
"}\n"
"\n"
"@compute @workgroup_size(64, 1, 1)\n"
"fn cs_main(@builtin(global_invocation_id) gid: vec3u) {\n"
"  let mat_i = gid.x;\n"
"  inv_gradmats[mat_i] = mat4_inverse(gradmats[mat_i]);\n"
"}\n";

// ---------------------------------------------------------------------------
// Helper: create a WGPUBuffer and optionally upload data
// ---------------------------------------------------------------------------
static WGPUBuffer create_buffer(WGPUDevice device, WGPUQueue queue,
                                WGPUBufferUsage usage,
                                const void* data, size_t size,
                                const char* label)
{
	// Ensure minimum buffer size of 64 bytes. WebGPU requires non-zero buffers,
	// and shader bindings like array<mat4x4f> require at least 64 bytes even
	// when no data is present.
	size_t data_size = size;  // actual data to upload
	if (size < 64) size = 64;
	RENDER_INIT_LOG("[render] buffer %s: %.2f MiB", label, (double)size / (1024.0 * 1024.0));

	WGPUBufferDescriptor desc = {0};
	desc.label = WGPU_LABEL(label);
	desc.size = size;
	desc.usage = usage;
	if (data)
		desc.usage |= WGPUBufferUsage_CopyDst;
	desc.mappedAtCreation = false;

	WGPUBuffer buffer = wgpuDeviceCreateBuffer(device, &desc);
#if defined(RENDER_COUNTERS) && defined(OFFSCREEN_RENDER)
	rc_buffer(buffer, label, 0);
#endif
	if (data && data_size > 0)
	{
		wgpuQueueWriteBuffer(queue, buffer, 0, data, data_size);
	}
	return buffer;
}

// ---------------------------------------------------------------------------
// Helper: create a shader module from WGSL source
// ---------------------------------------------------------------------------
static WGPUShaderModule create_shader(WGPUDevice device, const char* wgsl,
                                      const char* label)
{
	char* one = NULL;
#if defined(HQ_PICK) || EXACT_BLEND
	if (strpbrk(wgsl, "\x01\x04") != NULL && (one = (char*) malloc(strlen(wgsl) + 1)) != NULL)
	{
		const int drop[2] = { edge_scan_on() ? 2 : 1, exact_blend_on() ? 5 : 4 };
		char* o = one;
		int part = 0;
		for (const char* p = wgsl; *p != '\0'; p++)
		{
			if (*p <= 6 && *p > 0) part = *p % 3 == 0 ? 0 : *p;
			else if (part == 0 || (part != drop[0] && part != drop[1])) *o++ = *p;
		}
		*o = '\0';
		wgsl = one;
	}
#endif
	WGPUShaderSourceWGSL wgsl_src = {0};
	wgsl_src.chain.sType = WGPUSType_ShaderSourceWGSL;
	wgsl_src.code.data = wgsl;
	wgsl_src.code.length = strlen(wgsl);

	WGPUShaderModuleDescriptor desc = {0};
	desc.label = WGPU_LABEL(label);
	desc.nextInChain = (const WGPUChainedStruct*)&wgsl_src;

	WGPUShaderModule module = wgpuDeviceCreateShaderModule(device, &desc);
	free(one);
	return module;
}

// ---------------------------------------------------------------------------
// Adapter/device request helpers
// ---------------------------------------------------------------------------
// The webgpu.h callback API varies across implementations. These helpers use
// the standard callback-based pattern. On native (Dawn/wgpu-native), the
// callback typically fires synchronously. On WASM with emdawnwebgpu + Asyncify,
// control returns to the browser until the callback fires.

static void on_adapter_ready(WGPURequestAdapterStatus status,
                             WGPUAdapter adapter,
                             struct WGPUStringView message,
                             void* userdata1, void* userdata2)
{
	(void)message;
	(void)userdata2;
	WebGPURenderContext* ctx = (WebGPURenderContext*)userdata1;
	if (status == WGPURequestAdapterStatus_Success)
	{
		ctx->adapter = adapter;
	}
	else
	{
		fprintf(stderr, "Failed to get WebGPU adapter (status %d)\n", (int)status);
	}
}

static void request_adapter_sync(WebGPURenderContext* ctx,
                                 const WGPURequestAdapterOptions* opts)
{
	WGPURequestAdapterCallbackInfo cb_info = {0};
	cb_info.mode = WGPUCallbackMode_AllowSpontaneous;
	cb_info.callback = on_adapter_ready;
	cb_info.userdata1 = ctx;

	WGPUFuture future = wgpuInstanceRequestAdapter(ctx->instance, opts, cb_info);

#ifdef __EMSCRIPTEN__
	// In the browser, async WebGPU operations need us to yield back to
	// the event loop so the browser can process the request.
	while (ctx->adapter == NULL)
	{
		emscripten_sleep(10);
	}
#elif defined(OFFSCREEN_RENDER)
	// Headless: use ProcessEvents polling (WaitAny requires timed wait features)
	(void)future;
	while (ctx->adapter == NULL)
		wgpuInstanceProcessEvents(ctx->instance);
#else
	// Native: poll until the callback fires
	WGPUFutureWaitInfo wait_info = {0};
	wait_info.future = future;
	wgpuInstanceWaitAny(ctx->instance, 1, &wait_info, UINT64_MAX);
#endif
}

static void on_uncaptured_error(const WGPUDevice* device, WGPUErrorType type,
                                struct WGPUStringView message, void* u1, void* u2)
{
	(void)device;(void)u1;(void)u2;
#if defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)
	// In the browser one invalid object costs an error PER FRAME, forever (a
	// pre-pool Seedling under SwiftShader: 4,458 in 30 s), which buries the
	// first one, the only one that says what went wrong. Print the first few,
	// then count: window.__swfGpu.errors.
	static unsigned errors = 0;
	errors++;
	EM_ASM({
		var g = globalThis.__swfGpu || (globalThis.__swfGpu = { lost: 0, stalls: 0 });
		g.errors = $0;
	}, errors);
	if (errors > 8)
	{
		if (errors == 9)
			fprintf(stderr, "WebGPU: further errors are not printed "
			        "(window.__swfGpu.errors counts them)\n");
		return;
	}
#endif
	fprintf(stderr, "WebGPU error (type %d): %.*s\n", (int)type,
		(int)message.length, message.data ? message.data : "");
}

static void on_device_ready(WGPURequestDeviceStatus status,
                            WGPUDevice device,
                            struct WGPUStringView message,
                            void* userdata1, void* userdata2)
{
	(void)message;
	(void)userdata2;
	WebGPURenderContext* ctx = (WebGPURenderContext*)userdata1;
	if (status == WGPURequestDeviceStatus_Success)
	{
		ctx->device = device;
		ctx->queue = wgpuDeviceGetQueue(device);
	}
	else
	{
		fprintf(stderr, "Failed to get WebGPU device (status %d)\n", (int)status);
	}
}

#if defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)
// ---------------------------------------------------------------------------
// Device loss (browser-WASM).
// ---------------------------------------------------------------------------
// The browser can take the device away at any time. Headless Chromium on
// SwiftShader does it at the FIRST canvas present of every page (the GPU
// process finds no shared-image backing for the WebGPU swapchain when the
// compositor runs on ANGLE-SwiftShader GL; SWFRecomp-CC-history:SWFRecompDocs/status/
// browser-webgpu-device-lost.md). A lost device is not an error state for the
// API: every call on it stays valid and does nothing, so the render walk keeps
// running and keeps its side effects. What breaks is anything that WAITS on the
// GPU. emdawnwebgpu's glue chains queue.onSubmittedWorkDone() with no rejection
// handler ("assumed not to reject", library_webgpu.js), so on a lost device
// each registration becomes an unhandled promise rejection and its C callback
// never fires. The frames-in-flight park (render_webgpu_open_pass) then ran to
// its guard on every other frame: ~4.4 s each, 0.4 fps. Once g_device_lost is
// set, the park and the work-done registration both stand down.
//
// The device is NOT re-requested: in that environment a fresh device on a fresh
// adapter is lost again at its own first present, and a rebuild would have to
// recreate every buffer, texture pool, pipeline and bind group.
static volatile int g_device_lost = 0;
static void on_device_lost(const WGPUDevice* device, WGPUDeviceLostReason reason,
                           struct WGPUStringView message, void* u1, void* u2)
{
	(void)device; (void)u1; (void)u2;
	if (g_device_lost) return;
	g_device_lost = 1;
	fprintf(stderr, "WebGPU device lost (reason %d): %.*s -- rendering stops, "
	        "the movie keeps running\n", (int)reason,
	        (int)message.length, message.data ? message.data : "");
	// For harnesses: window.__swfGpu.lost counts losses (see park note below).
	EM_ASM({
		var g = globalThis.__swfGpu || (globalThis.__swfGpu = { lost: 0, stalls: 0 });
		g.lost++;
	});
}
#endif

static void request_device_sync(WebGPURenderContext* ctx,
                                const WGPUDeviceDescriptor* desc)
{
	WGPURequestDeviceCallbackInfo cb_info = {0};
	cb_info.mode = WGPUCallbackMode_AllowSpontaneous;
	cb_info.callback = on_device_ready;
	cb_info.userdata1 = ctx;

	WGPUFuture future = wgpuAdapterRequestDevice(ctx->adapter, desc, cb_info);

#ifdef __EMSCRIPTEN__
	while (ctx->device == NULL)
	{
		emscripten_sleep(10);
	}
#elif defined(OFFSCREEN_RENDER)
	(void)future;
	while (ctx->device == NULL)
		wgpuInstanceProcessEvents(ctx->instance);
#else
	WGPUFutureWaitInfo wait_info = {0};
	wait_info.future = future;
	wgpuInstanceWaitAny(ctx->instance, 1, &wait_info, UINT64_MAX);
#endif
}

// ---------------------------------------------------------------------------
// Helper: create a 1x1 RGBA dummy texture
// ---------------------------------------------------------------------------
static void create_dummy_texture(WebGPURenderContext* ctx)
{
	WGPUTextureDescriptor tex_desc = {0};
	tex_desc.label = WGPU_LABEL("dummy_tex");
	tex_desc.dimension = WGPUTextureDimension_2D;
	tex_desc.size = (WGPUExtent3D){1, 1, 1};
	tex_desc.format = WGPUTextureFormat_RGBA8Unorm;
	tex_desc.mipLevelCount = 1;
	tex_desc.sampleCount = 1;
	tex_desc.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
	ctx->dummy_tex = wgpuDeviceCreateTexture(ctx->device, &tex_desc);

	WGPUTextureViewDescriptor view_desc = {0};
	view_desc.dimension = WGPUTextureViewDimension_2DArray;
	view_desc.arrayLayerCount = 1;
	view_desc.mipLevelCount = 1;
	ctx->dummy_tex_view = wgpuTextureCreateView(ctx->dummy_tex, &view_desc);

	// A plain 2D view of the same dummy, for the gradient binding (now texture_2d).
	WGPUTextureViewDescriptor view2d_desc = {0};
	view2d_desc.dimension = WGPUTextureViewDimension_2D;
	view2d_desc.arrayLayerCount = 1;
	view2d_desc.mipLevelCount = 1;
	ctx->dummy_tex_2d_view = wgpuTextureCreateView(ctx->dummy_tex, &view2d_desc);

	WGPUSamplerDescriptor samp_desc = {0};
	samp_desc.label = WGPU_LABEL("dummy_sampler");
	samp_desc.addressModeU = WGPUAddressMode_ClampToEdge;
	samp_desc.addressModeV = WGPUAddressMode_ClampToEdge;
	samp_desc.magFilter = WGPUFilterMode_Nearest;
	samp_desc.minFilter = WGPUFilterMode_Nearest;
	samp_desc.maxAnisotropy = 1;
	ctx->dummy_sampler = wgpuDeviceCreateSampler(ctx->device, &samp_desc);

	// Upload a single white pixel
	u32 white = 0xFFFFFFFF;
	WGPUTexelCopyTextureInfo dest = {0};
	dest.texture = ctx->dummy_tex;
	WGPUTexelCopyBufferLayout layout = {0};
	layout.bytesPerRow = 4;
	layout.rowsPerImage = 1;
	WGPUExtent3D extent = {1, 1, 1};
	wgpuQueueWriteTexture(ctx->queue, &dest, &white, 4, &layout, &extent);
}

// ---------------------------------------------------------------------------
// Forward declarations for init sub-steps
// ---------------------------------------------------------------------------
static void create_buffers_and_upload(WebGPURenderContext* ctx);
static void create_textures(WebGPURenderContext* ctx);
static void create_pipelines(WebGPURenderContext* ctx);
static void create_bind_groups(WebGPURenderContext* ctx);
static void run_compute_pass(WebGPURenderContext* ctx);
static int invert_4x4_matrix(const float m[16], float inv[16]);
#if defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)
static int ensure_browser_capture_resources(WebGPURenderContext* ctx);
static void browser_capture_finish(WebGPURenderContext* ctx);
#endif

// ---------------------------------------------------------------------------
// WASM mouse input callbacks (registered in render_webgpu_init)
// ---------------------------------------------------------------------------
#ifdef __EMSCRIPTEN__
static SWFAppContext* g_mouse_app_context = NULL;

// Where a mouse event is, in pixels of the canvas's own buffer. The buffer is drawn
// in the content box, inside the border and the padding, stretched to it or placed in
// it as object-fit and object-position say; a CSS transform or zoom scales the whole.
// (EmscriptenMouseEvent's targetX/Y count from the outer edge of the border.)
// Sizes come from the computed style, as clientLeft and clientWidth are rounded to
// whole CSS pixels and a border is not one on a screen of ratio 1.5. The browser draws
// the box from a whole device pixel on, so its edges are rounded to one.
EM_JS(void, canvas_mouse_pos, (int client_x, int client_y, double* out), {
	var c = document.getElementById('canvas');
	var pos = [client_x, client_y];
	if (c) {
		var s = getComputedStyle(c);
		var r = c.getBoundingClientRect();
		var dpr = window.devicePixelRatio || 1;
		var px = function(name) { return parseFloat(s[name]) || 0; };
		var snap = function(v) { return Math.round(v * dpr) / dpr; };
		var axis = function(start, size, name, before, after, pixels) {
			var lead = px('border' + before + 'Width') + px('padding' + before);
			var edges = lead + px('border' + after + 'Width') + px('padding' + after);
			var inner = px(name) - (s.boxSizing === 'border-box' ? edges : 0);
			if (!(inner > 0)) inner = Math.max(size - edges, 0);
			var css = size / (inner + edges) || 1;
			var from = snap(start + lead * css);
			var len = snap(start + (lead + inner) * css) - from;
			return { from: from, len: len, css: css, pixels: pixels, scale: len / pixels };
		};
		var ax = [axis(r.left, r.width, 'width', 'Left', 'Right', c.width),
		          axis(r.top, r.height, 'height', 'Top', 'Bottom', c.height)];
		var fit = s.objectFit;
		var place = (s.objectPosition || '').split(' ');
		var small = Math.min(ax[0].scale, ax[1].scale);
		var large = Math.max(ax[0].scale, ax[1].scale);
		for (var i = 0; i < 2; i++) {
			var a = ax[i];
			var scale = fit === 'contain' ? small : fit === 'cover' ? large : fit === 'none' ? a.css
			          : fit === 'scale-down' ? Math.min(small, a.css) : a.scale;
			if (!(scale > 0)) continue;
			var spare = a.len - a.pixels * scale;
			var at = place[i] || '50%';
			var off = parseFloat(at) || 0;
			off = at.indexOf('%') >= 0 ? spare * off / 100 : off * a.css;
			pos[i] = (pos[i] - a.from - off) / scale;
		}
	}
	HEAPF64[out >> 3] = pos[0];
	HEAPF64[(out >> 3) + 1] = pos[1];
});

static void compute_canvas_mouse_pos(const EmscriptenMouseEvent* evt, float* out_x, float* out_y) {
	double pos[2];
	canvas_mouse_pos((int) evt->clientX, (int) evt->clientY, pos);
	*out_x = (float) pos[0];
	*out_y = (float) pos[1];
}

// The place on the AVM1 stage, in twips. The buffer's first pixel is the top left of
// the movie's frame rectangle, which need not be 0,0 (stage_to_ndc holds where it is).
// kind: 0 a move, 1 the button down, 2 up. The frame loop replays the events between
// two frames (swf.c); 0 = it does not (an AVM2 movie, SWF_BUTTON_EVENTS=0), and the
// state is set at once, for the loop to sample.
extern int liveMouseEvent(int kind, float sx, float sy);
static void set_stage_mouse(SWFAppContext* app, int kind, float px, float py) {
	const float* m = app->stage_to_ndc;
	const float x0 = m != NULL && m[0] != 0.0f ? rintf(-(1.0f + m[12]) / m[0]) : 0.0f;
	const float y0 = m != NULL && m[5] != 0.0f ? rintf((1.0f - m[13]) / m[5]) : 0.0f;
	const float sx = px * 20.0f + x0, sy = py * 20.0f + y0;
	if (liveMouseEvent(kind, sx, sy)) return;
	if (kind == 1) app->mouse.clicked = 1;
	if (kind == 2) app->mouse.released = 1;
	if (kind != 0) app->mouse.button_down = kind == 1;
	app->mouse.stage_x = sx;
	app->mouse.stage_y = sy;
}

#ifdef SWF_AVM2
// AVM2 live mouse bridge (RWK-3, the 13c key-ring pattern): forward browser
// mouse events into the AVM2 input ring (drained by avm2_input_pump_tick).
// AVM2 ignores app_context->mouse; without this the AVM2 stage never sees
// MouseEvents in the browser, so menus are unreachable. Declared locally so
// this rendering TU stays free of AVM2 headers. See avm2_globals.h.
extern void avm2_input_inject_mouse(int kind, float x, float y, int button,
                                    int click_count);
#endif

static EM_BOOL on_mouse_move(int type, const EmscriptenMouseEvent* evt, void* ud) {
	(void)type; (void)ud;
	float px = 0.0f, py = 0.0f;
	compute_canvas_mouse_pos(evt, &px, &py);
	if (g_mouse_app_context) {
		set_stage_mouse(g_mouse_app_context, 0, px, py);
	}
#ifdef SWF_AVM2
	avm2_input_inject_mouse(0, px, py, (int) evt->button, 0);
#endif
	return EM_TRUE;
}

static EM_BOOL on_mouse_down(int type, const EmscriptenMouseEvent* evt, void* ud) {
	(void)type; (void)ud;
	float px = 0.0f, py = 0.0f;
	compute_canvas_mouse_pos(evt, &px, &py);
	if (g_mouse_app_context && evt->button == 0) {
		set_stage_mouse(g_mouse_app_context, 1, px, py);
	}
#ifdef SWF_AVM2
	if (evt->button <= 2) {
		// EmscriptenMouseEvent carries no DOM `detail` (click count), so
		// detect double-clicks here: second left-down within 500 ms and a
		// few pixels of the first. Reset after a double so a triple click
		// reads single-double-single, like the browser's own counter parity.
		static double last_left_down_ms = -1e9;
		static float last_left_x, last_left_y;
		int click_count = 1;
		if (evt->button == 0) {
			if (evt->timestamp - last_left_down_ms < 500.0 &&
			    px - last_left_x < 4.0f && last_left_x - px < 4.0f &&
			    py - last_left_y < 4.0f && last_left_y - py < 4.0f) {
				click_count = 2;
				last_left_down_ms = -1e9;
			} else {
				last_left_down_ms = evt->timestamp;
				last_left_x = px;
				last_left_y = py;
			}
		}
		avm2_input_inject_mouse(1, px, py, (int) evt->button, click_count);
	}
#endif
	return EM_TRUE;
}

static EM_BOOL on_mouse_up(int type, const EmscriptenMouseEvent* evt, void* ud) {
	(void)type; (void)ud;
	float px = 0.0f, py = 0.0f;
	compute_canvas_mouse_pos(evt, &px, &py);
	if (g_mouse_app_context && evt->button == 0) {
		set_stage_mouse(g_mouse_app_context, 2, px, py);
	}
#ifdef SWF_AVM2
	if (evt->button <= 2)
		avm2_input_inject_mouse(2, px, py, (int) evt->button, 0);
#endif
	return EM_TRUE;
}

// A button that went down on the canvas belongs to the movie until it is let go,
// wherever that is: the plug-in captured the mouse. The canvas hears nothing beyond its
// edge, so the window listens too. Three layers call the handlers above:
//   mouse_event    any event of the movie's, and what is held
//   on_canvas_*    the canvas's listeners
//   on_page_*      the window's, before the canvas's (capture phase): only while held
// Bits are those of MouseEvent.buttons.
static unsigned g_mouse_held;           // went down on the canvas, not let go yet
static unsigned g_mouse_let_go;         // let go for the movie, before the browser said so
static EmscriptenMouseEvent g_mouse_last;
static int g_mouse_page_type;           // the event the window's listener has handled, 0 = none
static EmscriptenMouseEvent g_mouse_page;

static unsigned mouse_button_bit(unsigned button)
{
	return button == 0 ? 1u : button == 1 ? 4u : button == 2 ? 2u : 0u;
}

static void mouse_event(int type, const EmscriptenMouseEvent* evt);

// Let go of `buttons` where the mouse was last seen: no mouseup will come, or has not.
static void mouse_let_go(unsigned buttons)
{
	for (unsigned button = 0; button < 3; button++)
	{
		if (!(buttons & g_mouse_held & mouse_button_bit(button))) continue;
		EmscriptenMouseEvent up = g_mouse_last;
		up.button = (unsigned short) button;
		mouse_event(EMSCRIPTEN_EVENT_MOUSEUP, &up);
	}
}

static void mouse_event(int type, const EmscriptenMouseEvent* evt)
{
	const unsigned bit = mouse_button_bit(evt->button);
	// A mouseup can be lost: to another window, a menu, a dialogue. The next event says
	// which buttons are down.
	if (type == EMSCRIPTEN_EVENT_MOUSEDOWN) mouse_let_go(~(unsigned) evt->buttons | bit);
	g_mouse_last = *evt;
	if (type == EMSCRIPTEN_EVENT_MOUSEMOVE)
	{
		on_mouse_move(type, evt, NULL);
		mouse_let_go(~(unsigned) evt->buttons);
		g_mouse_let_go &= evt->buttons;
	}
	else if (type == EMSCRIPTEN_EVENT_MOUSEDOWN)
	{
		g_mouse_held |= bit;
		g_mouse_let_go &= ~bit;
		on_mouse_down(type, evt, NULL);
	}
	else
	{
		const int told = (g_mouse_let_go & bit) != 0;
		g_mouse_held &= ~bit;
		g_mouse_let_go &= ~bit;
		if (!told) on_mouse_up(type, evt, NULL);
	}
}

static EM_BOOL on_canvas_mouse(int type, const EmscriptenMouseEvent* evt, void* ud)
{
	(void)ud;
	// The time alone does not tell two events apart: several can carry the same one.
	const EmscriptenMouseEvent* p = &g_mouse_page;
	const int heard = g_mouse_page_type == type && p->timestamp == evt->timestamp && p->button == evt->button
	                  && p->clientX == evt->clientX && p->clientY == evt->clientY;
	g_mouse_page_type = 0;
	if (!heard) mouse_event(type, evt);
	return EM_TRUE;
}

static EM_BOOL on_page_mouse(int type, const EmscriptenMouseEvent* evt, void* ud)
{
	(void)ud;
	if (g_mouse_held)
	{
		g_mouse_page_type = type;
		g_mouse_page = *evt;
		mouse_event(type, evt);
	}
	return EM_FALSE;   // the page's own business goes on
}

// The wheel. Flash's `delta` is in lines, up is positive; on Windows a notch is the
// "lines to scroll" of the mouse settings, 3 by default. A browser makes 100 CSS pixels
// of those 3 lines, or says 3 lines (Firefox). A touchpad sends less than a line at a
// time: the rest is kept for the next event.
//
// The page scrolls unless the movie uses the wheel: a listener that would hear this
// event, or a text field under the mouse that has more lines than it shows. With Ctrl
// (also a pinch on a touchpad) it is the browser's zoom, never the movie's.
extern int liveWheelEvent(SWFAppContext* app_context, int lines);
#ifdef SWF_AVM2
extern int avm2_input_inject_wheel(SWFAppContext* app_context, int lines);
#endif

static EM_BOOL on_wheel(int type, const EmscriptenWheelEvent* evt, void* ud)
{
	(void)type; (void)ud;
	static double rest;
	if (g_mouse_app_context == NULL || evt->mouse.ctrlKey || evt->deltaY == 0.0) return EM_FALSE;
	// The wheel acts on what is under the mouse, which can be new after a scroll.
	if (evt->mouse.clientX != g_mouse_last.clientX || evt->mouse.clientY != g_mouse_last.clientY)
		mouse_event(EMSCRIPTEN_EVENT_MOUSEMOVE, &evt->mouse);
	const double lines = -evt->deltaY * (evt->deltaMode == DOM_DELTA_PIXEL ? 0.03
	                                   : evt->deltaMode == DOM_DELTA_PAGE ? 3.0 : 1.0);
	if (rest * lines < 0.0) rest = 0.0;
	rest += lines;
	const int whole = (int) (rest + (rest < 0.0 ? -1e-6 : 1e-6));
	rest -= whole;
#ifdef SWF_AVM2
	return avm2_input_inject_wheel(g_mouse_app_context, whole) ? EM_TRUE : EM_FALSE;
#else
	return liveWheelEvent(g_mouse_app_context, whole) ? EM_TRUE : EM_FALSE;
#endif
}

// A finger. By default it is the browser's: a tap comes as mouse events, a drag scrolls
// the page and the movie hears nothing. A page whose canvas has `touch-action: none`
// has given the finger to the movie: the first one then is the mouse with its button
// down. The game page templates set it; the recompiler page and the demo page do not.
EM_JS(int, canvas_takes_touch, (void), {
	var c = document.getElementById('canvas');
	return c && getComputedStyle(c).touchAction === 'none' ? 1 : 0;
});

static EM_BOOL on_touch(int type, const EmscriptenTouchEvent* evt, void* ud)
{
	(void)ud;
	static int finger, down;
	if (!down && (type != EMSCRIPTEN_EVENT_TOUCHSTART || !canvas_takes_touch())) return EM_FALSE;
	for (int i = 0; i < evt->numTouches; i++)
	{
		const EmscriptenTouchPoint* t = &evt->touches[i];
		if (!t->isChanged) continue;
		if (type == EMSCRIPTEN_EVENT_TOUCHSTART ? down || !t->onTarget : !down || t->identifier != finger) continue;
		EmscriptenMouseEvent m = {0};
		m.timestamp = evt->timestamp;
		m.clientX = t->clientX;
		m.clientY = t->clientY;
		m.ctrlKey = evt->ctrlKey; m.shiftKey = evt->shiftKey;
		m.altKey = evt->altKey; m.metaKey = evt->metaKey;
		m.buttons = 1;
		if (type == EMSCRIPTEN_EVENT_TOUCHSTART)
		{
			finger = t->identifier;
			down = 1;
			EmscriptenMouseEvent there = m;
			there.buttons = 0;
			mouse_event(EMSCRIPTEN_EVENT_MOUSEMOVE, &there);
			mouse_event(EMSCRIPTEN_EVENT_MOUSEDOWN, &m);
			// No mouse events come from a touch the movie takes, so no focus either.
			EM_ASM({ var c = document.getElementById('canvas'); if (c) c.focus(); });
		}
		else if (type == EMSCRIPTEN_EVENT_TOUCHMOVE) mouse_event(EMSCRIPTEN_EVENT_MOUSEMOVE, &m);
		else
		{
			down = 0;
			m.buttons = 0;
			mouse_event(EMSCRIPTEN_EVENT_MOUSEUP, &m);
		}
	}
	return EM_TRUE;
}

#ifdef SWF_AVM2
// AVM2 live-input bridge (Stage 13c): forward browser key events into the AVM2
// KeyboardEvent queue (drained by avm2_input_pump_tick each frame). Declared
// locally so this rendering TU stays free of AVM2 headers; only compiled in the
// AVM2 build, where avm2_display.c defines the symbol. See avm2_globals.h.
extern void avm2_input_inject_key(int is_down, int key_code,
                                  int char_code, int key_location);
#endif

static EM_BOOL on_key_down(int type, const EmscriptenKeyboardEvent* evt, void* ud) {
	(void)type; (void)ud;
	if (g_mouse_app_context) {
		int code = evt->keyCode;
		if (code >= 0 && code < 256) {
			g_mouse_app_context->keys.down[code] = 1;
			// Latch a press-edge so swf.c can dispatch keyPress / keyDown
			// even if a paired keyup arrives in the same 60Hz tick.
			g_mouse_app_context->keys.edge_down[code] = 1;
		}
		g_mouse_app_context->keys.last_key_down = code;
		g_mouse_app_context->keys.last_key_ascii = evt->which;
	}
#ifdef SWF_AVM2
	// AVM2 ignores app_context->keys; feed its own KeyboardEvent queue instead.
	avm2_input_inject_key(1, evt->keyCode, (int) evt->which, (int) evt->location);
#endif
	// When a text field is focused, the browser must still emit the `keypress`
	// event that drives text input — and preventDefault() on keydown cancels it.
	// So for a focused field, only preventDefault the non-character navigation /
	// editing keys (which never produce a keypress anyway, and whose browser
	// defaults — scroll, back-navigation, tab-out — we don't want); let printable
	// keys (incl. space) through so keypress fires. With no field focused, keep
	// the original behavior (preventDefault everything) so game canvases don't
	// scroll the page on arrows/space.
	extern int ng_is_textfield_focused(void);
	if (ng_is_textfield_focused()) {
		int code = evt->keyCode;
		switch (code) {
			case 8:  // Backspace (browser back-nav)
			case 9:  // Tab (focus-out)
			case 33: case 34:            // PageUp / PageDown
			case 35: case 36:            // End / Home
			case 37: case 38: case 39: case 40: // arrows
			case 46:                     // Delete
				return EM_TRUE;          // preventDefault — no keypress lost
			default:
				return EM_FALSE;         // printable keys: let keypress fire
		}
	}
	// Prevent default for arrow keys / space to stop page scrolling
	return EM_TRUE;
}

static EM_BOOL on_key_up(int type, const EmscriptenKeyboardEvent* evt, void* ud) {
	(void)type; (void)ud;
	if (g_mouse_app_context) {
		int code = evt->keyCode;
		if (code >= 0 && code < 256) {
			g_mouse_app_context->keys.down[code] = 0;
			g_mouse_app_context->keys.edge_up[code] = 1;
		}
	}
#ifdef SWF_AVM2
	avm2_input_inject_key(0, evt->keyCode, (int) evt->which, (int) evt->location);
#endif
	return EM_TRUE;
}

// Text input: ring buffer of typed Unicode codepoints (from emscripten
// keypress events, which fire AFTER dead-key composition and IME). Drained
// per-frame by swf.c into actionTextFieldInput.
#define TEXT_INPUT_RING_SIZE 64
int g_text_input_ring[TEXT_INPUT_RING_SIZE];
int g_text_input_ring_head = 0;  // write position (next free)
int g_text_input_ring_tail = 0;  // read position (next to consume)

static EM_BOOL on_keypress(int type, const EmscriptenKeyboardEvent* evt, void* ud) {
	(void)type; (void)ud;
	if (!g_mouse_app_context) return EM_TRUE;
	int cp = evt->charCode ? evt->charCode : evt->which;
	if (cp <= 0) return EM_TRUE;
	int next = (g_text_input_ring_head + 1) % TEXT_INPUT_RING_SIZE;
	if (next == g_text_input_ring_tail) return EM_TRUE;  // ring full — drop
	g_text_input_ring[g_text_input_ring_head] = cp;
	g_text_input_ring_head = next;
	return EM_TRUE;
}

// Window-blur flag — set by on_blur, drained per-frame in swf.c.
int g_window_focus_lost = 0;

static EM_BOOL on_blur(int type, const EmscriptenFocusEvent* evt, void* ud) {
	(void)type; (void)evt; (void)ud;
	g_window_focus_lost = 1;
	// The mouseup can go to the other window. If it still comes here, it is not told twice.
	const unsigned held = g_mouse_held;
	mouse_let_go(held);
	g_mouse_let_go |= held;
	return EM_TRUE;
}

// IME (composition) state — emscripten has no native compositionstart/end
// callback, so we register listeners via EM_JS and bridge into these
// globals. swf.c drains them per-frame and dispatches actionTextFieldImeCompose
// / actionTextFieldImeCommit.
//
// During composition: g_ime_compose_text holds the current composition string.
// On compositionupdate: g_ime_compose_pending=1, swf.c calls Compose with text
//   and the caret position (set to end of text).
// On compositionend: g_ime_commit_pending=1, swf.c calls Commit with the
//   final text. Also clears any pending compose state.
#define IME_TEXT_BUF_SIZE 256
char g_ime_compose_text[IME_TEXT_BUF_SIZE];
char g_ime_commit_text[IME_TEXT_BUF_SIZE];
int  g_ime_compose_pending = 0;
int  g_ime_commit_pending  = 0;

EM_JS(void, ng_register_ime_listeners, (), {
	var c = document.getElementById('canvas');
	if (!c) return;
	c.addEventListener('compositionstart', function(e) {
		// Mark composition active — swf.c will start sending Compose calls.
		Module._ng_ime_compose_set('');
	});
	c.addEventListener('compositionupdate', function(e) {
		Module._ng_ime_compose_set(e.data || '');
	});
	c.addEventListener('compositionend', function(e) {
		Module._ng_ime_commit_set(e.data || '');
	});
});

// Called from JS via EM_ASM_INT-style bridging. Simple ASCII-truncation
// for the buffer; non-ASCII codepoints in compose text get UTF-8-encoded
// by the JS engine, which we accept as-is (the runtime decodes UTF-8).
EMSCRIPTEN_KEEPALIVE
void ng_ime_compose_set(const char* text) {
	if (!text) text = "";
	size_t n = 0;
	while (text[n] && n < IME_TEXT_BUF_SIZE - 1) { g_ime_compose_text[n] = text[n]; n++; }
	g_ime_compose_text[n] = '\0';
	g_ime_compose_pending = 1;
}

EMSCRIPTEN_KEEPALIVE
void ng_ime_commit_set(const char* text) {
	if (!text) text = "";
	size_t n = 0;
	while (text[n] && n < IME_TEXT_BUF_SIZE - 1) { g_ime_commit_text[n] = text[n]; n++; }
	g_ime_commit_text[n] = '\0';
	g_ime_commit_pending = 1;
}
#endif

// ---------------------------------------------------------------------------
// render_webgpu_new
// ---------------------------------------------------------------------------
WebGPURenderContext* render_webgpu_new(void)
{
	WebGPURenderContext* ctx = calloc(1, sizeof(WebGPURenderContext));
	// Default background is white when the SWF has no SetBackgroundColor tag
	// (matches Flash Player behavior). tagSetBackgroundColor overrides this
	// during recompiled tag execution.
	ctx->red = 255;
	ctx->green = 255;
	ctx->blue = 255;
	return ctx;
}

// Test knob: clamp the texture-array layer limit (see the device request in
// render_webgpu_init). The env var wins over a compiled-in -D default.
static u32 gpu_layer_knob(void)
{
	const char* e = getenv("SWF_GPU_MAX_TEXTURE_ARRAY_LAYERS");
	if (e != NULL && *e != '\0') return (u32)strtoul(e, NULL, 10);
#ifdef SWF_GPU_MAX_TEXTURE_ARRAY_LAYERS
	return (u32)(SWF_GPU_MAX_TEXTURE_ARRAY_LAYERS);
#else
	return 0;
#endif
}

// ---------------------------------------------------------------------------
// render_webgpu_init
// ---------------------------------------------------------------------------
void render_webgpu_init(SWFAppContext* app_context, WebGPURenderContext* ctx)
{
	RENDER_INIT_LOG("[render] init: start (%dx%d, %u static bitmaps)", ctx->width, ctx->height,
	                (unsigned)ctx->bitmap_count);
	ctx->current_bitmap = 0;
	ctx->bitmap_static_built = 0;
	// 8 u32 per static slot: {content_w, content_h, padded_w, padded_h}, {pool, layer, 0, 0}.
	ctx->bitmap_sizes = (u32*)HALLOC(8 * sizeof(u32) * ctx->bitmap_count);
	ctx->bitmap_ptrs = (const u8**)HALLOC(sizeof(const u8*) * ctx->bitmap_count);
	// Callers (swf.c::swfStart, avm2_display.c) may pre-set the dynamic source
	// limit before renderer_init; only apply the default floor when unset.
	if (ctx->dynamic_bitmap_max_w == 0) ctx->dynamic_bitmap_max_w = 256;
	if (ctx->dynamic_bitmap_max_h == 0) ctx->dynamic_bitmap_max_h = 256;

	// --- Create WebGPU instance ---
	WGPUInstanceDescriptor inst_desc = {0};
	ctx->instance = wgpuCreateInstance(&inst_desc);
	assert(ctx->instance != NULL);

	// --- Create surface ---
#ifdef OFFSCREEN_RENDER
	// Headless mode: no surface, no window
	ctx->surface = NULL;
#elif defined(__EMSCRIPTEN__)
	WGPUEmscriptenSurfaceSourceCanvasHTMLSelector canvas_src = {0};
	canvas_src.chain.sType = WGPUSType_EmscriptenSurfaceSourceCanvasHTMLSelector;
	canvas_src.selector = WGPU_LABEL("#canvas");

	WGPUSurfaceDescriptor surf_desc = {0};
	surf_desc.nextInChain = (const WGPUChainedStruct*)&canvas_src;
	ctx->surface = wgpuInstanceCreateSurface(ctx->instance, &surf_desc);
#else
	// Native: create SDL window and use sdl3webgpu bridge
	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		fprintf(stderr, "Failed to init SDL: %s\n", SDL_GetError());
		exit(EXIT_FAILURE);
	}
	ctx->window = SDL_CreateWindow("TestSWFRecompiled", ctx->width, ctx->height,
	                               SDL_WINDOW_RESIZABLE);
	assert(ctx->window != NULL);

	ctx->surface = SDL_GetWGPUSurface(ctx->instance, ctx->window);
#endif
#ifndef OFFSCREEN_RENDER
	assert(ctx->surface != NULL);
#endif

	// --- Request adapter ---
	{
		WGPURequestAdapterOptions opts = {0};
#ifdef OFFSCREEN_RENDER
		opts.compatibleSurface = NULL;  // No surface in headless mode
#else
		opts.compatibleSurface = ctx->surface;
#endif
		opts.powerPreference = WGPUPowerPreference_HighPerformance;
#if defined(RENDER_COUNTERS) && defined(OFFSCREEN_RENDER)
		if (getenv("RENDER_NULL") != NULL) opts.backendType = WGPUBackendType_Null;
#endif

		request_adapter_sync(ctx, &opts);
		assert(ctx->adapter != NULL);
		RENDER_INIT_LOG("[render] init: adapter %s", ctx->adapter ? "ok" : "NULL");
	}

	// --- Request device ---
	{
		WGPUDeviceDescriptor dev_desc = {0};
		dev_desc.label = WGPU_LABEL("swf_device");
		dev_desc.defaultQueue.label = WGPU_LABEL("swf_queue");
		dev_desc.uncapturedErrorCallbackInfo.callback = on_uncaptured_error;
#if defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)
		dev_desc.deviceLostCallbackInfo.mode = WGPUCallbackMode_AllowSpontaneous;
		dev_desc.deviceLostCallbackInfo.callback = on_device_lost;
#endif

		// Request the adapter's full limits rather than the WebGPU defaults.
		// The default maxTextureArrayLayers is 256, but the gradient (and bitmap)
		// texture arrays use one layer per distinct gradient/bitmap — content-heavy
		// SWFs (e.g. Meteor Storm: 519 gradients) blow past 256, which makes the
		// array-texture creation fail. An invalid texture poisons the bind group
		// and silently drops EVERY command buffer that references it (including the
		// clear + MSAA resolve), so the offscreen target reads back as fully
		// transparent black. Requesting the adapter maximum (often 2048 layers,
		// larger buffer sizes) lets these games render. Limits queried from the
		// adapter are by definition grantable.
		//
		// Test knob SWF_GPU_MAX_TEXTURE_ARRAY_LAYERS (env var, or a -D of the same
		// name; off by default): request at most that many layers, and have the
		// pool code plan for at most that many. lavapipe (every native graphics
		// run) grants 2048, so without the knob a native run never sees the
		// 256-layer wall SwiftShader and the WebGPU defaults impose; with it set
		// to 256 the device really enforces 256 (WebGPU never grants a device
		// less than the default, so smaller values only clamp the planner).
		u32 layer_knob = gpu_layer_knob();
		WGPULimits adapter_limits = WGPU_LIMITS_INIT;
		WGPULimits required_limits = WGPU_LIMITS_INIT;
		if (wgpuAdapterGetLimits(ctx->adapter, &adapter_limits) == WGPUStatus_Success) {
			required_limits = adapter_limits;
			required_limits.nextInChain = NULL;
			if (layer_knob && required_limits.maxTextureArrayLayers > layer_knob)
				required_limits.maxTextureArrayLayers = layer_knob < 256 ? 256 : layer_knob;
			dev_desc.requiredLimits = &required_limits;
		}

		request_device_sync(ctx, &dev_desc);
		assert(ctx->device != NULL);
		RENDER_INIT_LOG("[render] init: device %s", ctx->device ? "ok" : "NULL");

		// What the device actually grants is what every texture array must fit.
		// Fall back to the WebGPU defaults, which every device guarantees.
		ctx->max_texture_array_layers = 256;
		ctx->max_texture_dimension_2d = 8192;
		WGPULimits device_limits = WGPU_LIMITS_INIT;
		if (wgpuDeviceGetLimits(ctx->device, &device_limits) == WGPUStatus_Success) {
			ctx->max_texture_array_layers = device_limits.maxTextureArrayLayers;
			ctx->max_texture_dimension_2d = device_limits.maxTextureDimension2D;
		}
		if (layer_knob && ctx->max_texture_array_layers > layer_knob)
			ctx->max_texture_array_layers = layer_knob;
		bitmap_pool_log("[render] device limits: maxTextureArrayLayers %u%s, "
		                "maxTextureDimension2D %u", ctx->max_texture_array_layers,
		                layer_knob ? " (SWF_GPU_MAX_TEXTURE_ARRAY_LAYERS)" : "",
		                ctx->max_texture_dimension_2d);
	}

	// --- Configure surface (or create offscreen texture for headless) ---
	ctx->surface_format = WGPUTextureFormat_BGRA8Unorm;

#ifdef OFFSCREEN_RENDER
	// Create offscreen render target texture (used as MSAA resolve target)
	{
		WGPUTextureDescriptor offscreen_desc = {0};
		offscreen_desc.label = WGPU_LABEL("offscreen_target");
		offscreen_desc.dimension = WGPUTextureDimension_2D;
		offscreen_desc.size = (WGPUExtent3D){ctx->width, ctx->height, 1};
		offscreen_desc.format = ctx->surface_format;
		offscreen_desc.usage = WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_CopySrc;
		offscreen_desc.mipLevelCount = 1;
		offscreen_desc.sampleCount = 1;
		ctx->offscreen_texture = wgpuDeviceCreateTexture(ctx->device, &offscreen_desc);
		assert(ctx->offscreen_texture != NULL);
		ctx->offscreen_view = wgpuTextureCreateView(ctx->offscreen_texture, NULL);

		// Create staging buffer for readback
		size_t row_bytes = (size_t)ctx->width * 4;
		// WebGPU requires bytesPerRow aligned to 256
		size_t aligned_row = (row_bytes + 255) & ~(size_t)255;
		ctx->readback_row_stride = aligned_row;
		WGPUBufferDescriptor buf_desc = {0};
		buf_desc.label = WGPU_LABEL("readback_buffer");
		buf_desc.size = aligned_row * ctx->height;
		buf_desc.usage = WGPUBufferUsage_CopyDst | WGPUBufferUsage_MapRead;
		buf_desc.mappedAtCreation = false;
		ctx->readback_buffer = wgpuDeviceCreateBuffer(ctx->device, &buf_desc);
		assert(ctx->readback_buffer != NULL);
	}
#else
	WGPUSurfaceConfiguration surf_config = {0};
	surf_config.device = ctx->device;
	surf_config.format = ctx->surface_format;
	// CopySrc: complex blend modes snapshot the resolved frame as their backdrop.
	surf_config.usage = WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_CopySrc;
	surf_config.alphaMode = WGPUCompositeAlphaMode_Auto;
	surf_config.width = ctx->width;
	surf_config.height = ctx->height;
	surf_config.presentMode = WGPUPresentMode_Fifo;
	wgpuSurfaceConfigure(ctx->surface, &surf_config);
	RENDER_INIT_LOG("[render] init: surface configured %dx%d", ctx->width, ctx->height);
#endif

	// --- Create all GPU resources ---
	create_dummy_texture(ctx);
	RENDER_INIT_LOG("[render] init: %s done", "create_dummy_texture");
	create_buffers_and_upload(ctx);
	RENDER_INIT_LOG("[render] init: %s done", "create_buffers_and_upload");
	create_textures(ctx);
	RENDER_INIT_LOG("[render] init: %s done", "create_textures");
	create_pipelines(ctx);
	RENDER_INIT_LOG("[render] init: %s done", "create_pipelines");
	create_bind_groups(ctx);
	RENDER_INIT_LOG("[render] init: %s done", "create_bind_groups");

	// --- Run compute pass to invert gradient matrices ---
	size_t num_gradients = ctx->uninv_mat_data_size / (16 * sizeof(float));
	if (num_gradients > 0)
	{
		run_compute_pass(ctx);
		RENDER_INIT_LOG("[render] init: compute pass done");
		// Recreate bind groups after compute (inv_mat_buffer now has data)
		// Actually the buffer is the same, just the contents changed, so
		// the bind group remains valid.
	}

	// --- Register mouse input callbacks (WASM only, not headless) ---
#if defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)
	g_mouse_app_context = app_context;
	emscripten_set_mousemove_callback("#canvas", NULL, 0, on_canvas_mouse);
	emscripten_set_mousedown_callback("#canvas", NULL, 0, on_canvas_mouse);
	emscripten_set_mouseup_callback("#canvas", NULL, 0, on_canvas_mouse);
	emscripten_set_mousemove_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, NULL, 1, on_page_mouse);
	emscripten_set_mouseup_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, NULL, 1, on_page_mouse);
	emscripten_set_wheel_callback("#canvas", NULL, 0, on_wheel);
	emscripten_set_touchstart_callback("#canvas", NULL, 0, on_touch);
	emscripten_set_touchmove_callback("#canvas", NULL, 0, on_touch);
	emscripten_set_touchend_callback("#canvas", NULL, 0, on_touch);
	emscripten_set_touchcancel_callback("#canvas", NULL, 0, on_touch);
	// Make canvas focusable, auto-focus, and re-focus on click
	EM_ASM({
		var c = document.getElementById('canvas');
		if (c) {
			c.setAttribute('tabindex', '0');
			c.style.outline = 'none';
			c.focus();
			c.addEventListener('mousedown', function() { c.focus(); });
		}
	});
	emscripten_set_keydown_callback("#canvas", NULL, 0, on_key_down);
	emscripten_set_keyup_callback("#canvas", NULL, 0, on_key_up);
	emscripten_set_keypress_callback("#canvas", NULL, 0, on_keypress);
	emscripten_set_blur_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, NULL, 0, on_blur);
	ng_register_ime_listeners();
#endif

	// Mark renderer as ready only if critical objects were created
	if (ctx->device && ctx->render_pipeline && ctx->queue)
		ctx->renderer_ok = 1;
	else
		fprintf(stderr, "Warning: WebGPU renderer not fully initialized, rendering disabled\n");
}

// ---------------------------------------------------------------------------
// create_buffers_and_upload: create GPU buffers and upload static data
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Bitmap texture pools
// ---------------------------------------------------------------------------
// Until 2026-09-02 every bitmap of the movie (plus a dynamic reserve) lived in
// ONE texture_2d_array whose layer was (widest+1) x (tallest+1) over ALL of
// them — two unrelated bitmaps set the envelope. The original Seedling has a
// 4480x82 strip and a 486x1106 image among 284 bitmaps holding 13 MiB of
// pixels; the array came to 4481x1107x284x4 B = 5.25 GiB, D3D12 refused it and
// the canvas stayed black (in-browser-recompiler-refresh-assessment.md §8).
//
// Now there are BITMAP_POOL_COUNT arrays, bound separately (fragment bindings
// 4..15) and selected per fragment by the WGSL sample_bitmap():
//   * static pools 0..7 — size classes by max(w+1, h+1) <= 64, 128, 256, 512,
//     1024, 2048, 4096, and everything larger. Each pool's layer is the
//     bounding box of ITS members, so Seedling's two outliers cost two
//     4481x1107 layers (40 MB) instead of 284 of them. Built in
//     render_webgpu_finalize_bitmaps, once every static size is known (the
//     recompiler emits all defineBitmap calls, then finalizeBitmaps, in
//     tag_init — before the first frame).
//   * dynamic pools 8..11 — nominal squares of 256, 512, 1024 (each clipped to
//     dynamic_bitmap_max) and the full dynamic_bitmap_max box. A dynamic draw
//     takes the first pool its source fits. A pool is created on first use
//     and DOUBLES its layer count when a frame exhausts it (up to
//     dynamic_pool_cap), so nothing is allocated for sizes a movie never
//     draws — an AVM2 movie raises dynamic_bitmap_max to its largest embedded
//     bitmap (avm2_display.c), which used to size every dynamic layer.
// Layer contents are unchanged: a bitmap sits at the layer origin with the
// same +1 edge-clamp row/column, and the rest of the layer is transparent
// (never written; WebGPU zero-initialises), so a clipped static fill reading
// past its bitmap still reads transparent. Dynamic layers ARE rewritten every
// frame, so the one dynamic path with arbitrary geometry (beginBitmapFill,
// clipped) clamps its UVs to the content in the shader (style bit 11).
//
// Slots: vertex data still names a bitmap SLOT — the recompiler's static
// bitmap index, or dynamic_bitmap_base + a per-frame counter — and the
// bitmap_sizes table maps a slot to {content, padded} and {pool, layer}.

// Per-frame dynamic slots (table + inverse-matrix entries), shared by the
// four dynamic pools (each capped at MAX_DYNAMIC_BITMAPS_GROWN layers).
#define MAX_DYNAMIC_BITMAP_SLOTS 512
// Dynamic pool growth. 64 is the floor every layer size keeps (a frame
// issuing <= 64 dynamic draws of one class never truncates, as before); the
// ceiling is reached when layers are cheap against DYNAMIC_BITMAP_VRAM_BUDGET.
#define MAX_DYNAMIC_BITMAPS 64
#define MAX_DYNAMIC_BITMAPS_GROWN 128
#define DYNAMIC_POOL_INITIAL_LAYERS 16
#define DYNAMIC_BITMAP_VRAM_BUDGET ((size_t)384 * 1024 * 1024)
// A single texture allocation must also fit the DRIVER's
// maxMemoryAllocationSize: Mesa lavapipe (CI and every local --mode=graphics
// run, forced by verify_output.py's VK_ICD_FILENAMES) reports exactly 2 GiB.
// Measured on from_shumway/acid/acid-large (3613x2681 layers, 36.95 MB each):
// 54 layers allocate, 55 return VK_ERROR_OUT_OF_DEVICE_MEMORY, after which Dawn
// drops every command buffer that binds the texture and the run reads back
// empty. 1.5 GiB keeps 25% headroom. It is the one clamp that may take a
// dynamic pool below the 64-layer floor: under-allocating costs dropped
// dynamic draws, breaching the allocator costs the entire frame.
#define BITMAP_ARRAY_HARD_LIMIT ((size_t)1536 * 1024 * 1024)

#define BITMAP_POOL_BINDING_BASE 4

static void rebuild_fragment_sampler_bg(WebGPURenderContext* ctx);

// Pool allocations are the VRAM number that matters for a movie: log them to
// the browser console (emscripten_log goes straight to console.log, never
// through Module.print, so browser-side trace capture is untouched) and,
// natively, to stderr when SWF_WARN_BITMAP_CAP is set (the same gate as the
// capacity notice below).
static void bitmap_pool_log(const char* fmt, ...)
{
	char buf[256];
	va_list ap;
	va_start(ap, fmt);
	vsnprintf(buf, sizeof(buf), fmt, ap);
	va_end(ap);
#if defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)
	emscripten_log(EM_LOG_CONSOLE, "%s", buf);
#else
	if (getenv("SWF_WARN_BITMAP_CAP") != NULL) fprintf(stderr, "%s\n", buf);
#endif
}

// One legible report for a renderer texture that cannot be made within the
// device's limits, or whose creation failed. An over-limit texture is not a
// crash: it is an invalid handle, which invalidates the bind group holding it,
// which drops every command buffer that binds that group. The movie keeps
// ticking and the canvas stays black, and the only symptom used to be a
// validation error per frame (4,458 in 30 s on a pre-pool Seedling under
// SwiftShader). Printed ONCE (browser: console.error, always; native: stderr
// under SWF_WARN_BITMAP_CAP); every later report only counts.
// window.__swfGpu.texFail counts reports, .texMsg holds the first.
static u32 g_texture_problems = 0;
static void render_texture_problem(const char* fmt, ...)
{
	char buf[384];
	va_list ap;
	va_start(ap, fmt);
	vsnprintf(buf, sizeof(buf), fmt, ap);
	va_end(ap);
	g_texture_problems++;
#if defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)
	if (g_texture_problems == 1) emscripten_log(EM_LOG_CONSOLE | EM_LOG_ERROR, "%s", buf);
	EM_ASM({
		var g = globalThis.__swfGpu || (globalThis.__swfGpu = { lost: 0, stalls: 0 });
		g.texFail = (g.texFail | 0) + 1;
		if (!g.texMsg) g.texMsg = UTF8ToString($0);
	}, buf);
#else
	if (g_texture_problems == 1 && getenv("SWF_WARN_BITMAP_CAP") != NULL)
		fprintf(stderr, "%s\n", buf);
#endif
}

// Creation failures the planning above cannot foresee (out of memory, a limit
// this file does not check) are caught by an error scope around each texture
// array's creation and reported through render_texture_problem instead of the
// uncaptured-error stream. The label is a string literal, so it outlives the
// (possibly asynchronous) callback.
static void on_texture_scope_popped(WGPUPopErrorScopeStatus status, WGPUErrorType type,
                                    struct WGPUStringView message, void* u1, void* u2)
{
	(void)u2;
	// Only the two types these scopes filter for. A pop that REJECTS (the
	// device was lost while it was pending: "Instance dropped in
	// popErrorScope") comes back from emdawnwebgpu as Success + Unknown, and is
	// not a creation failure; the device-lost path reports that.
	if (status != WGPUPopErrorScopeStatus_Success) return;
	if (type != WGPUErrorType_Validation && type != WGPUErrorType_OutOfMemory) return;
	render_texture_problem("[render] GPU texture \"%s\" could not be created, so nothing "
	                       "that samples it will draw: %.*s", (const char*)u1,
	                       (int)(message.length > 240 ? 240 : message.length),
	                       message.data ? message.data : "");
}

static void texture_scope_push(WebGPURenderContext* ctx)
{
	wgpuDevicePushErrorScope(ctx->device, WGPUErrorFilter_OutOfMemory);
	wgpuDevicePushErrorScope(ctx->device, WGPUErrorFilter_Validation);
}

static void texture_scope_pop(WebGPURenderContext* ctx, const char* label)
{
	WGPUPopErrorScopeCallbackInfo cb = {0};
	cb.mode = WGPUCallbackMode_AllowSpontaneous;
	cb.callback = on_texture_scope_popped;
	cb.userdata1 = (void*)label;
	wgpuDevicePopErrorScope(ctx->device, cb);  // Validation
	wgpuDevicePopErrorScope(ctx->device, cb);  // OutOfMemory
}

// Static pool membership (2026-09-11, bitmap-pool-layer-cap slice). A static
// pool used to take one layer per member of its size class with no cap, so a
// movie with more than maxTextureArrayLayers bitmaps in one class (256 on
// SwiftShader and under the WebGPU default limits; 2048+ on real GPUs and
// lavapipe) created an invalid texture and rendered black. Membership is now
// planned against the DEVICE's limits, read back after device creation:
//   * a pool holds at most max_texture_array_layers members, and at most
//     BITMAP_ARRAY_HARD_LIMIT bytes (lavapipe's 2 GiB allocation ceiling);
//   * a class that would exceed either keeps its SMALLEST members and spills
//     the rest into the next pool up, whose layer box grows to take them if it
//     has to (the spilled bitmaps are the largest of their class, and the next
//     class is larger anyway, so the box rarely moves);
//   * a bitmap wider or taller than maxTextureDimension2D - 1 fits no layer,
//     and neither does whatever the last pool cannot hold: those slots name
//     BITMAP_POOL_NONE, which sample_bitmap() reads as transparent, and
//     render_texture_problem reports them once.
// Spilling needs no new binding and no shader change, and costs VRAM only
// where a class actually overflows: the spilled layers take the larger
// pool's box. Under the limits every class keeps exactly its own members, so
// the layout (and every pixel) is the plain size-class one.
#define BITMAP_POOL_NONE 0xFFu

// qsort order for a class's candidates: smallest first (max side, then area,
// then slot, so the plan is deterministic). qsort takes no context pointer.
static const u32* g_bitmap_sort_sizes;
static int bitmap_size_cmp(const void* a, const void* b)
{
	u32 i = *(const u32*)a, j = *(const u32*)b;
	const u32* sz = g_bitmap_sort_sizes;
	u32 wi = sz[8 * i], hi = sz[8 * i + 1], wj = sz[8 * j], hj = sz[8 * j + 1];
	u32 mi = wi > hi ? wi : hi, mj = wj > hj ? wj : hj;
	if (mi != mj) return mi < mj ? -1 : 1;
	unsigned long long ai = (unsigned long long)wi * hi, aj = (unsigned long long)wj * hj;
	if (ai != aj) return ai < aj ? -1 : 1;
	return i < j ? -1 : (i > j ? 1 : 0);
}

// Static size class of a (w x h) bitmap: smallest k with max(w,h)+1 <= 64<<k.
static u32 bitmap_static_class(u32 w, u32 h)
{
	u32 m = (w > h ? w : h) + 1;
	u32 t = 64;
	for (u32 k = 0; k + 1 < BITMAP_STATIC_POOLS; k++, t <<= 1)
		if (m <= t) return k;
	return BITMAP_STATIC_POOLS - 1;
}

// Layer size of dynamic pool d (0-based among the dynamic pools).
static void dynamic_pool_dims(WebGPURenderContext* ctx, u32 d, u32* pw, u32* ph)
{
	static const u32 nominal[BITMAP_DYNAMIC_POOLS - 1] = { 256, 512, 1024 };
	u32 mw = ctx->dynamic_bitmap_max_w, mh = ctx->dynamic_bitmap_max_h;
	if (d + 1 < BITMAP_DYNAMIC_POOLS)
	{
		if (mw > nominal[d]) mw = nominal[d];
		if (mh > nominal[d]) mh = nominal[d];
	}
	// The layer must fit maxTextureDimension2D. dynamic_bitmap_max is raised
	// by callers to the movie's largest embedded bitmap (avm2_display.c) with
	// no GPU cap; a larger source now fits no pool and its draw is dropped
	// (dynamic_bitmap_acquire), instead of making the whole bind group invalid.
	u32 dmax = ctx->max_texture_dimension_2d ? ctx->max_texture_dimension_2d - 1 : 8191;
	if (mw > dmax) mw = dmax;
	if (mh > dmax) mh = dmax;
	*pw = mw + 1;
	*ph = mh + 1;
}

static u32 dynamic_pool_cap(WebGPURenderContext* ctx, u32 pw, u32 ph)
{
	size_t layer_bytes = (size_t)pw * (size_t)ph * 4;
	size_t cap = DYNAMIC_BITMAP_VRAM_BUDGET / layer_bytes;
	if (cap > MAX_DYNAMIC_BITMAPS_GROWN) cap = MAX_DYNAMIC_BITMAPS_GROWN;
	if (cap < MAX_DYNAMIC_BITMAPS) cap = MAX_DYNAMIC_BITMAPS;
	size_t hard = BITMAP_ARRAY_HARD_LIMIT / layer_bytes;
	if (cap > hard) cap = hard;
	// The device's layer limit. MAX_DYNAMIC_BITMAPS_GROWN (128) is under the
	// 256 every device guarantees, so this only bites under the test knob.
	if (cap > ctx->max_texture_array_layers) cap = ctx->max_texture_array_layers;
	if (cap < 1) cap = 1;
	return (u32)cap;
}

// Flash's mip levels (BITMAP_MIP_VS). Levels 1..cap exist while BOTH sizes halve
// evenly: 33 x 33 has none, 50 x 30 has one.
static u32 bitmap_mip_cap(u32 w, u32 h)
{
	u32 n = 0;
	while (n < 15 && w > 1 && h > 1 && !((w | h) & 1)) { w >>= 1; h >>= 1; n++; }
	return n;
}

static int bitmap_mip_on(void)
{
	static int on = -1;
	if (on < 0)
	{
		const char* e = getenv("SWF_BITMAP_MIP");
		on = !(e != NULL && e[0] == '0');
	}
	return on;
}

// Build levels 1..levels of a w x h RGBA8 image and upload them to one layer.
// `row` = texels per source row (the +1 edge column is skipped).
static void bitmap_write_mips(WebGPURenderContext* ctx, BitmapPool* p, u32 layer,
                              const u32* rgba, u32 row, u32 w, u32 h, u32 levels)
{
	if (levels == 0) return;
	u8* cur = (u8*) malloc((size_t) w * h * 4);
	if (cur == NULL) return;
	for (u32 y = 0; y < h; y++) memcpy(cur + (size_t) y * w * 4, rgba + (size_t) y * row, (size_t) w * 4);
	for (u32 l = 1; l <= levels; l++)
	{
		const u32 nw = w >> 1, nh = h >> 1;
		// In place: a destination texel never lies ahead of its sources.
		for (u32 y = 0; y < nh; y++)
			for (u32 x = 0; x < nw; x++)
			{
				const u8* a = cur + ((size_t) (2 * y) * w + 2 * x) * 4;
				const u8* b = a + (size_t) w * 4;
				u8* d = cur + ((size_t) y * nw + x) * 4;
				for (int c = 0; c < 4; c++) d[c] = (u8) ((a[c] + a[c + 4] + b[c] + b[c + 4]) >> 2);
			}
		w = nw; h = nh;
		WGPUTexelCopyTextureInfo dest = {0};
		dest.texture = p->tex;
		dest.mipLevel = l;
		dest.origin = (WGPUOrigin3D){0, 0, layer};
		WGPUTexelCopyBufferLayout layout = {0};
		layout.bytesPerRow = w * 4;
		layout.rowsPerImage = h;
		WGPUExtent3D extent = {w, h, 1};
		wgpuQueueWriteTexture(ctx->queue, &dest, cur, (size_t) w * h * 4, &layout, &extent);
	}
	free(cur);
}

// --- Kept layers -------------------------------------------------------------
// The pool layer of a bitmap is kept: the next draw of the same pixels, in this frame or a
// later one, uses the layer again and uploads nothing. No memory is added: the layers
// are the pool's own, and any other upload may take one no draw has used this frame,
// the one unused for longest first.
// The key says the pixels are the same:
// - a caller's version, which every writer renews (Avm2BitmapDataExt.version, the
//   global clock of avm2_bitmapdata_touch), or
// - without one (AVM1 bitmaps, loaded images, fills), a 64-bit hash of the pixels, so
//   no writer has to report anything.
// SWF_BITMAP_KEEP=0 turns it off. SWF_BITMAP_KEEP_STATS=1 prints the uploads of each
// frame. SWF_BITMAP_KEEP_CHECK=1 compares the pixels on every reuse, and aborts if a
// writer forgot to renew a version.
static u32 g_bitmap_frame = 1;
static struct { u32 uploads, mips, reused; } g_bitmap_stats;

static int bitmap_keep_opt(int which)
{
	static int v[3] = { -1, -1, -1 };
	static const char* name[3] = { "SWF_BITMAP_KEEP", "SWF_BITMAP_KEEP_STATS", "SWF_BITMAP_KEEP_CHECK" };
	if (v[which] < 0)
	{
		const char* e = getenv(name[which]);
		v[which] = e != NULL ? e[0] != '0' : which == 0;
	}
	return v[which];
}

static u64 bitmap_hash(const u32* px, size_t n, u64 h)
{
	const u64 m = 0x9E3779B97F4A7C15ull;
	u64 a = h ^ 0x243F6A8885A308D3ull, b = h + 0x13198A2E03707344ull;
	u64 c = h ^ 0xA4093822299F31D0ull, d = h + 0x082EFA98EC4E6C89ull;
	size_t i = 0;
	#define BITMAP_HASH_MIX(x, k) do { u64 q_; memcpy(&q_, px + i + (k), 8); (x) = ((x) ^ q_) * m; (x) ^= (x) >> 29; } while (0)
	for (; i + 8 <= n; i += 8)
	{
		BITMAP_HASH_MIX(a, 0); BITMAP_HASH_MIX(b, 2); BITMAP_HASH_MIX(c, 4); BITMAP_HASH_MIX(d, 6);
	}
	#undef BITMAP_HASH_MIX
	for (; i < n; i++) { a = (a ^ px[i]) * m; a ^= a >> 29; }
	a = (a ^ (b << 17 | b >> 47)) * m; a ^= a >> 32;
	a = (a ^ (c << 31 | c >> 33)) * m; a ^= a >> 32;
	a = (a ^ (d << 43 | d >> 21)) * m; a ^= a >> 32;
	return a;
}

// The key of a draw, 0 = keep nothing. `wrap`: the edge column and row are a wrap copy.
static u64 bitmap_keep_key(const u32* px, u32 w, u32 h, u32 mips, int wrap, u64 version)
{
	if (!bitmap_keep_opt(0)) return 0;
	const u64 k = version ? version << 2 | 3u : (bitmap_hash(px, (size_t) w * h, 0) & ~(u64) 3) | 1u;
	return wrap ? k ^ (1ull << 63) : k;
}

static void bitmap_frame_begin(void)
{
	if (bitmap_keep_opt(1) && g_bitmap_stats.uploads + g_bitmap_stats.reused != 0)
		fprintf(stderr, "[bitmap-keep] frame %u: uploads %u, mip builds %u, reused %u\n", g_bitmap_frame,
		        g_bitmap_stats.uploads, g_bitmap_stats.mips, g_bitmap_stats.reused);
	memset(&g_bitmap_stats, 0, sizeof(g_bitmap_stats));
	g_bitmap_frame++;
}

// (Re)allocate pool `pi` as a (w x h x layers) RGBA8 array. A previous texture
// is only released: draws already recorded against it this frame hold it
// through their bind group until the queue has executed them.
static void bitmap_pool_alloc(WebGPURenderContext* ctx, u32 pi, u32 w, u32 h,
                              u32 layers, u32 levels, const char* label)
{
	BitmapPool* p = &ctx->bitmap_pools[pi];
	if (p->view) wgpuTextureViewRelease(p->view);
	if (p->tex) wgpuTextureRelease(p->tex);

	WGPUTextureDescriptor tex_desc = {0};
	tex_desc.label = WGPU_LABEL(label);
	tex_desc.dimension = WGPUTextureDimension_2D;
	tex_desc.size = (WGPUExtent3D){w, h, layers};
	tex_desc.format = WGPUTextureFormat_RGBA8Unorm;
	tex_desc.mipLevelCount = levels;
	tex_desc.sampleCount = 1;
	tex_desc.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
	texture_scope_push(ctx);
	p->tex = wgpuDeviceCreateTexture(ctx->device, &tex_desc);
	texture_scope_pop(ctx, label);

	WGPUTextureViewDescriptor view_desc = {0};
	view_desc.dimension = WGPUTextureViewDimension_2DArray;
	view_desc.arrayLayerCount = layers;
	view_desc.mipLevelCount = levels;
	p->view = wgpuTextureCreateView(p->tex, &view_desc);

	p->w = w;
	p->h = h;
	p->layers = layers;
	p->levels = levels;
	if (pi >= BITMAP_STATIC_POOLS)
	{
		// New texture: nothing is kept. The layers used so far this frame count on.
		free(p->kept);
		p->next = 0;
		p->kept = (BitmapLayer*) calloc(layers, sizeof(BitmapLayer));
		for (u32 i = 0; p->kept != NULL && i < p->used && i < layers; i++) p->kept[i].frame = g_bitmap_frame;
	}
	bitmap_pool_log("[render] bitmap pool %u (%s): %ux%u x %u layers = %.1f MiB",
	                pi, label, w, h, layers,
	                (double)w * (double)h * 4.0 * (double)layers / (1024.0 * 1024.0));
}

// GPU slot-table entry for `slot`: {content, padded}, {pool, layer, mip word}.
static void write_bitmap_slot(WebGPURenderContext* ctx, u32 slot, u32 cw, u32 ch,
                              u32 pi, u32 layer, u32 mip_word)
{
	BitmapPool* p = &ctx->bitmap_pools[pi];
	u32 e[8] = { cw, ch, p->w, p->h, pi, layer, mip_word, 0 };
	wgpuQueueWriteBuffer(ctx->queue, ctx->bitmap_sizes_buffer,
		(uint64_t)slot * sizeof(e), e, sizeof(e));
}

// One-shot notice that a frame asked for more dynamic bitmap layers than a
// pool may grow to (or more slots than the table has). Both dynamic call
// sites drop the draw SILENTLY, which reads downstream as missing ink rather
// than as a capacity failure — 36 of 100 tiles rendered blank in
// visual/filters/blur_* for a whole session before anyone traced it back here
// (w1 gfx-blur report S2.3). Off unless SWF_WARN_BITMAP_CAP is set, since
// tests capture these streams.
static void dynamic_bitmap_capacity_hit(WebGPURenderContext* ctx, u32 pi)
{
	static int warned = 0;
	if (warned) return;
	warned = 1;
	if (getenv("SWF_WARN_BITMAP_CAP") == NULL) return;
	if (pi < BITMAP_POOL_COUNT)
	{
		BitmapPool* p = &ctx->bitmap_pools[pi];
		fprintf(stderr, "[render] dynamic bitmap pool %u exhausted at its ceiling "
		        "(%u layers of %ux%u); further bitmap draws this frame are dropped\n",
		        pi, p->layers, p->w, p->h);
	}
	else
		fprintf(stderr, "[render] dynamic bitmap slots exhausted (%u); further "
		        "bitmap draws this frame are dropped\n", ctx->dynamic_bitmap_capacity);
}

// Take a per-frame dynamic slot plus a layer in the first dynamic pool that
// fits (src_w x src_h), creating or growing that pool when it is full. Returns
// 0 — the draw must be dropped — when the slot table or the pool's ceiling is
// exhausted. Callers guard src <= dynamic_bitmap_max, so a pool always fits.
// Returns 2 when the layer already holds the pixels `key` names (kept layers).
static int dynamic_bitmap_acquire(WebGPURenderContext* ctx, u32 src_w, u32 src_h,
                                  u32 mips, u64 key, const u32* px,
                                  u32* out_slot, u32* out_pool, u32* out_layer)
{
	if (ctx->dynamic_bitmap_used >= ctx->dynamic_bitmap_capacity)
	{
		dynamic_bitmap_capacity_hit(ctx, BITMAP_POOL_COUNT);
		return 0;
	}
	u32 d, pw = 0, ph = 0;
	for (d = 0; d < BITMAP_DYNAMIC_POOLS; d++)
	{
		dynamic_pool_dims(ctx, d, &pw, &ph);
		if (src_w + 1 <= pw && src_h + 1 <= ph) break;
	}
	if (d == BITMAP_DYNAMIC_POOLS)
	{
		// Only reachable when the source exceeds maxTextureDimension2D - 1.
		static int reported = 0;
		if (!reported)
		{
			reported = 1;
			render_texture_problem("[render] a %ux%u dynamic bitmap is larger than the GPU's "
			                       "%u px texture limit and will not draw", src_w, src_h,
			                       ctx->max_texture_dimension_2d);
		}
		return 0;
	}
	u32 pi = BITMAP_STATIC_POOLS + d;
	BitmapPool* p = &ctx->bitmap_pools[pi];
	// render_webgpu_fit_dynamic_bitmap may have raised dynamic_bitmap_max since
	// this pool was created, which changes the layer size of every pool whose
	// nominal square it no longer clips; such a pool is reallocated at its new
	// size (same reallocation path as growth, so draws already recorded this
	// frame keep the old texture).
	int resized = p->w != 0 && (p->w != pw || p->h != ph);
	if (key != 0 && !resized && p->kept != NULL)
		// The bitmaps of a frame mostly come in the order of the last one, so the
		// search goes on where it ended.
		for (u32 n = 0; n < p->layers; n++)
		{
			const u32 i = (p->found + 1 + n) % p->layers;
			BitmapLayer* e = &p->kept[i];
			if (e->key != key || e->w != src_w || e->h != src_h || e->levels < mips) continue;
			if (e->check != 0 && e->check != bitmap_hash(px, (size_t) src_w * src_h, 1))
			{
				fprintf(stderr, "[bitmap-keep] a %ux%u bitmap changed without a new version\n", src_w, src_h);
				abort();
			}
			if (e->frame != g_bitmap_frame) { e->frame = g_bitmap_frame; p->used++; }
			g_bitmap_stats.reused++;
			p->found = i;
			*out_layer = i;
			*out_pool = pi;
			*out_slot = ctx->dynamic_bitmap_base + ctx->dynamic_bitmap_used++;
			return 2;
		}
	// A pool gets mip levels only once a minified fill needs them.
	u32 levels = p->levels > mips + 1 ? p->levels : mips + 1;
	if (resized || p->used >= p->layers || levels > p->levels)
	{
		if (p->w == 0 || resized) p->cap = dynamic_pool_cap(ctx, pw, ph);
		if (p->used >= p->cap)
		{
			dynamic_bitmap_capacity_hit(ctx, pi);
			return 0;
		}
		u32 want = p->layers ? p->layers : DYNAMIC_POOL_INITIAL_LAYERS;
		if (p->used >= want) want *= 2;
		if (want > p->cap) want = p->cap;
		// Mip levels add a third to the allocation.
		size_t fit = BITMAP_ARRAY_HARD_LIMIT / 4 * 3 / ((size_t) pw * ph * 4);
		if (levels > 1 && want > fit) want = (u32) (fit > p->used ? fit : p->used + 1);
		// Layers used earlier this frame stay in the old texture (their draws
		// were recorded against the old bind group); `used` keeps counting so
		// no layer index repeats within the frame.
		bitmap_pool_alloc(ctx, pi, pw, ph, want, levels, "bitmap_dynamic_pool");
		rebuild_fragment_sampler_bg(ctx);
	}
	u32 layer = p->used;
	if (p->kept != NULL)
	{
		// Unused this frame: one that keeps nothing, else the one unused for longest.
		// `next` only moves on during a frame, so the first kind costs one pass a frame.
		while (p->next < p->layers && (p->kept[p->next].frame == g_bitmap_frame || p->kept[p->next].key != 0)) p->next++;
		layer = p->next;
		if (layer == p->layers)
			for (u32 i = 0; i < p->layers; i++)
				if (p->kept[i].frame != g_bitmap_frame
				    && (layer == p->layers || p->kept[i].frame < p->kept[layer].frame)) layer = i;
		if (layer == p->layers) return 0;
		const BitmapLayer e = { key, key != 0 && bitmap_keep_opt(2) ? bitmap_hash(px, (size_t) src_w * src_h, 1) : 0,
		                        src_w, src_h, mips, g_bitmap_frame };
		p->kept[layer] = e;
	}
	g_bitmap_stats.uploads++;
	if (mips != 0) g_bitmap_stats.mips++;
	p->used++;
	*out_layer = layer;
	*out_pool = pi;
	*out_slot = ctx->dynamic_bitmap_base + ctx->dynamic_bitmap_used++;
	return 1;
}

// Make room for a (src_w x src_h) dynamic source: raise dynamic_bitmap_max to
// cover it, up to the device's maxTextureDimension2D - 1. The cap used to be a
// constant fixed at init (AVM2: max(stage, 256, largest embedded bitmap)), and
// every larger runtime BitmapData was skipped SILENTLY — from_shumway/acid/
// acid-bitmap-draw_quality_* drew a 512x512 BitmapData on a 256x256 stage and
// rendered blank. Raising on demand sizes the dynamic pools to what is actually
// drawn: a movie that never draws a larger source keeps its pools (and its
// pixels) exactly as before. Returns 0 only when the source exceeds the device
// limit, and logs that once (a drop must never be silent).
int render_webgpu_fit_dynamic_bitmap(WebGPURenderContext* ctx, u32 src_w, u32 src_h)
{
	if (src_w <= ctx->dynamic_bitmap_max_w && src_h <= ctx->dynamic_bitmap_max_h)
		return 1;
	u32 dmax = ctx->max_texture_dimension_2d ? ctx->max_texture_dimension_2d - 1 : 8191;
	if (src_w > dmax || src_h > dmax)
	{
		static int reported = 0;
		if (!reported)
		{
			reported = 1;
			render_texture_problem("[render] a %ux%u dynamic bitmap is larger than the GPU's "
			                       "%u px texture limit and will not draw", src_w, src_h,
			                       ctx->max_texture_dimension_2d);
		}
		return 0;
	}
	if (src_w > ctx->dynamic_bitmap_max_w) ctx->dynamic_bitmap_max_w = src_w;
	if (src_h > ctx->dynamic_bitmap_max_h) ctx->dynamic_bitmap_max_h = src_h;
	return 1;
}

// Group static bitmaps into size-class pools, allocate them, upload every
// bitmap to its layer and publish the slot table. Called from
// render_webgpu_finalize_bitmaps (and defensively from open_pass).
static void build_static_bitmap_pools(WebGPURenderContext* ctx)
{
	if (ctx->bitmap_static_built) return;
	ctx->bitmap_static_built = 1;
	// The root's uploads occupy [0, current_bitmap); a loaded child's slots were
	// pre-declared above that (see render_webgpu_predeclare_bitmap). Sizing off
	// current_bitmap alone silently dropped every child bitmap. NOT
	// ctx->bitmap_count: a movie can declare more slots than it uploads (an AS3
	// SWF uploads none at all), and giving those a pool layer each is what the
	// size-class pools exist to avoid.
	u32 n = (u32)ctx->current_bitmap;
	if (ctx->bitmap_predeclared_end > n) n = ctx->bitmap_predeclared_end;
	if (n == 0 || ctx->bitmap_data == NULL) return;

	// Membership, planned against the DEVICE's limits (see "Static pool
	// membership" above): class k's candidates are its own members plus what
	// class k-1 could not hold, smallest first; the pool keeps the longest
	// prefix that fits, the rest carry up. Under the limits every class keeps
	// exactly its own members, i.e. the layout is the plain size-class one.
	u32 L = ctx->max_texture_array_layers, D = ctx->max_texture_dimension_2d;
	u32* pool_of = (u32*)malloc(n * sizeof(u32));
	u32* cand = (u32*)malloc(n * sizeof(u32));
	u32 pw[BITMAP_STATIC_POOLS] = {0}, ph[BITMAP_STATIC_POOLS] = {0};
	u32 cnt[BITMAP_STATIC_POOLS] = {0};
	u32 ncand = 0, too_big = 0, dropped = 0, spilled = 0;
	for (u32 i = 0; i < n; i++)
	{
		pool_of[i] = BITMAP_POOL_NONE;
		u32 w = ctx->bitmap_sizes[8 * i], h = ctx->bitmap_sizes[8 * i + 1];
		if (w + 1 > D || h + 1 > D) too_big++;
	}
	g_bitmap_sort_sizes = ctx->bitmap_sizes;
	for (u32 k = 0; k < BITMAP_STATIC_POOLS; k++)
	{
		for (u32 i = 0; i < n; i++)
		{
			u32 w = ctx->bitmap_sizes[8 * i], h = ctx->bitmap_sizes[8 * i + 1];
			if (w + 1 <= D && h + 1 <= D && bitmap_static_class(w, h) == k)
				cand[ncand++] = i;
		}
		if (ncand == 0) continue;
		qsort(cand, ncand, sizeof(u32), bitmap_size_cmp);
		u32 bw = 0, bh = 0, m = 0;
		for (; m < ncand; m++)
		{
			u32 i = cand[m];
			u32 nw = ctx->bitmap_sizes[8 * i] + 1, nh = ctx->bitmap_sizes[8 * i + 1] + 1;
			if (nw < bw) nw = bw;
			if (nh < bh) nh = bh;
			if (m + 1 > L || (size_t)nw * nh * 4 * (m + 1) > BITMAP_ARRAY_HARD_LIMIT) break;
			bw = nw;
			bh = nh;
			pool_of[i] = k;
			if (bitmap_static_class(ctx->bitmap_sizes[8 * i], ctx->bitmap_sizes[8 * i + 1]) != k)
				spilled++;
		}
		pw[k] = bw;
		ph[k] = bh;
		cnt[k] = m;
		memmove(cand, cand + m, (ncand - m) * sizeof(u32));
		ncand -= m;
	}
	dropped = ncand + too_big;
	free(cand);

	double total_mib = 0.0;
	for (u32 k = 0; k < BITMAP_STATIC_POOLS; k++)
	{
		if (cnt[k] == 0) continue;
		u32 levels = 1;
		for (u32 i = 0; i < n && bitmap_mip_on(); i++)
		{
			if (pool_of[i] != k) continue;
			u32 m = bitmap_mip_cap(ctx->bitmap_sizes[8 * i], ctx->bitmap_sizes[8 * i + 1]) + 1;
			if (m > levels) levels = m;
		}
		// Mip levels add a third to the allocation; without room, draw unminified.
		if ((size_t) pw[k] * ph[k] * 4 * cnt[k] > BITMAP_ARRAY_HARD_LIMIT / 4 * 3) levels = 1;
		bitmap_pool_alloc(ctx, k, pw[k], ph[k], cnt[k], levels, "bitmap_static_pool");
		total_mib += (double)pw[k] * (double)ph[k] * 4.0 * cnt[k] / (1024.0 * 1024.0);
	}

	for (u32 i = 0; i < n; i++)
	{
		u32 width = ctx->bitmap_sizes[8 * i], height = ctx->bitmap_sizes[8 * i + 1];
		u32 k = pool_of[i];
		if (k == BITMAP_POOL_NONE)
		{
			// No pool can hold it: the slot names no pool, which the fragment
			// stage reads as transparent (sample_bitmap's default arm).
			ctx->bitmap_sizes[8 * i + 2] = width + 1;
			ctx->bitmap_sizes[8 * i + 3] = height + 1;
			ctx->bitmap_sizes[8 * i + 4] = BITMAP_POOL_NONE;
			ctx->bitmap_sizes[8 * i + 5] = 0;
			continue;
		}
		BitmapPool* p = &ctx->bitmap_pools[k];
		u32 layer = p->used++;
		if (width == 0 || height == 0 || ctx->bitmap_ptrs[i] == NULL)
		{
			// Degenerate bitmap (or one whose defining movie emitted no payload):
			// keep the slot (pointing at an all-transparent layer), upload nothing.
			ctx->bitmap_sizes[8 * i + 2] = p->w;
			ctx->bitmap_sizes[8 * i + 3] = p->h;
			ctx->bitmap_sizes[8 * i + 4] = k;
			ctx->bitmap_sizes[8 * i + 5] = layer;
			continue;
		}

		// (width+1) x (height+1) region at the layer origin, edge-clamped by one
		// row/column (matching flashbang_upload_bitmap); the rest of the layer is
		// never written and stays transparent.
		u32 up_w = width + 1, up_h = height + 1;
		size_t up_bytes = (size_t)up_w * up_h * 4;
		u32* temp = (u32*)malloc(up_bytes);
		const u32* src = (const u32*)ctx->bitmap_ptrs[i];
		for (u32 y = 0; y < up_h; y++)
		{
			u32 sy = (y < height) ? y : height - 1;
			for (u32 x = 0; x < up_w; x++)
			{
				u32 sx = (x < width) ? x : width - 1;
				temp[y * up_w + x] = src[sy * width + sx];
			}
		}
		WGPUTexelCopyTextureInfo dest = {0};
		dest.texture = p->tex;
		dest.origin = (WGPUOrigin3D){0, 0, layer};
		WGPUTexelCopyBufferLayout layout = {0};
		layout.bytesPerRow = up_w * 4;
		layout.rowsPerImage = up_h;
		WGPUExtent3D extent = {up_w, up_h, 1};
		wgpuQueueWriteTexture(ctx->queue, &dest, temp, up_bytes, &layout, &extent);
#if FILL_PREMUL
		for (size_t k = 0; k < (size_t) width * height && !g_fill_premul.wanted; k++)
		{
			const u32 a = src[k] >> 24;
			g_fill_premul.wanted = ((src[k] >> 16) & 0xFF) > a || ((src[k] >> 8) & 0xFF) > a || (src[k] & 0xFF) > a;
		}
#endif
		u32 mips = bitmap_mip_cap(width, height);
		if (mips > p->levels - 1) mips = p->levels - 1;
		if (bitmap_mip_on()) bitmap_write_mips(ctx, p, layer, temp, up_w, width, height, mips);
		free(temp);

		ctx->bitmap_sizes[8 * i + 2] = p->w;
		ctx->bitmap_sizes[8 * i + 3] = p->h;
		ctx->bitmap_sizes[8 * i + 4] = k;
		ctx->bitmap_sizes[8 * i + 5] = layer;
		ctx->bitmap_sizes[8 * i + 6] = bitmap_mip_on() ? (0x100u | mips) : 0;
		ctx->bitmap_sizes[8 * i + 7] = 0;
	}
	free(pool_of);
	wgpuQueueWriteBuffer(ctx->queue, ctx->bitmap_sizes_buffer, 0,
	                     ctx->bitmap_sizes, 8 * sizeof(u32) * n);
	rebuild_fragment_sampler_bg(ctx);
	bitmap_pool_log("[render] %u static bitmaps in size-class pools: %.1f MiB total",
	                n, total_mib);
	if (spilled)
	{
		bitmap_pool_log("[render] %u static bitmaps spilled into a larger pool "
		                "(maxTextureArrayLayers %u)", spilled, L);
#if defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)
		EM_ASM({
			var g = globalThis.__swfGpu || (globalThis.__swfGpu = { lost: 0, stalls: 0 });
			g.spilled = $0;
		}, spilled);
#endif
	}
	if (dropped)
		render_texture_problem("[render] %u of %u static bitmaps do not fit the GPU's "
		                       "texture limits (%u layers per array, %u px per side) and "
		                       "will not draw", dropped, n, L, D);
}

// ---------------------------------------------------------------------------
// Timeline stroke device-scale minimum width (hairline_*).
//
// The recompiler freezes a DefineShape stroke at max(width, 20) twips, i.e. at
// least one STAGE pixel. Flash and Ruffle size it per draw in DEVICE pixels:
// Ruffle tessellates with line_width = max(width_px, 1/scale)
// (render/src/tessellator.rs:178-186), scale being
// sqrt((|a+c|^2 + |b+d|^2)/2) of the full local->device matrix
// (core/src/display_object/graphic.rs:254-259). A stroke under a 0.3x sprite
// therefore stays 1 device px wide instead of shrinking to 0.3 px, and a
// sub-20-twip stroke under a 2x parent stays 1 device px instead of 2.
//
// The recompiler also emits, per stroke run, its declared and emitted widths
// and the centreline point of every vertex (SWF::stroke_run_data,
// stroke_centre_data). Every stroke vertex is centre + (emitted half-width) *
// d, so re-expanding a run to width W is vertex' = centre + k*(vertex -
// centre), k = W / emitted. When a draw needs k != 1, its vertex range is
// copied into the dynamic region with the stroke runs re-expanded, and that
// copy is drawn instead; every other draw is untouched.
//
// The tables are weak so generated code without them still links (feature
// off). The in-browser recompiler host (DYNAMIC_HOST) gets them from the guest
// (guest_scan), in a run with the scan only.
// ---------------------------------------------------------------------------
#ifndef DYNAMIC_HOST
extern u32 __attribute__((weak)) stroke_run_count;
extern u32 __attribute__((weak)) stroke_run_data[][5];
extern u32 __attribute__((weak)) stroke_centre_data[][2];
// s28 n-stroke-snap: per run LINESTYLE2 flags (bit 0 pixelHinting, bit 1
// noHScale, bit 2 noVScale); per centre vertex axis flags (bit 0 = ends a
// vertical segment, bit 1 = a horizontal one). Older generated code lacks
// them: no snapping, the historical min-1px pass only.
extern u32 __attribute__((weak)) stroke_run_flags[];
extern unsigned char __attribute__((weak)) stroke_snap_data[];
// The paths of the fill and stroke runs, in builds that scan (lowq_scan, hqs_*).
extern u32 __attribute__((weak)) fill_run_count;
extern u32 __attribute__((weak)) fill_run_data[][6];
extern float __attribute__((weak)) path_data[][3];
extern u32 __attribute__((weak)) stroke_path_data[][5];
// The same for morph shapes (morph_scan_find).
extern u32 __attribute__((weak)) morph_run_count;
extern u32 __attribute__((weak)) morph_run_data[][9];
extern s32 __attribute__((weak)) morph_paint_data[];
#define SCAN_TABLES 1
#elif HIGH_SCAN
#include <libswf/generated_data.h>   // guest_scan
#define SCAN_TABLES 1
#endif
// What the scans read: the tables above, or their joined copy when loaded movies
// have shapes too (scan_tables_init). NULL = this build has none.
static u32 scan_fill_n = 0;
static const u32 (*scan_fills)[6] = NULL;
static const float (*scan_paths)[3] = NULL;
static const u32 (*scan_stroke_paths)[5] = NULL;

static u32 hairline_run_n = 0;
static const u32 (*hairline_runs)[5] = NULL;
static const u32 (*hairline_centres)[2] = NULL;
static const u32* hairline_run_flags = NULL;
static const unsigned char* hairline_snap = NULL;
// s28 w2b-stroke-width-merge: Flash's device-space width model on top of the
// snap pass (single noH/noV flags, device round joins/caps on non-similar
// matrices). Kill switch SWF_STROKE_FLASH_WIDTH=0 (restores the n-stroke-snap
// pass bit for bit); SWF_STROKE_SNAP=0 turns off both.
static int hairline_flash_width = 1;
// CPU copy of every xform_buffer slot and of the current stage_to_ndc uniform,
// i.e. the matrices the vertex shader composes for a draw.
static float* hairline_xform = NULL;
static u32 hairline_xform_slots = 0;
static float hairline_stage[16];
// Drawing-API stroke snap on/off (SWF_STROKE_SNAP=0 turns both passes off,
// SWF_STROKE_SNAP_DRAWAPI=0 only this one).
static int stroke_snap_dyn_on = 1;
// s28 n-join-disc corner/cap rule (stroke_snap_place); SWF_STROKE_JOIN_RULE=0 off.
static int stroke_join_rule = 1;
// s29 n-seam-caps: place a closed seam's two caps as caps (stroke_seam_flags);
// SWF_STROKE_SEAM_CAPS=0 places them as the old snapped corner; =N caps only
// W <= N. Default 2: W = 3 seam caps are Flash's geometry but our 4-sample
// MSAA renders them farther from Flash's 16-sample raster than the corner
// (n-seam-caps report §4, avm1_stroke_seam_caps 1824 -> 1836 at N = 3).
static int stroke_seam_caps = 2;
// s29 n-seam-caps: a pixelHinting END snaps along its axis too (Flash:
// identical output for every sub-pixel offset within a half pixel,
// regression/avm1_stroke_hinting_caps). SWF_STROKE_HINT_ENDS=0 off.
static int stroke_hint_ends = 1;
// s29 n-seam-caps: W = 3 snapped caps as Flash's octagon (stroke_snap_place);
// SWF_STROKE_CAP_OCTAGON=0 keeps the disc.
static int stroke_cap_octagon = 1;
#if MSAA_SAMPLES == 1
// s29 w2b-lowq-stroke took the TSNAP shift (tag.c lowq_tsnap_slot_xform) back
// off a 1-px noScale hairline's centres; with whole-px centres (s31) the
// snapped translation is Flash's. SWF_LOWQ_HAIR_UNSNAP=1 restores the old rule.
static int lowq_hair_unsnap = 0;
// s29 w2b-lowq-stroke: Flash Player 32's quality-LOW stroke raster
// (regression/lowq_stroke_probe, FP32 LNX == WIN == --screen; report §2):
//  - the device width is quantised to W = round(w) (w = 4 / 4.5 / 5 / 5.25
//    render identically, so do 5.5 / 5.75 / 6);
//  - W <= 5 is the THIN regime: a pen of n = min(W, 4) px along the
//    segment's minor device axis, butt ends (W = 5 draws as 4: 0-degree band
//    4 px, 45-degree run 4 px);
//  - W >= 6 is the polygon of width W (round caps / joins, as at HIGH);
//  - an axis-aligned band covers [lo, lo + n), lo = p - floor(n / 2) with
//    p = ceil(c - 1/2) (c = device centreline), EXCEPT n = 3, whose extra
//    pixel sits RIGHT of travel (y down): travel up / right lo = p - 1,
//    down / left lo = p - 2 (48 band cells, W = 1..6, c + 0 / .25 / .5 / .75,
//    cw and ccw; drawing_order's 12 band edges);
//  - a thin diagonal is the same pen along the minor axis (n = 3: 30 / 45 /
//    60 degrees, 3 px per column / row, its centre 1/2 px right of travel).
// lowq_stroke_place applies it per vertex, to the strokes lowq_scan does not
// redraw from their path (which it does for almost all of them, with a W >= 4
// outline rule that supersedes the W = 4..6 lines above). Since s31 centres
// are whole px here too, so p is just the rounded centre.
// SWF_LOWQ_STROKE=0 restores the
// HIGH-calibrated rule at LOW (byte-identical to the s29 baseline).
static int lowq_stroke_rule = 1;
static double lowq_n4_poly = 4.5;   // SWF_LOWQ_N4=<width> (A/B only)
// Thin pen n (0 = polygon regime); *W = snapped band width (0 = AA),
// *target = the device width to re-expand the stroke to.
static inline int lowq_stroke_width(double w_px, int* W, double* target)
{
	// Round half up on the quarter-pixel grid (u = round(4 w)): 5.5 -> 6.
	int Wq = ((int) floor(4.0 * w_px + 0.5) + 2) / 4;
	if (Wq < 1) Wq = 1;
	if (Wq <= 5)
	{
		const int n = (Wq > 4) ? 4 : Wq;
		*W = n;
		*target = (double) n;
		return n;
	}
	*W = (Wq % 2 == 0) ? Wq : 0;
	*target = (double) Wq;
	return 0;
}
// Band centre of an axis-aligned LOW band of width W around device c; r = +1
// when right-of-travel is the +axis direction (y down), -1 otherwise.
// A run thinner than one device pixel (a hairline under a down-scaling stage,
// from_shumway/gradientTransform at w = 0.993: FP32 LOW keeps the band at
// col 0 for c = 0.75) keeps the HIGH placement L = floor(E / 4). Set per run.
static int lowq_subpx_hair = 0;
static inline double stroke_snap_centre(double e, int W);
static inline double lqs_rhe(double v);
static int lowq_scan_opt(const char* name, int dflt);
static inline double lowq_band_centre(double c, int W, int r)
{
	if (W == 1 && lowq_subpx_hair) return stroke_snap_centre(c, 1);
	const double p = lqs_rhe(c);
	if (W % 2 == 0) return p;
	if (W == 3 && r < 0) return p - 0.5;
	return p + 0.5;
}
// Per-run direction scratch (lowq_run_dirs).
typedef struct { u32 kx, ky; float dx, dy; signed char rh, rv; } LowqDirSlot;
static LowqDirSlot* lowq_dir_tab = NULL;
static size_t lowq_dir_cap = 0;
static float* lowq_vdir = NULL;
static size_t lowq_vdir_cap = 0;
static LowqDirSlot* lowq_dir_find(u32 kx, u32 ky, size_t mask, int insert)
{
	size_t h = ((size_t) kx * 2654435761u ^ (size_t) ky * 40503u) & mask;
	for (;;)
	{
		LowqDirSlot* e = &lowq_dir_tab[h];
		if (e->kx == kx && e->ky == ky && (e->rh != 2)) return e;
		if (e->rh == 2) { if (!insert) return NULL; e->kx = kx; e->ky = ky; e->rh = 0; e->rv = 0; e->dx = 0; e->dy = 0; return e; }
		h = (h + 1) & mask;
	}
}
// Centre i of a run: the recompiler's table (u32 float bits) or a drawing-API
// soup (floats).
typedef struct { size_t ci0; const float* fcen; } LowqCen;
static inline void lowq_cen_get(const LowqCen* c, size_t i, u32 out[2])
{
	if (c->fcen != NULL) memcpy(out, &c->fcen[2 * i], 2 * sizeof(u32));
	else { out[0] = hairline_centres[c->ci0 + i][0]; out[1] = hairline_centres[c->ci0 + i][1]; }
}
// Device direction of every vertex's own segment, plus per centre the
// right-of-travel sign of the horizontal (rh) / vertical (rv) segment through
// it (for join / cap vertices). Segment quads: the recompiler's drawLines
// emits (A+n, A-n, B+n), (B-n, A-n, B+n) and the drawing-API builders
// (A+n, A-n, B+n), (A-n, B-n, B+n): with vertices 1 / 2 on distinct centres
// they are start / end, otherwise vertices 0 / 1 are. Returns 0 when the
// scratch cannot be allocated.
static int lowq_run_dirs(const LowqCen* cs, size_t rn, double Ax, double Bx, double Ay, double By)
{
	if (rn > lowq_vdir_cap)
	{
		float* nv = (float*) realloc(lowq_vdir, rn * 2 * sizeof(float));
		if (nv == NULL) return 0;
		lowq_vdir = nv; lowq_vdir_cap = rn;
	}
	size_t cap = 16;
	while (cap < 2 * rn) cap <<= 1;
	if (cap > lowq_dir_cap)
	{
		LowqDirSlot* nt = (LowqDirSlot*) realloc(lowq_dir_tab, cap * sizeof(LowqDirSlot));
		if (nt == NULL) return 0;
		lowq_dir_tab = nt; lowq_dir_cap = cap;
	}
	for (size_t i = 0; i < cap; i++) lowq_dir_tab[i].rh = 2;   // empty
	const size_t mask = cap - 1;
	for (size_t t = 0; t + 2 < rn; t += 3)
	{
		u32 k0[2], k1[2], k2[2];
		lowq_cen_get(cs, t, k0);
		lowq_cen_get(cs, t + 1, k1);
		lowq_cen_get(cs, t + 2, k2);
		const u32* c1 = k1;
		const u32* c2 = k2;
		if (cs->fcen != NULL && k1[0] == k2[0] && k1[1] == k2[1]) { c1 = k0; c2 = k1; }
		float dx = 0.0f, dy = 0.0f;
		if (c1[0] != c2[0] || c1[1] != c2[1])
		{
			union { float f; u32 u; } ax, ay, bx, by;
			ax.u = c1[0]; ay.u = c1[1]; bx.u = c2[0]; by.u = c2[1];
			const double ex = (double) bx.f - ax.f, ey = (double) by.f - ay.f;
			dx = (float) (Ax * ex + Bx * ey);
			dy = (float) (Ay * ex + By * ey);
			const u32* ends[2] = { c1, c2 };
			for (int k = 0; k < 2; k++)
			{
				LowqDirSlot* e = lowq_dir_find(ends[k][0], ends[k][1], mask, 1);
				if (e->dx == 0.0f && e->dy == 0.0f) { e->dx = dx; e->dy = dy; }
				const double adx = fabs(dx), ady = fabs(dy);
				if (ady <= 1e-6 * adx && e->rh == 0) e->rh = (dx > 0) ? 1 : -1;
				if (adx <= 1e-6 * ady && e->rv == 0) e->rv = (dy > 0) ? -1 : 1;
			}
		}
		for (int k = 0; k < 3; k++) { lowq_vdir[2 * (t + k)] = dx; lowq_vdir[2 * (t + k) + 1] = dy; }
	}
	for (size_t v = rn - rn % 3; v < rn; v++) { lowq_vdir[2 * v] = 0.0f; lowq_vdir[2 * v + 1] = 0.0f; }
	return 1;
}
// One stroke vertex under the LOW rule (device px; see lowq_stroke_rule).
// n = thin pen (0 = polygon regime), W = snapped band width (0 = none),
// axis_ok = the matrix is axis-aligned (fx / fy meaningful), (vdx, vdy) =
// own segment direction (0 = a join / cap vertex: taken from its centre).
static void lowq_stroke_place(double* cdx, double* cdy, double* odx, double* ody,
                              int n, int W, int axis_ok, int fx, int fy, unsigned sf,
                              double vdx, double vdy, const LowqDirSlot* ce)
{
	if (vdx == 0.0 && vdy == 0.0 && ce != NULL) { vdx = ce->dx; vdy = ce->dy; }
	const double avx = fabs(vdx), avy = fabs(vdy);
	const int seg_h = (avy <= 1e-6 * avx) && avx > 0.0;
	const int seg_v = (avx <= 1e-6 * avy) && avy > 0.0;
	if (axis_ok && W != 0 && (fx || fy))
	{
		// Axis-aligned band(s): the centre snaps on each flagged axis.
		int rh = ce ? ce->rh : 0, rv = ce ? ce->rv : 0;
		if (seg_h) rh = (vdx > 0) ? 1 : -1;
		if (seg_v) rv = (vdy > 0) ? -1 : 1;
		if (fx) *cdx = lowq_band_centre(*cdx, W, rv ? rv : 1);
		if (fy) *cdy = lowq_band_centre(*cdy, W, rh ? rh : 1);
		// Thin regime: butt ends (the band stops at the quantised end).
		if (n != 0 && (sf & STROKE_SNAP_END) && (fx ^ fy))
		{
			if (fy) *odx = 0.0; else *ody = 0.0;
		}
		return;
	}
	if (n == 0 || (avx == 0.0 && avy == 0.0)) return;
	// A device-horizontal / -vertical segment under a non-axis matrix (a
	// shear keeps x-parallel edges horizontal): the band rule on its minor
	// axis, the pen n px across it, butt ends.
	if (seg_h || seg_v)
	{
		const double h0 = 0.5 * n;
		if (seg_h)
		{
			const double s0 = (*ody > 1e-9) ? 1.0 : (*ody < -1e-9) ? -1.0 : 0.0;
			*cdy = lowq_band_centre(*cdy, n, (vdx > 0) ? 1 : -1);
			*odx = 0.0; *ody = s0 * h0;
		}
		else
		{
			const double s0 = (*odx > 1e-9) ? 1.0 : (*odx < -1e-9) ? -1.0 : 0.0;
			*cdx = lowq_band_centre(*cdx, n, (vdy > 0) ? -1 : 1);
			*ody = 0.0; *odx = s0 * h0;
		}
		return;
	}
	// n = 4 is a pen only on an exact 45-degree diagonal (4 px per row /
	// column, probe rows 0 / 2); at 26.6 / 30 / 60 degrees Flash draws a
	// round-capped polygon ~4.5 px wide (per-column extent fits a half-width
	// of 2.55..2.6 px / cos at 30 degrees): re-expand the offset to that.
	if (n == 4 && fabs(avx - avy) > 1e-3 * (avx + avy))
	{
		const double k = lowq_n4_poly / 4.0;
		*odx *= k; *ody *= k;
		return;
	}
	// Thin diagonal: a pen of n px along the minor device axis, the
	// segment's ends butt. n = 3 sits 1/2 px right of travel.
	const double h = 0.5 * n;
	// Minor axis y for a mostly-horizontal segment; an exact 45-degree tie
	// takes the x pen (the LOW vertex snap only moves y, so a 1-px y pen on a
	// 45-degree edge can sample to nothing).
	if (avx > avy * (1.0 + 1e-3))
	{
		const double s = (*ody > 1e-9) ? 1.0 : (*ody < -1e-9) ? -1.0 : 0.0;
		*odx = 0.0; *ody = s * h;
		if (n == 3) *cdy += (vdx > 0) ? 0.5 : -0.5;
	}
	else
	{
		const double s = (*odx > 1e-9) ? 1.0 : (*odx < -1e-9) ? -1.0 : 0.0;
		*ody = 0.0; *odx = s * h;
		if (n == 3) *cdx += (vdy > 0) ? -0.5 : 0.5;
	}
}
#endif
// s28 n-join-disc goal 2: a single no*Scale flag scales the width by the
// SIGNED device component of v = M*(1,1) (NoVScale v.x, NoHScale v.y, y
// down), clamped at 0 -> hairline. Flash 32, 34 cells
// (SWFRecomp-CC-history:SWFRecompDocs/plans/n-join-disc-report.md §2): diag(-1,2) NoVScale is a
// hairline, not 8 px; R45*diag(1,2) (v.x = -0.71) is acid-stroke-0's
// hairline cell. SWF_STROKE_NOSCALE_SIGNED=0 restores |v.x| / |v.y|.
static int stroke_noscale_signed = 1;
static inline double stroke_noscale_axis(double v)
{
	if (!stroke_noscale_signed) return fabs(v);
	return (v > 0.0) ? v : 0.0;
}

static void stroke_snap_cache_clear(void);

#ifdef SCAN_TABLES
// One movie's run tables, as the recompiler numbers them, and where its
// vertices start in the joined vertex table.
typedef struct {
	const u32 (*runs)[5]; u32 run_n;
	const u32 (*centres)[2];
	const u32* flags;
	const unsigned char* snap;
	const u32 (*fills)[6]; u32 fill_n;
	const u32 (*stroke_paths)[5];
	const float (*paths)[3];
	u32 vert_base;
} ScanMovie;

static size_t scan_centre_rows(const ScanMovie* m)
{
	size_t n = 0;
	for (u32 i = 0; i < m->run_n; i++)
		if ((size_t) m->runs[i][2] + m->runs[i][1] > n) n = (size_t) m->runs[i][2] + m->runs[i][1];
	return n;
}

static size_t scan_path_rows(const ScanMovie* m)
{
	size_t n = 0;
	for (u32 i = 0; i < m->fill_n; i++)
		if ((size_t) m->fills[i][2] + m->fills[i][3] > n) n = (size_t) m->fills[i][2] + m->fills[i][3];
	for (u32 i = 0; m->stroke_paths != NULL && i < m->run_n; i++)
		if ((size_t) m->stroke_paths[i][0] + m->stroke_paths[i][1] > n) n = (size_t) m->stroke_paths[i][0] + m->stroke_paths[i][1];
	return n;
}

// Joins the run tables of the root and of every linked movie, in the vertex
// numbering of ng_buildMovieRenderTables, so that a loaded movie's shapes find
// their paths and stroke centres as the root's do. Movies come in the order of
// their vertices there, so the joined runs stay sorted. The tables last as long
// as the program: a movie that is loaded twice, unloaded or replaced keeps its
// rows. 0 = no memory; the caller then keeps the root's tables.
static int scan_tables_join(const ScanMovie* m, int movies)
{
	size_t rn = 0, cn = 0, fn = 0, pn = 0;
	for (int i = 0; i < movies; i++)
	{
		rn += m[i].run_n; cn += scan_centre_rows(&m[i]);
		fn += m[i].fill_n; pn += scan_path_rows(&m[i]);
	}
	u32 (*runs)[5] = (u32 (*)[5]) calloc(rn + 1, sizeof(*runs));
	u32 (*centres)[2] = (u32 (*)[2]) calloc(cn + 1, sizeof(*centres));
	u32* flags = (u32*) calloc(rn + 1, sizeof(*flags));
	unsigned char* snap = (unsigned char*) calloc(cn + 1, 1);
	u32 (*fills)[6] = (u32 (*)[6]) calloc(fn + 1, sizeof(*fills));
	u32 (*stroke_paths)[5] = (u32 (*)[5]) calloc(rn + 1, sizeof(*stroke_paths));
	float (*paths)[3] = (float (*)[3]) calloc(pn + 1, sizeof(*paths));
	if (!runs || !centres || !flags || !snap || !fills || !stroke_paths || !paths)
	{
		free(runs); free(centres); free(flags); free(snap); free(fills); free(stroke_paths); free(paths);
		return 0;
	}
	size_t r = 0, c = 0, f = 0, p = 0;
	int have_paths = 0;
	for (int i = 0; i < movies; i++)
	{
		const ScanMovie* e = &m[i];
		const size_t ec = scan_centre_rows(e), ep = scan_path_rows(e);
		for (u32 k = 0; k < e->run_n; k++)
		{
			memcpy(runs[r + k], e->runs[k], sizeof(*runs));
			runs[r + k][0] += e->vert_base;
			runs[r + k][2] += (u32) c;
			if (e->flags != NULL) flags[r + k] = e->flags[k];
			if (e->stroke_paths == NULL) continue;
			memcpy(stroke_paths[r + k], e->stroke_paths[k], sizeof(*stroke_paths));
			stroke_paths[r + k][0] += (u32) p;
		}
		for (u32 k = 0; k < e->fill_n; k++)
		{
			memcpy(fills[f + k], e->fills[k], sizeof(*fills));
			fills[f + k][0] += e->vert_base;
			fills[f + k][2] += (u32) p;
		}
		if (ec != 0) memcpy(centres + c, e->centres, ec * sizeof(*centres));
		if (ec != 0 && e->snap != NULL) memcpy(snap + c, e->snap, ec);
		if (ep != 0) { memcpy(paths + p, e->paths, ep * sizeof(*paths)); have_paths = 1; }
		r += e->run_n; c += ec; f += e->fill_n; p += ep;
	}
	hairline_run_n = (u32) rn;
	hairline_runs = (const u32 (*)[5]) runs;
	hairline_centres = (const u32 (*)[2]) centres;
	hairline_run_flags = flags;
	hairline_snap = snap;
	if (have_paths)
	{
		scan_fill_n = (u32) fn;
		scan_fills = (const u32 (*)[6]) fills;
		scan_stroke_paths = (const u32 (*)[5]) stroke_paths;
		scan_paths = (const float (*)[3]) paths;
	}
	else { free(fills); free(stroke_paths); free(paths); }
	return 1;
}

// Sets hairline_runs etc. and scan_*. Without a loaded movie that has shapes
// they are the generated tables themselves.
extern int ng_movieRenderTablesActive(void);
static void scan_tables_init(void)
{
	static int done = 0;
	enum { SCAN_MOVIES = 32 };   // NG_MAX_RENDER_MOVIES (ng_shared.c), root included
	ScanMovie m[SCAN_MOVIES];
	if (done) return;
	done = 1;
	memset(m, 0, sizeof(m));
#ifndef DYNAMIC_HOST
	if (&stroke_run_count != NULL && stroke_run_data != NULL && stroke_centre_data != NULL)
	{
		m[0].run_n = stroke_run_count;
		m[0].runs = (const u32 (*)[5]) stroke_run_data;
		m[0].centres = (const u32 (*)[2]) stroke_centre_data;
		m[0].flags = (&stroke_run_flags[0] != NULL) ? stroke_run_flags : NULL;
		m[0].snap = (&stroke_snap_data[0] != NULL) ? stroke_snap_data : NULL;
	}
	if (edge_scan_on() && &fill_run_count != NULL && fill_run_data != NULL && path_data != NULL)
	{
		m[0].fill_n = fill_run_count;
		m[0].fills = (const u32 (*)[6]) fill_run_data;
		m[0].stroke_paths = stroke_path_data != NULL ? (const u32 (*)[5]) stroke_path_data : NULL;
		m[0].paths = (const float (*)[3]) path_data;
	}
#else
	if (guest_scan.stroke_run_count != NULL)
	{
		m[0].run_n = *guest_scan.stroke_run_count;
		m[0].runs = guest_scan.stroke_run_data;
		m[0].centres = guest_scan.stroke_centre_data;
		m[0].flags = guest_scan.stroke_run_flags;
		m[0].snap = guest_scan.stroke_snap_data;
	}
	if (guest_scan.fill_run_count != NULL)
	{
		m[0].fill_n = *guest_scan.fill_run_count;
		m[0].fills = guest_scan.fill_run_data;
		m[0].stroke_paths = guest_scan.stroke_path_data;
		m[0].paths = guest_scan.path_data;
	}
#endif
	hairline_run_n = m[0].run_n;
	hairline_runs = m[0].runs;
	hairline_centres = m[0].centres;
	hairline_run_flags = m[0].flags;
	hairline_snap = m[0].snap;
	scan_fill_n = m[0].fill_n;
	scan_fills = m[0].fills;
	scan_stroke_paths = m[0].stroke_paths;
	scan_paths = m[0].paths;

	if (!ng_movieRenderTablesActive()) return;
	int n = 1;
	for (int i = 0; n < SCAN_MOVIES; i++)
	{
		const MovieEntry* e = getMovieEntryAt(i);
		if (e == NULL) break;
		// Movie 0 is the root loading itself: it draws with the root's rows.
		if (e->movie_id == 0 || e->movie_id >= SCAN_MOVIES) continue;
		ScanMovie* q = &m[n];
		q->vert_base = e->shape_vert_base;
		if (e->stroke_run_data_ptr != NULL && e->stroke_centre_data_ptr != NULL)
		{
			q->run_n = (u32) e->stroke_run_count;
			q->runs = (const u32 (*)[5]) e->stroke_run_data_ptr;
			q->centres = (const u32 (*)[2]) e->stroke_centre_data_ptr;
			q->flags = e->stroke_run_flags_ptr;
			q->snap = e->stroke_snap_data_ptr;
		}
		if (edge_scan_on() && e->fill_run_data_ptr != NULL && e->path_data_ptr != NULL)
		{
			q->fill_n = (u32) e->fill_run_count;
			q->fills = (const u32 (*)[6]) e->fill_run_data_ptr;
			q->stroke_paths = (const u32 (*)[5]) e->stroke_path_data_ptr;
			q->paths = (const float (*)[3]) e->path_data_ptr;
		}
		if (q->run_n != 0 || q->fill_n != 0) n++;
		else memset(q, 0, sizeof(*q));
	}
	if (n > 1) scan_tables_join(m, n);
}
#endif

static void hairline_init(WebGPURenderContext* ctx)
{
	stroke_snap_cache_clear();
	free(hairline_xform);
	hairline_xform = NULL;
	hairline_xform_slots = 0;
	{
		// SWF_STROKE_SNAP=0: both passes off. SWF_STROKE_SNAP_DRAWAPI=0: only
		// the drawing-API pass (prices it apart from the timeline pass).
		const char* e = getenv("SWF_STROKE_SNAP");
		const char* e2 = getenv("SWF_STROKE_SNAP_DRAWAPI");
		stroke_snap_dyn_on = !(e != NULL && e[0] == '0') && !(e2 != NULL && e2[0] == '0');
		const char* e3 = getenv("SWF_STROKE_JOIN_RULE");
		stroke_join_rule = !(e3 != NULL && e3[0] == '0');
		const char* e4 = getenv("SWF_STROKE_NOSCALE_SIGNED");
		stroke_noscale_signed = !(e4 != NULL && e4[0] == '0');
		const char* e5 = getenv("SWF_STROKE_SEAM_CAPS");
		stroke_seam_caps = (e5 != NULL && e5[0] >= '0' && e5[0] <= '9') ? e5[0] - '0' : 2;
		const char* e7 = getenv("SWF_STROKE_HINT_ENDS");
		stroke_hint_ends = !(e7 != NULL && e7[0] == '0');
		const char* e6 = getenv("SWF_STROKE_CAP_OCTAGON");
		stroke_cap_octagon = !(e6 != NULL && e6[0] == '0');
#if MSAA_SAMPLES == 1
		const char* e8 = getenv("SWF_LOWQ_HAIR_UNSNAP");
		lowq_hair_unsnap = (e8 != NULL && e8[0] == '1');
		const char* e9 = getenv("SWF_LOWQ_STROKE");
		lowq_stroke_rule = !(e9 != NULL && e9[0] == '0');
		const char* e10 = getenv("SWF_LOWQ_N4");
		lowq_n4_poly = (e10 != NULL && atof(e10) > 0.0) ? atof(e10) : 4.5;
#endif
	}
	// The CPU xform mirror also serves the drawing-API stroke snap
	// (render_webgpu_stroke_snap), so it exists whether or not the movie has
	// timeline strokes.
	if (ctx->xform_slot_count == 0)
		return;
	hairline_xform = (float*) calloc((size_t) ctx->xform_slot_count * 16, sizeof(float));
	if (hairline_xform == NULL)
		return;
	hairline_xform_slots = ctx->xform_slot_count;
	if (ctx->transform_data && ctx->transform_data_size > 0)
	{
		size_t n = ctx->transform_data_size;
		if (n > (size_t) hairline_xform_slots * 16 * sizeof(float))
			n = (size_t) hairline_xform_slots * 16 * sizeof(float);
		memcpy(hairline_xform, ctx->transform_data, n);
	}
	if (ctx->stage_to_ndc)
		memcpy(hairline_stage, ctx->stage_to_ndc, sizeof(hairline_stage));
#ifdef SCAN_TABLES
	scan_tables_init();
	{
		const char* e = getenv("SWF_STROKE_SNAP");
		if (e != NULL && e[0] == '0') { hairline_run_flags = NULL; hairline_snap = NULL; }
		const char* fw = getenv("SWF_STROKE_FLASH_WIDTH");
		hairline_flash_width = !(fw != NULL && fw[0] == '0');
	}
#else
	(void) ctx;
#endif
}

static inline void hairline_note_xform(u32 transform_id, const float m[16])
{
	if (hairline_xform != NULL && transform_id < hairline_xform_slots)
		memcpy(&hairline_xform[(size_t) transform_id * 16], m, 16 * sizeof(float));
}

static inline void hairline_note_stage(const float m[16])
{
	memcpy(hairline_stage, m, sizeof(hairline_stage));
}

// ---------------------------------------------------------------------------
// dyn_vtx_*: the room for dynamic vertices. It starts at DYN_VTX_START and doubles
// when a frame needs more, up to MAX_DYNAMIC_VERTICES; it never shrinks.
// Every draw that puts vertices there asks dyn_vtx_room (all or nothing) or
// dyn_vtx_fit (as many as there is room for) BEFORE it takes its place.
//
// Growing in the middle of a frame: what the frame has recorded so far reads the old
// GPU buffer (as vertices, and as band data through group 0). So all of the old buffer is
// sent, then copied into the new one, in a submit of its own. The recorded draws keep
// the old buffer, which the encoder holds; later ones get the new one. Places do not
// move. The old CPU copy lives until the frame ends, because a caller may still read
// vertices it found there.
// ---------------------------------------------------------------------------
// The HIGH scan (hqs_*) keeps the span ends of its bands here too, and where
// bands cannot be used it draws one rect per run of pixels.
#if MSAA_SAMPLES != 1 && HIGH_SCAN
#define MAX_DYNAMIC_VERTICES (edge_scan_on() ? 2097152u : 262144u)
#else
#define MAX_DYNAMIC_VERTICES 262144u
#endif
#ifndef DYN_VTX_START
#define DYN_VTX_START 262144u
#endif
// For tests: -DDYN_VTX_START=64 makes ordinary movies grow, and -DDYN_VTX_REGROW goes
// back to that size before every frame. The harness draws a frame again to take its picture,
// so without the second the frame that grows is never seen.
static u32 dyn_vtx_cap = 0, dyn_vtx_limit = 0;   // vertices: allocated; allowed
static void* dyn_vtx_old[32];                    // CPU copies outgrown in this frame
static int dyn_vtx_old_n = 0;
static WGPUBuffer dyn_vtx_old_buf[32];           // and GPU buffers
static int dyn_vtx_old_buf_n = 0;
static WGPUBindGroup storage_bind_group(WebGPURenderContext* ctx);

static void dyn_vtx_free_old(void)
{
	while (dyn_vtx_old_n > 0) free(dyn_vtx_old[--dyn_vtx_old_n]);
}

// After the frame's submit. Destroyed, not only released: a browser would keep them until
// its next garbage collection.
static void dyn_vtx_destroy_old(void)
{
	while (dyn_vtx_old_buf_n > 0)
	{
		const WGPUBuffer b = dyn_vtx_old_buf[--dyn_vtx_old_buf_n];
		wgpuBufferDestroy(b);
		wgpuBufferRelease(b);
	}
}

static WGPUBuffer dyn_vtx_buffer(WebGPURenderContext* ctx, u32 cap)
{
	return create_buffer(ctx->device, ctx->queue,
		WGPUBufferUsage_Vertex | WGPUBufferUsage_CopyDst | WGPUBufferUsage_CopySrc | HQS_BUFFER_USAGE,
		NULL, ctx->shape_data_size + (size_t) cap * 16, "vertex_buffer");
}

// Makes the room `cap` vertices; what is in it stays, up to there. 0 = no memory.
static int dyn_vtx_resize(WebGPURenderContext* ctx, u32 cap)
{
	const size_t size = (size_t) cap * 16, keep = (size_t) (cap < dyn_vtx_cap ? cap : dyn_vtx_cap) * 16;
	UpBuf* u = up_find(ctx->vertex_buffer);
	u8 *now = NULL, *dirty = NULL;
	WGPUBuffer buf = NULL;
	if (u != NULL && dyn_vtx_old_n < (int) (sizeof(dyn_vtx_old) / sizeof(dyn_vtx_old[0])))
	{
		now = (u8*) malloc(size);
		dirty = (u8*) calloc((size >> u->shift) + 1, 1);
	}
	if (u == NULL || (now != NULL && dirty != NULL)) buf = dyn_vtx_buffer(ctx, cap);
	if (buf == NULL)
	{
		free(now);
		free(dirty);
		return 0;
	}
	if (u != NULL) up_flush_one(ctx->queue, u);
	WGPUCommandEncoder enc = wgpuDeviceCreateCommandEncoder(ctx->device, NULL);
	wgpuCommandEncoderCopyBufferToBuffer(enc, ctx->vertex_buffer, 0, buf, 0, ctx->shape_data_size + keep);
	WGPUCommandBuffer cmd = wgpuCommandEncoderFinish(enc, NULL);
	wgpuQueueSubmit(ctx->queue, 1, &cmd);
	wgpuCommandBufferRelease(cmd);
	wgpuCommandEncoderRelease(enc);
	if (u != NULL)
	{
		memcpy(now, u->now, keep);
		memset(now + keep, 0, size - keep);   // as the GPU's buffer
		dyn_vtx_old[dyn_vtx_old_n++] = u->now;
		free(u->dirty);
		u->buf = buf;
		u->now = now;
		u->dirty = dirty;
		u->size = size;
		ctx->dyn_vtx_staging = (u32*) (void*) now;
	}
	if (dyn_vtx_old_buf_n < (int) (sizeof(dyn_vtx_old_buf) / sizeof(dyn_vtx_old_buf[0])))
		dyn_vtx_old_buf[dyn_vtx_old_buf_n++] = ctx->vertex_buffer;
	else
		wgpuBufferRelease(ctx->vertex_buffer);
	ctx->vertex_buffer = buf;
	dyn_vtx_cap = cap;
#if HQS_BINDINGS
	if (edge_scan_on() && ctx->vertex_storage_bg != NULL)
	{
		const WGPUBindGroup old = ctx->vertex_storage_bg;
		ctx->vertex_storage_bg = storage_bind_group(ctx);
		if (g_rp.group[0] == old) g_rp.group[0] = ctx->vertex_storage_bg;   // the open pass goes on with it
		wgpuBindGroupRelease(old);
	}
#endif
	return 1;
}

// Makes room for `need` vertices in all; 0 = above the limit, or no memory (then what
// there is becomes the limit).
static int dyn_vtx_grow(WebGPURenderContext* ctx, size_t need)
{
	if (need > dyn_vtx_limit) return 0;
	u32 cap = dyn_vtx_cap;
	while (cap < need) cap *= 2;
	if (cap > dyn_vtx_limit) cap = dyn_vtx_limit;
	if (dyn_vtx_resize(ctx, cap)) return 1;
	dyn_vtx_limit = dyn_vtx_cap;
	return 0;
}

// Is there room for n more dynamic vertices?
static inline int dyn_vtx_room(WebGPURenderContext* ctx, size_t n)
{
	return ctx->dynamic_vertex_used + n <= dyn_vtx_cap || dyn_vtx_grow(ctx, ctx->dynamic_vertex_used + n);
}

static u32 dyn_vtx_fit_grow(WebGPURenderContext* ctx, u32 n)
{
	if (dyn_vtx_room(ctx, n)) return n;
	const u32 left = dyn_vtx_limit - ctx->dynamic_vertex_used;
	if (n > left) n = left;
	return dyn_vtx_room(ctx, n) ? n : dyn_vtx_cap - ctx->dynamic_vertex_used;
}

// As many of n vertices as there is room for.
static inline u32 dyn_vtx_fit(WebGPURenderContext* ctx, u32 n)
{
	return (size_t) ctx->dynamic_vertex_used + n <= dyn_vtx_cap ? n : dyn_vtx_fit_grow(ctx, n);
}

static void create_buffers_and_upload(WebGPURenderContext* ctx)
{
	// Vertex buffer (shape geometry) — over-allocate for dynamic rendering.
	// MAX_DYNAMIC_RECTS must accommodate the largest per-frame draw count: each
	// dynamic createTextField with a border emits 4 draw_rect calls (one per
	// border edge), plus one draw_tris per glyph rendered. Tests like
	// avm1/edittext_stylesheet create 60+ text fields with borders + glyphs.
	// T5 (2026-08-01): raised 1024/32768 -> 4096/262144. The old vertex budget
	// capped native text at ~74 DefineFont3 glyphs per FRAME (a 30pt glyph
	// tessellates to ~340-440 vertices), which truncated a dense page mid-word
	// (fonts/embed_matching/fallback_preferences stopped inside "Regular" and
	// blanked every field below it). Cost: the dynamic vertex staging mirror and
	// its GPU region start at 4 MB instead of 0.5 MB (they grow, dyn_vtx_*), the
	// colour region is 64 KB instead of 16 KB.
	#define MAX_DYNAMIC_RECTS 4096      // max color slots for dynamic rendering
	dyn_vtx_limit = MAX_DYNAMIC_VERTICES;
	dyn_vtx_cap = DYN_VTX_START < dyn_vtx_limit ? DYN_VTX_START : dyn_vtx_limit;
	{
		u32 orig_verts = (u32)(ctx->shape_data_size / (4 * sizeof(u32)));
		up_free();
		dyn_vtx_free_old();
#ifdef __EMSCRIPTEN__
		up_diff = 1;
#else
		up_diff = getenv("SWF_PARTIAL_UPLOAD") != NULL && getenv("SWF_PARTIAL_UPLOAD")[0] == '1';
#endif
		ctx->vertex_buffer = dyn_vtx_buffer(ctx, dyn_vtx_cap);
		if (ctx->shape_data && ctx->shape_data_size > 0)
			wgpuQueueWriteBuffer(ctx->queue, ctx->vertex_buffer, 0,
				ctx->shape_data, ctx->shape_data_size);
		ctx->dynamic_vertex_base = orig_verts;
	}

	// Storage buffers
	// Over-allocate xform buffer to leave room for dynamic composed transform
	// slots.  compose_children() in tag.c needs unique slots when multiple
	// sprite instances share the same child transform_id.
	{
		u32 orig_slots = (u32)(ctx->transform_data_size / (16 * sizeof(float)));
		// Dynamic composed-transform slots, allocated fresh each frame by
		// compose_children() (one per nested/attached child instance). Games
		// that build a large grid of attachMovie'd clips need many: Tetris's
		// board alone is up to ~180 cells x 3 child shapes. 512 exhausted
		// mid-board, so the overflow fell back to overwriting the shared child
		// transform_id in place — every block collapsed onto the last one's
		// matrix (only one cell rendered). 4096 covers a full board + falling
		// piece + preview with headroom.
		u32 extra_slots = 4096;
		u32 total_slots = orig_slots + extra_slots;
		size_t total_size = (size_t)total_slots * 16 * sizeof(float);
		ctx->xform_buffer = create_buffer(ctx->device, ctx->queue,
			WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst,
			NULL, total_size, "xform_buffer");
		UpBuf* up = up_register(ctx->xform_buffer, NULL, 0, total_size, 8);
#ifdef __EMSCRIPTEN__
		// tag.c reads composed matrices back from here (entry_world_matrix).
		ctx->xform_mirror = up != NULL ? (float*) up->now : NULL;
		ctx->xform_mirror_valid = (u8*) calloc((size_t) total_slots, 1);
#else
		(void) up;
#endif
		// Upload original data into the first orig_slots
		if (ctx->transform_data && ctx->transform_data_size > 0)
			wgpuQueueWriteBuffer(ctx->queue, ctx->xform_buffer, 0,
				ctx->transform_data, ctx->transform_data_size);
		ctx->xform_slot_count = total_slots;
	}

	// Color buffer — over-allocate for dynamic rect colors
	{
		u32 orig_colors = ctx->color_data_size > 0
			? (u32)(ctx->color_data_size / (4 * sizeof(float))) : 1;
		size_t extra_bytes = (size_t)MAX_DYNAMIC_RECTS * 4 * sizeof(float);
		size_t total_size = ctx->color_data_size + extra_bytes;
		ctx->color_buffer = create_buffer(ctx->device, ctx->queue,
			WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst,
			NULL, total_size, "color_buffer");
		if (ctx->color_data && ctx->color_data_size > 0)
			wgpuQueueWriteBuffer(ctx->queue, ctx->color_buffer, 0,
				ctx->color_data, ctx->color_data_size);
		ctx->dynamic_color_base = orig_colors;
	}

	// CPU staging mirrors for the dynamic vertex/color regions (batched upload —
	// see the comment on dyn_vtx_staging in render_webgpu.h).
	ctx->dyn_vtx_staging = (u32*)calloc((size_t)dyn_vtx_cap * 4, sizeof(u32));
	ctx->dyn_color_staging = (float*)calloc((size_t)MAX_DYNAMIC_RECTS * 4, sizeof(float));
	if (ctx->dyn_vtx_staging != NULL && up_register(ctx->vertex_buffer, ctx->dyn_vtx_staging,
		(size_t)ctx->dynamic_vertex_base * 4 * sizeof(u32), (size_t)dyn_vtx_cap * 4 * sizeof(u32), 12) == NULL)
	{
		free(ctx->dyn_vtx_staging);
		ctx->dyn_vtx_staging = NULL;
	}
	if (ctx->dyn_color_staging != NULL && up_register(ctx->color_buffer, ctx->dyn_color_staging,
		(size_t)ctx->dynamic_color_base * 4 * sizeof(float), (size_t)MAX_DYNAMIC_RECTS * 4 * sizeof(float), 8) == NULL)
	{
		free(ctx->dyn_color_staging);
		ctx->dyn_color_staging = NULL;
	}

	hairline_init(ctx);

	// Over-allocate uninv_mat and inv_mat buffers for dynamic gradient + bitmap matrices
	#define MAX_DYNAMIC_GRADIENTS 64
	u32 dynamic_bitmap_cap = MAX_DYNAMIC_BITMAP_SLOTS;
	{
		u32 static_mats = ctx->uninv_mat_data_size > 0
			? (u32)(ctx->uninv_mat_data_size / (16 * sizeof(float))) : 0;
		size_t total_mat_size = (size_t)(static_mats + MAX_DYNAMIC_GRADIENTS + dynamic_bitmap_cap) * 16 * sizeof(float);
		if (total_mat_size == 0) total_mat_size = 16 * sizeof(float); // minimum 1 slot

		ctx->uninv_mat_buffer = create_buffer(ctx->device, ctx->queue,
			WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst,
			NULL, total_mat_size, "uninv_mat_buffer");
		if (ctx->uninv_mat_data && ctx->uninv_mat_data_size > 0)
			wgpuQueueWriteBuffer(ctx->queue, ctx->uninv_mat_buffer, 0,
				ctx->uninv_mat_data, ctx->uninv_mat_data_size);

		ctx->inv_mat_buffer = create_buffer(ctx->device, ctx->queue,
			WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst,
			NULL, total_mat_size, "inv_mat_buffer");
		up_register(ctx->inv_mat_buffer, NULL, 0, total_mat_size, 8);

		ctx->static_mat_count = static_mats;
		ctx->dynamic_gradient_capacity = MAX_DYNAMIC_GRADIENTS;
	}

	// Slot table: static bitmaps + per-frame dynamic slots, 8 u32 each.
	{
		u32 total_bmp_slots = (u32)ctx->bitmap_count + dynamic_bitmap_cap;
		ctx->bitmap_sizes_buffer = create_buffer(ctx->device, ctx->queue,
			WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst,
			NULL, 8 * sizeof(u32) * total_bmp_slots, "bitmap_sizes_buffer");
		up_register(ctx->bitmap_sizes_buffer, NULL, 0, 8 * sizeof(u32) * total_bmp_slots, 8);
		ctx->dynamic_bitmap_base = (u32)ctx->bitmap_count;
		ctx->dynamic_bitmap_capacity = dynamic_bitmap_cap;
		ctx->dynamic_bitmap_used = 0;
	}

	// Over-allocate cxform buffer for dynamic runtime cxform slots
	// (Color.setRGB/setTransform modify cx_* at runtime)
	{
		u32 orig_cxform_slots = ctx->cxform_data_size > 0
			? (u32)(ctx->cxform_data_size / (20 * sizeof(float))) : 1;
		u32 extra_cxform_slots = 256;
		u32 total_cxform_slots = orig_cxform_slots + extra_cxform_slots;
		size_t total_cxform_size = (size_t)total_cxform_slots * 20 * sizeof(float);
		ctx->cxform_buffer = create_buffer(ctx->device, ctx->queue,
			WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst,
			NULL, total_cxform_size, "cxform_buffer");
		up_register(ctx->cxform_buffer, NULL, 0, total_cxform_size, 8);
		if (ctx->cxform_data && ctx->cxform_data_size > 0)
			wgpuQueueWriteBuffer(ctx->queue, ctx->cxform_buffer, 0,
				ctx->cxform_data, ctx->cxform_data_size);
		ctx->cxform_slot_count = total_cxform_slots;
	}

	// Uniform buffers (small, updated per-frame/per-draw)
	ctx->stage_to_ndc_buf = create_buffer(ctx->device, ctx->queue,
		WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst,
		NULL, 64, "stage_to_ndc_uniform");  // mat4 = 64 bytes

	ctx->transform_id_buf = create_buffer(ctx->device, ctx->queue,
		WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst,
		NULL, 16, "transform_id_uniform");  // u32 padded to 16 bytes (min uniform alignment)

	ctx->extra_transform_id_buf = create_buffer(ctx->device, ctx->queue,
		WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst,
		NULL, 16, "extra_transform_id_uniform");  // u32 padded to 16 bytes

	ctx->extra_transform_buf = create_buffer(ctx->device, ctx->queue,
		WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst,
		NULL, 64, "extra_transform_uniform");  // mat4 = 64 bytes

	ctx->cxform_id_buf = create_buffer(ctx->device, ctx->queue,
		WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst,
		NULL, 16, "cxform_id_uniform");  // u32 padded to 16 bytes

	ctx->cxform_uniform_buf = create_buffer(ctx->device, ctx->queue,
		WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst,
		NULL, 80, "cxform_uniform");  // 20 floats = 80 bytes

	up_register(ctx->stage_to_ndc_buf, NULL, 0, 64, 8);
	up_register(ctx->extra_transform_id_buf, NULL, 0, 16, 8);
	up_register(ctx->extra_transform_buf, NULL, 0, 64, 8);
	up_register(ctx->cxform_id_buf, NULL, 0, 16, 8);
	up_register(ctx->cxform_uniform_buf, NULL, 0, 80, 8);
}

// ---------------------------------------------------------------------------
// create_textures: gradient texture array, bitmap texture array, MSAA
// ---------------------------------------------------------------------------
static void create_textures(WebGPURenderContext* ctx)
{
	size_t sizeof_gradient = 256 * 4; // 256 RGBA8 entries per gradient = 1024 bytes
	size_t num_gradients = ctx->gradient_data_size / sizeof_gradient;
	u32 total_gradient_layers = (u32)num_gradients + MAX_DYNAMIC_GRADIENTS;
	if (total_gradient_layers == 0) total_gradient_layers = 1; // minimum 1 layer
	ctx->static_gradient_count = (u32)num_gradients;
	// One row per gradient, so the texture's HEIGHT is the ramp count and must
	// fit maxTextureDimension2D (8192 by default: 8128 static gradients plus
	// the dynamic rows). Past that the texture would be invalid and take every
	// draw with it; instead the rows stop at the limit, the dynamic rows go
	// first, and the gradients that lost their row draw from whatever an
	// out-of-range textureLoad returns.
	u32 grad_rows_max = ctx->max_texture_dimension_2d ? ctx->max_texture_dimension_2d : 8192;
	u32 static_grad_rows = (u32)num_gradients;
	// A gradient's id is also its matrix's, and bitmap fills have matrices too: the
	// dynamic ids start after both, or they overwrite the last bitmap matrices.
	const size_t static_mats = ctx->uninv_mat_data_size / (16 * sizeof(float));
	if (static_mats > num_gradients && static_mats + MAX_DYNAMIC_GRADIENTS <= grad_rows_max)
	{
		ctx->static_gradient_count = (u32) static_mats;
		total_gradient_layers = (u32) static_mats + MAX_DYNAMIC_GRADIENTS;
	}
	if (total_gradient_layers > grad_rows_max)
	{
		total_gradient_layers = grad_rows_max;
		if (static_grad_rows > grad_rows_max) static_grad_rows = grad_rows_max;
		if (ctx->dynamic_gradient_capacity > grad_rows_max - static_grad_rows)
			ctx->dynamic_gradient_capacity = grad_rows_max - static_grad_rows;
		render_texture_problem("[render] %u gradients exceed the GPU's %u-row texture limit; "
		                       "%u static gradients and %u dynamic ones per frame get a row",
		                       (unsigned)num_gradients, grad_rows_max, static_grad_rows,
		                       grad_rows_max - static_grad_rows);
	}

	// --- Gradient texture (always created, over-allocated for dynamic gradients) ---
	// Each gradient ramp is 256x1 RGBA8. We pack one ramp per ROW of a single
	// 256 x total_gradient_layers 2D texture rather than using array layers,
	// because maxTextureArrayLayers is only 256 on some adapters (notably
	// SwiftShader / WSL2 browsers) and content-heavy SWFs have far more
	// gradients than that (e.g. Meteor Storm: 519). maxTextureDimension2D is
	// 8192+, so the row-packed layout scales to thousands of gradients.
	{
		WGPUTextureDescriptor tex_desc = {0};
		tex_desc.label = WGPU_LABEL("gradient_tex");
		tex_desc.dimension = WGPUTextureDimension_2D;
		tex_desc.size = (WGPUExtent3D){256, total_gradient_layers, 1};
		tex_desc.format = WGPUTextureFormat_RGBA8Unorm;
		tex_desc.mipLevelCount = 1;
		tex_desc.sampleCount = 1;
		tex_desc.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
		texture_scope_push(ctx);
		ctx->gradient_tex = wgpuDeviceCreateTexture(ctx->device, &tex_desc);
		texture_scope_pop(ctx, "gradient_tex");

		WGPUTextureViewDescriptor view_desc = {0};
		view_desc.dimension = WGPUTextureViewDimension_2D;
		view_desc.arrayLayerCount = 1;
		view_desc.mipLevelCount = 1;
		ctx->gradient_tex_view = wgpuTextureCreateView(ctx->gradient_tex, &view_desc);

		// Upload static gradient data — consecutive 256-texel ramps map to
		// consecutive rows (bytesPerRow = one ramp, rowsPerImage = ramp count).
		if (static_grad_rows > 0)
		{
			WGPUTexelCopyTextureInfo dest = {0};
			dest.texture = ctx->gradient_tex;
			WGPUTexelCopyBufferLayout layout = {0};
			layout.bytesPerRow = 256 * 4;
			layout.rowsPerImage = static_grad_rows;
			WGPUExtent3D extent = {256, static_grad_rows, 1};
			wgpuQueueWriteTexture(ctx->queue, &dest, ctx->gradient_data,
			                      (size_t)static_grad_rows * 256 * 4, &layout, &extent);
		}

		WGPUSamplerDescriptor samp_desc = {0};
		samp_desc.label = WGPU_LABEL("gradient_sampler");
		samp_desc.addressModeU = WGPUAddressMode_ClampToEdge;
		samp_desc.addressModeV = WGPUAddressMode_ClampToEdge;
		samp_desc.magFilter = WGPUFilterMode_Linear;
		samp_desc.minFilter = WGPUFilterMode_Linear;
		samp_desc.maxAnisotropy = 1;
		ctx->gradient_sampler = wgpuDeviceCreateSampler(ctx->device, &samp_desc);
	}

	// --- Bitmap samplers. The pool textures are created later: static pools
	// in render_webgpu_finalize_bitmaps, dynamic pools on first use. ---
	{
		WGPUSamplerDescriptor samp_desc = {0};
		samp_desc.label = WGPU_LABEL("bitmap_sampler");
		samp_desc.addressModeU = WGPUAddressMode_ClampToEdge;
		samp_desc.addressModeV = WGPUAddressMode_ClampToEdge;
		samp_desc.magFilter = WGPUFilterMode_Nearest;
		samp_desc.minFilter = WGPUFilterMode_Nearest;
		samp_desc.maxAnisotropy = 1;
		ctx->bitmap_sampler = wgpuDeviceCreateSampler(ctx->device, &samp_desc);

		// Same addressing, Linear filtering — bound at group(2) binding(4) and
		// used only by the smoothed fill types (0x40 / 0x41).
		samp_desc.label = WGPU_LABEL("bitmap_sampler_linear");
		samp_desc.magFilter = WGPUFilterMode_Linear;
		samp_desc.minFilter = WGPUFilterMode_Linear;
		ctx->bitmap_sampler_linear = wgpuDeviceCreateSampler(ctx->device, &samp_desc);
	}

	// --- MSAA texture (MSAA_SAMPLES x) ---
	{
		WGPUTextureDescriptor tex_desc = {0};
		tex_desc.label = WGPU_LABEL("msaa_texture");
		tex_desc.dimension = WGPUTextureDimension_2D;
		tex_desc.size = (WGPUExtent3D){(u32)ctx->width, (u32)ctx->height, 1};
		tex_desc.format = ctx->surface_format;
		tex_desc.mipLevelCount = 1;
		tex_desc.sampleCount = MSAA_SAMPLES;
		tex_desc.usage = WGPUTextureUsage_RenderAttachment;
		ctx->msaa_texture = wgpuDeviceCreateTexture(ctx->device, &tex_desc);

		WGPUTextureViewDescriptor view_desc = {0};
		view_desc.mipLevelCount = 1;
		view_desc.arrayLayerCount = 1;
		ctx->msaa_view = wgpuTextureCreateView(ctx->msaa_texture, &view_desc);
	}

	// --- Depth-stencil MSAA texture (for clip masks) ---
	{
		WGPUTextureDescriptor tex_desc = {0};
		tex_desc.label = WGPU_LABEL("depth_stencil_texture");
		tex_desc.dimension = WGPUTextureDimension_2D;
		tex_desc.size = (WGPUExtent3D){(u32)ctx->width, (u32)ctx->height, 1};
		tex_desc.format = WGPUTextureFormat_Depth24PlusStencil8;
		tex_desc.mipLevelCount = 1;
		tex_desc.sampleCount = MSAA_SAMPLES;
		tex_desc.usage = WGPUTextureUsage_RenderAttachment;
		ctx->depth_stencil_texture = wgpuDeviceCreateTexture(ctx->device, &tex_desc);

		WGPUTextureViewDescriptor view_desc = {0};
		view_desc.mipLevelCount = 1;
		view_desc.arrayLayerCount = 1;
		ctx->depth_stencil_view = wgpuTextureCreateView(ctx->depth_stencil_texture, &view_desc);
	}
}

// Full-screen NDC quad, colour writes off — the geometry of a clip-mask POP.
//
// Ruffle re-draws the masker itself for its ClearMaskStencil pass
// (core/src/display_object.rs:1256-1269); we would have to keep "re-draw this
// masker" alive across five different push sites, so we cover the screen
// instead. Equivalent, because Equal(level) selects precisely the texels the
// innermost mask raised. NOT render_webgpu_draw_rect: that goes through the
// dynamic vertex/colour staging and silently no-ops when it is full, which
// would turn a stencil pop into a capacity bug, and it depends on whatever
// stage transform is installed. An NDC quad has neither problem and needs no
// vertex buffer, no bind group data and no transform slot.
static const char* stencil_clear_wgsl =
"@vertex fn vs_main(@builtin(vertex_index) vi: u32) -> @builtin(position) vec4f {\n"
"  var positions = array<vec2f, 6>(\n"
"    vec2f(-1.0, -1.0), vec2f(1.0, -1.0), vec2f(-1.0, 1.0),\n"
"    vec2f(-1.0, 1.0), vec2f(1.0, -1.0), vec2f(1.0, 1.0)\n"
"  );\n"
"  return vec4f(positions[vi], 0.0, 1.0);\n"
"}\n"
"\n"
"@fragment fn fs_main() -> @location(0) vec4f {\n"
"  return vec4f(0.0, 0.0, 0.0, 0.0);\n"
"}\n";

// The pipelines that also mark paint of alpha 0, used while the
// innermost open child layer is an ALPHA one (render_webgpu_begin_child_layer).
static WGPURenderPipeline g_alpha_mark_pipeline[2];   // [1] = stencil test
static u8 g_child_layer_mark[sizeof(((WebGPURenderContext*) 0)->child_layers) / sizeof(((WebGPURenderContext*) 0)->child_layers[0])];
// Whether red is the coverage everywhere in the ALPHA layers: other pipelines (a filter's or
// a blend's composite in the child) leave colours there. One bit for each level.
static u32 g_mark_other;
static const WebGPURenderContext* g_mark_ctx;   // while such a layer is open
static void mark_note_draw(WGPURenderPipeline pipe)
{
	const WebGPURenderContext* c = g_mark_ctx;
	if (c == NULL || c->child_layer_open <= 0) return;
	if (pipe == g_alpha_mark_pipeline[0] || pipe == g_alpha_mark_pipeline[1]
	    || pipe == c->stencil_write_pipeline || pipe == c->stencil_clear_pipeline) return;
	g_mark_other |= 1u << (c->child_layer_open - 1);
}
#if EXACT_BLEND
// ---------------------------------------------------------------------------
// cnt_*: which pixels of a child in SUBTRACT, INVERT or HARDLIGHT hold more than one paint.
// Over a clear group Flash puts the child's own colour, but where two paints of it meet
// the blend's formula holds (Flash Player 32, regression/avm{1,2}_empty_layer_*). The child's
// draws are noted (rp_draw) and drawn once more into a stencil when it is laid down; the
// pixels with two or more get a red level in the copy of the group, where that is clear
// (blend_shader_wgsl_frag reads it). A cached child is one paint, the paints of a group in the child count one by one. A clip inside the child is
// not followed: what it cuts away still counts. The scene (scn_count) does all this by itself.
// ---------------------------------------------------------------------------
typedef struct { WGPUBuffer vb; u32 first, n, instance, id, style[2]; } CntDraw;
static struct
{
	WGPURenderPipeline count, flag;
	WGPUTexture ds;
	WGPUTextureView ds_view;
	WGPUDevice dev;
	u32 w, h;
	CntDraw* draw;
	size_t n, cap;
	const WebGPURenderContext* ctx;   // NULL: nothing is followed
	int level, cached;                // child_layer_open of that child; the cached groups open around it
	u32 id;
} g_cnt;
static int cnt_cached_now(void);
static u8 g_ground[32];   // 1: the bitmap at that depth is a cached one (render_webgpu_group_ground)
static int g_ground_n = 0;
void render_webgpu_group_ground(int add, int cached)
{
	if (add < 0) { if (g_ground_n > 0) g_ground_n--; return; }
	if (g_ground_n < 32) g_ground[g_ground_n] = cached != 0;
	g_ground_n++;
}
// Over the clear pixels of a cached bitmap the formula holds for every paint.
static int ground_cached(void) { return g_ground_n > 0 && g_ground_n <= 32 && g_ground[g_ground_n - 1]; }
static inline int cnt_mode(int m) { return m == 9 || m == 10 || m == 14; }
static void cnt_next(void) { if (g_cnt.ctx != NULL && cnt_cached_now() <= g_cnt.cached) g_cnt.id += 2; }
static void cnt_note_draw(u32 n, u32 instances, u32 first, u32 instance)
{
	const WebGPURenderContext* c = g_cnt.ctx;
	if (c == NULL || c->child_layer_open < g_cnt.level || c->mask_capture_depth > 0 || g_rp.vb == NULL || instances != 1
	    || g_rp.pipe == c->stencil_write_pipeline || g_rp.pipe == c->stencil_clear_pipeline) return;
	first += g_rp.vb_first;
	// The triangles of one style in a row are one paint, the fill and the stroke of a shape two.
	const u32* v = cnt_cached_now() > g_cnt.cached ? NULL
	             : first >= c->dynamic_vertex_base ? (c->dyn_vtx_staging != NULL ? c->dyn_vtx_staging + (size_t) (first - c->dynamic_vertex_base) * 4 : NULL)
	             : c->shape_data != NULL ? (const u32*) c->shape_data + (size_t) first * 4 : NULL;
	for (u32 a = 0, b; a < n; a = b)
	{
		const u32 style[2] = { v != NULL ? v[a * 4 + 2] & 0xFFu : 0, v != NULL ? v[a * 4 + 3] : 0 };
		b = v == NULL ? n : a + 3;
		while (b + 2 < n && (v[b * 4 + 2] & 0xFFu) == style[0] && v[b * 4 + 3] == style[1]) b += 3;
		if (b + 2 >= n) b = n;
		if (g_cnt.n == g_cnt.cap)
		{
			const size_t cap = g_cnt.cap ? 2 * g_cnt.cap : 64;
			CntDraw* d = (CntDraw*) realloc(g_cnt.draw, cap * sizeof(CntDraw));
			if (d == NULL) return;
			g_cnt.draw = d;
			g_cnt.cap = cap;
		}
		const CntDraw* last = g_cnt.n > 0 ? &g_cnt.draw[g_cnt.n - 1] : NULL;
		if (v != NULL && last != NULL && last->id >= g_cnt.id && (last->style[0] != style[0] || last->style[1] != style[1])) g_cnt.id = last->id + 1;
		g_cnt.draw[g_cnt.n++] = (CntDraw){ g_rp.vb, first + a, b - a, instance, g_cnt.id, { style[0], style[1] } };
	}
}
#else
void render_webgpu_group_ground(int add, int cached) { (void) add; (void) cached; }
#endif
static WGPURenderPipeline draw_pipeline(const WebGPURenderContext* ctx, int stencil)
{
	if (ctx->child_layer_open > 0 && g_child_layer_mark[ctx->child_layer_open - 1])
		return g_alpha_mark_pipeline[stencil];
	return stencil ? ctx->stencil_test_pipeline : ctx->render_pipeline;
}

// What the bound pipeline does with colour: 0 = something else (a blend mode, a
// mask), 1 = straight over, 2 = premultiplied over.
static int g_over_kind = 0;
static void restore_draw_pipeline(WebGPURenderContext* ctx);
#if FILL_PREMUL
// Binds it if the n vertices at v paint a bitmap that may need it.
static int fill_premul_bind(WebGPURenderContext* ctx, const u32* v, size_t n)
{
	if (!g_fill_premul.wanted || v == NULL || g_over_kind != 1 || ctx->mask_capture_depth > 0) return 0;
	if (ctx->child_layer_open > 0 && g_child_layer_mark[ctx->child_layer_open - 1]) return 0;
	for (size_t i = 0; i < n; i++)
		if ((v[i * 4 + 2] & 0xF0u) == 0x40u)
		{
			wgpuRenderPassEncoderSetPipeline(ctx->render_pass, g_fill_premul.pipeline[ctx->mask_ref != 0]);
			return 1;
		}
	return 0;
}
#endif
static int turned_layer_open(void);
static int g_backdrop_due = 0;   // render_webgpu_capture_backdrop
static int g_exact_layers = 0;   // in this frame: see exact_layer_room
static u32 hqs_clock = 0;        // frames
static u32 hqs_new[2];   // pictures that were not there: in the last frame, in this one so far
#if OVER_ON
static WGPUTextureView g_pass_view, g_pass_msaa, g_pass_ds;
static int g_nested_filter_level;
static void bind_premul_pipeline(WebGPURenderContext* ctx);
static void begin_group_pass_on(WebGPURenderContext* ctx, WGPUTextureView view, WGPUTextureView msaa_view, WGPUTextureView ds_view);
static void over_note_cxform(u32 slot, const float* cx);
#endif
#if SCN
static int scn_on(void);
static void scn_create_pipeline(WebGPURenderContext* ctx, WGPURenderPipelineDescriptor rp, const WGPUDepthStencilState* normal);
static void scn_note_cxform(u32 slot, const float* cx);
static void scn_frame(WebGPURenderContext* ctx);
static void scn_flush(WebGPURenderContext* ctx);
static void scn_push(const WebGPURenderContext* ctx);
static void scn_pop(void);
static void scn_free(void);
static WGPUTextureView g_pass_view, g_pass_msaa, g_pass_ds;
static int g_nested_filter_level;
static void begin_group_pass_on(WebGPURenderContext* ctx, WGPUTextureView view, WGPUTextureView msaa_view, WGPUTextureView ds_view);
static int scn_layer_mode = 0;         // the blend mode of the child layer opened next
static int scn_last_ok = 0;            // see scn_last
static struct { int mode; float mul, add; } scn_how;   // how that layer is laid: blend mode, alpha row
#endif
#if OVER_ON
static struct
{
	WGPURenderPipeline pipeline[4][2];   // [straight, premultiplied, straight in a layer, that without a copy][stencil test]
	WGPUBindGroupLayout bgl;
	WGPUTexture tex;                     // the copy of the target
	WGPUBindGroup bg;
	u32 w, h;
	u32 copies;                          // in this frame
} g_over;
#define OVER_COPIES_MAX 512              // then the blend unit does the rest

// `rp`: the description of the ordinary draw pipelines.
static void over_create_pipelines(WebGPURenderContext* ctx, WGPURenderPipelineDescriptor rp,
                                  const WGPUDepthStencilState* normal, const WGPUDepthStencilState* test)
{
	WGPUBindGroupLayoutEntry e = {0};
	e.visibility = WGPUShaderStage_Fragment;
	e.texture.sampleType = WGPUTextureSampleType_UnfilterableFloat;
	e.texture.viewDimension = WGPUTextureViewDimension_2D;
	WGPUBindGroupLayoutDescriptor bd = {0};
	bd.entryCount = 1;
	bd.entries = &e;
	g_over.bgl = wgpuDeviceCreateBindGroupLayout(ctx->device, &bd);
	WGPUBindGroupLayout bgls[4] = { ctx->vertex_storage_bgl, ctx->vertex_uniform_bgl, ctx->fragment_sampler_bgl, g_over.bgl };
	WGPUPipelineLayoutDescriptor pd = {0};
	pd.bindGroupLayoutCount = 4;
	pd.bindGroupLayouts = bgls;
	WGPUPipelineLayout layout = wgpuDeviceCreatePipelineLayout(ctx->device, &pd);

	const size_t n = strlen(fragment_wgsl), m = strlen(over_wgsl);
	char* text = (char*) malloc(n + m + 1);
	assert(text != NULL);
	memcpy(text, fragment_wgsl, n);
	memcpy(text + n, over_wgsl, m + 1);
	WGPUShaderModule module = create_shader(ctx->device, text, "over_shader");
	free(text);

	WGPUColorTargetState ct = {0};
	ct.format = ctx->surface_format;
	ct.writeMask = WGPUColorWriteMask_All;
	WGPUFragmentState fs = {0};
	fs.module = module;
	fs.targetCount = 1;
	fs.targets = &ct;
	rp.layout = layout;
	rp.fragment = &fs;
	WGPUBlendState over = {0};
	over.color = (WGPUBlendComponent){ WGPUBlendOperation_Add, WGPUBlendFactor_One, WGPUBlendFactor_OneMinusSrcAlpha };
	over.alpha = over.color;
	for (int k = 0; k < 8; k++)
	{
		ct.blend = (k >> 1) == 3 ? &over : NULL;
		fs.entryPoint = (k >> 1) == 3 ? WGPU_LABEL("fs_layer_paint") : (k >> 1) == 2 ? WGPU_LABEL("fs_over_layer") : (k >> 1) ? WGPU_LABEL("fs_over_premul") : WGPU_LABEL("fs_over");
		rp.label = WGPU_LABEL("over_pipeline");
		rp.depthStencil = (k & 1) ? test : normal;
		g_over.pipeline[k >> 1][k & 1] = wgpuDeviceCreateRenderPipeline(ctx->device, &rp);
		assert(g_over.pipeline[k >> 1][k & 1] != NULL);
	}
	wgpuShaderModuleRelease(module);
	wgpuPipelineLayoutRelease(layout);
}

static void over_free(void)
{
	for (int k = 0; k < 8; k++)
		if (g_over.pipeline[k >> 1][k & 1]) wgpuRenderPipelineRelease(g_over.pipeline[k >> 1][k & 1]);
	if (g_over.bg) wgpuBindGroupRelease(g_over.bg);
	if (g_over.tex) wgpuTextureRelease(g_over.tex);
	if (g_over.bgl) wgpuBindGroupLayoutRelease(g_over.bgl);
	memset(&g_over, 0, sizeof(g_over));
}
#endif

// ---------------------------------------------------------------------------
// create_pipelines: render pipeline + compute pipeline
// ---------------------------------------------------------------------------
static void create_pipelines(WebGPURenderContext* ctx)
{
	// --- Bind group layouts ---

	// Group 0: storage buffers (vertex + fragment)
	WGPUBindGroupLayoutEntry bg0_entries[5 + HQS_BINDINGS] = {0};
	for (int i = 0; i < 4; i++)
	{
		bg0_entries[i].binding = i;
		bg0_entries[i].visibility = WGPUShaderStage_Vertex;
		bg0_entries[i].buffer.type = WGPUBufferBindingType_ReadOnlyStorage;
	}
	// Entry 4: cxform buffer (fragment shader)
	bg0_entries[4].binding = 4;
	bg0_entries[4].visibility = WGPUShaderStage_Fragment;
	bg0_entries[4].buffer.type = WGPUBufferBindingType_ReadOnlyStorage;
#if HQS_BINDINGS
	// The bands of the HIGH scan (HQS_FS_BAND).
	bg0_entries[5].binding = 5;
	bg0_entries[5].visibility = WGPUShaderStage_Vertex | WGPUShaderStage_Fragment;
	bg0_entries[5].buffer.type = WGPUBufferBindingType_ReadOnlyStorage;
#endif

	WGPUBindGroupLayoutDescriptor bg0_desc = {0};
	bg0_desc.label = WGPU_LABEL("storage_bgl");
	bg0_desc.entryCount = 5 + (HQS_BINDINGS && edge_scan_on());
	bg0_desc.entries = bg0_entries;
	ctx->vertex_storage_bgl = wgpuDeviceCreateBindGroupLayout(ctx->device, &bg0_desc);

	// Group 1: vertex uniforms
	WGPUBindGroupLayoutEntry bg1_entries[2] = {0};
	bg1_entries[0].binding = 0;
	bg1_entries[0].visibility = WGPUShaderStage_Vertex | WGPUShaderStage_Fragment;   // HQS_FS: the stage colour
	bg1_entries[0].buffer.type = WGPUBufferBindingType_Uniform;
	bg1_entries[1].binding = 1;
	bg1_entries[1].visibility = WGPUShaderStage_Vertex;
	bg1_entries[1].buffer.type = WGPUBufferBindingType_Uniform;

	WGPUBindGroupLayoutDescriptor bg1_desc = {0};
	bg1_desc.label = WGPU_LABEL("vertex_uniform_bgl");
	bg1_desc.entryCount = 2;
	bg1_desc.entries = bg1_entries;
	ctx->vertex_uniform_bgl = wgpuDeviceCreateBindGroupLayout(ctx->device, &bg1_desc);

	// Group 2: fragment textures + samplers: gradient tex (0), gradient samp (1),
	// bitmap samp nearest (2), bitmap samp linear (3), then one texture_2d_array
	// per bitmap pool (BITMAP_POOL_BINDING_BASE + i). 13 sampled textures per
	// stage, under WebGPU's guaranteed 16.
	WGPUBindGroupLayoutEntry bg2_entries[BITMAP_POOL_BINDING_BASE + BITMAP_POOL_COUNT] = {0};
	bg2_entries[0].binding = 0;
	bg2_entries[0].visibility = WGPUShaderStage_Fragment;
	bg2_entries[0].texture.sampleType = WGPUTextureSampleType_Float;
	bg2_entries[0].texture.viewDimension = WGPUTextureViewDimension_2D;  // gradient_tex: 256xN rows
	bg2_entries[1].binding = 1;
	bg2_entries[1].visibility = WGPUShaderStage_Fragment;
	bg2_entries[1].sampler.type = WGPUSamplerBindingType_Filtering;
	bg2_entries[2].binding = 2;
	bg2_entries[2].visibility = WGPUShaderStage_Fragment;
	bg2_entries[2].sampler.type = WGPUSamplerBindingType_Filtering;
	bg2_entries[3].binding = 3;
	bg2_entries[3].visibility = WGPUShaderStage_Fragment;
	bg2_entries[3].sampler.type = WGPUSamplerBindingType_Filtering;
	for (u32 i = 0; i < BITMAP_POOL_COUNT; i++)
	{
		WGPUBindGroupLayoutEntry* e = &bg2_entries[BITMAP_POOL_BINDING_BASE + i];
		e->binding = BITMAP_POOL_BINDING_BASE + i;
		e->visibility = WGPUShaderStage_Fragment;
		e->texture.sampleType = WGPUTextureSampleType_Float;
		e->texture.viewDimension = WGPUTextureViewDimension_2DArray;
	}

	WGPUBindGroupLayoutDescriptor bg2_desc = {0};
	bg2_desc.label = WGPU_LABEL("fragment_sampler_bgl");
	bg2_desc.entryCount = BITMAP_POOL_BINDING_BASE + BITMAP_POOL_COUNT;
	bg2_desc.entries = bg2_entries;
	ctx->fragment_sampler_bgl = wgpuDeviceCreateBindGroupLayout(ctx->device, &bg2_desc);

	// Render pipeline layout
#if HQM
	if (edge_scan_on()) hqm_init(ctx);
#endif
	WGPUBindGroupLayout render_bgls[] = {
		ctx->vertex_storage_bgl,
		ctx->vertex_uniform_bgl,
		ctx->fragment_sampler_bgl,
#if HQM
		hqm_bgl,
#endif
	};
	WGPUPipelineLayoutDescriptor pl_desc = {0};
	pl_desc.label = WGPU_LABEL("render_pipeline_layout");
	pl_desc.bindGroupLayoutCount = sizeof(render_bgls) / sizeof(render_bgls[0]) - (HQM && !edge_scan_on());
	pl_desc.bindGroupLayouts = render_bgls;
	ctx->render_pipeline_layout = wgpuDeviceCreatePipelineLayout(ctx->device, &pl_desc);

	// --- Create shader modules ---
	WGPUShaderModule vs_module = create_shader(ctx->device, vertex_wgsl, "vertex_shader");
	WGPUShaderModule fs_module = create_shader(ctx->device, fragment_wgsl, "fragment_shader");

	// --- Render pipeline ---
	WGPUVertexAttribute attrs[2] = {0};
	attrs[0].format = WGPUVertexFormat_Float32x2;  // position
	attrs[0].offset = 0;
	attrs[0].shaderLocation = 0;
	attrs[1].format = WGPUVertexFormat_Uint32x2;   // style
	attrs[1].offset = 2 * sizeof(u32);
	attrs[1].shaderLocation = 1;

	WGPUVertexBufferLayout vb_layout = {0};
	vb_layout.arrayStride = 4 * sizeof(u32);  // 16 bytes per vertex
	vb_layout.stepMode = WGPUVertexStepMode_Vertex;
	vb_layout.attributeCount = 2;
	vb_layout.attributes = attrs;

	WGPUBlendState blend = {0};
	blend.color.srcFactor = WGPUBlendFactor_SrcAlpha;
	blend.color.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
	blend.color.operation = WGPUBlendOperation_Add;
	// Alpha: standard Porter-Duff "source over" — src_alpha + dst_alpha * (1 - src_alpha)
	// Using SrcAlpha here would square the alpha: src_alpha² + dst_alpha * (1 - src_alpha)
	blend.alpha.srcFactor = WGPUBlendFactor_One;
	blend.alpha.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
	blend.alpha.operation = WGPUBlendOperation_Add;

	WGPUColorTargetState color_target = {0};
	color_target.format = ctx->surface_format;
	color_target.blend = &blend;
	color_target.writeMask = WGPUColorWriteMask_All;

	WGPUFragmentState frag_state = {0};
	frag_state.module = fs_module;
	frag_state.entryPoint.data = "fs_main";
	frag_state.entryPoint.length = 7;
	frag_state.targetCount = 1;
	frag_state.targets = &color_target;

	// --- Depth-stencil state (shared base for all pipelines) ---
	// All pipelines must have depth-stencil state since the render pass
	// always has a depth-stencil attachment (needed for clip masks).

	// Normal pipeline: stencil always passes, never written (no-op)
	WGPUDepthStencilState ds_normal = {0};
	ds_normal.format = WGPUTextureFormat_Depth24PlusStencil8;
	ds_normal.depthWriteEnabled = false;
	ds_normal.depthCompare = WGPUCompareFunction_Always;
	ds_normal.stencilFront.compare = WGPUCompareFunction_Always;
	ds_normal.stencilFront.passOp = WGPUStencilOperation_Keep;
	ds_normal.stencilFront.failOp = WGPUStencilOperation_Keep;
	ds_normal.stencilFront.depthFailOp = WGPUStencilOperation_Keep;
	ds_normal.stencilBack = ds_normal.stencilFront;
	ds_normal.stencilReadMask = 0xFF;
	ds_normal.stencilWriteMask = 0x00;

	WGPURenderPipelineDescriptor rp_desc = {0};
	rp_desc.label = WGPU_LABEL("render_pipeline");
	rp_desc.layout = ctx->render_pipeline_layout;
	rp_desc.vertex.module = vs_module;
	rp_desc.vertex.entryPoint.data = "vs_main";
	rp_desc.vertex.entryPoint.length = 7;
	rp_desc.vertex.bufferCount = 1;
	rp_desc.vertex.buffers = &vb_layout;
	rp_desc.fragment = &frag_state;
	rp_desc.primitive.topology = WGPUPrimitiveTopology_TriangleList;
	rp_desc.multisample.count = MSAA_SAMPLES;
	rp_desc.multisample.mask = ~0u;
	rp_desc.depthStencil = &ds_normal;

	ctx->render_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rp_desc);
	assert(ctx->render_pipeline != NULL);

	// --- Stencil write pipeline: raises the clip level, no color output ---
	// Used for clip mask shapes. The mask's geometry defines the clipping
	// region, and Equal(level-1)/IncrementClamp raises ONLY the texels the
	// enclosing mask already owns — a nested mask therefore clips to the
	// INTERSECTION for free (ruffle render/wgpu/src/pipelines.rs:387-395,
	// MaskState::DrawMaskStencil). failOp = Keep makes the write idempotent
	// under self-overlapping mask geometry: a second triangle of the SAME
	// mask finds level != level-1, fails the compare and is left alone, so a
	// masker whose subtree draws overlapping shapes cannot increment itself
	// into a hole. Same argument covers the matching decrement.
	WGPUDepthStencilState ds_write = ds_normal;
	ds_write.stencilFront.compare = WGPUCompareFunction_Equal;
	ds_write.stencilFront.passOp = WGPUStencilOperation_IncrementClamp;
	ds_write.stencilWriteMask = 0xFF;
	ds_write.stencilBack = ds_write.stencilFront;

	WGPUColorTargetState color_target_masked = color_target;
	color_target_masked.writeMask = WGPUColorWriteMask_None;
	WGPUFragmentState frag_state_masked = frag_state;
	frag_state_masked.targets = &color_target_masked;

	rp_desc.label = WGPU_LABEL("stencil_write_pipeline");
	rp_desc.depthStencil = &ds_write;
	rp_desc.fragment = &frag_state_masked;

	ctx->stencil_write_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rp_desc);
	assert(ctx->stencil_write_pipeline != NULL);

	// --- Stencil test pipeline: only draws where stencil == ref ---
	// Used for objects clipped by a mask.
	WGPUDepthStencilState ds_test = ds_normal;
	ds_test.stencilFront.compare = WGPUCompareFunction_Equal;
	ds_test.stencilBack = ds_test.stencilFront;

	rp_desc.label = WGPU_LABEL("stencil_test_pipeline");
	rp_desc.depthStencil = &ds_test;
	rp_desc.fragment = &frag_state;  // normal color output

	ctx->stencil_test_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rp_desc);
	assert(ctx->stencil_test_pipeline != NULL);
	{
		WGPUFragmentState fs_mark = frag_state;
		fs_mark.entryPoint.data = "fs_alpha_mark";
		fs_mark.entryPoint.length = 13;
		// The coverage adds up as the alpha does; the child's own colours are never shown.
		WGPUBlendState bs_mark = *color_target.blend;
		bs_mark.color.srcFactor = WGPUBlendFactor_One;
		bs_mark.color.dstFactor = WGPUBlendFactor_OneMinusSrc;
		WGPUColorTargetState ct_mark = color_target;
		ct_mark.blend = &bs_mark;
		fs_mark.targets = &ct_mark;
		rp_desc.fragment = &fs_mark;
		rp_desc.label = WGPU_LABEL("alpha_mark_stencil_pipeline");
		g_alpha_mark_pipeline[1] = wgpuDeviceCreateRenderPipeline(ctx->device, &rp_desc);
		rp_desc.depthStencil = &ds_normal;
		rp_desc.label = WGPU_LABEL("alpha_mark_pipeline");
		g_alpha_mark_pipeline[0] = wgpuDeviceCreateRenderPipeline(ctx->device, &rp_desc);
#if EXACT_BLEND
		// Every paint adds one to the stencil of a pixel, whatever its triangles do: its depth
		// (the viewport's) is above that of the paint before it.
		WGPUDepthStencilState ds_count = ds_normal;
		ds_count.depthWriteEnabled = true;
		ds_count.depthCompare = WGPUCompareFunction_Greater;
		ds_count.stencilFront.passOp = WGPUStencilOperation_IncrementClamp;
		ds_count.stencilBack = ds_count.stencilFront;
		ds_count.stencilWriteMask = 0xFF;
		ct_mark.writeMask = WGPUColorWriteMask_None;
		fs_mark.entryPoint.data = "fs_count";
		fs_mark.entryPoint.length = 8;
		rp_desc.label = WGPU_LABEL("paint_count_pipeline");
		rp_desc.depthStencil = &ds_count;
		rp_desc.multisample.count = 1;
		g_cnt.count = wgpuDeviceCreateRenderPipeline(ctx->device, &rp_desc);
		rp_desc.multisample.count = MSAA_SAMPLES;
#endif
		rp_desc.fragment = &frag_state;
	}

	// --- Stencil clear pipeline: lowers the clip level, no color output ---
	// ruffle MaskState::ClearMaskStencil (render/wgpu/src/pipelines.rs:406-414). Drawn as the
	// full-screen NDC quad above, so it needs no vertex buffer — but it keeps
	// the render pipeline LAYOUT, so the three bind groups the pass set at
	// open time stay bound (a pipeline with an incompatible layout would unset
	// them and every later draw would fail validation).
	{
		WGPUDepthStencilState ds_clear = ds_normal;
		ds_clear.stencilFront.compare = WGPUCompareFunction_Equal;
		ds_clear.stencilFront.passOp = WGPUStencilOperation_DecrementClamp;
		ds_clear.stencilWriteMask = 0xFF;
		ds_clear.stencilBack = ds_clear.stencilFront;

		WGPUShaderModule clear_sm = create_shader(ctx->device, stencil_clear_wgsl,
		                                          "stencil_clear_shader");
		WGPUFragmentState frag_state_clear = frag_state_masked;   // colour writes OFF
		frag_state_clear.module = clear_sm;

		rp_desc.label = WGPU_LABEL("stencil_clear_pipeline");
		rp_desc.depthStencil = &ds_clear;
		rp_desc.fragment = &frag_state_clear;
		rp_desc.vertex.module = clear_sm;
		rp_desc.vertex.bufferCount = 0;
		rp_desc.vertex.buffers = NULL;
		// rp_desc.multisample.count is still MSAA_SAMPLES — never a literal 4;
		// quality="low" goldens compile the whole renderer at 1 sample and a
		// mismatch here fails pipeline creation loudly.

		ctx->stencil_clear_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rp_desc);
		assert(ctx->stencil_clear_pipeline != NULL);
		wgpuShaderModuleRelease(clear_sm);

		// Put the shared descriptor back for the pipelines created below.
		rp_desc.vertex.module = vs_module;
		rp_desc.vertex.bufferCount = 1;
		rp_desc.vertex.buffers = &vb_layout;
	}

	// --- Blend mode pipelines ---
	// Legacy per-draw blend pipelines. The layer-composite path in
	// render_webgpu_composite_blend() supersedes these for stage/sprite display
	// objects; they remain the fallback for nested-layer and filter+blend cases.
	//
	// Every one of them uses BlendComponent::OVER for ALPHA (ruffle
	// render/wgpu/src/blend.rs: Add and Subtract are `alpha: OVER`). A saturating,
	// min/max-ing or subtracting alpha component destroys the destination alpha:
	// `subtract` used to compute dst.a - src.a, which over an opaque backdrop is
	// 0, so the object rendered as a fully transparent HOLE.
	rp_desc.depthStencil = &ds_normal;
	rp_desc.fragment = &frag_state;

	// Add (blend mode 8): SrcAlpha / One / Add colour, OVER alpha
	{
		WGPUBlendState blend_add = {0};
		blend_add.color.srcFactor = WGPUBlendFactor_SrcAlpha;
		blend_add.color.dstFactor = WGPUBlendFactor_One;
		blend_add.color.operation = WGPUBlendOperation_Add;
		blend_add.alpha.srcFactor = WGPUBlendFactor_One;
		blend_add.alpha.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
		blend_add.alpha.operation = WGPUBlendOperation_Add;

		WGPUColorTargetState ct_add = color_target;
		ct_add.blend = &blend_add;
		WGPUFragmentState fs_add = frag_state;
		fs_add.targets = &ct_add;

		rp_desc.label = WGPU_LABEL("blend_add_pipeline");
		rp_desc.fragment = &fs_add;
		ctx->blend_add_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rp_desc);
		assert(ctx->blend_add_pipeline != NULL);
	}

	// Lighten (blend mode 5): One / One / Max
	{
		WGPUBlendState blend_lighten = {0};
		blend_lighten.color.srcFactor = WGPUBlendFactor_One;
		blend_lighten.color.dstFactor = WGPUBlendFactor_One;
		blend_lighten.color.operation = WGPUBlendOperation_Max;
		blend_lighten.alpha.srcFactor = WGPUBlendFactor_One;
		blend_lighten.alpha.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
		blend_lighten.alpha.operation = WGPUBlendOperation_Add;

		WGPUColorTargetState ct_lighten = color_target;
		ct_lighten.blend = &blend_lighten;
		WGPUFragmentState fs_lighten = frag_state;
		fs_lighten.targets = &ct_lighten;

		rp_desc.label = WGPU_LABEL("blend_lighten_pipeline");
		rp_desc.fragment = &fs_lighten;
		ctx->blend_lighten_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rp_desc);
		assert(ctx->blend_lighten_pipeline != NULL);
	}

	// Darken (blend mode 6): One / One / Min
	{
		WGPUBlendState blend_darken = {0};
		blend_darken.color.srcFactor = WGPUBlendFactor_One;
		blend_darken.color.dstFactor = WGPUBlendFactor_One;
		blend_darken.color.operation = WGPUBlendOperation_Min;
		blend_darken.alpha.srcFactor = WGPUBlendFactor_One;
		blend_darken.alpha.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
		blend_darken.alpha.operation = WGPUBlendOperation_Add;

		WGPUColorTargetState ct_darken = color_target;
		ct_darken.blend = &blend_darken;
		WGPUFragmentState fs_darken = frag_state;
		fs_darken.targets = &ct_darken;

		rp_desc.label = WGPU_LABEL("blend_darken_pipeline");
		rp_desc.fragment = &fs_darken;
		ctx->blend_darken_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rp_desc);
		assert(ctx->blend_darken_pipeline != NULL);
	}

	// Subtract (blend mode 9): SrcAlpha / One / ReverseSubtract
	{
		WGPUBlendState blend_sub = {0};
		blend_sub.color.srcFactor = WGPUBlendFactor_SrcAlpha;
		blend_sub.color.dstFactor = WGPUBlendFactor_One;
		blend_sub.color.operation = WGPUBlendOperation_ReverseSubtract;
		blend_sub.alpha.srcFactor = WGPUBlendFactor_One;
		blend_sub.alpha.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
		blend_sub.alpha.operation = WGPUBlendOperation_Add;

		WGPUColorTargetState ct_sub = color_target;
		ct_sub.blend = &blend_sub;
		WGPUFragmentState fs_sub = frag_state;
		fs_sub.targets = &ct_sub;

		rp_desc.label = WGPU_LABEL("blend_subtract_pipeline");
		rp_desc.fragment = &fs_sub;
		ctx->blend_subtract_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rp_desc);
		assert(ctx->blend_subtract_pipeline != NULL);
	}

	// s25 layer groups. Alpha (11): dst *= src.a; Erase (12): dst *= 1 - src.a,
	// on colour AND alpha (ruffle render/wgpu/shaders/blend/{alpha,erase}.wgsl). Only ever
	// bound inside a LAYER group's offscreen pass (tag.c g_layer_group_depth).
	for (int ae = 0; ae < 2; ae++)
	{
		WGPUBlendFactor f = ae == 0 ? WGPUBlendFactor_SrcAlpha : WGPUBlendFactor_OneMinusSrcAlpha;
		WGPUBlendState bs = {0};
		bs.color.srcFactor = WGPUBlendFactor_Zero;
		bs.color.dstFactor = f;
		bs.color.operation = WGPUBlendOperation_Add;
		bs.alpha = bs.color;
		WGPUColorTargetState ct_ae = color_target;
		ct_ae.blend = &bs;
		WGPUFragmentState fs_ae = frag_state;
		fs_ae.targets = &ct_ae;
		fs_ae.entryPoint.data = "fs_alpha_layer";
		fs_ae.entryPoint.length = 14;
		rp_desc.label = WGPU_LABEL(ae == 0 ? "blend_alpha_pipeline" : "blend_erase_pipeline");
		rp_desc.fragment = &fs_ae;
		WGPURenderPipeline pl = wgpuDeviceCreateRenderPipeline(ctx->device, &rp_desc);
		assert(pl != NULL);
		if (ae == 0) ctx->blend_alpha_pipeline = pl; else ctx->blend_erase_pipeline = pl;
	}

	// Premultiplied alpha (for attached BitmapData): One / OneMinusSrcAlpha
	{
		WGPUBlendState blend_premul = {0};
		blend_premul.color.srcFactor = WGPUBlendFactor_One;
		blend_premul.color.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
		blend_premul.color.operation = WGPUBlendOperation_Add;
		blend_premul.alpha.srcFactor = WGPUBlendFactor_One;
		blend_premul.alpha.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
		blend_premul.alpha.operation = WGPUBlendOperation_Add;

		WGPUColorTargetState ct_premul = color_target;
		ct_premul.blend = &blend_premul;
		WGPUFragmentState fs_premul = frag_state;
		fs_premul.targets = &ct_premul;

		rp_desc.label = WGPU_LABEL("blend_premul_pipeline");
		rp_desc.fragment = &fs_premul;
		ctx->blend_premul_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rp_desc);
		assert(ctx->blend_premul_pipeline != NULL);

		// ...and the SAME blend state behind the Equal-compare stencil test.
		//
		// The plain premul pipeline carries ds_normal (stencil compare Always),
		// so EVERY bitmap draw silently dropped the enclosing clip: a Bitmap
		// display object, an attachBitmap, or a beginBitmapFill inside a mask
		// painted its whole quad. Ruffle has no such hole — its bitmap pipeline
		// is `pipelines.bitmap.pipeline_for(mask_state)`
		// (render/wgpu/src/pipelines.rs), i.e. the mask state picks the stencil
		// variant of the *same* blend for bitmaps exactly as it does for shapes.
		// This is that variant; bind_premul_pipeline() below chooses between
		// the two the way restore_draw_pipeline() already does for shapes.
		rp_desc.label = WGPU_LABEL("blend_premul_stencil_pipeline");
		rp_desc.depthStencil = &ds_test;
		ctx->blend_premul_stencil_pipeline =
			wgpuDeviceCreateRenderPipeline(ctx->device, &rp_desc);
		assert(ctx->blend_premul_stencil_pipeline != NULL);
#if FILL_PREMUL
		fs_premul.entryPoint = WGPU_LABEL("fs_fill_premul");
		for (int k = 0; k < 2; k++)
		{
			rp_desc.label = WGPU_LABEL("fill_premul_pipeline");
			rp_desc.depthStencil = k ? &ds_test : &ds_normal;
			g_fill_premul.pipeline[k] = wgpuDeviceCreateRenderPipeline(ctx->device, &rp_desc);
			assert(g_fill_premul.pipeline[k] != NULL);
		}
#endif
		rp_desc.depthStencil = &ds_normal;
	}
#if OVER_ON
	over_create_pipelines(ctx, rp_desc, &ds_normal, &ds_test);
#endif
#if SCN
	if (scn_on()) scn_create_pipeline(ctx, rp_desc, &ds_normal);
#endif

	wgpuShaderModuleRelease(vs_module);
	wgpuShaderModuleRelease(fs_module);

	// --- Compute pipeline (for gradient matrix inversion) ---
	size_t num_gradients = ctx->uninv_mat_data_size / (16 * sizeof(float));
	if (num_gradients > 0)
	{
		WGPUBindGroupLayoutEntry comp0_entry = {0};
		comp0_entry.binding = 0;
		comp0_entry.visibility = WGPUShaderStage_Compute;
		comp0_entry.buffer.type = WGPUBufferBindingType_ReadOnlyStorage;

		WGPUBindGroupLayoutDescriptor comp0_desc = {0};
		comp0_desc.label = WGPU_LABEL("compute_read_bgl");
		comp0_desc.entryCount = 1;
		comp0_desc.entries = &comp0_entry;
		ctx->compute_read_bgl = wgpuDeviceCreateBindGroupLayout(ctx->device, &comp0_desc);

		WGPUBindGroupLayoutEntry comp1_entry = {0};
		comp1_entry.binding = 0;
		comp1_entry.visibility = WGPUShaderStage_Compute;
		comp1_entry.buffer.type = WGPUBufferBindingType_Storage;

		WGPUBindGroupLayoutDescriptor comp1_desc = {0};
		comp1_desc.label = WGPU_LABEL("compute_write_bgl");
		comp1_desc.entryCount = 1;
		comp1_desc.entries = &comp1_entry;
		ctx->compute_write_bgl = wgpuDeviceCreateBindGroupLayout(ctx->device, &comp1_desc);

		WGPUBindGroupLayout comp_bgls[2] = {ctx->compute_read_bgl, ctx->compute_write_bgl};
		WGPUPipelineLayoutDescriptor comp_pl_desc = {0};
		comp_pl_desc.label = WGPU_LABEL("compute_pipeline_layout");
		comp_pl_desc.bindGroupLayoutCount = 2;
		comp_pl_desc.bindGroupLayouts = comp_bgls;
		ctx->compute_pipeline_layout = wgpuDeviceCreatePipelineLayout(ctx->device, &comp_pl_desc);

		WGPUShaderModule cs_module = create_shader(ctx->device, compute_wgsl, "compute_shader");

		WGPUComputePipelineDescriptor cp_desc = {0};
		cp_desc.label = WGPU_LABEL("compute_pipeline");
		cp_desc.layout = ctx->compute_pipeline_layout;
		cp_desc.compute.module = cs_module;
		cp_desc.compute.entryPoint.data = "cs_main";
		cp_desc.compute.entryPoint.length = 7;

		ctx->compute_pipeline = wgpuDeviceCreateComputePipeline(ctx->device, &cp_desc);
		assert(ctx->compute_pipeline != NULL);

		wgpuShaderModuleRelease(cs_module);
	}
}

// ---------------------------------------------------------------------------
// create_bind_groups
// ---------------------------------------------------------------------------
// Group 2 bind group: gradient texture + sampler, the two bitmap samplers, and
// one texture view per bitmap pool (the 1x1 dummy array for pools that do not
// exist yet). Called at init, when the static pools are built, and whenever a
// dynamic pool is created or grown; if a render pass is open the new group is
// bound immediately, so the draws recorded from here on see the new pool while
// earlier draws keep the old group (and through it the old texture) alive.
static void rebuild_fragment_sampler_bg(WebGPURenderContext* ctx)
{
	WGPUTextureView grad_view = ctx->gradient_tex_view ? ctx->gradient_tex_view : ctx->dummy_tex_2d_view;
	WGPUSampler grad_samp = ctx->gradient_sampler ? ctx->gradient_sampler : ctx->dummy_sampler;
	WGPUSampler bmp_samp = ctx->bitmap_sampler ? ctx->bitmap_sampler : ctx->dummy_sampler;
	WGPUSampler bmp_samp_lin = ctx->bitmap_sampler_linear ? ctx->bitmap_sampler_linear : bmp_samp;

	WGPUBindGroupEntry entries[BITMAP_POOL_BINDING_BASE + BITMAP_POOL_COUNT] = {0};
	entries[0].binding = 0;
	entries[0].textureView = grad_view;
	entries[1].binding = 1;
	entries[1].sampler = grad_samp;
	entries[2].binding = 2;
	entries[2].sampler = bmp_samp;
	entries[3].binding = 3;
	entries[3].sampler = bmp_samp_lin;
	for (u32 i = 0; i < BITMAP_POOL_COUNT; i++)
	{
		entries[BITMAP_POOL_BINDING_BASE + i].binding = BITMAP_POOL_BINDING_BASE + i;
		entries[BITMAP_POOL_BINDING_BASE + i].textureView =
			ctx->bitmap_pools[i].view ? ctx->bitmap_pools[i].view : ctx->dummy_tex_view;
	}

	WGPUBindGroupDescriptor desc = {0};
	desc.label = WGPU_LABEL("fragment_sampler_bg");
	desc.layout = ctx->fragment_sampler_bgl;
	desc.entryCount = BITMAP_POOL_BINDING_BASE + BITMAP_POOL_COUNT;
	desc.entries = entries;
	WGPUBindGroup bg = wgpuDeviceCreateBindGroup(ctx->device, &desc);
	if (ctx->fragment_sampler_bg) wgpuBindGroupRelease(ctx->fragment_sampler_bg);
	ctx->fragment_sampler_bg = bg;
	if (ctx->render_pass)
		wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 2, ctx->fragment_sampler_bg, 0, NULL);
}

// Group 0: the storage buffers. Made again when the vertex buffer grows.
static WGPUBindGroup storage_bind_group(WebGPURenderContext* ctx)
{
	WGPUBindGroupEntry bg0_entries[5 + HQS_BINDINGS] = {0};
	bg0_entries[0].binding = 0;
	bg0_entries[0].buffer = ctx->xform_buffer;
	bg0_entries[0].size = wgpuBufferGetSize(ctx->xform_buffer);
	bg0_entries[1].binding = 1;
	bg0_entries[1].buffer = ctx->color_buffer;
	bg0_entries[1].size = wgpuBufferGetSize(ctx->color_buffer);
	bg0_entries[2].binding = 2;
	bg0_entries[2].buffer = ctx->inv_mat_buffer;
	bg0_entries[2].size = wgpuBufferGetSize(ctx->inv_mat_buffer);
	bg0_entries[3].binding = 3;
	bg0_entries[3].buffer = ctx->bitmap_sizes_buffer;
	bg0_entries[3].size = wgpuBufferGetSize(ctx->bitmap_sizes_buffer);
	bg0_entries[4].binding = 4;
	bg0_entries[4].buffer = ctx->cxform_buffer;
	bg0_entries[4].size = wgpuBufferGetSize(ctx->cxform_buffer);
#if HQS_BINDINGS
	bg0_entries[5].binding = 5;
	bg0_entries[5].buffer = ctx->vertex_buffer;
	bg0_entries[5].size = wgpuBufferGetSize(ctx->vertex_buffer);
#endif

	WGPUBindGroupDescriptor bg0_desc = {0};
	bg0_desc.label = WGPU_LABEL("storage_bg");
	bg0_desc.layout = ctx->vertex_storage_bgl;
	bg0_desc.entryCount = 5 + (HQS_BINDINGS && edge_scan_on());
	bg0_desc.entries = bg0_entries;
	return wgpuDeviceCreateBindGroup(ctx->device, &bg0_desc);
}

static void create_bind_groups(WebGPURenderContext* ctx)
{
	ctx->vertex_storage_bg = storage_bind_group(ctx);

	// --- Group 1: vertex uniforms ---
	WGPUBindGroupEntry bg1_entries[2] = {0};
	bg1_entries[0].binding = 0;
	bg1_entries[0].buffer = ctx->stage_to_ndc_buf;
	bg1_entries[0].size = 64; // mat4
	bg1_entries[1].binding = 1;
	bg1_entries[1].buffer = ctx->transform_id_buf;
	bg1_entries[1].size = 16; // u32 padded

	WGPUBindGroupDescriptor bg1_desc = {0};
	bg1_desc.label = WGPU_LABEL("vertex_uniform_bg");
	bg1_desc.layout = ctx->vertex_uniform_bgl;
	bg1_desc.entryCount = 2;
	bg1_desc.entries = bg1_entries;
	ctx->vertex_uniform_bg = wgpuDeviceCreateBindGroup(ctx->device, &bg1_desc);

	// --- Group 2: fragment textures + samplers (rebuilt whenever a bitmap pool
	// is created or grown; empty pools bind the dummy array) ---
	rebuild_fragment_sampler_bg(ctx);

	// --- Compute bind groups ---
	size_t num_gradients = ctx->uninv_mat_data_size / (16 * sizeof(float));
	if (num_gradients > 0)
	{
		WGPUBindGroupEntry comp0_entry = {0};
		comp0_entry.binding = 0;
		comp0_entry.buffer = ctx->uninv_mat_buffer;
		comp0_entry.size = wgpuBufferGetSize(ctx->uninv_mat_buffer);

		WGPUBindGroupDescriptor comp0_desc = {0};
		comp0_desc.label = WGPU_LABEL("compute_read_bg");
		comp0_desc.layout = ctx->compute_read_bgl;
		comp0_desc.entryCount = 1;
		comp0_desc.entries = &comp0_entry;
		ctx->compute_read_bg = wgpuDeviceCreateBindGroup(ctx->device, &comp0_desc);

		WGPUBindGroupEntry comp1_entry = {0};
		comp1_entry.binding = 0;
		comp1_entry.buffer = ctx->inv_mat_buffer;
		comp1_entry.size = wgpuBufferGetSize(ctx->inv_mat_buffer);

		WGPUBindGroupDescriptor comp1_desc = {0};
		comp1_desc.label = WGPU_LABEL("compute_write_bg");
		comp1_desc.layout = ctx->compute_write_bgl;
		comp1_desc.entryCount = 1;
		comp1_desc.entries = &comp1_entry;
		ctx->compute_write_bg = wgpuDeviceCreateBindGroup(ctx->device, &comp1_desc);
	}
}

// ---------------------------------------------------------------------------
// run_compute_pass: invert the static gradient matrices (CPU).
//
// These were inverted in a GPU compute shader (mat4_inverse over the gradient
// matrix array). That works on real GPUs and lavapipe, but SwiftShader (the
// software WebGPU backend in WSL2 browsers) miscomputes it, leaving garbage in
// inv_mat_buffer → every static gradient's coordinate transform is wrong and
// the ramp smears across the whole stage (giant gray gradient over the menu).
// The matrices are simple 2D affines, the count is small (hundreds), and this
// runs once at init, so inverting them on the CPU — with the SAME
// invert_4x4_matrix the dynamic-gradient path already uses — is both correct on
// every adapter and negligibly cheap. The compute pipeline is left allocated
// but unused.
// ---------------------------------------------------------------------------
// The forward matrix (GRAD_WALK_VS) in the free places of an inverse one.
static void grad_forward(float* inv, float a, float b, float c, float d, float tx, float ty)
{
	inv[2] = a; inv[3] = b; inv[6] = c; inv[7] = d; inv[14] = tx; inv[15] = ty;
}

static void run_compute_pass(WebGPURenderContext* ctx)
{
	size_t num_gradients = ctx->uninv_mat_data_size / (16 * sizeof(float));
	if (num_gradients == 0) return;

	const float* src = (const float*)ctx->uninv_mat_data;
	float* inv = (float*)malloc(num_gradients * 16 * sizeof(float));
	if (!inv) return;
	for (size_t i = 0; i < num_gradients; i++)
	{
		if (!invert_4x4_matrix(src + i * 16, inv + i * 16))
		{
			// Singular — fall back to identity so the gradient is inert, not garbage.
			for (int j = 0; j < 16; j++) inv[i * 16 + j] = (j % 5 == 0) ? 1.0f : 0.0f;
		}
		// [0, 1] -> twips; an entry is 1/256 of it. (Bitmap matrices do not read these.)
		const float* m = src + i * 16;
		grad_forward(inv + i * 16, m[0] / 256.0f, m[1] / 256.0f, m[4] / 256.0f, m[5] / 256.0f,
		             (float) (m[12] + 0.5 * ((double) m[0] + m[4])), (float) (m[13] + 0.5 * ((double) m[1] + m[5])));
	}
	wgpuQueueWriteBuffer(ctx->queue, ctx->inv_mat_buffer, 0,
	                     inv, num_gradients * 16 * sizeof(float));
	free(inv);
}

// ---------------------------------------------------------------------------
// render_webgpu_poll: check for quit/mouse events
// ---------------------------------------------------------------------------
int render_webgpu_poll(SWFAppContext* app_context)
{
#ifdef OFFSCREEN_RENDER
	// Headless mode: no events to poll
	(void)app_context;
	return 0;
#elif defined(__EMSCRIPTEN__)
	// In WASM, mouse events are handled by callbacks registered in init.
	return 0;
#else
	SDL_Event event;
	while (SDL_PollEvent(&event))
	{
		if (event.type == SDL_EVENT_QUIT)
			return 1;
		if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)
			return 1;
		if (event.type == SDL_EVENT_MOUSE_MOTION)
		{
			app_context->mouse.stage_x = event.motion.x * 20.0f;
			app_context->mouse.stage_y = event.motion.y * 20.0f;
		}
		else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT)
		{
			app_context->mouse.button_down = 1;
			app_context->mouse.clicked = 1;
			app_context->mouse.stage_x = event.button.x * 20.0f;
			app_context->mouse.stage_y = event.button.y * 20.0f;
		}
		else if (event.type == SDL_EVENT_MOUSE_BUTTON_UP && event.button.button == SDL_BUTTON_LEFT)
		{
			app_context->mouse.button_down = 0;
			app_context->mouse.released = 1;
			app_context->mouse.stage_x = event.button.x * 20.0f;
			app_context->mouse.stage_y = event.button.y * 20.0f;
		}
	}
	return 0;
#endif
}

// ---------------------------------------------------------------------------
// render_webgpu_set_background
// ---------------------------------------------------------------------------
void render_webgpu_set_background(WebGPURenderContext* ctx, u8 r, u8 g, u8 b)
{
	ctx->red = r;
	ctx->green = g;
	ctx->blue = b;
}

#if MSAA_SAMPLES == 1
// s28 w2-lowq-sample-point: hand vs_main the render target's size in the stage
// matrix's z column (see the LOWQ_VS_POSITION comment).
static void lowq_put_target(float* t, int w, int h, int snap_translation)
{
	t[8] = (float) w;
	t[9] = (float) h;
	// s28 lowq-corner-rule: m[11] = 1 enables the gradient paint's translation
	// snap (see LOWQ_VS_POSITION); 0 inside blend / filter layers.
	t[11] = snap_translation ? 1.0f : 0.0f;
	// s30 w2-lowq-land: m[10] = the LOW vertex tie bias (LOWQ_VS_POSITION):
	// |m[10]| = 1/256 px on y; a NEGATIVE m[10] biases x too. Kill switches
	// SWF_LOWQ_TIE_EPS=0 (both axes off), SWF_LOWQ_TIE_EPS_X=0 (y only).
	static int eps_on = -1, eps_x = -1;
	if (eps_on < 0)
	{
		const char* e = getenv("SWF_LOWQ_TIE_EPS");
		eps_on = !(e != NULL && e[0] == '0');
		const char* ex = getenv("SWF_LOWQ_TIE_EPS_X");
		eps_x = !(ex != NULL && ex[0] == '0');
	}
	t[10] = !eps_on ? 0.0f : eps_x ? -(1.0f / 256.0f) : (1.0f / 256.0f);
}
#endif

#if MSAA_SAMPLES != 1
// Hands vs_main the render target's size for the HIGH vertex grid (the
// LOWQ_VS_POSITION comment, HIGH arm). SWF_HIGH_QGRID=0 turns it off, with
// tag.c's 1/4-px translation snap.
static void high_put_target(float* t, int w, int h)
{
	static int on = -1;
	if (on < 0)
	{
		const char* e = getenv("SWF_HIGH_QGRID");
		on = !(e != NULL && e[0] == '0');
	}
	t[8] = on ? (float) w : 0.0f;
	t[9] = on ? (float) h : 0.0f;
}
static void high_put_ground(const WebGPURenderContext* ctx, float* t)
{
	t[10] = (float) ((u32) ctx->red << 16 | (u32) ctx->green << 8 | (u32) ctx->blue);
}
#endif

static void turned_layers_new_frame(void);   // with render_webgpu_begin_turned_layer
static void lowq_upload_stage(WebGPURenderContext* ctx, const float* m)
{
#if MSAA_SAMPLES == 1
	float t[16];
	memcpy(t, m, sizeof(t));
	lowq_put_target(t, ctx->width, ctx->height, 1);
	wgpuQueueWriteBuffer(ctx->queue, ctx->stage_to_ndc_buf, 0, t, 16 * sizeof(float));
#else
	float t[16];
	memcpy(t, m, sizeof(t));
	high_put_target(t, ctx->width, ctx->height);
	high_put_ground(ctx, t);
	wgpuQueueWriteBuffer(ctx->queue, ctx->stage_to_ndc_buf, 0, t, 16 * sizeof(float));
#endif
}

// Overwrites the stage_to_ndc uniform buffer. Called from tag.c after
// render_webgpu_open_pass when _root has an AS-set transform to compose
// (e.g. _root._x = 200 shifting the whole scene).
void render_webgpu_upload_stage_transform(WebGPURenderContext* ctx, const float matrix[16])
{
	lowq_upload_stage(ctx, matrix);
	hairline_note_stage(matrix);
}

#if defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)
// ---------------------------------------------------------------------------
// GPU frames-in-flight backpressure (browser-WASM).
// ---------------------------------------------------------------------------
// The browser render loop paces via emscripten_sleep (a wall-clock timer), NOT
// requestAnimationFrame, so it has no present/GPU backpressure. Under sustained
// GPU load (e.g. N's 825-tile level + particle overdraw) the loop submits one
// command buffer per iteration FASTER than the GPU drains them; the queue backs
// up without bound and display latency climbs until the screen updates <1fps
// while the CPU loop still spins at ~80fps (frame-CPU stays ~7ms — the cost is
// off-CPU, in the never-drained backlog). The screenshot path already documents
// and works around this same "GPU backlog" by parking the loop (browser_capture_
// finish). Bound it generally: register an OnSubmittedWorkDone callback per
// submit, and park at the start of the next frame until the GPU has caught up to
// within MAX_FRAMES_IN_FLIGHT. This caps display latency to ~2 frames and
// throttles the loop to the GPU's real sustainable rate (smooth N fps instead of
// a frozen <1fps). When the GPU keeps up (the common case / light scenes) the
// callback fires immediately and the park is a no-op, so no throughput penalty.
// AllowSpontaneous so the callback fires during the park's emscripten_sleep
// event-loop turns (the browser never calls wgpuInstanceProcessEvents — matches
// browser_capture_finish + the adapter/device requests).
//
// The park gives up after FRAME_PARK_QUIET_MS with NO callback at all: not
// "this park is long", but "the GPU has reported nothing for that long". The
// guard used to be 1000 emscripten_sleep(1) turns: ~4.4 s, because the browser
// clamps nested timers to 4 ms (and ~17 min in a background tab, where they
// clamp to 1 s). When callbacks stopped coming, every other frame paid it, then
// zeroed the count. Now a park that goes quiet marks the channel stalled: no
// more parks, so a channel that never answers costs one quiet period, once. The
// next successful callback revives it. Registration continues while stalled
// and the count is never reset, so it stays the true number of unfinished
// frames and the first park after a revival drains whatever backlog built up.
// A lost device (g_device_lost, above) stops the park and the registrations for
// good. window.__swfGpu.stalls counts stalls.
//
// Why "quiet", not a per-park cap: a slow live GPU is not a dead one. A per-park
// cap that zeroes the count and stops registering hides the backlog from the
// count, so draining it looks like more silence. Measured on headless
// SwiftShader with a live device (a frame completes in ~70 ms, early frames in
// up to ~1.8 s while pipelines compile): 12-18 stalls in 30 s with a 250 ms or
// 1 s cap, frames up to the cap. Even with the quiet rule, 1 s still tripped at
// startup there, and the revived park then paid the backlog back as one long
// frame. So the threshold sits well above any live GPU's slowest completion:
// it only has to catch a channel that never answers, and device LOSS (the
// case that actually happens) is handled at once by g_device_lost.
#define MAX_FRAMES_IN_FLIGHT 2
#define FRAME_PARK_QUIET_MS 3000.0
static volatile int g_frames_in_flight = 0;
static volatile int g_wd_stalled = 0;
static volatile double g_last_work_done_ms = 0.0;
static void on_frame_work_done(WGPUQueueWorkDoneStatus status, WGPUStringView message,
                               void* u1, void* u2)
{
	(void)message; (void)u1; (void)u2;
	if (g_frames_in_flight > 0) g_frames_in_flight--;
	g_last_work_done_ms = emscripten_get_now();
	if (status == WGPUQueueWorkDoneStatus_Success)
		g_wd_stalled = 0;
}
#endif

// ---------------------------------------------------------------------------
// render_webgpu_open_pass
// ---------------------------------------------------------------------------
void render_webgpu_open_pass(WebGPURenderContext* ctx)
{
	if (!ctx->renderer_ok) return;
#if defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)
	// Wait for the GPU to drain to within MAX_FRAMES_IN_FLIGHT before building a
	// new frame (see the backpressure note above). A GPU that goes quiet for
	// FRAME_PARK_QUIET_MS stalls the channel instead of being waited on again.
	if (!g_device_lost && !g_wd_stalled)
	{
		double park_t0 = emscripten_get_now();
		while (g_frames_in_flight >= MAX_FRAMES_IN_FLIGHT && !g_device_lost) {
			double quiet_since = g_last_work_done_ms > park_t0 ? g_last_work_done_ms : park_t0;
			if (emscripten_get_now() - quiet_since >= FRAME_PARK_QUIET_MS) {
				g_wd_stalled = 1;
				static int stall_logged = 0;
				if (!stall_logged) {
					stall_logged = 1;
					fprintf(stderr, "WebGPU: no frame completed in %.0f ms; frames stop "
					        "waiting on the GPU until one does\n", FRAME_PARK_QUIET_MS);
				}
				EM_ASM({
					var g = globalThis.__swfGpu || (globalThis.__swfGpu = { lost: 0, stalls: 0 });
					g.stalls++;
				});
				break;
			}
			emscripten_sleep(1);
		}
	}
#endif
	// Static pools are normally built by finalizeBitmaps in tag_init; build
	// them here if a movie defined bitmaps but never finalized.
	if (!ctx->bitmap_static_built && ctx->current_bitmap > 0)
		build_static_bitmap_pools(ctx);
	ctx->dynamic_rect_count = 0;
	ctx->dynamic_vertex_used = 0;
#ifdef DYN_VTX_REGROW
	if (dyn_vtx_cap > DYN_VTX_START) dyn_vtx_resize(ctx, DYN_VTX_START);
#endif
	ctx->dynamic_gradient_used = 0;
	ctx->dynamic_bitmap_used = 0;
	for (u32 i = BITMAP_STATIC_POOLS; i < BITMAP_POOL_COUNT; i++)
		ctx->bitmap_pools[i].used = ctx->bitmap_pools[i].next = 0;
	bitmap_frame_begin();
	// Filter uniform slots only have to stay distinct WITHIN a frame (the frame's
	// commands have all run by the time the next frame's writes land), so the
	// ring restarts here rather than growing without bound.
	ctx->filter_uniform_cursor = 0;
	// main_color_texture is whatever this frame's MSAA resolve target is; the
	// complex blend modes snapshot it as their backdrop. NULL disables them.
	ctx->main_color_texture = NULL;
#ifdef OFFSCREEN_RENDER
	// Headless: use the persistent offscreen texture as resolve target
	ctx->surface_view = ctx->offscreen_view;
	ctx->main_color_texture = ctx->offscreen_texture;
#else
	ctx->browser_capture_active = 0;
#if defined(__EMSCRIPTEN__)
	if (ctx->browser_capture_state == 1 && ensure_browser_capture_resources(ctx))
	{
		// Capture frame: resolve into our own CopySrc texture instead of the
		// swapchain. We skip getCurrentTexture/present for this single frame
		// (the canvas simply doesn't update for one tick) so the readback is a
		// direct GPU copy that never touches the saturated present queue.
		ctx->surface_view = ctx->browser_capture_view;
		ctx->main_color_texture = ctx->browser_capture_texture;
		ctx->browser_capture_active = 1;
	}
	else
#endif
	{
		// Get the current surface texture
		WGPUSurfaceTexture surf_tex;
		wgpuSurfaceGetCurrentTexture(ctx->surface, &surf_tex);
		if (surf_tex.status != WGPUSurfaceGetCurrentTextureStatus_SuccessOptimal &&
		    surf_tex.status != WGPUSurfaceGetCurrentTextureStatus_SuccessSuboptimal)
		{
			fprintf(stderr, "Failed to get surface texture\n");
			return;
		}

		ctx->surface_view = wgpuTextureCreateView(surf_tex.texture, NULL);
		ctx->main_color_texture = surf_tex.texture;
	}
#endif

	// Create command encoder
	WGPUCommandEncoderDescriptor enc_desc = {0};
	enc_desc.label = WGPU_LABEL("frame_encoder");
	ctx->encoder = wgpuDeviceCreateCommandEncoder(ctx->device, &enc_desc);

	// Begin render pass with MSAA
	WGPURenderPassColorAttachment color_att = {0};
	color_att.depthSlice = WGPU_DEPTH_SLICE_UNDEFINED;
#if MSAA_SAMPLES == 1
	// No antialiasing: render straight into the destination, no resolve.
	color_att.view = ctx->surface_view;
	color_att.resolveTarget = NULL;
#else
	color_att.view = ctx->msaa_view;
	color_att.resolveTarget = ctx->surface_view;
#endif
	color_att.loadOp = WGPULoadOp_Clear;
	color_att.storeOp = WGPUStoreOp_Store; // Store so filters can suspend/resume pass
	color_att.clearValue = (WGPUColor){
		ctx->red / 255.0, ctx->green / 255.0, ctx->blue / 255.0, 1.0
	};

	WGPURenderPassDepthStencilAttachment ds_att = {0};
	ds_att.view = ctx->depth_stencil_view;
	ds_att.depthLoadOp = WGPULoadOp_Clear;
	ds_att.depthStoreOp = WGPUStoreOp_Discard;
	ds_att.depthClearValue = 1.0f;
	ds_att.stencilLoadOp = WGPULoadOp_Clear;
	ds_att.stencilStoreOp = WGPUStoreOp_Store; // Store for filter suspend/resume
	ds_att.stencilClearValue = 0;

	// The stencil starts at 0 everywhere, which IS nesting level 0. Drop any
	// clip state a previous pass left behind so the level and the texels agree.
	ctx->mask_ref = 0;
	ctx->mask_capture_depth = 0;
	ctx->mask_save_sp = 0;
#if HQM
	hqm_base = 0;
	hqm_now = NULL;
	hqm_collecting = 0;
#endif

	turned_layers_new_frame();
	WGPURenderPassDescriptor rp_desc = {0};
	rp_desc.label = WGPU_LABEL("render_pass");
	rp_desc.colorAttachmentCount = 1;
	rp_desc.colorAttachments = &color_att;
	rp_desc.depthStencilAttachment = &ds_att;

	ctx->render_pass = wgpuCommandEncoderBeginRenderPass(ctx->encoder, &rp_desc);
	g_over_kind = 1;
	g_exact_layers = 0;
#if MSAA_SAMPLES != 1
	hqs_clock++;
	hqs_new[0] = hqs_new[1]; hqs_new[1] = 0;
#endif
#if OVER_ON
	g_over.copies = 0;
#endif
#if SCN
	scn_frame(ctx);
#endif

	// Bind pipeline and static bind groups
	wgpuRenderPassEncoderSetPipeline(ctx->render_pass, draw_pipeline(ctx, 0));
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 0, ctx->vertex_storage_bg, 0, NULL);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 2, ctx->fragment_sampler_bg, 0, NULL);
	HQM_BIND_NONE(ctx);

	// Upload stage_to_ndc uniform
	lowq_upload_stage(ctx, ctx->stage_to_ndc);
	hairline_note_stage(ctx->stage_to_ndc);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 1, ctx->vertex_uniform_bg, 0, NULL);

	// Initialize extra_transform_id to 0, extra_transform to identity,
	// cxform_id to 0 (matching flashbang_open_pass behavior)
	u32 identity_id[4] = {0, 0, 0, 0};
	static const float identity_mat[16] = {
		1.0f, 0.0f, 0.0f, 0.0f,
		0.0f, 1.0f, 0.0f, 0.0f,
		0.0f, 0.0f, 1.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f
	};

	static const float identity_cxform[20] = {
		1.0f, 0.0f, 0.0f, 0.0f,
		0.0f, 1.0f, 0.0f, 0.0f,
		0.0f, 0.0f, 1.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 0.0f, 0.0f
	};

	wgpuQueueWriteBuffer(ctx->queue, ctx->extra_transform_id_buf, 0, identity_id, 16);
	wgpuQueueWriteBuffer(ctx->queue, ctx->extra_transform_buf, 0, identity_mat, 64);
	wgpuQueueWriteBuffer(ctx->queue, ctx->cxform_id_buf, 0, identity_id, 16);
	wgpuQueueWriteBuffer(ctx->queue, ctx->cxform_uniform_buf, 0, identity_cxform, 80);
}

// ---------------------------------------------------------------------------
// mask_stencil_vert_count — ruffle omits STROKE geometry when a shape is
// rasterised into a mask stencil (render/src/tessellator.rs:149-160 "strokes
// need to be omitted when using this shape as a mask", and
// render/wgpu/src/surface/commands.rs:281-288, which swaps in num_mask_indices
// for the DrawMaskStencil / ClearMaskStencil states).
//
// SWFRecomp emits every fill group of a character first and every stroke run
// after (SWFRecomp/src/swf.cpp; stroke vertices are the only ones whose style
// word sets bit 31, 0x80000000), so the LEADING run of non-stroke vertices in a
// character's static vertex range is exactly ruffle's num_mask_indices. A
// stroke-ONLY masker does mask away everything in Flash: mask_is_stroke
// drops it before this is asked.
//
// Only STATIC geometry is trimmed: dynamic (drawing-API) vertices live past
// shape_data_size and already have their own fill-only helper
// (tag.c render_drawing_mc_paths_fill_only).
// ---------------------------------------------------------------------------
static size_t mask_stencil_vert_count(const WebGPURenderContext* ctx,
                                      size_t offset, size_t num_verts)
{
	if (ctx->mask_capture_depth == 0) return num_verts;
	if (ctx->shape_data == NULL || num_verts == 0) return num_verts;
	if (offset + num_verts > ctx->shape_data_size / (4 * sizeof(u32)))
		return num_verts;                      // dynamic range — not ours to trim
	const u32* sd = (const u32*) ctx->shape_data;
	size_t n = 0;
	while (n < num_verts && !(sd[(offset + n) * 4 + 2] & 0x80000000u)) n++;
	return (n > 0 && n < num_verts) ? n : num_verts;
}

// ---------------------------------------------------------------------------
// hairline_restage: the device-scale stroke width pass described above
// hairline_init. Returns the vertex offset to draw: `offset` itself, or the
// base of a re-expanded copy in the dynamic region.
// ---------------------------------------------------------------------------
static inline void stage_dyn_verts(WebGPURenderContext* ctx, u32 vert_base,
	const void* verts, u32 vcount);

// Flash Player 32's stroke rule in device pixels (s28 n-stroke-snap; pinned
// with the Flash oracle, SWFRecomp-CC-history:SWFRecompDocs/plans/n-stroke-snap-report.md):
//   u = round(4 * device width)             (width in quarter pixels)
//   pixelHinting: SNAP, W = max(1, u / 4)
//   else:         SNAP when u <= 4 (W = 1) or u == 8 (W = 2) or u == 12 (W = 3)
//                 otherwise plain AA at width 2*floor(u/2)/4 (min 1 px)
// A SNAPPED stroke covers whole pixels: an edge at device e (quarter-pixel
// E = round(4e)) becomes the band [L, L + W), L = floor((E - 2W + 2) / 4).
// Only segments that are exactly horizontal / vertical in device space
// snap; curves and diagonals stay AA. Applies to the x (resp. y) of every
// centre flagged as ending a vertical (resp. horizontal) path segment, so a
// rect's joins snap with both of its edges.
static inline double stroke_snap_centre(double e, int W)
{
	const double E = floor(4.0 * e + 0.5);
	const double L = floor((E - 2.0 * W + 2.0) / 4.0);
	return L + 0.5 * W;
}

// s28 n-join-disc: Flash's ends and corners of a SNAPPED stroke (HIGH quality;
// pinned with the Flash oracle, SWFRecomp-CC-history:SWFRecompDocs/plans/n-join-disc-report.md).
// Flash draws each snapped axis-aligned segment as its band (perpendicular
// axis snapped) running between its QUANTISED, unsnapped endpoints, plus:
//  - an open end (cap): W = 1 nothing (butt); W >= 2 a disc of radius W/2 on
//    the snapped centreline at the quantised end, so it reaches past the
//    band end along the axis;
//  - a corner (join) between a vertical and a horizontal segment: the end
//    discs of BOTH segments, (Xs, y_q) and (x_q, Ys), clipped to the corner
//    square (the intersection of the two bands);
//  - the seam of a CLOSED contour: Flash does not join it, it caps both ends
//    there, so the two discs are NOT clipped (they paint up to half a pixel
//    outside the bands; W = 1: nothing).
// Implemented per vertex (stroke_snap_place): caps exactly; corners as the
// join fan's arc points pushed onto that union, inside the corner square. The
// seam is emitted by the builders as two real caps (s29 n-seam-caps,
// STROKE_SNAP_SEAM; stroke_seam_flags), so it takes the cap rule. W = 1..3.
// Kill switch SWF_STROKE_JOIN_RULE=0 restores the n-stroke-snap placement
// (every vertex of a corner snapped on both axes).

// Distance from P along unit u to the boundary of the disc (cx, cy, r); 0
// when the ray misses.
static inline double stroke_ray_disc(double px, double py, double ux, double uy,
                                     double cx, double cy, double r)
{
	const double qx = px - cx, qy = py - cy;
	const double b = ux * qx + uy * qy;
	const double c = qx * qx + qy * qy - r * r;
	const double disc = b * b - c;
	if (disc <= 0.0) return 0.0;
	const double t = -b + sqrt(disc);
	return (t > 0.0) ? t : 0.0;
}

// s29 n-seam-caps: the effective STROKE_SNAP_* flags of one vertex of a
// snapped run of width W. A seam-cap vertex (STROKE_SNAP_SEAM, emitted by the
// builders for a closed contour's seam) is its own segment's open end where
// the cap rule applies (HIGH, W = 1..3): only that segment's axis snaps and
// the cap sits at the quantised end (Flash, n-join-disc §1.3). Elsewhere it
// keeps the seam's corner flags, so it lands on the snapped corner as the old
// join did (two round caps on one centre cover exactly a round join there).
// Flash's rule (s29 Flash probe, report §1): the seam is two caps exactly
// when snapping moves the first segment's start and the last one's end apart
// ((x_q, Ys) vs (Xs, y_q) at an L seam); when they coincide it is a join. For
// round caps + round join the cap placement gives both cases by itself. A
// pixelHinting seam always joins in Flash (round corner around the snapped
// vertex, no spill: avm1_drawapi_stroke_snap right half, W = 2 / 3 at every
// offset), consistent with hinting snapping the ends along their axis too.
static inline unsigned stroke_seam_flags(unsigned sf, int W, int hinted)
{
	if (!(sf & STROKE_SNAP_SEAM)) return sf;
	int caps = stroke_join_rule && !hinted && W >= 1 && W <= 3 && W <= stroke_seam_caps;
#if MSAA_SAMPLES == 1
	caps = 0;
#endif
	if (!caps) return sf & (STROKE_SNAP_VERT | STROKE_SNAP_HORZ | STROKE_SNAP_CLOSE);
	return ((sf & STROKE_SNAP_OWN_V) ? STROKE_SNAP_VERT : 0u)
	     | ((sf & STROKE_SNAP_OWN_H) ? STROKE_SNAP_HORZ : 0u)
	     | STROKE_SNAP_END;
}

// Place one stroke vertex of a snapped run (W >= 1) in device px. In: the
// quantised device centre (*cdx, *cdy), the device offset re-expanded to the
// run's width (*odx, *ody), the device-axis snap flags fx / fy and the
// centre's STROKE_SNAP_END / STROKE_SNAP_CLOSE bits. Out: snapped centre and
// offset (vertex = centre + offset).
static inline void stroke_snap_place(double* cdx, double* cdy, double* odx, double* ody,
                                     int W, int fx, int fy, unsigned sf, int hinted)
{
	// pixelHinting, W >= 2: an open end snaps along its axis as well, so its
	// cap sits on the fully snapped end (Flash W = 4..6 caps and corners are
	// identical for every sub-pixel offset within a half pixel; W = 2 / 3
	// hinted seams join around the snapped vertex). W = 1 unmeasured.
#if MSAA_SAMPLES == 1
	const int hend = 0;    // LOW is a different raster (report §1.4 of n-join-disc)
	(void) hinted;
#else
	const int hend = hinted && stroke_hint_ends && W >= 2 && (sf & STROKE_SNAP_END) && (fx ^ fy);
#endif
	const double xq = *cdx, yq = *cdy;
	const double Xs = (fx || hend) ? stroke_snap_centre(xq, W) : xq;
	const double Ys = (fy || hend) ? stroke_snap_centre(yq, W) : yq;
	*cdx = Xs; *cdy = Ys;
	if (stroke_join_rule == 0) return;
#if MSAA_SAMPLES == 1
	// quality LOW is a different raster (every cap butt, every corner
	// square; report §1.4), owned by the LOW slots: keep the n-stroke-snap
	// placement there.
	return;
#endif
	const double h = 0.5 * W;
	const double ol = sqrt((*odx) * (*odx) + (*ody) * (*ody));
	if (W > 3) return;   // the rule is pinned for W = 1..3 only (pixelHinting W >= 4 unmeasured)
	if (fx && fy)
	{
		// Only round-join ARC points move. The segment sides and the arc's two
		// end points (axis-aligned offsets) stay at the snapped corner: they
		// are shared with the stroke quads, and pulling a quad end back to
		// x_q / y_q opens holes inside the corner square (the join fan only
		// sweeps the outer quadrant). Inner corner / miter vertices
		// (|offset| != h) keep the square too.
		if (!(ol > 1e-9) || fabs(ol / h - 1.0) > 0.02) return;
		const double ux = *odx / ol, uy = *ody / ol;
		const double ax = fabs(ux), ay = fabs(uy);
		if (ax < 1e-3 || ay < 1e-3) return;
		// Each arc point goes to the farthest of, along its ray from the
		// snapped corner: the horizontal band reaching x_q, the vertical band
		// reaching y_q (the quads stop at the snapped corner, so the fan
		// carries the bands' quantised ends), and the two end discs
		// (Xs, y_q) / (x_q, Ys) -- not at a W = 1 closed seam, which Flash
		// caps butt. Clipped to the corner square: Flash's closed seam spills
		// past it ALONG the axes (two caps), which this topology cannot place
		// without moving the shared quad ends; a diagonal spill would be wrong.
		const int closed = (sf & STROKE_SNAP_CLOSE) != 0;
		double t = 0.0;
		const double dh = (xq - Xs) * ((ux > 0.0) ? 1.0 : -1.0);
		const double dv = (yq - Ys) * ((uy > 0.0) ? 1.0 : -1.0);
		if (dh > 0.0) { const double tb = fmin(h / ay, dh / ax); if (tb > t) t = tb; }
		if (dv > 0.0) { const double tb = fmin(h / ax, dv / ay); if (tb > t) t = tb; }
		if (!(closed && W == 1))
		{
			const double t1 = stroke_ray_disc(Xs, Ys, ux, uy, Xs, yq, h);
			const double t2 = stroke_ray_disc(Xs, Ys, ux, uy, xq, Ys, h);
			if (t1 > t) t = t1;
			if (t2 > t) t = t2;
		}
		const double tsq = h / ((ax > ay) ? ax : ay);
		if (t > tsq) t = tsq;
		*odx = ux * t; *ody = uy * t;
		return;
	}
	// W = 1 open end: no cap (the band stops at the quantised end).
	if (W == 1 && (sf & STROKE_SNAP_END) && (fx ^ fy))
	{
		if (fy) *odx = 0.0;    // end of a horizontal segment
		else    *ody = 0.0;    // end of a vertical one
	}
	// W = 3 cap: Flash's shape is a regular octagon of circumradius 1.5 with
	// vertices on the axes and diagonals (n-join-disc §1.1: 37 vs 446 error
	// units for the disc). Push each cap arc point onto it.
	if (W == 3 && stroke_cap_octagon && (sf & STROKE_SNAP_END) && (fx ^ fy)
	    && ol > 1e-9 && fabs(ol / h - 1.0) <= 0.02)
	{
		const double s8 = 0.78539816339744830962;
		double a = atan2(*ody, *odx);
		a -= s8 * floor(a / s8);
		const double r = h * cos(0.39269908169872415481) / cos(a - 0.39269908169872415481);
		*odx *= r / ol; *ody *= r / ol;
	}
}

// s28 w2-flash-stroke-width: one stroke vertex offset d (local twips, from its
// centreline point) re-expanded to Flash's device-space stroke of half-width
// hw (device px) under M = [[m00 m01],[m10 m11]] (local twips -> device px).
// Every vertex the recompiler emits is centre + d with d.n = h_e for the
// normal(s) n of the edge(s) it offsets:
//  - |d| = h_e: ONE normal n = d/|d| (a segment side, or a round join/cap arc
//    point). It goes to the point whose DEVICE offset is hw along the DEVICE
//    normal N = M^-T n / |M^-T n|, i.e. d' = M^-1 (hw N). On a segment that is
//    the exact device-space offset line; on an arc, n sweeping n1..n2 maps
//    monotonically onto N1..N2, so the join/cap becomes a true device circle
//    of radius hw (Flash) instead of a local circle stretched by M (which
//    bulged acid-stroke-0's sheared round joins to 115x50 vs Flash's 111x49).
//  - |d| > h_e: a miter / inner-join vertex with TWO normals, recoverable from
//    d alone (n = cos(phi) d^ +- sin(phi) d^perp, cos(phi) = h_e/|d|); solve
//    d'.n_i = hw |M^-T n_i| for both (the intersection of the two device
//    offset lines).
static void hairline_flash_offset(double m00, double m01, double m10, double m11,
                                  double det, double h_e, double hw,
                                  double* io_dx, double* io_dy)
{
	const double dx = *io_dx, dy = *io_dy;
	const double len = sqrt(dx * dx + dy * dy);
	if (len < 1e-9) return;
	const double ux = dx / len, uy = dy / len;
	const double rr = len / h_e;
	// |M^-T n| for a unit local normal n (M^-T n = (m11 nx - m10 ny,
	// -m01 nx + m00 ny) / det).
	#define HL_NT_X(nx_, ny_) (m11 * (nx_) - m10 * (ny_))
	#define HL_NT_Y(nx_, ny_) (-m01 * (nx_) + m00 * (ny_))
	#define HL_NSCALE(nx_, ny_) (hw * sqrt(HL_NT_X(nx_, ny_) * HL_NT_X(nx_, ny_) \
	                                     + HL_NT_Y(nx_, ny_) * HL_NT_Y(nx_, ny_)) / fabs(det))
	double ox, oy;
	if (rr < 1.0 + 1e-3)
	{
		// N = M^-T n normalised (the 1/det keeps its sign), then M^-1 (hw N).
		double qx = HL_NT_X(ux, uy), qy = HL_NT_Y(ux, uy);
		const double ql = sqrt(qx * qx + qy * qy);
		if (ql < 1e-18) return;
		const double sg = (det > 0.0) ? 1.0 : -1.0;
		qx *= sg * hw / ql; qy *= sg * hw / ql;     // device offset, px
		ox = ( m11 * qx - m01 * qy) / det;
		oy = (-m10 * qx + m00 * qy) / det;
	}
	else
	{
		const double cphi = 1.0 / rr, sphi = sqrt(1.0 - cphi * cphi);
		const double n1x = cphi * ux - sphi * uy, n1y = cphi * uy + sphi * ux;
		const double n2x = cphi * ux + sphi * uy, n2y = cphi * uy - sphi * ux;
		const double t1 = HL_NSCALE(n1x, n1y), t2 = HL_NSCALE(n2x, n2y);
		const double dd = n1x * n2y - n1y * n2x;
		if (fabs(dd) < 1e-9) { const double f = HL_NSCALE(ux, uy); ox = ux * f; oy = uy * f; }
		else { ox = (t1 * n2y - t2 * n1y) / dd; oy = (n1x * t2 - n2x * t1) / dd; }
	}
	#undef HL_NSCALE
	#undef HL_NT_Y
	#undef HL_NT_X
	*io_dx = ox; *io_dy = oy;
}

// Drawing-API stroke snap cache (render_webgpu_stroke_snap), keyed on the
// soup generation + device affine: a static drawing restages (and, when
// translucent, re-unions) once instead of every frame. A probe looks at
// STROKE_SNAP_CACHE_WAYS slots. When all of them were used in this frame or the last
// one, the table doubles: 1,000 strokes in 1,024 slots of one way each threw a third
// of each other out in every frame. Entries no frame has used for
// STROKE_SNAP_CACHE_KEEP frames are freed (a moving stroke leaves one per position).
typedef struct {
	unsigned long long gen;
	double key[7];
	float* xy;        // NULL = empty
	unsigned n;
	int lq;           // s30 w2-lowq-land: restaged under the LOW stroke rule
	u32 frame;        // g_up_frame of the last use
	uint64_t h;
} StrokeSnapCacheEntry;
#define STROKE_SNAP_CACHE_SLOTS 1024u         // at first
#define STROKE_SNAP_CACHE_MAX 16384u
#define STROKE_SNAP_CACHE_WAYS 8u
#define STROKE_SNAP_CACHE_KEEP 120u
static StrokeSnapCacheEntry* stroke_snap_cache = NULL;
static u32 stroke_snap_cache_slots = 0;
static float* stroke_snap_scratch = NULL;
static int stroke_snap_cache_on = -1;

static void stroke_snap_cache_clear(void)
{
	if (stroke_snap_cache != NULL)
	{
		for (u32 i = 0; i < stroke_snap_cache_slots; i++) free(stroke_snap_cache[i].xy);
		memset(stroke_snap_cache, 0, stroke_snap_cache_slots * sizeof(StrokeSnapCacheEntry));
	}
}

// The slot for a new entry of hash h: an empty one, else the one unused for longest.
static StrokeSnapCacheEntry* stroke_snap_cache_slot(uint64_t h)
{
	StrokeSnapCacheEntry* old = NULL;
	for (u32 i = 0; i < STROKE_SNAP_CACHE_WAYS; i++)
	{
		StrokeSnapCacheEntry* e = &stroke_snap_cache[(h + i) & (stroke_snap_cache_slots - 1)];
		if (e->xy == NULL) return e;
		if (old == NULL || e->frame < old->frame) old = e;
	}
	return old;
}

static void stroke_snap_cache_grow(void)
{
	StrokeSnapCacheEntry* from = stroke_snap_cache;
	const u32 n = stroke_snap_cache_slots, want = n != 0 ? 2 * n : STROKE_SNAP_CACHE_SLOTS;
	StrokeSnapCacheEntry* to = (StrokeSnapCacheEntry*) calloc(want, sizeof(StrokeSnapCacheEntry));
	if (to == NULL) return;
	stroke_snap_cache = to;
	stroke_snap_cache_slots = want;
	for (u32 i = 0; i < n; i++)
	{
		if (from[i].xy == NULL) continue;
		StrokeSnapCacheEntry* e = stroke_snap_cache_slot(from[i].h);
		free(e->xy);
		*e = from[i];
	}
	free(from);
}

// Frees what was not used for a while: a sixteenth of the table per frame.
static void stroke_snap_cache_sweep(void)
{
	static u32 done = 0, at = 0;
	if (done == g_up_frame || stroke_snap_cache == NULL) return;
	done = g_up_frame;
	for (u32 i = 0; i < stroke_snap_cache_slots / 16; i++)
	{
		StrokeSnapCacheEntry* e = &stroke_snap_cache[at++ & (stroke_snap_cache_slots - 1)];
		if (e->xy == NULL || g_up_frame - e->frame <= STROKE_SNAP_CACHE_KEEP) continue;
		free(e->xy);
		e->xy = NULL;
	}
}

// s30 w2-lowq-land: style bit 17 marks a stroke vertex placed by the LOW
// stroke rule (lowq_stroke_place); the LOW vertex tie bias skips its x
// (LOWQ_VS_POSITION). That rule's pens were fitted on the GPU centre rule:
// the x bias moved from_shumway/acid/acid-stroke-0's 1-px "\" diagonals 1 px
// right of Flash (+101 channels) and left "/" unchanged. y keeps the bias.
// Kill switch SWF_LOWQ_TIE_X_STROKE=1 (bias stroke x too).
#if MSAA_SAMPLES == 1
static u32 lowq_stroke_tie_bit(void)
{
	static int on = -1;
	if (on < 0) {
		const char* e = getenv("SWF_LOWQ_TIE_X_STROKE");
		on = !(e != NULL && e[0] == '1');
	}
	return on ? 0x20000u : 0u;
}
#endif
// The next render_webgpu_draw_tris soup is a LOW-rule stroke restaged by
// render_webgpu_stroke_snap (consumed by that draw; cleared by the gradient /
// bitmap tris draws, which carry no such bit).
static int g_lowq_stroke_soup_next = 0;
// s31 w1-lowq-pixels: at HIGH, Flash rounds the corners of a straight stroke
// segment's OUTLINE to the quarter pixel (visual/cache_as_bitmap/drawing_api,
// FP32: a 1-px 2:1 diagonal covers 1.25 px per column). Not the points of a
// join / cap arc, and not a run with a flattened curve in it: Flash rounds the
// curve's control points, not our chord points (all-vertex rounding loses
// acid-shapes and seven stroke fixtures). SWF_STROKE_OUTLINE_Q=0 turns it off.
#if MSAA_SAMPLES > 1
static u8* stroke_oq = NULL;
static u32* stroke_oq_hash = NULL;
static size_t stroke_oq_cap = 0;
#endif
static inline void stroke_outline_round(double* x, double* y)
{
	*x = floor(4.0 * *x + 0.5) * 0.25;
	*y = floor(4.0 * *y + 0.5) * 0.25;
}

// Per soup vertex, 1 = round it; NULL = round none. xy (stride xs floats) and
// cen (stride 2) are the n vertex positions and their centres in local twips.
static const u8* stroke_outline_select(const float* xy, int xs, const float* cen, size_t n)
{
#if MSAA_SAMPLES > 1
	static int on = -1;
	if (on < 0)
	{
		const char* e = getenv("SWF_STROKE_OUTLINE_Q");
		on = !(e != NULL && e[0] == '0');
	}
	if (!on || n < 3) return NULL;
	// Whole-twip centres only: a flattened curve's inner points are not.
	for (size_t v = 0; v < 2 * n; v++)
		if (cen[v] != floorf(cen[v])) return NULL;
	size_t cap = 64;
	while (cap < 2 * n) cap *= 2;
	if (cap > stroke_oq_cap)
	{
		u8* q = (u8*) realloc(stroke_oq, cap);
		if (q != NULL) stroke_oq = q;
		u32* h = (u32*) realloc(stroke_oq_hash, cap * sizeof(u32));
		if (h != NULL) stroke_oq_hash = h;
		if (q == NULL || h == NULL) return NULL;
		stroke_oq_cap = cap;
	}
	memset(stroke_oq_hash, 0, cap * sizeof(u32));
	// Triangle with one centre = join / cap fan; the others are segment quads.
	#define SOQ_FAN(t) (cen[6*(t)] == cen[6*(t)+2] && cen[6*(t)] == cen[6*(t)+4] \
	                    && cen[6*(t)+1] == cen[6*(t)+3] && cen[6*(t)+1] == cen[6*(t)+5])
	#define SOQ_SLOT(v) ((((u32) (s32) cen[2*(v)] * 73856093u) ^ ((u32) (s32) cen[2*(v)+1] * 19349663u)) \
	                     * 2654435761u >> 7 & (u32) (cap - 1))
	#define SOQ_SAME(v, w) (cen[2*(w)] == cen[2*(v)] && cen[2*(w)+1] == cen[2*(v)+1] \
	                        && fabsf(xy[xs*(w)] - xy[xs*(v)]) < 0.05f \
	                        && fabsf(xy[xs*(w)+1] - xy[xs*(v)+1]) < 0.05f)
	memset(stroke_oq, 1, n);
	for (int pass = 0; pass < 2; pass++)
	{
		for (size_t t = 0; t < n / 3; t++)
		{
			if (SOQ_FAN(t) != pass) continue;
			for (size_t v = 3 * t; v < 3 * t + 3; v++)
			{
				u32 h = SOQ_SLOT(v);
				while (stroke_oq_hash[h] != 0 && !SOQ_SAME(v, stroke_oq_hash[h] - 1))
					h = (h + 1) & (u32) (cap - 1);
				if (pass == 0) { if (stroke_oq_hash[h] == 0) stroke_oq_hash[h] = (u32) v + 1; }
				else stroke_oq[v] = stroke_oq_hash[h] != 0;  // on a quad corner
			}
		}
	}
	#undef SOQ_FAN
	#undef SOQ_SLOT
	#undef SOQ_SAME
	return stroke_oq;
#else
	(void) xy; (void) xs; (void) cen; (void) n;
	return NULL;
#endif
}

// stroke_outline_select of a stroke that keeps its generation: the answer is about the
// stroke's own space, so a stroke that moves has the same one in every frame.
static const u8* stroke_outline_of(const StrokeSnapSrc* src)
{
	static struct { u64 gen; u32 n; int none; u8* q; } kept[2048];
	const u32 k = (u32) (src->gen % (sizeof(kept) / sizeof(kept[0])));
	if (src->gen != 0 && kept[k].gen == src->gen && kept[k].n == src->n) return kept[k].none ? NULL : kept[k].q;
	const u8* q = stroke_outline_select(src->xy, 2, src->cen, src->n);
	if (src->gen == 0) return q;
	if (q != NULL)
	{
		u8* to = (u8*) realloc(kept[k].q, src->n);
		if (to == NULL) { kept[k].gen = 0; return q; }
		memcpy(to, q, src->n);
		kept[k].q = to;
	}
	kept[k].gen = src->gen;
	kept[k].n = src->n;
	kept[k].none = q == NULL;
	return q;
}

static size_t hairline_restage(WebGPURenderContext* ctx, size_t offset,
                               size_t num_verts, u32 transform_id)
{
	if (hairline_run_n == 0 || num_verts == 0) return offset;
	if (transform_id >= hairline_xform_slots) return offset;
	// A perspective transform (an AVM2 object turned by rotationX / Y) is not the
	// affine these rules work on: the stroke stays as built.
	if (hairline_xform[(size_t) transform_id * 16 + 3] != 0.0f
	    || hairline_xform[(size_t) transform_id * 16 + 7] != 0.0f) return offset;
	const size_t end = offset + num_verts;

	// First run ending after `offset` (runs are emitted in vertex order).
	u32 lo = 0, hi = hairline_run_n;
	while (lo < hi)
	{
		u32 mid = lo + (hi - lo) / 2;
		if ((size_t) hairline_runs[mid][0] + hairline_runs[mid][1] <= offset) lo = mid + 1;
		else hi = mid;
	}
	if (lo >= hairline_run_n || hairline_runs[lo][0] >= end) return offset;

	// Local twips -> device px: diag(W/2, -H/2) * (stage_to_ndc * xform) plus
	// the viewport offset, from the column-major mat4s.
	const float* t = &hairline_xform[(size_t) transform_id * 16];
	const float* p = hairline_stage;
	const double a = (double) p[0] * t[0] + (double) p[4] * t[1];
	const double b = (double) p[1] * t[0] + (double) p[5] * t[1];
	const double c = (double) p[0] * t[4] + (double) p[4] * t[5];
	const double d = (double) p[1] * t[4] + (double) p[5] * t[5];
	const double hw = 20.0 * 0.5 * (double) ctx->width;
	const double hh = 20.0 * 0.5 * (double) ctx->height;
	const double sx = fabs(hw * (a + c));
	const double sy = fabs(hh * (b + d));
	const double scale = sqrt((sx * sx + sy * sy) / 2.0);  // device twips per local twip
	const double min_twips = (scale > 1e-6) ? 20.0 / scale : 20.0;

	// Device px affine (x_d = Ax*x + Bx*y + Cx, y_d = Ay*x + By*y + Cy).
	const double Wh = 0.5 * (double) ctx->width, Hh = 0.5 * (double) ctx->height;
	const double Ax = Wh * a, Bx = Wh * c;
	const double Cx = Wh * ((double) p[0] * t[12] + (double) p[4] * t[13] + (double) p[12] + 1.0);
	const double Ay = -Hh * b, By = -Hh * d;
	const double Cy = Hh * (1.0 - ((double) p[1] * t[12] + (double) p[5] * t[13] + (double) p[13]));
	const double det = Ax * By - Bx * Ay;
#if MSAA_SAMPLES == 1
	// s29 w2b-lowq-stroke: device shift of the slot's TSNAP (z-column x / y,
	// twips; lowq_tsnap_slot_xform), 0 when the slot carries none.
	const double tsnap_dx = lowq_hair_unsnap ? Wh * ((double) p[0] * t[8] + (double) p[4] * t[9]) : 0.0;
	const double tsnap_dy = lowq_hair_unsnap ? -Hh * ((double) p[1] * t[8] + (double) p[5] * t[9]) : 0.0;
#endif
	const double ax_x = fabs(Ax) + fabs(Bx), ax_y = fabs(Ay) + fabs(By);
	// 0 = no snapping (rotated / skewed / singular), 1 = axis-aligned, 2 = 90deg.
	int axis = 0;
	if (hairline_snap != NULL && fabs(det) > 1e-12)
	{
		if (fabs(Bx) <= 1e-6 * ax_x && fabs(Ay) <= 1e-6 * ax_y) axis = 1;
		else if (fabs(Ax) <= 1e-6 * ax_x && fabs(By) <= 1e-6 * ax_y) axis = 2;
	}
	// Stage-only scale (noScale strokes): device twips per stage twip.
	const double stage_scale = sqrt(((hw * p[0]) * (hw * p[0]) + (hh * p[5]) * (hh * p[5])) / 2.0);
	// s28 w2b-stroke-width-merge (w2-flash-stroke-width / w1-acid-flash P2):
	// v = M*(1,1) in device twips per local twip; `scale` above is |v|/sqrt2.
	// A matrix that is not a similarity (non-uniform scale or skew) gets its
	// stroke offsets rebuilt in device space (hairline_flash_offset) instead
	// of stretched by M.
	const double v_x = 20.0 * (Ax + Bx), v_y = 20.0 * (Ay + By);
	const double m_mag = fabs(Ax) + fabs(Bx) + fabs(Ay) + fabs(By);
	const int similar = (fabs(Ax - By) + fabs(Bx + Ay) <= 1e-6 * m_mag)
	                 || (fabs(Ax + By) + fabs(Bx - Ay) <= 1e-6 * m_mag);
	const int flash_dev = hairline_flash_width && !similar && fabs(det) > 1e-12;

	// With the snap tables every stroke run may move (snap or width
	// quantisation); without them only the historical min-1px re-expansion.
	int changed = (hairline_snap != NULL);
	for (u32 r = lo; !changed && r < hairline_run_n && hairline_runs[r][0] < end; r++)
	{
		double w = (double) hairline_runs[r][3];
		if (w < min_twips) w = min_twips;
		if (fabs(w / (double) hairline_runs[r][4] - 1.0) > 1e-4) changed = 1;
	}
	if (!changed) return offset;

	if (!dyn_vtx_room(ctx, num_verts)) return offset;
	u32 vert_base = ctx->dynamic_vertex_base + ctx->dynamic_vertex_used;
	u32* verts = (u32*) malloc(num_verts * 4 * sizeof(u32));
	if (verts == NULL) return offset;
	ctx->dynamic_vertex_used += (u32) num_verts;
	memcpy(verts, ctx->shape_data + offset * 4 * sizeof(u32), num_verts * 4 * sizeof(u32));

	for (u32 r = lo; r < hairline_run_n && hairline_runs[r][0] < end; r++)
	{
		const double emitted = (double) hairline_runs[r][4];
		const size_t rs = hairline_runs[r][0], rn = hairline_runs[r][1];
		const u32 rf = hairline_run_flags ? hairline_run_flags[r] : 0;

		if (hairline_snap == NULL)
		{
			double w = (double) hairline_runs[r][3];
			if (w < min_twips) w = min_twips;
			const float k = (float) (w / emitted);
			for (size_t v = 0; v < rn; v++)
			{
				const size_t gv = rs + v;
				if (gv < offset || gv >= end) continue;
				const u32* cen = hairline_centres[hairline_runs[r][2] + v];
				u32* dst = &verts[(gv - offset) * 4];
				union { float f; u32 u; } vx, vy, cx, cy;
				vx.u = dst[0]; vy.u = dst[1]; cx.u = cen[0]; cy.u = cen[1];
				vx.f = cx.f + k * (vx.f - cx.f);
				vy.f = cy.f + k * (vy.f - cy.f);
				dst[0] = vx.u; dst[1] = vy.u;
			}
			continue;
		}

		// Device width in px. noHScale + noVScale ("none"): the stage scale
		// only; a single no*Scale flag keeps the normal scale (Flash scales a
		// uniformly scaled noHScale / noVScale stroke; measured).
		const int no_scale = (rf & 6u) == 6u;
		double s_dev = no_scale ? stage_scale : scale;
		// s28 w2b: a SINGLE no*Scale flag scales with the other device axis
		// of v: NoVScale (bit 2) |v.x|, NoHScale (bit 1) |v.y| (equal to the
		// normal |v|/sqrt2 under a uniform scale, as n-stroke-snap measured).
		if (hairline_flash_width && !no_scale)
		{
			if (rf & 4u) s_dev = stroke_noscale_axis(v_x);
			else if (rf & 2u) s_dev = stroke_noscale_axis(v_y);
		}
		const double dev_per_twip = s_dev / 20.0;
		const double w_px = (double) hairline_runs[r][3] * dev_per_twip;
		const int u = (int) floor(4.0 * w_px + 0.5);
		int W = 0;  // snapped integer width, 0 = AA
		if (rf & 1u) W = (u / 4 < 1) ? 1 : u / 4;
		else if (u <= 4) W = 1;
		else if (u == 8) W = 2;
		else if (u == 12) W = 3;
		double target_px = W ? (double) W : 2.0 * floor(u / 2.0) / 4.0;
		if (target_px < 1.0) target_px = 1.0;
#if MSAA_SAMPLES == 1
		// s29 w2b-lowq-stroke: the LOW width quantisation (lowq_stroke_width).
		int lq_n = 0;
		const LowqCen lq_cs = { hairline_runs[r][2], NULL };
		const int lq_on = lowq_stroke_rule && fabs(det) > 1e-12
		                  && lowq_run_dirs(&lq_cs, rn, Ax, Bx, Ay, By);
		const size_t lq_mask = lowq_dir_cap - 1;
		if (lq_on) lq_n = lowq_stroke_width(w_px, &W, &target_px);
		lowq_subpx_hair = (w_px < 1.0 - 1e-6);
#endif
		// Uniform re-expansion factor (emitted local width -> target device).
		const double k_uni = target_px / (emitted * (scale / 20.0));
		const int snap_ok = (W != 0 && axis != 0);
		if (fabs(det) <= 1e-12)
		{
			// Singular matrix: nothing visible to place; keep the emitted geometry.
			continue;
		}
		// Per device axis: px per local twip along that axis.
		const double sdx = sqrt(Ax * Ax + Bx * Bx), sdy = sqrt(Ay * Ay + By * By);
		const double kx = (sdx > 1e-12) ? target_px / (emitted * sdx) : k_uni;
		const double ky = (sdy > 1e-12) ? target_px / (emitted * sdy) : k_uni;

		const u8* oq = (rs >= offset && rs + rn <= end)
			? stroke_outline_select((const float*) ctx->shape_data + rs * 4, 4,
			                        (const float*) hairline_centres + (size_t) hairline_runs[r][2] * 2, rn) : NULL;
		for (size_t v = 0; v < rn; v++)
		{
			const size_t gv = rs + v;
			if (gv < offset || gv >= end) continue;
			const size_t ci = hairline_runs[r][2] + v;
			const u32* cen = hairline_centres[ci];
			u32* dst = &verts[(gv - offset) * 4];
			union { float f; u32 u; } vx, vy, cx, cy;
			vx.u = dst[0]; vy.u = dst[1]; cx.u = cen[0]; cy.u = cen[1];
			const int hinted = (rf & 1u) != 0;
			const unsigned sf = stroke_seam_flags(hairline_snap[ci], W, hinted);
			const int fx = (axis == 1) ? (sf & 1) : (sf >> 1) & 1;  // device-x snappable
			const int fy = (axis == 1) ? (sf >> 1) & 1 : (sf & 1);  // device-y snappable
			// Device centre and offset. Flash strokes in DEVICE space: one
			// scalar width whatever the matrix, so on an axis-aligned matrix
			// the offset is re-expanded per device axis (a 2x1-scaled stroke
			// is as wide horizontally as vertically); otherwise uniformly.
			double cdx = Ax * cx.f + Bx * cy.f + Cx;
			double cdy = Ay * cx.f + By * cy.f + Cy;
#if MSAA_SAMPLES == 1
			// s29 w2b-lowq-stroke: a 1-px noScale hairline under a non-axis
			// matrix strokes at the unsnapped translation.
			if (no_scale && W == 1 && axis == 0) { cdx -= tsnap_dx; cdy -= tsnap_dy; }
#endif
			const double ox = vx.f - cx.f, oy = vy.f - cy.f;
			double odx = Ax * ox + Bx * oy;
			double ody = Ay * ox + By * oy;
			if (flash_dev)
			{
				// Device-space offset line / device-circle joins and caps of
				// half-width target_px/2 (the snap below moves only the centre).
				double lx = ox, ly = oy;
				hairline_flash_offset(Ax, Bx, Ay, By, det, 0.5 * emitted, 0.5 * target_px, &lx, &ly);
				odx = Ax * lx + Bx * ly;
				ody = Ay * lx + By * ly;
			}
			else if (axis != 0) { odx *= kx; ody *= ky; }
			else { odx *= k_uni; ody *= k_uni; }
			// Flash rasterises on a quarter-pixel grid: centres land on it
			// (with the half width a multiple of 1/4, so do the edges).
#if MSAA_SAMPLES == 1
			// LOW: a path point is a whole px (lowq_scan, rule 2).
			if (lq_on) { cdx = lqs_rhe(cdx); cdy = lqs_rhe(cdy); }
			else
#endif
			{
				cdx = floor(4.0 * cdx + 0.5) * 0.25;
				cdy = floor(4.0 * cdy + 0.5) * 0.25;
			}
#if MSAA_SAMPLES == 1
			if (lq_on)
			{
				const LowqDirSlot* ce = lowq_dir_find(cen[0], cen[1], lq_mask, 0);
				lowq_stroke_place(&cdx, &cdy, &odx, &ody, lq_n, W, axis != 0, fx, fy, sf,
				                  lowq_vdir[2 * v], lowq_vdir[2 * v + 1], ce);
				dst[2] |= lowq_stroke_tie_bit();
			}
			else
#endif
			if (snap_ok) stroke_snap_place(&cdx, &cdy, &odx, &ody, W, fx, fy, sf, hinted);
			double ndx = cdx + odx, ndy = cdy + ody;
			if (oq != NULL && oq[v]) stroke_outline_round(&ndx, &ndy);
			ndx -= Cx; ndy -= Cy;
			// Back to local.
			vx.f = (float) (( By * ndx - Bx * ndy) / det);
			vy.f = (float) ((-Ay * ndx + Ax * ndy) / det);
			dst[0] = vx.u; dst[1] = vy.u;
		}
	}

	stage_dyn_verts(ctx, vert_base, verts, (u32) num_verts);
	free(verts);
	return vert_base;
}

// Local twips -> device px affine for `transform_id` (the matrices the vertex
// shader composes; same expressions as hairline_restage) plus the stage-only
// scale. Returns 0 for an unknown slot.
static int stroke_device_affine(const WebGPURenderContext* ctx, u32 transform_id,
                                double k[7], double* out_scale)
{
	if (hairline_xform == NULL || transform_id >= hairline_xform_slots) return 0;
	const float* t = &hairline_xform[(size_t) transform_id * 16];
	if (t[3] != 0.0f || t[7] != 0.0f) return 0;   // perspective: no affine
	const float* p = hairline_stage;
	const double a = (double) p[0] * t[0] + (double) p[4] * t[1];
	const double b = (double) p[1] * t[0] + (double) p[5] * t[1];
	const double c = (double) p[0] * t[4] + (double) p[4] * t[5];
	const double d = (double) p[1] * t[4] + (double) p[5] * t[5];
	const double hw = 20.0 * 0.5 * (double) ctx->width;
	const double hh = 20.0 * 0.5 * (double) ctx->height;
	const double sx = fabs(hw * (a + c));
	const double sy = fabs(hh * (b + d));
	const double Wh = 0.5 * (double) ctx->width, Hh = 0.5 * (double) ctx->height;
	k[0] = Wh * a;
	k[1] = Wh * c;
	k[2] = Wh * ((double) p[0] * t[12] + (double) p[4] * t[13] + (double) p[12] + 1.0);
	k[3] = -Hh * b;
	k[4] = -Hh * d;
	k[5] = Hh * (1.0 - ((double) p[1] * t[12] + (double) p[5] * t[13] + (double) p[13]));
	k[6] = sqrt(((hw * p[0]) * (hw * p[0]) + (hh * p[5]) * (hh * p[5])) / 2.0);
	if (out_scale != NULL) *out_scale = sqrt((sx * sx + sy * sy) / 2.0);
	return 1;
}

// ---------------------------------------------------------------------------
// render_webgpu_stroke_snap — Flash's device-space stroke rule for a
// drawing-API stroke (AVM1 action.c / AVM2 avm2_display.c), the runtime twin
// of hairline_restage (see stroke_snap.h for the contract). Returns the
// restaged soup (local twips; *out_n vertices), owned by the renderer and
// valid until the next call, or NULL to draw src->xy unchanged (snap off,
// unknown transform, singular matrix, degenerate soup).
//
// Cached per (soup generation, device affine, stage scale): a static drawing
// restages once (SWF_STROKE_SNAP_CACHE=0 disables the cache). Kill switch
// SWF_STROKE_SNAP=0 (shared with the timeline pass).
// ---------------------------------------------------------------------------

const float* render_webgpu_stroke_snap(WebGPURenderContext* ctx, const StrokeSnapSrc* src,
                                       u32 transform_id, u32* out_n)
{
	if (!stroke_snap_dyn_on || src == NULL || src->n == 0 || src->xy == NULL
	    || src->cen == NULL || src->sf == NULL || !(src->emitted_twips > 1e-6))
		return NULL;

	double key[7], scale = 0.0;
	if (!stroke_device_affine(ctx, transform_id, key, &scale)) return NULL;
	const double Ax = key[0], Bx = key[1], Cx = key[2];
	const double Ay = key[3], By = key[4], Cy = key[5], stage_scale = key[6];
	const double det = Ax * By - Bx * Ay;
	if (!(fabs(det) > 1e-12) || !(scale > 1e-9)) return NULL;

	StrokeSnapCacheEntry* ce = NULL;
	if (src->gen != 0 && stroke_snap_cache_on != 0)
	{
		if (stroke_snap_cache_on < 0)
		{
			const char* e = getenv("SWF_STROKE_SNAP_CACHE");
			stroke_snap_cache_on = !(e != NULL && e[0] == '0');
		}
		if (stroke_snap_cache_on && stroke_snap_cache == NULL) stroke_snap_cache_grow();
		if (stroke_snap_cache_on && stroke_snap_cache != NULL)
		{
			uint64_t h = src->gen * 0x9E3779B97F4A7C15ull;
			for (int i = 0; i < 7; i++)
			{
				uint64_t w;
				memcpy(&w, &key[i], sizeof(w));
				h = (h ^ w) * 0xD6E8FEB86659FD93ull;
				h ^= h >> 32;
			}
			stroke_snap_cache_sweep();
			for (u32 i = 0; i < STROKE_SNAP_CACHE_WAYS; i++)
			{
				ce = &stroke_snap_cache[(h + i) & (stroke_snap_cache_slots - 1)];
				if (ce->xy != NULL && ce->h == h && ce->gen == src->gen && memcmp(ce->key, key, sizeof(key)) == 0)
				{
					ce->frame = g_up_frame;
					*out_n = ce->n;
					g_lowq_stroke_soup_next = ce->lq;
					return ce->xy;
				}
			}
			ce = stroke_snap_cache_slot(h);
			if (ce->xy != NULL && ce->frame + 1 >= g_up_frame && stroke_snap_cache_slots < STROKE_SNAP_CACHE_MAX)
			{
				stroke_snap_cache_grow();
				ce = stroke_snap_cache_slot(h);
			}
			free(ce->xy);
			ce->xy = NULL;
			ce->h = h;
			ce->frame = g_up_frame;
		}
	}

	// Width rule (stroke_snap.h). Device px per local px from v = M*(1,1)
	// (Flash 32, s28 w2-flash-stroke-width on acid-stroke-0): normal
	// |v|/sqrt2, "horizontal" (noVScale) |v.x|, "vertical" (noHScale) |v.y|,
	// "none" the stage scale alone.
	double dev_scale = scale;   // device twips per local twip
	switch (src->flags & 6u)
	{
	case 6u: dev_scale = stage_scale; break;
	case STROKE_FLAG_NO_VSCALE: dev_scale = stroke_noscale_axis(20.0 * (Ax + Bx)); break;
	case STROKE_FLAG_NO_HSCALE: dev_scale = stroke_noscale_axis(20.0 * (Ay + By)); break;
	default: break;
	}
	const double w_px = src->decl_twips * dev_scale / 20.0;
	const int u = (int) floor(4.0 * w_px + 0.5);
	int W = 0;
	if (src->flags & STROKE_FLAG_PIXEL_HINTING) W = (u / 4 < 1) ? 1 : u / 4;
	else if (u <= 4) W = 1;
	else if (u == 8) W = 2;
	else if (u == 12) W = 3;
	double target_px = W ? (double) W : 2.0 * floor(u / 2.0) / 4.0;
	if (target_px < 1.0) target_px = 1.0;
#if MSAA_SAMPLES == 1
	// s29 w2b-lowq-stroke: the LOW stroke rule (see lowq_stroke_rule); the
	// drawing API shares it with the timeline (probe row 2 cols 8-15).
	int lq_n = 0;
	const LowqCen lq_cs = { 0, src->cen };
	const int lq_on = lowq_stroke_rule && lowq_run_dirs(&lq_cs, src->n, Ax, Bx, Ay, By);
	const size_t lq_mask = lowq_dir_cap - 1;
	if (lq_on) lq_n = lowq_stroke_width(w_px, &W, &target_px);
	lowq_subpx_hair = (w_px < 1.0 - 1e-6);
#endif
	const double emitted = src->emitted_twips;
	const double ax_x = fabs(Ax) + fabs(Bx), ax_y = fabs(Ay) + fabs(By);
	int axis = 0;
	if (fabs(Bx) <= 1e-6 * ax_x && fabs(Ay) <= 1e-6 * ax_y) axis = 1;
	else if (fabs(Ax) <= 1e-6 * ax_x && fabs(By) <= 1e-6 * ax_y) axis = 2;
	const double k_uni = target_px / (emitted * (scale / 20.0));
	const double sdx = sqrt(Ax * Ax + Bx * Bx), sdy = sqrt(Ay * Ay + By * By);
	const double kx = (sdx > 1e-12) ? target_px / (emitted * sdx) : k_uni;
	const double ky = (sdy > 1e-12) ? target_px / (emitted * sdy) : k_uni;
	const int snap_ok = (W != 0 && axis != 0);
	// Not a similarity (non-uniform scale or shear): rebuild each offset in
	// device space with the timeline pass's hairline_flash_offset (device
	// offset lines, device-circle joins/caps, miters), as Flash does.
	const double m_mag = fabs(Ax) + fabs(Bx) + fabs(Ay) + fabs(By);
	const int similar = (fabs(Ax - By) + fabs(Bx + Ay) <= 1e-6 * m_mag)
	                 || (fabs(Ax + By) + fabs(Bx - Ay) <= 1e-6 * m_mag);
	const int flash_dev = hairline_flash_width && !similar;

	static int centre_q_all = -1;   // s29 w2-pixel-gaps-land kill switch
	if (centre_q_all < 0)
	{
		const char* e = getenv("SWF_STROKE_CENTRE_QSNAP_ALL");
		centre_q_all = (e != NULL && e[0] == '1');
	}
	float* out = (float*) malloc((size_t) src->n * 2 * sizeof(float));
	if (out == NULL) return NULL;
	const u8* oq = stroke_outline_of(src);
	for (unsigned v = 0; v < src->n; v++)
	{
		const double vx = src->xy[v * 2], vy = src->xy[v * 2 + 1];
		const double cx = src->cen[v * 2], cy = src->cen[v * 2 + 1];
		const int hinted = (src->flags & STROKE_FLAG_PIXEL_HINTING) != 0;
		const unsigned sf = stroke_seam_flags(src->sf[v], W, hinted);
		const int fx = (axis == 1) ? (sf & 1) : (sf >> 1) & 1;
		const int fy = (axis == 1) ? (sf >> 1) & 1 : (sf & 1);
		double cdx = Ax * cx + Bx * cy + Cx;
		double cdy = Ay * cx + By * cy + Cy;
		const double ox = vx - cx, oy = vy - cy;
		double odx = Ax * ox + Bx * oy;
		double ody = Ay * ox + By * oy;
		if (flash_dev)
		{
			double lx = ox, ly = oy;
			hairline_flash_offset(Ax, Bx, Ay, By, det, 0.5 * emitted, 0.5 * target_px, &lx, &ly);
			odx = Ax * lx + Bx * ly;
			ody = Ay * lx + By * ly;
		}
		else if (axis != 0) { odx *= kx; ody *= ky; }
		else { odx *= k_uni; ody *= k_uni; }
		// s29 w2-pixel-gaps-land (w1-pixel-flash-gaps prototype B): the 1/4-px
		// centre grid only on a centre that ends an exactly axis-aligned segment
		// (STROKE_SNAP_VERT / HORZ), which is all the s28 Flash evidence for it
		// covered. Quantising every centre of a flattened curve / oblique
		// polyline moved from_shumway/acid/acid-shapes (Flash golden) 88 -> 243
		// over its tol-32 limit; this rule restores 88 and leaves the drawapi
		// snap fixtures unchanged. SWF_STROKE_CENTRE_QSNAP_ALL=1 restores the
		// every-centre grid.
		if ((sf & (STROKE_SNAP_VERT | STROKE_SNAP_HORZ)) || centre_q_all) {
#if MSAA_SAMPLES == 1
			// LOW: a path point is a whole px (lowq_scan, rule 2).
			if (lq_on) { cdx = lqs_rhe(cdx); cdy = lqs_rhe(cdy); }
			else
#endif
			{
				cdx = floor(4.0 * cdx + 0.5) * 0.25;
				cdy = floor(4.0 * cdy + 0.5) * 0.25;
			}
		}
#if MSAA_SAMPLES == 1
		if (lq_on)
		{
			u32 kc[2];
			memcpy(kc, &src->cen[v * 2], sizeof(kc));
			const LowqDirSlot* lce = lowq_dir_find(kc[0], kc[1], lq_mask, 0);
			lowq_stroke_place(&cdx, &cdy, &odx, &ody, lq_n, W, axis != 0, fx, fy, sf,
			                  lowq_vdir[2 * v], lowq_vdir[2 * v + 1], lce);
		}
		else
#endif
		if (snap_ok) stroke_snap_place(&cdx, &cdy, &odx, &ody, W, fx, fy, sf, hinted);
		double ndx = cdx + odx, ndy = cdy + ody;
		if (oq != NULL && oq[v]) stroke_outline_round(&ndx, &ndy);
		ndx -= Cx; ndy -= Cy;
		out[v * 2]     = (float) (( By * ndx - Bx * ndy) / det);
		out[v * 2 + 1] = (float) ((-Ay * ndx + Ax * ndy) / det);
	}
	unsigned n = src->n;
	if (src->post != NULL) src->post(&out, &n);
	if (out == NULL) return NULL;

	if (ce != NULL)
	{
		ce->gen = src->gen;
		memcpy(ce->key, key, sizeof(key));
		ce->xy = out;
		ce->n = n;
#if MSAA_SAMPLES == 1
		ce->lq = lq_on;
#endif
		*out_n = n;
#if MSAA_SAMPLES == 1
		g_lowq_stroke_soup_next = lq_on;
#endif
		return out;
	}
	free(stroke_snap_scratch);
	stroke_snap_scratch = out;
	*out_n = n;
#if MSAA_SAMPLES == 1
	g_lowq_stroke_soup_next = lq_on;
#endif
	return out;
}

// ---------------------------------------------------------------------------
// lowq_scan — Flash Player 32's quality=LOW fill rasteriser, scan-converted
// on the CPU (s31 w3-low-residues). It is the HIGH rasteriser (LOWQ_VS_POSITION,
// HIGH arm) on a whole-pixel grid:
//   1. The display list has already snapped each level's translation (TSNAP).
//   2. Every PATH POINT, i.e. corners and curve CONTROL points (not the points
//      a curve is flattened into), rounds to a whole device px, ties to EVEN,
//      in the object's own axes: before its translation is added (lqs_pt).
//   3. Row r is sampled at its top, y = r: an edge covers rows y0 <= r < y1.
//   4. A span covers columns rhe(x_left) .. rhe(x_right) - 1.
//   5. A curve is stepped from its top end by forward differences, half a row
//      per step on average, and drawn as the chords that reach the next row
//      (lqs_bent). The differences leave out the second-order term, so it runs
//      a little off the true curve, as Flash's does.
// The vertex shader cannot do this: it sees a tessellated fill, whose curve
// points and intersection points are not path points. So a draw whose range
// holds fill runs (fill_run_data, or a drawing-API path handed over by
// render_webgpu_lowq_fill_path) is replaced by one pixel-aligned rect per
// span, taken back to local space with the run's own style words, so paint,
// masks and blend layers work as before. Style bit 0x1000 keeps the vertex
// shader from moving the rects again.
// A fill the scan cannot take (an open outline with the non-zero rule, far-off or singular placement,
// dynamic region full) keeps its triangles. Kill switch SWF_LOWQ_SCAN=0.
// ---------------------------------------------------------------------------
#define LQS_PI 3.14159265358979323846
typedef struct { int r, x, w; } LowqCross;
typedef struct { int x0, y0, x1, y1, lost; } LowqSpan;   // lost: 256 - the pixel's level of 256 (lowq_scan_advanced), else 0
static LowqCross* lqs_cross = NULL;
static size_t lqs_cross_n = 0, lqs_cross_cap = 0;
static LowqSpan* lqs_span = NULL;
static size_t lqs_span_n = 0, lqs_span_cap = 0;
static int lqs_y0, lqs_y1, lqs_x0, lqs_x1;   // clip, device px
static int lqs_fail;
static int lqs_strip;   // height of one of Flash's 16 strips, see lqs_bent
static inline int lqs_strip_row(int r)   // does a strip other than the first start here?
{
	return lqs_strip > 0 && r >= 0 && r < 16 * lqs_strip && r % lqs_strip == 0;
}
static int lqs_high;    // 1 = the rows are the quarter rows of HIGH, see lqs_bent
// 1 = the paths are those of ONE morph shape. Its fills lie beside each other, none over
// another (hqs_scan_path).
static int lqs_morph = 0;

static int lowq_scan_opt(const char* name, int dflt)
{
	const char* e = getenv(name);
	return (e != NULL && e[0] != '\0') ? atoi(e) : dflt;
}

// Nearest integer, ties to even; the f32 matrices blur a tie by ~1e-4 px. The
// glyphs of HIGH narrow it: 0.7 as Flash's 45875/65536 is 6e-4 short of a tie.
static double lqs_tie = 1.0 / 1024.0;
static inline double lqs_rhe(double v)
{
	const double f = floor(v), d = v - f;
	if (fabs(d - 0.5) < lqs_tie) return fmod(f, 2.0) == 0.0 ? f : f + 1.0;
	return floor(v + 0.5);
}

// A path point v = A p + t: the linear part rounds (ties to even), then the
// object's translation is added as a whole px. So at an odd t a tie ends on an
// odd px (the ten visual/blend_modes scenes, Flash goldens: y = 131.5 -> 131,
// 108.5 -> 109, x = 215.5 -> 215). The display list already moves most objects to
// whole px at LOW, but not one with a filter (from_shumway/acid/acid-filter,
// 265.65 -> 266). The stage's own offset o rounds DOWN
// (from_shumway/gradientTransform, 0.648 -> 0).
static double lqs_stage_o[2];
static inline double lqs_pt(double v, double t, double o)
{
	return lqs_rhe(v - t) + lqs_rhe(t - o) + floor(o + 1.0 / 1024.0);
}

// The pen of the glyph being scanned, device px, and where it is drawn
// (lowq_scan_glyphs); its outline rounds relative to it.
static int lqs_glyph_on = 0;
static double lqs_glyph_pen[2], lqs_glyph_px[2];
// At HIGH a glyph's outline may be in its own units: font units -> 1/4 px, x = u
// [0] + v [1], y = u [2] + v [3], in Flash's single precision. That decides the ties:
// 3 x 48/1024 px units of 1/20 twip come out at 52.500004 quarters, not 52.5.
static const float* lqs_glyph_units = NULL;

// Flash Player 32 walks edges in one of two ways, by the version of the ROOT movie
// (rendering/root_version.h):
//   - up to 12: in 16.16 fixed point, slopes and steps cut, an exact half px goes UP;
//   - from 13 on: in float, an exact half goes to the EVEN px.
// AVM1's draw() always takes the first (regression/avm1_draw_scrollrect_edges).
int g_draw_scan_fixed = 0;   // 1 = inside AVM1's draw() (render_webgpu_draw_scan_*)
static inline int lqs_fixed(void)
{
	return g_draw_scan_fixed || flash_scan_fixed();
}
static inline double lqs_fix(double v)
{
	return trunc(v * 65536.0) / 65536.0;
}

static void lqs_add(int r, double x, int w)
{
	if (lqs_cross_n == lqs_cross_cap)
	{
		size_t cap = lqs_cross_cap ? lqs_cross_cap * 2 : 4096;
		LowqCross* p = (LowqCross*) realloc(lqs_cross, cap * sizeof(LowqCross));
		if (p == NULL) { lqs_fail = 1; return; }
		lqs_cross = p;
		lqs_cross_cap = cap;
	}
	// In whole numbers: this runs once per edge and row.
	if (!(x > -1.0e9)) x = -1.0e9;
	else if (x > 1.0e9) x = 1.0e9;
	int q = (int) x;
	if (x < q) q--;
	const double d = x - q;
	if (fabs(d - 0.5) < 1e-7) q += lqs_fixed() ? 1 : q & 1;   // see lqs_fixed
	else q += d > 0.5;
	if (q < lqs_x0) q = lqs_x0;
	if (q > lqs_x1) q = lqs_x1;
	LowqCross* c = &lqs_cross[lqs_cross_n++];
	c->r = r; c->x = q; c->w = w;
}

static void lqs_line(double x0, double y0, double x1, double y1, int w)
{
	if (y1 < y0)
	{
		double v = x0; x0 = x1; x1 = v;
		v = y0; y0 = y1; y1 = v;
		w = -w;
	}
	const int end = (int) ceil(y1 < lqs_y1 ? y1 : (double) lqs_y1);
	if (!(y1 > y0) || y0 >= end) return;
	double sl = y1 - y0 > 1e-9 ? (x1 - x0) / (y1 - y0) : 0.0;
	if (lqs_fixed()) sl = lqs_fix(sl);
	int r = (int) ceil(y0);
	if (r < lqs_y0) r = lqs_y0;
	for (; r < end; r++) lqs_add(r, x0 + sl * (r - y0), w);
}

// How far a curve with second difference (ax, ay) px, p0 - 2c + p1, bends:
// |floor(ax / 2)| + |floor(ay / 2)|, i.e. |((p0 + p1) >> 1) - c|. At 1 or less
// Flash draws one straight line. The signs matter: (-2, 1) is straight, (2, -1)
// is not. 111 glyph curves of regression/lowq_glyph_probe_df2 (FP32 LOW): 11
// wrong rows of 517.
static double lqs_bend(double ax, double ay)
{
	return fabs(floor(ax * 0.5)) + fabs(floor(ay * 0.5));
}

// lqs_bent's steps in fixed point. Flash keeps a point in 16.16 and its step in 8.24:
//     dt = 1 / (2 h) cut to 2^-24,  dt2 = dt x dt rounded to 2^-24,
//     step = 2 (c - p0) dt,  step += 2 (p0 - 2 c + p1) dt2 after each step,
//     point += step, the step cut DOWN to 2^-16.
// The cuts decide on which side of a row a curve lands that would reach it exactly (h = 60:
// just short of it, one step more; h = 64: 1 / 128 is exact, on it). Nothing is relative to
// the picture, so a curve is the same wherever it lies. Fitted on three captures at HIGH
// (regression/avm1_curve_steps_v08_high, avm1_circle_steps_v08_high, avm1_many_curves_high).
// Held out, and exact as well: avm1_many_curves_low, avm1_mask_edges_high, avm1_thick_stroke,
// avm1_stroke_turned_curves, avm1_morph_masks_high.
static void lqs_bent_fixed(double x0, double y0, double cx, double cy, double ex, double ey, int w)
{
	const int end = (int) ceil(ey < lqs_y1 ? ey : (double) lqs_y1);
	const double ONE = 65536.0;
	const int n = (int) (2.0 * (ey - y0));
	if (n < 1) return;
	const s64 dt = 16777216 / n, dt2 = (dt * dt + 8388608) >> 24;
	s64 vx = (s64) (2.0 * (cx - x0)) * dt, vy = (s64) (2.0 * (cy - y0)) * dt;
	const s64 ax = (s64) (2.0 * (ex - 2.0 * cx + x0)) * dt2, ay = (s64) (2.0 * (ey - 2.0 * cy + y0)) * dt2;
	double xa = x0, ya = y0, xb = x0, yb = y0, sl = 0.0;
	int i = 0;
	for (int r = (int) ceil(y0); r < end; r++)
	{
		if (yb < r)
		{
			xa = xb; ya = yb;
			for (; yb < r && i < n + 2; i++)
			{
				xb += (double) (vx >> 8) / ONE; yb += (double) (vy >> 8) / ONE;
				vx += ax; vy += ay;
			}
			sl = yb > ya ? lqs_fix((xb - xa) / (yb - ya)) : 0.0;
		}
		if (r < lqs_y0) continue;
		const double x = lqs_high ? xb : lqs_strip_row(r) && r > y0 && yb > y0 ? x0 + lqs_fix((xb - x0) / (yb - y0)) * (r - y0) : xa + sl * (r - ya);
		lqs_add(r, x, w);
	}
}

// A bent curve that only goes down, (x0, y0) - c - e, all whole px. Flash steps
// it by plain forward differences (Euler, no second-order term) with
// dt = 1 / (2 h), h = its height:
//     x += x'(t) dt,  y += y'(t) dt,  t += dt
// until y reaches the next row. The chord from the point it left to the point
// it reached gives x on every row in between; the next chord starts at that
// point. Flash renders the stage in 16 strips of floor(height / 16) rows (the
// last one takes the rest). A strip enters the curve at its first row, so on
// that row the chord comes from the curve's top end; the steps and the rows
// below do not change.
// The arithmetic is FLOAT, on absolute device px: that decides the exact ties
// (double, or float from the curve's own end, gets 19 to 95 of 10,700 rows wrong).
// No constant is fitted. Flash Player 32, LOW: every row of
// regression/lowq_flat_probe, lowq_curve_probe and lowq_turnback_probe, and every
// pixel of visual/simple_shapes/heavy_tesselation.
// At HIGH (rows = quarter px) Flash draws no chord: every row takes the x of the
// first step at or below it, as it is, and the strips do not show. The same steps
// otherwise. from_shumway/acid/acid-shapes, a Flash golden, 112 curved fills that
// touch no other: 2,700 wrong px with the chord, 0 without. Held out: the thick
// circles and curves of visual/simple_shapes/strokes/scale and
// regression/avm2_tight_quadratics.
// A curve that spans more than 256 px (at HIGH: quarter px) in x or in y is first
// halved, every new point rounded DOWN, until no piece does. Fitted on the 16
// strokes of regression/avm2_stroke_curve_scale_s1s4 (HIGH; 256 is not halved, 264
// is), all exact with it. Held out: avm2_stroke_curve_scale_s16_* and
// visual/simple_shapes/strokes/scale.
static int lqs_curves[4] = { INT_MAX, INT_MAX, INT_MIN, INT_MIN };   // the box of the curves stepped in float (hqs_find_at)
static inline void lqs_note_curve(double x0, double y0, double cx, double ex, double ey)
{
	// The missing second-order term and up to two steps too many take it past its points.
	const int slack = 2 + (int) ((fabs(x0 - 2.0 * cx + ex) + 4.0 * fabs(ex - cx)) / (2.0 * (ey - y0)));
	const int l = (int) fmin(x0, fmin(cx, ex)) - slack, g = (int) fmax(x0, fmax(cx, ex)) + slack;
	if (l < lqs_curves[0]) lqs_curves[0] = l;
	if (g > lqs_curves[2]) lqs_curves[2] = g;
	if (y0 - 2 < lqs_curves[1]) lqs_curves[1] = (int) y0 - 2;
	if (ey + 4 > lqs_curves[3]) lqs_curves[3] = (int) ey + 4;
}
static void lqs_curves_none(void) { lqs_curves[0] = lqs_curves[1] = INT_MAX; lqs_curves[2] = lqs_curves[3] = INT_MIN; }
static int lqs_at[2] = { 0, 0 };   // where the scan's origin is on the stage: lqs_bent's floats are the stage's
static void lqs_bent(double x0, double y0, double cx, double cy, double ex, double ey, int w)
{
	if (fabs(ex - x0) > 256.0 || ey - y0 > 256.0)
	{
		const double lx = floor(0.5 * (x0 + cx)), ly = floor(0.5 * (y0 + cy));
		const double rx = floor(0.5 * (cx + ex)), ry = floor(0.5 * (cy + ey));
		const double mx = floor(0.5 * (lx + rx)), my = floor(0.5 * (ly + ry));
		lqs_bent(x0, y0, lx, ly, mx, my, w);
		lqs_bent(mx, my, rx, ry, ex, ey, w);
		return;
	}
	if (lqs_fixed()) { lqs_bent_fixed(x0, y0, cx, cy, ex, ey, w); return; }
	lqs_note_curve(x0, y0, cx, ex, ey);
	const int end = (int) ceil(ey < lqs_y1 ? ey : (double) lqs_y1);
	const float X0 = (float) (x0 + lqs_at[0]), Y0 = (float) (y0 + lqs_at[1]);
	const float ax = (float) (cx - x0), ay = (float) (cy - y0);
	const float bx = (float) (ex - x0), by = (float) (ey - y0);
	const float dt = 1.0f / (2.0f * by);
	float dx = 2.0f * ax * dt, dy = 2.0f * ay * dt;
	const float ddx = 2.0f * (bx - 2.0f * ax) * dt * dt, ddy = 2.0f * (by - 2.0f * ay) * dt * dt;
	float xa = X0, ya = Y0, xb = X0, yb = Y0, sl = 0.0f;
	int i = 0;
	const int n = (int) (2.0 * (ey - y0)) + 2;
	for (int r = (int) ceil(y0); r < end; r++)
	{
		const float y = (float) (r + lqs_at[1]);
		if (yb < y)
		{
			xa = xb; ya = yb;
			for (; yb < y && i < n; i++)
			{
				xb += dx; yb += dy;
				dx += ddx; dy += ddy;
			}
			sl = yb > ya ? (xb - xa) / (yb - ya) : 0.0f;
		}
		if (r < lqs_y0) continue;
		const int entry = y > Y0 && lqs_strip_row(r);
		const float x = lqs_high ? xb : entry && yb > Y0 ? X0 + (xb - X0) * ((y - Y0) / (yb - Y0)) : xa + sl * (y - ya);
		lqs_add(r, (double) x - lqs_at[0], w);
	}
}

// Nearest integer, ties up: the points Flash makes when it splits a curve.
static inline double lqs_rhu(double v)
{
	return floor(v + 0.5 + 1e-7);
}

static void lqs_quad(double x0, double y0, double cx, double cy, double x1, double y1, int w)
{
	// A control point 1 or 2 rows past an end is pulled back to that end's row,
	// so a curve that only just turns back is stepped whole. 1, 2 and 3 rows:
	// 1,599, 0 and 417 wrong px in visual/simple_shapes/heavy_tesselation, a
	// Flash golden of 10,102 fills (3,081 without this).
	const double lo = y0 < y1 ? y0 : y1, hi = y0 < y1 ? y1 : y0;
	if (cy < lo && cy >= lo - 2.0) cy = lo;
	else if (cy > hi && cy <= hi + 2.0) cy = hi;
	const double B = y0 - 2.0 * cy + y1;
	if (lqs_bend(x0 - 2.0 * cx + x1, B) <= 1.0) lqs_line(x0, y0, x1, y1, w);
	else if ((cy - y0) * (y1 - cy) >= 0.0)
	{
		if (y1 > y0) lqs_bent(x0, y0, cx, cy, x1, y1, w);
		else if (y1 < y0) lqs_bent(x1, y1, cx, cy, x0, y0, -w);
	}
	else
	{
		// Turns back in y: split there (de Casteljau), every new point rounded,
		// the meeting point taken between the two ROUNDED control points
		// (regression/lowq_turnback_probe; heavy_tesselation agrees).
		const double t = (y0 - cy) / B;
		const double lx = lqs_rhu(x0 + t * (cx - x0)), rx = lqs_rhu(cx + t * (x1 - cx));
		const double my = lqs_rhu(y0 + t * (cy - y0)), mx = lqs_rhu(lx + t * (rx - lx));
		if (my != y0) lqs_quad(x0, y0, lx, my, mx, my, w);
		if (my != y1) lqs_quad(mx, my, rx, my, x1, y1, w);
	}
}

static int lqs_cmp(const void* a, const void* b)
{
	const LowqCross* p = (const LowqCross*) a;
	const LowqCross* q = (const LowqCross*) b;
	if (p->r != q->r) return p->r < q->r ? -1 : 1;
	return p->x < q->x ? -1 : p->x > q->x;
}

// Sorts the crossings by row, then x; equal ones keep their order.
static int lqs_sort(void)
{
	static LowqCross* tmp = NULL; static size_t tmp_cap = 0;
	static u32* at = NULL; static size_t at_cap = 0;
	const size_t n = lqs_cross_n;
	int lo = lqs_cross[0].r, hi = lo;
	for (size_t i = 1; i < n; i++)
	{
		if (lqs_cross[i].r < lo) lo = lqs_cross[i].r;
		if (lqs_cross[i].r > hi) hi = lqs_cross[i].r;
	}
	const size_t rows = (size_t) (hi - lo) + 1;
	if (rows > 4 * n + 1024) { qsort(lqs_cross, n, sizeof(LowqCross), lqs_cmp); return 1; }
	if (n > tmp_cap)
	{
		LowqCross* p = (LowqCross*) realloc(tmp, lqs_cross_cap * sizeof(LowqCross));
		if (p == NULL) return 0;
		tmp = p; tmp_cap = lqs_cross_cap;
	}
	if (rows + 1 > at_cap)
	{
		u32* p = (u32*) realloc(at, 2 * (rows + 1) * sizeof(u32));
		if (p == NULL) return 0;
		at = p; at_cap = 2 * (rows + 1);
	}
	memset(at, 0, (rows + 1) * sizeof(u32));
	for (size_t i = 0; i < n; i++) at[lqs_cross[i].r - lo + 1]++;
	for (size_t r = 0; r < rows; r++) at[r + 1] += at[r];
	for (size_t i = 0; i < n; i++)
	{
		const LowqCross c = lqs_cross[i];
		tmp[at[c.r - lo]++] = c;   // at[r] becomes the end of row r
	}
	for (size_t r = 0; r < rows; r++)
		for (u32 b = r ? at[r - 1] : 0, i = b + 1; i < at[r]; i++)
		{
			const LowqCross c = tmp[i];
			u32 j = i;
			for (; j > b && tmp[j - 1].x > c.x; j--) tmp[j] = tmp[j - 1];
			tmp[j] = c;
		}
	memcpy(lqs_cross, tmp, n * sizeof(LowqCross));
	return 1;
}

// Flash does not close the contour of a timeline fill: a row that an open one
// crosses an odd number of times is filled up to the right end of the region being
// redrawn (from_gnash/misc-ming.all/shape_test, Flash Player 32, LOW and HIGH). That region is
// not known here; it holds at least the shape's own box, whose right side this is
// (lqs_path). INT_MIN = refuse an open contour.
static int lqs_open_x = INT_MIN;

// Crossings -> rects, appended to lqs_span; a span equal to one of the row
// above extends that rect. 0 = the outline is open (or out of memory).
static int lqs_fill(int nonzero)
{
	const size_t first = lqs_span_n;
	if (lqs_fail) return 0;
	if (lqs_cross_n == 0) return 1;
	if (!lqs_sort()) return 0;
	if (first + lqs_cross_n > lqs_span_cap)
	{
		const size_t cap = (first + lqs_cross_n) * 2;
		LowqSpan* p = (LowqSpan*) realloc(lqs_span, cap * sizeof(LowqSpan));
		if (p == NULL) return 0;
		lqs_span = p;
		lqs_span_cap = cap;
	}
	// Rects still growing: those touched on the previous row, then this row's.
	u32* open = (u32*) malloc(2 * lqs_cross_n * sizeof(u32));
	if (open == NULL) return 0;
	u32* prev = open; u32* cur = open + lqs_cross_n;
	size_t np = 0;
	int last_r = lqs_cross[0].r - 1, ok = 1;
	for (size_t i = 0; ok && i < lqs_cross_n;)
	{
		const int r = lqs_cross[i].r;
		if (r != last_r + 1) np = 0;
		last_r = r;
		size_t nc = 0, p = 0;
		int wind = 0, cnt = 0, x0 = 0, in = 0, have = 0, h0 = 0, h1 = 0;
		for (;;)
		{
			const int more = i < lqs_cross_n && lqs_cross[i].r == r;
			int s0 = 0, s1 = 0, got = 0;
			if (more)
			{
				wind += lqs_cross[i].w;
				cnt++;
				const int now = nonzero ? wind != 0 : (cnt & 1);
				if (now && !in) x0 = lqs_cross[i].x;
				else if (!now && in && lqs_cross[i].x > x0) { s0 = x0; s1 = lqs_cross[i].x; got = 1; }
				in = now;
				i++;
				if (!got) continue;
				if (have && h1 == s0) { h1 = s1; continue; }   // abutting spans are one
			}
			else if (!nonzero && lqs_open_x != INT_MIN)
			{
				// Still inside: the row is filled up to the end of the picture.
				if (in && lqs_open_x > x0) { s0 = x0; s1 = lqs_open_x; got = 1; }
				in = wind = 0;
				if (got && have && h1 == s0) { h1 = s1; continue; }
			}
			if (have)
			{
				while (p < np && lqs_span[prev[p]].x0 < h0) p++;
				if (p < np && lqs_span[prev[p]].x0 == h0 && lqs_span[prev[p]].x1 == h1)
				{
					lqs_span[prev[p]].y1 = r + 1;
					cur[nc++] = prev[p];
				}
				else
				{
					const LowqSpan s = { h0, r, h1, r + 1, 0 };
					cur[nc++] = (u32) lqs_span_n;
					lqs_span[lqs_span_n++] = s;
				}
			}
			have = got; h0 = s0; h1 = s1;
			if (!more && !got) break;
		}
		if (wind != 0 || in) ok = 0;
		u32* t = prev; prev = cur; cur = t;
		np = nc;
	}
	free(open);
	if (!ok) lqs_span_n = first;
	return ok;
}

// The parts of the last timeline path by the fill they bound: one row per side
// of every style run, sorted by layer << 16 | fill id. Path data is static, so
// its address and length identify it.
typedef struct { u32 key, from, to; float x, y; int w; } LqsPart;
static LqsPart* lqs_part = NULL;
static u32 lqs_part_n = 0;

static int lqs_part_cmp(const void* a, const void* b)
{
	const LqsPart* p = (const LqsPart*) a;
	const LqsPart* q = (const LqsPart*) b;
	if (p->key != q->key) return p->key < q->key ? -1 : 1;
	return p->from < q->from ? -1 : p->from > q->from;
}

static int lqs_index(const float (*path)[3], u32 n)
{
	static const float (*of)[3] = NULL;
	static u32 of_n = 0;
	static size_t cap = 0;
	if (of == path && of_n == n) return 1;
	of = NULL;
	lqs_part_n = 0;
	u32 layer = 0, id0 = 0, id1 = 0, from = 0;
	float x = 0.0f, y = 0.0f, fx = 0.0f, fy = 0.0f;
	for (u32 i = 0; i <= n; i++)
	{
		const float cmd = i < n ? path[i][0] : 0.0f;
		if (cmd == 2.0f || cmd == 4.0f || cmd == 5.0f) { x = path[i][1]; y = path[i][2]; continue; }
		if (cmd == 3.0f || cmd == 1.5f) continue;
		if (cmd != 0.0f && cmd != 1.0f && cmd != 6.0f) return 0;
		// A style run ends here.
		if (id0 != id1 && i > from)
		{
			if ((size_t) lqs_part_n + 2 > cap)
			{
				const size_t c = cap ? cap * 2 : 256;
				LqsPart* p = (LqsPart*) realloc(lqs_part, c * sizeof(LqsPart));
				if (p == NULL) return 0;
				lqs_part = p;
				cap = c;
			}
			const LqsPart a = { layer << 16 | id1, from, i, fx, fy, 1 };
			const LqsPart b = { layer << 16 | id0, from, i, fx, fy, -1 };
			lqs_part[lqs_part_n++] = a;
			lqs_part[lqs_part_n++] = b;
		}
		if (cmd == 0.0f) break;
		if (cmd == 6.0f) { layer++; id0 = id1 = 0; }
		else { id0 = (u32) path[i][1]; id1 = (u32) path[i][2]; }
		from = i + 1; fx = x; fy = y;
	}
	if (lqs_part_n != 0) qsort(lqs_part, lqs_part_n, sizeof(LqsPart), lqs_part_cmp);
	of = path;
	of_n = n;
	return 1;
}

// Adds the edges of path[from .. to) with weight w; (px, py) = the point the
// first command starts at. close = also close each contour. 0 = out of the
// scan's range.
static int lqs_edges(const float (*path)[3], u32 from, u32 to, double px, double py,
                     int w, int close, const double k[6])
{
	#define LQS_PT(px_, py_, X, Y) do { \
		const float u_ = (float) (px_), v_ = (float) (py_), *q_ = lqs_glyph_units; \
		if (q_ != NULL) { X = (float) (u_ * q_[0]) + (float) (v_ * q_[1]); Y = (float) (u_ * q_[2]) + (float) (v_ * q_[3]); } \
		else { X = k[0] * (px_) + k[1] * (py_) + k[2]; Y = k[3] * (px_) + k[4] * (py_) + k[5]; } \
		if (!(fabs(X) < 1.0e6) || !(fabs(Y) < 1.0e6)) return 0; \
		if (q_ != NULL) { X = rint(X) + lqs_glyph_px[0]; Y = rint(Y) + lqs_glyph_px[1]; } \
		else if (lqs_glyph_on) { X = lqs_rhe(X - lqs_glyph_pen[0]) + lqs_glyph_px[0]; Y = lqs_rhe(Y - lqs_glyph_pen[1]) + lqs_glyph_px[1]; } \
		else { X = lqs_pt(X, k[2], lqs_stage_o[0]); Y = lqs_pt(Y, k[5], lqs_stage_o[1]); } } while (0)
	double x, y, sx, sy, cx = 0, cy = 0;
	LQS_PT(px, py, x, y);
	sx = x; sy = y;
	for (u32 i = from; i < to; i++)
	{
		const float cmd = path[i][0];
		if (cmd == 1.5f) continue;
		double nx, ny;
		LQS_PT((double) path[i][1], (double) path[i][2], nx, ny);
		if (cmd == 5.0f)
		{
			if (close) lqs_line(x, y, sx, sy, w);
			sx = nx; sy = ny;
		}
		else if (cmd == 2.0f) lqs_line(x, y, nx, ny, w);
		else if (cmd == 3.0f) { cx = nx; cy = ny; continue; }
		else if (cmd == 4.0f) lqs_quad(x, y, cx, cy, nx, ny, w);
		else return 0;
		x = nx; y = ny;
	}
	if (close) lqs_line(x, y, sx, sy, w);
	#undef LQS_PT
	return 1;
}

// Adds the edges of path[0 .. n) that bound fill `id` of layer `layer`
// (layer < 0: every edge, each contour closed; a drawing-API fill), through
// the device affine k. 0 = out of the scan's range.
static int lqs_path(const float (*path)[3], u32 n, int layer, u32 id, const double k[6])
{
	lqs_open_x = INT_MIN;
	if (layer < 0)
		return n == 0 || path[0][0] != 5.0f ? 0 : lqs_edges(path, 1, n, path[0][1], path[0][2], 1, 1, k);
	if (!lqs_index(path, n)) return 0;
	const u32 key = (u32) layer << 16 | id;
	u32 lo = 0, hi = lqs_part_n;
	while (lo < hi)
	{
		const u32 mid = lo + (hi - lo) / 2;
		if (lqs_part[mid].key < key) lo = mid + 1;
		else hi = mid;
	}
	for (; lo < lqs_part_n && lqs_part[lo].key == key; lo++)
		if (!lqs_edges(path, lqs_part[lo].from, lqs_part[lo].to, lqs_part[lo].x, lqs_part[lo].y,
		               lqs_part[lo].w, 0, k)) return 0;
	double right = -1.0e6;
	for (u32 i = 0; i < n; i++)
		if (path[i][0] == 2.0f || path[i][0] == 4.0f || path[i][0] == 5.0f)
			right = fmax(right, k[0] * path[i][1] + k[1] * path[i][2] + k[2]);
	if (right < 1.0e6) lqs_open_x = (int) lqs_pt(right, k[2], lqs_stage_o[0]);
	return 1;
}

// --- Strokes ---------------------------------------------------------------
// The centreline's path points round like a fill's. W = round(width):
//   W <= 3  a butt pen along the segment's minor device axis (a 45-degree tie
//           takes y): 1 px = [c, c + 1), 2 px = [c - 1, c + 1), 3 px has its
//           extra pixel right of travel; joins are bevels
//           (a 2-px AVM1 lineStyle has square corners instead: every corner of
//           the unmasked avm1/movieclip_setmask squares, a Flash golden;
//           LQS_FULL_JOIN);
//   W >= 4  the outline of half width h = W / 2 (integer division: 5 draws as
//           4). See "Thick strokes" below.
// (regression/lowq_stroke_probe, Flash Player 32.) The segments are one
// non-zero union, so a translucent stroke paints each pixel once.
//
// Thick strokes, all in whole px (Flash Player 32, regression/lowq_cap_probe
// and lowq_join_probe):
//   - a straight leg is a curve whose control point is its floored midpoint, so
//     its direction is (dx >> 1, dy >> 1): (26, 11) runs along (13, 5), and
//     (-26, -11) along (-13, -6);
//   - the side offset T is h times the normal of that direction, rounded;
//   - a curve that bends enough is halved (lqs_thick_halve),
//     then each side is ONE quadratic between the moved end points (lqs_offset_ctl);
//   - a round cap is four arcs from T to -T, a round join one arc for
//     every 45 degrees of its sweep, begun ones too, the sweep cut to whole
//     degrees first (45.6 is one arc, 46.1 two), between the T of its two legs.
//     The control points of arcs of angle p lie on the circle of radius
//     round(h / cos(p / 2)), half an arc from the angle of T (the rounded one),
//     and round to whole px; sine and cosine are read from a table (lqs_sin). Two
//     arcs meet at the floored midpoint of their control points;
//   - ends at most 4 px apart get no arc: a join is a bevel, a cap is flat
//     (every join and most caps at h = 2; joins below 64 degrees at h = 4);
//   - a square cap is T turned by exactly 90 degrees; the tip of a mitre is where
//     the two moved legs meet, half up (regression/lowq_square_miter_probe).
#define LQS_FULL_JOIN 0x40u   // stroke style bit, renderer_lowq_stroke_path

static void lqs_poly(const double (*P)[2], int n)
{
	double a = 0.0;
	for (int i = 0; i < n; i++)
	{
		const int j = (i + 1) % n;
		a += (P[i][0] - P[0][0]) * (P[j][1] - P[0][1]) - (P[j][0] - P[0][0]) * (P[i][1] - P[0][1]);
	}
	const int w = a > 0.0 ? 1 : a < 0.0 ? -1 : 0;
	if (w == 0) return;
	for (int i = 0; i < n; i++)
	{
		const int j = (i + 1) % n;
		lqs_line(P[i][0], P[i][1], P[j][0], P[j][1], w);
	}
}

// The thin pen's two side offsets for direction (dx, dy).
static void lqs_pen(int W, double dx, double dy, double a[2], double b[2])
{
	double rx = 0.0, ry = 0.0;   // unit step right of travel, y down
	if (fabs(dx) >= fabs(dy)) ry = dx > 0.0 ? 1.0 : -1.0;
	else rx = dy > 0.0 ? -1.0 : 1.0;
	if (W == 1) { a[0] = a[1] = 0.0; b[0] = fabs(rx); b[1] = fabs(ry); return; }
	const double r = W - 1;      // 1 (W = 2), 2 (W = 3)
	a[0] = -rx; a[1] = -ry; b[0] = r * rx; b[1] = r * ry;
}

// Flash's sine, in 16.16: a table with one entry per quarter degree, read between two
// entries at a QUARTER of the way it should (what is left of the angle is in degrees, not
// in quarter degrees). The angle is folded into 0 .. 90 degrees first; a cosine is the
// sine of the angle's complement. Between two entries the value is up to 0.003 too small,
// so points of a circle lie a little inside it. That the entries are rounded up and the
// result down rests on five arcs whose points are ties but for 1/65536. Every arc of
// regression/avm2_arc_joins_high and avm2_arc_joins_low, and the caps of
// avm2_stroke_curve_scale_s16_w16_k1 (Flash Player 32).
static double lqs_sin(double a)
{
	#define LQS_TAB(i) ceil(sin((i) * (LQS_PI / 720.0)) * 65536.0 - 1e-6)
	double q = fmod(a * (720.0 / LQS_PI), 1440.0), s = 1.0;   // quarter degrees
	if (q < 0.0) q += 1440.0;
	if (q >= 720.0) { q -= 720.0; s = -1.0; }
	if (q > 360.0) q = 720.0 - q;
	const double i = floor(q + 1e-6), f = fmax(q - i, 0.0), v = LQS_TAB(i);
	return s * floor(v + (LQS_TAB(i + 1.0) - v) * 0.25 * f) / 65536.0;
	#undef LQS_TAB
}

// c + h * (cos a, sin a), rounded in place, half up.
static void lqs_arc_pt(double cx, double cy, double h, double a, double out[2])
{
	out[0] = floor(cx + h * lqs_sin(a + 0.5 * LQS_PI) + 0.5);
	out[1] = floor(cy + h * lqs_sin(a) + 0.5);
}

// n arcs around (cx, cy), from offset A to offset B over sweep (signed), as a part of
// the stroke's outline. An arc is walked like any other curve, also one that turns
// back in y.
static void lqs_fan(double cx, double cy, double h, const double A[2], const double p0[2], const double p1[2], double sweep, int n)
{
	const int w = sweep > 0.0 ? 1 : -1;
	const double a0 = atan2(A[1], A[0]);
	const double R = lqs_rhe(h / lqs_sin(0.5 * LQS_PI - fabs(0.5 * sweep / n)));
	double p[2] = { p0[0], p0[1] }, c[2], d[2] = { 0.0, 0.0 }, q[2];
	lqs_arc_pt(cx, cy, R, a0 + sweep * 0.5 / n, c);
	for (int i = 1; i <= n; i++)
	{
		q[0] = p1[0]; q[1] = p1[1];
		if (i < n)
		{
			lqs_arc_pt(cx, cy, R, a0 + sweep * (i + 0.5) / n, d);
			q[0] = floor(0.5 * (c[0] + d[0])); q[1] = floor(0.5 * (c[1] + d[1]));
		}
		lqs_quad(p[0], p[1], c[0], c[1], q[0], q[1], w);
		p[0] = q[0]; p[1] = q[1];
		c[0] = d[0]; c[1] = d[1];
	}
}

typedef struct { double x0, y0, cx, cy, x1, y1; int curve; int mid; double mx, my; } LqsSeg;

// Directions at the two ends: [0], [1] the true one, [2], [3] the one a thick
// stroke is offset from (a straight leg: towards its floored midpoint).
static void lqs_dirs(const LqsSeg* s, double d0[4], double d1[4])
{
	d0[0] = d1[0] = s->x1 - s->x0; d0[1] = d1[1] = s->y1 - s->y0;
	if (s->curve)
	{
		if (s->cx != s->x0 || s->cy != s->y0) { d0[0] = s->cx - s->x0; d0[1] = s->cy - s->y0; }
		if (s->cx != s->x1 || s->cy != s->y1) { d1[0] = s->x1 - s->cx; d1[1] = s->y1 - s->cy; }
	}
	d0[2] = d0[0]; d0[3] = d0[1]; d1[2] = d1[0]; d1[3] = d1[1];
	const double hx = s->mid ? s->mx - s->x0 : floor(0.5 * d0[0]), hy = s->mid ? s->my - s->y0 : floor(0.5 * d0[1]);
	if (s->curve || (hx == 0.0 && hy == 0.0)) return;
	d0[2] = d1[2] = hx; d0[3] = d1[3] = hy;
}

// T: the whole-px offset to the left of travel (y down).
static void lqs_side(const double d[4], double h, double T[2])
{
	const double L = sqrt(d[2] * d[2] + d[3] * d[3]);
	// d is whole, so a tie is exact: 5.4999 is 5 (3 px at 57 degrees).
	T[0] = L > 0.0 ? rint(h * d[3] / L) : 0.0;
	T[1] = L > 0.0 ? rint(-h * d[2] / L) : 0.0;
}

// One piece of a segment's outline: the left side p0 + a[0] .. p1 + a[1], the
// right side p1 + b[1] .. p0 + b[0]; ca / cb = their control points. The sides of
// consecutive pieces are joined by lines (e = the last piece's end points), so a
// segment is ONE outline: where a tight curve folds over, the windings cancel
// and Flash leaves a hole.
static void lqs_piece(const LqsSeg* g, const double a[2][2], const double b[2][2],
                      const double ca[2], const double cb[2], double e[4], int first, int last)
{
	const double l0[2] = { g->x0 + a[0][0], g->y0 + a[0][1] }, l1[2] = { g->x1 + a[1][0], g->y1 + a[1][1] };
	const double r0[2] = { g->x0 + b[0][0], g->y0 + b[0][1] }, r1[2] = { g->x1 + b[1][0], g->y1 + b[1][1] };
	if (first == 1) lqs_line(r0[0], r0[1], l0[0], l0[1], 1);
	else if (first == 0)
	{
		lqs_line(e[0], e[1], l0[0], l0[1], 1);
		lqs_line(r0[0], r0[1], e[2], e[3], 1);
	}
	if (g->curve)
	{
		lqs_quad(l0[0], l0[1], ca[0], ca[1], l1[0], l1[1], 1);
		lqs_quad(r1[0], r1[1], cb[0], cb[1], r0[0], r0[1], 1);
	}
	else
	{
		lqs_line(l0[0], l0[1], l1[0], l1[1], 1);
		lqs_line(r1[0], r1[1], r0[0], r0[1], 1);
	}
	if (last) lqs_line(l1[0], l1[1], r1[0], r1[1], 1);
	e[0] = l1[0]; e[1] = l1[1]; e[2] = r1[0]; e[3] = r1[1];
}

// The two halves of a curve; every new point rounds DOWN to a whole px.
static void lqs_halves(const LqsSeg* s, LqsSeg* a, LqsSeg* b)
{
	const double lx = floor(0.5 * (s->x0 + s->cx)), ly = floor(0.5 * (s->y0 + s->cy));
	const double rx = floor(0.5 * (s->cx + s->x1)), ry = floor(0.5 * (s->cy + s->y1));
	const double mx = floor(0.5 * (lx + rx)), my = floor(0.5 * (ly + ry));
	const LqsSeg p = { s->x0, s->y0, lx, ly, mx, my, 1, 0, 0.0, 0.0 }, q = { mx, my, rx, ry, s->x1, s->y1, 1, 0, 0.0, 0.0 };
	*a = p;
	*b = q;
}

// base + sign * d * L2 / L1, in Flash's 16.16 fixed point: the ratio rounds to
// 1/65536, the product to a whole px, half up. The ratio's error decides the ties.
static double lqs_scaled(double base, double d, double L2, double L1, double sign)
{
	const double q = floor(L2 * 65536.0 / L1 + 0.5);
	return base + floor((sign * q * d + 32768.0) / 65536.0);
}

// Flash's quick length of (x, y): the larger part + half the smaller one.
static double lqs_quick_len(double x, double y)
{
	x = fabs(x); y = fabs(y);
	return x > y ? x + 0.5 * y : y + 0.5 * x;
}

// Control point of the curve s moved to run from p0 + T0 to p1 + T1: the longer
// leg by lqs_quick_len (the second one if they are equal: an
// (8, 0) leg and a (6, 4) one, as in a 40 x 24 ellipse), scaled by the ratio of the new chord's
// length to the old one's, each rounded to a whole px.
static void lqs_offset_ctl(const LqsSeg* s, const double T0[2], const double T1[2], double out[2])
{
	const double ax = s->cx - s->x0, ay = s->cy - s->y0, bx = s->x1 - s->cx, by = s->y1 - s->cy;
	const double ex = s->x1 - s->x0, ey = s->y1 - s->y0;
	const double fx = ex + T1[0] - T0[0], fy = ey + T1[1] - T0[1];
	double L1 = floor(sqrt(ex * ex + ey * ey) + 0.5), L2 = floor(sqrt(fx * fx + fy * fy) + 0.5);
	if (L1 == 0.0) L1 = L2 = 1.0;
	if (lqs_quick_len(ax, ay) > lqs_quick_len(bx, by))
	{
		out[0] = lqs_scaled(s->x0 + T0[0], ax, L2, L1, 1.0);
		out[1] = lqs_scaled(s->y0 + T0[1], ay, L2, L1, 1.0);
	}
	else
	{
		out[0] = lqs_scaled(s->x1 + T1[0], bx, L2, L1, -1.0);
		out[1] = lqs_scaled(s->y1 + T1[1], by, L2, L1, -1.0);
	}
}

// Does a thick curve get halved before it is offset? It does when its control point
// is more than half a chord away from the middle of the chord (rounded DOWN to whole
// units), and more than 6 units: near a turn of 90 degrees. The distance is the longer
// side plus half the shorter one, rounded up; the chord is an lqs_quick_len. The same
// rule holds for the halves. Fits every halving that Flash Player 32's pictures decide,
// without exception: 181 curves of regression/lowq_limits_probe and
// lowq_thick_curves_probe and 232 small ones at LOW, the S of regression/avm2_cubic_split
// and right angles turned by 0 to 30 degrees at HIGH.
static int lqs_thick_halve(const LqsSeg* s)
{
	const double ax = fabs(floor((s->x0 + s->x1) * 0.5) - s->cx), ay = fabs(floor((s->y0 + s->y1) * 0.5) - s->cy);
	const double bend = ax > ay ? ax + ceil(0.5 * ay) : ay + ceil(0.5 * ax);
	return bend > 6.0 && 2.0 * bend > lqs_quick_len(s->x1 - s->x0, s->y1 - s->y0);
}

static void lqs_seg_thick(const LqsSeg* s, double h, int depth, double e[4], double d0[4], double d1[4], int first)
{
	double a[2][2], b[2][2], ca[2] = { 0.0, 0.0 }, cb[2] = { 0.0, 0.0 };
	lqs_dirs(s, d0, d1);
	if (s->curve && depth < 6 && lqs_thick_halve(s))
	{
		LqsSeg p, q;
		double m0[4], m1[4];
		lqs_halves(s, &p, &q);
		lqs_seg_thick(&p, h, depth + 1, e, d0, m1, first);
		lqs_seg_thick(&q, h, depth + 1, e, m0, d1, 0);
		return;
	}
	lqs_side(d0, h, a[0]);
	lqs_side(d1, h, a[1]);
	for (int i = 0; i < 2; i++) { b[i][0] = -a[i][0]; b[i][1] = -a[i][1]; }
	if (s->curve)
	{
		lqs_offset_ctl(s, a[0], a[1], ca);
		lqs_offset_ctl(s, b[0], b[1], cb);
	}
	lqs_piece(s, (const double (*)[2]) a, (const double (*)[2]) b, ca, cb, e, first, 0);
}

// --- Curves of a thin stroke. Flash halves the curve, every new point rounded
// DOWN to a whole px, until a piece is nearly straight (lqs_bend <= 2) or keeps
// to one octant. A piece is then swept with ONE pen, that of its chord, so its
// two sides are the same curve moved by the pen's offsets, walked like a fill's
// (lqs_quad); the sides of the pieces form one outline (lqs_piece). Every pixel of
// regression/lowq_thin_curve_probe and lowq_thin_bends_probe (Flash Player 32, LOW).

// Do the two legs of a curve share an octant? A 45-degree leg counts as x-major,
// as in lqs_pen; a leg of length 0 fits any octant.
static int lqs_octants_meet(double ax, double ay, double bx, double by)
{
	if ((ax == 0.0 && ay == 0.0) || (bx == 0.0 && by == 0.0)) return 1;
	return (fabs(ax) >= fabs(ay)) == (fabs(bx) >= fabs(by)) && ax * bx >= 0.0 && ay * by >= 0.0;
}

// The pieces, in order, into out[LQS_THIN_MAX]; returns the new count.
#define LQS_THIN_DEPTH 6
#define LQS_THIN_MAX (1 << LQS_THIN_DEPTH)
static int lqs_thin_split(const LqsSeg* s, int depth, LqsSeg* out, int n)
{
	const double bend = lqs_bend(s->x0 - 2.0 * s->cx + s->x1, s->y0 - 2.0 * s->cy + s->y1);
	if (depth == LQS_THIN_DEPTH || bend <= 2.0
	    || lqs_octants_meet(s->cx - s->x0, s->cy - s->y0, s->x1 - s->cx, s->y1 - s->cy))
	{
		// A piece may shrink to a point; it has no direction and draws nothing.
		if (s->x0 != s->x1 || s->y0 != s->y1) out[n++] = *s;
		return n;
	}
	LqsSeg a, b;
	lqs_halves(s, &a, &b);
	n = lqs_thin_split(&a, depth + 1, out, n);
	return lqs_thin_split(&b, depth + 1, out, n);
}

static void lqs_seg_thin(const LqsSeg* s, int W)
{
	LqsSeg piece[LQS_THIN_MAX];
	int n = 1;
	if (s->curve) n = lqs_thin_split(s, 0, piece, 0);
	else piece[0] = *s;
	double e[4] = { 0.0, 0.0, 0.0, 0.0 };
	for (int i = 0; i < n; i++)
	{
		const LqsSeg* g = &piece[i];
		const double dx = g->x1 - g->x0, dy = g->y1 - g->y0;
		double p[2], q[2];
		lqs_pen(W, dx, dy, p, q);
		const int swap = dx * (q[1] - p[1]) - dy * (q[0] - p[0]) < 0.0;   // p = left of travel
		const double* l = swap ? q : p;
		const double* r = swap ? p : q;
		const double a[2][2] = { { l[0], l[1] }, { l[0], l[1] } }, b[2][2] = { { r[0], r[1] }, { r[0], r[1] } };
		const double ca[2] = { g->cx + l[0], g->cy + l[1] }, cb[2] = { g->cx + r[0], g->cy + r[1] };
		lqs_piece(g, a, b, ca, cb, e, i == 0, i == n - 1);
	}
}

// The join at one corner. The leg that comes in ends at (x, y) and the one that leaves
// starts at (x2, y2): the same point unless the legs were snapped (lqs_snap). An arc is
// then centred on (x, y), and its sweep ends where the second leg's side is seen from
// there (672 snapped strokes of 1 and 2 px, Flash Player 32, HIGH).
static void lqs_join(double x, double y, double x2, double y2, const double din[4], const double dout[4], int W, int h, int join, double miter, int full)
{
	if (W <= 3)
	{
		double a0[2], b0[2], a1[2], b1[2];
		lqs_pen(W, din[0], din[1], a0, b0);
		lqs_pen(W, dout[0], dout[1], a1, b1);
		const double A[3][2] = { { x, y }, { x + a0[0], y + a0[1] }, { x + a1[0], y + a1[1] } };
		const double B[3][2] = { { x, y }, { x + b0[0], y + b0[1] }, { x + b1[0], y + b1[1] } };
		lqs_poly(A, 3);
		lqs_poly(B, 3);
		if (full && W == 2 && (a0[0] == 0.0) != (a1[0] == 0.0))
		{
			const double F[4][2] = { { x, y }, { x + a0[0], y + a0[1] }, { x + a0[0] + a1[0], y + a0[1] + a1[1] }, { x + a1[0], y + a1[1] } };
			const double K[4][2] = { { x, y }, { x + b0[0], y + b0[1] }, { x + b0[0] + b1[0], y + b0[1] + b1[1] }, { x + b1[0], y + b1[1] } };
			lqs_poly(F, 4);
			lqs_poly(K, 4);
		}
		return;
	}
	const double a0 = atan2(din[1], din[0]), a1 = atan2(dout[1], dout[0]);
	double turn = a1 - a0;
	while (turn > LQS_PI) turn -= 2.0 * LQS_PI;
	while (turn < -LQS_PI) turn += 2.0 * LQS_PI;
	const double o = turn > 0.0 ? 1.0 : -1.0;   // outer side = left of a turn to the right
	double A[2], B[2];
	lqs_side(din, h, A);
	lqs_side(dout, h, B);
	A[0] *= o; A[1] *= o; B[0] *= o; B[1] *= o;
	// Legs that were moved apart are joined round, whatever the stroke's joint style is
	// (regression/avm1_stroke_seam_caps, Flash Player 32).
	if (x != x2 || y != y2) join = 0;
	// The inner side of the outline runs straight from the one leg to the other.
	const int w = o > 0.0 ? 1 : -1;
	lqs_line(x - A[0], y - A[1], x2 - B[0], y2 - B[1], -w);
	if (fabs(turn) < 1e-9)
	{
		lqs_line(x + A[0], y + A[1], x2 + B[0], y2 + B[1], w);
		return;
	}
	double sweep = o * (atan2(y2 + B[1] - y, x2 + B[0] - x) - atan2(A[1], A[0]));
	while (sweep < -1e-9) sweep += 2.0 * LQS_PI;
	const double gx = x + A[0] - x2 - B[0], gy = y + A[1] - y2 - B[1];
	if (join == 0 && gx * gx + gy * gy > 16.0 && sweep > 1e-9 && sweep < 1.5 * LQS_PI)
	{
		// One arc per 45 degrees begun, the sweep in WHOLE degrees: 45.61 is still one
		// arc, 46.09 is two.
		const int m = ((int) (sweep * (180.0 / LQS_PI) + 1e-6) + 44) / 45;
		const double p0[2] = { x + A[0], y + A[1] }, p1[2] = { x2 + B[0], y2 + B[1] };
		lqs_fan(x, y, h, A, p0, p1, o * sweep, m < 1 ? 1 : m);
		return;
	}
	double tx = x + A[0], ty = y + A[1];
	const double ch = cos(0.5 * turn);
	if (join == 2 && ch > 1e-6 && 1.0 / ch <= miter && fabs(turn) > 1e-6)
	{
		// The tip: where the two moved legs meet, half up.
		const double det = din[0] * dout[1] - din[1] * dout[0];
		const double t = ((B[0] - A[0]) * dout[1] - (B[1] - A[1]) * dout[0]) / det;
		const double mx = x + lqs_rhu(A[0] + t * din[0]), my = y + lqs_rhu(A[1] + t * din[1]);
		lqs_line(tx, ty, mx, my, w);
		tx = mx; ty = my;
	}
	lqs_line(tx, ty, x2 + B[0], y2 + B[1], w);
}

static void lqs_cap(double x, double y, const double d[4], int h, int cap, int start)
{
	double A[2], B[2];
	lqs_side(d, h, A);
	if (start) { A[0] = -A[0]; A[1] = -A[1]; }
	B[0] = -A[0]; B[1] = -A[1];
	if (cap == 2)
	{
		// Out by T turned a quarter: a square of whole-px corners.
		const double P[4][2] = { { x + A[0], y + A[1] }, { x + A[0] - A[1], y + A[1] + A[0] },
		                         { x + B[0] - A[1], y + B[1] + A[0] }, { x + B[0], y + B[1] } };
		for (int i = 0; i < 3; i++) lqs_line(P[i][0], P[i][1], P[i + 1][0], P[i + 1][1], 1);
		return;
	}
	if (cap == 1 || A[0] * A[0] + A[1] * A[1] <= 4.0)   // ends at most 4 px apart: flat
	{
		lqs_line(x + A[0], y + A[1], x + B[0], y + B[1], 1);
		return;
	}
	const double p0[2] = { x + A[0], y + A[1] }, p1[2] = { x + B[0], y + B[1] };
	lqs_fan(x, y, h, A, p0, p1, LQS_PI, 4);
}

// Flash's snapped strokes at HIGH (see stroke_snap_centre), in quarter px: a leg
// that is exactly horizontal or vertical once its ends are rounded moves sideways
// until its band covers whole px, and the join or the caps close the gap this
// leaves. pixelHinting moves every point of the path instead, along both axes and
// under any matrix.
static int lqs_snap = 0;       // W, 0 = no snap
static int lqs_snap_pts = 0;   // pixelHinting
static double lqs_band(double e)
{
	return 4.0 * floor((e - 2.0 * lqs_snap + 2.0) / 4.0) + 2.0 * lqs_snap;
}

// The stroke of one path (edges in path_data commands, start point x0 / y0 in
// local twips; moves start further contours) at W device px. 0 = out of range
// or nothing left after rounding.
static int lqs_stroke(const float (*path)[3], u32 n, double x0, double y0, int W, u32 style,
                      const double k[6])
{
	#define LQS_ST(px, py, X, Y) do { \
		X = k[0] * (px) + k[1] * (py) + k[2]; Y = k[3] * (px) + k[4] * (py) + k[5]; \
		if (!(fabs(X) < 1.0e6) || !(fabs(Y) < 1.0e6)) return 0; \
		X = lqs_pt(X, k[2], lqs_stage_o[0]); Y = lqs_pt(Y, k[5], lqs_stage_o[1]); \
		ux = X; uy = Y; \
		if (lqs_snap_pts) { X = lqs_band(X); Y = lqs_band(Y); } } while (0)
	#define LQS_JN(X, Y, a, b, ...) lqs_join(X + a[0], Y + a[1], X + b[0], Y + b[1], __VA_ARGS__)
	const int h = W / 2, join = (int) ((style >> 4) & 3u);
	const double miter = (double) (style >> 16) / 256.0;
	double x, y, cx = 0.0, cy = 0.0, first[4] = { 0 }, prev[4] = { 0 }, sx, sy;
	double ux, uy;   // the last point before pixelHinting moved it
	double lx = x0, ly = y0;
	double o0[2] = { 0.0, 0.0 }, of[2] = { 0.0, 0.0 };   // where the snap moved the last leg and the first one
	int have = 0, any = 0;
	// The range of a timeline stroke also holds the style records that follow it:
	// a new style table (6) and its first styles (1, 1.5) and move
	// (from_shumway/gradientTransform). They are not part of the stroke.
	for (u32 i = 0; i < n; i++)
	{
		const float c = path[i][0];
		if (c != 0.0f && c != 1.0f && c != 1.5f && c != 6.0f) continue;
		for (u32 j = i + 1; j < n; j++)
			if (path[j][0] == 2.0f || path[j][0] == 3.0f || path[j][0] == 4.0f) return 0;
		n = i;
	}
	LQS_ST(x0, y0, x, y);
	sx = x; sy = y;
	for (u32 i = 0; i <= n; i++)
	{
		const float cmd = i < n ? path[i][0] : 5.0f;
		if (cmd == 5.0f)
		{
			// The contour ends.
			if (have && lx == x0 && ly == y0 && o0[0] == of[0] && o0[1] == of[1]) LQS_JN(sx, sy, o0, of, prev, first, W, h, join, miter, (style & LQS_FULL_JOIN) != 0);
			else if (have && W >= 4)
			{
				lqs_cap(sx + of[0], sy + of[1], first, h, style & 3u, 1);
				lqs_cap(x + o0[0], y + o0[1], prev, h, (style >> 2) & 3u, 0);
			}
			have = 0;
			if (i == n) break;
			x0 = lx = path[i][1]; y0 = ly = path[i][2];
			LQS_ST(x0, y0, x, y);
			sx = x; sy = y;
			continue;
		}
		if (cmd != 2.0f && cmd != 3.0f && cmd != 4.0f) return 0;
		double nx, ny;
		const double ox = ux, oy = uy;
		LQS_ST(path[i][1], path[i][2], nx, ny);
		if (cmd == 3.0f) { cx = nx; cy = ny; continue; }
		double o1[2] = { 0.0, 0.0 };
		if (lqs_snap && cmd == 2.0f && (x == nx) != (y == ny) && fabs(nx - x) + fabs(ny - y) > 12.0)
		{
			// Exactly horizontal or vertical: the band goes to whole px.
			if (x == nx) o1[0] = lqs_band(x) - x;
			else if (y == ny) o1[1] = lqs_band(y) - y;
		}
		lx = path[i][1]; ly = path[i][2];
		LqsSeg s = { x + o1[0], y + o1[1], cx, cy, nx + o1[0], ny + o1[1], cmd == 4.0f, 0, 0.0, 0.0 };
		if (s.curve && ((cx == x && cy == y) || (cx == nx && cy == ny))) s.curve = 0;
		if (x == nx && y == ny && !s.curve) continue;
		if (!s.curve)
		{
			// The midpoint (lqs_dirs) is a point of its own. pixelHinting finds it first
			// and then moves it (Flash Player 32, regression/avm1_turned_widths_high,
			// lower half). A band that goes to whole px leaves it behind, so a short leg
			// moved by half a px points a little to the side, and the arcs of its caps
			// and joins start 1/4 px off (regression/avm1_stroke_join_cap_snap).
			s.mid = 1;
			s.mx = floor(0.5 * (ox + ux));
			s.my = floor(0.5 * (oy + uy));
			if (lqs_snap_pts) { s.mx = lqs_band(s.mx); s.my = lqs_band(s.my); }
		}
		double d0[4], d1[4];
		lqs_dirs(&s, d0, d1);
		if (W >= 4)
		{
			double e[4] = { 0.0, 0.0, 0.0, 0.0 };
			lqs_seg_thick(&s, h, 0, e, d0, d1, -1);
		}
		if (have)
		{
			if (W != 1 || join != 2) LQS_JN(x, y, o0, o1, prev, d0, W, h, join, miter, (style & LQS_FULL_JOIN) != 0);
		}
		else { memcpy(first, d0, sizeof(first)); memcpy(of, o1, sizeof(of)); }
		if (W <= 3) lqs_seg_thin(&s, W);
		memcpy(prev, d1, sizeof(prev));
		memcpy(o0, o1, sizeof(o0));
		have = any = 1;
		x = nx; y = ny;
	}
	#undef LQS_JN
	#undef LQS_ST
	return any;
}

static int stroke_device_affine(const WebGPURenderContext* ctx, u32 transform_id,
                                double k[7], double* out_scale);

// The drawing-API path the next draw holds (render_webgpu_lowq_*_path).
static struct { const float (*path)[3]; u32 n, vertex_count, flags, style; int stroke, nonzero; double decl; } g_lowq_next;

// A uniform perspective divisor (AVM2 z without a tilt), which
// stroke_device_affine does not carry: leave those triangles alone.
static int lowq_scan_divided(u32 transform_id)
{
	const float w = hairline_xform[(size_t) transform_id * 16 + 15];
	return w != 1.0f && w != 0.0f;
}

#if MSAA_SAMPLES == 1
// Takes the blit snap of a cached / filtered entry (tag.c cab_tie_exempt) off
// the translation of k: Flash rounds the path points where they were BEFORE the
// snap (visual/cache_as_bitmap/scroll_rect: a stroke centre at 329, not at the
// snapped 329.5). The spans are drawn back through the snapped k.
static void lowq_cab_unsnap(const WebGPURenderContext* ctx, u32 transform_id, double k[7])
{
	const float z = fabsf(hairline_xform[(size_t) transform_id * 16 + 10]);
	if (z < 3.5f) return;
	const int v = (int) (z - 4.0f);
	const double dx = (v / 1024 - 512) / 8.0, dy = (v % 1024 - 512) / 8.0;
	const float* p = hairline_stage;
	k[2] -= 0.5 * (double) ctx->width * ((double) p[0] * dx + (double) p[4] * dy);
	k[5] += 0.5 * (double) ctx->height * ((double) p[1] * dx + (double) p[5] * dy);
}

// Flash rasterises a filtered object into its own bitmap, and two parts of the
// raster depend on that bitmap, not on the stage:
//   - a span end that ties goes to the even column of the BITMAP, whose left edge
//     is an odd number of px from the object's rounded translation. Only the
//     parity shows (origins of -1, 1, 3, 21 and 257 px give the same pixels). Odd
//     in all eight rows tried, the object's left edge at 0 or at -0.5 px, blurs of
//     5 to 50 px. No row shows a parity in y;
//   - the bitmap is one band: a curve is not entered again at the stage's 16
//     strips (with strips: 456 and 483 wrong px for 245).
// Flash Player 32 LOW, wrong px with an even and an odd origin:
// visual/filters/drop_shadow_angles 1,168 and 245, bevel 4,541 and 2,380,
// from_shumway/acid/acid-filter 8 and 0.
static FilterSurface g_filter_surface;   // on = 0: the stage's own frame

// The bitmap of a cached or filtered object is as large as the object's bounds
// under its matrix, both ends rounded to whole px and included, a tie outward.
// An outline that Flash widens past them is cut there: 20 px under 0.7 x 0.3
// is 10 px wide in x and in y, but the bounds reach only 3 px out in y
// (regression/lowq_scaled_strokes, Flash Player 32, cached and blurred, three
// window sizes). The matrix is the one BEFORE the blit snap: the red outline of
// visual/filters/blur_scales_with_screen, at 69.5 px, starts at round(61.27), not
// at round(61.77). Whole device px, x1 / y1 excluded.
static LowqBox g_lowq_box;   // on = 0: not in such a bitmap

static LowqBox lowq_box_px(double x0, double y0, double x1, double y1)
{
	LowqBox b = { 0, 0, 0, 0, 0 };
	const double e = 0.5 + 1.0 / 1024.0;   // float matrices blur a tie
	if (!(fabs(x0) < 1.0e6 && fabs(y0) < 1.0e6 && fabs(x1) < 1.0e6 && fabs(y1) < 1.0e6)) return b;
	b.on = 1;
	b.x0 = (int) ceil((x0 < x1 ? x0 : x1) - e); b.x1 = (int) floor((x0 < x1 ? x1 : x0) + e) + 1;
	b.y0 = (int) ceil((y0 < y1 ? y0 : y1) - e); b.y1 = (int) floor((y0 < y1 ? y1 : y0) + e) + 1;
	return b;
}

// Cuts the clip of the stroke about to be scanned (after lowq_scan_begin).
static void lowq_box_clip(void)
{
	if (!g_lowq_box.on) return;
	const int ox = g_filter_surface.on ? g_filter_surface.x : 0, oy = g_filter_surface.on ? g_filter_surface.y : 0;
	if (lqs_x0 < g_lowq_box.x0 - ox) lqs_x0 = g_lowq_box.x0 - ox;
	if (lqs_x1 > g_lowq_box.x1 - ox) lqs_x1 = g_lowq_box.x1 - ox;
	if (lqs_y0 < g_lowq_box.y0 - oy) lqs_y0 = g_lowq_box.y0 - oy;
	if (lqs_y1 > g_lowq_box.y1 - oy) lqs_y1 = g_lowq_box.y1 - oy;
	if (lqs_x1 < lqs_x0) lqs_x1 = lqs_x0;
	if (lqs_y1 < lqs_y0) lqs_y1 = lqs_y0;
}
#endif

LowqBox render_webgpu_lowq_box(LowqBox b)
{
#if MSAA_SAMPLES == 1
	const LowqBox old = g_lowq_box;
	g_lowq_box = b;
	return old;
#else
	return b;
#endif
}

LowqBox render_webgpu_lowq_box_world(const WebGPURenderContext* ctx, const double b[4])
{
#if MSAA_SAMPLES == 1
	if (ctx != NULL && ctx->renderer_ok)
	{
		const float* p = hairline_stage;
		const double W = 0.5 * (double) ctx->width, H = 0.5 * (double) ctx->height;
		return lowq_box_px(W * (p[0] * b[0] + p[12] + 1.0), H * (1.0 - (p[5] * b[2] + p[13])),
		                   W * (p[0] * b[1] + p[12] + 1.0), H * (1.0 - (p[5] * b[3] + p[13])));
	}
#else
	(void) ctx; (void) b;
#endif
	const LowqBox none = { 0, 0, 0, 0, 0 };
	return none;
}

FilterSurface render_webgpu_filter_surface(FilterSurface s)
{
#if MSAA_SAMPLES == 1
	const FilterSurface old = g_filter_surface;
	g_filter_surface = s;
	return old;
#else
	return s;
#endif
}

FilterSurface render_webgpu_filter_surface_at(double x, double y)
{
	FilterSurface s = { 0, 0, 0 };
#if MSAA_SAMPLES == 1
	if (fabs(x) < 1.0e6 && fabs(y) < 1.0e6)
	{
		s.on = 1; s.x = (int) lqs_rhe(x) - 1; s.y = (int) lqs_rhe(y);
	}
#else
	(void) x; (void) y;
#endif
	return s;
}

FilterSurface render_webgpu_filter_surface_slot(const WebGPURenderContext* ctx, u32 transform_id)
{
#if MSAA_SAMPLES == 1
	double k[7];
	if (ctx != NULL && ctx->renderer_ok && stroke_device_affine(ctx, transform_id, k, NULL))
		return render_webgpu_filter_surface_at(k[2], k[5]);
#else
	(void) ctx; (void) transform_id;
#endif
	const FilterSurface none = { 0, 0, 0 };
	return none;
}

#if MSAA_SAMPLES == 1
// Moves the raster affine k and the drawn affine kd into the surface's frame.
static void lowq_surface_frame(double k[7], double kd[7])
{
	if (!g_filter_surface.on) return;
	k[2] -= g_filter_surface.x; kd[2] -= g_filter_surface.x;
	k[5] -= g_filter_surface.y; kd[5] -= g_filter_surface.y;
}

// Style bits of scanned vertices: 0x1000 = already on Flash's pixels, 0x40000 =
// painted into a filter surface (LOWQ_PREMUL_VS).
static u32 lowq_scan_style(void)
{
	return 0x1000u | (g_filter_surface.on ? 0x40000u : 0u);
}

// Flash draws a cacheAsBitmap object into its own bitmap, which is one band, not
// the stage's 16 strips: the disc of regression/cached_button_low is exact
// without them, 4 px off with. lqs_cached > 0 in a cached AVM2 subtree
// or root AVM1 entry (render_webgpu_hq_cached); a nested AVM1 one is marked in its
// matrices (tag.c cab_snap_in_place, m[11]).
static int lqs_cached = 0;
static int lqs_one_band = 0;   // for the draw being scanned

static void lowq_scan_band(u32 transform_id)
{
	lqs_one_band = lqs_cached > 0 || hairline_xform[(size_t) transform_id * 16 + 11] == 1.0f;
}

// Empties the crossing list and sets the clip.
static void lowq_scan_begin(const WebGPURenderContext* ctx)
{
	lqs_cross_n = 0;
	lqs_fail = 0;
	// A blend / filter layer may show parts outside the stage: keep a margin.
	lqs_x0 = -(int) ctx->width; lqs_x1 = 2 * (int) ctx->width;
	lqs_y0 = -(int) ctx->height; lqs_y1 = 2 * (int) ctx->height;
	lqs_high = 0;
	// 200 px: at most 6 strips fit avm1_child_shapes_low and avm2_child_shapes_low, 4 as well
	// as any. 240 px and more: 16. Nothing measured lies between.
	lqs_strip = lqs_one_band ? 0 : (int) ctx->height / 16;
	if (g_filter_surface.on)
	{
		lqs_x0 -= g_filter_surface.x; lqs_x1 -= g_filter_surface.x;
		lqs_y0 -= g_filter_surface.y; lqs_y1 -= g_filter_surface.y;
		lqs_strip = 0;
	}
}

// Scan-converts one fill into lqs_span (appending). 0 = keep the triangles.
static int lowq_scan_fill(WebGPURenderContext* ctx, const float (*path)[3], u32 n,
                          int layer, u32 id, int nonzero, const double k[7])
{
	lowq_scan_begin(ctx);
	return lqs_path(path, n, layer, id, k) && lqs_fill(nonzero);
}

// Writes rects [a, b) of lqs_span as triangles in local space.
static void lowq_scan_verts(u32* dst, size_t a, size_t b, const double k[7], u32 sx, u32 sy)
{
	const double det = k[0] * k[4] - k[1] * k[3];
	for (size_t i = a; i < b; i++)
	{
		const LowqSpan* s = &lqs_span[i];
		for (int j = 0; j < 6; j++)
		{
			const int right = (j == 1 || j == 2 || j == 4), low = (j == 2 || j == 4 || j == 5);
			const double X = (right ? s->x1 : s->x0) - k[2], Y = (low ? s->y1 : s->y0) - k[5];
			union { float f; u32 u; } vx, vy;
			vx.f = (float) (( k[4] * X - k[1] * Y) / det);
			vy.f = (float) ((-k[3] * X + k[0] * Y) / det);
			*dst++ = vx.u; *dst++ = vy.u; *dst++ = sx | (u32) s->lost << 20; *dst++ = sy;
		}
	}
}
#endif

#if MSAA_SAMPLES == 1 || HIGH_SCAN
static int lowq_scan_on(void)
{
	static int on = -1;
	if (on < 0) on = lowq_scan_opt("SWF_LOWQ_SCAN", 1);
	return on;
}
#endif
// Device width in px of a scaled stroke. Flash works it out in whole quarter px:
// the declared width along x and along y of v = M*(1,1), the length of that, and
// that over sqrt(2), each rounded. 8 px turned by diag(1,2) * 45 degrees is 17.75
// px, not 17.889; 3 px turned by 30 degrees is 2.75 px (Flash Player 32,
// regression/avm1_turned_widths_high). A uniform upright scale is not changed.
// At LOW the unit is the whole px (grid 1, else 4): 20 px under 0.8234 x 1.1114
// is 16 and 22, so 27, so 19 px, drawn 18 wide, where 19.56 uniform is drawn 20
// (regression/lowq_scaled_strokes, three window sizes).
static double stroke_scaled_px(double decl_twips, const double k[7], int grid)
{
	const double half = grid == 1 ? 0.5 + 1.0 / 1024.0 : 0.5;   // 5.5 px is 6, also as 5.4999999
	const double x = floor(fabs(grid * decl_twips * (k[0] + k[1])) + half);
	const double y = floor(fabs(grid * decl_twips * (k[3] + k[4])) + half);
	return floor(floor(sqrt(x * x + y * y) + 0.5) * sqrt(0.5) + 0.5) / grid;
}
#define STROKE_PX_GRID (MSAA_SAMPLES == 1 ? 1 : 4)   // of the stage's own scan

// Device width of timeline stroke run r in px (as hairline_restage).
static double lowq_scan_run_width(u32 r, const double k[7], double scale)
{
	const u32 rf = hairline_run_flags ? hairline_run_flags[r] : 0;
	const int no_scale = (rf & 6u) == 6u;
	double s = no_scale ? k[6] : scale;
	if (hairline_flash_width && (rf & 6u) == 0) return stroke_scaled_px((double) hairline_runs[r][3], k, STROKE_PX_GRID);
	if (hairline_flash_width && !no_scale)
	{
		if (rf & 4u) s = stroke_noscale_axis(20.0 * (k[0] + k[1]));
		else if (rf & 2u) s = stroke_noscale_axis(20.0 * (k[3] + k[4]));
	}
	return (double) hairline_runs[r][3] * s / 20.0;
}

#if MSAA_SAMPLES == 1 || HIGH_SCAN
static int lowq_scan_stroke_on(void)
{
	static int on = -1;
	if (on < 0) on = lowq_scan_opt("SWF_LOWQ_SCAN_STROKE", 1);
	return on;
}
#endif

#if MSAA_SAMPLES == 1
typedef struct { size_t vs, vn, a, b; } LowqItem;   // vertex run -> spans [a, b)

// render_webgpu_draw_shape's pass: replaces the fill and stroke runs of a
// TIMELINE draw. `offset` is the static range, `*src` the range that would be
// drawn (the hairline pass's copy, or `offset` itself); updated in place.
static void lowq_scan_restage(WebGPURenderContext* ctx, size_t offset, size_t* src,
                              size_t* num_verts, u32 transform_id)
{
#ifdef SCAN_TABLES
	if (!lowq_scan_on() || scan_fills == NULL) return;
	const size_t nv = *num_verts, end = offset + nv;
	u32 f0 = 0, hi = scan_fill_n;
	while (f0 < hi)
	{
		const u32 mid = f0 + (hi - f0) / 2;
		if (scan_fills[mid][0] < offset) f0 = mid + 1;
		else hi = mid;
	}
	u32 f1 = f0;
	while (f1 < scan_fill_n && scan_fills[f1][0] + scan_fills[f1][1] <= end) f1++;
	const int strokes = lowq_scan_stroke_on() && hairline_run_n != 0 && scan_stroke_paths != NULL;
	u32 s0 = 0, s1 = 0;
	if (strokes)
	{
		hi = hairline_run_n;
		while (s0 < hi)
		{
			const u32 mid = s0 + (hi - s0) / 2;
			if (hairline_runs[mid][0] < offset) s0 = mid + 1;
			else hi = mid;
		}
		s1 = s0;
		while (s1 < hairline_run_n && hairline_runs[s1][0] + hairline_runs[s1][1] <= end) s1++;
	}
	const size_t cap = (size_t) (f1 - f0) + (s1 - s0);
	if (cap == 0) return;
	double k[7], scale = 0.0;
	if (!stroke_device_affine(ctx, transform_id, k, &scale) || lowq_scan_divided(transform_id)) return;
	if (!(fabs(k[0] * k[4] - k[1] * k[3]) > 1e-12)) return;
	double kd[7];   // the drawn affine; k = the one Flash rasterises in
	memcpy(kd, k, sizeof(kd));
	lowq_cab_unsnap(ctx, transform_id, k);
	lowq_surface_frame(k, kd);
	lowq_scan_band(transform_id);

	// Scan every run first: the vertex count decides whether it fits.
	LowqItem* it = (LowqItem*) malloc(cap * sizeof(LowqItem));
	if (it == NULL) return;
	size_t m = 0, out_n = nv;
	lqs_span_n = 0;
	for (u32 f = f0, s = s0; f < f1 || s < s1;)
	{
		LowqItem e;
		e.a = lqs_span_n;
		int ok;
		if (f < f1 && (s >= s1 || scan_fills[f][0] < hairline_runs[s][0]))
		{
			const u32* d = scan_fills[f++];
			e.vs = d[0]; e.vn = d[1];
			ok = lowq_scan_fill(ctx, scan_paths + d[2], d[3], (int) (d[4] >> 16),
			                    d[4] & 0xFFFFu, (int) d[5], k);
		}
		else
		{
			const u32* d = scan_stroke_paths[s];
			e.vs = hairline_runs[s][0]; e.vn = hairline_runs[s][1];
			const double w_px = lowq_scan_run_width(s, k, scale);
			int W = ((int) floor(4.0 * w_px + 0.5) + 2) / 4;
			if (W < 1) W = 1;
			union { float f; u32 u; } x, y;
			x.u = d[2]; y.u = d[3];
			lowq_scan_begin(ctx);
			lowq_box_clip();
			ok = lqs_stroke(scan_paths + d[0], d[1], x.f, y.f, W, d[4], k) && lqs_fill(1);
			s++;
		}
		if (!ok) continue;
		e.b = lqs_span_n;
		out_n = out_n - e.vn + 6 * (e.b - e.a);
		it[m++] = e;
	}
	u32* verts = NULL;
	const u32* from = (const u32*) ctx->shape_data + offset * 4;
	if (*src != offset)
		from = ctx->dyn_vtx_staging != NULL ? ctx->dyn_vtx_staging + (*src - ctx->dynamic_vertex_base) * 4 : NULL;
	if (m != 0 && from != NULL && dyn_vtx_room(ctx, out_n))
		verts = (u32*) malloc((out_n ? out_n : 1) * 4 * sizeof(u32));
	if (verts == NULL) { free(it); return; }

	size_t at = 0, o = 0;   // read / write position, vertices
	for (size_t i = 0; i < m; i++)
	{
		const size_t rs = it[i].vs - offset;
		memcpy(verts + o * 4, from + at * 4, (rs - at) * 4 * sizeof(u32));
		o += rs - at;
		lowq_scan_verts(verts + o * 4, it[i].a, it[i].b, kd, from[rs * 4 + 2] | lowq_scan_style(), from[rs * 4 + 3]);
		o += 6 * (it[i].b - it[i].a);
		at = rs + it[i].vn;
	}
	memcpy(verts + o * 4, from + at * 4, (nv - at) * 4 * sizeof(u32));
	o += nv - at;
	const u32 vert_base = ctx->dynamic_vertex_base + ctx->dynamic_vertex_used;
	ctx->dynamic_vertex_used += (u32) o;
	if (o != 0) stage_dyn_verts(ctx, vert_base, verts, (u32) o);
	*src = vert_base;
	*num_verts = o;
	free(verts);
	free(it);
#else
	(void) ctx; (void) offset; (void) src; (void) num_verts; (void) transform_id;
#endif
}
#endif

#if MSAA_SAMPLES == 1 || HIGH_SCAN
// "Advanced" (FlashType) text, the same at LOW and at HIGH (Flash Player 32,
// regression/avm2_text_high and _low: equal in every channel). Flash does not alias it: each pixel gets a
// level from the distance d (device px, inside > 0) between its centre and the
// glyph's outline: floor(255 (d - lo) / (hi - lo)) of 256, in 0 .. 255.
// lo and hi hang on the size, on the font and on the colour of the text: rendering/font_ramps.h.
//
// The ramp as {level at the outline, levels per px}. thickness and sharpness move
// its ends as the SWF specification says, in 1/10000 em.
static void lqa_ramp(int ramp, int light, double em, double thickness, double sharpness, double out[2])
{
	const FontRampTable* t = &font_ramps[ramp][light];
	const FontRampNode* q = t->at;
	const double pt = 0.75 * em;
	int i = 0;
	while (i < t->n - 2 && pt >= q[i + 1].pt) i++;
	const double f = fmin(fmax((pt - q[i].pt) / (q[i + 1].pt - q[i].pt), 0.0), 1.0), u = em * 1.0e-4;
	const double lo = q[i].lo + f * (q[i + 1].lo - q[i].lo) + u * (0.5 * sharpness - thickness);
	const double hi = q[i].hi + f * (q[i + 1].hi - q[i].hi) - u * (0.5 * sharpness + thickness);
	out[1] = 255.0 / fmax(hi - lo, 1.0e-3);
	out[0] = -lo * out[1];
}
static int lqa_light = 0;   // the text at hand is light
static float (*lqa_cx)[20] = NULL;   // the colour transforms written in this run; NaN = none
static size_t lqa_cx_n = 0;
static void lqa_note_cxform(u32 slot, const float* cx)
{
	if (slot >= lqa_cx_n)
	{
		const size_t n = ((size_t) slot + 1) * 2;
		float (*p)[20] = (float (*)[20]) realloc(lqa_cx, n * sizeof(*p));
		if (p == NULL) return;
		for (size_t i = lqa_cx_n; i < n; i++) p[i][0] = NAN;
		lqa_cx = p;
		lqa_cx_n = n;
	}
	memcpy(lqa_cx[slot], cx, sizeof(*lqa_cx));
}
// Whether text of the style words sx, sy is light, by its colour after the colour transform.
static int lqa_light_paint(const WebGPURenderContext* ctx, u32 sx, u32 sy, u32 cxform_id)
{
	const u32 id = sy & 0xFFFFu;
	const float* c = (sx & 0xFFu) != 0 ? NULL
	               : id < ctx->dynamic_color_base
	               ? (ctx->color_data != NULL && ((size_t) id + 1) * 16 <= ctx->color_data_size ? (const float*) ctx->color_data + (size_t) id * 4 : NULL)
	               : ctx->dyn_color_staging != NULL && id - ctx->dynamic_color_base < MAX_DYNAMIC_RECTS
	               ? ctx->dyn_color_staging + (size_t) (id - ctx->dynamic_color_base) * 4 : NULL;
	const float* m = cxform_id < lqa_cx_n && !isnan(lqa_cx[cxform_id][0]) ? lqa_cx[cxform_id]
	               : ctx->cxform_data != NULL && ((size_t) cxform_id + 1) * 80 <= ctx->cxform_data_size
	               ? (const float*) ctx->cxform_data + (size_t) cxform_id * 20 : NULL;
	if (c == NULL || m == NULL) return 0;
	double o[4];
	for (int i = 0; i < 4; i++)
		o[i] = fmin(fmax((double) m[i] * c[0] + m[4 + i] * c[1] + m[8 + i] * c[2] + m[12 + i] * c[3] + m[16 + i], 0.0), 1.0);
	for (int i = 0; i < 3; i++) o[i] = floor(o[i] * 255.0 + 0.01) * o[3];
	return font_ramp_light(o[0], o[1], o[2]);
}
// Past this em size, px, the text is aliased like any other. A field's limit is above 144 px (regression/
// avm2_advanced_hints) and below 150 (session 33, w7-align-zones, avm2_zone_big: a field of 100 px at 1.4 and 1.5).
// Static text is still "advanced" at 190 px, the largest seen (avm1_zone_static, avm2_zone_static); 255 is the limit
// Adobe's documentation names, not measured.
#define LQA_MAX_EM(adv) ((int) (adv)[1] & 16 ? 145.0 : 255.0)
typedef struct { double x0, y0, x1, y1; } LqaSeg;
static LqaSeg* lqa_seg = NULL;
static size_t lqa_seg_n = 0, lqa_seg_cap = 0;

static int lqa_line(double x0, double y0, double x1, double y1)
{
	if (lqa_seg_n == lqa_seg_cap)
	{
		const size_t cap = lqa_seg_cap ? lqa_seg_cap * 2 : 1024;
		LqaSeg* p = (LqaSeg*) realloc(lqa_seg, cap * sizeof(LqaSeg));
		if (p == NULL) return 0;
		lqa_seg = p;
		lqa_seg_cap = cap;
	}
	const LqaSeg g = { x0, y0, x1, y1 };
	lqa_seg[lqa_seg_n++] = g;
	return 1;
}

// The glyph's outline in device px, moved by (dx, dy). Flash draws a curve as the fewest chords of equal parameter
// steps that all stay within .1 px of it: n for a curve n^2 / 10 px high over its chord (FP32, 288 curves of an "o" at 8 to
// 48 px in session 33's w7-align-zones/avm2_zone_sizes: 1 chord to .098, 2 from .103 to .392, 3 from .405 to .899, 4 from .902).
static int lqa_outline(const float (*path)[3], u32 n, const double k[7], double dx, double dy)
{
	double x = 0.0, y = 0.0, sx = 0.0, sy = 0.0, cx = 0.0, cy = 0.0;
	int ok = 1;
	lqa_seg_n = 0;
	for (u32 i = 0; i < n && ok; i++)
	{
		const float cmd = path[i][0];
		const double nx = k[0] * path[i][1] + k[1] * path[i][2] + k[2] + dx;
		const double ny = k[3] * path[i][1] + k[4] * path[i][2] + k[5] + dy;
		if (!(fabs(nx) < 1.0e6) || !(fabs(ny) < 1.0e6)) return 0;
		if (cmd == 3.0f) { cx = nx; cy = ny; continue; }
		if (cmd == 5.0f)
		{
			if (x != sx || y != sy) ok = lqa_line(x, y, sx, sy);
			sx = nx; sy = ny;
		}
		else if (cmd == 2.0f) ok = lqa_line(x, y, nx, ny);
		else if (cmd == 4.0f)
		{
			double px = x, py = y;
			const int m = (int) fmin(fmax(ceil(sqrt(2.5 * hypot(x - 2.0 * cx + nx, y - 2.0 * cy + ny))), 1.0), 64.0);
			for (int j = 1; j <= m && ok; j++)
			{
				const double t = (double) j / m, u = 1.0 - t;
				const double qx = u * u * x + 2.0 * u * t * cx + t * t * nx, qy = u * u * y + 2.0 * u * t * cy + t * t * ny;
				ok = lqa_line(px, py, qx, qy);
				px = qx; py = qy;
			}
		}
		else return 0;
		x = nx; y = ny;
	}
	return ok && (x == sx && y == sy ? 1 : lqa_line(x, y, sx, sy));
}

static int lqa_span(int x0, int x1, int y, int level)
{
	if (lqs_span_n == lqs_span_cap)
	{
		const size_t cap = lqs_span_cap ? lqs_span_cap * 2 : 1024;
		LowqSpan* p = (LowqSpan*) realloc(lqs_span, cap * sizeof(LowqSpan));
		if (p == NULL) return 0;
		lqs_span = p;
		lqs_span_cap = cap;
	}
	const LowqSpan s = { x0, y, x1, y + 1, 256 - level };
	lqs_span[lqs_span_n++] = s;
	return 1;
}

// One glyph, appended to lqs_span: runs of pixels of one level. The clip
// (lqs_x0 ..) is set, in px.
static int lowq_scan_advanced(WebGPURenderContext* ctx, const float (*path)[3], u32 n, const double k[7], double dx, double dy, const double level_of[2])
{
	if (!lqa_outline(path, n, k, dx, dy)) return 0;
	if (lqa_seg_n == 0) return 1;
	// Past this distance, px, a level is 0 or 254.
	const double reach = fmax(fabs(level_of[0]), fabs(255.0 - level_of[0])) / level_of[1], edge = ceil(reach);
	double bx0 = 1e9, by0 = 1e9, bx1 = -1e9, by1 = -1e9;
	for (size_t i = 0; i < lqa_seg_n; i++)
	{
		const LqaSeg* g = &lqa_seg[i];
		bx0 = fmin(bx0, fmin(g->x0, g->x1)); bx1 = fmax(bx1, fmax(g->x0, g->x1));
		by0 = fmin(by0, fmin(g->y0, g->y1)); by1 = fmax(by1, fmax(g->y0, g->y1));
	}
	const int X0 = (int) fmax(floor(bx0) - edge, lqs_x0), X1 = (int) fmin(ceil(bx1) + edge, lqs_x1);
	const int Y0 = (int) fmax(floor(by0) - edge, lqs_y0), Y1 = (int) fmin(ceil(by1) + edge, lqs_y1);
	if (X1 <= X0 || Y1 <= Y0) return 1;
	const size_t w = (size_t) (X1 - X0), h = (size_t) (Y1 - Y0);
	float* dist = (float*) malloc(w * h * sizeof(float));      // squared
	int* wind = (int*) calloc(w * h, sizeof(int));             // winding steps along x
	if (dist == NULL || wind == NULL) { free(dist); free(wind); return 0; }
	for (size_t i = 0; i < w * h; i++) dist[i] = (float) (reach * reach);
	for (size_t i = 0; i < lqa_seg_n; i++)
	{
		const LqaSeg* g = &lqa_seg[i];
		const double vx = g->x1 - g->x0, vy = g->y1 - g->y0, len = vx * vx + vy * vy;
		const int c0 = (int) fmax(ceil(fmin(g->x0, g->x1) - reach - 0.5), X0), c1 = (int) fmin(floor(fmax(g->x0, g->x1) + reach - 0.5), X1 - 1);
		const int r0 = (int) fmax(ceil(fmin(g->y0, g->y1) - reach - 0.5), Y0), r1 = (int) fmin(floor(fmax(g->y0, g->y1) + reach - 0.5), Y1 - 1);
		for (int r = r0; r <= r1; r++)
		{
			const double py = r + 0.5 - g->y0;
			for (int c = c0; c <= c1; c++)
			{
				const double px = c + 0.5 - g->x0;
				const double t = len > 0.0 ? fmin(fmax((px * vx + py * vy) / len, 0.0), 1.0) : 0.0;
				const double ex = px - t * vx, ey = py - t * vy;
				const float d2 = (float) (ex * ex + ey * ey);
				float* at = &dist[(size_t) (r - Y0) * w + (size_t) (c - X0)];
				if (d2 < *at) *at = d2;
			}
			// The centre line of row r crosses the edge: pixels right of it turn.
			if ((g->y0 <= r + 0.5) != (g->y1 <= r + 0.5))
			{
				const double x = g->x0 + vx * py / vy;
				const int c = (int) fmax(ceil(x - 0.5), X0);
				if (c < X1) wind[(size_t) (r - Y0) * w + (size_t) (c - X0)] += vy > 0.0 ? 1 : -1;
			}
		}
	}
	int ok = 1;
	for (size_t r = 0; r < h && ok; r++)
	{
		int in = 0, from = 0, level = 0;
		for (size_t c = 0; c <= w && ok; c++)
		{
			int v = 0;
			if (c < w)
			{
				in += wind[r * w + c];
				const double d = sqrt((double) dist[r * w + c]);
				v = (int) fmin(fmax(floor(level_of[0] + level_of[1] * (in != 0 ? d : -d) + 1.0 / 1024.0), 0.0), 255.0);   // d is a float
				if (ctx != NULL && ctx->mask_capture_depth != 0) v = v > 128 ? 256 : 0;   // a stencil has no levels
			}
			if (v == level) continue;
			if (level != 0) ok = lqa_span(X0 + from, X0 + (int) c, Y0 + (int) r, level);
			from = (int) c;
			level = v;
		}
	}
	free(dist);
	free(wind);
	return ok;
}

// Draws one "advanced" glyph of the row adv = {10 + ramp / 64, code, em} (font_ramps.h; textAdvancedCode + 4 x the
// weight + 16 for a text field), whose pen is at `pen` and whose text object at T, device px; k is the affine of
// its outline, grid the sub-pixels per px of the quality.
// The place (FP32, regression/avm1_advanced_text, avm2_advanced_text): T to the grid of the quality (1/4 px at
// HIGH), then to a whole px. The pen in it to 1/4 px. Upright text with a grid fit has its baseline on a whole px
// (a half goes to the even px of the stage, wherever the text object stands: avm2_text_zones, 23.5 in objects at 300 and 301 is 324),
// and "pixel" its pen on 1/8 px along it. All of it half a px to the right. Turned text is not rounded nor moved.
// - At HIGH a half of T goes up in a movie of version 10 or more, to even in an older one (flash_text_place). At LOW it goes
//   up in a text field of version 10 or more (regression/avm1_field_places_low), else to even (from_shumway/acid/acid-text and
//   acid-chars in FP32: 383.45 is 383, 199.5 is 200, 12.5 is 12).
// - In a movie of version 8 or less everything stands half a px further right and up. With zones and a grid fit the edge
//   is rounded from .505 px further right, and the glyph then drawn .005 px back on both axes.
// The movie's own version counts here, not the root's as for edges: regression/lowq_static_text, of version 8, was
// recorded under a root of version 13. (FP32, session 34, text_ties: AVM1 of version 8 to 13 and AVM2.)
// Alignment zones (zone = the rows {13, left edge, right zone} {14, height, advance}, in em; FP32, regression/
// avm2_text_zones and its siblings) count in upright text with a grid fit only, and stretch the glyph about its pen:
// - its height, to the floor of h + .75 px;
// - its right zone, to the nearest step: 1 px in "pixel", 1/3 px in "subpixel";
// - then its left edge, stretched too, goes to the nearest step from where the rounded pen puts it (1/8 px in "pixel",
//   1/4 px in "subpixel"). In "pixel" in a text field the move and the growth of the advance go on to the pen of the next
//   glyph of the line, before it is rounded (all 194 glyphs of text_ties, avm2_zone_sizes and avm2_zone_pens; 1/4 and 1/16 px
//   or advances in whole twips miss some). In static text, and in "subpixel", each glyph stands for itself.
static double lqa_round(double v, double q) { return floor(v * q + 0.5) / q; }
static double lqa_em(const float* adv, const double k[7]) { return adv[2] * hypot(k[1], k[4]); }
// The glyph before, for "pixel": where it was and how much later the next one stands.
static struct { double T[2], x, y, em, late; } lqa_line_at;
static int lqa_glyph(WebGPURenderContext* ctx, const float* adv, const float (*zone)[3], const float (*path)[3], u32 n, const double k[7],
                     const double pen[2], const double T[2], double grid)
{
	const int code = (int) adv[1], hint = code >> 2 & 3, named = FONT_RAMP_OF_ROW(adv[0]);
	const int font = named != FONT_RAMP_HINT ? named : hint == 2 ? FONT_RAMP_MEDIUM : hint == 3 ? FONT_RAMP_THICK : FONT_RAMP_THIN;
	const int fit = code & 3, turned = fit == 3 || fabs(k[1]) > 1e-9 || fabs(k[3]) > 1e-9;
	const double thickness = (code >> 5 & 511) - (code >> 13 & 1) * 512, sharpness = (code >> 14 & 1023) - (code >> 23 & 1) * 1024;
	const int old = flash_own_version() < 9;
	const double more = old ? 0.5 : 0.0, less = old ? 0.005 : 0.0, em = lqa_em(adv, k);
	double at[2], ramp[2], own[2];
	for (int c = 0; c < 2; c++)
	{
		own[c] = 0.0;
		if (turned) { at[c] = pen[c]; continue; }
		own[c] = flash_text_place(grid > 1.0 ? lqa_round(T[c], grid) : T[c], grid > 1.0 || (code & 16) != 0);
		at[c] = c == 1 && fit != 0 ? lqs_rhe(own[c] + lqa_round(pen[c] - T[c], 1024.0))   // floats blur a tie
		                           : own[c] + lqa_round(pen[c] - T[c] + 1.0e-4, c == 0 && fit == 1 ? 8.0 : 4.0);
	}
	lqa_ramp(font, lqa_light, em, thickness, sharpness, ramp);
	if (zone != NULL && !turned && fit != 0 && k[0] > 0.0 && k[4] > 0.0)
	{
		const double q = fit == 1 ? 1.0 : 3.0, across = em * k[0] / k[4];
		const double left = zone[0][1] * across, right = zone[0][2] * across, h = zone[1][1] * em;
		const double fitted = right > 0.0 ? fmax(lqa_round(right, q), 1.0 / q) : right, sx = right > 0.0 ? fitted / right : 1.0;
		const double sy = h > 0.0 ? fmax(floor(h + 0.75), 1.0) / h : 1.0;
		const double x = pen[0] - T[0] + 1.0e-4, y = pen[1] - T[1];
		const int chained = fit == 1 && (code & 16) != 0;
		double late = 0.0;
		if (chained && lqa_line_at.T[0] == T[0] && lqa_line_at.T[1] == T[1] && fabs(lqa_line_at.y - y) < 1e-3
		    && lqa_line_at.x < x && fabs(lqa_line_at.em - em) < 1e-3) late = lqa_line_at.late;
		const double edge = lqa_round(x + late, fit == 1 ? 8.0 : 4.0) + sx * left + 0.5 + more + less;
		const double p = lqa_round(edge, q);
		if (chained)
		{
			lqa_line_at.T[0] = T[0]; lqa_line_at.T[1] = T[1];
			lqa_line_at.x = x; lqa_line_at.y = y; lqa_line_at.em = em;
			lqa_line_at.late = late + p - edge + (sx - 1.0) * fmax(zone[1][2] * across, left + right);
		}
		const double ks[7] = { k[0] * sx, k[1], pen[0] + sx * (k[2] - pen[0]), k[3], k[4] * sy, pen[1] + sy * (k[5] - pen[1]), k[6] };
		return lowq_scan_advanced(ctx, path, n, ks, own[0] + p - pen[0] - sx * left - less, at[1] - 2.0 * more + less - pen[1], ramp);
	}
	at[0] += more + (turned ? 0.0 : 0.5);
	at[1] -= more;
	return lowq_scan_advanced(ctx, path, n, k, at[0] - pen[0], at[1] - pen[1], ramp);
}
#endif

#if MSAA_SAMPLES == 1

// Scans a run of glyphs, each {7, pen x, pen y} and its outline: one fill per
// glyph, all into one span list. Flash rounds the text object's translation T,
// then the pen relative to T, then the outline relative to the pen, each to
// whole px, ties to even (regression/lowq_avm2_text: 3019 wrong px -> 8; the
// pen rounded in stage space 842, floored T 1020, outlines at the exact pen
// 2508). T is k's translation unless the run starts with {9, x, y}, its place in
// path space ({15, x, y}: of a text field, flash_text_place). A static glyph's own slot is rounded to whole twips, so there
// {8, slot, 0} comes first: the object's slot, which holds the exact T (FP32
// probe lowq_static_text: a pen at 19.4875 px read as 19.5). {10, fit + 4 zones, em}
// in front of all that or of a glyph: "advanced" text of that grid fit (0 none, 1
// pixel, 2 subpixel), Avm2FontData's zones and em size in path space.
static int lowq_scan_glyphs(WebGPURenderContext* ctx, const float (*path)[3], u32 n, const double k[7])
{
	double tx = k[2], ty = k[5], o[2] = { 0.0, 0.0 };   // T; its place in path space
	u32 i = 0;
	const float* adv = FONT_RAMP_IS_ROW(path[0][0]) ? path[i++] : NULL;
	const float (*zone)[3] = NULL;
	if (path[i][0] == 13.0f) { zone = path + i; i += 2; }
	const int slot = path[i][0] == 8.0f ? (int) path[i++][1] : -1;
	const int field = path[i][0] == 15.0f;
	if (field || path[i][0] == 9.0f)
	{
		o[0] = path[i][1]; o[1] = path[i][2]; i++;
		tx = k[0] * o[0] + k[1] * o[1] + k[2];
		ty = k[3] * o[0] + k[4] * o[1] + k[5];
	}
	double ko[7], scale = 0.0;
	if (slot >= 0 && stroke_device_affine(ctx, (u32) slot, ko, &scale))
	{
		tx = ko[2]; ty = ko[5];
		if (g_filter_surface.on) { tx -= g_filter_surface.x; ty -= g_filter_surface.y; }   // as k (lowq_surface_frame)
	}
	int ok = 1;
	while (i < n && ok)
	{
		if (FONT_RAMP_IS_ROW(path[i][0])) { adv = path[i++]; zone = NULL; }
		if (i < n && path[i][0] == 13.0f) { zone = path + i; i += 2; }
		u32 j = i + 1;
		while (j < n && path[j][0] < 7.0f) j++;
		lqs_glyph_pen[0] = k[0] * path[i][1] + k[1] * path[i][2] + k[2];
		lqs_glyph_pen[1] = k[3] * path[i][1] + k[4] * path[i][2] + k[5];
		if (!(fabs(lqs_glyph_pen[0]) < 1.0e6) || !(fabs(lqs_glyph_pen[1]) < 1.0e6)) return 0;
		if (adv != NULL && lqa_em(adv, k) <= LQA_MAX_EM(adv))
		{
			const double T[2] = { tx, ty };
			lowq_scan_begin(ctx);
			if (j > i + 1) ok = lqa_glyph(ctx, adv, zone, path + i + 1, j - i - 1, k, lqs_glyph_pen, T, 1.0);
			i = j;
			continue;
		}
		const double px = path[i][1] - o[0], py = path[i][2] - o[1];
		lqs_glyph_px[0] = lqs_rhe(k[0] * px + k[1] * py) + flash_text_place(tx, field);
		lqs_glyph_px[1] = lqs_rhe(k[3] * px + k[4] * py) + flash_text_place(ty, field);
		lqs_glyph_on = 1;
		if (j > i + 1) ok = lowq_scan_fill(ctx, path + i + 1, j - i - 1, -1, 0, 1, k);
		lqs_glyph_on = 0;
		i = j;
	}
	return ok;
}

// render_webgpu_draw_shape's pass for that draw: `offset` is its soup in the
// dynamic region (already staged), replaced by the scan's rects.
static void lowq_scan_dynamic(WebGPURenderContext* ctx, size_t* offset, size_t* num_verts, u32 transform_id, u32 cxform_id)
{
	const float (*path)[3] = g_lowq_next.path;
	g_lowq_next.path = NULL;
	if (path == NULL || g_lowq_next.vertex_count != *num_verts || !lowq_scan_on()) return;
	if (ctx->dyn_vtx_staging == NULL || *num_verts == 0) return;
	// A static glyph's style words come from the generated table.
	const u32* from = *offset < ctx->dynamic_vertex_base ? (const u32*) ctx->shape_data + *offset * 4
	                : ctx->dyn_vtx_staging + (*offset - ctx->dynamic_vertex_base) * 4;
	double k[7], scale = 0.0;
	if (!stroke_device_affine(ctx, transform_id, k, &scale) || lowq_scan_divided(transform_id)) return;
	if (!(fabs(k[0] * k[4] - k[1] * k[3]) > 1e-12)) return;
	double kd[7];   // the drawn affine; k = the one Flash rasterises in
	memcpy(kd, k, sizeof(kd));
	lowq_cab_unsnap(ctx, transform_id, k);
	lowq_surface_frame(k, kd);
	lowq_scan_band(transform_id);
	lqs_span_n = 0;
	if (!g_lowq_next.stroke)
	{
		if (path[0][0] >= 7.0f) lqa_light = lqa_light_paint(ctx, from[2], from[3], cxform_id);
		if (path[0][0] >= 7.0f) { if (!lowq_scan_glyphs(ctx, path, g_lowq_next.n, k)) return; }
		else if (!lowq_scan_fill(ctx, path, g_lowq_next.n, -1, 0, g_lowq_next.nonzero, k)) return;
	}
	else
	{
		if (!lowq_scan_stroke_on() || g_lowq_next.n == 0 || path[0][0] != 5.0f) return;
		double s = scale;
		const u32 f = g_lowq_next.flags & 6u;
		if (f == 6u) s = k[6];
		else if (f == STROKE_FLAG_NO_VSCALE) s = stroke_noscale_axis(20.0 * (k[0] + k[1]));
		else if (f == STROKE_FLAG_NO_HSCALE) s = stroke_noscale_axis(20.0 * (k[3] + k[4]));
		const double w_px = f == 0 ? stroke_scaled_px(g_lowq_next.decl, k, STROKE_PX_GRID) : g_lowq_next.decl * s / 20.0;
		int W = ((int) floor(4.0 * w_px + 0.5) + 2) / 4;
		if (W < 1) W = 1;
		lowq_scan_begin(ctx);
		lowq_box_clip();
		if (!lqs_stroke(path, g_lowq_next.n, path[0][1], path[0][2], W, g_lowq_next.style, k) || !lqs_fill(1)) return;
	}
	const size_t o = 6 * lqs_span_n;
	if (!dyn_vtx_room(ctx, o)) return;
	const u32 sx = from[2] | lowq_scan_style(), sy = from[3];
	const u32 vert_base = ctx->dynamic_vertex_base + ctx->dynamic_vertex_used;
	if (o != 0)
	{
		u32* verts = (u32*) malloc(o * 4 * sizeof(u32));
		if (verts == NULL) return;
		lowq_scan_verts(verts, 0, lqs_span_n, kd, sx, sy);
		ctx->dynamic_vertex_used += (u32) o;
		stage_dyn_verts(ctx, vert_base, verts, (u32) o);
		free(verts);
	}
	*offset = vert_base;
	*num_verts = o;
}
#endif

#if MSAA_SAMPLES == 1 || HIGH_SCAN
// BitmapData.draw() scans as the stage does (Flash Player 32: at LOW
// avm2/bitmapdata_opaque and avm2/blend_scroll, at both qualities
// regression/avm2_draw_blurred_brush), at the quality the movie has set, which
// need not be the build's. It is painted on the CPU (avm2_cpu_raster.c), which
// takes its spans from here: whole px at LOW, quarter px with `high`. The
// target's own pixels are the device pixels; w = local twips -> target twips.
static int draw_scan_on(void)
{
	return edge_scan_on() && lowq_scan_on();
}

static void lowq_draw_begin(const double w[6], int W, int H, double k[7], double* scale)
{
	lqs_at[0] = lqs_at[1] = 0;
	k[0] = w[0] / 20.0; k[1] = w[2] / 20.0; k[2] = w[4] / 20.0;
	k[3] = w[1] / 20.0; k[4] = w[3] / 20.0; k[5] = w[5] / 20.0;
	k[6] = 1.0;
	*scale = 20.0 * sqrt(((k[0] + k[1]) * (k[0] + k[1]) + (k[3] + k[4]) * (k[3] + k[4])) / 2.0);
	lqs_cross_n = 0;
	lqs_span_n = 0;
	lqs_fail = 0;
	lqs_x0 = 0; lqs_x1 = W;
	lqs_y0 = 0; lqs_y1 = H;
	lqs_high = 0;
	lqs_strip = 0;   // no strips: with 16 of them, 6 px of avm2/blend_scroll are wrong
	lqs_stage_o[0] = lqs_stage_o[1] = 0.0;
}

static int lowq_draw_pen(double w_px)
{
	const int W = ((int) floor(4.0 * w_px + 0.5) + 2) / 4;
	return W < 1 ? 1 : W;
}

// k and the clip on the grid of the quality: z = 4 parts of a px at HIGH, 2 at MEDIUM.
static void high_draw_grid(double k[7], int z)
{
	for (int i = 0; i < 6; i++) k[i] *= z;
	lqs_x1 *= z;
	lqs_y1 *= z;
	lqs_high = 1;
}

// Strokes at MEDIUM are scanned as at HIGH: no capture has any.
static void draw_grid_out(size_t from, int z)
{
	if (z != 2) return;
	for (size_t i = from; i < lqs_span_n; i++)
	{
		LowqSpan* s = &lqs_span[i];
		s->x0 *= 2; s->y0 *= 2; s->x1 *= 2; s->y1 *= 2;
	}
}

// A stroke of w_px px; the pen of HIGH is hqs_stroke's.
static int draw_scan_stroke(const float (*path)[3], u32 n, double x0, double y0, double w_px, int hinted, u32 style, const double k[7])
{
	if (!lqs_high) return lqs_stroke(path, n, x0, y0, lowq_draw_pen(w_px), style, k) && lqs_fill(1);
	const int u = (int) floor(4.0 * w_px + 0.5);
	int W = 0;
	if (hinted) W = u / 4 < 1 ? 1 : u / 4;
	else if (u <= 4) W = 1;
	else if (u == 8) W = 2;
	else if (u == 12) W = 3;
	int pen = W ? 4 * W : 2 * (u / 2);
	if (pen < 4) pen = 4;
	lqs_snap = W;
	lqs_snap_pts = hinted;
	const int ok = lqs_stroke(path, n, x0, y0, pen, style & ~LQS_FULL_JOIN, k) && lqs_fill(1);
	lqs_snap = lqs_snap_pts = 0;
	return ok;
}

_Static_assert(sizeof(LowqSpan) == 5 * sizeof(int), "avm2_cpu_raster.c reads spans as int[5]");

// The rects {x0, y0, x1, y1, 0} of a drawing-API fill (decl_twips < 0) or stroke,
// arguments as render_webgpu_lowq_{fill,stroke}_path. high = 0 LOW, 1 HIGH, 2 MEDIUM
// (a grid of half px): the rects are in quarter px at both.
// -1 = keep the triangles.
int render_webgpu_draw_scan_path(const float (*path)[3], u32 n, int nonzero, double decl_twips, u32 flags, u32 style,
                                 const double w[6], int W, int H, int high, const int (**rects)[5])
{
	double k[7], scale;
	if (!draw_scan_on() || path == NULL || n == 0 || path[0][0] != 5.0f) return -1;
	lowq_draw_begin(w, W, H, k, &scale);
	if (!(fabs(k[0] * k[4] - k[1] * k[3]) > 1e-12)) return -1;
	int ok;
	if (decl_twips < 0.0)
	{
		if (high) high_draw_grid(k, high == 2 ? 2 : 4);
		ok = lqs_path(path, n, -1, 0, k) && lqs_fill(nonzero);
		draw_grid_out(0, high);
	}
	else
	{
		const u32 f = flags & 6u;
		double s = scale;
		if (f == 6u) s = k[6];
		else if (f == STROKE_FLAG_NO_VSCALE) s = stroke_noscale_axis(20.0 * (k[0] + k[1]));
		else if (f == STROKE_FLAG_NO_HSCALE) s = stroke_noscale_axis(20.0 * (k[3] + k[4]));
		const double w_px = f == 0 ? stroke_scaled_px(decl_twips, k, high ? 4 : 1) : decl_twips * s / 20.0;
		if (high) high_draw_grid(k, 4);
		ok = lowq_scan_stroke_on()
		     && draw_scan_stroke(path, n, path[0][1], path[0][2], w_px,
		                         (flags & STROKE_FLAG_PIXEL_HINTING) != 0, style, k);
	}
	if (!ok) return -1;
	*rects = (const int (*)[5]) lqs_span;
	return (int) lqs_span_n;
}

// The same for the timeline fill or stroke run that starts at vertex `vert` of
// the joined shape table; *run_n = its vertex count, *layer = its style layer
// (-1 = a stroke). -1 = no such run.
int render_webgpu_draw_scan_run(u32 vert, u32* run_n, int* layer, const double w[6], int W, int H, int high,
                                const int (**rects)[5])
{
#ifdef SCAN_TABLES
	double k[7], scale;
	if (!draw_scan_on() || scan_fills == NULL) return -1;
	lowq_draw_begin(w, W, H, k, &scale);
	if (!(fabs(k[0] * k[4] - k[1] * k[3]) > 1e-12)) return -1;
	int ok = 0;
	u32 lo = 0, hi = scan_fill_n;
	while (lo < hi)
	{
		const u32 mid = lo + (hi - lo) / 2;
		if (scan_fills[mid][0] < vert) lo = mid + 1;
		else hi = mid;
	}
	if (lo < scan_fill_n && scan_fills[lo][0] == vert)
	{
		const u32* d = scan_fills[lo];
		*run_n = d[1];
		*layer = (int) (d[4] >> 16);
		if (high) high_draw_grid(k, high == 2 ? 2 : 4);
		ok = lqs_path(scan_paths + d[2], d[3], (int) (d[4] >> 16), d[4] & 0xFFFFu, k) && lqs_fill((int) d[5]);
		draw_grid_out(0, high);
	}
	else if (lowq_scan_stroke_on() && hairline_run_n != 0 && scan_stroke_paths != NULL)
	{
		lo = 0; hi = hairline_run_n;
		while (lo < hi)
		{
			const u32 mid = lo + (hi - lo) / 2;
			if (hairline_runs[mid][0] < vert) lo = mid + 1;
			else hi = mid;
		}
		if (lo >= hairline_run_n || hairline_runs[lo][0] != vert) return -1;
		const u32* d = scan_stroke_paths[lo];
		*run_n = hairline_runs[lo][1];
		*layer = -1;
		union { float f; u32 u; } x, y;
		x.u = d[2]; y.u = d[3];
		const double w_px = lowq_scan_run_width(lo, k, scale);
		if (high) high_draw_grid(k, 4);
		ok = draw_scan_stroke(scan_paths + d[0], d[1], x.f, y.f, w_px,
		                      hairline_run_flags != NULL && (hairline_run_flags[lo] & 1u), d[4], k);
	}
	if (!ok) return -1;
	*rects = (const int (*)[5]) lqs_span;
	return (int) lqs_span_n;
#else
	(void) vert; (void) run_n; (void) layer; (void) w; (void) W; (void) H; (void) high; (void) rects;
	return -1;
#endif
}

// The same for a run of glyphs in lowq_scan_glyphs' format, without its {8} rows.
// The rule is that function's at LOW and hqs_glyph_run's at HIGH. The rects of
// "advanced" glyphs are whole px at both qualities, and their last number is
// -1 - (256 - level of 256); every other rect has 0 there.
int render_webgpu_draw_scan_glyphs(const float (*path)[3], u32 n, const double w[6], int W, int H, int high, int light,
                                   const int (**rects)[5])
{
	lqa_light = light;
	double kd[7], k[7], scale;
	if (!draw_scan_on() || path == NULL || n == 0 || path[0][0] < 7.0f) return -1;
	lowq_draw_begin(w, W, H, kd, &scale);
	const double det = kd[0] * kd[4] - kd[1] * kd[3];
	if (!(fabs(det) > 1e-12)) return -1;
	const double z = high == 2 ? 2.0 : high ? 4.0 : 1.0;
	for (int i = 0; i < 7; i++) k[i] = z * kd[i];
	double T[2] = { kd[2], kd[5] }, o[2] = { 0.0, 0.0 };   // px
	float pk[4];   // the pen is placed in Flash's single precision: 195 x 0.3 is above 58.5
	for (int c = 0; c < 4; c++) pk[c] = (float) k[c + (c >> 1)];
	const float* adv = NULL;
	const float (*zone)[3] = NULL;
	int ok = 1, field = 0;
	for (u32 i = 0; i < n && ok; )
	{
		float unit[4];
		const float* units = NULL;
		if (FONT_RAMP_IS_ROW(path[i][0])) { adv = path[i++]; zone = NULL; }
		if (i < n && path[i][0] == 13.0f) { zone = path + i; i += 2; }
		if (i < n && (path[i][0] == 9.0f || path[i][0] == 15.0f))
		{
			field = path[i][0] == 15.0f;
			o[0] = path[i][1]; o[1] = path[i][2]; i++;
			T[0] = kd[0] * o[0] + kd[1] * o[1] + kd[2];
			T[1] = kd[3] * o[0] + kd[4] * o[1] + kd[5];
		}
		if (i + 1 < n && path[i][0] == 11.0f)
		{
			double g[4];
			for (int c = 0; c < 4; c++) g[c] = rint(5.0 * k[c + (c >> 1)] * 65536.0) / 65536.0;
			const float a = path[i][1], b = path[i][2], c = path[i + 1][1], d = path[i + 1][2];
			unit[0] = (float) (a * g[0] + b * g[1]) * 0.2f; unit[1] = (float) (c * g[0] + d * g[1]) * 0.2f;
			unit[2] = (float) (a * g[2] + b * g[3]) * 0.2f; unit[3] = (float) (c * g[2] + d * g[3]) * 0.2f;
			units = unit;
			i += 2;
		}
		if (i >= n || path[i][0] != 7.0f) return -1;
		u32 j = i + 1;
		while (j < n && path[j][0] < 7.0f) j++;
		const float (*outline)[3] = path + i + 1;
		const u32 m = j - i - 1;
		const double lx = path[i][1] - o[0], ly = path[i][2] - o[1];
		const double pen[2] = { kd[0] * path[i][1] + kd[1] * path[i][2] + kd[2], kd[3] * path[i][1] + kd[4] * path[i][2] + kd[5] };
		if (!(fabs(pen[0]) < 1.0e6) || !(fabs(pen[1]) < 1.0e6)) return -1;
		i = j;
		if (m == 0) continue;
		lqs_cross_n = 0;
		lqs_fail = 0;
		if (adv != NULL && lqa_em(adv, kd) <= LQA_MAX_EM(adv))
		{
			const size_t first = lqs_span_n;
			lqs_x1 = W; lqs_y1 = H;
			lqs_high = 0;
			ok = lqa_glyph(NULL, adv, zone, outline, m, kd, pen, T, z);
			for (size_t s = first; s < lqs_span_n; s++) lqs_span[s].lost = -1 - lqs_span[s].lost;
			continue;
		}
		lqs_x1 = W * (int) z; lqs_y1 = H * (int) z;
		lqs_high = high != 0;
		if (high) lqs_tie = 1e-7;
		lqs_glyph_pen[0] = z * pen[0];
		lqs_glyph_pen[1] = z * pen[1];
		lqs_glyph_px[0] = lqs_rhe((float) (lx * pk[0]) + (float) (ly * pk[1])) + (high ? lqs_rhe(z * T[0]) : flash_text_place(T[0], field));
		lqs_glyph_px[1] = lqs_rhe((float) (lx * pk[2]) + (float) (ly * pk[3])) + (high ? lqs_rhe(z * T[1]) : flash_text_place(T[1], field));
		lqs_glyph_on = 1;
		lqs_glyph_units = units;
		const size_t first = lqs_span_n;
		ok = lqs_path(outline, m, -1, 0, k) && lqs_fill(1);
		draw_grid_out(first, high);
		lqs_glyph_on = 0;
		lqs_glyph_units = NULL;
		lqs_tie = 1.0 / 1024.0;
	}
	if (!ok) return -1;
	*rects = (const int (*)[5]) lqs_span;
	return (int) lqs_span_n;
}
#endif

#if MSAA_SAMPLES != 1
// ---------------------------------------------------------------------------
// hqs — Flash Player 32's quality=HIGH fill rasteriser (s32 w4-high-raster).
// HIGH is the LOW rasteriser (lowq_scan) on a grid 4 times finer in x and y;
// the colour of a pixel is the average of its 4 x 4 sub-pixels, cut to a whole
// level. So the path points, the crossings and the stroke pen all round to 1/4
// px, ties to even (avm2/graphics_draw_triangles, Flash golden: 0 channels off;
// exact crossings: 19).
// Inside one shape every sub-pixel belongs to ONE fill or stroke, the topmost,
// and the colours are averaged. Blending the coverages one after another lets
// the background through a shared edge (the same golden: 163 channels off).
// The spans of all items of a shape are therefore taken together. hqs_bands
// draws them as few pixel-aligned quads and leaves the counting to the shader.
// What it refuses (a gradient or bitmap, translucent items that share pixels,
// shapes wider than 16383 px) goes to hqs_compose: one rect per run of pixels of the same mixture:
//   - one item only: its own paint x coverage / 16;
//   - opaque solid items: the averaged colour itself (fill type 1);
//   - else one rect per item, its alpha set so that the later ones leave it
//     its share.
// Separate objects are blended by coverage, as everything else on the GPU is.
// Bitmap quads, text and cached surfaces keep their own sampling.
//
// Everything lowq_scan refuses keeps its triangles.
//
// HIGH_SCAN (stroke_snap.h) builds it in and gives the default: 1 where pictures
// are graded (OFFSCREEN_RENDER), 0 in real-time builds. The environment variable
// SWF_HIGH_SCAN then picks 0 = off, 1 = on, 2 = on, for speed.
// The vertices of a shape are kept while nothing about it changes (hqs_kept).
// At 2 a shape is scanned in a frame of its own, a whole number of px from the
// stage's, so its vertices also survive a move. The picture is that of 1: the scan
// takes the object's translation only as a whole number of quarter px (lqs_pt), and
// ties to even fall alike 4 quarters apart. Two things do depend on the place:
// - "advanced" glyphs round to whole px, ties to even: hqs_glyph_run places them on
//   the stage, and an odd frame has a key of its own (hqt_phase_key);
// - curves under a root of version 13 or more are stepped in float (hqs_find_at).
// ---------------------------------------------------------------------------
// The spans of an item: those of sub-row y0 + r are hqs_sub[a .. b) with
// {a, b} = hqs_row[at + r].
typedef struct { int x0, x1; } HqsSub;
typedef struct { u32 a, b; } HqsRow;
typedef struct { int y0, rows; size_t at; u32 sx, sy; float A; u8 solid, breaks; } HqsItem;
typedef struct { int x0, y0, x1, y1; u32 item; } HqsSpan;       // y in sub-rows
typedef struct { int x0, x1, y0; uint64_t pat[4]; } HqsRun;     // px

static int hqs_on(void)
{
#if HIGH_SCAN
	static int on = -1;
	if (on < 0) on = edge_scan_on() ? lowq_scan_opt("SWF_HIGH_SCAN", HIGH_SCAN) : 0;
#if HQM
	if (on == 2 && (hqm_now != NULL || hqm_collecting)) return 1;   // a mask does not move with the shape
#endif
	return on;
#else
	return 0;
#endif
}

static u32 hqs_layer;      // style bit 31 of the rects: the target is a layer
static int hqs_frame[2];   // mode 2: the frame of the shape in hand, px; at a draw that of what is drawn (scn_*)
static int hqs_phase[2];   // mode 2: where its origin then is, quarter px, 0 to 3

static void* hqs_grow(void* p, size_t* cap, size_t need, size_t size)
{
	if (p != NULL && need <= *cap) return p;
	size_t c = *cap ? *cap : 256;
	while (c < need) c *= 2;
	void* q = realloc(p, c * size);
	if (q != NULL) *cap = c;
	return q;
}

static u32* hqs_v = NULL;              // the shape's new vertices
static size_t hqs_vn = 0, hqs_vcap = 0;
static u32* hqs_r = NULL;              // and its band data, words of 4
static size_t hqs_rn = 0, hqs_rcap = 0;
#define HQS_BAND 0xA0000u              // style bits of a band's vertices
static float* hqs_cx_alpha = NULL;     // per cxform slot: alpha of an opaque colour, NaN = never noted
static size_t hqs_cx_cap = 0;

static void hqs_note_cxform(u32 slot, const float* cx)
{
	const size_t had = hqs_cx_cap;
	float* p = (float*) hqs_grow(hqs_cx_alpha, &hqs_cx_cap, (size_t) slot + 1, sizeof(float));
	if (p == NULL) return;
	for (size_t i = had; i < hqs_cx_cap; i++) p[i] = NAN;
	hqs_cx_alpha = p;
	p[slot] = cx[15] + cx[19];
}

static float hqs_cxform_alpha(const WebGPURenderContext* ctx, u32 slot)
{
	float a = 1.0f;
	if (slot < hqs_cx_cap && !isnan(hqs_cx_alpha[slot])) a = hqs_cx_alpha[slot];
	else if (ctx->cxform_data != NULL && ((size_t) slot + 1) * 80 <= ctx->cxform_data_size)
	{
		const float* c = (const float*) ctx->cxform_data + (size_t) slot * 20;
		a = c[15] + c[19];
	}
	return a < 0.0f ? 0.0f : a > 1.0f ? 1.0f : a;
}

static const float* hqs_color(const WebGPURenderContext* ctx, u32 id)
{
	if (id >= ctx->dynamic_color_base)
		return ctx->dyn_color_staging != NULL && id - ctx->dynamic_color_base < MAX_DYNAMIC_RECTS
		       ? ctx->dyn_color_staging + (size_t) (id - ctx->dynamic_color_base) * 4 : NULL;
	return ctx->color_data != NULL && ((size_t) id + 1) * 16 <= ctx->color_data_size
	       ? (const float*) ctx->color_data + (size_t) id * 4 : NULL;
}

static u8 hqs_grad_clear[MAX_DYNAMIC_GRADIENTS];   // dynamic gradients that are not opaque

static int hqs_ramp_clear(const u8* ramp)
{
	for (int i = 0; i < 256; i++) if (ramp[4 * i + 3] != 0xFF) return 1;
	return 0;
}

// 1 = the gradient or bitmap of this style may let through what is below it.
static int hqs_see_through(const WebGPURenderContext* ctx, u32 sx, u32 sy)
{
	static u8* known = NULL;   // static gradients: 0 = not looked at, 1 = opaque, 2 = not
	const u32 id = sy & 0xFFFFu;
	if ((sx & 0xF0u) != 0x10u) return 1;
	if (id >= ctx->static_gradient_count)
		return id - ctx->static_gradient_count >= MAX_DYNAMIC_GRADIENTS || hqs_grad_clear[id - ctx->static_gradient_count];
	if (known == NULL && (known = (u8*) calloc(ctx->static_gradient_count, 1)) == NULL) return 1;
	if (known[id] == 0) known[id] = (u8) (1 + hqs_ramp_clear((const u8*) ctx->gradient_data + (size_t) id * 1024));
	return known[id] == 2;
}

static HqsSub* hqs_sub = NULL; static size_t hqs_sub_n = 0, hqs_sub_cap = 0;
static HqsRow* hqs_row = NULL; static size_t hqs_row_n = 0, hqs_row_cap = 0;
static struct { int y0, rows; size_t at; } hqs_last;   // what hqs_fill made

#define HQS_GROW(p, cap, need) do { void* q_ = hqs_grow(p, &cap, need, sizeof(*p)); if (q_ == NULL) return 0; p = q_; } while (0)

// Crossings -> spans, sub-row by sub-row (as lqs_fill, which makes rects of
// them). 0 = the outline is open (or out of memory).
static int hqs_fill(int nonzero)
{
	typedef struct { int x, w; } Cut;
	static Cut* cut = NULL; static size_t cut_cap = 0;
	static u32* end = NULL; static size_t end_cap = 0;
	const size_t n = lqs_cross_n;
	const LowqCross* c = lqs_cross;
	hqs_last.y0 = hqs_last.rows = 0;
	hqs_last.at = hqs_row_n;
	if (lqs_fail) return 0;
	if (n == 0) return 1;
	int lo = c[0].r, hi = lo;
	for (size_t i = 1; i < n; i++)
	{
		if (c[i].r < lo) lo = c[i].r;
		if (c[i].r > hi) hi = c[i].r;
	}
	const size_t rows = (size_t) (hi - lo) + 1;
	HQS_GROW(cut, cut_cap, n);
	HQS_GROW(end, end_cap, rows + 1);
	HQS_GROW(hqs_row, hqs_row_cap, hqs_row_n + rows);
	HQS_GROW(hqs_sub, hqs_sub_cap, hqs_sub_n + n);
	HqsRow* row = hqs_row + hqs_row_n;
	memset(end, 0, (rows + 1) * sizeof(u32));
	for (size_t i = 0; i < n; i++) end[c[i].r - lo + 1]++;
	for (size_t r = 0; r < rows; r++) { end[r + 1] += end[r]; row[r].a = end[r]; }
	// Sorted by x as they arrive; equal ones keep their order.
	for (size_t i = 0; i < n; i++)
	{
		const size_t r = (size_t) (c[i].r - lo);
		const u32 b = row[r].a;
		const int x = c[i].x;
		u32 j = end[r]++;
		for (; j > b && cut[j - 1].x > x; j--) cut[j] = cut[j - 1];
		cut[j].x = x; cut[j].w = c[i].w;
	}
	size_t m = hqs_sub_n;
	int bad = 0;
	for (size_t r = 0; r < rows; r++)
	{
		const size_t from = m;
		int wind = 0, sum = 0, in = 0, x0 = 0;
		for (u32 i = row[r].a; i < end[r]; i++)
		{
			sum += cut[i].w;
			wind = nonzero ? sum : wind ^ 1;
			const int now = wind != 0, x = cut[i].x;
			if (now && !in) x0 = x;
			else if (!now && in && x > x0)
			{
				if (m > from && hqs_sub[m - 1].x1 == x0) hqs_sub[m - 1].x1 = x;   // abutting spans are one
				else { hqs_sub[m].x0 = x0; hqs_sub[m++].x1 = x; }
			}
			in = now;
		}
		if (!nonzero && lqs_open_x != INT_MIN)
		{
			// Still inside: the row is filled up to the end of the picture (lqs_fill).
			if (in && lqs_open_x > x0)
			{
				if (m > from && hqs_sub[m - 1].x1 == x0) hqs_sub[m - 1].x1 = lqs_open_x;
				else { hqs_sub[m].x0 = x0; hqs_sub[m++].x1 = lqs_open_x; }
			}
			in = sum = 0;
		}
		bad |= sum | in;
		row[r].a = (u32) from; row[r].b = (u32) m;
	}
	if (bad != 0) return 0;
	hqs_last.y0 = lo; hqs_last.rows = (int) rows;
	hqs_row_n += rows;
	hqs_sub_n = m;
	return 1;
}

// Describes the spans hqs_fill has made, painted with style (sx, sy).
static HqsItem hqs_item(const WebGPURenderContext* ctx, u32 sx, u32 sy, u32 cxform_id, int over)
{
	HqsItem e = { hqs_last.y0, hqs_last.rows, hqs_last.at, sx, sy, 1.0f, 0, 0 };
	if ((sx & 0xFFu) == 0)
	{
		const float* c = hqs_color(ctx, sy & 0xFFFFu);
		if (c != NULL) { e.A = c[3]; e.solid = 1; }
	}
	e.A *= hqs_cxform_alpha(ctx, cxform_id);
	// Translucent paint over the same shape's earlier fills: blend, not replace.
	e.breaks = over && (e.A < 0.999f || (!e.solid && hqs_see_through(ctx, sx, sy)));
	return e;
}

static double hqs_inv[6];   // px -> local twips of the shape being composed
static void hqs_set_inverse(const double k[7])
{
	const double det = k[0] * k[4] - k[1] * k[3];
	hqs_inv[0] = k[4] / det; hqs_inv[1] = -k[1] / det;
	hqs_inv[2] = -k[3] / det; hqs_inv[3] = k[0] / det;
	hqs_inv[4] = k[2]; hqs_inv[5] = k[5];
}

static int hqs_rect(int x0, int y0, int x1, int y1, u32 sx, u32 sy)
{
	u32* v = (u32*) hqs_grow(hqs_v, &hqs_vcap, hqs_vn + 6, 4 * sizeof(u32));
	if (v == NULL) return 0;
	hqs_v = v;
	v += hqs_vn * 4;
	union { float f; u32 u; } p[4][2];
	for (int c = 0; c < 4; c++)
	{
		const double X = ((c & 1) ? x1 : x0) - hqs_inv[4], Y = ((c & 2) ? y1 : y0) - hqs_inv[5];
		p[c][0].f = (float) (hqs_inv[0] * X + hqs_inv[1] * Y);
		p[c][1].f = (float) (hqs_inv[2] * X + hqs_inv[3] * Y);
	}
	static const u8 at[6] = { 0, 1, 3, 0, 3, 2 };
	for (int j = 0; j < 6; j++, v += 4)
	{
		v[0] = p[at[j]][0].u; v[1] = p[at[j]][1].u; v[2] = sx; v[3] = sy;
	}
	hqs_vn += 6;
	return 1;
}

// Paints one run [y0, y1) of pixels whose sub-pixels belong to pat (item + 1).
static int hqs_paint_run(const WebGPURenderContext* ctx, const HqsItem* it, const HqsRun* r, int y1)
{
	u32 own[16], n[16];
	int m = 0, all = 0, mix = 1;
	for (int j = 0; j < 16; j++)
	{
		const u32 o = (u32) (r->pat[j >> 2] >> (16 * (j & 3))) & 0xFFFFu;
		if (o == 0) continue;
		int q = 0;
		while (q < m && own[q] != o) q++;
		if (q == m) { own[m] = o; n[m++] = 0; }
		n[q]++;
		all++;
	}
	for (int q = 0; q < m; q++) mix &= it[own[q] - 1].solid && it[own[q] - 1].A > 0.999f;
	if (m > 1 && mix)
	{
		u32 rgba = 0xFF000000u;
		for (int c = 0; c < 3; c++)
		{
			u32 sum = 0;
			for (int q = 0; q < m; q++)
				sum += n[q] * (u32) (hqs_color(ctx, it[own[q] - 1].sy & 0xFFFFu)[c] * 255.0f + 0.5f);
			rgba |= (sum / (u32) all) << (8 * c);
		}
		return hqs_rect(r->x0, r->y0, r->x1, y1, 0x80001u | hqs_layer | (all < 16 ? (u32) all * 64u << 20 : 0u), rgba);
	}
	// In item order; the last one is on top.
	for (int a = 1; a < m; a++)
		for (int b = a; b > 0 && own[b] < own[b - 1]; b--)
		{
			u32 t = own[b]; own[b] = own[b - 1]; own[b - 1] = t;
			t = n[b]; n[b] = n[b - 1]; n[b - 1] = t;
		}
	for (int q = 0; q < m; q++)
	{
		const HqsItem* e = &it[own[q] - 1];
		double left = 16.0;
		for (int p = q + 1; p < m; p++) left -= (double) it[own[p] - 1].A * n[p];
		const u32 cov = (u32) (1024.0 * n[q] / left + 0.5);
		if (!hqs_rect(r->x0, r->y0, r->x1, y1, (e->sx & 0xFFFFFu) | 0x80000u | hqs_layer | (cov < 1024 ? cov << 20 : 0u), e->sy)) return 0;
	}
	return 1;
}

static int hqs_span_cmp(const void* a, const void* b)
{
	const HqsSpan* p = (const HqsSpan*) a;
	const HqsSpan* q = (const HqsSpan*) b;
	if (p->y0 != q->y0) return p->y0 < q->y0 ? -1 : 1;
	return p->item < q->item ? -1 : p->item > q->item;
}

// --- Bands: the usual way to paint a shape. One quad covers many pixel rows, and
// the fragment stage counts the sub-pixels (HQS_FS_BAND). A band has a number of
// slots, and each item as many of them as it has spans in the band's fullest
// sub-row. Bands do not overlap, so no pixel is painted twice.
#define HQS_SLOTS 8       // more: the band is cut in two
#define HQS_SLOTS_MAX 16  // one pixel row of one pixel never needs more
#define HQS_BAND_WASTE 1500   // what 6 more vertices are worth, px x (4 + slots)
typedef struct { int x0, x1; u32 k; } HqsPx;   // a pixel row: extent in px, slots
// s33 w4-scan-gradients: groups with a gradient go on bands too, one quad per item
// over the same data ("per-item" bands, hqs_band). The fragment stage paints each
// pixel as hqs_paint_run would: the mixture of opaque colours once, else every item
// with its own coverage, n / (16 - what later items cover), in item order. A linear
// ramp's walk starts where the rect of hqs_compose would start (HQS_FS_BAND).
static int hqs_per_item = 0;
static int hqs_grad_bands(void)
{
	static int on = -1;
	if (on < 0) on = lowq_scan_opt("SWF_SCAN_GRADIENT_BANDS", 1);
	return on;
}

// Takes from the spans of each item what a later item covers. The items' rows
// then point to what is left.
static int hqs_visible(const HqsItem* it, u32 m)
{
	static HqsSub* cov[2] = { NULL, NULL }; static size_t cov_cap[2] = { 0, 0 };
	int y0 = 0x7FFFFFFF, y1 = -0x7FFFFFFF;
	for (u32 i = 0; i < m; i++)
	{
		if (it[i].rows == 0) continue;
		if (it[i].y0 < y0) y0 = it[i].y0;
		if (it[i].y0 + it[i].rows > y1) y1 = it[i].y0 + it[i].rows;
	}
	for (int y = y0; y < y1; y++)
	{
		size_t cn = 0;   // what is covered so far: cov[w][0 .. cn), sorted, apart
		int w = 0;
		for (u32 i = m; i-- > 0;)
		{
			if (y < it[i].y0 || y >= it[i].y0 + it[i].rows) continue;
			HqsRow* row = &hqs_row[it[i].at + (size_t) (y - it[i].y0)];
			const size_t n = row->b - row->a;
			if (n == 0) continue;
			if (cn != 0)
			{
				HQS_GROW(hqs_sub, hqs_sub_cap, hqs_sub_n + n + cn);
				const size_t from = hqs_sub_n;
				size_t c = 0;
				for (u32 s = row->a; s < row->b; s++)
				{
					int x = hqs_sub[s].x0;
					const int e = hqs_sub[s].x1;
					while (c < cn && cov[w][c].x1 <= x) c++;
					for (size_t d = c; x < e; d++)
					{
						const int stop = d < cn && cov[w][d].x0 < e ? cov[w][d].x0 : e;
						if (stop > x) { hqs_sub[hqs_sub_n].x0 = x; hqs_sub[hqs_sub_n++].x1 = stop; }
						x = d < cn && stop < e ? cov[w][d].x1 : e;
					}
				}
				if (i != 0)
				{
					HQS_GROW(cov[w ^ 1], cov_cap[w ^ 1], n + cn);
					HqsSub* o = cov[w ^ 1];
					size_t on = 0, p = 0;
					u32 s = row->a;
					while (p < cn || s < row->b)
					{
						const HqsSub v = s >= row->b || (p < cn && cov[w][p].x0 <= hqs_sub[s].x0) ? cov[w][p++] : hqs_sub[s++];
						if (on != 0 && v.x0 <= o[on - 1].x1) { if (v.x1 > o[on - 1].x1) o[on - 1].x1 = v.x1; }
						else o[on++] = v;
					}
					w ^= 1; cn = on;
				}
				row->a = (u32) from; row->b = (u32) hqs_sub_n;
			}
			else if (i != 0)
			{
				HQS_GROW(cov[w], cov_cap[w], n);
				memcpy(cov[w], hqs_sub + row->a, n * sizeof(HqsSub));
				cn = n;
			}
		}
	}
	return 1;
}

// The spans of sub-row y that touch the sub-columns [x0, x1).
static inline HqsRow hqs_cut(const HqsItem* e, int y, int x0, int x1)
{
	HqsRow w = { 0, 0 };
	if (y < e->y0 || y >= e->y0 + e->rows) return w;
	w = hqs_row[e->at + (size_t) (y - e->y0)];
	while (w.a < w.b && hqs_sub[w.a].x1 <= x0) w.a++;
	while (w.a < w.b && hqs_sub[w.b - 1].x0 >= x1) w.b--;
	return w;
}

// Makes the band of the pixels [x0, x1) x [y0, y1); the spans are stored from
// sub-column `zero`. 0 = out of memory.
static int hqs_band(const WebGPURenderContext* ctx, const HqsItem* it, u32 m, int x0, int x1, int y0, int y1, int zero)
{
	u32 who[HQS_SLOTS_MAX + 1], cnt[HQS_SLOTS_MAX + 1], g = 0, k = 0;   // items with slots
	for (u32 i = 0; i < m && k <= HQS_SLOTS_MAX; i++)
	{
		u32 c = 0;
		const int a = it[i].y0 > 4 * y0 ? it[i].y0 : 4 * y0, b = it[i].y0 + it[i].rows < 4 * y1 ? it[i].y0 + it[i].rows : 4 * y1;
		for (int y = a; y < b; y++)
		{
			const HqsRow w = hqs_cut(&it[i], y, 4 * x0, 4 * x1);
			if (w.b - w.a > c) c = w.b - w.a;
		}
		if (c == 0) continue;
		if (g <= HQS_SLOTS_MAX) { who[g] = i; cnt[g++] = c; }
		k += c;
	}
	if (k == 0) return 1;
	if (hqs_per_item && k > HQS_SLOTS_MAX)
	{
		// Never cut across: a pixel needs all spans of its row to know where its run starts.
		if (y1 - y0 < 2) return 0;
		const int ym = y0 + (y1 - y0) / 2;
		return hqs_band(ctx, it, m, x0, x1, y0, ym, zero) && hqs_band(ctx, it, m, x0, x1, ym, y1, zero);
	}
	if (!hqs_per_item && k > HQS_SLOTS && (x1 - x0 > 1 || y1 - y0 > 1))
	{
		const int xm = x0 + (x1 - x0) / 2, ym = y0 + (y1 - y0) / 2;
		if (y1 - y0 > 8 || x1 - x0 < 2)
			return hqs_band(ctx, it, m, x0, x1, y0, ym, zero) && hqs_band(ctx, it, m, x0, x1, ym, y1, zero);
		return hqs_band(ctx, it, m, x0, xm, y0, y1, zero) && hqs_band(ctx, it, m, xm, x1, y0, y1, zero);
	}
	const int table = g > 1 || hqs_per_item;   // a single item keeps its own colour, alpha included
	const u32 step = 1 + (table ? k : 0) + (hqs_per_item ? g : 0);
	const int h = y1 - y0;
	const HqsItem* e = &it[who[0]];
	HQS_GROW(hqs_r, hqs_rcap, 4 * (hqs_rn + step + (size_t) h * k));
	u32* d = hqs_r + 4 * hqs_rn;
	d[0] = e->sy;
	d[1] = k | (table ? 0x80000000u : 0u) | (hqs_per_item ? 0x40000000u | g << 16 : 0u);
	d[2] = (u32) (x1 - x0) | (u32) h << 16;
	d[3] = (u32) (4 * x0 - zero) | step << 17;
	d += 4;
	for (u32 j = 0; table && j < g; j++)
	{
		// Per-item: x = the item | 0x100 if it is a colour; a ramp has no colour here.
		const int solid = !hqs_per_item || it[who[j]].solid;
		const float* rgb = solid ? hqs_color(ctx, it[who[j]].sy & 0xFFFFu) : NULL;
		for (u32 c = 0; c < cnt[j]; c++, d += 4)
		{
			d[0] = hqs_per_item ? j | (solid ? 0x100u : 0u) : 0u;
			for (int p = 0; p < 3; p++) d[1 + p] = rgb != NULL ? (u32) (rgb[p] * 255.0f + 0.5f) : 0u;
		}
	}
	for (u32 j = 0; hqs_per_item && j < g; j++, d += 4)   // per item: its style word y
	{
		d[0] = it[who[j]].sy; d[1] = d[2] = d[3] = 0;
	}
	for (u32 j = 0; j < (hqs_per_item ? g : 1); j++)
	{
		const HqsItem* q = &it[who[j]];
		if (!hqs_rect(x0, y0, x1, y1, (q->sx & 0xFFFFFu & ~0x26000u) | HQS_BAND | hqs_layer | (hqs_per_item ? j << 20 : 0u), (u32) hqs_rn)) return 0;
		u32* v = hqs_v + (hqs_vn - 6) * 4;   // corners 0, 1, 3, 0, 3, 2
		v[1 * 4 + 2] |= 0x2000u; v[2 * 4 + 2] |= 0x6000u; v[4 * 4 + 2] |= 0x6000u; v[5 * 4 + 2] |= 0x4000u;
	}
	memset(d, 0, (size_t) h * k * 16);
	for (u32 j = 0, s = 0; j < g; s += cnt[j++])
	{
		const HqsItem* e = &it[who[j]];
		const int a = e->y0 > 4 * y0 ? e->y0 : 4 * y0, z = e->y0 + e->rows < 4 * y1 ? e->y0 + e->rows : 4 * y1;
		for (int y = a; y < z; y++)
		{
			const HqsRow w = hqs_cut(e, y, 4 * x0, 4 * x1);
			u32* o = d + 4 * ((size_t) ((y - 4 * y0) >> 2) * k + s) + ((y - 4 * y0) & 3);
			for (u32 u = w.a; u < w.b; u++, o += 4) *o = (u32) (hqs_sub[u].x0 - zero) | (u32) (hqs_sub[u].x1 - zero) << 16;
		}
	}
	hqs_rn += step + (size_t) h * k;
	return 1;
}

// Paints the items [0, m) as bands. 0 = hqs_compose has to: translucent items
// that share pixels, or a shape too wide.
static int hqs_bands(const WebGPURenderContext* ctx, const HqsItem* it, u32 m)
{
	static HqsPx* px = NULL; static size_t px_cap = 0;
	// A bitmap over one large quad is sampled one level apart from the rects' here
	// and there, so those shapes keep the rects. Gradients take per-item bands: the
	// ramp entry of a pixel does not depend on the quad (GRAD_WALK_VS). Translucent
	// items that share pixels need the rects' coverage in floats: rects.
	int per = 0;
	for (u32 i = 0; i < m; i++) if (!it[i].solid || (m > 1 && it[i].A <= 0.999f)) per = 1;
	if (per)
	{
		if (!hqs_grad_bands() || m > HQS_SLOTS_MAX) return 0;
		for (u32 i = 0; i < m; i++)
			if (!(it[i].solid || (it[i].sx & 0xF0u) == 0x10u) || (m > 1 && it[i].A != 1.0f)) return 0;
	}
	int y0 = 0x7FFFFFFF, y1 = -0x7FFFFFFF, xl = 0x7FFFFFFF, xr = -0x7FFFFFFF;
	for (u32 i = 0; i < m; i++)
	{
		if (it[i].rows == 0) continue;
		if (it[i].y0 >> 2 < y0) y0 = it[i].y0 >> 2;
		if ((it[i].y0 + it[i].rows + 3) >> 2 > y1) y1 = (it[i].y0 + it[i].rows + 3) >> 2;
	}
	if (y1 <= y0) return 1;
	if (m > 1 && !hqs_visible(it, m)) return 0;
	HQS_GROW(px, px_cap, (size_t) (y1 - y0));
	for (int y = y0; y < y1; y++) { px[y - y0].x0 = 0x7FFFFFFF; px[y - y0].x1 = -0x7FFFFFFF; px[y - y0].k = 0; }
	for (u32 i = 0; i < m; i++)
	{
		const HqsRow* w = hqs_row + it[i].at;
		for (int r = 0; r < it[i].rows;)
		{
			const int y = (it[i].y0 + r) >> 2;
			HqsPx* p = &px[y - y0];
			u32 c = 0;
			for (; r < it[i].rows && (it[i].y0 + r) >> 2 == y; r++)
			{
				if (w[r].b == w[r].a) continue;
				const int a = hqs_sub[w[r].a].x0, b = hqs_sub[w[r].b - 1].x1;
				if (w[r].b - w[r].a > c) c = w[r].b - w[r].a;
				if (a < p->x0) p->x0 = a;
				if (b > p->x1) p->x1 = b;
			}
			p->k += c;
		}
	}
	for (int y = 0; y < y1 - y0; y++)
	{
		if (px[y].k == 0) continue;
		if (px[y].x0 < xl) xl = px[y].x0;
		if (px[y].x1 > xr) xr = px[y].x1;
		px[y].x0 >>= 2; px[y].x1 = (px[y].x1 + 3) >> 2;
	}
	xl &= ~3;
	if (xr >= xl && xr - xl > 0xFFFF) return 0;
	// A row joins the band above while that costs less than another quad.
	const size_t vn = hqs_vn, rn = hqs_rn;
	for (int a = 0; a < y1 - y0;)
	{
		if (px[a].k == 0) { a++; continue; }
		int x0 = px[a].x0, x1 = px[a].x1, b = a + 1;
		u32 k = px[a].k;
		double used = (double) (x1 - x0) * (4 + k);
		for (; b < y1 - y0 && px[b].k != 0; b++)
		{
			const int n0 = px[b].x0 < x0 ? px[b].x0 : x0, n1 = px[b].x1 > x1 ? px[b].x1 : x1;
			const u32 nk = px[b].k > k ? px[b].k : k;
			const double u = used + (double) (px[b].x1 - px[b].x0) * (4 + px[b].k);
			if ((double) (n1 - n0) * (4 + nk) * (b + 1 - a) - u > HQS_BAND_WASTE) break;
			x0 = n0; x1 = n1; k = nk; used = u;
		}
		hqs_per_item = per;
		const int ok = hqs_band(ctx, it, m, x0, x1, y0 + a, y0 + b, xl);
		hqs_per_item = 0;
		if (!ok) { hqs_vn = vn; hqs_rn = rn; return 0; }
		a = b;
	}
	return 1;
}

// Composes items [0, m) into rects, one per run of equal pixels, appended to
// hqs_v: for what hqs_bands does not take. 0 = out of memory.
static int hqs_compose(const WebGPURenderContext* ctx, const HqsItem* it, u32 m)
{
	static HqsSpan* sp = NULL; static size_t sp_cap = 0;
	static u32* act = NULL; static size_t act_cap = 0;
	static int* bp = NULL; static size_t bp_cap = 0;
	static uint64_t* bit = NULL; static size_t bit_cap = 0;   // columns where a cell begins or ends
	static int* rank = NULL; static size_t rank_cap = 0;      // breakpoints before each word
	static u16* own = NULL; static size_t own_cap = 0;
	static HqsRun* run = NULL; static size_t run_cap = 0;
	size_t n = 0;
	int xl = 0x7FFFFFFF, xr = -0x7FFFFFFF;
	for (u32 i = 0; i < m; i++)
		for (int r = 0; r < it[i].rows; r++) n += hqs_row[it[i].at + r].b - hqs_row[it[i].at + r].a;
	if (n == 0) return 1;
	if (m > 0xFFFE) return 0;
	HQS_GROW(sp, sp_cap, n);
	HQS_GROW(act, act_cap, n);
	n = 0;
	for (u32 i = 0; i < m; i++)
	{
		// A span equal to one of the sub-row above extends that rect.
		size_t pa = 0, pb = 0;   // act[pa .. pb): the rects of the sub-row above
		for (int r = 0; r < it[i].rows; r++)
		{
			const HqsRow w = hqs_row[it[i].at + r];
			const int y = it[i].y0 + r;
			size_t p = pa, nb = 0;
			static u32* cur = NULL; static size_t cur_cap = 0;
			HQS_GROW(cur, cur_cap, w.b - w.a + 1);
			for (u32 s = w.a; s < w.b; s++)
			{
				const HqsSub* u = &hqs_sub[s];
				while (p < pb && sp[act[p]].x0 < u->x0) p++;
				if (p < pb && sp[act[p]].x0 == u->x0 && sp[act[p]].x1 == u->x1)
				{
					sp[act[p]].y1 = y + 1;
					cur[nb++] = act[p];
					continue;
				}
				const HqsSpan v = { u->x0, y, u->x1, y + 1, i };
				if (v.x0 < xl) xl = v.x0;
				if (v.x1 > xr) xr = v.x1;
				cur[nb++] = (u32) n;
				sp[n++] = v;
			}
			memcpy(act, cur, nb * sizeof(u32));
			pa = 0; pb = nb;
		}
	}
	xl >>= 2;
	const size_t words = (size_t) ((xr >> 2) + 1 - xl) / 64 + 1;
	HQS_GROW(bit, bit_cap, words);
	HQS_GROW(rank, rank_cap, words);
	memset(bit, 0, words * sizeof(uint64_t));
	if (m > 1) qsort(sp, n, sizeof(HqsSpan), hqs_span_cmp);
	size_t next = 0, na = 0;
	size_t ra = 0, rn = 0;   // open runs run[ra .. ra + rn)
	int y = 0;
	while (next < n || na != 0)
	{
		if (na == 0)
		{
			for (size_t i = 0; i < rn; i++) if (!hqs_paint_run(ctx, it, &run[ra + i], y)) return 0;
			rn = 0;
			y = sp[next].y0 >> 2;
		}
		// Active spans, in item order.
		while (next < n && sp[next].y0 < 4 * y + 4)
		{
			size_t i = na++;
			for (; i > 0 && sp[act[i - 1]].item > sp[next].item; i--) act[i] = act[i - 1];
			act[i] = (u32) next++;
		}
		int step = next < n ? (sp[next].y0 >> 2) - y : 0x7FFFFFFF;
		for (size_t i = 0; i < na; i++)
		{
			const HqsSpan* s = &sp[act[i]];
			if (s->y0 > 4 * y || s->y1 < 4 * y + 4) step = 1;
			else if ((s->y1 >> 2) - y < step) step = (s->y1 >> 2) - y;
			const int c[4] = { (s->x0 >> 2) - xl, ((s->x0 + 3) >> 2) - xl, (s->x1 >> 2) - xl, ((s->x1 + 3) >> 2) - xl };
			for (int j = 0; j < 4; j++) bit[c[j] >> 6] |= 1ull << (c[j] & 63);
		}
		size_t nb = 0;
		HQS_GROW(bp, bp_cap, 4 * na);
		for (size_t w = 0; w < words; w++)
		{
			rank[w] = (int) nb;
			for (uint64_t v = bit[w]; v != 0; v &= v - 1) bp[nb++] = xl + (int) (64 * w) + __builtin_ctzll(v);
		}
		// Who owns the sub-pixels: 16 per cell [bp[c], bp[c + 1]).
		HQS_GROW(own, own_cap, 16 * nb);
		memset(own, 0, 16 * nb * sizeof(u16));
		for (size_t i = 0; i < na; i++)
		{
			const HqsSpan* s = &sp[act[i]];
			const int b0 = (s->x0 >> 2) - xl;
			const size_t lo = (size_t) rank[b0 >> 6] + (size_t) __builtin_popcountll(bit[b0 >> 6] & ((1ull << (b0 & 63)) - 1));
			for (size_t c = lo; c + 1 < nb && bp[c] * 4 < s->x1; c++)
			{
				const int q0 = bp[c] * 4 < s->x0 ? s->x0 & 3 : 0;
				const int q1 = bp[c + 1] * 4 > s->x1 && bp[c + 1] - bp[c] == 1 ? s->x1 & 3 : 4;
				for (int j = 0; j < 4; j++)
					if (4 * y + j >= s->y0 && 4 * y + j < s->y1)
						for (int q = q0; q < q1; q++) own[16 * c + 4 * j + q] = (u16) (s->item + 1);
			}
		}
		memset(bit, 0, words * sizeof(uint64_t));
		// Runs of this row; one that repeats the run above extends it.
		const size_t rb = ra + rn;
		HQS_GROW(run, run_cap, rb + nb);
		size_t nr = 0, p = 0;
		for (size_t c = 0; c + 1 < nb;)
		{
			HqsRun r;
			memcpy(r.pat, own + 16 * c, sizeof(r.pat));
			r.x0 = bp[c];
			size_t e = c + 1;
			while (e + 1 < nb && memcmp(own + 16 * e, r.pat, sizeof(r.pat)) == 0) e++;
			r.x1 = bp[e];
			c = e;
			if ((r.pat[0] | r.pat[1] | r.pat[2] | r.pat[3]) == 0) continue;
			r.y0 = y;
			while (p < rn && run[ra + p].x0 < r.x0)
				if (!hqs_paint_run(ctx, it, &run[ra + p++], y)) return 0;
			if (p < rn && run[ra + p].x0 == r.x0)
			{
				if (run[ra + p].x1 == r.x1 && memcmp(run[ra + p].pat, r.pat, sizeof(r.pat)) == 0) r.y0 = run[ra + p].y0;
				else if (!hqs_paint_run(ctx, it, &run[ra + p], y)) return 0;
				p++;
			}
			run[rb + nr++] = r;
		}
		while (p < rn) if (!hqs_paint_run(ctx, it, &run[ra + p++], y)) return 0;
		memmove(run, run + rb, nr * sizeof(HqsRun));
		ra = 0; rn = nr;
		y += step;
		size_t left = 0;
		for (size_t i = 0; i < na; i++) if (sp[act[i]].y1 > 4 * y) act[left++] = act[i];
		na = left;
	}
	for (size_t i = 0; i < rn; i++) if (!hqs_paint_run(ctx, it, &run[ra + i], y)) return 0;
	return 1;
}

#if HQM
static int hqm_clip(const HqsItem* it, u32 m);
static int hqm_is_cut(const WebGPURenderContext* ctx, size_t offset, size_t n);
static void hqm_bind_draw(WebGPURenderContext* ctx);
#endif

#if SCN
static void scn_record_start(void);
static void scn_record(const HqsItem* it, u32 m);
static size_t scn_record_size(void);
static u32* scn_rec = NULL;            // the object being composed
static int scn_soup = 0;               // it has parts that were not scanned: no record
#define SCN_RECORD scn_rec
#define SCN_RECORD_SIZE scn_record_size()
static int scn_filter_ran = 0, scn_filtered = 0;   // a filter's picture is in the layer; the next draw is that
static int scn_cached = 0;             // an AVM2 or AVM1 cacheAsBitmap group is open
static int scn_cab_next = 0, scn_cab_n = 0;   // the next layer is a cached clip's (render_webgpu_cab_blended); how many are open
static void scn_cache_open(void);
static void scn_merge(void);
static void scn_break(WebGPURenderContext* ctx, int first);
static struct { const u32* rec; size_t n; int set; uint64_t id[2]; } scn_next;   // render_webgpu_draw_shape's draw is a scanned one
static void scn_before(WebGPURenderContext* ctx, const u32* rec, size_t rn, const uint64_t id[2], u32 transform_id, u32 cxform_id);
static void scn_after(WebGPURenderContext* ctx, size_t offset, size_t n, u32 transform_id);
#else
#define SCN_RECORD NULL
#define SCN_RECORD_SIZE 0
#endif

// Composes the items group by group: a translucent stroke starts a new one.
static int hqs_compose_all(const WebGPURenderContext* ctx, const HqsItem* it, u32 m, const double k[7])
{
	u32 a = 0;
#if HQM
	if (hqm_now != NULL && !hqm_clip(it, m)) return 0;
#endif
	hqs_set_inverse(k);
#if SCN
	scn_record(it, m);
#endif
	for (u32 i = 1; i <= m; i++)
		if (i == m || it[i].breaks)
		{
			if (!hqs_bands(ctx, it + a, i - a) && !hqs_compose(ctx, it + a, i - a)) return 0;
			a = i;
		}
	return 1;
}

// The device affine of a slot: kd as drawn (px), k on the 4 x 4 grid.
static int hqs_affine(const WebGPURenderContext* ctx, u32 transform_id, double kd[7], double k[7], double* scale)
{
	if (!stroke_device_affine(ctx, transform_id, kd, scale) || lowq_scan_divided(transform_id)) return 0;
	if (!(fabs(kd[0] * kd[4] - kd[1] * kd[3]) > 1e-12)) return 0;
	hqs_frame[0] = hqs_frame[1] = 0;
	hqs_phase[0] = hqs_phase[1] = 0;
	lqs_stage_o[0] = 2.0 * (double) ctx->width * (1.0 + (double) hairline_stage[12]);
	lqs_stage_o[1] = 2.0 * (double) ctx->height * (1.0 - (double) hairline_stage[13]);
	if (hqs_on() == 2 && fabs(kd[2]) < 1.0e6 && fabs(kd[5]) < 1.0e6)
		for (int c = 0; c < 2; c++)
		{
			const int q = (int) lqs_rhe(4.0 * kd[2 + 3 * c] - lqs_stage_o[c]);   // as lqs_pt rounds it
			hqs_frame[c] = q >> 2;
			hqs_phase[c] = q & 3;
			kd[2 + 3 * c] -= hqs_frame[c];
		}
	for (int i = 0; i < 6; i++) k[i] = 4.0 * kd[i];
	k[6] = kd[6];
	return 1;
}

static void hqs_begin(const WebGPURenderContext* ctx)
{
	lqs_cross_n = 0;
	lqs_fail = 0;
	lqs_x0 = -4 * (int) ctx->width; lqs_x1 = 8 * (int) ctx->width;
	lqs_y0 = -4 * (int) ctx->height; lqs_y1 = 8 * (int) ctx->height;
	lqs_high = 1;
	lqs_strip = 0;
	lqs_at[0] = 4 * hqs_frame[0]; lqs_at[1] = 4 * hqs_frame[1];
	if (hqs_on() == 2)
	{
		lqs_x0 = lqs_y0 = -16384; lqs_x1 = lqs_y1 = 16384;
	}
}

// --- Cache of scanned shapes, by a hash of all that goes into the vertices.
// n vertices, rn words of band data (each 16 bytes), sn u32 for the scene (scn_record); bad = not scannable
// curves: the box of what lqs_bent stepped in float, tag: where on the stage it was (hqs_find_at);
// soup = holds triangles that the stroke pass has placed: right for this translation only
typedef struct { uint64_t key[2]; u32* v; size_t n, rn, sn; int curves[4]; uint64_t tag; u32 made, used; u8 bad, soup; } HqsKept;
#define HQS_KEPT_SLOTS 4096        // see hqs_slot
#define HQS_KEPT_MAX (48u << 20)   // bytes; then the cache starts again
static HqsKept* hqs_kept = NULL;   // made with the first shape: 160 KB in the browser, which "fast" never needs
static size_t hqs_kept_bytes = 0;

static void hqs_hash(uint64_t h[2], const void* data, size_t n)
{
	const u32* p = (const u32*) data;
	for (size_t i = 0; i < n / 4; i++)
	{
		h[0] = (h[0] ^ p[i]) * 0x9E3779B97F4A7C15ull; h[0] ^= h[0] >> 32;
		h[1] = (h[1] + p[i]) * 0xC2B2AE3D27D4EB4Full; h[1] ^= h[1] >> 29;
	}
}

// > 0 while an AVM2 object with cacheAsBitmap draws straight to the stage. Flash
// draws it into its cache first, a transparent layer. AVM1 marks the matrix
// instead (tag.c cab_snap_in_place, m[11]).
static int hqs_cached = 0;

#if HQM
typedef struct HqmMask   // sub-row r has the intervals iv[row[r - y0] .. row[r - y0 + 1])
{
	uint64_t key[2];   // of the content
	int y0, y1;
	u32* row; size_t row_cap;
	int (*iv)[2]; size_t iv_cap;
} HqmMask;
#endif

static void hqs_hash_place(uint64_t h[2], const double kd[7], u32 transform_id, u32 cxform_id, const WebGPURenderContext* ctx)
{
	const float a = hqs_cxform_alpha(ctx, cxform_id);
	hqs_layer = ctx->offscreen_depth > 0 || hqs_cached > 0 || hairline_xform[(size_t) transform_id * 16 + 11] == 1.0f ? 0x80000000u : 0u;
	hqs_hash(h, &hqs_layer, sizeof(hqs_layer));
	hqs_hash(h, kd, 7 * sizeof(double));
	hqs_hash(h, lqs_stage_o, sizeof(lqs_stage_o));
	hqs_hash(h, &a, sizeof(a));
#if HQM
	if (hqm_now != NULL) hqs_hash(h, hqm_now->key, sizeof(hqm_now->key));
#endif
}

// The key of a shape: of its translation only the phase counts (hqs_affine).
static void hqs_hash_shape(uint64_t h[2], const double kd[7], u32 transform_id, u32 cxform_id, const WebGPURenderContext* ctx)
{
	double q[7];
	memcpy(q, kd, sizeof(q));
	if (hqs_on() == 2) { q[2] = hqs_phase[0]; q[5] = hqs_phase[1]; }
	hqs_hash_place(h, q, transform_id, cxform_id, ctx);
}

#ifdef RENDER_COUNTERS
#define HQS_COUNT(e, near) (g_rc[(e) != NULL ? RC_KEPT : RC_SCAN]++, g_rc[RC_NEAR] += (near))
#else
#define HQS_COUNT(e, near) ((void) 0)
#endif
// A key has two places, so that two shapes of one frame do not drive each other out.
static HqsKept* hqs_slot(const uint64_t h[2])
{
	return &hqs_kept[((h[0] ^ h[1]) * 0x9E3779B97F4A7C15ull) >> 52];
}
static HqsKept* hqs_find(const uint64_t h[2])
{
	if (hqs_kept == NULL) return NULL;
	HqsKept* e = hqs_slot(h);
	if (e->key[0] != h[0] || e->key[1] != h[1]) e = hqs_kept + ((e - hqs_kept) ^ 1);
	if (e->key[0] != h[0] || e->key[1] != h[1]) return NULL;
	e->used = hqs_clock;
	return e;
}

// Under a root of version 13 or more lqs_bent adds up its steps in float on the stage, so its ties
// depend on the place. But a sum of floats is the same 4 n quarter px further while it stays between
// the same two powers of two: there the grid of the floats is the same, and the step is a multiple of it.
// So the place of a picture is, for x and for y, the power of two its curves lie above, or, where they
// lie across one, the frame itself.
static uint64_t hqs_place_tag(const int curves[4], const int frame[2])
{
	uint64_t tag = 1;
	if (curves[0] > curves[2]) return tag;
	for (int c = 0; c < 2; c++)
	{
		const s64 lo = (s64) curves[c] + 4 * (s64) frame[c], hi = (s64) curves[2 + c] + 4 * (s64) frame[c];
		const s64 a = lo > 0 ? lo : -hi, b = lo > 0 ? hi : -lo;
		int p = 0;
		while (a >> p > 1) p++;
		tag = tag * 0x100000001B3ull + (a > 0 && b >> p <= 1 ? (uint64_t) p : 64u + (uint64_t) (u32) frame[c]);
	}
	return tag;
}

static uint64_t hqs_soup_tag(const double kd[7])
{
	uint64_t t[2] = { 1, 2 };
	const double q[2] = { floor(kd[2] * 1024.0 + 0.5), floor(kd[5] * 1024.0 + 0.5) };
	hqs_hash(t, q, sizeof(q));
	return t[0];
}

// 1 = this picture was asked for three frames ago or before; else it is noted.
static int hqs_seen(uint64_t key)
{
	static struct { uint64_t key; u32 clock; } seen[1024];
	const size_t i = (key ^ key >> 32) & 1023;
	if (seen[i].key == key) return hqs_clock - seen[i].clock >= 3;
	seen[i].key = key; seen[i].clock = hqs_clock;
	return 0;
}

// What names the picture that e holds; e = NULL: nothing does.
static void hqs_id(uint64_t id[2], const HqsKept* e)
{
	static uint64_t no = 0;
	id[0] = e != NULL ? e->key[0] : ++no;
	id[1] = e != NULL ? e->key[1] ^ e->tag : 0;
}

#define HQS_NEW_FEW 16

// hqs_find for something drawn in `frame`; h becomes the key to keep it under. Where the picture depends
// on the place and that place is new, the one from another place does for three frames if there is much
// to scan (HQS_NEW_FEW): it is a few sub-pixels off, and an object that moves on would be scanned in
// every frame. What stands is exact.
static HqsKept* hqs_find_at(uint64_t h[2], const int frame[2], const double kd[7])
{
	HqsKept* e = hqs_find(h);
	int near = 0;
	if (e != NULL && !e->bad && (e->soup || e->curves[0] <= e->curves[2]))
	{
		const uint64_t tag = hqs_place_tag(e->curves, frame) ^ (e->soup ? hqs_soup_tag(kd) : 0);
		if (tag != e->tag)
		{
			hqs_hash(h, &tag, sizeof(tag));
			HqsKept* o = hqs_find(h);
			near = o == NULL && hqs_new[0] > HQS_NEW_FEW && !e->soup && e->made != hqs_clock && !hqs_seen(h[0]);
			if (!near) e = o;
		}
	}
	hqs_new[1] += e == NULL || near;
	HQS_COUNT(e, near);
	return e;
}

// Keeps hqs_v and hqs_r (n = 0: only the verdict), scanned in hqs_frame; soup = kd if triangles are in it.
static void hqs_keep(const uint64_t h[2], size_t n, int bad, const double* soup)
{
	const size_t rn = n != 0 ? hqs_rn : 0, sn = n != 0 ? SCN_RECORD_SIZE : 0, bytes = (n + rn) * 16 + sn * 4;
	if (hqs_kept == NULL && (hqs_kept = (HqsKept*) calloc(HQS_KEPT_SLOTS, sizeof(HqsKept))) == NULL) return;
	if (hqs_kept_bytes + bytes > HQS_KEPT_MAX)
	{
		for (int i = 0; i < HQS_KEPT_SLOTS; i++) free(hqs_kept[i].v);
		memset(hqs_kept, 0, HQS_KEPT_SLOTS * sizeof(HqsKept));
		hqs_kept_bytes = 0;
		if (bytes > HQS_KEPT_MAX) return;
	}
	HqsKept* e = hqs_find(h);
	if (e == NULL)
	{
		e = hqs_slot(h);
		HqsKept* o = hqs_kept + ((e - hqs_kept) ^ 1);
		if (o->used < e->used) e = o;
	}
	hqs_kept_bytes -= (e->n + e->rn) * 16 + e->sn * 4;
	free(e->v);
	memset(e, 0, sizeof(*e));
	if (n != 0)
	{
		e->v = (u32*) malloc(bytes);
		if (e->v == NULL) return;
		memcpy(e->v, hqs_v, n * 16);
		if (rn != 0) memcpy(e->v + n * 4, hqs_r, rn * 16);
		if (sn != 0) memcpy(e->v + (n + rn) * 4, SCN_RECORD, sn * 4);
	}
	e->n = n;
	e->rn = rn;
	e->sn = sn;
	e->bad = (u8) bad;
	memcpy(e->curves, lqs_curves, sizeof(e->curves));
	e->soup = soup != NULL;
	e->tag = hqs_place_tag(e->curves, hqs_frame) ^ (soup != NULL ? hqs_soup_tag(soup) : 0);
	e->made = e->used = hqs_clock;
	e->key[0] = h[0]; e->key[1] = h[1];
	hqs_kept_bytes += bytes;
}

// Scans a stroke of w_px device px into lqs_span; 0 = keep the triangles.
static int hqs_stroke(const WebGPURenderContext* ctx, const float (*path)[3], u32 n, double x0, double y0,
                      double w_px, int hinted, u32 style, const double k[7])
{
	const int u = (int) floor(4.0 * w_px + 0.5);
	int W = 0;
	if (hinted) W = u / 4 < 1 ? 1 : u / 4;
	else if (u <= 4) W = 1;
	else if (u == 8) W = 2;
	else if (u == 12) W = 3;
	int pen = W ? 4 * W : 2 * (u / 2);
	if (pen < 4) pen = 4;
	hqs_begin(ctx);
	lqs_snap = W;
	lqs_snap_pts = hinted;
	const int ok = lqs_stroke(path, n, x0, y0, pen, style & ~LQS_FULL_JOIN, k) && hqs_fill(1);
	lqs_snap = lqs_snap_pts = 0;
	return ok;
}

// Stages n vertices and rn words of band data; 0 = no room.
static int hqs_stage(WebGPURenderContext* ctx, const u32* v, size_t n, const u32* r, size_t rn, size_t* offset)
{
	if ((rn != 0 && ctx->dyn_vtx_staging == NULL) || !dyn_vtx_room(ctx, n + rn)) return 0;
	const u32 base = ctx->dynamic_vertex_base + ctx->dynamic_vertex_used;
	if (rn != 0)
	{
		// The place of the rows goes in first: what did not change since the last frame is not sent.
		static u32* s = NULL; static size_t s_cap = 0;
		HQS_GROW(s, s_cap, n * 4);
		memcpy(s, v, n * 4 * sizeof(u32));
		for (size_t i = 0; i < n; i++) if ((s[i * 4 + 2] & HQS_BAND) == HQS_BAND) s[i * 4 + 3] += base + (u32) n;
		stage_dyn_verts(ctx, base + (u32) n, r, (u32) rn);
		v = s;
	}
	if (n != 0) stage_dyn_verts(ctx, base, v, (u32) n);
	ctx->dynamic_vertex_used += (u32) (n + rn);
	*offset = base;
	return 1;
}

static HqsItem* hqs_items = NULL;
static size_t hqs_item_cap = 0;

// render_webgpu_draw_shape's pass for a TIMELINE draw: as lowq_scan_restage,
// but the runs between two unscanned pieces are composed together.
static void hqs_restage(WebGPURenderContext* ctx, size_t offset, size_t* num_verts,
                        size_t* src, u32 transform_id, u32 cxform_id)
{
	*src = offset;
#if HIGH_SCAN
	if (scan_fills == NULL) return;
	const size_t nv = *num_verts, end = offset + nv;
	u32 f0 = 0, hi = scan_fill_n;
	while (f0 < hi)
	{
		const u32 mid = f0 + (hi - f0) / 2;
		if (scan_fills[mid][0] < offset) f0 = mid + 1;
		else hi = mid;
	}
	u32 f1 = f0;
	while (f1 < scan_fill_n && scan_fills[f1][0] + scan_fills[f1][1] <= end) f1++;
	u32 s0 = 0, s1 = 0;
	if (hairline_run_n != 0 && scan_stroke_paths != NULL)
	{
		hi = hairline_run_n;
		while (s0 < hi)
		{
			const u32 mid = s0 + (hi - s0) / 2;
			if (hairline_runs[mid][0] < offset) s0 = mid + 1;
			else hi = mid;
		}
		s1 = s0;
		while (s1 < hairline_run_n && hairline_runs[s1][0] + hairline_runs[s1][1] <= end) s1++;
	}
	if (f1 == f0 && s1 == s0) return;
	double kd[7], k[7], scale = 0.0;
	if (!hqs_affine(ctx, transform_id, kd, k, &scale)) return;
	uint64_t h[2] = { 1, 2 };
	const u32 range[2] = { (u32) offset, (u32) nv };
	hqs_hash(h, range, sizeof(range));
	hqs_hash_shape(h, kd, transform_id, cxform_id, ctx);
	const HqsKept* kept = hqs_find_at(h, hqs_frame, kd);
	if (kept != NULL)
	{
		if (!kept->bad && hqs_stage(ctx, kept->v, kept->n, kept->v + kept->n * 4, kept->rn, src))
		{
			*num_verts = kept->n;
#if SCN
			scn_next.rec = kept->v + (kept->n + kept->rn) * 4; scn_next.n = kept->sn; scn_next.set = 1;
			hqs_id(scn_next.id, kept);
#endif
		}
		return;
	}
	// Pieces that are not scanned come from the stroke pass's copy.
	const u32 used = ctx->dynamic_vertex_used;
	size_t copy = offset;
	const u32* from = (const u32*) ctx->shape_data + offset * 4;
	HqsItem* q = (HqsItem*) hqs_grow(hqs_items, &hqs_item_cap, (size_t) (f1 - f0) + (s1 - s0), sizeof(HqsItem));
	if (q == NULL) return;
	hqs_items = q;
	hqs_vn = hqs_rn = 0;
#if SCN
	scn_record_start();
#endif
	u32 m = 0, layer = 0;
	int scanned = 0, done = 0, soup = 0;
	lqs_curves_none();
	hqs_sub_n = hqs_row_n = 0;
	size_t at = 0;   // vertices of the range dealt with
	for (u32 f = f0, s = s0; !done;)
	{
		size_t vs = nv, vn = 0;
		int ok = 0, over = 0;   // over = may cover earlier items
		if (f < f1 && (s >= s1 || scan_fills[f][0] < hairline_runs[s][0]))
		{
			const u32* d = scan_fills[f++];
			over = m != 0 && d[4] >> 16 != layer;
			layer = d[4] >> 16;
			vs = d[0] - offset; vn = d[1];
			hqs_begin(ctx);
			ok = lqs_path(scan_paths + d[2], d[3], (int) (d[4] >> 16), d[4] & 0xFFFFu, k) && hqs_fill((int) d[5]);
		}
		else if (s < s1)
		{
			const u32* d = scan_stroke_paths[s];
			vs = hairline_runs[s][0] - offset; vn = hairline_runs[s][1];
			union { float f; u32 u; } x, y;
			x.u = d[2]; y.u = d[3];
			ok = hqs_stroke(ctx, scan_paths + d[0], d[1], x.f, y.f, lowq_scan_run_width(s, kd, scale),
			                hairline_run_flags != NULL && (hairline_run_flags[s] & 1u), d[4], k);
			over = 1;
			s++;
		}
		// A piece that is not scanned: what came before it is painted first.
		if (vs > at || !ok)
		{
			if (!hqs_compose_all(ctx, hqs_items, m, kd)) break;
			m = 0;
			const size_t upto = ok ? vs : vs + vn;
			if (upto > at) soup = 1;
#if SCN
			if (upto > at) scn_soup = 1;
#endif
			if (over && !ok && copy == offset)
			{
				copy = hairline_restage(ctx, offset, nv, transform_id);
				if (copy != offset)
				{
					if (ctx->dyn_vtx_staging == NULL) break;
					from = ctx->dyn_vtx_staging + (copy - ctx->dynamic_vertex_base) * 4;
				}
			}
			u32* v = (u32*) hqs_grow(hqs_v, &hqs_vcap, hqs_vn + (upto - at), 4 * sizeof(u32));
			if (v == NULL) break;
			hqs_v = v;
			memcpy(v + hqs_vn * 4, from + at * 4, (upto - at) * 4 * sizeof(u32));
			hqs_vn += upto - at;
			at = upto;
		}
		if (ok)
		{
			hqs_items[m++] = hqs_item(ctx, from[vs * 4 + 2], from[vs * 4 + 3], cxform_id, over);
			at = vs + vn;
			scanned = 1;
		}
		done = vn == 0;
	}
	ctx->dynamic_vertex_used = used;   // the copy is in hqs_v now
	if (!done) return;
	hqs_keep(h, scanned ? hqs_vn : 0, !scanned, soup ? kd : NULL);
	if (scanned && hqs_stage(ctx, hqs_v, hqs_vn, hqs_r, hqs_rn, src))
	{
		*num_verts = hqs_vn;
#if SCN
		scn_next.rec = scn_rec; scn_next.n = scn_record_size(); scn_next.set = 1;
		hqs_id(scn_next.id, hqs_find(h));
#endif
	}
#else
	(void) ctx; (void) offset; (void) src; (void) num_verts; (void) transform_id; (void) cxform_id;
#endif
}

// --- Drawing API: one draw per path. Between render_webgpu_hq_group(ctx, 1) and
// (ctx, 0) the paths of one object wait, so that they are composed together;
// hqs_flush paints them, before anything else is drawn. A path that was scanned
// before is not scanned again unless the whole object has to be.
typedef struct { const float (*path)[3]; u32 n, style; int stroke, nonzero, hinted; double w_px; u32 sx, sy; int done, curves[4]; } HqsPath;
static struct { u32 m, transform_id, cxform_id; int open, defer, frame[2]; double kd[7], k[7]; uint64_t h[2]; } g_hqs;
static HqsPath* hqs_paths = NULL;
static size_t hqs_path_cap = 0;

// Scans path i of the waiting object into hqs_items[i].
static int hqs_scan_path(const WebGPURenderContext* ctx, u32 i)
{
	const HqsPath* p = &hqs_paths[i];
	lqs_curves_none();
	if (p->stroke)
	{
		if (!hqs_stroke(ctx, p->path, p->n, p->path[0][1], p->path[0][2], p->w_px, p->hinted, p->style, g_hqs.k)) return 0;
	}
	else
	{
		hqs_begin(ctx);
		if (!lqs_path(p->path, p->n, -1, 0, g_hqs.k) || !hqs_fill(p->nonzero)) return 0;
	}
	hqs_items[i] = hqs_item(ctx, p->sx, p->sy, g_hqs.cxform_id, p->stroke || !lqs_morph);
	hqs_paths[i].done = 1;
	memcpy(hqs_paths[i].curves, lqs_curves, sizeof(lqs_curves));
	return 1;
}

static void filter_ext_note_draw(const WebGPURenderContext* ctx, size_t offset, size_t n, u32 transform_id);
static void hqs_draw(WebGPURenderContext* ctx, const u32* v, size_t n, const u32* r, size_t rn, const u32* rec, size_t sn, const uint64_t id[2], u32 transform_id, u32 cxform_id)
{
	size_t offset = 0;
	(void) rec; (void) sn; (void) id;
	if (n == 0 || !hqs_stage(ctx, v, n, r, rn, &offset)) return;
	filter_ext_note_draw(ctx, offset, n, transform_id);   // a filter crops to what is noted
#if HQM
	if (!hqm_is_cut(ctx, offset, n)) hqm_bind_draw(ctx);   // "advanced" text
#endif
	wgpuRenderPassEncoderSetVertexBuffer(ctx->render_pass, 0, ctx->vertex_buffer,
	                                     (uint64_t) offset * 16, (uint64_t) n * 16);
#if SCN
	scn_before(ctx, rec, sn, id, transform_id, cxform_id);
#endif
	const int premul = fill_premul_bind(ctx, v, n);
	wgpuRenderPassEncoderDraw(ctx->render_pass, (u32) n, 1, 0, transform_id | (cxform_id << 16));
	if (premul) restore_draw_pipeline(ctx);
#if SCN
	scn_after(ctx, offset, n, transform_id);
#endif
}

#if HIGH_SCAN
static struct { size_t runs, points; u32 transform_id, cxform_id, sx, sy; uint64_t h[2]; } g_hqt;
static int hqs_text_flush(WebGPURenderContext* ctx);
#endif
static void hqs_flush(WebGPURenderContext* ctx)
{
#if HIGH_SCAN
	if (g_hqt.runs != 0) hqs_text_flush(ctx);
#endif
	if (g_hqs.m == 0) return;
	const u32 m = g_hqs.m;
	const u32 *v = NULL, *r = NULL, *rec = NULL;
	size_t n = 0, rn = 0, sn = 0;
	uint64_t id[2];
	g_hqs.m = 0;
	const int frame[2] = { hqs_frame[0], hqs_frame[1] };   // that of the shape that comes next
	memcpy(hqs_frame, g_hqs.frame, sizeof(hqs_frame));
	int ok = 1;
	const HqsKept* kept = hqs_find_at(g_hqs.h, hqs_frame, g_hqs.kd);
	if (kept != NULL) { v = kept->v; n = kept->n; r = v + n * 4; rn = kept->rn; rec = r + rn * 4; sn = kept->sn; }
	else
	{
		for (u32 i = 0; i < m && ok; i++) ok = hqs_paths[i].done || hqs_scan_path(ctx, i);
		hqs_vn = hqs_rn = 0;
#if SCN
		scn_record_start();
#endif
		ok = ok && hqs_compose_all(ctx, hqs_items, m, g_hqs.kd);
		if (ok)
		{
			lqs_curves_none();
			for (u32 i = 0; i < m; i++)
				for (int c = 0; c < 4; c++)
					if (c < 2 ? hqs_paths[i].curves[c] < lqs_curves[c] : hqs_paths[i].curves[c] > lqs_curves[c]) lqs_curves[c] = hqs_paths[i].curves[c];
			hqs_keep(g_hqs.h, hqs_vn, 0, NULL);
			v = hqs_v; n = hqs_vn;
			r = hqs_r; rn = hqs_rn;
			rec = SCN_RECORD; sn = SCN_RECORD_SIZE;
		}
	}
	hqs_id(id, kept != NULL ? kept : hqs_find(g_hqs.h));
	if (ok) hqs_draw(ctx, v, n, r, rn, rec, sn, id, g_hqs.transform_id, g_hqs.cxform_id);
	memcpy(hqs_frame, frame, sizeof(hqs_frame));
}

// Text at HIGH. A run of glyphs comes in lowq_scan_glyphs' format; the runs of one
// text object wait like the paths of a drawing (render_webgpu_hq_group), because
// Flash paints them as one shape: where two letters meet in a pixel their
// sub-pixels add up, whatever their colours (visual/edittext/edittext_selection_color:
// selected letters beside plain ones). The rule is that of LOW on the 4 x 4 grid: the text object's
// translation T, the pen relative to T and the outline relative to the pen each
// round to 1/4 px, ties to even. {11, a, b}, {12, c, d} in front of a glyph: its
// outline is in font units, which this matrix takes to path space.
// Curves: lqs_high. Flash Player 32, regression/avm2_text_high.
#if HIGH_SCAN
typedef struct { size_t at; u32 n; double kd[7]; int frame[2]; u32 sx, sy; int light; } HqsTextRun;
static HqsTextRun* hqt_runs = NULL;
static size_t hqt_run_cap = 0;
static float (*hqt_points)[3] = NULL;
static size_t hqt_point_cap = 0;

// The rows of the glyphs scanned so far, one entry each.
typedef struct { int y0, rows; size_t at; } HqtPart;
static HqtPart* hqt_part = NULL;
static size_t hqt_part_n = 0, hqt_part_cap = 0;

// Joins the glyphs into one item for hqs_item: a sub-pixel that two letters share
// counts once.
static int hqt_join(void)
{
	static HqsSub* s = NULL; static size_t s_cap = 0;
	static u32* at = NULL; static size_t at_cap = 0;
	int lo = 0x7FFFFFFF, hi = -0x7FFFFFFF;
	hqs_last.y0 = hqs_last.rows = 0;
	hqs_last.at = hqs_row_n;
	for (size_t i = 0; i < hqt_part_n; i++)
	{
		const HqtPart* p = &hqt_part[i];
		if (p->rows == 0) continue;
		if (p->y0 < lo) lo = p->y0;
		if (p->y0 + p->rows > hi) hi = p->y0 + p->rows;
	}
	if (hi <= lo) return 1;
	const size_t rows = (size_t) (hi - lo);
	HQS_GROW(at, at_cap, rows + 2);
	memset(at, 0, (rows + 2) * sizeof(u32));
	for (size_t i = 0; i < hqt_part_n; i++)
		for (int r = 0; r < hqt_part[i].rows; r++)
			at[hqt_part[i].y0 + r - lo + 2] += hqs_row[hqt_part[i].at + (size_t) r].b - hqs_row[hqt_part[i].at + (size_t) r].a;
	for (size_t r = 1; r < rows + 2; r++) at[r] += at[r - 1];
	const size_t n = at[rows + 1];
	HQS_GROW(s, s_cap, n + 1);
	HQS_GROW(hqs_row, hqs_row_cap, hqs_row_n + rows);
	HQS_GROW(hqs_sub, hqs_sub_cap, hqs_sub_n + n);
	// at[r + 1] = where row r's next span goes; at the end, where row r ends.
	for (size_t i = 0; i < hqt_part_n; i++)
		for (int r = 0; r < hqt_part[i].rows; r++)
		{
			const HqsRow w = hqs_row[hqt_part[i].at + (size_t) r];
			const size_t y = (size_t) (hqt_part[i].y0 + r - lo);
			for (u32 q = w.a; q < w.b; q++) s[at[y + 1]++] = hqs_sub[q];
		}
	for (size_t r = 0; r < rows; r++)
	{
		const size_t from = hqs_sub_n;
		const u32 a = at[r], b = at[r + 1];
		for (u32 i = a + 1; i < b; i++)
		{
			const HqsSub v = s[i];
			u32 j = i;
			for (; j > a && s[j - 1].x0 > v.x0; j--) s[j] = s[j - 1];
			s[j] = v;
		}
		for (u32 i = a; i < b; i++)
		{
			if (hqs_sub_n > from && s[i].x0 <= hqs_sub[hqs_sub_n - 1].x1)
			{
				if (s[i].x1 > hqs_sub[hqs_sub_n - 1].x1) hqs_sub[hqs_sub_n - 1].x1 = s[i].x1;
			}
			else hqs_sub[hqs_sub_n++] = s[i];
		}
		hqs_row[hqs_row_n + r].a = (u32) from;
		hqs_row[hqs_row_n + r].b = (u32) hqs_sub_n;
	}
	hqs_last.y0 = lo;
	hqs_last.rows = (int) rows;
	hqs_row_n += rows;
	return 1;
}

// kd = the drawn affine in px. Appends the glyphs of the run to hqt_part, and the
// rects of its "advanced" glyphs to hqs_v. 0 = keep the triangles.
// As a mask (`mask`; hqm_scan) the same sub-pixels are appended to lqs_span instead.
static int hqs_glyph_run(WebGPURenderContext* ctx, const float (*path)[3], u32 n, const double kd[7], u32 sx, u32 sy, int mask)
{
	double k[7];
	for (int i = 0; i < 7; i++) k[i] = 4.0 * kd[i];
	double tx = k[2], ty = k[5], o[2] = { 0.0, 0.0 };
	u32 i = 0;
	const float* adv = FONT_RAMP_IS_ROW(path[0][0]) ? path[i++] : NULL;
	const float (*zone)[3] = NULL;
	if (path[i][0] == 13.0f) { zone = path + i; i += 2; }
	const int slot = path[i][0] == 8.0f ? (int) path[i++][1] : -1;
	if (path[i][0] == 9.0f || path[i][0] == 15.0f)
	{
		o[0] = path[i][1]; o[1] = path[i][2]; i++;
		tx = k[0] * o[0] + k[1] * o[1] + k[2];
		ty = k[3] * o[0] + k[4] * o[1] + k[5];
	}
	double ko[7], scale = 0.0;
	if (slot >= 0 && stroke_device_affine(ctx, (u32) slot, ko, &scale))
	{
		tx = 4.0 * (ko[2] - hqs_frame[0]);
		ty = 4.0 * (ko[5] - hqs_frame[1]);
	}
	while (i < n)
	{
		if (FONT_RAMP_IS_ROW(path[i][0])) { adv = path[i++]; zone = NULL; }
		if (i < n && path[i][0] == 13.0f) { zone = path + i; i += 2; }
		float unit[4];
		const float* units = NULL;
		if (slot >= 0) for (int c = 0; c < 4; c++) unit[c] = (float) k[c + (c >> 1)], units = unit;
		if (path[i][0] == 11.0f)
		{
			// Flash's matrix is 16.16; then twips to 1/4 px.
			double g[4];
			for (int c = 0; c < 4; c++) g[c] = rint(5.0 * k[c + (c >> 1)] * 65536.0) / 65536.0;
			const float a = path[i][1], b = path[i][2], c = path[i + 1][1], d = path[i + 1][2];
			unit[0] = (float) (a * g[0] + b * g[1]) * 0.2f; unit[1] = (float) (c * g[0] + d * g[1]) * 0.2f;
			unit[2] = (float) (a * g[2] + b * g[3]) * 0.2f; unit[3] = (float) (c * g[2] + d * g[3]) * 0.2f;
			units = unit;
			i += 2;
		}
		u32 j = i + 1;
		while (j < n && path[j][0] < 7.0f) j++;
		const float (*outline)[3] = path + i + 1;
		const double lx = path[i][1] - o[0], ly = path[i][2] - o[1];
		double pen[2] = { k[0] * path[i][1] + k[1] * path[i][2] + k[2], k[3] * path[i][1] + k[4] * path[i][2] + k[5] };
		if (!(fabs(pen[0]) < 1.0e6) || !(fabs(pen[1]) < 1.0e6)) return 0;
		const u32 m = j - i - 1;
		i = j;
		if (m == 0) continue;
		hqs_begin(ctx);
		if (adv != NULL && !mask && lqa_em(adv, kd) <= LQA_MAX_EM(adv))   // a mask is plain text
		{
			// On the stage, not in the frame: a half goes to the even px there.
			const int fx = hqs_frame[0], fy = hqs_frame[1];
			const double T[2] = { 0.25 * tx + fx, 0.25 * ty + fy }, ks[7] = { kd[0], kd[1], kd[2] + fx, kd[3], kd[4], kd[5] + fy, kd[6] };
			const size_t first = lqs_span_n;
			pen[0] = 0.25 * pen[0] + fx; pen[1] = 0.25 * pen[1] + fy;
			lqs_x0 = lqs_x0 / 4 + fx; lqs_x1 = lqs_x1 / 4 + fx; lqs_y0 = lqs_y0 / 4 + fy; lqs_y1 = lqs_y1 / 4 + fy;
			lqs_high = 0;   // the picture of LOW
			if (!lqa_glyph(ctx, adv, zone, outline, m, ks, pen, T, 4.0)) return 0;
			for (size_t s = first; s < lqs_span_n; s++)
			{
				const LowqSpan* p = &lqs_span[s];
				const u32 cov = p->lost != 0 ? (u32) (1024 + 256 - p->lost) : 0;
				if (!hqs_rect(p->x0 - fx, p->y0 - fy, p->x1 - fx, p->y1 - fy, (sx & 0x7FFFFu) | hqs_layer | cov << 20, sy)) return 0;
			}
			lqs_span_n = first;
			continue;
		}
		lqs_glyph_pen[0] = pen[0];
		lqs_glyph_pen[1] = pen[1];
		lqs_tie = 1.0 / 2048.0;
		lqs_glyph_px[0] = lqs_rhe(k[0] * lx + k[1] * ly) + lqs_rhe(tx);
		lqs_glyph_px[1] = lqs_rhe(k[3] * lx + k[4] * ly) + lqs_rhe(ty);
		lqs_glyph_on = 1;
		lqs_glyph_units = units;
		const int ok = lqs_path(outline, m, -1, 0, k) && (mask ? lqs_fill(1) : hqs_fill(1));
		lqs_glyph_on = 0;
		lqs_glyph_units = NULL;
		lqs_tie = 1.0 / 1024.0;
		if (!ok) return 0;
		if (mask) continue;
		HQS_GROW(hqt_part, hqt_part_cap, hqt_part_n + 1);
		const HqtPart part = { hqs_last.y0, hqs_last.rows, hqs_last.at };
		hqt_part[hqt_part_n++] = part;
	}
	return 1;
}

// Paints the waiting text. 0 = it cannot be scanned (one run only: draw the soup).
static int hqs_text_flush(WebGPURenderContext* ctx)
{
	if (g_hqt.runs == 0) return 1;
	const size_t runs = g_hqt.runs;
	const u32 transform_id = g_hqt.transform_id, cxform_id = g_hqt.cxform_id;
	g_hqt.runs = g_hqt.points = 0;
	// All runs in the frame of the first.
	const int frame[2] = { hqs_frame[0], hqs_frame[1] };   // the caller's
	memcpy(hqs_frame, hqt_runs[0].frame, sizeof(hqs_frame));
	const HqsKept* kept = hqs_find_at(g_hqt.h, hqs_frame, hqt_runs[0].kd);
	if (kept != NULL)
	{
		uint64_t id[2];
		hqs_id(id, kept);
		if (!kept->bad) hqs_draw(ctx, kept->v, kept->n, kept->v + kept->n * 4, kept->rn, kept->v + (kept->n + kept->rn) * 4, kept->sn, id, transform_id, cxform_id);
		memcpy(hqs_frame, frame, sizeof(hqs_frame));
		return !kept->bad;
	}
	int ok = 1;
	hqs_vn = hqs_rn = 0;
#if SCN
	scn_record_start();
#endif
	hqs_sub_n = hqs_row_n = hqt_part_n = 0;
	lqs_span_n = 0;   // "advanced" glyphs
	lqs_curves_none();
	hqs_set_inverse(hqt_runs[0].kd);
	HqsItem* q = (HqsItem*) hqs_grow(hqs_items, &hqs_item_cap, runs, sizeof(HqsItem));
	if (q != NULL) hqs_items = q; else ok = 0;
	u32 m = 0;   // items: neighbouring runs of one colour are one
	for (size_t r = 0; ok && r < runs; r++)
	{
		const size_t from = hqt_part_n;
		HqsTextRun* t = &hqt_runs[r];
		t->kd[2] += t->frame[0] - hqs_frame[0];
		t->kd[5] += t->frame[1] - hqs_frame[1];
		lqa_light = t->light;
		if (!hqs_glyph_run(ctx, (const float (*)[3]) hqt_points + t->at, t->n, t->kd, t->sx, t->sy, 0))
		{
			hqt_part_n = from;
			if (runs == 1) ok = 0;
		}
		if (r + 1 < runs && t[1].sx == t->sx && t[1].sy == t->sy) continue;
		ok = ok && hqt_join();
		if (ok) hqs_items[m++] = hqs_item(ctx, t->sx, t->sy, cxform_id, 0);
		hqt_part_n = 0;
	}
#if HQM
	if (ok && hqm_now != NULL) ok = hqm_clip(hqs_items, m);
#endif
#if SCN
	if (hqs_vn != 0) scn_soup = 1;   // "advanced" glyphs
	if (ok) scn_record(hqs_items, m);
#endif
	for (u32 i = 0, e; ok && i < m; i = e)
	{
		// Opaque colours are composed together, a translucent one alone.
		const int clear = hqs_items[i].A < 0.999f;
		for (e = i + 1; !clear && e < m && hqs_items[e].A >= 0.999f; e++) {}
		const size_t v0 = hqs_vn;
		ok = hqs_bands(ctx, hqs_items + i, e - i) || hqs_compose(ctx, hqs_items + i, e - i);
		// A translucent letter: also its full pixels take the shader's whole-level
		// alpha (alpha .5 is 127, not 127.5). A band takes it for its full pixels.
		for (size_t v = v0; ok && clear && v < hqs_vn; v++)
			if ((hqs_v[4 * v + 2] >> 20 & 0x7FFu) == 0) hqs_v[4 * v + 2] |= 1024u << 20;
	}
	lqs_span_n = 0;
	hqs_keep(g_hqt.h, ok ? hqs_vn : 0, !ok, NULL);
	uint64_t id[2];
	hqs_id(id, hqs_find(g_hqt.h));
	if (ok) hqs_draw(ctx, hqs_v, hqs_vn, hqs_r, hqs_rn, SCN_RECORD, SCN_RECORD_SIZE, id, transform_id, cxform_id);
	memcpy(hqs_frame, frame, sizeof(hqs_frame));
	return ok;
}
#endif

#if HIGH_SCAN
// The place of a glyph run in the key of hqs_kept, kq for the drawn affine and ko2 for
// the slot's (ko = NULL: no slot). hqs_glyph_run takes the translation T of the text only
// - as rhe(4 T) for plain glyphs, whose pens and outlines are placed relative to it;
// - for "advanced" ones as T rounded up to 1/4 px, plus whether that lies on an even or
//   on an odd px of the stage (lqa_glyph).
// The vertices round to whole px in the vertex stage (style bit 0x80000), so they are
// right for any T of the same phase. Text that moves then finds its picture again. Turned
// "advanced" text has its pens where they are, and keys on the affines themselves.
static int hqt_phase_key(const float (*path)[3], u32 n, const double kd[7], const int frame[2], const int apart[2],
                         const double ko[7], double kq[7], double ko2[7])
{
	static int on = -1;
	if (on < 0) on = lowq_scan_opt("SWF_TEXT_PHASE_KEY", 1);
	memcpy(kq, kd, 7 * sizeof(double));
	if (ko != NULL)
	{
		memcpy(ko2, ko, 7 * sizeof(double));
		ko2[2] -= frame[0]; ko2[5] -= frame[1];
	}
	if (!on || hqs_on() != 2 || n == 0) return 0;
	double o[2] = { 0.0, 0.0 };
	const float* adv = NULL;
	int advanced = 0;
	for (u32 i = 0; i < n; i++)
	{
		const float c = path[i][0];
		if (FONT_RAMP_IS_ROW(c)) adv = path[i];
		else if (c == 9.0f || c == 15.0f) { o[0] = path[i][1]; o[1] = path[i][2]; }
		else if (c == 7.0f && adv != NULL && lqa_em(adv, kd) <= LQA_MAX_EM(adv))
		{
			if (((int) adv[1] & 3) == 3 || fabs(kd[1]) > 1e-9 || fabs(kd[3]) > 1e-9) return 0;
			advanced = 1;
		}
	}
	// In the frame of the text's first run, as hqs_text_flush moves it there: `apart` is in it.
	const int first[2] = { frame[0] - apart[0], frame[1] - apart[1] };
	for (int c = 0; c < 2; c++)
	{
		const double k2 = 4.0 * (kd[2 + 3 * c] + apart[c]);
		const double t = ko != NULL ? 4.0 * (ko[2 + 3 * c] - first[c]) : 4.0 * kd[3 * c] * o[0] + 4.0 * kd[3 * c + 1] * o[1] + k2;
		double q = lqs_rhe(t);
		if (advanced) q += 4.0e6 * (floor(t + 0.5) - q + 4.0) + 6.4e7 * (first[c] & 1);
		if (ko == NULL) kq[2 + 3 * c] = q - 1.0e9;
		else
		{
			// The text's own translation is not read; its phase keeps the vertices within
			// a quarter px of where they were made.
			ko2[2 + 3 * c] = q - 1.0e9;
			kq[2 + 3 * c] = lqs_rhe(k2) - 2.0e9;
		}
	}
	return 1;
}
#endif

// Takes the glyph run handed over for the draw of `num_verts` vertices at
// `offset` (static text: in the static region); 0 = draw those instead.
static int hqs_glyphs(WebGPURenderContext* ctx, size_t offset, size_t num_verts, u32 transform_id, u32 cxform_id)
{
#if HIGH_SCAN
	const float (*path)[3] = g_lowq_next.path;
	const u32 n = g_lowq_next.n;
	if (path == NULL || n == 0 || path[0][0] < 7.0f) return 0;
	g_lowq_next.path = NULL;
	if (g_lowq_next.vertex_count != num_verts || num_verts == 0) return 0;
	const u32* from = offset < ctx->dynamic_vertex_base ? (const u32*) ctx->shape_data + offset * 4
	                : ctx->dyn_vtx_staging != NULL ? ctx->dyn_vtx_staging + (offset - ctx->dynamic_vertex_base) * 4 : NULL;
	if (from == NULL) return 0;
	u32 sx = from[2] & ~0x10000u, sy = from[3];
	// A drawn letter brings its colour in a slot of its own: the same colour keeps the first one.
	const float* c = (sx & 0xFFu) == 0 ? hqs_color(ctx, sy & 0xFFFFu) : NULL;
	const float* c0 = g_hqt.runs != 0 && (g_hqt.sx & 0xFFu) == 0 ? hqs_color(ctx, g_hqt.sy & 0xFFFFu) : NULL;
	const int same = sx == g_hqt.sx && (sy == g_hqt.sy || (c != NULL && c0 != NULL && memcmp(c, c0, 4 * sizeof(float)) == 0));
	if (g_hqs.m != 0 || (g_hqt.runs != 0 && (cxform_id != g_hqt.cxform_id || (!same && (c == NULL || c0 == NULL))))) hqs_flush(ctx);
	if (g_hqt.runs != 0 && same) { sx = g_hqt.sx; sy = g_hqt.sy; }
	HqsTextRun run = { g_hqt.points, n, { 0 }, { 0, 0 }, sx, sy, lqa_light_paint(ctx, sx, sy, cxform_id) };
	double k[7], ko[7], scale = 0.0;
	if (!hqs_affine(ctx, transform_id, run.kd, k, &scale)) return 0;
	memcpy(run.frame, hqs_frame, sizeof(run.frame));
	HqsTextRun* r = (HqsTextRun*) hqs_grow(hqt_runs, &hqt_run_cap, g_hqt.runs + 1, sizeof(HqsTextRun));
	if (r == NULL) return 0;
	hqt_runs = r;
	float (*p)[3] = (float (*)[3]) hqs_grow(hqt_points, &hqt_point_cap, g_hqt.points + n, sizeof(*p));
	if (p == NULL) return 0;
	hqt_points = p;
	if (g_hqt.runs == 0)
	{
		g_hqt.transform_id = transform_id;
		g_hqt.cxform_id = cxform_id;
		g_hqt.h[0] = 7; g_hqt.h[1] = 8;
	}
	if (g_hqt.runs == 0 || !same)
	{
		g_hqt.sx = sx;   // the last run's
		g_hqt.sy = sy;
		hqs_hash(g_hqt.h, &sx, sizeof(sx));
		hqs_hash(g_hqt.h, &sy, sizeof(sy));
		if (c != NULL) hqs_hash(g_hqt.h, c, 4 * sizeof(float));   // mixed pixels hold the colour itself
	}
	if (run.light) hqs_hash(g_hqt.h, &run.light, sizeof(run.light));   // the colour transform is not in the key
	memcpy(hqt_points + g_hqt.points, path, (size_t) n * sizeof(*path));
	hqt_runs[g_hqt.runs++] = run;
	g_hqt.points += n;
	const int apart[2] = { run.frame[0] - hqt_runs[0].frame[0], run.frame[1] - hqt_runs[0].frame[1] };
	const u32 lead = !FONT_RAMP_IS_ROW(path[0][0]) ? 0 : path[1][0] == 13.0f ? 3 : 1;
	const int ko_ok = path[lead][0] == 8.0f && stroke_device_affine(ctx, (u32) path[lead][1], ko, &scale);
	double kq[7], ko2[7];
	if (!hqt_phase_key(path, n, run.kd, run.frame, apart, ko_ok ? ko : NULL, kq, ko2))
	{
		hqs_hash(g_hqt.h, apart, sizeof(apart));
		hqs_hash(g_hqt.h, path, (size_t) n * sizeof(*path));
	}
	else
	{
		// The slot's number changes from frame to frame; what is read through it, ko, is in ko2.
		const float none[3] = { 8.0f, 0.0f, 0.0f };
		const u32 at = path[lead][0] == 8.0f ? lead : n;
		hqs_hash(g_hqt.h, path, (size_t) at * sizeof(*path));
		if (at < n)
		{
			hqs_hash(g_hqt.h, none, sizeof(none));
			hqs_hash(g_hqt.h, path + at + 1, (size_t) (n - at - 1) * sizeof(*path));
		}
	}
	hqs_hash_place(g_hqt.h, kq, transform_id, cxform_id, ctx);
	if (ko_ok) hqs_hash(g_hqt.h, ko2, sizeof(ko2));
	if (!g_hqs.open && !hqs_text_flush(ctx)) return 0;
	// The soup itself is not drawn: give its room back.
	if (offset >= ctx->dynamic_vertex_base && offset + num_verts == ctx->dynamic_vertex_base + ctx->dynamic_vertex_used)
		ctx->dynamic_vertex_used -= (u32) num_verts;
	return 1;
#else
	(void) ctx; (void) offset; (void) num_verts; (void) transform_id; (void) cxform_id;
	return 0;
#endif
}

// Takes the soup at `offset` if the path handed over for it can be scanned.
static int hqs_dynamic(WebGPURenderContext* ctx, size_t offset, size_t num_verts, u32 transform_id, u32 cxform_id)
{
	const float (*path)[3] = g_lowq_next.path;
	g_lowq_next.path = NULL;
	if (path == NULL || g_lowq_next.vertex_count != num_verts || g_lowq_next.n == 0 || path[0][0] != 5.0f) return 0;
	if (ctx->dyn_vtx_staging == NULL || offset < ctx->dynamic_vertex_base || num_verts == 0) return 0;
	const u32* from = ctx->dyn_vtx_staging + (offset - ctx->dynamic_vertex_base) * 4;
	if (from[2] & 0x10000u) return 0;   // text
	double kd[7], k[7], scale = 0.0;
	if (!hqs_affine(ctx, transform_id, kd, k, &scale)) return 0;
	if (g_hqs.m == 0 || transform_id != g_hqs.transform_id || cxform_id != g_hqs.cxform_id) hqs_flush(ctx);
	HqsPath p = { path, g_lowq_next.n, g_lowq_next.style, g_lowq_next.stroke, g_lowq_next.nonzero,
	              (g_lowq_next.flags & STROKE_FLAG_PIXEL_HINTING) != 0, 0.0, from[2], from[3], 0 };
	if (p.stroke)
	{
		double s = scale;
		const u32 f = g_lowq_next.flags & 6u;
		if (f == 6u) s = kd[6];
		else if (f == STROKE_FLAG_NO_VSCALE) s = stroke_noscale_axis(20.0 * (kd[0] + kd[1]));
		else if (f == STROKE_FLAG_NO_HSCALE) s = stroke_noscale_axis(20.0 * (kd[3] + kd[4]));
		p.w_px = f == 0 ? stroke_scaled_px(g_lowq_next.decl, kd, STROKE_PX_GRID) : g_lowq_next.decl * s / 20.0;
	}
	else p.style = p.hinted = 0;
	const u32 m = g_hqs.m;
	HqsItem* q = (HqsItem*) hqs_grow(hqs_items, &hqs_item_cap, (size_t) m + 1, sizeof(HqsItem));
	if (q == NULL) return 0;
	hqs_items = q;
	HqsPath* r = (HqsPath*) hqs_grow(hqs_paths, &hqs_path_cap, (size_t) m + 1, sizeof(HqsPath));
	if (r == NULL) return 0;
	hqs_paths = r;
	hqs_paths[m] = p;
	if (m == 0)
	{
		hqs_sub_n = hqs_row_n = 0;
		g_hqs.h[0] = 3; g_hqs.h[1] = 4;
		g_hqs.transform_id = transform_id;
		g_hqs.cxform_id = cxform_id;
		memcpy(g_hqs.frame, hqs_frame, sizeof(hqs_frame));
		memcpy(g_hqs.kd, kd, sizeof(kd));
		memcpy(g_hqs.k, k, sizeof(k));
	}
	uint64_t h[2] = { 5, 6 };
	const u32 what[5] = { p.n, p.style, (u32) p.stroke, (u32) p.nonzero, (u32) p.hinted | (u32) lqs_morph << 1 };
	hqs_hash(h, what, sizeof(what));
	hqs_hash(h, &p.w_px, sizeof(p.w_px));
	hqs_hash(h, path, (size_t) p.n * sizeof(*path));
	hqs_hash_shape(h, kd, transform_id, cxform_id, ctx);
	const HqsKept* kept = hqs_find(h);
	if (kept != NULL && kept->bad) return 0;
	if (kept == NULL)
	{
		const int ok = hqs_scan_path(ctx, m);
		hqs_keep(h, 0, !ok, NULL);
		if (!ok) return 0;
	}
	const float* c = (p.sx & 0xFFu) == 0 ? hqs_color(ctx, p.sy & 0xFFFFu) : NULL;
	const u32 clear = c == NULL && hqs_see_through(ctx, p.sx, p.sy);
	hqs_hash(g_hqs.h, &clear, sizeof(clear));
	hqs_hash(g_hqs.h, h, sizeof(h));
	hqs_hash(g_hqs.h, &p.sx, sizeof(p.sx));
	hqs_hash(g_hqs.h, &p.sy, sizeof(p.sy));
	if (c != NULL) hqs_hash(g_hqs.h, c, 4 * sizeof(float));
	g_hqs.m = m + 1;
	// The soup itself is not drawn: give its room back.
	if (offset + num_verts == ctx->dynamic_vertex_base + ctx->dynamic_vertex_used) ctx->dynamic_vertex_used -= (u32) num_verts;
	return 1;
}
#endif

// The next object has a filter that changes nothing, and is drawn as it is.
void render_webgpu_hq_filtered(void)
{
#if MSAA_SAMPLES != 1 && SCN
	scn_break(scn_ctx, 1);
#endif
}

void render_webgpu_hq_cached(int add)
{
#if MSAA_SAMPLES != 1
#if SCN
	if (hqs_cached == 0 && add > 0) { scn_break(scn_ctx, 0); scn_cached = 1; scn_cache_open(); }
	else if (hqs_cached > 0 && hqs_cached + add <= 0) { scn_merge(); scn_cached = 0; }
#endif
	hqs_cached += add;
#else
	lqs_cached += add;
#endif
}

// The same for glyphs, whose outlines also make a mask (hqm_scan).
int render_webgpu_high_glyphs(const WebGPURenderContext* ctx)
{
#if HQM
	if (ctx != NULL && ctx->renderer_ok && ctx->mask_capture_depth != 0) return hqm_collecting;
#endif
	return render_webgpu_high_scan(ctx);
}

int render_webgpu_high_scan(const WebGPURenderContext* ctx)
{
#if MSAA_SAMPLES != 1
	return ctx != NULL && ctx->renderer_ok && hqs_on() && ctx->mask_capture_depth == 0;
#else
	(void) ctx;
	return 0;
#endif
}

// The layers that only exact blending opens: a cached clip's, and that of a blend mode
// inside another layer. Each breaks the pass in two and copies what is below, so in a
// real-time build a frame gets a few; what comes after them is drawn as without it.
#define EXACT_LAYERS_MAX 16
static int exact_layer_room(void)
{
	return exact_blend_on() && (EXACT_BLEND == 1 || g_exact_layers++ < EXACT_LAYERS_MAX);
}

int render_webgpu_cab_group(WebGPURenderContext* ctx, int layer)
{
	(void) ctx;
	if (layer) return exact_blend_on();   // with its children's alpha, not the layer's
#if SCN
	// The scene averages a cached clip's sub-pixels by itself (scn_cached).
	if (EXACT_BLEND == 2 && scn_on()) return 0;
#endif
	return exact_layer_room();
}

// The bitmap of a cached clip with a blended child comes next.
void render_webgpu_cab_blended(WebGPURenderContext* ctx)
{
#if SCN
	if (!ctx->renderer_ok || scn_ctx != ctx) return;
	scn_break(ctx, 1);
	scn_cab_next = 1;
#else
	(void) ctx;
#endif
}

int render_webgpu_high_scene(const WebGPURenderContext* ctx)
{
#if SCN
	return scn_on() && render_webgpu_high_scan(ctx);
#else
	(void) ctx;
	return 0;
#endif
}

// The clip of an upright text field, one axis: v + size, in field twips, placed by scale and
// t twips; origin = where the field starts. At LOW it goes to whole px with the field's box
// (text_clip.h); at HIGH it stays where it is.
void render_webgpu_text_clip(const WebGPURenderContext* ctx, double scale, double t, double origin, float* v, float* size)
{
#if MSAA_SAMPLES == 1
	const double z = ctx->stage_scale > 0.0f ? scale * ctx->stage_scale / 20.0 : scale / 20.0;
	if (!(z > 1e-6) || !(*size > 0.0f)) return;
	const double o = t * z / scale;
	const double at = flash_text_place(origin * z + o, 1);
	const double a = at + flash_text_place((*v - origin) * z, 0), b = at + flash_text_place((*v + *size - origin) * z, 0);
	if (!(fabs(a) < 1.0e6) || !(fabs(b) < 1.0e6)) return;
	// (the scan puts the path's own place on whole px)
	const double own = flash_place_up() ? floor(o + 0.5) : nearbyint(o);
	*v = (float) ((a - own) / z);
	*size = (float) ((b - a) / z);
#else
	(void) ctx; (void) scale; (void) t; (void) origin; (void) v; (void) size;
#endif
}

void render_webgpu_hq_group(WebGPURenderContext* ctx, int open)
{
#if MSAA_SAMPLES != 1
	if (!ctx->renderer_ok) return;
	if (!open) hqs_flush(ctx);
	g_hqs.open = open;
#else
	(void) ctx; (void) open;
#endif
}

void render_webgpu_lowq_fill_path(WebGPURenderContext* ctx, const float (*path)[3], u32 n, int nonzero, u32 vertex_count)
{
	(void) ctx;
	g_lowq_next.path = n ? path : NULL;
	g_lowq_next.n = n;
	g_lowq_next.vertex_count = vertex_count;
	g_lowq_next.stroke = 0;
	g_lowq_next.nonzero = nonzero;
}

void render_webgpu_lowq_stroke_path(WebGPURenderContext* ctx, const float (*path)[3], u32 n, double decl_twips, u32 flags, u32 style, u32 vertex_count)
{
	(void) ctx;
	g_lowq_next.path = n ? path : NULL;
	g_lowq_next.n = n;
	g_lowq_next.vertex_count = vertex_count;
	g_lowq_next.stroke = 1;
	g_lowq_next.decl = decl_twips;
	g_lowq_next.flags = flags;
	g_lowq_next.style = style;
}

// ---------------------------------------------------------------------------
// The part of the filter layer that holds something (g_ext), in layer px. The
// layer is as large as the stage; every filter pass, copy and composite is
// limited to this rect, and each pass widens it by its own reach.
//
// It is measured from the triangles the capture draws, not from the object's
// bounds, so text outside its field, strokes and nested children are in it: all
// coloured geometry goes through render_webgpu_draw_shape. Anything else that
// paints into an open capture (a blend group, a nested filter, a turned layer), a
// perspective matrix, or a vertex without a CPU copy sets `full`: no limit.
// Outside the rect a layer is transparent: each pass clears its whole target.
// SWF_FILTER_BOUNDS=0 turns the limit off.
// ---------------------------------------------------------------------------
static struct { int on, full, empty; double x0, y0, x1, y1; } g_ext = { 0, 1, 1, 0.0, 0.0, 0.0, 0.0 };
static int g_ext_blind;         // a static vertex was rewritten on the GPU only
#define FILTER_EXT_MARGIN 3.0   // the vertex stage moves an edge by less than 2 px

static int filter_bounds_on(void)
{
	static int on = -1;
	if (on < 0)
	{
		const char* e = getenv("SWF_FILTER_BOUNDS");
		on = !(e != NULL && e[0] == '0');
	}
	return on;
}

// The same reach for the scene (scn_note_draw), also of a capture in another one, whose rect is
// not followed: how far the picture of a filter goes beyond what was painted. < 0: not known.
static double g_ext_reach[2] = { -1.0, -1.0 };

static void filter_ext_add(double x0, double y0, double x1, double y1)
{
	if (g_ext.full) return;
	if (!(x0 > -1.0e6 && y0 > -1.0e6 && x1 < 1.0e6 && y1 < 1.0e6)) { g_ext.full = 1; return; }
	if (g_ext.empty || x0 < g_ext.x0) g_ext.x0 = x0;
	if (g_ext.empty || y0 < g_ext.y0) g_ext.y0 = y0;
	if (g_ext.empty || x1 > g_ext.x1) g_ext.x1 = x1;
	if (g_ext.empty || y1 > g_ext.y1) g_ext.y1 = y1;
	g_ext.empty = 0;
}

static void filter_ext_grow(double dx, double dy)
{
	if (g_ext_reach[0] >= 0.0) { g_ext_reach[0] += dx; g_ext_reach[1] += dy; }
	if (g_ext.full || g_ext.empty) return;
	g_ext.x0 -= dx; g_ext.x1 += dx;
	g_ext.y0 -= dy; g_ext.y1 += dy;
}

// The rect grown by (gx, gy), in whole px of the layer: x, y, w, h (w or h can be 0).
static void filter_ext_rect(const WebGPURenderContext* ctx, double gx, double gy, u32 r[4])
{
	const double w = (double) (ctx->width + 2 * ctx->filter_pad), h = (double) (ctx->height + 2 * ctx->filter_pad);
	double x0 = 0.0, y0 = 0.0, x1 = w, y1 = h;
	if (!g_ext.full)
	{
		x0 = g_ext.empty ? 0.0 : fmin(fmax(floor(g_ext.x0 - gx), 0.0), w);
		y0 = g_ext.empty ? 0.0 : fmin(fmax(floor(g_ext.y0 - gy), 0.0), h);
		x1 = g_ext.empty ? 0.0 : fmin(fmax(ceil(g_ext.x1 + gx), x0), w);
		y1 = g_ext.empty ? 0.0 : fmin(fmax(ceil(g_ext.y1 + gy), y0), h);
	}
	r[0] = (u32) x0; r[1] = (u32) y0; r[2] = (u32) (x1 - x0); r[3] = (u32) (y1 - y0);
}

// Limits the next draw of `pass` to the rect. Returns 1 if it set a scissor.
static int filter_ext_scissor(const WebGPURenderContext* ctx, WGPURenderPassEncoder pass, double gx, double gy)
{
	if (g_ext.full) return 0;
	u32 r[4];
	filter_ext_rect(ctx, gx, gy, r);
	wgpuRenderPassEncoderSetScissorRect(pass, r[0], r[1], r[2], r[3]);
	return 1;
}

// Back to the whole target after a scissored composite on the open pass.
static void filter_ext_unscissor(const WebGPURenderContext* ctx)
{
	wgpuRenderPassEncoderSetScissorRect(ctx->render_pass, 0, 0, (u32) (ctx->width + 2 * ctx->filter_pad),
	                                    (u32) (ctx->height + 2 * ctx->filter_pad));
}

// Copies the rect (grown) from one layer texture to another of the same size.
static void filter_ext_copy(WebGPURenderContext* ctx, WGPUTexture from, WGPUTexture to, double gx, double gy)
{
	u32 r[4];
	filter_ext_rect(ctx, gx, gy, r);
	if (r[2] == 0 || r[3] == 0) return;
	WGPUTexelCopyTextureInfo src = {0}, dst = {0};
	src.texture = from;
	src.aspect = WGPUTextureAspect_All;
	src.origin = (WGPUOrigin3D){r[0], r[1], 0};
	dst.texture = to;
	dst.aspect = WGPUTextureAspect_All;
	dst.origin = src.origin;
	WGPUExtent3D extent = {r[2], r[3], 1};
	wgpuCommandEncoderCopyTextureToTexture(ctx->encoder, &src, &dst, &extent);
}

// Something other than draw_shape paints into the open capture.
static void filter_ext_spoil(void)
{
	if (g_ext.on) g_ext.full = 1;
}

// One draw of the capture: the box of its vertices under its matrix.
static void filter_ext_note_draw(const WebGPURenderContext* ctx, size_t offset, size_t n, u32 transform_id)
{
	static struct { const void* data; size_t offset, n; float b[4]; } memo[256];   // static vertices only
	if (!g_ext.on || g_ext.full || n == 0) return;
	const u32* v;
	const int is_static = offset < ctx->dynamic_vertex_base;
	if (is_static) v = ctx->shape_data != NULL ? (const u32*) ctx->shape_data + offset * 4 : NULL;
	else v = ctx->dyn_vtx_staging != NULL ? ctx->dyn_vtx_staging + (offset - ctx->dynamic_vertex_base) * 4 : NULL;
	double k[7];
	if (v == NULL || !stroke_device_affine(ctx, transform_id, k, NULL)
	    || hairline_xform[(size_t) transform_id * 16 + 15] != 1.0f)
	{
		g_ext.full = 1;
		return;
	}
	const size_t slot = (offset * 31 + n) % (sizeof(memo) / sizeof(memo[0]));
	float b[4];
	if (is_static && memo[slot].data == ctx->shape_data && memo[slot].offset == offset && memo[slot].n == n)
		memcpy(b, memo[slot].b, sizeof(b));
	else
	{
		for (size_t i = 0; i < n; i++)
		{
			float p[2];
			memcpy(p, v + i * 4, sizeof(p));
			if (!isfinite(p[0]) || !isfinite(p[1])) { g_ext.full = 1; return; }
			if (i == 0) { b[0] = b[2] = p[0]; b[1] = b[3] = p[1]; continue; }
			if (p[0] < b[0]) b[0] = p[0];
			if (p[0] > b[2]) b[2] = p[0];
			if (p[1] < b[1]) b[1] = p[1];
			if (p[1] > b[3]) b[3] = p[1];
		}
		if (is_static)
		{
			memo[slot].data = ctx->shape_data;
			memo[slot].offset = offset;
			memo[slot].n = n;
			memcpy(memo[slot].b, b, sizeof(b));
		}
	}
	const double P = (double) ctx->filter_pad, m = FILTER_EXT_MARGIN;
	for (int c = 0; c < 4; c++)
	{
		const double X = b[(c & 1) ? 2 : 0], Y = b[(c & 2) ? 3 : 1];
		const double x = k[0] * X + k[1] * Y + k[2] + P, y = k[3] * X + k[4] * Y + k[5] + P;
		filter_ext_add(x - m, y - m, x + m, y + m);
	}
}

#if HQM
// ---------------------------------------------------------------------------
// hqm — masks at quality=HIGH (s33 w1-high-masks).
// Flash scans the mask on the same 4 x 4 grid as the fills, and a sub-pixel of
// the content is painted where the mask covers that sub-pixel too: the two are
// combined one by one, not coverage by coverage. from_shumway/acid/acid-mask,
// Flash Player 32, summed distance over the pixels of the mask's edge, frames
// 1 / 5 / 10: 676 / 1956 / 4476 one by one, 3072 / 3124 / 5468 with the mask's
// coverage scaling the paint, 17340 / 10436 / 8796 with the 4-sample stencil.
// - The masker's draws are collected instead of drawn. A masker whose edges all
//   lie on whole pixels (most rectangles) is then drawn into the stencil as
//   before and costs nothing more; so does one the scan cannot take.
// - Else the stencil gets every pixel the mask touches, and the mask is kept as
//   intervals per sub-row, cut by the mask around it. What hqs scans is cut on
//   the CPU (hqm_clip). Everything else ("advanced" text, bitmaps, turned and cached
//   layers, filters, blends) is scaled by the mask's coverage, which the
//   shaders read from a texture made at the first such draw and kept.
// A mask inside an offscreen pass does not see those outside it, as in the
// stencil: the levels of a pass start at hqm_base.
// ---------------------------------------------------------------------------
#define HQM_LEVELS 64
// eff: what cuts the content of this level, NULL = the stencil alone. For scn_*: all = all open masks, blind = they are not known.
typedef struct { HqmMask m; const HqmMask* eff; HqmMask w; const HqmMask* all; int blind; } HqmLevel;
typedef struct { size_t offset, n; u32 transform_id, cxform_id; } HqmDraw;
static HqmLevel hqm_level[HQM_LEVELS];
static struct { size_t n; double kd[7]; u32 transform_id; } g_hqm;   // the capture that is open
static HqmDraw* hqm_draws = NULL;
static size_t hqm_draw_cap = 0;

// SWF_HIGH_MASK=0 keeps the stencil for every mask.
static int hqm_on(void)
{
	static int on = -1;
	if (on < 0) on = lowq_scan_opt("SWF_HIGH_MASK", 1);
	return on && hqs_on();
}

// After every change of the clip level.
static void hqm_sync(const WebGPURenderContext* ctx)
{
	const u32 l = hqm_base + ctx->mask_ref;
	hqm_now = ctx->mask_ref != 0 && l < HQM_LEVELS ? hqm_level[l].eff : NULL;
}

// Another pass begins, whose stencil is its own; hqm_leave with the parked level.
static void hqm_enter(const WebGPURenderContext* ctx) { hqm_base += ctx->mask_ref; hqm_now = NULL; }
static void hqm_leave(const WebGPURenderContext* ctx)
{
	hqm_base = hqm_base > ctx->mask_ref ? hqm_base - ctx->mask_ref : 0;
	hqm_sync(ctx);
}

// Adds triangles [0, n) to the scan. A path point rounds to the grid like that of
// a fill; a glyph is sampled at the middle of each sub-pixel.
static void hqm_tris(const u32* v, size_t n, const double k[7])
{
	for (size_t i = 0; i + 3 <= n; i += 3)
	{
		double P[3][2];
		for (int c = 0; c < 3; c++)
		{
			float xy[2];
			memcpy(xy, v + (i + c) * 4, sizeof(xy));
			P[c][0] = k[0] * xy[0] + k[1] * xy[1] + k[2];
			P[c][1] = k[3] * xy[0] + k[4] * xy[1] + k[5];
			if (!(fabs(P[c][0]) < 1.0e7) || !(fabs(P[c][1]) < 1.0e7)) { lqs_fail = 1; return; }
			if (v[(i + c) * 4 + 2] & 0x10000u) { P[c][0] -= 0.5; P[c][1] -= 0.5; }
			else { P[c][0] = lqs_rhe(P[c][0]); P[c][1] = lqs_rhe(P[c][1]); }
		}
		lqs_poly(P, 3);
	}
}

// Scans one draw of the masker, appended to lqs_span. 0 = it has to stay a stencil.
static int hqm_scan(WebGPURenderContext* ctx, size_t offset, size_t n, const double k[7])
{
	const int is_static = offset < ctx->dynamic_vertex_base;
	const u32* v;
	if (is_static) v = ctx->shape_data != NULL && !g_ext_blind ? (const u32*) ctx->shape_data + offset * 4 : NULL;
	else v = ctx->dyn_vtx_staging != NULL ? ctx->dyn_vtx_staging + (offset - ctx->dynamic_vertex_base) * 4 : NULL;
	if (v == NULL) return 0;
	if (g_lowq_next.path != NULL && g_lowq_next.vertex_count == n && g_lowq_next.n != 0 && g_lowq_next.path[0][0] >= 7.0f)
	{
		return hqs_glyph_run(ctx, g_lowq_next.path, g_lowq_next.n, g_hqm.kd, 0, 0, 1);
	}
	if (!is_static && g_lowq_next.path != NULL && g_lowq_next.vertex_count == n && !(v[2] & 0x10000u))
	{
		hqs_begin(ctx);
		if (!g_lowq_next.stroke && g_lowq_next.n != 0 && lqs_path(g_lowq_next.path, g_lowq_next.n, -1, 0, k)
		    && lqs_fill(g_lowq_next.nonzero)) return 1;
	}
	size_t at = 0;   // vertices dealt with
	// The root's own tables.
#ifndef DYNAMIC_HOST
	const u32 (*runs)[6] = &fill_run_count != NULL && fill_run_data != NULL && path_data != NULL ? (const u32 (*)[6]) fill_run_data : NULL;
	const float (*paths)[3] = (const float (*)[3]) path_data;
	const u32 run_n = runs != NULL ? fill_run_count : 0;
#else
	const u32 (*runs)[6] = guest_scan.fill_run_data;
	const float (*paths)[3] = guest_scan.path_data;
	const u32 run_n = runs != NULL ? *guest_scan.fill_run_count : 0;
#endif
	if (is_static && runs != NULL)
	{
		u32 f = 0, hi = run_n;
		while (f < hi)
		{
			const u32 mid = f + (hi - f) / 2;
			if (runs[mid][0] < offset) f = mid + 1;
			else hi = mid;
		}
		for (; f < run_n && runs[f][0] + runs[f][1] <= offset + n; f++)
		{
			const u32* d = runs[f];
			if (d[0] - offset > at) return 0;   // strokes and the like in between
			hqs_begin(ctx);
			if (!lqs_path(paths + d[2], d[3], (int) (d[4] >> 16), d[4] & 0xFFFFu, k) || !lqs_fill((int) d[5])) return 0;
			at = d[0] - offset + d[1];
		}
	}
	if (at == n) return 1;
	for (size_t i = at; i < n; i++)
		if (v[i * 4 + 2] & 0x80000000u) return 0;   // a stroke: re-expanded when it is drawn
	hqs_begin(ctx);
	hqm_tris(v + at * 4, n - at, k);
	return lqs_fill(1);
}

// Draws what was collected into the stencil, the old way.
static void hqm_replay(WebGPURenderContext* ctx)
{
	const size_t n = g_hqm.n;
	hqm_collecting = 0;
	g_hqm.n = 0;
	g_lowq_next.path = NULL;
	for (size_t i = 0; i < n; i++)
		render_webgpu_draw_shape(ctx, hqm_draws[i].offset, hqm_draws[i].n, hqm_draws[i].transform_id, hqm_draws[i].cxform_id);
}

static void hqm_begin(WebGPURenderContext* ctx)
{
	const u32 l = hqm_base + ctx->mask_ref;
	hqm_collecting = 0;
	if (l >= HQM_LEVELS) return;
	hqm_level[l].eff = ctx->mask_ref > 1 ? hqm_level[l - 1].eff : NULL;
	hqm_level[l].all = NULL;
	hqm_level[l].blind = 1;
	if (!hqm_on()) return;
	hqm_collecting = 1;
	g_hqm.n = 0;
	lqs_span_n = 0;
}

#endif

// Is this draw of the masker only a stroke? Flash masks with fills alone: a mask that is
// a stroke hides everything (FP32, regression/avm2_mask_edges_{high,low}, cell 14).
static int mask_is_stroke(const WebGPURenderContext* ctx, size_t offset, size_t n)
{
	if (offset >= ctx->dynamic_vertex_base)
		return g_lowq_next.path != NULL && g_lowq_next.stroke && g_lowq_next.vertex_count == n;
	if (ctx->shape_data == NULL || n == 0) return 0;
	const u32* v = (const u32*) ctx->shape_data + offset * 4;
	for (size_t i = 0; i < n; i++)
		if (!(v[i * 4 + 2] & 0x80000000u)) return 0;
	return 1;
}

#if HQM
// Takes one draw of the masker; 0 = the caller draws it into the stencil.
static int hqm_take(WebGPURenderContext* ctx, size_t offset, size_t n, u32 transform_id, u32 cxform_id)
{
	if (!hqm_collecting) return 0;
	double k[7], scale;
	n = mask_stencil_vert_count(ctx, offset, n);
	HqmDraw* q = (HqmDraw*) hqs_grow(hqm_draws, &hqm_draw_cap, g_hqm.n + 1, sizeof(HqmDraw));
	if (q != NULL) hqm_draws = q;
	const HqmDraw d = { offset, n, transform_id, cxform_id };
	const int ok = q != NULL && hqs_affine(ctx, transform_id, g_hqm.kd, k, &scale) && hqm_scan(ctx, offset, n, k);
	g_lowq_next.path = NULL;
	if (!ok) { hqm_replay(ctx); return 0; }
	g_hqm.transform_id = transform_id;
	hqm_draws[g_hqm.n++] = d;
	return 1;
}

static int hqm_iv_cmp(const void* a, const void* b)
{
	const int* p = (const int*) a; const int* q = (const int*) b;
	return p[0] < q[0] ? -1 : p[0] > q[0];
}

// Appends the intervals that a and b share to iv; returns the new count.
static u32 hqm_cut(int (*iv)[2], u32 n, const int (*a)[2], const int (*ae)[2], const int (*b)[2], const int (*be)[2])
{
	while (a < ae && b < be)
	{
		const int x0 = (*a)[0] > (*b)[0] ? (*a)[0] : (*b)[0], x1 = (*a)[1] < (*b)[1] ? (*a)[1] : (*b)[1];
		if (x0 < x1) { iv[n][0] = x0; iv[n++][1] = x1; }
		if ((*a)[1] < (*b)[1]) a++;
		else b++;
	}
	return n;
}

// The collected spans, as intervals per sub-row, cut by `outer`. 0 = out of memory.
static int hqm_build(HqmMask* m, const HqmMask* outer)
{
	static int (*tmp)[2] = NULL; static size_t tmp_cap = 0;
	static u32* at = NULL; static size_t at_cap = 0;
	int lo = 0x7FFFFFFF, hi = -0x7FFFFFFF;
	for (size_t i = 0; i < lqs_span_n; i++)
	{
		if (lqs_span[i].y0 < lo) lo = lqs_span[i].y0;
		if (lqs_span[i].y1 > hi) hi = lqs_span[i].y1;
	}
	if (outer != NULL && lo < outer->y0) lo = outer->y0;
	if (outer != NULL && hi > outer->y1) hi = outer->y1;
	if (lo >= hi) lo = hi = 0;
	const size_t rows = (size_t) (hi - lo);
	u32* a = (u32*) hqs_grow(at, &at_cap, rows + 2, sizeof(u32));
	if (a == NULL) return 0;
	at = a;
	memset(at, 0, (rows + 2) * sizeof(u32));
	#define HQM_ROWS(s) for (int r = (s)->y0 > lo ? (s)->y0 : lo; r < (s)->y1 && r < hi; r++)
	for (size_t i = 0; i < lqs_span_n; i++) HQM_ROWS(&lqs_span[i]) at[r - lo + 2]++;
	for (size_t r = 1; r < rows + 2; r++) at[r] += at[r - 1];
	const size_t total = at[rows + 1];
	int (*t)[2] = hqs_grow(tmp, &tmp_cap, total + 1, sizeof(*tmp));
	if (t == NULL) return 0;
	tmp = t;
	for (size_t i = 0; i < lqs_span_n; i++)
		HQM_ROWS(&lqs_span[i])
		{
			int* e = tmp[at[r - lo + 1]++];
			e[0] = lqs_span[i].x0; e[1] = lqs_span[i].x1;
		}
	#undef HQM_ROWS
	// A cut has at most as many intervals as both sides together.
	const size_t room = total + 1 + (outer != NULL ? outer->row[outer->y1 - outer->y0] : 0);
	u32* row = (u32*) hqs_grow(m->row, &m->row_cap, rows + 1, sizeof(u32));
	if (row == NULL) return 0;
	m->row = row;
	int (*iv)[2] = hqs_grow(m->iv, &m->iv_cap, room, sizeof(*m->iv));
	if (iv == NULL) return 0;
	m->iv = iv;
	m->y0 = lo; m->y1 = hi;
	u32 n = 0;
	for (size_t r = 0; r < rows; r++)
	{
		int (*b)[2] = tmp + at[r]; int (*e)[2] = tmp + at[r + 1];
		row[r] = n;
		if (e - b > 1) qsort(b, (size_t) (e - b), sizeof(*b), hqm_iv_cmp);
		int (*w)[2] = b;   // merged in place
		for (int (*p)[2] = b; p < e; p++)
		{
			if (w > b && (*p)[0] <= w[-1][1]) { if ((*p)[1] > w[-1][1]) w[-1][1] = (*p)[1]; }
			else if ((*p)[1] > (*p)[0]) { (*w)[0] = (*p)[0]; (*w)[1] = (*p)[1]; w++; }
		}
		if (outer == NULL) for (int (*p)[2] = b; p < w; p++) { iv[n][0] = (*p)[0]; iv[n++][1] = (*p)[1]; }
		else
		{
			const u32* o = outer->row + (lo + (int) r - outer->y0);
			n = hqm_cut(iv, n, (const int (*)[2]) b, (const int (*)[2]) w, (const int (*)[2]) outer->iv + o[0], (const int (*)[2]) outer->iv + o[1]);
		}
	}
	row[rows] = n;
	m->key[0] = 7; m->key[1] = 8;
	const int range[2] = { lo, hi };
	hqs_hash(m->key, range, sizeof(range));
	hqs_hash(m->key, row, (rows + 1) * sizeof(u32));
	hqs_hash(m->key, iv, (size_t) n * sizeof(*iv));
	return 1;
}

// Every pixel the mask touches, into the stencil. 0 = no room.
static int hqm_stencil(WebGPURenderContext* ctx, const HqmMask* m)
{
	static int (*run)[2] = NULL; static size_t run_cap = 0;
	size_t p0 = 0, pn = 0, offset = 0;   // the runs of the row above
	int top = 0;
	if (m->row[m->y1 - m->y0] == 0) return 1;
	hqs_set_inverse(g_hqm.kd);
	hqs_vn = 0;
	for (int y = m->y0 >> 2; y <= (m->y1 + 3) >> 2; y++)   // one row more, empty: flushes
	{
		const int a = 4 * y > m->y0 ? 4 * y : m->y0, b = 4 * y + 4 < m->y1 ? 4 * y + 4 : m->y1;
		const u32 i0 = a < b ? m->row[a - m->y0] : 0, i1 = a < b ? m->row[b - m->y0] : 0;
		int (*q)[2] = hqs_grow(run, &run_cap, p0 + pn + (i1 - i0) + 1, sizeof(*run));
		if (q == NULL) return 0;
		run = q;
		int (*r)[2] = run + p0 + pn;
		size_t n = 0;
		for (u32 i = i0; i < i1; i++) { r[i - i0][0] = m->iv[i][0] >> 2; r[i - i0][1] = (m->iv[i][1] + 3) >> 2; }
		if (i1 - i0 > 1) qsort(r, i1 - i0, sizeof(*r), hqm_iv_cmp);
		for (u32 i = 0; i < i1 - i0; i++)
		{
			if (n > 0 && r[i][0] <= r[n - 1][1]) { if (r[i][1] > r[n - 1][1]) r[n - 1][1] = r[i][1]; }
			else { r[n][0] = r[i][0]; r[n][1] = r[i][1]; n++; }
		}
		if (n == pn && memcmp(r, run + p0, n * sizeof(*r)) == 0) continue;
		for (size_t i = 0; i < pn; i++) if (!hqs_rect(run[p0 + i][0], top, run[p0 + i][1], y, 0x80000u, 0)) return 0;
		memmove(run, r, n * sizeof(*r));
		p0 = 0; pn = n; top = y;
	}
	if (!hqs_stage(ctx, hqs_v, hqs_vn, NULL, 0, &offset)) return 0;
	wgpuRenderPassEncoderSetVertexBuffer(ctx->render_pass, 0, ctx->vertex_buffer, (uint64_t) offset * 16, (uint64_t) hqs_vn * 16);
	wgpuRenderPassEncoderDraw(ctx->render_pass, (u32) hqs_vn, 1, 0, g_hqm.transform_id);   // mask_capture_depth is 1
	return 1;
}

// The masker is complete: decide what it needs.
static void hqm_end(WebGPURenderContext* ctx)
{
	if (!hqm_collecting) return;
	HqmLevel* l = &hqm_level[hqm_base + ctx->mask_ref];
	int whole = 1;
#if SCN
	if (scn_on() && !(ctx->mask_ref > 1 && l[-1].blind) && hqm_build(&l->w, ctx->mask_ref > 1 ? l[-1].all : NULL))
	{
		l->all = &l->w;
		l->blind = 0;
	}
#endif
	for (size_t i = 0; whole && i < lqs_span_n; i++)
		whole = ((lqs_span[i].x0 | lqs_span[i].x1 | lqs_span[i].y0 | lqs_span[i].y1) & 3) == 0;
	if (whole || !hqm_build(&l->m, l->eff) || !hqm_stencil(ctx, &l->m)) { hqm_replay(ctx); return; }
	l->eff = &l->m;
	hqm_collecting = 0;
	g_hqm.n = 0;
}

// Cuts the spans of items [0, m) by the open mask. The cut copies go to the end
// of hqs_sub. 0 = out of memory.
static int hqm_clip(const HqsItem* it, u32 m)
{
	const HqmMask* w = hqm_now;
	for (u32 i = 0; i < m; i++)
		for (int r = 0; r < it[i].rows; r++)
		{
			HqsRow* row = &hqs_row[it[i].at + (size_t) r];
			const int y = it[i].y0 + r;
			if (y < w->y0 || y >= w->y1) { row->b = row->a; continue; }
			const u32* o = w->row + (y - w->y0);
			HQS_GROW(hqs_sub, hqs_sub_cap, hqs_sub_n + (row->b - row->a) + (o[1] - o[0]));
			const size_t from = hqs_sub_n;
			for (u32 s = row->a; s < row->b; s++)
			{
				const HqsSub c = hqs_sub[s];
				for (u32 q = o[0]; q < o[1] && w->iv[q][0] < c.x1; q++)
				{
					const int a = w->iv[q][0] > c.x0 ? w->iv[q][0] : c.x0, b = w->iv[q][1] < c.x1 ? w->iv[q][1] : c.x1;
					if (a < b) { hqs_sub[hqs_sub_n].x0 = a; hqs_sub[hqs_sub_n++].x1 = b; }
				}
			}
			row->a = (u32) from; row->b = (u32) hqs_sub_n;
		}
	return 1;
}

// --- The coverage texture: one byte per pixel of the target, 0 to 16.
typedef struct { uint64_t key[2]; int w, h, pad; u32 used; WGPUTexture tex; WGPUTextureView view; WGPUBindGroup bg; } HqmTex;
#define HQM_TEXTURES 64
static HqmTex hqm_tex[HQM_TEXTURES];
static HqmTex hqm_none;   // 1 x 1: no mask
static u32 hqm_clock = 0;

static void hqm_tex_release(HqmTex* t)
{
	if (t->bg) wgpuBindGroupRelease(t->bg);
	if (t->view) wgpuTextureViewRelease(t->view);
	if (t->tex) wgpuTextureRelease(t->tex);
	memset(t, 0, sizeof(*t));
}

static int hqm_tex_create(WebGPURenderContext* ctx, HqmTex* t, u32 w, u32 h, const u8* px)
{
	WGPUTextureDescriptor td = {0};
	td.label = WGPU_LABEL("mask_coverage");
	td.dimension = WGPUTextureDimension_2D;
	td.size = (WGPUExtent3D){ w, h, 1 };
	td.format = WGPUTextureFormat_R8Unorm;
	td.mipLevelCount = 1;
	td.sampleCount = 1;
	td.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
	t->tex = wgpuDeviceCreateTexture(ctx->device, &td);
	if (t->tex == NULL) return 0;
	WGPUTexelCopyTextureInfo dst = {0};
	dst.texture = t->tex;
	dst.aspect = WGPUTextureAspect_All;
	WGPUTexelCopyBufferLayout layout = {0};
	layout.bytesPerRow = w;
	layout.rowsPerImage = h;
	wgpuQueueWriteTexture(ctx->queue, &dst, px, (size_t) w * h, &layout, &td.size);
	t->view = wgpuTextureCreateView(t->tex, NULL);
	WGPUBindGroupEntry e = {0};
	e.binding = 0;
	e.textureView = t->view;
	WGPUBindGroupDescriptor bd = {0};
	bd.label = WGPU_LABEL("mask_coverage_bg");
	bd.layout = hqm_bgl;
	bd.entryCount = 1;
	bd.entries = &e;
	t->bg = wgpuDeviceCreateBindGroup(ctx->device, &bd);
	return t->bg != NULL;
}

// Once, before the first pipeline.
static void hqm_init(WebGPURenderContext* ctx)
{
	WGPUBindGroupLayoutEntry e = {0};
	e.binding = 0;
	e.visibility = WGPUShaderStage_Fragment;
	e.texture.sampleType = WGPUTextureSampleType_UnfilterableFloat;
	e.texture.viewDimension = WGPUTextureViewDimension_2D;
	WGPUBindGroupLayoutDescriptor d = {0};
	d.label = WGPU_LABEL("mask_coverage_bgl");
	d.entryCount = 1;
	d.entries = &e;
	hqm_bgl = wgpuDeviceCreateBindGroupLayout(ctx->device, &d);
	const u8 full = 16;
	hqm_tex_create(ctx, &hqm_none, 1, 1, &full);
}

static void hqm_free(void)
{
	for (int i = 0; i < HQM_TEXTURES; i++) hqm_tex_release(&hqm_tex[i]);
	hqm_tex_release(&hqm_none);
	if (hqm_bgl) wgpuBindGroupLayoutRelease(hqm_bgl);
	hqm_bgl = NULL;
}

// The bind group for what is painted now.
static WGPUBindGroup hqm_group(WebGPURenderContext* ctx)
{
	const HqmMask* m = ctx->mask_capture_depth == 0 ? hqm_now : NULL;
	if (m == NULL) return hqm_none.bg;
	const int P = ctx->filter_pad, w = ctx->width + 2 * P, h = ctx->height + 2 * P;
	HqmTex* pick = &hqm_tex[0];
	hqm_clock++;
	for (int i = 0; i < HQM_TEXTURES; i++)
	{
		HqmTex* t = &hqm_tex[i];
		if (t->bg != NULL && t->key[0] == m->key[0] && t->key[1] == m->key[1] && t->w == w && t->h == h && t->pad == P)
		{
			t->used = hqm_clock;
			return t->bg;
		}
		if (t->used < pick->used) pick = t;
	}
	u8* px = (u8*) calloc((size_t) w * h, 1);
	if (px == NULL) return hqm_none.bg;
	for (int r = m->y0 > -4 * P ? m->y0 : -4 * P; r < m->y1 && r < 4 * (h - P); r++)
	{
		u8* line = px + (size_t) ((r >> 2) + P) * w;
		for (u32 i = m->row[r - m->y0]; i < m->row[r - m->y0 + 1]; i++)
		{
			int x0 = m->iv[i][0] + 4 * P, x1 = m->iv[i][1] + 4 * P;
			if (x0 < 0) x0 = 0;
			if (x1 > 4 * w) x1 = 4 * w;
			for (int x = x0; x < x1;)
			{
				const int e = (x | 3) + 1 < x1 ? (x | 3) + 1 : x1;
				line[x >> 2] = (u8) (line[x >> 2] + (e - x));
				x = e;
			}
		}
	}
	hqm_tex_release(pick);   // a pass that uses it keeps it
	const int ok = hqm_tex_create(ctx, pick, (u32) w, (u32) h, px);
	free(px);
	if (!ok) { hqm_tex_release(pick); return hqm_none.bg; }
	pick->key[0] = m->key[0]; pick->key[1] = m->key[1];
	pick->w = w; pick->h = h; pick->pad = P;
	pick->used = hqm_clock;
	return pick->bg;
}

static WGPUBindGroup hqm_bound = NULL;   // group 3 of the open pass
static void hqm_bind_none(WebGPURenderContext* ctx)
{
	hqm_bound = hqm_none.bg;
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 3, hqm_bound, 0, NULL);
}

// Are all of [offset, offset + n) rects that the CPU cut already?
static int hqm_is_cut(const WebGPURenderContext* ctx, size_t offset, size_t n)
{
	if (offset < ctx->dynamic_vertex_base || ctx->dyn_vtx_staging == NULL) return 0;
	const u32* v = ctx->dyn_vtx_staging + (offset - ctx->dynamic_vertex_base) * 4;
	for (size_t i = 0; i < n; i += 3)
		if (!(v[i * 4 + 2] & 0x80000u)) return 0;
	return 1;
}

static void hqm_bind_draw(WebGPURenderContext* ctx)
{
	const WGPUBindGroup bg = hqm_group(ctx);
	if (bg == hqm_bound) return;
	hqm_bound = bg;
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 3, bg, 0, NULL);
}
#endif

#if SCN
// ---------------------------------------------------------------------------
// scn — one set of sub-pixels for the whole scene (s33 w4-scene-subpixels).
// Flash's HIGH picture is LOW's on a grid 4 times finer: every paint is blended
// into the 16 sub-pixels of a pixel in whole levels, p = c * (a + 1) >> 8, then
// p + (d * (256 - a) >> 8), and they are averaged (cut) once, when the target is
// complete. Drawing object after object by coverage lets what is below shine
// through where two objects meet, and is up to one level off over anything but the
// stage's colour. Offline over the spans of a frame that rule is Flash Player 32's
// picture exactly: from_shumway/acid/acid-mask 01 and 10, acid-child, regression/
// avm2_child_shapes_high (0 channels off; 332, 580, 204 and 4440 before).
//
// The objects are drawn as before. Beside that the CPU keeps what the scan painted:
// one colour per pixel, 16 where an edge runs through it. Pixels whose colour the GPU
// does not have right are set to it (vs_set, fs_set: no blending) before anything
// reads or covers them: scn_flush.
// - What the scan does not paint in a solid colour (bitmaps, gradients, device
//   text, filters) makes the pixels it touches unknown. An object that covers them makes
//   them known again; an opaque edge over them is added up over a copy (scn_hold).
// - A layer with a blend mode is laid over the target sub-pixel by sub-pixel (scn_lay;
//   from_shumway/acid/acid-blend-2: an edge is cut over the stage's own sub-pixels).
//   An object with cacheAsBitmap is averaged first, though we draw it straight to the
//   stage (scn_cached).
// HIGH_SCENE (stroke_snap.h) builds it in; SWF_HIGH_SCENE=0 or 1 turns it off or on.
// ---------------------------------------------------------------------------
enum { SCN_ONE = 0, SCN_CELL = 1, SCN_UNKNOWN = 2, SCN_KIND = 3, SCN_WRONG = 4, SCN_HELD = 8 };
// unknown: one bit per sub-pixel. held: those show what scn_hold copied, and nothing else.
// late: c is what was painted since the target's break (scn_break) or, where the ground is not
// known, since then; 0 = nothing yet. It lies over `base`; unknown is 0 or 0xFFFF, for the base.
typedef struct { u32 c[16]; u32 base; u16 unknown; u8 held, late; } ScnCell;
typedef struct
{
	int w, h, pad;            // px; the stage's origin is at (pad, pad)
	int stage, dead;          // the stage, not a layer; nothing is known about it
	u32 fill;                 // the colour it starts with
	int foreign;              // some pixels are SCN_UNKNOWN
	int gaps;                 // some pixels or sub-pixels are, or were, unknown
	int late;                 // after the break (scn_break)
	int count;                // once and twice are kept (scn_count)
	u16 *once, *twice, *now;  // one bit for each sub-pixel: something, more than one paint, the paint `by` is there
	u32* by;                  // the last paint in the pixel
	size_t count_cap;
	int cut;                  // an ALPHA or ERASE child was laid over it
	int mark;                 // an ALPHA child: paint of alpha 0 counts: red = 255 where it painted, less where an average is laid (fs_alpha_mark)
	u32* px;                  // premultiplied RGBA, or the number of the cell
	u32 *top, *base;          // late, for pixels without a cell: what was painted since the break, and the colour before it
	int fresh[4];             // where that was
	                          // SCN_UNKNOWN and held: base = the first of those paints, px = the later ones
	u8* st;                   // SCN_*
	int (*wrong)[2];          // per row: where SCN_WRONG may be set
	int box[4];               // what was painted
	int seen[4];              // where, if only a part is computed: scn_limits at its start
	size_t cap, row_cap;
	ScnCell* cell; size_t cell_n, cell_cap;
} ScnTarget;
#define SCN_LEVELS 8
static ScnTarget scn_target[SCN_LEVELS], scn_cache;       // scn_cache: the open cacheAsBitmap object
static int scn_level = -1;
static u8 scn_cab[SCN_LEVELS];                            // 1: that layer is the bitmap of a cached clip with a blended child; it averages its sub-pixels when it is laid down
static int scn_in_cab = 0;                                // the event is inside such a one
static u32 scn_ground = 0;                                // the stage's colour
static int scn_last[4];                                   // the box of the layer closed last; scn_last_ok: 1 = nothing was drawn since, 2 = the next draw is that layer (scn_lay)
static int scn_last_pad = 0, scn_last_cab = 0;            // its padding; it was a cached clip's
static WGPURenderPipeline scn_pipeline = NULL;

static int scn_on(void)
{
	static int on = -1;
	if (on < 0)
	{
		const char* e = getenv("SWF_HIGH_QGRID");         // then the shaders do not know the target's size
		on = lowq_scan_opt("SWF_HIGH_SCENE", HIGH_SCENE == 1) && !(e != NULL && e[0] == '0');
	}
	return on && hqs_on();
}

static ScnTarget* scn_top(void) { return scn_level >= 0 && scn_level < SCN_LEVELS && !scn_target[scn_level].dead ? &scn_target[scn_level] : NULL; }

static void scn_box_add(ScnTarget* t, int x0, int y0, int x1, int y1)
{
	for (int* b = t->box; b != NULL; b = b == t->box ? t->fresh : NULL)
	{
		if (x0 < b[0]) b[0] = x0;
		if (y0 < b[1]) b[1] = y0;
		if (x1 > b[2]) b[2] = x1;
		if (y1 > b[3]) b[3] = y1;
	}
}

// What is computed of each target, in px of the stage: all of it, or (scn_part) only what differs from the last frame.
#define SCN_ALL { -(1 << 28), -(1 << 28), 1 << 28, 1 << 28 }
static int scn_clip[4] = SCN_ALL;
static int scn_part = 0, scn_part_fail = 0;   // fail: what is outside the clip matters, too
static int scn_measure = 0;                   // scn_paint_item only finds what it would touch
static void scn_limits(const ScnTarget* t, int l[4])
{
	l[0] = scn_clip[0] + t->pad > 0 ? scn_clip[0] + t->pad : 0; l[1] = scn_clip[1] + t->pad > 0 ? scn_clip[1] + t->pad : 0;
	l[2] = scn_clip[2] + t->pad < t->w ? scn_clip[2] + t->pad : t->w; l[3] = scn_clip[3] + t->pad < t->h ? scn_clip[3] + t->pad : t->h;
}

// Starts a target of w x h px. Only what was painted since the last start is cleared,
// unless the colour or the size is another.
static void scn_start(ScnTarget* t, int w, int h, int pad, int stage)
{
	const size_t n = (size_t) w * (size_t) h;
	const u32 c = stage ? scn_ground : 0;
	const int same = t->px != NULL && t->w == w && t->h == h && t->fill == c;
	t->dead = 1;
	if (w <= 0 || h <= 0 || w > 0x7FFF || h > 0xFFFF) return;
	if (n > t->cap)
	{
		u32* p = (u32*) realloc(t->px, n * sizeof(u32));
		if (p != NULL) t->px = p;
		u8* s = (u8*) realloc(t->st, n);
		if (s != NULL) t->st = s;
		u32* o = stage ? (u32*) realloc(t->top, 2 * n * sizeof(u32)) : NULL;
		if (o != NULL) { t->top = o; t->base = o + n; }
		if (p == NULL || s == NULL || (stage && o == NULL)) { t->w = 0; return; }
		t->cap = n;
	}
	if ((size_t) h > t->row_cap)
	{
		int (*r)[2] = realloc(t->wrong, (size_t) h * sizeof(*r));
		if (r == NULL) { t->w = 0; return; }
		t->wrong = r;
		t->row_cap = (size_t) h;
	}
	if (same)
	{
		int b[4];
		for (int i = 0; i < 4; i++) b[i] = i < 2 ? (t->box[i] > t->seen[i] ? t->box[i] : t->seen[i]) : (t->box[i] < t->seen[i] ? t->box[i] : t->seen[i]);
		for (int y = b[1]; b[2] > b[0] && y < b[3]; y++)
		{
			const size_t at = (size_t) y * w + b[0], m = (size_t) (b[2] - b[0]);
			for (size_t i = 0; i < m; i++) t->px[at + i] = c;
			memset(t->st + at, SCN_ONE, m);
			t->wrong[y][0] = w; t->wrong[y][1] = 0;
		}
	}
	else
	{
		for (size_t i = 0; i < n; i++) t->px[i] = c;
		memset(t->st, SCN_ONE, n);
	}
	if (!same) for (int y = 0; y < h; y++) { t->wrong[y][0] = w; t->wrong[y][1] = 0; }
	t->w = w; t->h = h; t->pad = pad;
	scn_limits(t, t->seen);
	t->fill = c;
	t->stage = stage;
	t->mark = t->count = t->foreign = t->gaps = t->late = 0;
	t->cell_n = 0;
	t->box[0] = w; t->box[1] = h; t->box[2] = t->box[3] = 0;
	memcpy(t->fresh, t->box, sizeof(t->fresh));
	t->dead = 0;
}

static int scn_marking;   // paints go into an ALPHA child: red is how much is painted (ScnTarget mark)
static u32 scn_mark_over(u32 d, u32 p, u32 a)
{
	const u32 r = p & 0xFFu;
	return (r + (d & 0xFFu) * (255 - r) / 255) | ((p >> 24) + ((d >> 24) * (256 - a) >> 8)) << 24;
}
static inline u32 scn_over(u32 d, u32 p, u32 a)
{
	if (scn_marking) return scn_mark_over(d, p, a);
	if (a == 0) return d;
	const u32 k = 256 - a;
	return p + (((d & 0xFF00FFu) * k >> 8) & 0xFF00FFu) + (((d >> 8) & 0xFF00FFu) * k & 0xFF00FF00u);
}

static u32 scn_average(const ScnCell* e)
{
	u32 lo = 0, hi = 0;   // two channels each, 12 bits are enough for a sum
	for (int i = 0; i < 16; i++) { lo += e->c[i] & 0xFF00FFu; hi += (e->c[i] >> 8) & 0xFF00FFu; }
	return ((lo >> 4) & 0xFF00FFu) | ((hi >> 4) & 0xFF00FFu) << 8;
}

// The one colour of a cell with a known ground.
static u32 scn_flat(const ScnCell* e)
{
	const u32 c = scn_average(e);
	return e->late ? scn_over(e->base, c, c >> 24) : c;
}

// n pixels from i on are not known any more.
static void scn_lose(ScnTarget* t, size_t i, size_t n)
{
	memset(t->st + i, SCN_UNKNOWN, n);
	t->foreign = t->gaps = 1;
	if (!t->stage) return;
	memset(t->px + i, 0, n * sizeof(u32));
	memset(t->top + i, 0, n * sizeof(u32));
	memset(t->base + i, 0, n * sizeof(u32));
}

static inline void scn_wrong(ScnTarget* t, int x0, int x1, int y)
{
	if (x0 < t->wrong[y][0]) t->wrong[y][0] = x0;
	if (x1 > t->wrong[y][1]) t->wrong[y][1] = x1;
}

typedef struct { u32 p, a; int solid; } ScnPaint;   // premultiplied colour, its alpha; solid = 0: not known

// --- Events (s34 w2-browser-text). All that changes the targets, or asks them something, is an
// event: what it depends on (ScnIn), the record and the masks it needs, kept in scn_mem, and
// what came of it: rects to set (scn_out), a copy to make, an answer. The events of the
// last frame stay. As long as those of this frame are the same, one after another, nothing is
// computed: the old results are given out again. At the first one that differs the targets
// are brought to where they stood before it (scn_resume), and from there on everything is computed.
// So a still scene costs a comparison per event, and one where something moves in front of a
// still ground costs what is drawn from that object on.
enum { SCN_FRAME, SCN_FLUSH, SCN_BEFORE, SCN_AFTER, SCN_NOTE, SCN_BREAK, SCN_OPEN, SCN_MERGE, SCN_LAY, SCN_ASK, SCN_PUSH, SCN_POP };
enum { SCN_CACHED = 1, SCN_PASS = 2, SCN_COPYABLE = 4, SCN_MASKS_KNOWN = 8, SCN_SCANNED = 16, SCN_OWN_CACHE = 32, SCN_IS_LAYER = 64, SCN_FILTERED = 128,
       SCN_NEAR = 256, SCN_IN_CAB = 512, SCN_LAST_CAB = 1024, SCN_ON_CACHED = 2048 };   // NEAR: a box in `a`; scn_cab_n, scn_last_cab, ground_cached

typedef struct   // compared as bytes: no gaps
{
	u32 op, flags;
	int level;
	int a[4];                 // FRAME, PUSH: w, h, pad, the ground; AFTER: a box; LAY, ASK, NOTE: scn_last, or (NEAR) what a filter reaches, without the pad; BREAK: first
	int cut[4];               // the scissor
	int mode; float mul, add; // scn_how; PUSH: scn_layer_mode
	uint64_t id[2];           // the record and its frame
	int frame[2];
	uint64_t paint;           // of its items
	uint64_t mask[2];         // the open masks
} ScnIn;
_Static_assert(sizeof(ScnIn) == 104, "ScnIn is compared as bytes");
typedef struct
{
	ScnIn in;
	size_t rec, rn, paints, mask;   // in scn_mem; mask 0 = none
	size_t mem, out;                // where scn_mem and scn_out ended before it
	size_t rects;                   // from `out` on
	int held;                       // the rects need the copy
	int hold[4], hold_w, hold_h;    // what is copied after them; hold_w 0 = nothing
	int answer;                     // BEFORE: is the paint known; NOTE, POP: is there a target; ASK
	int box[4], pad;                // POP
	int touch[4];                   // the px of the target it may change (BEFORE: a mismatched one's, for its AFTER)
	int solid;                      // BEFORE: nothing was set before it
	u32 work;                       // about how many words and px it goes over
} ScnEvent;
static ScnEvent* scn_ev = NULL;
static size_t scn_ev_n = 0, scn_ev_cap = 0, scn_ev_at = 0;   // kept, room, and of this frame so far
static int scn_same = 0;                  // all of this frame so far were the last one's
static u32* scn_mem = NULL;
static size_t scn_mem_n = 0, scn_mem_cap = 0, scn_mem_mask = 0;   // scn_mem_mask: where the last mask is
static u32 (*scn_out)[4] = NULL;
static size_t scn_out_n = 0, scn_out_cap = 0;
static ScnEvent* scn_e = NULL;            // the one being computed
static int scn_busy = 0;                  // scn_hold ends the pass by itself
static void scn_flush_now(void);

static void scn_box_none(int b[4]) { b[0] = b[1] = 1 << 28; b[2] = b[3] = -(1 << 28); }
static void scn_box_join(int b[4], const int a[4], int d)   // a, moved by d
{
	if (a[2] <= a[0] || a[3] <= a[1]) return;
	for (int i = 0; i < 4; i++) if (i < 2 ? a[i] + d < b[i] : a[i] + d > b[i]) b[i] = a[i] + d;
}

static int scn_probe = 0;   // 1 = nothing is painted, |= 2 where an opaque edge falls on a pixel that is not held

// The sub-pixels of pixel i, made from its one colour if there are none yet.
static ScnCell* scn_cell(ScnTarget* t, size_t i)
{
	const int kind = t->st[i] & SCN_KIND;
	if (kind == SCN_CELL) return &t->cell[t->px[i]];
	if (t->cell_n == t->cell_cap)
	{
		ScnCell* q = (ScnCell*) hqs_grow(t->cell, &t->cell_cap, t->cell_n + 1, sizeof(ScnCell));
		if (q == NULL) { t->st[i] = SCN_UNKNOWN; t->gaps = 1; return NULL; }
		t->cell = q;
	}
	ScnCell* e = &t->cell[t->cell_n];
	e->late = t->late || (kind == SCN_UNKNOWN && t->stage);
	e->base = e->late ? t->base[i] : t->px[i];
	const u32 c = e->late ? t->top[i] : t->px[i];
	for (int s = 0; s < 16; s++) e->c[s] = c;
	e->unknown = kind == SCN_UNKNOWN ? 0xFFFFu : 0;
	e->held = (t->st[i] & SCN_HELD) != 0;
	t->px[i] = (u32) t->cell_n++;
	return e;
}

// A child in SUBTRACT, INVERT or HARDLIGHT: how often each sub-pixel was painted (scn_blend).
static void scn_count_start(ScnTarget* t)
{
	const size_t n = (size_t) t->w * (size_t) t->h;
	if (t->dead) return;
	if (n > t->count_cap)
	{
		u32* p = (u32*) realloc(t->by, n * (sizeof(u32) + 3 * sizeof(u16)));
		if (p == NULL) return;
		t->by = p;
		t->count_cap = n;
	}
	t->once = (u16*) (t->by + n);
	t->twice = t->once + n;
	t->now = t->twice + n;
	memset(t->by, 0, n * (sizeof(u32) + 3 * sizeof(u16)));
	t->count = 1;
}
static u32 scn_paint_id = 0;   // the fill and the stroke of a shape are two paints, two strokes of one style are one
static inline void scn_count(ScnTarget* t, int x0, int x1, int y, u32 mask)
{
	if (!t->count || scn_probe) return;
	for (size_t i = (size_t) y * t->w + x0, e = i + (x1 - x0); i < e; i++)
	{
		if (t->by[i] != scn_paint_id) { t->by[i] = scn_paint_id; t->now[i] = 0; }
		t->twice[i] |= (u16) (t->once[i] & mask & ~(u32) t->now[i]);
		t->once[i] |= (u16) mask;
		t->now[i] |= (u16) mask;
	}
}

// Paints the sub-pixels `mask` of pixel (x, y): bit 4 * row + column.
static void scn_paint_px_in(ScnTarget* t, int x, int y, u32 mask, ScnPaint c)
{
	const size_t i = (size_t) y * t->w + x;
	u8* st = &t->st[i];
	const int kind = *st & SCN_KIND;
	if (kind == SCN_UNKNOWN && (!c.solid || (c.a != 255 && !t->stage)))
	{
		if (!scn_probe) scn_lose(t, i, 1);   // a copy of it is out of date
		return;
	}
	if (scn_probe) { scn_probe |= kind == SCN_UNKNOWN && !(*st & SCN_HELD) ? 2 : 0; return; }
	// The shader's cut is exact for one opaque paint over the stage's colour.
	const int right = kind == SCN_ONE && *st == SCN_ONE && t->stage && t->px[i] == scn_ground && c.a == 255 && !t->late;
	ScnCell* e = scn_cell(t, i);
	if (e == NULL) return;
	if (!c.solid) { e->unknown |= (u16) mask; e->held = 0; t->gaps = 1; }
	else if (c.a == 255)
	{
		if (!e->late) e->unknown &= (u16) ~mask;
		for (u32 m = mask; m != 0; m &= m - 1) e->c[__builtin_ctz(m)] = c.p;
	}
	else
	{
		if (!e->late && (e->unknown & mask)) e->held = 0;
		u32 from = 0, to = scn_over(0, c.p, c.a);   // most sub-pixels are like their neighbour
		for (u32 m = mask; m != 0; m &= m - 1)
		{
			u32* d = &e->c[__builtin_ctz(m)];
			if (*d != from) { from = *d; to = scn_over(from, c.p, c.a); }
			*d = to;
		}
	}
	*st = SCN_CELL;
	if (!right && (e->unknown == 0 || e->held)) { *st |= SCN_WRONG; scn_wrong(t, x, x + 1, y); }
}

// Paints the whole pixels [x0, x1) of row y.
static void scn_paint_run_in(ScnTarget* t, int x0, int x1, int y, ScnPaint c)
{
	if (x1 <= x0) return;
	u32* px = t->px + (size_t) y * t->w;
	u8* st = t->st + (size_t) y * t->w;
	if (scn_probe)
	{
		if (t->stage && c.solid && c.a != 255)
			for (int x = x0; x < x1; x++) if ((st[x] & (SCN_KIND | SCN_HELD)) == SCN_UNKNOWN) { scn_probe |= 2; return; }
		return;
	}
	if (!c.solid)
	{
		scn_lose(t, (size_t) y * t->w + x0, (size_t) (x1 - x0));
		return;
	}
	if (c.a == 255)
	{
		for (int x = x0; x < x1; x++) px[x] = c.p;
		if (t->late) memcpy(t->top + (size_t) y * t->w + x0, px + x0, (size_t) (x1 - x0) * sizeof(u32));
		memset(st + x0, SCN_ONE, (size_t) (x1 - x0));
		return;
	}
	u32 from = 0, to = scn_over(0, c.p, c.a);   // most pixels are like their neighbour
	for (int x = x0; x < x1; x++)
	{
		const int kind = st[x] & SCN_KIND;
		if (kind == SCN_UNKNOWN && !t->stage) continue;
		if (kind == SCN_CELL) { scn_paint_px_in(t, x, y, 0xFFFFu, c); continue; }
		if (t->late || kind == SCN_UNKNOWN)
		{
			if (kind == SCN_UNKNOWN && !(st[x] & SCN_HELD)) continue;
			u32* o = t->top + (size_t) y * t->w + x;
			*o = scn_over(*o, c.p, c.a);
			u32* b = t->base + (size_t) y * t->w + x;
			if (kind == SCN_UNKNOWN && *b == 0) *b = c.p;
			else px[x] = scn_over(px[x], c.p, c.a);
			st[x] |= SCN_WRONG;
			continue;
		}
		if (px[x] != from) { from = px[x]; to = scn_over(from, c.p, c.a); }
		px[x] = to;
		st[x] = SCN_ONE | SCN_WRONG;
	}
	scn_wrong(t, x0, x1, y);
}

static inline void scn_paint_px(ScnTarget* t, int x, int y, u32 mask, ScnPaint c)
{
	scn_count(t, x, x + 1, y, mask);
	scn_paint_px_in(t, x, y, mask, c);
}
static inline void scn_paint_run(ScnTarget* t, int x0, int x1, int y, ScnPaint c)
{
	scn_count(t, x0, x1, y, 0xFFFFu);
	scn_paint_run_in(t, x0, x1, y, c);
}

// --- What an object painted, kept beside its vertices (HqsKept): per item
// { y0, rows, style x, style y, spans }, the end of each row's spans, the spans.
#define SCN_HEAD 5
static size_t scn_rec_n = 0, scn_rec_cap = 0;

static void scn_record(const HqsItem* it, u32 m)
{
	if (!scn_on() || scn_soup) return;
	for (u32 i = 0; i < m; i++)
	{
		const int rows = it[i].rows;
		const HqsRow* r = hqs_row + it[i].at;
		size_t n = 0;
		for (int y = 0; y < rows; y++) n += r[y].b - r[y].a;
		u32* v = (u32*) hqs_grow(scn_rec, &scn_rec_cap, scn_rec_n + SCN_HEAD + (size_t) rows + 2 * n, sizeof(u32));
		if (v == NULL) { scn_soup = 1; return; }
		scn_rec = v;
		v += scn_rec_n;
		v[0] = (u32) it[i].y0; v[1] = (u32) rows; v[2] = it[i].sx; v[3] = it[i].sy; v[4] = (u32) n;
		HqsSub* s = (HqsSub*) (v + SCN_HEAD + rows);
		u32 k = 0;
		for (int y = 0; y < rows; y++)
		{
			memcpy(s + k, hqs_sub + r[y].a, (r[y].b - r[y].a) * sizeof(HqsSub));
			k += r[y].b - r[y].a;
			v[SCN_HEAD + y] = k;
		}
		scn_rec_n += SCN_HEAD + (size_t) rows + 2 * n;
	}
}

static void scn_record_start(void) { scn_rec_n = 0; scn_soup = 0; }
static size_t scn_record_size(void) { return scn_soup ? 0 : scn_rec_n; }

static float (*scn_cx)[20] = NULL;     // colour transforms written in this run
static u8* scn_cx_has = NULL;
static size_t scn_cx_cap = 0;
static void scn_note_cxform(u32 slot, const float* cx)
{
	if (!scn_on()) return;
	if (slot >= scn_cx_cap)
	{
		const size_t n = ((size_t) slot + 1) * 2;
		float (*p)[20] = realloc(scn_cx, n * sizeof(*p));
		if (p != NULL) scn_cx = p;
		u8* q = (u8*) realloc(scn_cx_has, n);
		if (q != NULL) scn_cx_has = q;
		if (p == NULL || q == NULL) return;
		memset(q + scn_cx_cap, 0, n - scn_cx_cap);
		scn_cx_cap = n;
	}
	memcpy(scn_cx[slot], cx, sizeof(*scn_cx));
	scn_cx_has[slot] = 1;
}

// The paint of a style word under a colour transform, as the shader makes it.
static ScnPaint scn_paint(const WebGPURenderContext* ctx, u32 sx, u32 sy, u32 cxform_id)
{
	ScnPaint r = { 0, 0, 0 };
	const float* c = (sx & 0xFFu) == 0 ? hqs_color(ctx, sy & 0xFFFFu) : NULL;
	const float* m = cxform_id < scn_cx_cap && scn_cx_has[cxform_id] ? scn_cx[cxform_id]
	               : ctx->cxform_data != NULL && ((size_t) cxform_id + 1) * 80 <= ctx->cxform_data_size
	               ? (const float*) ctx->cxform_data + (size_t) cxform_id * 20 : NULL;
	if (c == NULL || m == NULL) return r;
	float o[4];
	for (int i = 0; i < 4; i++)
	{
		o[i] = m[i] * c[0] + m[4 + i] * c[1] + m[8 + i] * c[2] + m[12 + i] * c[3] + m[16 + i];
		o[i] = o[i] < 0.0f ? 0.0f : o[i] > 1.0f ? 1.0f : o[i];
	}
	r.solid = 1;
	r.a = (u32) (o[3] * 255.0f + 0.01f);
	r.p = r.a << 24;
	const float cut = cxform_id != 0 ? 0.01f : 0.5f;   // CXFORM_OUT
	for (int i = 0; i < 3; i++) r.p |= ((u32) (o[i] * 255.0f + cut) * (r.a + 1) >> 8) << (8 * i);
	return r;
}

// Appends sub-row r of a record's item to `s` at n, moved to the target's sub-columns
// and cut by its sides and by the open masks. Returns the new n.
static HqsSub* scn_sub = NULL;
static size_t scn_sub_cap = 0;
static u32 scn_row(const ScnTarget* t, const u32* v, int r, const HqmMask* mask, u32 n, int lo_x, int hi_x)
{
	const int rows = (int) v[1];
	const int dx = 4 * (hqs_frame[0] + t->pad), y = (int) v[0] + r + 4 * hqs_frame[1];
	const HqsSub* sub = (const HqsSub*) (v + SCN_HEAD + rows);
	const u32 a = r > 0 ? v[SCN_HEAD + r - 1] : 0, b = v[SCN_HEAD + r];
	u32 m0 = 0, m1 = 0;
	if (mask != NULL)
	{
		if (y < mask->y0 || y >= mask->y1) return n;
		m0 = mask->row[y - mask->y0]; m1 = mask->row[y - mask->y0 + 1];
	}
	HqsSub* s = (HqsSub*) hqs_grow(scn_sub, &scn_sub_cap, n + (b - a) + (m1 - m0) + 1, sizeof(HqsSub));
	if (s == NULL) return n;
	scn_sub = s;
	for (u32 i = a; i < b; i++)
	{
		int x0 = sub[i].x0 + dx, x1 = sub[i].x1 + dx;
		if (x0 < lo_x) x0 = lo_x;
		if (x1 > hi_x) x1 = hi_x;
		if (x0 >= x1) continue;
		if (mask == NULL) { s[n].x0 = x0; s[n++].x1 = x1; continue; }
		for (u32 j = m0; j < m1 && mask->iv[j][0] + 4 * t->pad < x1; j++)
		{
			const int c0 = mask->iv[j][0] + 4 * t->pad, c1 = mask->iv[j][1] + 4 * t->pad;
			const int lo = c0 > x0 ? c0 : x0, hi = c1 < x1 ? c1 : x1;
			if (lo < hi) { s[n].x0 = lo; s[n++].x1 = hi; }
		}
	}
	return n;
}

static void scn_paint_item(ScnTarget* t, const u32* v, ScnPaint c, const HqmMask* mask)
{
	static u16* own = NULL; static size_t own_cap = 0;   // the sub-pixels of a row, by px
	u16* o = (u16*) hqs_grow(own, &own_cap, (size_t) t->w + 1, sizeof(u16));
	if (o == NULL) { t->dead = 1; return; }
	own = o;
	const int top = (int) v[0] + 4 * (hqs_frame[1] + t->pad), rows = (int) v[1];
	int box[4] = { t->w, t->h, 0, 0 };
	int first = top >> 2, last = (top + rows + 3) >> 2, lim[4] = { 0, 0, t->w, t->h };
	if (!scn_measure) scn_limits(t, lim);
	if (first < lim[1]) first = lim[1];
	if (last > lim[3]) last = lim[3];
	for (int y = first; y < last; y++)
	{
		u32 at[5] = { 0 };
		int one = 1, xl = t->w, xr = 0, in0 = 0, in1 = t->w;   // touched px; whole px, if each sub-row has one span
		for (int j = 0; j < 4; j++)
		{
			const int r = 4 * y + j - top;
			at[j + 1] = r >= 0 && r < rows ? scn_row(t, v, r, mask, at[j], 4 * lim[0], 4 * lim[2]) : at[j];
			one &= at[j + 1] == at[j] + 1;
		}
		const HqsSub* s = scn_sub;
		for (u32 i = 0; i < at[4]; i++)
		{
			const int a = s[i].x0 >> 2, b = (s[i].x1 + 3) >> 2;
			if (a < xl) xl = a;
			if (b > xr) xr = b;
			if ((s[i].x0 + 3) >> 2 > in0) in0 = (s[i].x0 + 3) >> 2;
			if (s[i].x1 >> 2 < in1) in1 = s[i].x1 >> 2;
		}
		if (xr <= xl) continue;
		if (scn_measure) goto touched;
		if (one)
		{
			for (int x = xl; x < xr; x++)
			{
				if (x == in0 && in1 > in0) { scn_paint_run(t, in0, in1, y, c); x = in1 - 1; continue; }
				u32 m = 0;
				for (int j = 0; j < 4; j++)
				{
					const int a = s[j].x0 > 4 * x ? s[j].x0 - 4 * x : 0, b = s[j].x1 < 4 * x + 4 ? s[j].x1 - 4 * x : 4;
					if (a < b) m |= ((0xFu << a) & (0xFu >> (4 - b))) << (4 * j);
				}
				if (m == 0xFFFFu) scn_paint_run(t, x, x + 1, y, c);
				else if (m != 0) scn_paint_px(t, x, y, m, c);
			}
		}
		else
		{
			memset(o + xl, 0, (size_t) (xr - xl + 1) * sizeof(u16));
			for (int j = 0; j < 4; j++)
				for (u32 i = at[j]; i < at[j + 1]; i++)
				{
					const int a = s[i].x0 >> 2, b = s[i].x1 >> 2;
					const u32 l = (0xFu << (s[i].x0 & 3)) & 0xFu, h = 0xFu >> (4 - (s[i].x1 & 3));
					if (a == b) { o[a] |= (u16) ((l & h) << (4 * j)); continue; }
					o[a] |= (u16) (l << (4 * j));
					for (int x = a + 1; x < b; x++) o[x] |= (u16) (0xFu << (4 * j));
					o[b] |= (u16) (h << (4 * j));
				}
			for (int x = xl; x < xr;)
			{
				if (o[x] != 0xFFFFu) { if (o[x] != 0) scn_paint_px(t, x, y, o[x], c); x++; continue; }
				int e = x + 1;
				while (e < xr && o[e] == 0xFFFFu) e++;
				scn_paint_run(t, x, e, y, c);
				x = e;
			}
		}
		if (scn_probe & 2) return;
	touched:
		if (xl < box[0]) box[0] = xl;
		if (y < box[1]) box[1] = y;
		if (xr > box[2]) box[2] = xr;
		box[3] = y + 1;
	}
	if (box[2] <= box[0] || scn_probe) return;
	if (scn_measure || !scn_part) scn_box_join(scn_e->touch, box, 0);
	if (!scn_measure && !scn_part) scn_box_add(t, box[0], box[1], box[2], box[3]);   // else: SCN_AFTER
}

// Up to the first object with a filter the sub-pixels are added up over the stage's
// colour. From there on what is painted is added up by itself, from nothing, and laid over the
// picture, and each bitmap (a filter's, cacheAsBitmap) ends the sum before it: what comes
// next starts from nothing again. A layer with a blend mode does not end it. That is one level at
// an edge. Flash Player 32: regression/scene_edges_high; a blur, a blur of 0, a colour
// matrix and a drop shadow alike (regression/avm{1,2}_sum_*_high; first = 1). An object that
// is only cached does not start it: from_shumway/acid/acid-mask, visual/cache_as_bitmap/masks;
// a cached clip with a blended child does (regression/avm{1,2}_child_rest_high).
// Not modelled: Flash repaints only what changed. What it repaints apart from the filtered
// object goes on over the stage's colour (visual/edittext/edittext_selection_color).
static void scn_break_now(int first)
{
	ScnTarget* t = scn_top();
	if (t == NULL || !t->stage || (!first && !t->late)) return;
	scn_flush_now();
	const size_t n = (size_t) t->w * t->h;
	first = !t->late;
	int l[4];
	scn_limits(t, l);
	if (first && !scn_part) { memset(t->top, 0, n * sizeof(u32)); memcpy(t->base, t->px, n * sizeof(u32)); }
	else if (first && l[2] > l[0])
		for (int y = l[1]; y < l[3]; y++)
		{
			const size_t at = (size_t) y * t->w + l[0], m = (size_t) (l[2] - l[0]) * sizeof(u32);
			memset(t->top + at, 0, m); memcpy(t->base + at, t->px + at, m);
		}
	t->late = 1;
	const int x0 = t->fresh[0] > l[0] ? t->fresh[0] : l[0], x1 = t->fresh[2] < l[2] ? t->fresh[2] : l[2];
	for (int y = t->fresh[1] > l[1] ? t->fresh[1] : l[1]; y < t->fresh[3] && y < l[3]; y++)
		for (int x = x0; x < x1; x++)
		{
			const size_t i = (size_t) y * t->w + x;
			if ((t->st[i] & SCN_KIND) == SCN_CELL)
			{
				const ScnCell* e = &t->cell[t->px[i]];
				if (e->unknown != 0) { scn_lose(t, i, 1); continue; }
				t->px[i] = scn_flat(e);
				t->st[i] = SCN_ONE;
			}
			else if ((t->st[i] & SCN_KIND) == SCN_UNKNOWN)
			{
				if (first || t->top[i] != 0) scn_lose(t, i, 1);   // the copy is older than that
				continue;
			}
			t->base[i] = t->px[i];
			t->top[i] = 0;
		}
	t->fresh[0] = t->w; t->fresh[1] = t->h; t->fresh[2] = t->fresh[3] = 0;
	t->cell_n = 0;
}

// Lays the cached object over the target and starts it again.
static void scn_merge_now(void)
{
	ScnTarget *t = scn_top(), *s = &scn_cache;
	if (t == NULL || s->dead || s->box[2] <= s->box[0]) return;
	const int late = t->late;
	t->late = 0;   // the bitmap is ground (scn_break came before it)
	scn_paint_id++;
	scn_marking = t->mark;
	int l[4];
	scn_limits(s, l);
	for (int i = 0; i < 4; i++) if (i < 2 ? s->box[i] > l[i] : s->box[i] < l[i]) l[i] = s->box[i];
	for (int y = l[1]; y < l[3]; y++)
		for (int x = l[0], x1; x < l[2]; x = x1)
		{
			const size_t i = (size_t) y * s->w + x;
			const int kind = s->st[i] & SCN_KIND;
			x1 = x + 1;
			if (kind == SCN_ONE)   // a run of one colour
				while (x1 < l[2] && s->st[i + (x1 - x)] == s->st[i] && s->px[i + (x1 - x)] == s->px[i]) x1++;
			const ScnCell* e = kind == SCN_CELL ? &s->cell[s->px[i]] : NULL;
			const u32 p = e != NULL ? scn_flat(e) : s->px[i];
			ScnPaint c = { p, p >> 24, kind != SCN_UNKNOWN && (e == NULL || e->unknown == 0) };
			if (c.solid && p == 0) continue;
			scn_paint_run(t, x, x1, y, c);
			if (c.solid && c.a == 255 && (s->st[i] & SCN_WRONG))
			{
				for (int k = 0; k < x1 - x; k++) t->st[i + k] |= SCN_WRONG;
				scn_wrong(t, x, x1, y);
			}
		}
	t->late = late;
	scn_box_add(t, s->box[0], s->box[1], s->box[2], s->box[3]);
	for (int y = l[1]; late && y < l[3]; y++)
		for (int x = l[0]; x < l[2]; x++)
		{
			const size_t i = (size_t) y * t->w + x;
			if ((t->st[i] & SCN_KIND) == SCN_UNKNOWN) scn_lose(t, i, 1); else t->base[i] = t->px[i];
		}
	scn_marking = 0;
	scn_start(s, s->w, s->h, s->pad, 0);
}

static void scn_cache_open_now(void)
{
	const ScnTarget* t = scn_top();
	scn_cache.dead = 1;
	if (t != NULL) scn_start(&scn_cache, t->w, t->h, t->pad, 0);
}

// What the GPU painted by itself (a filter, a bitmap, a gradient) is not known, but it can be
// kept: the target is copied before the first opaque edge falls on it, and fs_set adds
// up the copy's sub-pixels and the known ones.
#define SCN_COPIES_MAX 16   // per frame
static struct { WGPUBindGroup bg; WGPUTexture t; int w, h, level, copies; } scn_held;

// Sets the pixels whose colour the GPU has wrong. The pass has to be open.
// What fs_set needs to set pixel i: its colour, over = 0; two = 1: what lies over the
// copy, and what lies over that.
static u32 scn_set_word(const ScnTarget* t, size_t i, u32* over, u32* two)
{
	*over = *two = 0;
	const int kind = t->st[i] & SCN_KIND;
	if (kind == SCN_UNKNOWN) { *two = 1; *over = t->px[i]; return t->base[i]; }
	if (kind == SCN_ONE) return t->px[i];
	const ScnCell* e = &t->cell[t->px[i]];
	if (e->unknown == 0) return scn_flat(e);
	if (e->late)
	{
		// Without a break the sub-pixels are added up over the ground's own. { red, green,
		// bare sub-pixels }, { blue, alpha, sub-pixels of that alpha, 3 }: one alpha at a time
		u32 r = 0, g = 0, b = 0, bare = 0, m = 0, al = 0, more = t->late != 0;
		for (int k = 0; k < 16; k++)
		{
			const u32 c = e->c[k], a = c >> 24;
			r += c & 0xFFu; g += c >> 8 & 0xFFu; b += c >> 16 & 0xFFu;
			if (a == 0) bare++;
			else if (a != 255) { more |= m != 0 && a != al; al = a; m++; }
		}
		if (!more) { *over = b | al << 12 | m << 20 | 3u << 30; return r | g << 12 | bare << 24; }
		*two = 1;
		return scn_average(e);
	}
	// { red, green, sub-pixels of the ground }, { blue, alpha, 1 }
	u32 sum[4] = { 0 };
	for (int k = 0; k < 16; k++)
		if (!(e->unknown >> k & 1)) for (int j = 0; j < 4; j++) sum[j] += e->c[k] >> (8 * j) & 0xFFu;
	*over = sum[2] | sum[3] << 12 | 1u << 31;
	return sum[0] | sum[1] << 12 | (u32) __builtin_popcount(e->unknown) << 24;
}

static void scn_flush_now(void)
{
	if (scn_cached && !scn_in_cab) scn_merge_now();
	ScnTarget* t = scn_top();
	if (t == NULL || !(scn_e->in.flags & SCN_PASS) || t->mark) return;
	u32 (*q)[4] = scn_out + scn_out_n;
	size_t n = 0, a = 0, b = 0;   // q[a .. b): the runs that end at the row above
	int last = -2, held = 0, lim[4];
	scn_limits(t, lim);
	for (int y = lim[1]; y < lim[3]; y++)
	{
		const int x1 = t->wrong[y][1];
		if (x1 <= t->wrong[y][0]) continue;
		const size_t from = n;
		size_t p = y == last + 1 ? a : b;
		u8* st = t->st + (size_t) y * t->w;
		u32 c2 = 0, o2 = 0, t2 = 0;
		int next = -1;   // the pixel that c2, o2 and t2 are of
		for (int x = t->wrong[y][0]; x < x1;)
		{
			if (!(st[x] & SCN_WRONG)) { x++; continue; }
			const size_t i0 = (size_t) y * t->w;
			u32 over = o2, two = t2;
			const u32 c = x == next ? c2 : scn_set_word(t, i0 + x, &over, &two);
			const int same = two || over == 0;   // the same for a run
			held |= (over | two) != 0;
			int e = x;
			do st[e++] &= (u8) ~SCN_WRONG;
			while (same && e < x1 && (st[e] & SCN_WRONG) && (c2 = scn_set_word(t, i0 + (next = e), &o2, &t2)) == c && o2 == over && t2 == two);
			const u32 at = (u32) x | (u32) y << 16;
			while (p < b && (q[p][0] & 0xFFFFu) < (u32) x) p++;
			if (scn_out_n + n + 1 > scn_out_cap || scn_out == NULL)
			{
				u32 (*r)[4] = hqs_grow(scn_out, &scn_out_cap, scn_out_n + n + 1, sizeof(*r));
				if (r == NULL) { t->dead = 1; return; }
				scn_out = r;
				q = scn_out + scn_out_n;
			}
			q[n][0] = at; q[n][1] = (u32) (e - x) | two << 15 | 1u << 16; q[n][2] = c; q[n][3] = over;
			// The same as above it: that run gets longer, and goes on in this row's place.
			if (p < b && (q[p][0] & 0xFFFFu) == (u32) x && (q[p][1] & 0xFFFFu) == ((u32) (e - x) | two << 15) && q[p][2] == c && same && q[p][3] == over)
			{
				q[n][0] = q[p][0]; q[n][1] = q[p][1] + 0x10000u;
				q[p][1] = 0;
			}
			n++;
			x = e;
		}
		t->wrong[y][0] = t->w; t->wrong[y][1] = 0;
		a = from; b = n; last = y;
	}
	size_t m = 0;
	for (size_t i = 0; i < n; i++) if (q[i][1] != 0) { if (m != i) memcpy(q[m], q[i], sizeof(*q)); m++; }
	scn_out_n += m;
	scn_e->rects += m;
	scn_e->held |= held;
}

// Draws what the event's flush has made.
static void scn_set(WebGPURenderContext* ctx, const ScnEvent* ev)
{
	const u32 m = (u32) ev->rects;
	const int held = ev->held;
	size_t at = 0;
	if (m == 0 || !hqs_stage(ctx, (const u32*) (scn_out + ev->out), m, NULL, 0, &at)) return;
	const WGPURenderPassEncoder pass = ctx->render_pass;
	const WGPURenderPipeline pipe = g_rp.pipe;
	WGPUBindGroup group[RP_GROUPS];
	memcpy(group, g_rp.group, sizeof(group));
	const WGPUBuffer vb = g_rp.vb;
	const int own = scn_own;
	scn_own = 1;
	g_rp.vb = NULL;
	wgpuRenderPassEncoderSetPipeline(pass, scn_pipeline);
	wgpuRenderPassEncoderSetBindGroup(pass, 0, ctx->vertex_storage_bg, 0, NULL);
	wgpuRenderPassEncoderSetBindGroup(pass, 1, ctx->vertex_uniform_bg, 0, NULL);
	if (held) wgpuRenderPassEncoderSetBindGroup(pass, 3, scn_held.bg, 0, NULL);
	wgpuRenderPassEncoderDraw(pass, 6, m, 0, (u32) at);
	scn_own = own;
	g_rp.pipe = pipe;
	memcpy(g_rp.group, group, sizeof(group));
	g_rp.vb = vb;
}

// The px box of n vertices, grown as the vertex stage may move them; 0 = the whole target.
static int scn_bounds(const WebGPURenderContext* ctx, size_t offset, size_t n, u32 transform_id, int box[4])
{
	const u32* v = offset < ctx->dynamic_vertex_base ? (ctx->shape_data != NULL && !g_ext_blind ? (const u32*) ctx->shape_data + offset * 4 : NULL)
	             : ctx->dyn_vtx_staging != NULL ? ctx->dyn_vtx_staging + (offset - ctx->dynamic_vertex_base) * 4 : NULL;
	double k[7], b[4] = { 1.0e9, 1.0e9, -1.0e9, -1.0e9 };
	if (v == NULL || !stroke_device_affine(ctx, transform_id, k, NULL)
	    || hairline_xform[(size_t) transform_id * 16 + 15] != 1.0f) return 0;
	for (size_t i = 0; i < n; i++)
	{
		float p[2];
		memcpy(p, v + i * 4, sizeof(p));
		const double x = k[0] * p[0] + k[1] * p[1] + k[2], y = k[3] * p[0] + k[4] * p[1] + k[5];
		if (!(fabs(x) < 1.0e6 && fabs(y) < 1.0e6)) return 0;
		b[0] = fmin(b[0], x); b[1] = fmin(b[1], y);
		b[2] = fmax(b[2], x); b[3] = fmax(b[3], y);
	}
	const double m = FILTER_EXT_MARGIN;
	box[0] = (int) floor(b[0] - m) + ctx->filter_pad; box[1] = (int) floor(b[1] - m) + ctx->filter_pad;
	box[2] = (int) ceil(b[2] + m) + ctx->filter_pad; box[3] = (int) ceil(b[3] + m) + ctx->filter_pad;
	return 1;
}

// Nothing is known any more about the pixels in the box (NULL: about any).
static void scn_forget(const int* box)
{
	ScnTarget* t = scn_top();
	if (t == NULL) return;
	int b[4] = { 0, 0, t->w, t->h };
	if (box != NULL)
		for (int i = 0; i < 4; i++)
			if (i < 2 ? box[i] > b[i] : box[i] < b[i]) b[i] = box[i];
	if (b[2] <= b[0] || b[3] <= b[1]) return;
	scn_box_add(t, b[0], b[1], b[2], b[3]);
	scn_box_join(scn_e->touch, b, 0);
	int l[4];
	scn_limits(t, l);
	for (int i = 0; i < 4; i++) if (i < 2 ? l[i] > b[i] : l[i] < b[i]) b[i] = l[i];
	if (b[2] <= b[0] || b[3] <= b[1]) return;
	t->foreign = 1;
	for (int y = b[1]; y < b[3]; y++)
		scn_lose(t, (size_t) y * t->w + b[0], (size_t) (b[2] - b[0]));
}

// Copies the open target, and holds all pixels of it that are not known.
static WGPUTexture scn_hold_from(const WebGPURenderContext* ctx)
{
	return turned_layer_open() || g_nested_filter_level >= 0 ? NULL
	     : g_pass_view == NULL ? (ctx->offscreen_depth == 0 ? ctx->main_color_texture : NULL)
	     : g_pass_view == ctx->filter_view_a ? ctx->filter_tex_a : NULL;
}

static void scn_hold_now(void)
{
	ScnTarget* t = scn_top();
	if (!(scn_e->in.flags & SCN_COPYABLE) || scn_held.copies >= SCN_COPIES_MAX) return;
	if (scn_held.level >= 0 && scn_held.level < scn_level) return;   // an outer target still needs its copy
	scn_flush_now();
	int* box = scn_e->hold;   // of the pixels that are held
	box[0] = t->w; box[1] = t->h; box[2] = box[3] = 0;
	for (int y = t->box[1]; y < t->box[3]; y++)
		for (int x = t->box[0]; x < t->box[2]; x++)
		{
			const size_t i = (size_t) y * t->w + x;
			if ((t->st[i] & SCN_KIND) == SCN_CELL && t->cell[t->px[i]].unknown != 0) scn_lose(t, i, 1);   // set already
			if ((t->st[i] & SCN_KIND) != SCN_UNKNOWN) continue;
			if (t->stage && t->top[i] != 0) scn_lose(t, i, 1);   // the copy has it
			t->st[i] = SCN_UNKNOWN | SCN_HELD;
			if (x < box[0]) box[0] = x;
			if (x >= box[2]) box[2] = x + 1;
			if (y < box[1]) box[1] = y;
			box[3] = y + 1;
		}
	scn_e->hold_w = t->w; scn_e->hold_h = t->h;
	scn_held.level = scn_level;
	scn_held.copies++;
}

static void scn_hold(WebGPURenderContext* ctx, const ScnEvent* ev)
{
	if (scn_held.w < ev->hold_w || scn_held.h < ev->hold_h)
	{
		if (scn_held.bg) wgpuBindGroupRelease(scn_held.bg);
		if (scn_held.t) wgpuTextureRelease(scn_held.t);
		scn_held.bg = NULL;
		scn_held.w = ev->hold_w > scn_held.w ? ev->hold_w : scn_held.w;
		scn_held.h = ev->hold_h > scn_held.h ? ev->hold_h : scn_held.h;
		WGPUTextureDescriptor td = {0};
		td.label = WGPU_LABEL("scene_ground");
		td.dimension = WGPUTextureDimension_2D;
		td.size = (WGPUExtent3D){(u32) scn_held.w, (u32) scn_held.h, 1};
		td.format = ctx->surface_format;
		td.mipLevelCount = 1;
		td.sampleCount = 1;
		td.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
		scn_held.t = wgpuDeviceCreateTexture(ctx->device, &td);
		if (scn_held.t == NULL) { scn_held.w = scn_held.h = 0; return; }
		WGPUBindGroupEntry e = {0};
		e.textureView = wgpuTextureCreateView(scn_held.t, NULL);
		WGPUBindGroupDescriptor bd = {0};
		bd.layout = hqm_bgl;
		bd.entryCount = 1;
		bd.entries = &e;
		scn_held.bg = wgpuDeviceCreateBindGroup(ctx->device, &bd);
		wgpuTextureViewRelease(e.textureView);
	}
	// The draw that asks for it has set its state already.
	const WGPUTextureView view = g_pass_view, msaa = g_pass_msaa, ds = g_pass_ds;
	const WGPURenderPipeline pipe = g_rp.pipe;
	WGPUBindGroup group[RP_GROUPS];
	memcpy(group, g_rp.group, sizeof(group));
	const WGPUBuffer vb = g_rp.vb;
	const u32 ref = g_rp.ref, first = g_rp.vb_first;
	const WGPUBindGroup bound = hqm_bound;
	scn_busy = 1;   // the end of the pass has nothing left to set
	render_webgpu_suspend_pass(ctx);
	WGPUTexelCopyTextureInfo src = {0}, dst = {0};
	src.texture = scn_hold_from(ctx);
	src.aspect = WGPUTextureAspect_All;
	dst.texture = scn_held.t;
	dst.aspect = WGPUTextureAspect_All;
	if (ev->hold[2] > ev->hold[0])
	{
		src.origin = dst.origin = (WGPUOrigin3D){(u32) ev->hold[0], (u32) ev->hold[1], 0};
		const WGPUExtent3D extent = {(u32) (ev->hold[2] - ev->hold[0]), (u32) (ev->hold[3] - ev->hold[1]), 1};
		wgpuCommandEncoderCopyTextureToTexture(ctx->encoder, &src, &dst, &extent);
	}
	if (view == NULL) render_webgpu_resume_pass(ctx);
	else begin_group_pass_on(ctx, view, msaa, ds);
	g_rp.pass = ctx->render_pass;
	g_rp.pipe = pipe;
	memcpy(g_rp.group, group, sizeof(group));
	g_rp.vb = vb;
	g_rp.vb_first = first;
	g_rp.ref = ref;
	hqm_bound = bound;
	scn_busy = 0;
}

// Is a part of the target cut off by a scissor?
static int scn_clipped(const ScnTarget* t)
{
	const int* c = scn_e->in.cut;
	return c[0] > 0 || c[1] > 0 || c[2] < t->w || c[3] < t->h;
}

// The masks that were open at the event, as the stencil has them. 0 = not known.
static int scn_mask(const WebGPURenderContext* ctx, const HqmMask** mask)
{
	static HqmMask m;
	(void) ctx;
	*mask = NULL;
	if (!(scn_e->in.flags & SCN_MASKS_KNOWN)) return 0;
	if (scn_e->mask == 0) return 1;
	u32* d = scn_mem + scn_e->mask;
	m.y0 = (int) d[0]; m.y1 = (int) d[1];
	m.row = d + 2;
	m.iv = (int (*)[2]) (d + 3 + (m.y1 - m.y0));
	*mask = &m;
	return 1;
}

// The sub-pixels of pixel (x, y) inside the masks.
static u32 scn_mask_px(const ScnTarget* t, const HqmMask* mask, int x, int y)
{
	u32 m = 0;
	const int x0 = 4 * (x - t->pad), y0 = 4 * (y - t->pad);
	for (int j = 0; j < 4; j++)
	{
		if (y0 + j < mask->y0 || y0 + j >= mask->y1) continue;
		u32 a = mask->row[y0 + j - mask->y0], b = mask->row[y0 + j - mask->y0 + 1];
		const u32 end = b;
		while (a < b)   // the first span that ends right of x0
		{
			const u32 h = (a + b) / 2;
			if (mask->iv[h][1] <= x0) a = h + 1; else b = h;
		}
		for (; a < end && mask->iv[a][0] < x0 + 4; a++)
			for (int k = 0; k < 4; k++)
				if (x0 + k >= mask->iv[a][0] && x0 + k < mask->iv[a][1]) m |= 1u << (4 * j + k);
	}
	return m;
}

// A layer's colour s over (or whatever the blend mode does with) d, both premultiplied:
// the integers of blend_shader_wgsl.
#define SCN_TWICE 0x40   // with the mode: the child painted more than once here
static u32 scn_blend(int mode, u32 s, u32 d)
{
	const int sa = (int) (s >> 24), da = (int) (d >> 24);
	if (mode == 11)
	{
		// What it covers in part, it cuts in part.
		u32 f = 255 - (s & 0xFFu) + (u32) sa;
		if (f >= 255) return d;
		return (d & 0xFFu) * f / 255 | ((d >> 8) & 0xFFu) * f / 255 << 8 | ((d >> 16) & 0xFFu) * f / 255 << 16 | (u32) da * f / 255 << 24;
	}
	if (sa == 0) return d;
	if (mode <= 2) return scn_over(d, s, (u32) sa);
	// Over a clear group these put the child's own colour, but not where two paints of it meet.
	const int twice = mode & SCN_TWICE;
	mode &= ~SCN_TWICE;
	if (da == 0 && !twice && cnt_mode(mode)) return s;
	u32 r = 0;
	for (int i = 0; i < 24; i += 8)
	{
		const int a = (int) (s >> i & 0xFFu), b = (int) (d >> i & 0xFFu);
		int v, t = 0;
		switch (mode)
		{
			case 8: v = a + b; break;
			case 9: v = b - a; break;
			case 12: v = b * (255 - sa) / 255; break;
			case 3: t = a * b; goto mix;
			case 4: t = a * (da - b) + b * sa; goto mix;
			case 5: t = a * da > b * sa ? a * da : b * sa; goto mix;
			case 6: t = a * da < b * sa ? a * da : b * sa; goto mix;
			case 7: t = abs(a * da - b * sa); goto mix;
			case 10: t = (da - b) * sa + (sa - a) * (255 - da); goto mix;
			case 13: t = 2 * b <= da ? 2 * a * b : sa * da - 2 * (da - b) * (sa - a) - 1; goto mix;
			default: t = 2 * a <= sa ? 2 * a * b : sa * da - 2 * (da - b) * (sa - a) - 1;
			mix: v = (a * (255 - da) + b * (255 - sa) + t) / 255;
		}
		r |= (u32) (v < 0 ? 0 : v > 255 ? 255 : v) << i;
	}
	const int a = mode == 12 ? da * (255 - sa) / 255 : mode == 8 || mode == 9 ? sa + da : sa + da * (255 - sa) / 255;
	return r | (u32) (a > 255 ? 255 : a) << 24;
}

// A layer's colour under the alpha row of its group (group_row of blend_shader_wgsl).
static u32 scn_row_alpha(u32 s)
{
	const float mul = scn_how.mul, add = scn_how.add;
	u32 r = 0;
	const float a = (float) (s >> 24);
	const float to = add != 0.0f ? fminf(fmaxf(floorf(a * mul + add * (scn_how.mode == 11 ? (float) (s & 0xFFu) : 255.0f) + 0.004f), 0.0f), 255.0f) : 0.0f;
	for (int i = 0; i < 32; i += 8)
	{
		const float c = (float) (s >> i & 0xFFu);
		const float v = add == 0.0f || a == 0.0f ? fminf(floorf(c * mul + 0.004f), 255.0f)
		              : i == 24 ? to : floorf(floorf(c * 255.0f / a + 0.5f) * to / 255.0f + 0.004f);
		r |= (u32) v << i;
	}
	return scn_how.mode == 11 ? (r & 0xFF000000u) | (s & 0xFFu) : r;   // red: see ScnTarget mark
}

// Both for scn_lay, which meets the same few pairs of colours again and again.
static struct { u32 s, d, r; } scn_met[256];
static struct { u32 from, to; int whole; } scn_row_met;
static void scn_lay_start(void)
{
	scn_row_met.whole = scn_how.mul == 1.0f && scn_how.add == 0.0f;
	scn_row_met.from = 0;
	scn_row_met.to = scn_row_alpha(0);
	const u32 r = scn_blend(scn_how.mode, 0, 0);
	for (int i = 0; i < 256; i++) { scn_met[i].s = scn_met[i].d = 0; scn_met[i].r = r; }
}
static inline u32 scn_layer_color(u32 s)
{
	if (scn_row_met.whole) return s;
	if (s != scn_row_met.from) { scn_row_met.from = s; scn_row_met.to = scn_row_alpha(s); }
	return scn_row_met.to;
}
static inline u32 scn_laid(u32 s, u32 d)
{
	const u32 h = (s * 0x9E3779B1u ^ d * 0x85EBCA6Bu) >> 24;
	if (scn_met[h].s != s || scn_met[h].d != d)
	{
		scn_met[h].s = s; scn_met[h].d = d;
		scn_met[h].r = scn_blend(scn_how.mode, s, d);
	}
	return scn_met[h].r;
}

static inline u32 scn_laid_at(u32 s, u32 d, int twice)
{
	return twice && d >> 24 == 0 ? scn_blend(scn_how.mode | SCN_TWICE, s, d) : scn_laid(s, d);
}

static void scn_flatten(ScnTarget* t, const int box[4])
{
	int l[4];
	scn_limits(t, l);
	for (int y = box[1] > l[1] ? box[1] : l[1]; y < box[3] && y < l[3]; y++)
		for (int x = box[0] > l[0] ? box[0] : l[0]; x < box[2] && x < l[2]; x++)
		{
			const size_t i = (size_t) y * t->w + x;
			if ((t->st[i] & SCN_KIND) != SCN_CELL || t->cell[t->px[i]].unknown != 0) continue;
			t->px[i] = scn_flat(&t->cell[t->px[i]]);
			t->st[i] = SCN_ONE;
		}
}

// Lays the layer closed last over the open target, sub-pixel by sub-pixel.
static void scn_lay_now(WebGPURenderContext* ctx)
{
	ScnTarget* t = scn_top();
	const ScnTarget* l = scn_level + 1 < SCN_LEVELS ? &scn_target[scn_level + 1] : NULL;
	const HqmMask* mask;
	if (t == NULL || l == NULL) return;
	const int dx = t->pad - l->pad;
	const int box[4] = { scn_last[0] + dx, scn_last[1] + dx, scn_last[2] + dx, scn_last[3] + dx };
	if (l->dead || scn_clipped(t) || !scn_mask(ctx, &mask)) { scn_forget(box); return; }
	if (scn_e->in.flags & SCN_LAST_CAB) scn_flatten(&scn_target[scn_level + 1], scn_last);
	scn_lay_start();
	const int counts = cnt_mode(scn_how.mode), all = counts && (scn_e->in.flags & SCN_ON_CACHED);
	if (scn_how.mode == 11 || scn_how.mode == 12) t->cut = 1;
	// After the break a group is added up from nothing, but not one that such a child cut.
	const int alone = scn_how.mode <= 2 && !l->cut;
	int lim[4];
	scn_limits(t, lim);
	for (int y = box[1] > lim[1] ? box[1] : lim[1]; y < box[3] && y < lim[3]; y++)
	{
		int hit0 = t->w, hit1 = 0;
		for (int x = box[0] > lim[0] ? box[0] : lim[0]; x < box[2] && x < lim[2]; x++)
		{
			const size_t i = (size_t) y * t->w + x, j = (size_t) (y - dx) * l->w + (x - dx);
			const int lk = l->st[j] & SCN_KIND, tk = t->st[i] & SCN_KIND;
			const ScnCell* e = lk == SCN_CELL ? &l->cell[l->px[j]] : NULL;
			if (e == NULL && lk != SCN_UNKNOWN && l->px[j] == 0) continue;
			u32 m = 0xFFFFu;
			if (mask != NULL) m = scn_mask_px(t, mask, x, y);
			if (m == 0) continue;
			const u32 twice = all ? 0xFFFFu : l->count && counts ? l->twice[j] : 0;
			if (t->count && l->count)
			{
				t->twice[i] |= (u16) (((t->once[i] & l->once[j]) | l->twice[j]) & m);
				t->once[i] |= (u16) (l->once[j] & m);
			}
			if (lk == SCN_UNKNOWN || tk == SCN_UNKNOWN || (tk == SCN_CELL && t->cell[t->px[i]].late && t->cell[t->px[i]].unknown != 0)) { scn_lose(t, i, 1); continue; }
			if (x < hit0) hit0 = x;
			hit1 = x + 1;
			if (e == NULL && tk == SCN_ONE && m == 0xFFFFu && t->late)
			{
				const u32 s = scn_layer_color(l->px[j]);
				if (s >> 24 == 0 && scn_how.mode != 11) continue;
				t->px[i] = scn_laid(s, t->px[i]);
				t->top[i] = alone ? scn_laid(s, t->top[i]) : t->px[i];
				t->st[i] = SCN_ONE | SCN_WRONG;
				continue;
			}
			if (e == NULL && tk == SCN_ONE && m == 0xFFFFu && (twice == 0 || twice == 0xFFFFu))
			{
				t->px[i] = scn_laid_at(scn_layer_color(l->px[j]), t->px[i], twice != 0);
				t->st[i] = SCN_ONE | SCN_WRONG;
				continue;
			}
			ScnCell* c = scn_cell(t, i);
			if (c == NULL) return;
			if (c->late)
			{
				if (e != NULL && e->unknown != 0) { scn_lose(t, i, 1); continue; }
				for (int k = 0; k < 16; k++)
				{
					const u32 s = scn_layer_color(e != NULL ? e->c[k] : l->px[j]);
					if (!(m >> k & 1u) || (s >> 24 == 0 && scn_how.mode != 11 && !l->cut)) continue;
					c->c[k] = scn_laid(s, alone ? c->c[k] : scn_over(c->base, c->c[k], c->c[k] >> 24));
				}
				t->st[i] = SCN_CELL | SCN_WRONG;
				continue;
			}
			const u32 one = e == NULL ? l->px[j] : 0;
			u32 s0 = 0, d0 = 0, w0 = 0, r0 = scn_laid(scn_layer_color(0), 0);   // the sub-pixel before
			for (int k = 0; k < 16; k++)
			{
				if (!(m >> k & 1u)) continue;
				const u32 s = e != NULL ? e->c[k] : one, d = c->c[k], w = twice >> k & 1u;
				if (s != s0 || d != d0 || w != w0) { s0 = s; d0 = d; w0 = w; r0 = scn_laid_at(scn_layer_color(s), d, (int) w); }
				c->c[k] = r0;
			}
			if ((c->unknown | (e != NULL ? e->unknown : 0)) & m) c->held = 0;
			c->unknown |= (u16) (e != NULL ? e->unknown & m : 0);
			if (c->unknown != 0) t->gaps = 1;
			t->st[i] = SCN_CELL | (c->unknown == 0 || c->held ? SCN_WRONG : 0);
		}
		if (hit1 > hit0) scn_wrong(t, hit0, hit1, y);
	}
	const int all_of[4] = { box[0] > 0 ? box[0] : 0, box[1] > 0 ? box[1] : 0, box[2] < t->w ? box[2] : t->w, box[3] < t->h ? box[3] : t->h };
	scn_box_add(t, all_of[0], all_of[1], all_of[2], all_of[3]);
	scn_box_join(scn_e->touch, all_of, 0);
}

// Whether scn_lay will know every pixel that the layer closed last changes. Then
// scn_flush sets them all, and the GPU need not lay the layer, nor copy what is below.
// Real-time builds only: a graded one keeps the GPU's picture below the CPU's.
static int scn_lay_known_now(const WebGPURenderContext* ctx)
{
	const ScnTarget* t = scn_top();
	const ScnTarget* l = scn_level + 1 < SCN_LEVELS ? &scn_target[scn_level + 1] : NULL;
	const HqmMask* mask;
	if (t == NULL || l == NULL || l->dead || t->mark || !scn_mask(ctx, &mask)) return 0;
	if (!t->gaps && !l->gaps) return 1;
	const int d = t->pad - l->pad;
	int lim[4];
	scn_limits(t, lim);
	const int x0 = scn_last[0] + d > lim[0] ? scn_last[0] + d : lim[0], x1 = scn_last[2] + d < lim[2] ? scn_last[2] + d : lim[2];
	const int y0 = scn_last[1] + d > lim[1] ? scn_last[1] + d : lim[1], y1 = scn_last[3] + d < lim[3] ? scn_last[3] + d : lim[3];
	for (int y = y0; y < y1; y++)
		for (int x = x0; x < x1; x++)
		{
			const size_t i = (size_t) y * t->w + x, j = (size_t) (y - d) * l->w + (x - d);
			const int lk = l->st[j] & SCN_KIND, tk = t->st[i] & SCN_KIND;
			if (lk == SCN_ONE && l->px[j] == 0) continue;
			if (lk == SCN_UNKNOWN || tk == SCN_UNKNOWN || (lk == SCN_CELL && l->cell[l->px[j]].unknown != 0)
			    || (tk == SCN_CELL && t->cell[t->px[i]].unknown != 0)) return 0;
		}
	return 1;
}

// Computes an event. The globals it reads are those of its input.
static struct { int known; const HqmMask* mask; } scn_now;
static void scn_compute(WebGPURenderContext* ctx, ScnEvent* e)
{
	const ScnIn* in = &e->in;
	scn_e = e;
	scn_level = in->level;
	scn_cached = (in->flags & SCN_CACHED) != 0;
	scn_in_cab = (in->flags & SCN_IN_CAB) != 0;
	e->rects = 0; e->held = e->hold_w = e->answer = 0;
	if (!scn_part) scn_box_none(e->touch);   // else it is known (scn_step)
	e->work = 1;
	ScnTarget* t = scn_top();
	switch (in->op)
	{
	case SCN_FRAME:
		scn_held.level = -1;
		scn_held.copies = 0;
		scn_ground = (u32) in->a[3];
		scn_start(&scn_target[0], in->a[0], in->a[1], 0, 1);
		break;
	case SCN_PUSH:
		scn_target[scn_level].dead = 1;
		scn_start(&scn_target[scn_level], in->a[0], in->a[1], in->a[2], 0);
		scn_target[scn_level].mark = in->mode == 11;
		scn_target[scn_level].cut = 0;
		// Also a group in such a child: what is painted there counts one by one.
		if (cnt_mode(in->mode) || (scn_level > 0 && in->mode != 0 && !scn_target[scn_level - 1].dead && scn_target[scn_level - 1].count))
			scn_count_start(&scn_target[scn_level]);
		break;
	case SCN_POP:
		e->answer = t != NULL;
		if (t != NULL) { memcpy(e->box, t->box, sizeof(e->box)); e->pad = t->pad; }
		break;
	case SCN_FLUSH: scn_flush_now(); break;
	case SCN_BREAK: scn_break_now(in->a[0]); break;
	case SCN_OPEN: scn_cache_open_now(); break;
	case SCN_MERGE: scn_merge_now(); break;
	case SCN_ASK:
		memcpy(scn_last, in->a, sizeof(scn_last));
		e->answer = scn_lay_known_now(ctx);
		break;
	case SCN_NOTE:
		e->answer = t != NULL;
		if (t == NULL) break;
		scn_flush_now();
		if (!(in->flags & SCN_IS_LAYER))
		{
			if (in->flags & SCN_FILTERED) scn_break_now(1);
			if (in->flags & SCN_NEAR)
			{
				const int near[4] = { in->a[0] + t->pad, in->a[1] + t->pad, in->a[2] + t->pad, in->a[3] + t->pad };
				scn_forget(near);
			}
			else scn_forget(in->cut);
			break;
		}
		// fall through
	case SCN_LAY:
		memcpy(scn_last, in->a, sizeof(scn_last));
		scn_how.mode = in->mode; scn_how.mul = in->mul; scn_how.add = in->add;
		if (in->a[2] > in->a[0] && in->a[3] > in->a[1]) e->work += (u32) (in->a[2] - in->a[0]) * (u32) (in->a[3] - in->a[1]);
		scn_lay_now(ctx);
		break;
	case SCN_BEFORE:
	{
		if (t == NULL) break;
		scn_now.known = (in->flags & SCN_SCANNED) && !scn_clipped(t) && scn_mask(ctx, &scn_now.mask);
		e->answer = scn_now.known;
		const u32* rec = scn_mem + e->rec;
		const ScnPaint* c = (const ScnPaint*) (scn_mem + e->paints);
		memcpy(hqs_frame, in->frame, sizeof(hqs_frame));
		int solid = scn_now.known;
		for (size_t i = 0; solid && i < e->rn; i += SCN_HEAD + rec[i + 1] + 2 * (size_t) rec[i + 4]) solid = (rec[i + 2] & 0xFFu) == 0;
		e->solid = solid;
		if (!solid) scn_flush_now();
		else if (t->foreign && !t->mark && !scn_cached && !scn_in_cab && !(in->flags & SCN_OWN_CACHE))
		{
			scn_probe = 1;
			for (size_t i = 0; scn_probe == 1 && i < e->rn; i += SCN_HEAD + rec[i + 1] + 2 * (size_t) rec[i + 4], c++)
				if (c->solid && (c->a == 255 || (t->stage && c->a != 0))) scn_paint_item(t, rec + i, *c, scn_now.mask);
			const int hold = scn_probe & 2;
			scn_probe = 0;
			if (hold && scn_part) scn_part_fail = 1;
			else if (hold) scn_hold_now();
		}
		break;
	}
	case SCN_AFTER:   // always the next one after its SCN_BEFORE
	{
		const ScnEvent* b = e - 1;
		if (t == NULL) break;
		if (b->in.op != SCN_BEFORE) { t->dead = 1; break; }   // not known what was drawn
		if (!b->answer) { scn_forget(in->a); break; }
		const u32* rec = scn_mem + b->rec;
		const ScnPaint* p = (const ScnPaint*) (scn_mem + b->paints);
		memcpy(hqs_frame, b->in.frame, sizeof(hqs_frame));
		scn_e = (ScnEvent*) b;   // its masks
		scn_mask(ctx, &scn_now.mask);
		scn_e = e;
		const int cached = !scn_cached && !scn_in_cab && (b->in.flags & SCN_OWN_CACHE);
		if (cached) { scn_break_now(0); scn_cache_open_now(); }
		if (cached || (scn_cached && !scn_in_cab)) { scn_cache.mark = t->mark; t = &scn_cache; }   // empty, if the target is another
		if (t->dead) { scn_target[scn_level].dead = 1; break; }
		int paints = 1;
		if (scn_part)
		{
			int l[4];
			scn_limits(t, l);
			paints = e->touch[0] < l[2] && e->touch[1] < l[3] && e->touch[2] > l[0] && e->touch[3] > l[1];
			if (e->touch[2] > e->touch[0]) scn_box_add(t, e->touch[0], e->touch[1], e->touch[2], e->touch[3]);
		}
		u32 style[2] = { 0, 0 };
		scn_marking = t->mark;
		for (size_t i = 0; paints && i < b->rn; i += SCN_HEAD + rec[i + 1] + 2 * (size_t) rec[i + 4], p++)
		{
			ScnPaint c = *p;
			if (t->mark && c.solid) c.p = (u32) c.a << 24 | 255u;
			if (i == 0 || rec[i + 2] != style[0] || rec[i + 3] != style[1]) scn_paint_id++;   // never the same again, so it is no input
			style[0] = rec[i + 2]; style[1] = rec[i + 3];
			if (!c.solid || c.a != 0 || t->mark) scn_paint_item(t, rec + i, c, scn_now.mask);
		}
		scn_marking = 0;
		if (cached) scn_merge_now();
		e->work += (u32) b->rn;
		break;
	}
	}
}

// The targets as they stood before the event `at` of the kept ones: only what was painted
// is stored. at = 0: nothing is.
static struct { ScnTarget t[SCN_LEVELS + 1]; size_t at; int level, copies; } scn_saved;

static int scn_copy_box(ScnTarget* d, const ScnTarget* s)
{
	const size_t w = (size_t) s->w;
	const int late = s->late || s->gaps;
	for (int y = s->box[1]; y < s->box[3]; y++)
	{
		const size_t i = (size_t) y * w + (size_t) s->box[0], n = (size_t) (s->box[2] - s->box[0]);
		memcpy(d->px + i, s->px + i, n * sizeof(u32));
		memcpy(d->st + i, s->st + i, n);
		if (!s->stage || !late) continue;
		memcpy(d->top + i, s->top + i, n * sizeof(u32));
		memcpy(d->base + i, s->base + i, n * sizeof(u32));
	}
	memcpy(d->wrong, s->wrong, (size_t) s->h * sizeof(*s->wrong));
	if (s->cell_n != 0)
	{
		ScnCell* q = (ScnCell*) hqs_grow(d->cell, &d->cell_cap, s->cell_n, sizeof(ScnCell));
		if (q == NULL) return 0;
		d->cell = q;
		memcpy(q, s->cell, s->cell_n * sizeof(ScnCell));
	}
	if (s->count)
	{
		const size_t n = w * (size_t) s->h;
		if (n > d->count_cap)
		{
			u32* p = (u32*) realloc(d->by, n * (sizeof(u32) + 3 * sizeof(u16)));
			if (p == NULL) return 0;
			d->by = p;
			d->count_cap = n;
		}
		d->once = (u16*) (d->by + n); d->twice = d->once + n; d->now = d->twice + n;
		for (int y = s->box[1]; y < s->box[3]; y++)
		{
			const size_t i = (size_t) y * w + (size_t) s->box[0], m = (size_t) (s->box[2] - s->box[0]);
			memcpy(d->by + i, s->by + i, m * sizeof(u32));
			memcpy(d->once + i, s->once + i, m * sizeof(u16));
			memcpy(d->twice + i, s->twice + i, m * sizeof(u16));
			memcpy(d->now + i, s->now + i, m * sizeof(u16));
		}
	}
	d->count = s->count; d->cut = s->cut;
	d->cell_n = s->cell_n;
	d->w = s->w; d->h = s->h; d->pad = s->pad;
	d->stage = s->stage; d->dead = s->dead; d->fill = s->fill;
	d->foreign = s->foreign; d->gaps = s->gaps; d->late = s->late; d->mark = s->mark;
	memcpy(d->box, s->box, sizeof(d->box));
	memcpy(d->fresh, s->fresh, sizeof(d->fresh));
	return 1;
}

static void scn_save(size_t at)
{
	scn_saved.at = 0;
	for (int i = 0; i <= SCN_LEVELS; i++)
	{
		const ScnTarget* s = i < SCN_LEVELS ? &scn_target[i] : &scn_cache;
		ScnTarget* d = &scn_saved.t[i];
		d->dead = 1;
		if (s->dead || s->px == NULL || (i < SCN_LEVELS && i > scn_level + 1)) continue;   // one more: the layer closed last
		const size_t n = (size_t) s->w * (size_t) s->h;
		if (n > d->cap || (s->stage && d->top == NULL))
		{
			u32* p = (u32*) realloc(d->px, n * sizeof(u32));
			if (p != NULL) d->px = p;
			u8* b = (u8*) realloc(d->st, n);
			if (b != NULL) d->st = b;
			u32* o = s->stage ? (u32*) realloc(d->top, 2 * n * sizeof(u32)) : NULL;
			if (o != NULL) d->top = o;
			if (p == NULL || b == NULL || (s->stage && o == NULL)) { d->cap = 0; return; }
			d->cap = n;
		}
		if (s->stage) d->base = d->top + n;
		if ((size_t) s->h > d->row_cap)
		{
			int (*r)[2] = realloc(d->wrong, (size_t) s->h * sizeof(*r));
			if (r == NULL) return;
			d->wrong = r;
			d->row_cap = (size_t) s->h;
		}
		if (!scn_copy_box(d, s)) return;
	}
	scn_saved.level = scn_held.level;
	scn_saved.copies = scn_held.copies;
	scn_saved.at = at;
}

static void scn_restore(void)
{
	for (int i = 0; i <= SCN_LEVELS; i++)
	{
		const ScnTarget* s = &scn_saved.t[i];
		ScnTarget* d = i < SCN_LEVELS ? &scn_target[i] : &scn_cache;
		if (s->dead) { d->dead = 1; continue; }
		scn_ground = s->stage ? s->fill : scn_ground;
		scn_start(d, s->w, s->h, s->pad, s->stage);
		if (d->dead) continue;
		if (s->late)
		{
			const size_t n = (size_t) s->w * (size_t) s->h;
			memset(d->top, 0, n * sizeof(u32));
			for (size_t k = 0; k < n; k++) d->base[k] = s->fill;
		}
		if (s->count) { scn_count_start(d); if (!d->count) { d->dead = 1; continue; } }
		if (!scn_copy_box(d, s)) d->dead = 1;
	}
	scn_held.level = scn_saved.level;
	scn_held.copies = scn_saved.copies;
}

// Goes over the kept events [i, at) again, for the targets; what came of them stays. Returns the work.
static size_t scn_replay(WebGPURenderContext* ctx, size_t i, size_t at)
{
	const int level = scn_level, cached = scn_cached, last_ok = scn_last_ok, frame[2] = { hqs_frame[0], hqs_frame[1] };
	int last[4];
	memcpy(last, scn_last, sizeof(last));
	const int mode = scn_how.mode; const float mul = scn_how.mul, add = scn_how.add;
	const size_t out = scn_out_n;
	size_t work = 0;
#if defined(RENDER_COUNTERS) && defined(OFFSCREEN_RENDER)
	g_rc[scn_part ? RC_PART : RC_WHOLE]++;
#endif
	for (; i < at; i++)
	{
		ScnEvent e = scn_ev[i];
		scn_compute(ctx, &scn_ev[i]);
		work += scn_ev[i].work;
		e.work = scn_ev[i].work;
		scn_ev[i] = e;
		scn_out_n = out;
	}
	scn_level = level; scn_cached = cached; scn_last_ok = last_ok;
	memcpy(scn_last, last, sizeof(last));
	memcpy(hqs_frame, frame, sizeof(frame));
	scn_how.mode = mode; scn_how.mul = mul; scn_how.add = add;
	return work;
}

// Forgets the event `at` and all after it.
static void scn_cut_events(size_t at)
{
	if (at < scn_ev_n)
	{
		scn_mem_n = scn_ev[at].mem;
		scn_out_n = scn_ev[at].out;
		scn_ev_n = at;
	}
	if (scn_mem_mask >= scn_mem_n) scn_mem_mask = 0;
	if (scn_saved.at > at) scn_saved.at = 0;
}

// Brings the targets to where they stood before event `at`.
#define SCN_SAVE_WORK 20000   // what is worth storing
static void scn_resume(WebGPURenderContext* ctx, size_t at)
{
	static const int all[4] = SCN_ALL;
	scn_part = 0;
	memcpy(scn_clip, all, sizeof(scn_clip));
	size_t i = 0;
	if (scn_saved.at != 0) { i = scn_saved.at; scn_restore(); }
	if (scn_replay(ctx, i, at) > SCN_SAVE_WORK) scn_save(at);
}

// --- Only a part (s34 w3-scene-merge). What a px of a target is depends on the events that touch it, and on
// no other px. So where one object of a still scene moves, only the box is computed again that it touches,
// before and after (scn_clip); outside of it all rects and answers of the last frame hold. That frame's
// events from the first new one on are set aside (scn_old) and followed one by one: an event that
// differs makes the box larger, and then the frame so far is gone over once more, for that box.
// What cannot be told from a part ends it (scn_step gives 0), and the whole is computed:
// another order of events, layers that open in another way, a copy to hold, a box that is too large.
static struct
{
	ScnEvent* ev; size_t n, cap, at;
	u32 (*out)[4]; size_t out_cap, out_base;
	int pair;                 // of the open BEFORE: 0 = as in the last frame, 1 = in place of another, 2 = a new one
	int begun, grown;         // times the box grew
	int need[4], last[4];     // what this frame needed, and the last one if that grew it often
	int wait, fails;          // frames until it is tried again; how often it failed one after another
} scn_old;
#define SCN_GROW_MAX 6

// Whether a part can do for the frame from the kept event `at` on; sets those aside.
static int scn_part_begin(size_t at)
{
	static int on = -1;
	if (on < 0) on = lowq_scan_opt("SWF_SCENE_PART", HIGH_SCENE == 2);
	if (!on || at == 0 || (scn_old.wait > 0 && on != 2)) return 0;   // 2 = wherever it can be, for tests
	for (size_t i = 0; i < scn_ev_n; i++) if (scn_ev[i].hold_w != 0) return 0;
	size_t work = 0;
	for (size_t i = at; i < scn_ev_n; i++) work += scn_ev[i].work;
	if (work < SCN_SAVE_WORK && on != 2) return 0;   // the state before `at` is worth more, or can be made as fast
	const size_t n = scn_ev_n - at, base = at < scn_ev_n ? scn_ev[at].out : scn_out_n, m = scn_out_n - base;
	ScnEvent* q = (ScnEvent*) hqs_grow(scn_old.ev, &scn_old.cap, n + 1, sizeof(ScnEvent));
	if (q == NULL) return 0;
	scn_old.ev = q;
	u32 (*o)[4] = hqs_grow(scn_old.out, &scn_old.out_cap, m + 1, sizeof(*o));
	if (o == NULL) return 0;
	scn_old.out = o;
	memcpy(q, scn_ev + at, n * sizeof(ScnEvent));
	if (m != 0) memcpy(o, scn_out + base, m * sizeof(*o));
	scn_old.n = n; scn_old.at = 0; scn_old.out_base = base;
	scn_old.pair = scn_old.begun = scn_old.grown = 0;
	scn_box_none(scn_old.need);
	memcpy(scn_clip, scn_old.last, sizeof(scn_clip));
	scn_part = on;
	return 1;
}

// The px that a drawn record will touch.
static void scn_touch(WebGPURenderContext* ctx, ScnTarget* t, ScnEvent* e)
{
	const HqmMask* mask;
	scn_box_none(e->touch);
	scn_e = e;
	if (!(e->in.flags & SCN_SCANNED) || scn_clipped(t) || !scn_mask(ctx, &mask)) return;
	const u32* rec = scn_mem + e->rec;
	const ScnPaint* c = (const ScnPaint*) (scn_mem + e->paints);
	memcpy(hqs_frame, e->in.frame, sizeof(hqs_frame));
	scn_measure = 1;
	for (size_t i = 0; i < e->rn; i += SCN_HEAD + rec[i + 1] + 2 * (size_t) rec[i + 4], c++)
		if (!c->solid || c->a != 0 || t->mark) scn_paint_item(t, rec + i, *c, mask);
	scn_measure = 0;
}

// The old rects of `o` outside the clip go to the new event.
static int scn_keep_out(ScnEvent* e, const ScnEvent* o, const int l[4])
{
	const u32 (*q)[4] = (const u32 (*)[4]) scn_old.out + (o->out - scn_old.out_base);
	u32 (*r)[4] = hqs_grow(scn_out, &scn_out_cap, scn_out_n + 4 * o->rects + 1, sizeof(*r));
	if (r == NULL) return 0;
	scn_out = r;
	size_t n = scn_out_n;
	for (size_t i = 0; i < o->rects; i++)
	{
		const int x0 = (int) (q[i][0] & 0xFFFFu), y0 = (int) (q[i][0] >> 16), x1 = x0 + (int) (q[i][1] & 0x7FFFu), y1 = y0 + (int) (q[i][1] >> 16);
		if (x0 >= l[2] || y0 >= l[3] || x1 <= l[0] || y1 <= l[1]) { memcpy(r[n++], q[i], sizeof(*r)); continue; }
		const int a = y0 > l[1] ? y0 : l[1], b = y1 < l[3] ? y1 : l[3];
		const int part[4][4] = { { x0, y0, x1, a }, { x0, b, x1, y1 }, { x0, a, l[0], b }, { l[2], a, x1, b } };
		for (int k = 0; k < 4; k++)
		{
			const int* p = part[k];
			if (p[2] <= p[0] || p[3] <= p[1]) continue;
			r[n][0] = (u32) p[0] | (u32) p[1] << 16;
			r[n][1] = (u32) (p[2] - p[0]) | (q[i][1] & 0x8000u) | (u32) (p[3] - p[1]) << 16;
			r[n][2] = q[i][2]; r[n][3] = q[i][3];
			n++;
		}
	}
	e->rects += n - scn_out_n;
	e->held |= o->held;
	scn_out_n = n;
	return 1;
}

static inline int scn_same_in(const ScnIn* a, const ScnIn* b) { return memcmp(a, b, sizeof(*a)) == 0; }
// An object that can come or go: it sets nothing, and, not being cached, ends no sum (scn_break), which would reach beyond its own px.
static int scn_is_plain(const ScnEvent* e) { return e->in.op == SCN_BEFORE && e->solid && e->rects == 0 && !(e->in.flags & SCN_OWN_CACHE) && e[1].in.op == SCN_AFTER; }

// Computes the event for the clip, and takes the rest from the last frame. 0 = that cannot be done.
static int scn_step(WebGPURenderContext* ctx, ScnEvent* e)
{
	const ScnIn* in = &e->in;
	const u32 op = in->op;
	ScnTarget* t = &scn_target[in->level];
	int need[4];
	scn_box_none(need);
	if (in->level < 0 || in->level >= SCN_LEVELS) return 0;
	if (!scn_old.begun) { scn_replay(ctx, 0, scn_ev_n); scn_old.begun = 1; }
	const ScnEvent* o = scn_old.at < scn_old.n ? &scn_old.ev[scn_old.at] : NULL;
	int same = o != NULL && scn_same_in(in, &o->in);
	if (op != SCN_AFTER)
	{
		const int was = scn_old.pair;
		scn_old.pair = 0;
		if (!same && scn_old.at + 2 < scn_old.n && scn_is_plain(o) && scn_same_in(in, &o[2].in))
		{
			scn_box_join(need, o[1].touch, -t->pad);   // an object is gone
			scn_old.at += 2; o += 2; same = 1;
		}
		else if (!same && was == 1 && scn_old.at >= 2 && scn_is_plain(&scn_old.ev[scn_old.at - 2]) && scn_same_in(in, &scn_old.ev[scn_old.at - 2].in))
		{
			scn_old.at -= 2; o = &scn_old.ev[scn_old.at]; same = 1;   // the one before was new
		}
		else if (!same && op == SCN_BEFORE && (o == NULL || o->in.op != SCN_BEFORE))
		{
			if (in->flags & SCN_OWN_CACHE) return 0;
			scn_old.pair = 2;
		}
		else if (!same && op == SCN_BEFORE) scn_old.pair = 1;
	}
	const int pair = scn_old.pair;
	if (pair == 2) o = NULL;
	else if (o == NULL || o->in.op != op || o->in.level != in->level || o->in.flags != in->flags) return 0;
	if (same && pair == 0) memcpy(e->touch, o->touch, sizeof(e->touch));
	else switch (op)
	{
	case SCN_BEFORE:
		if (t->dead || (o != NULL && (scn_old.at + 1 >= scn_old.n || o[1].in.op != SCN_AFTER))) return 0;
		scn_touch(ctx, t, e);
		scn_box_join(need, e->touch, -t->pad);
		if (o != NULL) scn_box_join(need, o[1].touch, -t->pad);
		break;
	case SCN_AFTER:
		if (t->dead) return 0;
		if (e[-1].answer) memcpy(e->touch, e[-1].touch, sizeof(e->touch));
		else for (int i = 0; i < 4; i++) { const int m = i < 2 ? 0 : i == 2 ? t->w : t->h; e->touch[i] = i < 2 ? (in->a[i] > m ? in->a[i] : m) : (in->a[i] < m ? in->a[i] : m); }
		scn_box_join(need, e->touch, -t->pad);
		if (o != NULL) scn_box_join(need, o->touch, -t->pad);
		break;
	case SCN_ASK:
		if (memcmp(in->mask, o->in.mask, sizeof(in->mask)) != 0) return 0;
		break;   // the layer is empty where only one of the two boxes is, but for px in the clip
	case SCN_NOTE: case SCN_LAY:
	{
		const int layer = op == SCN_LAY || (in->flags & SCN_IS_LAYER);
		if (t->dead || in->level + 1 >= SCN_LEVELS) return 0;
		if (layer)
		{
			ScnIn as = *in;
			memcpy(as.a, o->in.a, sizeof(as.a));
			scn_e = e;
			// As for ASK, if it is laid, and not only forgotten.
			if (scn_same_in(&as, &o->in) && !scn_target[in->level + 1].dead && !scn_clipped(t) && (in->flags & SCN_MASKS_KNOWN)) break;
			scn_box_join(need, in->a, -scn_target[in->level + 1].pad);
		}
		else if (in->flags & SCN_NEAR) scn_box_join(need, in->a, 0);
		else
		{
			const int b[4] = { in->cut[0] > 0 ? in->cut[0] : 0, in->cut[1] > 0 ? in->cut[1] : 0, in->cut[2] < t->w ? in->cut[2] : t->w, in->cut[3] < t->h ? in->cut[3] : t->h };
			scn_box_join(need, b, -t->pad);
		}
		scn_box_join(need, o->touch, -t->pad);
		break;
	}
	default: return 0;
	}
	if (op == SCN_NOTE || op == SCN_LAY) scn_box_none(e->touch);   // set again
	if (need[2] > need[0])
	{
		scn_box_join(scn_old.need, need, 0);
		if (need[0] < scn_clip[0] || need[1] < scn_clip[1] || need[2] > scn_clip[2] || need[3] > scn_clip[3])
		{
			scn_box_join(scn_clip, need, 0);
			if (++scn_old.grown > SCN_GROW_MAX && scn_part == 1) return 0;
			const int* c = scn_clip;
			const int w = scn_target[0].w, h = scn_target[0].h;
			const int64_t cw = (c[2] < w ? c[2] : w) - (c[0] > 0 ? c[0] : 0), ch = (c[3] < h ? c[3] : h) - (c[1] > 0 ? c[1] : 0);
			if (cw > 0 && ch > 0 && cw * ch * 3 > (int64_t) w * h && scn_part == 1) return 0;
			const int touch[4] = { e->touch[0], e->touch[1], e->touch[2], e->touch[3] };
			scn_replay(ctx, 0, scn_ev_n);
			memcpy(e->touch, touch, sizeof(touch));
		}
	}
	scn_part_fail = 0;
	scn_compute(ctx, e);
	if (scn_part_fail) return 0;
	if (op == SCN_BEFORE && pair != 0 && (o != NULL ? e->solid != o->solid : !e->solid)) return 0;
	if (op == SCN_ASK && e->answer && !o->answer) return 0;   // it may be the clip that was not known
	if (o != NULL)
	{
		if (o->rects != 0)
		{
			int l[4];
			for (int i = 0; i < 4; i++) l[i] = scn_clip[i] + t->pad;
			if (!scn_keep_out(e, o, l)) return 0;
		}
		scn_old.at++;
	}
	return 1;
}

// SWF_SCENE_KEEP=0 computes every frame anew, as graded builds do.
static int scn_keep_on(void)
{
	static int on = -1;
	if (on < 0) on = lowq_scan_opt("SWF_SCENE_KEEP", HIGH_SCENE == 2);
	return on;
}

static ScnIn scn_in(const WebGPURenderContext* ctx, u32 op)
{
	ScnIn in;
	memset(&in, 0, sizeof(in));
	in.op = op;
	in.level = scn_level;
	in.flags = (scn_cached ? SCN_CACHED : 0u) | (scn_cab_n != 0 ? SCN_IN_CAB : 0u) | (ctx->render_pass != NULL ? SCN_PASS : 0u);
	in.cut[2] = in.cut[3] = INT_MAX;
	return in;
}

static void scn_in_cut(ScnIn* in)
{
	if (scn_scissor_on) memcpy(in->cut, scn_scissor, sizeof(in->cut));
}

// The open masks; returns them if there are any that the scene knows.
static const HqmMask* scn_in_masks(const WebGPURenderContext* ctx, ScnIn* in)
{
	const u32 l = hqm_base + ctx->mask_ref;
	if (ctx->mask_ref != 0 && (l >= HQM_LEVELS || hqm_level[l].blind)) return NULL;
	in->flags |= SCN_MASKS_KNOWN;
	const HqmMask* m = ctx->mask_ref != 0 ? hqm_level[l].all : NULL;
	if (m != NULL) { in->mask[0] = m->key[0]; in->mask[1] = m->key[1] | 1u; }
	return m;
}

static void scn_in_layer(ScnIn* in)
{
	memcpy(in->a, scn_last, sizeof(in->a));
	in->mode = scn_how.mode; in->mul = scn_how.mul; in->add = scn_how.add;
	in->flags |= (scn_last_cab ? SCN_LAST_CAB : 0u) | (cnt_mode(scn_how.mode) && ground_cached() ? SCN_ON_CACHED : 0u);
}

static u32* scn_mem_add(size_t n)
{
	u32* p = (u32*) hqs_grow(scn_mem, &scn_mem_cap, scn_mem_n + n, sizeof(u32));
	if (p == NULL) return NULL;
	scn_mem = p;
	p += scn_mem_n;
	scn_mem_n += n;
	return p;
}

// The event happens: the last frame's result, or a new one; what the GPU has to do is done.
// NULL = out of memory: the scene is not known any more.
static const ScnEvent* scn_event(WebGPURenderContext* ctx, const ScnIn* in, const u32* rec, size_t rn, const ScnPaint* c, size_t items, const HqmMask* mask)
{
	ScnEvent* e = NULL;
	if (scn_same && scn_ev_at < scn_ev_n && memcmp(&scn_ev[scn_ev_at].in, in, sizeof(*in)) == 0) e = &scn_ev[scn_ev_at++];
	else
	{
		if (scn_same)
		{
			const int part = scn_part_begin(scn_ev_at);
			scn_cut_events(scn_ev_at);
			if (!part) scn_resume(ctx, scn_ev_at);
			scn_same = 0;
		}
		ScnEvent* q = (ScnEvent*) hqs_grow(scn_ev, &scn_ev_cap, scn_ev_n + 1, sizeof(ScnEvent));
		if (q == NULL) { if (scn_level >= 0 && scn_level < SCN_LEVELS) scn_target[scn_level].dead = 1; scn_ev_n = scn_ev_at = 0; return NULL; }
		scn_ev = q;
		e = &scn_ev[scn_ev_n];
		memset(e, 0, sizeof(*e));
		e->in = *in;
		if (scn_mem_n == 0) scn_mem_n = 1;
		e->mem = scn_mem_n; e->out = scn_out_n;
		if (rn != 0)
		{
			e->rec = scn_mem_n;
			u32* p = scn_mem_add(rn + items * (sizeof(ScnPaint) / sizeof(u32)));
			if (p == NULL) { e->in.flags &= ~(u32) SCN_SCANNED; rn = 0; }
			else
			{
				memcpy(p, rec, rn * sizeof(u32));
				memcpy(p + rn, c, items * sizeof(ScnPaint));
				e->rn = rn;
				e->paints = e->rec + rn;
			}
		}
		if (mask != NULL)
		{
			// Most often the last one again: { key, y0, y1, rows, spans }
			if (scn_mem_mask == 0 || memcmp(scn_mem + scn_mem_mask, in->mask, sizeof(in->mask)) != 0)
			{
				const size_t rows = (size_t) (mask->y1 - mask->y0) + 1, n = mask->row[rows - 1], at = scn_mem_n;
				u32* p = scn_mem_add(6 + rows + 2 * n);
				if (p == NULL) { e->in.flags &= ~(u32) SCN_MASKS_KNOWN; scn_mem_mask = 0; }
				else
				{
					memcpy(p, in->mask, sizeof(in->mask));
					p[4] = (u32) mask->y0; p[5] = (u32) mask->y1;
					memcpy(p + 6, mask->row, rows * sizeof(u32));
					memcpy(p + 6 + rows, mask->iv, n * sizeof(*mask->iv));
					scn_mem_mask = at;
				}
			}
			if (scn_mem_mask != 0) e->mask = scn_mem_mask + 4;
		}
		const int frame[2] = { hqs_frame[0], hqs_frame[1] };
		if (scn_part && !scn_step(ctx, e))
		{
			scn_out_n = e->out;
			scn_resume(ctx, scn_ev_n);
			scn_old.wait = 8 << (scn_old.fails < 4 ? scn_old.fails++ : 4);
		}
		if (!scn_part) scn_compute(ctx, e);
		memcpy(hqs_frame, frame, sizeof(frame));
		scn_ev_at = ++scn_ev_n;
	}
	scn_set(ctx, e);
	if (e->hold_w != 0) scn_hold(ctx, e);
	return e;
}

static void scn_flush(WebGPURenderContext* ctx)
{
	if (scn_ctx == NULL) return;
	const ScnIn in = scn_in(ctx, SCN_FLUSH);
	scn_event(ctx, &in, NULL, 0, NULL, 0, NULL);
}

static void scn_break(WebGPURenderContext* ctx, int first)
{
	if (scn_ctx == NULL) return;
	ScnIn in = scn_in(ctx, SCN_BREAK);
	in.a[0] = first;
	scn_event(ctx, &in, NULL, 0, NULL, 0, NULL);
}

static void scn_cache_open(void)
{
	if (scn_ctx == NULL) return;
	const ScnIn in = scn_in(scn_ctx, SCN_OPEN);
	scn_event(scn_ctx, &in, NULL, 0, NULL, 0, NULL);
}

static void scn_merge(void)
{
	if (scn_ctx == NULL) return;
	const ScnIn in = scn_in(scn_ctx, SCN_MERGE);
	scn_event(scn_ctx, &in, NULL, 0, NULL, 0, NULL);
}

static void scn_lay(WebGPURenderContext* ctx)
{
	if (scn_ctx == NULL) return;
	ScnIn in = scn_in(ctx, SCN_LAY);
	const HqmMask* m = scn_in_masks(ctx, &in);
	scn_in_cut(&in);
	scn_in_layer(&in);
	scn_event(ctx, &in, NULL, 0, NULL, 0, m);
}

static int scn_lay_known(const WebGPURenderContext* ctx)
{
	if (scn_ctx == NULL || HIGH_SCENE != 2 || !scn_last_ok) return 0;
	ScnIn in = scn_in(ctx, SCN_ASK);
	const HqmMask* m = scn_in_masks(ctx, &in);
	memcpy(in.a, scn_last, sizeof(in.a));
	const ScnEvent* e = scn_event(scn_ctx, &in, NULL, 0, NULL, 0, m);
	return e != NULL && e->answer;
}

// Around the draw of an object of n vertices at `offset`; `rec` is its record (rn = 0:
// none) and `id` its name (hqs_id). First what is wrong below it is set, if it does not only
// bring solid colours.
static void scn_before(WebGPURenderContext* ctx, const u32* rec, size_t rn, const uint64_t id[2], u32 transform_id, u32 cxform_id)
{
	static ScnPaint* c = NULL; static size_t cap = 0;
	if (scn_ctx == NULL || ctx->mask_capture_depth > 0) return;
	ScnIn in = scn_in(ctx, SCN_BEFORE);
	const HqmMask* m = NULL;
	size_t items = 0;
	if (rn != 0 && g_over_kind == 1)
	{
		uint64_t h[2] = { 11, 12 };
		m = scn_in_masks(ctx, &in);
		scn_in_cut(&in);
		in.flags |= SCN_SCANNED | (hairline_xform[(size_t) transform_id * 16 + 11] == 1.0f ? SCN_OWN_CACHE : 0u);
		in.id[0] = id[0]; in.id[1] = id[1];
		in.frame[0] = hqs_frame[0]; in.frame[1] = hqs_frame[1];
		for (size_t i = 0; i < rn; i += SCN_HEAD + rec[i + 1] + 2 * (size_t) rec[i + 4])
		{
			ScnPaint* q = (ScnPaint*) hqs_grow(c, &cap, items + 1, sizeof(*c));
			if (q == NULL) return;
			c = q;
			c[items] = scn_paint(ctx, rec[i + 2], rec[i + 3], cxform_id);
			hqs_hash(h, &c[items++], sizeof(*c));
		}
		in.paint = h[0];
		if (scn_hold_from(ctx) != NULL) in.flags |= SCN_COPYABLE;
	}
	else rn = 0;
	const ScnEvent* e = scn_event(ctx, &in, rec, rn, c, items, m);
	scn_now.known = e != NULL && e->answer;
	scn_own = 1;
}

static void scn_after(WebGPURenderContext* ctx, size_t offset, size_t n, u32 transform_id)
{
	scn_own = 0;
	if (scn_ctx == NULL || ctx->mask_capture_depth > 0) return;
	ScnIn in = scn_in(ctx, SCN_AFTER);
	if (!scn_now.known && !scn_bounds(ctx, offset, n, transform_id, in.a)) { in.a[0] = in.a[1] = 0; in.a[2] = in.a[3] = INT_MAX; }
	if (scn_ev_at != 0) scn_event(ctx, &in, NULL, 0, NULL, 0, NULL);
}

// Every other draw (rp_draw), and the end of a pass (rp_end).
static void scn_note_draw(WGPURenderPassEncoder p)
{
	WebGPURenderContext* ctx = scn_ctx;
	if (ctx == NULL || scn_busy) return;
	if (p != ctx->render_pass) { scn_last_ok = 0; return; }   // a filter's
	if (ctx->mask_capture_depth > 0) return;
	ScnIn in = scn_in(ctx, SCN_NOTE);
	const HqmMask* m = NULL;
	scn_in_cut(&in);
	if (scn_last_ok == 2) { in.flags |= SCN_IS_LAYER; m = scn_in_masks(ctx, &in); scn_in_layer(&in); }
	else if (scn_filtered)
	{
		in.flags |= SCN_FILTERED;
		if (!scn_scissor_on && g_ext_reach[0] >= 0.0)
		{
			// A filter in a layer: scn_last is still what was painted for it.
			const int gx = (int) ceil(g_ext_reach[0]) + 3, gy = (int) ceil(g_ext_reach[1]) + 3;
			in.flags |= SCN_NEAR;
			in.a[0] = scn_last[0] - scn_last_pad - gx; in.a[1] = scn_last[1] - scn_last_pad - gy;
			in.a[2] = scn_last[2] - scn_last_pad + gx; in.a[3] = scn_last[3] - scn_last_pad + gy;
		}
	}
	const ScnEvent* e = scn_event(ctx, &in, NULL, 0, NULL, 0, m);
	if (e == NULL || e->answer) scn_last_ok = 0;
}

static void scn_note_end(WGPURenderPassEncoder p)
{
	if (scn_ctx != NULL && !scn_busy && p == scn_ctx->render_pass) scn_flush(scn_ctx);
}

static void scn_push(const WebGPURenderContext* ctx)
{
	g_ext_reach[0] = -1.0;
	const int cab = scn_cab_next;
	scn_cab_next = 0;
	if (++scn_level >= SCN_LEVELS || scn_level < 0) return;
	scn_cab[scn_level] = (u8) cab;
	scn_cab_n += cab;
	scn_last_ok = 0;
	if (scn_ctx == NULL) { scn_target[scn_level].dead = 1; return; }
	const int P = ctx->filter_pad;
	ScnIn in = scn_in(ctx, SCN_PUSH);
	in.a[0] = (int) ctx->width + 2 * P; in.a[1] = (int) ctx->height + 2 * P; in.a[2] = P;
	in.mode = scn_layer_mode;
	scn_event(scn_ctx, &in, NULL, 0, NULL, 0, NULL);
}

static void scn_pop(void)
{
	scn_last_ok = scn_last_cab = 0;
	if (scn_ctx != NULL)
	{
		const ScnIn in = scn_in(scn_ctx, SCN_POP);
		const ScnEvent* e = scn_event(scn_ctx, &in, NULL, 0, NULL, 0, NULL);
		scn_last_ok = e != NULL && e->answer;
		if (scn_last_ok) { memcpy(scn_last, e->box, sizeof(scn_last)); scn_last_pad = e->pad; }
	}
	g_ext_reach[0] = scn_last_ok ? 0.0 : -1.0;
	g_ext_reach[1] = 0.0;
	if (scn_level > 0 && scn_level < SCN_LEVELS && scn_cab[scn_level]) { scn_cab_n--; scn_cab[scn_level] = 0; scn_last_cab = 1; }
	if (scn_level > 0) scn_level--;
}

static void scn_frame(WebGPURenderContext* ctx)
{
	scn_ctx = scn_on() ? ctx : NULL;   // NULL: the draws and passes are not followed
	scn_level = -1;
	scn_cached = scn_last_ok = scn_own = scn_busy = 0;
	if (scn_ctx == NULL) return;
	scn_level = 0;
	if (scn_ev_at < scn_ev_n)   // the last frame had fewer events than the one before
	{
		scn_mem_n = scn_ev[scn_ev_at].mem;
		scn_out_n = scn_ev[scn_ev_at].out;
		scn_ev_n = scn_ev_at;
		if (scn_mem_mask >= scn_mem_n) scn_mem_mask = 0;
		if (scn_saved.at > scn_ev_n) scn_saved.at = 0;
	}
	scn_ev_at = 0;
	if (scn_old.wait > 0) scn_old.wait--;
	if (scn_part) scn_old.fails = 0;
	if (scn_part && scn_old.grown > 2) memcpy(scn_old.last, scn_old.need, sizeof(scn_old.last)); else scn_box_none(scn_old.last);
	scn_part = 0;
	const int all[4] = SCN_ALL;
	memcpy(scn_clip, all, sizeof(scn_clip));
	scn_same = scn_keep_on() && scn_ev_n != 0;
	if (!scn_same) { scn_ev_n = scn_mem_n = scn_out_n = scn_mem_mask = 0; scn_saved.at = 0; }
	ScnIn in = scn_in(ctx, SCN_FRAME);
	in.a[0] = (int) ctx->width; in.a[1] = (int) ctx->height;
	in.a[3] = (int) ((u32) ctx->red | (u32) ctx->green << 8 | (u32) ctx->blue << 16 | 0xFF000000u);
	scn_event(ctx, &in, NULL, 0, NULL, 0, NULL);
}

static void scn_events_free(void)
{
	for (int i = 0; i <= SCN_LEVELS; i++)
	{
		ScnTarget* t = &scn_saved.t[i];
		free(t->px); free(t->top); free(t->st); free(t->wrong); free(t->cell); free(t->by);
	}
	memset(&scn_saved, 0, sizeof(scn_saved));
	free(scn_ev); free(scn_mem); free(scn_out); free(scn_old.ev); free(scn_old.out);
	memset(&scn_old, 0, sizeof(scn_old));
	scn_part = 0;
	scn_ev = NULL; scn_mem = NULL; scn_out = NULL;
	scn_ev_n = scn_ev_cap = scn_ev_at = scn_mem_n = scn_mem_cap = scn_mem_mask = scn_out_n = scn_out_cap = 0;
	scn_same = 0;
}

static void scn_free(void)
{
	for (int i = 0; i <= SCN_LEVELS; i++)
	{
		ScnTarget* t = i < SCN_LEVELS ? &scn_target[i] : &scn_cache;
		free(t->px); free(t->top); free(t->st); free(t->wrong); free(t->cell); free(t->by);
		memset(t, 0, sizeof(*t));
	}
	scn_level = -1;
	scn_ctx = NULL;
	scn_events_free();
	if (scn_held.bg) wgpuBindGroupRelease(scn_held.bg);
	if (scn_held.t) wgpuTextureRelease(scn_held.t);
	memset(&scn_held, 0, sizeof(scn_held));
	if (scn_pipeline) wgpuRenderPipelineRelease(scn_pipeline);
	scn_pipeline = NULL;
}

// `rp`: the description of the ordinary draw pipelines.
static void scn_create_pipeline(WebGPURenderContext* ctx, WGPURenderPipelineDescriptor rp, const WGPUDepthStencilState* normal)
{
	static const char* wgsl =
	"@group(0) @binding(5) var<storage, read> q: array<vec4u>;\n"
	"@group(1) @binding(0) var<uniform> stage: mat4x4f;\n"
	"@group(3) @binding(0) var ground: texture_2d<f32>;\n"
	"struct Out { @builtin(position) at: vec4f, @location(0) @interpolate(flat) c: vec3u };\n"
	"@vertex fn vs_set(@builtin(vertex_index) v: u32, @builtin(instance_index) i: u32) -> Out {\n"
	"  let r = q[i];\n"
	"  let corner = vec2u(u32(v == 1u || v == 3u || v == 4u), u32(v == 2u || v == 4u || v == 5u));\n"
	"  let p = vec2f(vec2u(r.x & 0xFFFFu, r.x >> 16u) + corner * vec2u(r.y & 0x7FFFu, r.y >> 16u)) / stage[2].xy;\n"
	"  return Out(vec4f(p.x * 2.0 - 1.0, 1.0 - p.y * 2.0, 0.0, 1.0), vec3u(r.zw, r.y & 0x8000u));\n"
	"}\n"
	"fn over(d: vec4u, c: u32) -> vec4u {\n"
	"  let p = vec4u(c, c >> 8u, c >> 16u, c >> 24u) & vec4u(0xFFu);\n"
	"  return select(p + ((d * (256u - p.w)) >> vec4u(8u)), d, p.w == 0u);\n"
	"}\n"
	"@fragment fn fs_set(in: Out) -> @location(0) vec4f {\n"
	"  if (in.c.y == 0u && in.c.z == 0u) { return unpack4x8unorm(in.c.x); }\n"
	"  let d = vec4u(round(textureLoad(ground, vec2i(in.at.xy), 0) * 255.0));\n"
	"  if (in.c.z != 0u) { return vec4f(over(over(d, in.c.x), in.c.y)) / 255.0; }\n"
	"  if (in.c.y >> 30u == 3u) {\n"
	"    let p = vec3u(in.c.x & 0xFFFu, (in.c.x >> 12u) & 0xFFFu, in.c.y & 0xFFFu);\n"
	"    let cut = (d.rgb * (256u - ((in.c.y >> 12u) & 0xFFu))) >> vec3u(8u);\n"
	"    return vec4f(vec3f((p + d.rgb * (in.c.x >> 24u) + cut * ((in.c.y >> 20u) & 31u)) >> vec3u(4u)) / 255.0, 1.0);\n"
	"  }\n"
	"  let sum = vec4u(in.c.x & 0xFFFu, (in.c.x >> 12u) & 0xFFFu, in.c.y & 0xFFFu, (in.c.y >> 12u) & 0xFFFu);\n"
	"  return vec4f((sum + d * (in.c.x >> 24u)) >> vec4u(4u)) / 255.0;\n"
	"}\n";
	WGPUShaderModule module = create_shader(ctx->device, wgsl, "scene_set");
	WGPUColorTargetState ct = {0};
	ct.format = ctx->surface_format;
	ct.writeMask = WGPUColorWriteMask_All;
	WGPUFragmentState fs = {0};
	fs.module = module;
	fs.entryPoint = WGPU_LABEL("fs_set");
	fs.targetCount = 1;
	fs.targets = &ct;
	rp.label = WGPU_LABEL("scene_set_pipeline");
	rp.vertex.module = module;
	rp.vertex.entryPoint = WGPU_LABEL("vs_set");
	rp.vertex.bufferCount = 0;
	rp.vertex.buffers = NULL;
	rp.fragment = &fs;
	rp.depthStencil = normal;
	scn_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rp);
	assert(scn_pipeline != NULL);
	wgpuShaderModuleRelease(module);
}
#endif

#if OVER_ON
// ---------------------------------------------------------------------------
// over_* — translucent paint at quality=LOW in Flash's integers (over_wgsl).
// The rule holds for every channel of a translucent Bitmap in the Flash Player 32
// capture of avm2/bitmapdata_applyfilter_colormatrix and of the gradients in
// regression/avm2_draw_translucent_gradient. The shader has to read what it paints
// on, so the pass is closed and the target copied before a translucent run of
// triangles; opaque ones are drawn as ever. SWF_EXACT_BLEND=0 turns it off.
// ---------------------------------------------------------------------------
static float (*over_cx)[2] = NULL;   // per colour-transform slot: alpha times, plus
static size_t over_cx_n = 0;

static void over_note_cxform(u32 slot, const float* cx)
{
	if (slot >= over_cx_n)
	{
		const size_t n = ((size_t) slot + 1) * 2;
		float (*p)[2] = (float (*)[2]) realloc(over_cx, n * sizeof(*p));
		if (p == NULL) return;
		for (size_t i = over_cx_n; i < n; i++) p[i][0] = NAN;   // not written
		over_cx = p;
		over_cx_n = n;
	}
	over_cx[slot][0] = cx[15];
	over_cx[slot][1] = cx[19];
}

static u8 over_dyn_ramp[MAX_DYNAMIC_GRADIENTS];   // 1 = not opaque

static u8 over_ramp_alpha(const u8* ramp)
{
	for (int i = 0; i < 256; i++) if (ramp[4 * i + 3] != 0xFF) return 1;
	return 0;
}

static int over_ramp_clear(const WebGPURenderContext* ctx, u32 id)
{
	static u8* known = NULL;   // static ramps: 0 = not looked at, 1 = opaque, 2 = not
	if (id >= ctx->static_gradient_count)
		return id - ctx->static_gradient_count >= MAX_DYNAMIC_GRADIENTS || over_dyn_ramp[id - ctx->static_gradient_count];
	if (known == NULL && (known = (u8*) calloc(ctx->static_gradient_count, 1)) == NULL) return 1;
	if (known[id] == 0) known[id] = (u8) (1 + over_ramp_alpha((const u8*) ctx->gradient_data + (size_t) id * 1024));
	return known[id] == 2;
}

// Whether a triangle of style (sx, sy) can let through what is below it.
static int over_see_through(const WebGPURenderContext* ctx, u32 sx, u32 sy, u32 cxform_id)
{
	const u32 id = sy & 0xFFFFu;
	float mul = 1.0f, add = 0.0f, a = 1.0f;
	if (cxform_id < over_cx_n && !isnan(over_cx[cxform_id][0])) { mul = over_cx[cxform_id][0]; add = over_cx[cxform_id][1]; }
	else if (ctx->cxform_data != NULL && ((size_t) cxform_id + 1) * 80 <= ctx->cxform_data_size)
	{
		const float* c = (const float*) ctx->cxform_data + (size_t) cxform_id * 20;
		mul = c[15]; add = c[19];
	}
	if (mul + add < 0.999f) return 1;
	if (((sx >> 20) & 0xFFu) != 0) return 1;    // LOWQ_LOST_FS
	if ((sx & 0xF0u) == 0x10u) return over_ramp_clear(ctx, id);
	if ((sx & 0xFFu) != 0) return 1;            // a bitmap: not looked at
	const float* c = NULL;
	if (id >= ctx->dynamic_color_base)
	{
		if (ctx->dyn_color_staging != NULL && id - ctx->dynamic_color_base < MAX_DYNAMIC_RECTS)
			c = ctx->dyn_color_staging + (size_t) (id - ctx->dynamic_color_base) * 4;
	}
	else if (ctx->color_data != NULL && ((size_t) id + 1) * 16 <= ctx->color_data_size)
		c = (const float*) ctx->color_data + (size_t) id * 4;
	if (c != NULL) a = c[3];
	return a * mul + add < 0.999f;
}

// The texture the open pass draws on, or NULL if it cannot be copied.
static WGPUTexture over_target(const WebGPURenderContext* ctx)
{
	if (turned_layer_open() || g_nested_filter_level >= 0) return NULL;
	if (g_pass_view == NULL) return ctx->offscreen_depth == 0 ? ctx->main_color_texture : NULL;
	return g_pass_view == ctx->filter_view_a ? ctx->filter_tex_a : NULL;
}

// 1 = what is drawn is text or the box of a field.
static int g_text_paint = 0;
static u32 g_draw_tris_style_or;
#endif
void render_webgpu_text_paint(WebGPURenderContext* ctx, int on)
{
	(void) ctx;
#if OVER_ON
	g_text_paint = on;
#else
	(void) on;
#endif
}
#if OVER_ON

// The px box of n vertices under k, grown as the vertex stage may; the whole target
// if there is none.
static void over_box(const WebGPURenderContext* ctx, const u32* v, size_t n, const double* k, int box[4])
{
	const int P = ctx->filter_pad, w = (int) ctx->width + 2 * P, h = (int) ctx->height + 2 * P;
	double b[4] = { 1.0e9, 1.0e9, -1.0e9, -1.0e9 };
	for (size_t i = 0; k != NULL && i < n; i++)
	{
		float p[2];
		memcpy(p, v + i * 4, sizeof(p));
		const double x = k[0] * p[0] + k[1] * p[1] + k[2] + P, y = k[3] * p[0] + k[4] * p[1] + k[5] + P;
		if (!(fabs(x) < 1.0e8 && fabs(y) < 1.0e8)) { k = NULL; break; }
		b[0] = fmin(b[0], x); b[1] = fmin(b[1], y);
		b[2] = fmax(b[2], x); b[3] = fmax(b[3], y);
	}
	const double m = FILTER_EXT_MARGIN;
	box[0] = k == NULL ? 0 : (int) fmin(fmax(floor(b[0] - m), 0.0), w);
	box[1] = k == NULL ? 0 : (int) fmin(fmax(floor(b[1] - m), 0.0), h);
	box[2] = k == NULL ? w : (int) fmin(fmax(ceil(b[2] + m), box[0]), w);
	box[3] = k == NULL ? h : (int) fmin(fmax(ceil(b[3] + m), box[1]), h);
}

// Closes the pass, copies the box of its target, opens it again.
static int over_copy(WebGPURenderContext* ctx, WGPUTexture from, const int box[4])
{
	const u32 w = (u32) (ctx->width + 2 * ctx->filter_pad), h = (u32) (ctx->height + 2 * ctx->filter_pad);
	if (g_over.tex == NULL || g_over.w < w || g_over.h < h)
	{
		if (g_over.bg) wgpuBindGroupRelease(g_over.bg);
		if (g_over.tex) wgpuTextureRelease(g_over.tex);
		if (g_over.w < w) g_over.w = w;
		if (g_over.h < h) g_over.h = h;
		WGPUTextureDescriptor td = {0};
		td.label = WGPU_LABEL("over_tex");
		td.dimension = WGPUTextureDimension_2D;
		td.size = (WGPUExtent3D){g_over.w, g_over.h, 1};
		td.format = ctx->surface_format;
		td.mipLevelCount = 1;
		td.sampleCount = 1;
		td.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
		g_over.tex = wgpuDeviceCreateTexture(ctx->device, &td);
		g_over.bg = NULL;
		if (g_over.tex == NULL) { g_over.w = g_over.h = 0; return 0; }
		WGPUBindGroupEntry e = {0};
		e.textureView = wgpuTextureCreateView(g_over.tex, NULL);
		WGPUBindGroupDescriptor bd = {0};
		bd.layout = g_over.bgl;
		bd.entryCount = 1;
		bd.entries = &e;
		g_over.bg = wgpuDeviceCreateBindGroup(ctx->device, &bd);
		wgpuTextureViewRelease(e.textureView);
	}
	g_over.copies++;
	const WGPUTextureView view = g_pass_view, msaa = g_pass_msaa, ds = g_pass_ds;
	render_webgpu_suspend_pass(ctx);
	WGPUTexelCopyTextureInfo src = {0}, dst = {0};
	src.texture = from;
	src.aspect = WGPUTextureAspect_All;
	src.origin = (WGPUOrigin3D){(u32) box[0], (u32) box[1], 0};
	dst.texture = g_over.tex;
	dst.aspect = WGPUTextureAspect_All;
	dst.origin = src.origin;
	const WGPUExtent3D extent = {(u32) (box[2] - box[0]), (u32) (box[3] - box[1]), 1};
	wgpuCommandEncoderCopyTextureToTexture(ctx->encoder, &src, &dst, &extent);
	if (view == NULL) render_webgpu_resume_pass(ctx);
	else begin_group_pass_on(ctx, view, msaa, ds);
	return 1;
}

typedef struct
{
	WebGPURenderContext* ctx;
	WGPUTexture target;
	const u32* v;             // the draw's n vertices, from `offset` in the buffer
	size_t offset, n;
	u32 id;
	const double* k;
	int kind, own;            // own: the pipeline bound is over_wgsl's (2 = without a copy)
	int have[4], dirty[4];    // px boxes: copied; painted since
} OverDraw;

static void over_bind(OverDraw* r, int own)
{
	WebGPURenderContext* ctx = r->ctx;
	r->own = own;
	if (own)
	{
		wgpuRenderPassEncoderSetPipeline(ctx->render_pass, g_over.pipeline[own == 2 ? 3 : r->kind - 1][ctx->mask_ref != 0]);
		wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 3, g_over.bg, 0, NULL);
	}
	else if (r->kind == 2) bind_premul_pipeline(ctx);
	else restore_draw_pipeline(ctx);
}

// Draws the vertices [a, b) of the draw, translucent (see) or opaque.
static void over_run(OverDraw* r, size_t a, size_t b, int see)
{
	WebGPURenderContext* ctx = r->ctx;
	int box[4], *have = r->have, *dirty = r->dirty;
	over_box(ctx, r->v + a * 4, b - a, r->k, box);
	if (box[2] <= box[0] || box[3] <= box[1]) return;   // off the target
	const int inside = box[0] >= have[0] && box[1] >= have[1] && box[2] <= have[2] && box[3] <= have[3];
	const int clean = box[0] >= dirty[2] || box[1] >= dirty[3] || box[2] <= dirty[0] || box[3] <= dirty[1];
	if (see && !(inside && clean) && g_over.copies >= OVER_COPIES_MAX) see = r->kind == 3 && g_over.bg != NULL ? 2 : 0;
	if (see == 1 && !(inside && clean))
	{
		// The first copy serves the whole rest of the draw.
		over_box(ctx, r->v + a * 4, r->n - a, r->k, have);
		see = over_copy(ctx, r->target, have);
		memset(dirty, 0, 4 * sizeof(int));
		over_bind(r, see);
	}
	else if (r->own != see) over_bind(r, see);
	// Before every draw (rp_draw): a repeated bind is not sent.
	wgpuRenderPassEncoderSetVertexBuffer(ctx->render_pass, 0, ctx->vertex_buffer,
	                                     (uint64_t) r->offset * 16, (uint64_t) r->n * 16);
	wgpuRenderPassEncoderDraw(ctx->render_pass, (u32) (b - a), 1, (u32) a, r->id);
	const int fresh = dirty[2] <= dirty[0];
	for (int c = 0; c < 4; c++)
		if (fresh || (c < 2 ? box[c] < dirty[c] : box[c] > dirty[c])) dirty[c] = box[c];
}

// render_webgpu_draw_shape's draw, paint by paint; 0 = nothing drawn, nothing changed.
static int over_draw(WebGPURenderContext* ctx, size_t offset, size_t n, u32 transform_id, u32 cxform_id)
{
	int kind = g_over_kind == 1 && g_pass_view != NULL ? 3 : g_over_kind;
	if (kind == 0 || !exact_blend_on() || ctx->mask_capture_depth > 0) return 0;
	// An ALPHA child layer has a pipeline of its own (draw_pipeline).
	if (ctx->child_layer_open > 0 && g_child_layer_mark[ctx->child_layer_open - 1]) return 0;
	const WGPUTexture target = over_target(ctx);
	if (target == NULL) return 0;
	const u32* v = offset >= ctx->dynamic_vertex_base
	               ? (ctx->dyn_vtx_staging != NULL ? ctx->dyn_vtx_staging + (offset - ctx->dynamic_vertex_base) * 4 : NULL)
	               : ctx->shape_data != NULL ? (const u32*) ctx->shape_data + offset * 4 : NULL;
	if (v == NULL) return 0;
	// Letters and field boxes are cut on the stage as well, "advanced" levels are not (fs_over).
	if (kind == 1 && (g_text_paint || g_draw_tris_style_or == 0x10000u))
	{
		kind = 3;
		for (size_t i = 0; i < n && kind == 3; i++) if ((v[i * 4 + 2] >> 20 & 0xFFu) != 0) kind = 1;
	}
	double kd[7];
	const double* k = stroke_device_affine(ctx, transform_id, kd, NULL)
	                  && hairline_xform[(size_t) transform_id * 16 + 15] == 1.0f ? kd : NULL;
	OverDraw r = { ctx, target, v, offset, n, transform_id | (cxform_id << 16), k, kind, 0, { 0 }, { 0 } };
	size_t from = 0;
	int see = 0, any = 0;
	for (size_t i = 0; i + 2 < n && !any; i += 3) any = over_see_through(ctx, v[i * 4 + 2], v[i * 4 + 3], cxform_id);
	if (!any) return 0;
	for (size_t i = 0; i < n;)
	{
		// One paint, [i, e): translucent if any of its triangles is.
		size_t e = i;
		int next = 0;
		do
		{
			next |= over_see_through(ctx, v[e * 4 + 2], v[e * 4 + 3], cxform_id);
			e += 3;
		}
		while (e + 2 < n && ((v[e * 4 + 2] ^ v[i * 4 + 2]) & 0xFFFFFu) == 0 && v[e * 4 + 3] == v[i * 4 + 3]);
		if (i == 0) see = next;
		else if (see || next)
		{
			over_run(&r, from, i, see);
			from = i;
			see = next;
		}
		i = e;
	}
	over_run(&r, from, n, see);
	if (r.own) over_bind(&r, 0);
	return 1;
}
#endif

// ---------------------------------------------------------------------------
// render_webgpu_draw_shape
// ---------------------------------------------------------------------------
void render_webgpu_draw_shape(WebGPURenderContext* ctx, size_t offset,
                              size_t num_verts, u32 transform_id, u32 cxform_id)
{
	if (!ctx->renderer_ok) return;
#if EXACT_BLEND
	cnt_next();
#endif
	if (ctx->mask_capture_depth > 0
	    && (mask_is_stroke(ctx, offset, num_verts) || HQM_TAKE(ctx, offset, num_verts, transform_id, cxform_id)))
	{
		g_lowq_next.path = NULL;
		return;
	}
#if MSAA_SAMPLES != 1
	const int defer = g_hqs.defer && g_hqs.open;
	g_hqs.defer = 0;
	if (g_lowq_next.path != NULL && hqs_on() && ctx->mask_capture_depth == 0
	    && hqs_glyphs(ctx, offset, num_verts, transform_id, cxform_id)) return;
	if (g_lowq_next.path != NULL && hqs_on() && ctx->mask_capture_depth == 0
	    && hqs_dynamic(ctx, offset, num_verts, transform_id, cxform_id))
	{
		if (!defer) hqs_flush(ctx);
		return;
	}
	g_lowq_next.path = NULL;
	hqs_flush(ctx);
#endif
	// Ruffle rasterises only a masker's fill geometry into the stencil.
	num_verts = mask_stencil_vert_count(ctx, offset, num_verts);
	// Timeline strokes thinner than one device pixel are re-expanded.
#if MSAA_SAMPLES == 1
	{
		// quality=LOW: fills are scan-converted (lowq_scan).
		const size_t range = offset;
		offset = hairline_restage(ctx, offset, num_verts, transform_id);
		lqs_stage_o[0] = 0.5 * (double) ctx->width * (1.0 + (double) hairline_stage[12]);
		lqs_stage_o[1] = 0.5 * (double) ctx->height * (1.0 - (double) hairline_stage[13]);
		lowq_scan_restage(ctx, range, &offset, &num_verts, transform_id);
		lowq_scan_dynamic(ctx, &offset, &num_verts, transform_id, cxform_id);
		if (num_verts == 0) return;
	}
#else
	{
		const size_t range = offset;
#if SCN
		scn_next.set = 0;
#endif
		if (hqs_on() && ctx->mask_capture_depth == 0)
		{
			hqs_restage(ctx, range, &num_verts, &offset, transform_id, cxform_id);
			if (num_verts == 0) return;
		}
		if (offset == range && hairline_run_n != 0) offset = hairline_restage(ctx, offset, num_verts, transform_id);
	}
#endif
	filter_ext_note_draw(ctx, offset, num_verts, transform_id);
#if HQM
	if (edge_scan_on() && !hqm_is_cut(ctx, offset, num_verts)) hqm_bind_draw(ctx);
#endif
	// Set vertex buffer with byte offset
	uint64_t byte_offset = offset * 4 * sizeof(u32);
	uint64_t byte_size = num_verts * 4 * sizeof(u32);
	wgpuRenderPassEncoderSetVertexBuffer(ctx->render_pass, 0, ctx->vertex_buffer,
	                                     byte_offset, byte_size);

	// Pack transform_id (low 16 bits) and cxform_id (high 16 bits) into
	// firstInstance. The vertex shader extracts both via @builtin(instance_index).
	// This avoids uniform buffer writes between draw calls, which don't take
	// effect until the next queue submit.
	u32 packed_id = transform_id | (cxform_id << 16);
#if OVER_ON
	if (over_draw(ctx, offset, num_verts, transform_id, cxform_id)) return;
#endif
#if SCN
	const u32* rec = scn_next.set ? scn_next.rec : NULL;
	const size_t rn = scn_next.set ? scn_next.n : 0;
	scn_next.set = 0;
	scn_before(ctx, rec, rn, scn_next.id, transform_id, cxform_id);
#endif
#if FILL_PREMUL
	const u32* fill_v = offset >= ctx->dynamic_vertex_base
	                    ? (ctx->dyn_vtx_staging != NULL ? ctx->dyn_vtx_staging + (offset - ctx->dynamic_vertex_base) * 4 : NULL)
	                    : ctx->shape_data != NULL ? (const u32*) ctx->shape_data + offset * 4 : NULL;
	const int premul = fill_premul_bind(ctx, fill_v, num_verts);
#endif
	wgpuRenderPassEncoderDraw(ctx->render_pass, (u32)num_verts, 1, 0, packed_id);
#if FILL_PREMUL
	if (premul) restore_draw_pipeline(ctx);
#endif
#if SCN
	scn_after(ctx, offset, num_verts, transform_id);
#endif
}

// ---------------------------------------------------------------------------
// render_webgpu_draw_morph — one morph-shape INSTANCE at its own ratio.
// A DefineMorphShape has ONE vertex region (morph_start_offset) shared by every
// instance. The old path lerped into that region at compose time with
// queue writes, so when two instances of the same morph sat at different
// ratios in one frame, every draw used the LAST writer's geometry (N's gold
// pickups: coins collected 1-3 frames apart all streaked at one coin's ratio,
// reading as streaks 2-3 frames late; s26 n-gold-streaks). Lerp per draw into
// the per-frame dynamic vertex region instead, and give the morph's solid
// fill colours their own dynamic colour slots so a colour/alpha morph is
// per-instance too. Falls back to the shared region when the dynamic pools
// are full (the old behaviour).
// ---------------------------------------------------------------------------
static inline void stage_dyn_verts(WebGPURenderContext* ctx, u32 vert_base,
	const void* verts, u32 vcount);
static inline void stage_dyn_color(WebGPURenderContext* ctx, u32 color_idx,
	const float color[4]);
void render_webgpu_draw_morph(WebGPURenderContext* ctx, size_t start_offset,
	size_t num_verts, const u32* start_verts, const float* end_xy, float t,
	u32 color_start, u32 color_count, const float* interp_colors,
	u32 transform_id, u32 cxform_id)
{
	if (!ctx->renderer_ok || num_verts == 0) return;
	num_verts = mask_stencil_vert_count(ctx, start_offset, num_verts);
	if ((color_count > 0 && ctx->dynamic_rect_count + color_count > MAX_DYNAMIC_RECTS)
		|| !dyn_vtx_room(ctx, num_verts))
	{
		render_webgpu_draw_shape(ctx, start_offset, num_verts, transform_id, cxform_id);
		return;
	}
	u32* verts = (u32*) malloc(num_verts * 4 * sizeof(u32));
	if (verts == NULL) return;
	u32 color_base = 0;
	if (color_count > 0) {
		color_base = ctx->dynamic_color_base + ctx->dynamic_rect_count;
		ctx->dynamic_rect_count += color_count;
		for (u32 c = 0; c < color_count; c++)
			stage_dyn_color(ctx, color_base + c, &interp_colors[c * 4]);
	}
	for (size_t v = 0; v < num_verts; v++) {
		union { float f; u32 u; } sx, sy, ix, iy;
		sx.u = start_verts[v * 4 + 0];
		sy.u = start_verts[v * 4 + 1];
		ix.f = sx.f + t * (end_xy[v * 2 + 0] - sx.f);
		iy.f = sy.f + t * (end_xy[v * 2 + 1] - sy.f);
		u32 style_x = start_verts[v * 4 + 2];
		u32 style_y = start_verts[v * 4 + 3];
		if (color_count > 0 && (style_x & 0xFFu) == 0x00u) {
			u32 ci = style_y & 0xFFFFu;
			if (ci >= color_start && ci < color_start + color_count)
				style_y = (style_y & 0xFFFF0000u) | ((color_base + (ci - color_start)) & 0xFFFFu);
		}
		verts[v * 4 + 0] = ix.u;
		verts[v * 4 + 1] = iy.u;
		verts[v * 4 + 2] = style_x;
		verts[v * 4 + 3] = style_y;
	}
	u32 vert_base = ctx->dynamic_vertex_base + ctx->dynamic_vertex_used;
	ctx->dynamic_vertex_used += (u32) num_verts;
	stage_dyn_verts(ctx, vert_base, verts, (u32) num_verts);
	free(verts);
	render_webgpu_draw_shape(ctx, vert_base, num_verts, transform_id, cxform_id);
}

// ---------------------------------------------------------------------------
// Dynamic vertex/color staging — accumulate into a CPU mirror of the dynamic
// region, flushed by render_webgpu_close_pass as one writeBuffer per buffer
// (instead of one tiny writeBuffer per shape). See dyn_vtx_staging in the header.
// ---------------------------------------------------------------------------
static inline void stage_dyn_verts(WebGPURenderContext* ctx, u32 vert_base,
	const void* verts, u32 vcount)
{
	if (ctx->dyn_vtx_staging == NULL) {   // staging unavailable — fall back to direct upload
		wgpuQueueWriteBuffer(ctx->queue, ctx->vertex_buffer,
			(uint64_t)vert_base * 4 * sizeof(u32), verts, (size_t)vcount * 4 * sizeof(u32));
		return;
	}
	up_write(ctx->queue, ctx->vertex_buffer, (uint64_t)vert_base * 4 * sizeof(u32),
		verts, (size_t)vcount * 4 * sizeof(u32));
}

// stage_dyn_verts for a soup of one style: written in place, 16 bytes per vertex.
static void stage_dyn_soup(WebGPURenderContext* ctx, u32 vert_base, const float* xy_pairs, u32 vcount, u32 sx, u32 sy)
{
	const u32 word[2] = { sx, sy };
	u64 style, p, diff = 0;
	memcpy(&style, word, 8);
	UpBuf* u = up_find(ctx->vertex_buffer);
	const size_t at = (size_t)(vert_base - ctx->dynamic_vertex_base) * 16;
	if (vcount == 0) return;
	if (ctx->dyn_vtx_staging == NULL || u == NULL)
	{
		for (u32 i = 0; i < vcount; i++)
		{
			u32 v[4] = { 0, 0, sx, sy };
			memcpy(v, xy_pairs + (size_t)i * 2, 8);
			stage_dyn_verts(ctx, vert_base + i, v, 1);
		}
		return;
	}
	u64* d = (u64*)(void*)(u->now + at);
	u32 i = 0;
#if defined(__SSE2__) || defined(__wasm_simd128__) || defined(__ARM_NEON)
	// Two vertices at a time: this loop is the largest part of a frame of drawings.
	typedef u64 V2 __attribute__((vector_size(16)));
	V2 diff2 = { 0, 0 };
	for (; i + 2 <= vcount; i += 2)
	{
		V2 xy, old0, old1;
		memcpy(&xy, xy_pairs + (size_t)i * 2, 16);
		memcpy(&old0, d + (size_t)i * 2, 16);
		memcpy(&old1, d + (size_t)i * 2 + 2, 16);
		const V2 v0 = { xy[0], style }, v1 = { xy[1], style };
		diff2 |= (old0 ^ v0) | (old1 ^ v1);
		memcpy(d + (size_t)i * 2, &v0, 16);
		memcpy(d + (size_t)i * 2 + 2, &v1, 16);
	}
	diff = diff2[0] | diff2[1];
#endif
	for (; i < vcount; i++)
	{
		memcpy(&p, xy_pairs + (size_t)i * 2, 8);
		diff |= (d[(size_t)i * 2] ^ p) | (d[(size_t)i * 2 + 1] ^ style);
		d[(size_t)i * 2] = p;
		d[(size_t)i * 2 + 1] = style;
	}
	if (diff != 0 || !up_diff) up_mark(u, at, (size_t)vcount * 16);
}

static inline void stage_dyn_color(WebGPURenderContext* ctx, u32 color_idx,
	const float color[4])
{
	if (ctx->dyn_color_staging == NULL) {
		wgpuQueueWriteBuffer(ctx->queue, ctx->color_buffer,
			(uint64_t)color_idx * 4 * sizeof(float), color, 4 * sizeof(float));
		return;
	}
	up_write(ctx->queue, ctx->color_buffer, (uint64_t)color_idx * 4 * sizeof(float), color, 4 * sizeof(float));
}

// ---------------------------------------------------------------------------
// render_webgpu_draw_rect — dynamic filled rectangle (for text field bg/border)
// ---------------------------------------------------------------------------
void render_webgpu_draw_rect(WebGPURenderContext* ctx,
	float x, float y, float w, float h,      // position/size in twips
	float r, float g, float b, float a,      // fill color (0-1)
	u32 transform_id, u32 cxform_id)
{
	render_webgpu_draw_rect_ex(ctx, x, y, w, h, r, g, b, a, transform_id, cxform_id, 0u);
}

void render_webgpu_draw_selection_box(WebGPURenderContext* ctx, float x, float y, float w, float h,
	float r, float g, float b, u32 transform_id, u32 cxform_id)
{
#if HIGH_SCAN && MSAA_SAMPLES != 1
	// A run like the letters', its corners rounded as their pens are.
	const float path[6][3] = { { 7, 0, 0 }, { 5, x, y }, { 2, x + w, y }, { 2, x + w, y + h }, { 2, x, y + h }, { 2, x, y } };
	if ((g_hqs.open || render_webgpu_high_scene(ctx)) && hqs_on() && ctx->mask_capture_depth == 0) render_webgpu_lowq_fill_path(ctx, path, 6, 1, 6);
#endif
	render_webgpu_draw_rect(ctx, x, y, w, h, r, g, b, 1.0f, transform_id, cxform_id);
	g_lowq_next.path = NULL;
}

// The border of a text field, p = the corners of its box (top left, top right, bottom right,
// bottom left) in twips. Flash strokes the box itself, 1 device px wide, round joins, clockwise
// from the bottom left, and the stroke snaps to whole px like any other (lqs_snap). The snapped
// legs part at the bottom right, where a round join inks 9 of 16 sub-pixels, more for a box
// between two px (regression/avm1_edittext_border_subpixel, _rotated_color, _scaled_glyphs,
// Flash Player 32: nothing is left of any of them).
void render_webgpu_draw_border(WebGPURenderContext* ctx, const float p[8], float r, float g, float b, float a,
                               u32 transform_id, u32 cxform_id)
{
#if MSAA_SAMPLES != 1
	static float paths[16][5][3];   // an open group (hqs_flush) reads the path later
	static u32 at = 0;
	float (*path)[3] = paths[at++ % 16];
	float soup[24][2];              // what is drawn where the scan does not take the stroke
	const float px = 20.0f / (ctx->stage_scale > 0.0f ? ctx->stage_scale : 1.0f);
	for (int i = 0; i < 5; i++)
	{
		const float* c = p + 2 * ((i + 3) & 3);
		path[i][0] = i == 0 ? 5.0f : 2.0f;
		path[i][1] = c[0]; path[i][2] = c[1];
	}
	for (int i = 0; i < 4; i++)
	{
		const float *f = path[i], *t = path[i + 1];
		const float dx = t[1] - f[1], dy = t[2] - f[2], len = sqrtf(dx * dx + dy * dy);
		const float ux = len > 0.0f ? 0.5f * px * dx / len : 0.0f, uy = len > 0.0f ? 0.5f * px * dy / len : 0.0f;
		const float x0 = f[1] + 0.5f * px - ux, y0 = f[2] + 0.5f * px - uy, x1 = t[1] + 0.5f * px + ux, y1 = t[2] + 0.5f * px + uy;
		const float q[6][2] = { { x0 + uy, y0 - ux }, { x1 + uy, y1 - ux }, { x1 - uy, y1 + ux },
		                        { x0 + uy, y0 - ux }, { x1 - uy, y1 + ux }, { x0 - uy, y0 + ux } };
		memcpy(soup[6 * i], q, sizeof(q));
	}
	render_webgpu_lowq_stroke_path(ctx, (const float (*)[3]) path, 5, 20.0, STROKE_FLAG_NO_HSCALE | STROKE_FLAG_NO_VSCALE, 0, 24);
	render_webgpu_draw_tris(ctx, soup[0], 24, r, g, b, a, transform_id, cxform_id);
	g_lowq_next.path = NULL;
#endif
}

void render_webgpu_draw_rect_ex(WebGPURenderContext* ctx,
	float x, float y, float w, float h,
	float r, float g, float b, float a,
	u32 transform_id, u32 cxform_id, u32 style_flags)
{
	if (!ctx->renderer_ok) return;
	if (ctx->dynamic_rect_count >= MAX_DYNAMIC_RECTS) return;
	if (!dyn_vtx_room(ctx, 6)) return;

	u32 idx = ctx->dynamic_rect_count++;
	u32 color_idx = ctx->dynamic_color_base + idx;
	u32 vert_base = ctx->dynamic_vertex_base + ctx->dynamic_vertex_used;
	ctx->dynamic_vertex_used += 6;

	// Stage color into the dynamic color slot (flushed once in close_pass)
	float color[4] = { r, g, b, a };
	stage_dyn_color(ctx, color_idx, color);

	// Generate 6 vertices (2 triangles) for the quad
	// Vertex format: { float x, float y, u32 style_x, u32 style_y }
	// style_x = 0x00 (solid color), style_y = color_idx
	union { float f; u32 u; } x0, y0, x1, y1;
	x0.f = x;       y0.f = y;
	x1.f = x + w;   y1.f = y + h;

#if MSAA_SAMPLES != 1
	style_flags = 0u;   // the LOWQ exemption bit only exists at quality=low
#endif
	u32 sx = 0x00 | style_flags;   // solid color fill (+ LOWQ exemption bit)
	u32 sy = color_idx;

	// LOWQ outward rect (0x8000): tell vs_main which corner each vertex is.
	u32 mx = (style_flags & 0x8000u) ? 0x2000u : 0u;
	u32 my = (style_flags & 0x8000u) ? 0x4000u : 0u;
	u32 verts[6][4] = {
		{ x0.u, y0.u, sx, sy },            // top-left
		{ x1.u, y0.u, sx | mx, sy },       // top-right
		{ x0.u, y1.u, sx | my, sy },       // bottom-left
		{ x1.u, y0.u, sx | mx, sy },       // top-right
		{ x1.u, y1.u, sx | mx | my, sy },  // bottom-right
		{ x0.u, y1.u, sx | my, sy },       // bottom-left
	};

	// Stage vertices into the dynamic area (flushed once in close_pass)
	stage_dyn_verts(ctx, vert_base, verts, 6);

#if HIGH_SCAN && MSAA_SAMPLES != 1
	// The scene scans it, so that its edges share their sub-pixels with what is
	// drawn over them (the border and background of a text field).
	const float path[5][3] = { { 5, x, y }, { 2, x + w, y }, { 2, x + w, y + h }, { 2, x, y + h }, { 2, x, y } };
	const int scan = g_lowq_next.path == NULL && render_webgpu_high_scene(ctx) && ctx->mask_capture_depth == 0;
	if (scan) render_webgpu_lowq_fill_path(ctx, path, 5, 1, 6);
#endif

	// Issue draw call
	render_webgpu_draw_shape(ctx, vert_base, 6, transform_id, cxform_id);
#if HIGH_SCAN && MSAA_SAMPLES != 1
	if (scan) g_lowq_next.path = NULL;
#endif
}

// ---------------------------------------------------------------------------
// render_webgpu_draw_cov_runs: s29 w2-text-coverage-land. ONE draw for a batch
// of pixel-aligned coverage runs (tag.c tf_cpu_cov_fill: Flash HIGH's
// 4-sub-scanline / exact-x coverage rule for skewed AVM1 text). Each run is a
// quad {x, y, w, h} in the transform slot's space; its colour is a per-VERTEX
// colour slot (style_y), so a whole field's runs at up to 16 coverage levels x
// N colours share one draw and n_pal colour slots, not one draw + slot per run
// (the w1 prototype's MAX_DYNAMIC_RECTS blocker). All-or-nothing: returns 0
// and draws nothing when the dynamic pools cannot hold the batch.
// render_webgpu_dyn_room reports what is left so the caller can fall back to
// its MSAA path BEFORE it commits a glyph to the batch.
// ---------------------------------------------------------------------------
void render_webgpu_dyn_room(WebGPURenderContext* ctx, u32* verts_left, u32* colors_left)
{
	u32 v = 0, c = 0;
	if (ctx != NULL && ctx->renderer_ok) {
		if (ctx->dynamic_vertex_used < dyn_vtx_limit)
			v = dyn_vtx_limit - ctx->dynamic_vertex_used;
		if (ctx->dynamic_rect_count < MAX_DYNAMIC_RECTS)
			c = MAX_DYNAMIC_RECTS - ctx->dynamic_rect_count;
	}
	if (verts_left) *verts_left = v;
	if (colors_left) *colors_left = c;
}

int render_webgpu_draw_cov_runs(WebGPURenderContext* ctx,
	const float* xywh, const u16* pal_idx, u32 n_runs,
	const float* pal_rgba, u32 n_pal,
	u32 transform_id, u32 cxform_id)
{
	if (!ctx->renderer_ok) return 0;
	if (n_runs == 0) return 1;
	if (n_pal == 0 || xywh == NULL || pal_idx == NULL || pal_rgba == NULL) return 0;
	const u32 nv = 6u * n_runs;
	if (n_runs > dyn_vtx_limit / 6u
	    || ctx->dynamic_rect_count + n_pal > MAX_DYNAMIC_RECTS
	    || !dyn_vtx_room(ctx, nv))
		return 0;
	u32* verts = (u32*)malloc((size_t)nv * 4 * sizeof(u32) + (size_t)n_pal * sizeof(u32));
	if (verts == NULL) return 0;
	// A colour that this frame's slots already hold is not stored again: each line of
	// "cff" text brings up to 255. The slot's content says whether the hint still holds.
	static u16 seen[4096];
	u32* color = verts + (size_t)nv * 4;
	for (u32 i = 0; i < n_pal; i++) {
		u32 h = 2166136261u;
		for (int k = 0; k < 4; k++) { u32 b; memcpy(&b, &pal_rgba[4 * i + k], 4); h = (h ^ b) * 16777619u; h ^= h >> 15; }
		u16* s = &seen[h & 4095u];
		if (ctx->dyn_color_staging == NULL || *s >= ctx->dynamic_rect_count
		    || memcmp(ctx->dyn_color_staging + (size_t)*s * 4, &pal_rgba[4 * i], 16) != 0) {
			*s = (u16)ctx->dynamic_rect_count++;
			stage_dyn_color(ctx, ctx->dynamic_color_base + *s, &pal_rgba[4 * i]);
		}
		color[i] = ctx->dynamic_color_base + *s;
	}
	for (u32 i = 0; i < n_runs; i++) {
		union { float f; u32 u; } x0, y0, x1, y1;
		x0.f = xywh[4 * i];                  y0.f = xywh[4 * i + 1];
		x1.f = xywh[4 * i] + xywh[4 * i + 2]; y1.f = xywh[4 * i + 1] + xywh[4 * i + 3];
		const u32 sy = color[pal_idx[i] < n_pal ? pal_idx[i] : 0u];
		u32* q = &verts[(size_t)i * 24];
		const u32 vv[6][2] = { { x0.u, y0.u }, { x1.u, y0.u }, { x0.u, y1.u },
		                       { x1.u, y0.u }, { x1.u, y1.u }, { x0.u, y1.u } };
		for (int k = 0; k < 6; k++) {
			q[4 * k + 0] = vv[k][0];
			q[4 * k + 1] = vv[k][1];
			q[4 * k + 2] = 0x00u;   // solid colour fill
			q[4 * k + 3] = sy;
		}
	}
	const u32 vert_base = ctx->dynamic_vertex_base + ctx->dynamic_vertex_used;
	ctx->dynamic_vertex_used += nv;
	stage_dyn_verts(ctx, vert_base, verts, nv);
	free(verts);
	render_webgpu_draw_shape(ctx, vert_base, nv, transform_id, cxform_id);
	return 1;
}

// ---------------------------------------------------------------------------
// Clip-mask stencil state helpers
// ---------------------------------------------------------------------------

// Bind the pipeline a normal (colour-writing) draw must use RIGHT NOW: the
// stencil-test pipeline at the active clip's reference while a clip mask is
// open, the plain render pipeline otherwise.
//
// EVERY site that clobbers the pipeline for its own draw has to come back
// through here instead of unconditionally re-binding render_pipeline — an
// unconditional re-bind drops the stencil test, so a bitmap, a blend-mode
// object or a filtered object drawn inside a mask silently lost its clip.
static void restore_draw_pipeline(WebGPURenderContext* ctx)
{
	if (!ctx->renderer_ok || ctx->render_pass == NULL) return;
	g_over_kind = 1;
	// Inside a mask CAPTURE the "normal" pipeline is the stencil-WRITE one:
	// everything drawn between begin_clip_mask and end_clip_mask is masker
	// geometry, not content. Coming back to stencil_test here (mask_ref is
	// already the level being written) left the rest of the masker's subtree
	// testing a level nothing had raised yet — it vanished, and the mask ended
	// up with only the geometry drawn before the first pipeline clobber.
	// s17 P3: a Bitmap masker clobbers on its very first draw, so its stencil
	// was empty and the maskee was never clipped at all.
	if (ctx->mask_capture_depth > 0)
	{
		wgpuRenderPassEncoderSetPipeline(ctx->render_pass,
			ctx->stencil_write_pipeline);
		wgpuRenderPassEncoderSetStencilReference(ctx->render_pass,
			ctx->mask_ref > 0 ? ctx->mask_ref - 1 : 0);
		return;
	}
	if (ctx->mask_ref != 0)
	{
		wgpuRenderPassEncoderSetPipeline(ctx->render_pass, draw_pipeline(ctx, 1));
		wgpuRenderPassEncoderSetStencilReference(ctx->render_pass, ctx->mask_ref);
	}
	else
	{
		wgpuRenderPassEncoderSetPipeline(ctx->render_pass, draw_pipeline(ctx, 0));
	}
}

// Bind the premultiplied-alpha blend a BITMAP draw needs right now, honouring
// whatever stencil state is live (s17 P3). Three cases, and only the third was
// implemented before:
//
//   * mask CAPTURE open — the bitmap IS masker geometry. Leave the
//     stencil-write pipeline bound so the quad raises the stencil with colour
//     writes off. Ruffle does the same thing: `render_bitmap` under
//     MaskState::DrawMaskStencil picks the bitmap pipeline's mask variant, so a
//     Bitmap masker's whole quad becomes the mask window (its ALPHA is not
//     consulted — that is what separates the stencil arm from the alpha arm of
//     display_object.rs::get_render_mask).
//   * a mask is open and we are drawing CONTENT — test the stencil at the
//     active level.
//   * no mask — the plain premul pipeline, byte-for-byte the old behaviour.
static void bind_premul_pipeline(WebGPURenderContext* ctx)
{
#if MSAA_SAMPLES != 1
	hqs_flush(ctx);
#endif
	if (!ctx->renderer_ok || ctx->render_pass == NULL) return;
	if (ctx->mask_capture_depth > 0)
	{
		wgpuRenderPassEncoderSetPipeline(ctx->render_pass,
			ctx->stencil_write_pipeline);
		wgpuRenderPassEncoderSetStencilReference(ctx->render_pass,
			ctx->mask_ref > 0 ? ctx->mask_ref - 1 : 0);
		return;
	}
	g_over_kind = 2;
	if (ctx->mask_ref != 0 && ctx->blend_premul_stencil_pipeline != NULL)
	{
		wgpuRenderPassEncoderSetPipeline(ctx->render_pass,
			ctx->blend_premul_stencil_pipeline);
		wgpuRenderPassEncoderSetStencilReference(ctx->render_pass, ctx->mask_ref);
		return;
	}
	wgpuRenderPassEncoderSetPipeline(ctx->render_pass, ctx->blend_premul_pipeline);
}

// Pop ONE clip-mask nesting level: draw the full-screen NDC quad through the
// Equal(level)/DecrementClamp pipeline, which touches exactly the texels the
// innermost mask raised and puts them back to level-1.
//
// The 8-bit stencil saturates at 255 by construction (IncrementClamp), so the
// old 255-reference allocator and its mid-pass full-screen rewrite are gone;
// masks 256-deep degrade to "the 255th mask wins" instead of aliasing. The
// busiest graded frame has 6 masks (from_shumway/invalidClipDepth's 257 clip
// ranges are one PER FRAME and are sibling ranges, so they never nest).
static void pop_mask_level(WebGPURenderContext* ctx)
{
	if (ctx->mask_ref == 0) return;
	if (ctx->render_pass != NULL)
	{
		wgpuRenderPassEncoderSetPipeline(ctx->render_pass, ctx->stencil_clear_pipeline);
		wgpuRenderPassEncoderSetStencilReference(ctx->render_pass, ctx->mask_ref);
#if SCN
		scn_own = 1;   // no colour
#endif
		wgpuRenderPassEncoderDraw(ctx->render_pass, 6, 1, 0, 0);
#if SCN
		scn_own = 0;
#endif
	}
	ctx->mask_ref--;
}

// ---------------------------------------------------------------------------
// render_webgpu_draw_tris — arbitrary solid-color triangles (for Drawing API)
// ---------------------------------------------------------------------------
// s30 w2-lowq-land: OR-ed into the soup's style.x by render_webgpu_draw_text_tris.
static u32 g_draw_tris_style_or = 0;
void render_webgpu_draw_tris(WebGPURenderContext* ctx,
	const float* xy_pairs, u32 vertex_count,   // pre-tessellated triangle verts in twips
	float r, float g, float b, float a,        // fill color (0-1)
	u32 transform_id, u32 cxform_id)
{
	if (!ctx->renderer_ok || vertex_count == 0 || xy_pairs == NULL) return;
	if (ctx->dynamic_rect_count >= MAX_DYNAMIC_RECTS) return;
	vertex_count = dyn_vtx_fit(ctx, vertex_count);
	if (vertex_count == 0) return;

	u32 idx = ctx->dynamic_rect_count++;
	u32 color_idx = ctx->dynamic_color_base + idx;

	// Stage color into the dynamic color slot (flushed once in close_pass)
	float color[4] = { r, g, b, a };
	stage_dyn_color(ctx, color_idx, color);

	u32 vert_base = ctx->dynamic_vertex_base + ctx->dynamic_vertex_used;
	ctx->dynamic_vertex_used += vertex_count;

	// Build vertex data: { float x, float y, u32 style_x, u32 style_y } per vertex
	// s30 w2-lowq-land: style bit 16 (set by render_webgpu_draw_text_tris)
	// marks a pre-tessellated glyph / text soup; the LOW vertex tie bias
	// (LOWQ_SNAP_X / LOWQ_SNAP_Y) and the HIGH vertex grid (LOWQ_VS_POSITION,
	// HIGH arm) skip it. Drawing-API soups take both.
	u32 sx = g_draw_tris_style_or;   // solid color fill
#if MSAA_SAMPLES == 1
	if (g_lowq_stroke_soup_next) sx |= lowq_stroke_tie_bit();
#endif
	g_lowq_stroke_soup_next = 0;
	u32 sy = color_idx;
	// Write vertices to the dynamic area
	stage_dyn_soup(ctx, vert_base, xy_pairs, vertex_count, sx, sy);

	// Issue draw call
#if MSAA_SAMPLES != 1
	g_hqs.defer = 1;
#endif
	render_webgpu_draw_shape(ctx, vert_base, vertex_count, transform_id, cxform_id);
}

// s30 w2-lowq-land: render_webgpu_draw_tris for glyph / text-furniture soups.
// It tags the soup with style bit 16, which exempts it from the LOW vertex tie
// bias and the HIGH vertex grid (embedded text is scanned instead, on both).
void render_webgpu_draw_text_tris(WebGPURenderContext* ctx,
	const float* xy_pairs, u32 vertex_count, float r, float g, float b, float a,
	u32 transform_id, u32 cxform_id)
{
	g_draw_tris_style_or = 0x10000u;
	render_webgpu_draw_tris(ctx, xy_pairs, vertex_count, r, g, b, a, transform_id, cxform_id);
	g_draw_tris_style_or = 0;
}

// ---------------------------------------------------------------------------
// CPU-side 4x4 matrix inverse (for dynamic gradient matrices)
// ---------------------------------------------------------------------------
static int invert_4x4_matrix(const float m[16], float inv[16])
{
	// For our 2D affine matrices, only the 2x2 + translation part matters.
	// Full 4x4 inverse for generality:
	float a = m[0], b = m[1], c = m[4], d = m[5];
	float tx = m[12], ty = m[13];
	float det = a * d - b * c;
	if (det == 0.0f) return 0;  // singular
	float inv_det = 1.0f / det;
	// Zero-initialize
	for (int i = 0; i < 16; i++) inv[i] = 0.0f;
	inv[0]  =  d * inv_det;
	inv[1]  = -b * inv_det;
	inv[4]  = -c * inv_det;
	inv[5]  =  a * inv_det;
	inv[10] = 1.0f;
	inv[15] = 1.0f;
	inv[12] = -(inv[0] * tx + inv[4] * ty);
	inv[13] = -(inv[1] * tx + inv[5] * ty);
	return 1;
}

// ---------------------------------------------------------------------------
// render_webgpu_draw_gradient_tris — gradient-filled triangles (Drawing API)
// ---------------------------------------------------------------------------
void render_webgpu_draw_gradient_tris(WebGPURenderContext* ctx,
	const float* xy_pairs, u32 vertex_count,
	u8 gradient_type, u8 spread_mode, u8 interpolation, float focal_ratio,
	const u8* gradient_ramp, const float* gradient_matrix,
	u32 transform_id, u32 cxform_id)
{
	g_lowq_stroke_soup_next = 0;   // s30 w2-lowq-land
	if (!ctx->renderer_ok || vertex_count == 0 || xy_pairs == NULL) return;
	if (ctx->dynamic_gradient_used >= ctx->dynamic_gradient_capacity) return;
	vertex_count = dyn_vtx_fit(ctx, vertex_count);
	if (vertex_count == 0) return;

	// Allocate a gradient row (after all static gradients)
	u32 grad_id = ctx->static_gradient_count + ctx->dynamic_gradient_used;
	ctx->dynamic_gradient_used++;

#if OVER_ON
	over_dyn_ramp[grad_id - ctx->static_gradient_count] = over_ramp_alpha(gradient_ramp);
#endif
#if MSAA_SAMPLES != 1
	hqs_grad_clear[grad_id - ctx->static_gradient_count] = (u8) hqs_ramp_clear(gradient_ramp);
#endif
	// Upload gradient ramp to this texture row
	{
		WGPUTexelCopyTextureInfo dest = {0};
		dest.texture = ctx->gradient_tex;
		dest.origin = (WGPUOrigin3D){0, grad_id, 0};
		WGPUTexelCopyBufferLayout layout = {0};
		layout.bytesPerRow = 256 * 4;
		layout.rowsPerImage = 1;
		WGPUExtent3D extent = {256, 1, 1};
		wgpuQueueWriteTexture(ctx->queue, &dest, gradient_ramp,
		                      256 * 4, &layout, &extent);
	}

	// Compute inverse of the gradient matrix on CPU, then compose normalization
	// so that the vertex shader outputs [0,1] UVs instead of [-16384, 16384].
	// This matches Ruffle's precision characteristics (operations near 1.0 instead of 16384).
	{
		float inv_mat[16];
		if (!invert_4x4_matrix(gradient_matrix, inv_mat)) {
			// Singular matrix — use identity as fallback
			for (int i = 0; i < 16; i++) inv_mat[i] = (i % 5 == 0) ? 1.0f : 0.0f;
		}
		// Compose normalization: uv = (grad_coord + 16384) / 32768
		// In matrix form: scale by 1/32768, translate by +0.5
		float s = 1.0f / 32768.0f;
		float norm_inv[16];
		for (int i = 0; i < 16; i++) norm_inv[i] = 0.0f;
		norm_inv[0]  = inv_mat[0]  * s;
		norm_inv[1]  = inv_mat[1]  * s;
		norm_inv[4]  = inv_mat[4]  * s;
		norm_inv[5]  = inv_mat[5]  * s;
		norm_inv[10] = 1.0f;
		norm_inv[12] = inv_mat[12] * s + 0.5f;
		norm_inv[13] = inv_mat[13] * s + 0.5f;
		// [-16384, 16384] -> twips; an entry is 128 of these.
		grad_forward(norm_inv, gradient_matrix[0] * 128.0f, gradient_matrix[1] * 128.0f, gradient_matrix[4] * 128.0f,
		             gradient_matrix[5] * 128.0f, gradient_matrix[12], gradient_matrix[13]);
		uint64_t mat_offset = (uint64_t)grad_id * 16 * sizeof(float);
		wgpuQueueWriteBuffer(ctx->queue, ctx->inv_mat_buffer, mat_offset,
			norm_inv, 16 * sizeof(float));
	}

	// Allocate dynamic vertices (shared counter with draw_rect/draw_tris)
	u32 vert_base = ctx->dynamic_vertex_base + ctx->dynamic_vertex_used;
	ctx->dynamic_vertex_used += vertex_count;

	// Style encoding: gradient_type | (spread_mode << 8) | (interpolation << 10)
	u32 sx = (u32)gradient_type | ((u32)spread_mode << 8) | ((u32)interpolation << 10);

	// Style Y: gradient_id in lower 16, focal_encoded in upper 16
	// Focal ratios are 1/256 steps, exact in 1/16384 units; the shader limits them
	// to +-250/256, where Flash stops.
	float focal_enc_src = focal_ratio;
	if (focal_enc_src > 1.99f) focal_enc_src = 1.99f;
	if (focal_enc_src < -1.99f) focal_enc_src = -1.99f;
	u16 focal_encoded = (u16)(focal_enc_src * 16384.0f + 32768.0f);
	u32 sy = (u32)grad_id | ((u32)focal_encoded << 16);

	stage_dyn_soup(ctx, vert_base, xy_pairs, vertex_count, sx, sy);

#if MSAA_SAMPLES != 1
	g_hqs.defer = 1;
#endif
	render_webgpu_draw_shape(ctx, vert_base, vertex_count, transform_id, cxform_id);
}

// ---------------------------------------------------------------------------
// render_webgpu_draw_bitmap_quad_scaled — render an attached BitmapData as a
// textured quad with separate source (texture) and destination (quad) sizes.
//
// src_w/src_h: pixel dims of argb_pixels — drives texture upload + UV range.
// dst_w/dst_h: on-stage pixel dims — drives quad twips. The shader sample-
// stretches via UV mapping when src != dst (Flash's Video render rule).
// When src == dst, equivalent to the original unscaled function.
// ---------------------------------------------------------------------------
static int g_quad_turned = 0;   // render_webgpu_draw_bitmap_quad_turned
// render_webgpu_draw_texture_quad: the pixels come from this texture instead.
static struct { WGPUTexture tex; u32 x, y; } g_quad_src;

// Fill a pool layer from g_quad_src, with the edge row and column repeated like
// the CPU upload in draw_bitmap_quad. Submitted at once, as wgpuQueueWriteTexture
// is, so it lands before the frame's own commands.
static void quad_copy_texture(WebGPURenderContext* ctx, const BitmapPool* pool, u32 layer,
                              u32 w, u32 h)
{
	WGPUCommandEncoder enc = wgpuDeviceCreateCommandEncoder(ctx->device, NULL);
	for (int i = 0; i < 4; i++)
	{
		const int right = i & 1, below = i >> 1;
		if ((right && w >= pool->w) || (below && h >= pool->h)) continue;
		WGPUTexelCopyTextureInfo src = {0}, dst = {0};
		src.texture = g_quad_src.tex;
		src.origin = (WGPUOrigin3D){g_quad_src.x + (right ? w - 1 : 0), g_quad_src.y + (below ? h - 1 : 0), 0};
		dst.texture = pool->tex;
		dst.origin = (WGPUOrigin3D){right ? w : 0, below ? h : 0, layer};
		WGPUExtent3D ext = {right ? 1 : w, below ? 1 : h, 1};
		wgpuCommandEncoderCopyTextureToTexture(enc, &src, &dst, &ext);
	}
	WGPUCommandBuffer cb = wgpuCommandEncoderFinish(enc, NULL);
	wgpuQueueSubmit(ctx->queue, 1, &cb);
	wgpuCommandBufferRelease(cb);
	wgpuCommandEncoderRelease(enc);
}

static void draw_bitmap_quad(WebGPURenderContext* ctx,
	const uint32_t* argb_pixels, u32 src_w, u32 src_h,
	u32 dst_w, u32 dst_h,
	float x_twips, float y_twips, u32 mips, u32 mip_word, int smooth,
	const float* rect,   // the area to paint (x0, y0, x1, y1), NULL = the bitmap's own
	u64 version,         // of the pixels, 0 = unknown (bitmap_keep_key)
	u32 transform_id, u32 cxform_id)
{
	if (!ctx->renderer_ok || argb_pixels == NULL) return;
	if (src_w == 0 || src_h == 0 || dst_w == 0 || dst_h == 0) return;
	if (!render_webgpu_fit_dynamic_bitmap(ctx, src_w, src_h)) return;
	if (!dyn_vtx_room(ctx, 6)) return;

	// Allocate a dynamic slot + a pool layer that fits the source.
	u32 bmp_slot, bmp_pool, bmp_layer;
	const int got = dynamic_bitmap_acquire(ctx, src_w, src_h, mips,
		// Pixels that come from a texture (g_quad_src) can't be hashed: never kept.
		g_quad_src.tex != NULL ? 0 : bitmap_keep_key(argb_pixels, src_w, src_h, mips, 0, version), argb_pixels,
		&bmp_slot, &bmp_pool, &bmp_layer);
	if (!got) return;
	BitmapPool* pool = &ctx->bitmap_pools[bmp_pool];
	write_bitmap_slot(ctx, bmp_slot, src_w, src_h, bmp_pool, bmp_layer, mip_word);

	// Upload ARGB pixels as RGBA to the pool layer.
	//
	// This quad's inverse matrix maps the on-stage quad EXACTLY onto bitmap
	// coords [0, src] (see sx/sy below), and the sampler is Nearest +
	// ClampToEdge, so the shader only ever addresses texels [0, src] of the
	// layer. So upload just the (src+1)x(src+1) sub-region at the layer origin
	// — the +1 edge-clamp row/col covers the boundary texel — and leave the
	// rest of the layer untouched (never sampled, even though a previous frame
	// may have written it).
	if (got == 1 && g_quad_src.tex != NULL) quad_copy_texture(ctx, pool, bmp_layer, src_w, src_h);
	else if (got == 1)
	{
		u32 bw = pool->w;
		u32 bh = pool->h;
		u32 up_w = (src_w + 1 <= bw) ? src_w + 1 : bw;
		u32 up_h = (src_h + 1 <= bh) ? src_h + 1 : bh;
		size_t up_bytes = (size_t)up_w * up_h * 4;
		u8* temp = (u8*)calloc(1, up_bytes);

		// Convert premultiplied ARGB to premultiplied RGBA with edge clamping.
		// Keep premultiplied — renderer uses premultiplied alpha blend mode.
		u32* dst = (u32*)temp;
		for (u32 y = 0; y < up_h; y++) {
			u32 sy = (y < src_h) ? y : src_h - 1;
			for (u32 x = 0; x < up_w; x++) {
				u32 sx_px = (x < src_w) ? x : src_w - 1;
				u32 argb = argb_pixels[sy * src_w + sx_px];
				// ARGB u32: A=bits31-24, R=bits23-16, G=bits15-8, B=bits7-0
				u32 a = (argb >> 24) & 0xFF;
				u32 r = (argb >> 16) & 0xFF;
				u32 g = (argb >> 8) & 0xFF;
				u32 b = argb & 0xFF;
				// RGBA bytes on little-endian: R=byte0, G=byte1, B=byte2, A=byte3
				dst[y * up_w + x] = r | (g << 8) | (b << 16) | (a << 24);
			}
		}

		WGPUTexelCopyTextureInfo dest = {0};
		dest.texture = pool->tex;
		dest.origin = (WGPUOrigin3D){0, 0, bmp_layer};
		WGPUTexelCopyBufferLayout layout = {0};
		layout.bytesPerRow = up_w * 4;
		layout.rowsPerImage = up_h;
		WGPUExtent3D extent = {up_w, up_h, 1};
		wgpuQueueWriteTexture(ctx->queue, &dest, temp, up_bytes, &layout, &extent);

		bitmap_write_mips(ctx, pool, bmp_layer, dst, up_w, src_w, src_h, mips);

		free(temp);
	}

	// Compute and upload inverse matrix for UV mapping (twips → pixel coordinates).
	// Maps vertex position (x_twips, y_twips) → (0, 0) in bitmap space and
	// (x_twips + dst_w*20, y_twips + dst_h*20) → (src_w, src_h) in bitmap space.
	// Sample-stretch happens for free when src != dst.
	// Column-major 4x4: [sx, 0, 0, 0,  0, sy, 0, 0,  0, 0, 1, 0,  tx, ty, 0, 1]
	u32 inv_mat_id = ctx->static_mat_count + MAX_DYNAMIC_GRADIENTS + (bmp_slot - ctx->dynamic_bitmap_base);
	{
		float sx = (float)src_w / ((float)dst_w * 20.0f);
		float sy = (float)src_h / ((float)dst_h * 20.0f);
		float tx = -x_twips * sx;
		float ty = -y_twips * sy;
		if (g_quad_turned)   // corner to corner = first to last texel centre
		{
			const float kx = (float) (src_w - 1) / (float) src_w;
			const float ky = (float) (src_h - 1) / (float) src_h;
			sx *= kx; tx = tx * kx + 0.5f;
			sy *= ky; ty = ty * ky + 0.5f;
		}
		float inv_mat[16] = {
			sx,   0.0f, 0.0f, 0.0f,
			0.0f, sy,   0.0f, 0.0f,
			0.0f, 0.0f, 1.0f, 0.0f,
			tx,   ty,   0.0f, 1.0f
		};
		uint64_t mat_offset = (uint64_t)inv_mat_id * 16 * sizeof(float);
		wgpuQueueWriteBuffer(ctx->queue, ctx->inv_mat_buffer, mat_offset,
			inv_mat, 16 * sizeof(float));
	}

	// Generate 6 vertices (2 triangles) for the quad
	// Vertex format: { float x, float y, u32 style_type, u32 style_id }
	// style_type = 0x43 (clipped bitmap fill, no repeat), 0x41 when smoothed
	// style_id = bitmap slot (lower 16) | inv_mat_id (upper 16)
	//
	// Video and AVM1 loaded images carry no smoothing information and ask for the
	// Nearest sampler.
	float w_twips = (float)dst_w * 20.0f;
	float h_twips = (float)dst_h * 20.0f;

	union { float f; u32 u; } x0, y0, x1, y1;
	x0.f = x_twips;            y0.f = y_twips;
	x1.f = x_twips + w_twips;  y1.f = y_twips + h_twips;
	if (rect != NULL) { x0.f = rect[0]; y0.f = rect[1]; x1.f = rect[2]; y1.f = rect[3]; }

	u32 sx = render_webgpu_bitmap_fill_style_word(0, smooth)
	       | ((mip_word & 0x200u) ? 0u : 0x1000u);
	u32 sy = (bmp_slot & 0xFFFF) | ((inv_mat_id & 0xFFFF) << 16);

	u32 vert_base = ctx->dynamic_vertex_base + ctx->dynamic_vertex_used;
	ctx->dynamic_vertex_used += 6;

	u32 verts[6][4] = {
		{ x0.u, y0.u, sx, sy },  // top-left
		{ x1.u, y0.u, sx, sy },  // top-right
		{ x0.u, y1.u, sx, sy },  // bottom-left
		{ x1.u, y0.u, sx, sy },  // top-right
		{ x1.u, y1.u, sx, sy },  // bottom-right
		{ x0.u, y1.u, sx, sy },  // bottom-left
	};

	stage_dyn_verts(ctx, vert_base, verts, 6);

	// A turned bitmap at LOW: Flash fills its outline like any shape's
	// (regression/avm2_turned_bitmap_low), so the scan replaces the triangles.
	const float outline[5][3] = {
		{ 5.0f, x0.f, y0.f }, { 2.0f, x1.f, y0.f }, { 2.0f, x1.f, y1.f }, { 2.0f, x0.f, y1.f }, { 2.0f, x0.f, y0.f }
	};
	if (mip_word & 0x200u) render_webgpu_lowq_fill_path(ctx, outline, 5, 0, 6);

	// Switch to premultiplied alpha blending for bitmap rendering — through
	// bind_premul_pipeline so an open clip mask survives the switch.
	bind_premul_pipeline(ctx);
	render_webgpu_draw_shape(ctx, vert_base, 6, transform_id, cxform_id);
	// Restore normal blend pipeline — and the ACTIVE CLIP with it.
	restore_draw_pipeline(ctx);
}

void render_webgpu_draw_bitmap_quad_scaled(WebGPURenderContext* ctx,
	const uint32_t* argb_pixels, u32 src_w, u32 src_h,
	u32 dst_w, u32 dst_h,
	float x_twips, float y_twips,
	u32 transform_id, u32 cxform_id)
{
	draw_bitmap_quad(ctx, argb_pixels, src_w, src_h, dst_w, dst_h,
		x_twips, y_twips, 0, 0, 0, NULL, 0, transform_id, cxform_id);
}

// Part (src_x, src_y, w, h) of an RGBA8 texture at 1:1: a Stage3D front buffer.
void render_webgpu_draw_texture_quad(WebGPURenderContext* ctx, WGPUTexture src,
	u32 src_x, u32 src_y, u32 w, u32 h, float x_twips, float y_twips)
{
	static const uint32_t unused = 0;   // draw_bitmap_quad reads no pixels for g_quad_src
	if (src == NULL) return;
	g_quad_src.tex = src; g_quad_src.x = src_x; g_quad_src.y = src_y;
	draw_bitmap_quad(ctx, &unused, w, h, w, h, x_twips, y_twips, 0, 0, 0, NULL, 0, 0, 0);
	g_quad_src.tex = NULL;
}

// A Bitmap with a 3D property. Flash Player 32 (regression/avm2_turned_paint) maps
// the pixels and two transparent ones around them on to the quad, from the centre of
// the first to the centre of the last, and filters bilinearly whatever `smoothing` is.
void render_webgpu_draw_bitmap_quad_turned(WebGPURenderContext* ctx,
	const uint32_t* argb_pixels, u32 w, u32 h,
	float x_twips, float y_twips,
	u32 transform_id, u32 cxform_id)
{
	if (!ctx->renderer_ok || argb_pixels == NULL || w == 0 || h == 0) return;
	const u32 pw = w + 4, ph = h + 4;
	uint32_t* px = (uint32_t*) calloc((size_t) pw * ph, sizeof(uint32_t));
	if (px == NULL) return;
	for (u32 y = 0; y < h; y++)
		memcpy(px + (size_t) (y + 2) * pw + 2, argb_pixels + (size_t) y * w, (size_t) w * 4);
	g_quad_turned = 1;
	draw_bitmap_quad(ctx, px, pw, ph, pw, ph,
		x_twips - 40.0f, y_twips - 40.0f, 0, 0, 1, NULL, 0, transform_id, cxform_id);
	g_quad_turned = 0;
	free(px);
}

// Unscaled wrapper — quad geometry matches source dims (no GPU sample-stretch).
// Used by the video render fallback when declared bounds are 0.
void render_webgpu_draw_bitmap_quad(WebGPURenderContext* ctx,
	const uint32_t* argb_pixels, u32 bmp_width, u32 bmp_height,
	float x_twips, float y_twips,
	u32 transform_id, u32 cxform_id)
{
	render_webgpu_draw_bitmap_quad_scaled(ctx, argb_pixels,
		bmp_width, bmp_height, bmp_width, bmp_height,
		x_twips, y_twips, transform_id, cxform_id);
}

// How many mip levels this draw of a w x h fill can read: the level the shader
// picks (BITMAP_MIP_VS), with a little headroom for its f32 arithmetic. A fill that
// is not minified needs none, so an animated bitmap costs nothing extra. If the
// transform is not mirrored on the CPU, all levels.
static u32 bitmap_mips_needed(const WebGPURenderContext* ctx, u32 transform_id,
                              const float* m, u32 w, u32 h)
{
	const u32 cap = bitmap_mip_cap(w, h);
	double k[7];
	if (cap == 0 || !stroke_device_affine(ctx, transform_id, k, NULL)) return cap;
	// Device px per texel, then its inverse. k maps local twips.
	const double a = 20.0 * (k[0] * m[0] + k[1] * m[1]), c = 20.0 * (k[0] * m[2] + k[1] * m[3]);
	const double b = 20.0 * (k[3] * m[0] + k[4] * m[1]), d = 20.0 * (k[3] * m[2] + k[4] * m[3]);
	const double det = fabs(a * d - b * c);
	if (!(det > 1e-12)) return cap;
	const double wu = sqrt(c * c + d * d) / det, wv = sqrt(a * a + b * b) / det;
	const double step = (wu < wv ? wu : wv) * 1.001;
	u32 n = 0;
	while (n < cap && step >= (double) (2u << n)) n++;
	return n;
}

// Whether the vertex shader takes the integer path for this affine (BITMAP_MIP_VS):
// the coverage count needs it. a, b, c, d = device px per texel, tx, ty = the origin.
static int bitmap_obj_in_range(const WebGPURenderContext* ctx, double a, double b, double c, double d,
                               double tx, double ty)
{
	const double det = fabs(a * d - b * c), wh = (double) (ctx->width > ctx->height ? ctx->width : ctx->height);
	const double m = fmax(fmax(fabs(a), fabs(b)), fmax(fabs(c), fabs(d)));
	return 4.0 * wh * m / det < 31000.0 && m < 180.0 && fabs(tx) < 16000.0 && fabs(ty) < 16000.0;
}

// An AVM2 Bitmap object, an AVM1 attachBitmap or an image AVM1 loaded, by Flash's
// sampler (BITMAP_MIP_VS). Bitmap objects are the main draw of blitting games, so the
// draw only leaves the plain nearest quad when the sampler can show: scaled, turned, or
// smoothed (HIGH only) and not lying 1:1 on whole pixels. Mips are built only for a
// level the draw reads (shrunk by 2 or more), and kept (`version`: bitmap_keep_key).
// What differs by `kind` (FP32 captures, regression/avm1_attach_bitmap_*,
// avm1_loaded_image_*, avm2_turned_bitmap_*):
// - A loaded image follows the AVM2 Bitmap, never smoothed, but always reads the
//   full-size image, however much it is shrunk.
// - An attachBitmap of an opaque BitmapData that is not turned has no antialiased edge
//   at HIGH. At 1:1 it is copied unchanged to the nearest whole pixel; scaled, a pixel is
//   painted whole if its centre lies in the area. Turned ones are antialiased. Unsmoothed,
//   it is black where it reads past the bitmap.
// - Of a transparent one (BitmapData.transparent, whatever its texels hold) it follows
//   the AVM2 Bitmap: avm1_enlarged_bitmap_*, avm1_translucent_bitmap_high. Captured
//   enlarged only; shrunk ones follow by analogy, and 1:1 keeps the rule above.
void render_webgpu_draw_bitmap_object(WebGPURenderContext* ctx,
	const uint32_t* argb_pixels, u32 w, u32 h, int smooth, int kind, uint64_t version,
	u32 transform_id, u32 cxform_id)
{
	static const float unit[6] = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };
	u32 mips = 0, word = 0;
	double k[7];
	float rect[4], x_twips = 0.0f, y_twips = 0.0f;
	const float* area = NULL;
	const int attached = kind == BITMAP_KIND_ATTACHED_OPAQUE;
	const int copied = attached || kind == BITMAP_KIND_ATTACHED;   // at 1:1
	const int high = MSAA_SAMPLES > 1;
#if MSAA_SAMPLES == 1
	smooth = 0;
#endif
	if (kind == BITMAP_KIND_LOADED) smooth = 0;
	if (w == 0 || h == 0 || !bitmap_mip_on() || !stroke_device_affine(ctx, transform_id, k, NULL))
		smooth = 0;
	else
	{
		// Device px per texel; k maps twips.
		const double a = 20.0 * k[0], c = 20.0 * k[1], b = 20.0 * k[3], d = 20.0 * k[4];
		const double det = fabs(a * d - b * c), eps = 1e-5;
		if (fabs(a - 1.0) < eps && fabs(d - 1.0) < eps && fabs(b) < eps && fabs(c) < eps)
		{
			// HIGH: from the origin on Flash's 1/4-px grid (.4 px moves a pixel on).
			const double g = copied && high ? 4.0 : 1e6;
			const double fx = floor(floor(k[2] * g + 0.5) / g + 0.5) - k[2];
			const double fy = floor(floor(k[5] * g + 0.5) / g + 0.5) - k[5];
			if (copied || (fabs(fx) < 1e-3 && fabs(fy) < 1e-3))
				smooth = 0;
			if (copied && high && (fabs(fx) >= 1e-3 || fabs(fy) >= 1e-3))
			{
				x_twips = (float) (20.0 * fx);
				y_twips = (float) (20.0 * fy);
			}
			if (smooth) word = 0x100u;
		}
		else if (det > 1e-12)
		{
			const double wu = sqrt(c * c + d * d) / det, wv = sqrt(a * a + b * b) / det;
			const int straight = fabs(b) < eps && fabs(c) < eps;
			const int quarter = fabs(a) < eps && fabs(d) < eps;
			const int shrunk = (wu < wv ? wu : wv) > 1.0 + eps;
			const int black = high && attached && !smooth;
			// A turned bitmap needs the integer path at any scale: Flash moves its samples.
			if (!straight || shrunk)
			{
				if (kind != BITMAP_KIND_LOADED) mips = bitmap_mips_needed(ctx, transform_id, unit, w, h);
				word = 0x100u | mips | (!high && !straight ? 0x200u : 0u);
			}
			// The plain sampler loses exact ties to f32 noise (x1.5) and has other weights.
			word |= 0x100u;
			if (smooth && shrunk)
			{
				if (attached) word |= BITMAP_OBJ_POINT;
				// The mean is known for steps along the axes only. A step of 3 or
				// more (an odd size has no mip level to read) was never captured.
				else if ((straight || quarter) && fmax(wu, wv) / (double) (1u << mips) < 3.0) word |= BITMAP_OBJ_MEAN;
			}
			if (high && kind == BITMAP_KIND_ATTACHED_OPAQUE && straight)
			{
				if (black) word |= BITMAP_OBJ_OUTSIDE;
				// Whole pixels: those whose centre lies in the area, its edges
				// on the 1/4-px grid and included.
				for (int i = 0; i < 2; i++)
				{
					const double m = i ? d : a, o = k[i ? 5 : 2];
					const double e = o + m * (i ? h : w);
					double lo = nearbyint((e < o ? e : o) * 4.0) / 4.0, hi = nearbyint((e < o ? o : e) * 4.0) / 4.0;
					lo = ceil(lo - 0.5); hi = floor(hi + 0.5);
					rect[i] = (float) (((m < 0 ? hi : lo) - o) / m * 20.0);
					rect[i + 2] = (float) (((m < 0 ? lo : hi) - o) / m * 20.0);
					if (fabs(lo - (e < o ? e : o)) > 1e-3 || fabs(hi - (e < o ? o : e)) > 1e-3) area = rect;
				}
			}
			// The shader counts the coverage of a turned one; the quad reaches 2 px
			// further on every side. Inside a mask capture the plain quad is the mask.
			else if (high && !straight && ctx->mask_capture_depth == 0
			         && w < 65536u && h < 65536u && bitmap_obj_in_range(ctx, a, b, c, d, k[2], k[5]))
			{
				const double mx = 40.0 * wu, my = 40.0 * wv;
				word |= BITMAP_OBJ_COVER | (black ? BITMAP_OBJ_BLACK : 0u);
				rect[0] = (float) -mx; rect[2] = (float) (20.0 * w + mx);
				rect[1] = (float) -my; rect[3] = (float) (20.0 * h + my);
				area = rect;
			}
		}
	}
	draw_bitmap_quad(ctx, argb_pixels, w, h, w, h, x_twips, y_twips, mips, word, smooth, area, version,
		transform_id, cxform_id);
}

// ---------------------------------------------------------------------------
// render_webgpu_draw_bitmap_tris — bitmap-filled triangles for the Drawing
// API's beginBitmapFill. Source `argb_pixels` is uploaded as a
// (src_w+1) x (src_h+1) region at the pool layer's origin, with the +1
// row/column a WRAP copy (repeat=true — so a smoothed tile edge blends into
// the tile's own first texel) or an EDGE copy (repeat=false). The repeating
// arm of the shader tiles on the content size (fract), so it never leaves the
// region; the clipped arm sets style bit 11 so the shader clamps its UVs to
// the content (Flash extends the edge pixels of a clipped bitmap fill) instead
// of reading whatever a previous frame left in the rest of the layer.
// user_matrix6: a, b, c, d, tx_pixels, ty_pixels — maps bitmap pixel coords →
// MC local pixel coords (Flash semantics).
// ---------------------------------------------------------------------------
void render_webgpu_draw_bitmap_tris(WebGPURenderContext* ctx,
	const float* xy_pairs, u32 vertex_count,
	const uint32_t* argb_pixels, u32 src_w, u32 src_h,
	const float* user_matrix6, int repeat, int smooth,
	u32 transform_id, u32 cxform_id)
{
	g_lowq_stroke_soup_next = 0;   // s30 w2-lowq-land
	if (!ctx->renderer_ok || vertex_count == 0 || xy_pairs == NULL) return;
	if (argb_pixels == NULL || src_w == 0 || src_h == 0) return;
	if (!render_webgpu_fit_dynamic_bitmap(ctx, src_w, src_h)) return;
	vertex_count = dyn_vtx_fit(ctx, vertex_count);
	if (vertex_count == 0) return;

	u32 mips = bitmap_mip_on() ? bitmap_mips_needed(ctx, transform_id, user_matrix6, src_w, src_h) : 0;
	u32 bmp_slot, bmp_pool, bmp_layer;
	const int got = dynamic_bitmap_acquire(ctx, src_w, src_h, mips,
		bitmap_keep_key(argb_pixels, src_w, src_h, mips, repeat, 0), argb_pixels,
		&bmp_slot, &bmp_pool, &bmp_layer);
	if (!got) return;
	BitmapPool* pool = &ctx->bitmap_pools[bmp_pool];
	// content = the source size: the repeat period for repeat=true, the
	// clamp box for repeat=false (style bit 11 below).
	write_bitmap_slot(ctx, bmp_slot, src_w, src_h, bmp_pool, bmp_layer,
	                  bitmap_mip_on() ? (0x100u | mips) : 0);

	// (src+1)^2 region: wrap copy for repeat, edge copy for clipped.
	if (got == 1)
	{
		u32 up_w = src_w + 1, up_h = src_h + 1;
		size_t up_bytes = (size_t)up_w * up_h * 4;
		u32* dst = (u32*)malloc(up_bytes);
		for (u32 y = 0; y < up_h; y++) {
			u32 sy;
			if (repeat) sy = y % src_h;
			else        sy = (y < src_h) ? y : src_h - 1;
			for (u32 x = 0; x < up_w; x++) {
				u32 sx;
				if (repeat) sx = x % src_w;
				else        sx = (x < src_w) ? x : src_w - 1;
				u32 argb = argb_pixels[sy * src_w + sx];
				u32 a = (argb >> 24) & 0xFF;
				u32 r = (argb >> 16) & 0xFF;
				u32 g = (argb >> 8)  & 0xFF;
				u32 b =  argb        & 0xFF;
				dst[y * up_w + x] = r | (g << 8) | (b << 16) | (a << 24);
			}
		}

		WGPUTexelCopyTextureInfo dest = {0};
		dest.texture = pool->tex;
		dest.origin = (WGPUOrigin3D){0, 0, bmp_layer};
		WGPUTexelCopyBufferLayout layout = {0};
		layout.bytesPerRow = up_w * 4;
		layout.rowsPerImage = up_h;
		WGPUExtent3D extent = {up_w, up_h, 1};
		wgpuQueueWriteTexture(ctx->queue, &dest, dst, up_bytes, &layout, &extent);

		bitmap_write_mips(ctx, pool, bmp_layer, dst, up_w, src_w, src_h, mips);

		free(dst);
	}

	// Compose inv_mat: pos_twips → bitmap_pixel_coord in layer space.
	// Flash matrix M = [a, c, tx; b, d, ty] maps bitmap_pixel → mc_local_pixel.
	// M^-1 maps mc_local_pixel → bitmap_pixel. We also fold a (1/20) factor so
	// the matrix consumes pos_twips directly.
	u32 inv_mat_id = ctx->static_mat_count + MAX_DYNAMIC_GRADIENTS + (bmp_slot - ctx->dynamic_bitmap_base);
	{
		float a = user_matrix6[0], b = user_matrix6[1];
		float c = user_matrix6[2], d = user_matrix6[3];
		float tx = user_matrix6[4], ty = user_matrix6[5];
		float det = a * d - b * c;
		float inv_mat[16];
		for (int i = 0; i < 16; i++) inv_mat[i] = 0.0f;
		inv_mat[10] = 1.0f;
		inv_mat[15] = 1.0f;
		if (det != 0.0f) {
			float inv_det = 1.0f / det;
			float ai =  d * inv_det, bi = -b * inv_det;
			float ci = -c * inv_det, di =  a * inv_det;
			// Translation in inverse: -M^-1 * t (pixel space)
			float txi = -(ai * tx + ci * ty);
			float tyi = -(bi * tx + di * ty);
			// Combined matrix: (1/20) scale on the 2x2 part folds in the twips→pixel divide.
			inv_mat[0]  = ai / 20.0f;
			inv_mat[1]  = bi / 20.0f;
			inv_mat[4]  = ci / 20.0f;
			inv_mat[5]  = di / 20.0f;
			inv_mat[12] = txi;
			inv_mat[13] = tyi;
		} else {
			// Singular: collapse to (0,0) — fill samples bitmap origin
			inv_mat[0] = 0.0f; inv_mat[5] = 0.0f;
			inv_mat[12] = 0.0f; inv_mat[13] = 0.0f;
		}
		uint64_t mat_offset = (uint64_t)inv_mat_id * 16 * sizeof(float);
		wgpuQueueWriteBuffer(ctx->queue, ctx->inv_mat_buffer, mat_offset,
			inv_mat, 16 * sizeof(float));
	}

	// Generate triangle vertices. The fill-type byte carries BOTH the repeat and
	// the smoothing bit (0x40/0x41 smoothed, 0x42/0x43 not), which is how
	// beginBitmapFill's `smooth` argument reaches the fragment shader's sampler
	// choice — see render_webgpu_bitmap_fill_style_word.
	// Bit 11 (outside the SWF fill byte): clamp UVs to the content — dynamic
	// layers are reused across frames, so the clipped arm must not read past
	// the (src+1)^2 region uploaded above. Static fills never set it.
	u32 sx_word = render_webgpu_bitmap_fill_style_word(repeat, smooth)
	            | (repeat ? 0u : 0x800u);
	u32 sy_word = (bmp_slot & 0xFFFFu) | ((inv_mat_id & 0xFFFFu) << 16);

	u32 vert_base = ctx->dynamic_vertex_base + ctx->dynamic_vertex_used;
	ctx->dynamic_vertex_used += vertex_count;

	stage_dyn_soup(ctx, vert_base, xy_pairs, vertex_count, sx_word, sy_word);

	// Premultiplied blend (bitmap data is pre-multiplied via fillRect), through
	// bind_premul_pipeline so an open clip mask survives the switch.
	bind_premul_pipeline(ctx);
	render_webgpu_draw_shape(ctx, vert_base, vertex_count, transform_id, cxform_id);
	restore_draw_pipeline(ctx);
}

// ---------------------------------------------------------------------------
// render_webgpu_draw_morph_paths: a morph shape at one ratio, each fill and each
// line style as one path (morph_paths.h) that the scans take like a drawing's.
// `start` / `end`: the character's triangles at both ends, drawn at the ratio
// where a scan declines. 0 = nothing is drawn: the caller draws the triangles
// (a build without scan, a movie without run tables, or no room this frame).
// ---------------------------------------------------------------------------
#if (MSAA_SAMPLES == 1 || HIGH_SCAN) && defined(SCAN_TABLES)
#define MORPH_SCAN 1
#include <gradient_ramp.h>
#include <morph_paths.h>

typedef struct { const u32 (*runs)[9]; u32 n; const float (*paths)[3]; const s32* paint; u32 vert_base, bitmap_base; } MorphMovie;

// The runs of the morph whose first vertex in the joined vertex table is `vert`.
static u32 morph_runs_of(MorphMovie* m, u32 vert)
{
	u32 lo = 0, hi = m->n;
	if (m->runs == NULL || m->paths == NULL || m->paint == NULL || vert < m->vert_base) return 0;
	vert -= m->vert_base;
	while (lo < hi)
	{
		const u32 mid = lo + (hi - lo) / 2;
		if (m->runs[mid][0] < vert) lo = mid + 1;
		else hi = mid;
	}
	for (hi = lo; hi < m->n && m->runs[hi][0] == vert; ) hi++;
	m->runs += lo;
	return hi - lo;
}

static u32 morph_scan_find(u32 vert, MorphMovie* m)
{
	u32 n;
	memset(m, 0, sizeof(*m));
#ifdef DYNAMIC_HOST
	if (guest_scan.morph_run_count != NULL)
	{
		m->runs = guest_scan.morph_run_data; m->n = *guest_scan.morph_run_count;
		m->paths = guest_scan.path_data; m->paint = guest_scan.morph_paint_data;
		if ((n = morph_runs_of(m, vert)) != 0) return n;
	}
#else
	if (&morph_run_count != NULL && path_data != NULL)
	{
		m->runs = (const u32 (*)[9]) morph_run_data; m->n = morph_run_count;
		m->paths = (const float (*)[3]) path_data; m->paint = morph_paint_data;
		if ((n = morph_runs_of(m, vert)) != 0) return n;
	}
#endif
	if (!ng_movieRenderTablesActive()) return 0;
	for (int i = 0; ; i++)
	{
		const MovieEntry* e = getMovieEntryAt(i);
		if (e == NULL) return 0;
		if (e->movie_id == 0) continue;
		const MorphMovie q = { (const u32 (*)[9]) e->morph_run_data_ptr, (u32) e->morph_run_count,
		                       (const float (*)[3]) e->path_data_ptr, e->morph_paint_data_ptr,
		                       e->shape_vert_base, e->bitmap_base };
		*m = q;
		if ((n = morph_runs_of(m, vert)) != 0) return n;
	}
}

// The triangles of run d at the ratio: those with the style words of its first
// vertex. A run without triangles gets an empty one, so that its path is drawn.
static u32 morph_run_soup(const MorphMovie* m, const u32* d, u32 vert, u32 n, const u32* start, const float* end,
                          unsigned ratio, float* xy)
{
	const u32 at = d[1] + m->vert_base - vert;
	const double t = ratio / 65535.0;
	u32 o = 0;
	for (u32 i = 0; d[1] != 0xFFFFFFFFu && at < n && i + 3 <= n; i += 3)
	{
		if (start[i * 4 + 2] != start[at * 4 + 2] || start[i * 4 + 3] != start[at * 4 + 3]) continue;
		for (u32 v = i; v < i + 3; v++, o++)
		{
			float s[2];
			memcpy(s, start + v * 4, sizeof(s));
			xy[o * 2] = (float) (s[0] + t * (end[v * 2] - s[0]));
			xy[o * 2 + 1] = (float) (s[1] + t * (end[v * 2 + 1] - s[1]));
		}
	}
	if (o == 0) { memset(xy, 0, 6 * sizeof(float)); o = 3; }
	return o;
}

// A bitmap fill: the static bitmap, with a matrix of this draw's own in the slot of
// a dynamic gradient.
static void morph_draw_bitmap(WebGPURenderContext* ctx, const float* xy, u32 n, u32 type, u32 slot, const double m[6],
                              u32 transform_id, u32 cxform_id)
{
	const float fwd[16] = { (float) m[0], (float) m[1], 0, 0, (float) m[2], (float) m[3], 0, 0, 0, 0, 1, 0,
	                        (float) m[4], (float) m[5], 0, 1 };
	float inv[16];
	if (!dyn_vtx_room(ctx, n)) return;
	const u32 mat = ctx->static_gradient_count + ctx->dynamic_gradient_used++;
	if (!invert_4x4_matrix(fwd, inv))
		for (int i = 0; i < 16; i++) inv[i] = (i % 5 == 0) ? 1.0f : 0.0f;
	wgpuQueueWriteBuffer(ctx->queue, ctx->inv_mat_buffer, (uint64_t) mat * sizeof(inv), inv, sizeof(inv));
	const u32 vert_base = ctx->dynamic_vertex_base + ctx->dynamic_vertex_used;
	ctx->dynamic_vertex_used += n;
	stage_dyn_soup(ctx, vert_base, xy, n, type, (slot & 0xFFFFu) | mat << 16);
#if MSAA_SAMPLES != 1
	g_hqs.defer = 1;
#endif
	render_webgpu_draw_shape(ctx, vert_base, n, transform_id, cxform_id);
}

static void morph_draw_gradient(WebGPURenderContext* ctx, const float* xy, u32 n, const s32* p, unsigned ratio,
                                u32 transform_id, u32 cxform_id)
{
	GradientRampStop stops[15];
	unsigned char ramp[256 * 4];
	double m[6];
	const int stop_n = p[1] & 0xFF, spread = (p[1] >> 8) & 3, linear = (p[1] >> 10) & 1;
	for (int i = 0; i < stop_n; i++)
	{
		const s32* q = p + 16 + 3 * i;
		unsigned char c[4];
		morph_color(q[1], q[2], ratio, c);
		const GradientRampStop s = { (unsigned char) morph_lerp(q[0] & 0xFF, (q[0] >> 8) & 0xFF, ratio), c[0], c[1], c[2], c[3] };
		stops[i] = s;
	}
	gradient_ramp_build(stops, stop_n, linear ? GRADIENT_RAMP_LINEAR : GRADIENT_RAMP_SRGB, GRADIENT_RAMP_TRUNC, ramp);
	morph_matrix(p + 4, p + 10, ratio, 0, m);
	const float fwd[16] = { (float) m[0], (float) m[1], 0, 0, (float) m[2], (float) m[3], 0, 0, 0, 0, 1, 0,
	                        (float) m[4], (float) m[5], 0, 1 };
	render_webgpu_draw_gradient_tris(ctx, xy, n, (u8) p[0], (u8) spread, (u8) linear, (float) (morph_lerp(p[2], p[3], ratio) / 256.0),
	                                 ramp, fwd, transform_id, cxform_id);
}

// Flash does not cut the mitres of a morph at the limit the line style names: with a
// limit of 3 it draws one that is 3.8 long (regression/avm1_morph_shapes_*, row 4).
#define MORPH_NO_MITER_LIMIT 0xFFFF0000u
int render_webgpu_draw_morph_paths(WebGPURenderContext* ctx, u32 vert, u32 n, const u32* start, const float* end,
                                   u32 ratio, u32 transform_id, u32 cxform_id)
{
	MorphMovie m;
	u32 runs, paints = 0;
	if (!ctx->renderer_ok || n == 0) return 0;
#if MSAA_SAMPLES == 1
	if (!lowq_scan_on()) return 0;
#else
	if (!hqs_on()) return 0;
#endif
	if ((runs = morph_scan_find(vert, &m)) == 0) return 0;
	double k[7], scale;
	if (!stroke_device_affine(ctx, transform_id, k, &scale)) return 0;
	const double unit = MSAA_SAMPLES == 1 ? 1.0 : 4.0;
	MorphGrid g = { { unit * k[0], unit * k[1], unit * k[3], unit * k[4] }, 0.0 };
	g.det = g.k[0] * g.k[3] - g.k[1] * g.k[2];
	if (!(fabs(g.det) > 1e-12)) return 0;
	for (u32 i = 0; i < runs; i++) paints += m.paint[m.runs[i][5]] != 0;
	if (ctx->dynamic_gradient_used + paints > ctx->dynamic_gradient_capacity
	    || ctx->dynamic_rect_count + runs > MAX_DYNAMIC_RECTS
	    || ctx->dynamic_vertex_used + (size_t) n + 3 * runs > dyn_vtx_limit) return 0;
	float* xy = malloc(((size_t) n + 3) * 2 * sizeof(float));
	MorphPath* path = calloc(runs, sizeof(*path));   // the scans read them until the group ends
	int ok = xy != NULL && path != NULL;
	for (u32 i = 0; ok && i < runs; i++)
	{
		const u32* d = m.runs[i];
		ok = morph_run_path(m.paths + d[2], d[3], d[4] >> 31, (int) (d[4] & 0x3FFFFFFFu), ratio, &g, &path[i]);
	}
	if (ok) render_webgpu_hq_group(ctx, 1);
	lqs_morph = 1;
	for (u32 i = 0; ok && i < runs; i++)
	{
		const u32* d = m.runs[i];
		const s32* p = m.paint + d[5];
		const int stroke = d[4] >> 31;
		// A mask is the masker's fills alone (mask_stencil_vert_count).
		if (path[i].n == 0 || (stroke && ctx->mask_capture_depth > 0)) continue;
		const u32 count = morph_run_soup(&m, d, vert, n, start, end, ratio, xy);
		if (stroke)
			render_webgpu_lowq_stroke_path(ctx, (const float (*)[3]) path[i].v, path[i].n,
			                               morph_lerp(d[6] & 0xFFFFu, d[6] >> 16, ratio), d[8] & 0xFFFFu, d[7] | MORPH_NO_MITER_LIMIT, count);
		else render_webgpu_lowq_fill_path(ctx, (const float (*)[3]) path[i].v, path[i].n, (d[4] >> 30) & 1u, count);
		if (p[0] == 0)
		{
			unsigned char c[4];
			morph_color(p[1], p[2], ratio, c);
			render_webgpu_draw_tris(ctx, xy, count, c[0] / 255.0f, c[1] / 255.0f, c[2] / 255.0f, c[3] / 255.0f,
			                        transform_id, cxform_id);
		}
		else if (p[0] < 0x40) morph_draw_gradient(ctx, xy, count, p, ratio, transform_id, cxform_id);
		else
		{
			double mat[6];
			morph_matrix(p + 1, p + 7, ratio, 1, mat);
			morph_draw_bitmap(ctx, xy, count, (u32) p[0], (stroke ? d[8] >> 16 : d[6]) + m.bitmap_base, mat, transform_id, cxform_id);
		}
	}
	if (ok) render_webgpu_hq_group(ctx, 0);
	lqs_morph = 0;
	for (u32 i = 0; path != NULL && i < runs; i++) free(path[i].v);
	free(path);
	free(xy);
	return ok;
}
#else
int render_webgpu_draw_morph_paths(WebGPURenderContext* ctx, u32 vert, u32 n, const u32* start, const float* end,
                                   u32 ratio, u32 transform_id, u32 cxform_id)
{
	(void) ctx; (void) vert; (void) n; (void) start; (void) end; (void) ratio; (void) transform_id; (void) cxform_id;
	return 0;
}
#endif

// ---------------------------------------------------------------------------
// Clip mask control: stencil-based clipping for PlaceObject2 clipDepth
// ---------------------------------------------------------------------------
void render_webgpu_begin_clip_mask(WebGPURenderContext* ctx)
{
	if (!ctx->renderer_ok) return;
	// A mask that is a SPRITE re-enters the display-list walk (tag.c's
	// g_clip_mask_capture branch), and a clipDepth entry INSIDE that subtree
	// calls begin/end_clip_mask again. Those inner pairs must not allocate a
	// second reference: the allocator would walk away from the outer mask, and
	// the inner end_clip_mask would switch COLOUR WRITES back on in the middle
	// of a mask capture. Everything drawn inside the capture belongs to the
	// same mask, so the inner pair is a no-op and the outer reference stands.
	if (ctx->mask_capture_depth++ > 0) return;
#if MSAA_SAMPLES != 1
	hqs_flush(ctx);
#endif
	// Ruffle's push_mask(): num_masks += 1, DrawMaskStencil at num_masks - 1
	// (render/wgpu/src/surface/commands.rs:399-433). The geometry drawn next
	// can therefore only raise texels the ENCLOSING mask owns.
	if (ctx->mask_ref < 255u) ctx->mask_ref++;
	// Switch to stencil-write pipeline: draws to stencil buffer only (no color)
	wgpuRenderPassEncoderSetPipeline(ctx->render_pass, ctx->stencil_write_pipeline);
	wgpuRenderPassEncoderSetStencilReference(ctx->render_pass, ctx->mask_ref - 1);
#if HQM
	hqm_begin(ctx);
#endif
}

void render_webgpu_end_clip_mask(WebGPURenderContext* ctx)
{
	if (!ctx->renderer_ok) return;
	if (ctx->mask_capture_depth > 0) ctx->mask_capture_depth--;
#if HQM
	if (ctx->mask_capture_depth == 0)
	{
		ctx->mask_capture_depth = 1;
		hqm_end(ctx);
		ctx->mask_capture_depth = 0;
		hqm_sync(ctx);
	}
#endif
	if (ctx->mask_capture_depth > 0) return;   // still capturing the outer mask
	// Ruffle's activate_mask(): DrawMaskedContent at num_masks. Content passes
	// only where the stencil reached THIS level, i.e. inside every mask that
	// is currently open.
	wgpuRenderPassEncoderSetPipeline(ctx->render_pass, draw_pipeline(ctx, 1));
	wgpuRenderPassEncoderSetStencilReference(ctx->render_pass, ctx->mask_ref);
	g_over_kind = 1;
}

void render_webgpu_end_clip(WebGPURenderContext* ctx)
{
	if (!ctx->renderer_ok) return;
	// A nested display-list walk under a sprite mask runs its own clip loop and
	// can call end_clip while the outer capture is still open; ignore it.
	if (ctx->mask_capture_depth > 0) return;
	// Pop exactly ONE level (ruffle's deactivate_mask + pop_mask), which is
	// what the callers that own a single range mean by "end". It used to zero
	// mask_ref outright and so DROPPED any enclosing clip; popping one level
	// restores it instead — the EditText field-bounds clip (tag.c:5005) and
	// masked_drawing_render_cb are nested pushes that now come back correctly.
	render_webgpu_restore_clip(ctx, ctx->mask_ref > 0 ? ctx->mask_ref - 1 : 0);
}

// Save / restore the active clip level around a NESTED mask.
//
// A mask can be opened inside an already-masked subtree — `a.mask = m` on a
// child of a clipDepth range, a clipDepth range inside a masked container, a
// scrollRect crop on top of a DisplayObject.mask — and every such pair saves
// the level with clip_ref() and gives it back with restore_clip().
//
// restore_clip is where the mask geometry is UNDONE: it pops one level per
// step, each pop a full-screen Equal(level)/DecrementClamp quad, so the
// stencil is left exactly as the enclosing mask had it. That is what makes
// the model composable — under the old Replace stencil a nested mask
// overwrote its parent's reference and restore_clip could put the reference
// back but not the texels, which is the hole the s13 maskC report described.
u32 render_webgpu_clip_ref(WebGPURenderContext* ctx)
{
	if (!ctx->renderer_ok) return 0;
	return ctx->mask_ref;
}

void render_webgpu_restore_clip(WebGPURenderContext* ctx, u32 ref)
{
	if (!ctx->renderer_ok) return;
	if (ctx->mask_capture_depth > 0) return;
	// Every caller restores monotonically downward (tag.c:3469/3543/3683/3686/
	// 5920/6173/6905, avm2_display.c:15624/15635/15648/15654/15656); a raise is
	// a bug, not a case — clamp rather than pretend the texels came back.
	if (ref > ctx->mask_ref) ref = ctx->mask_ref;
#if MSAA_SAMPLES != 1
	hqs_flush(ctx);
#endif
	while (ctx->mask_ref > ref)
		pop_mask_level(ctx);
#if HQM
	hqm_sync(ctx);
#endif
	restore_draw_pipeline(ctx);
}

void render_webgpu_set_blend_mode(WebGPURenderContext* ctx, u8 blend_mode)
{
	if (!ctx->renderer_ok) return;
	WGPURenderPipeline pipeline;
	switch (blend_mode)
	{
		case 5: pipeline = ctx->blend_lighten_pipeline; break;
		case 6: pipeline = ctx->blend_darken_pipeline; break;
		case 8: pipeline = ctx->blend_add_pipeline; break;
		case 9: pipeline = ctx->blend_subtract_pipeline; break;
		case 11: pipeline = ctx->blend_alpha_pipeline; break;
		case 12: pipeline = ctx->blend_erase_pipeline; break;
		default:
			// Normal or unsupported — and this is also how the display loops
			// UNDO a blend mode (`set_blend_mode(context, 0)`), so it has to
			// come back to the active clip, not to a bare render_pipeline.
			restore_draw_pipeline(ctx);
			return;
	}
	// NOTE: the legacy per-draw blend pipelines carry no stencil test, so a
	// blend-mode object inside a clip mask is unclipped for the duration of its
	// draw. The layer-composite path (render_webgpu_composite_blend) DOES test
	// the stencil and is what the display loops use for non-trivial modes.
	wgpuRenderPassEncoderSetPipeline(ctx->render_pass, pipeline);
	g_over_kind = 0;
}

// ---------------------------------------------------------------------------
// render_webgpu_close_pass
// ---------------------------------------------------------------------------
void render_webgpu_close_pass(WebGPURenderContext* ctx)
{
	if (!ctx->renderer_ok) return;

#if SCN
	scn_flush(ctx);
#endif
	// Send what this frame changed in the buffers (up_*). queue.writeBuffer is ordered
	// before the submit below, so every recorded draw sees the final data.
	up_flush(ctx->queue);
	dyn_vtx_free_old();

	wgpuRenderPassEncoderEnd(ctx->render_pass);

#ifdef OFFSCREEN_RENDER
	// Headless: copy offscreen texture to staging buffer for readback
	if (ctx->capture_requested)
	{
		WGPUTexelCopyTextureInfo src = {0};
		src.texture = ctx->offscreen_texture;
		src.mipLevel = 0;
		src.origin = (WGPUOrigin3D){0, 0, 0};
		src.aspect = WGPUTextureAspect_All;

		WGPUTexelCopyBufferInfo dst = {0};
		dst.buffer = ctx->readback_buffer;
		dst.layout.offset = 0;
		dst.layout.bytesPerRow = (uint32_t)ctx->readback_row_stride;
		dst.layout.rowsPerImage = ctx->height;

		WGPUExtent3D copy_size = {(uint32_t)ctx->width, (uint32_t)ctx->height, 1};
		wgpuCommandEncoderCopyTextureToBuffer(ctx->encoder, &src, &dst, &copy_size);
	}
#endif

#if defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)
	// Browser debug capture: this frame resolved into browser_capture_texture
	// instead of the swapchain; copy it into the readback staging buffer in the
	// same command buffer (a direct GPU copy, no present involved).
	if (ctx->browser_capture_active)
	{
		WGPUTexelCopyTextureInfo src = {0};
		src.texture = ctx->browser_capture_texture;
		src.mipLevel = 0;
		src.origin = (WGPUOrigin3D){0, 0, 0};
		src.aspect = WGPUTextureAspect_All;

		WGPUTexelCopyBufferInfo dst = {0};
		dst.buffer = ctx->browser_capture_readback;
		dst.layout.offset = 0;
		dst.layout.bytesPerRow = (uint32_t)ctx->browser_capture_row_stride;
		dst.layout.rowsPerImage = ctx->height;

		WGPUExtent3D copy_size = {(uint32_t)ctx->width, (uint32_t)ctx->height, 1};
		wgpuCommandEncoderCopyTextureToBuffer(ctx->encoder, &src, &dst, &copy_size);
	}
#endif

	WGPUCommandBufferDescriptor cmd_desc = {0};
	WGPUCommandBuffer cmd = wgpuCommandEncoderFinish(ctx->encoder, &cmd_desc);
#if defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)
	double _submit_t0 = emscripten_get_now();
#endif
	wgpuQueueSubmit(ctx->queue, 1, &cmd);
	dyn_vtx_destroy_old();
#if defined(RENDER_COUNTERS) && defined(OFFSCREEN_RENDER)
	rc_flush();
#endif
#if defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)
	// Publish this frame's render workload (writeBuffer calls/bytes, draw calls,
	// queue-submit time) and reset the per-frame counters for the next pass.
	swf_render_stats((double)g_perf_wb_calls, (double)g_perf_wb_bytes,
	                 (double)g_perf_draw_calls, emscripten_get_now() - _submit_t0,
	                 (double)g_perf_wt_calls, (double)g_perf_wt_bytes);
	g_perf_wb_calls = 0; g_perf_wb_bytes = 0; g_perf_draw_calls = 0;
	g_perf_wt_calls = 0; g_perf_wt_bytes = 0; FRAME_DIGEST_FLUSH();  // (frame_digest.h; keep on this line: no __LINE__ shift)
#endif

#if defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)
	// Track this frame as in-flight; on_frame_work_done decrements when the GPU
	// finishes it, and render_webgpu_open_pass parks until we're within
	// MAX_FRAMES_IN_FLIGHT (see the backpressure note above). Without this the
	// timer-paced loop outruns the GPU and the present queue backs up unbounded.
	// Not on a lost device: each registration there is one unhandled promise
	// rejection in the page and a callback that never comes.
	if (!g_device_lost)
	{
		WGPUQueueWorkDoneCallbackInfo wd_info = {0};
		wd_info.mode = WGPUCallbackMode_AllowSpontaneous;
		wd_info.callback = on_frame_work_done;
		wgpuQueueOnSubmittedWorkDone(ctx->queue, wd_info);
		g_frames_in_flight++;
	}
#endif

#ifdef OFFSCREEN_RENDER
	// Headless: no surface to present
#elif !defined(__EMSCRIPTEN__)
	wgpuSurfacePresent(ctx->surface);
#endif

#if defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)
	// This frame resolved into the capture texture and submitted the readback
	// copy. Finish the capture HERE, inside the render loop's ASYNCIFY context:
	// map the buffer and spin on emscripten_sleep until it completes. Parking
	// here pauses the main loop, so NO new frames are submitted while we wait —
	// the GPU backlog drains and our copy executes promptly (otherwise, on a
	// busy board, a steady stream of present/writeBuffer work starves the copy
	// and the map never fires; that is exactly why naive screenshots hang). This
	// is NOT re-entrant: close_pass runs from the single main-loop stack, and
	// dbgCapturePNG (the JS entry) only sets a flag and returns without sleeping.
	if (ctx->browser_capture_active)
	{
		ctx->browser_capture_active = 0;
		browser_capture_finish(ctx);   // state 1 -> 3 (or 0 on failure)
	}
#endif

	// Release per-frame objects
	wgpuCommandBufferRelease(cmd);
	wgpuRenderPassEncoderRelease(ctx->render_pass);
	wgpuCommandEncoderRelease(ctx->encoder);
#ifndef OFFSCREEN_RENDER
	// The capture view is persistent (reused across captures) — only the
	// per-frame swapchain view is created/released each frame.
	if (ctx->surface_view && ctx->surface_view != ctx->browser_capture_view)
		wgpuTextureViewRelease(ctx->surface_view);
#endif

	ctx->render_pass = NULL;
	ctx->encoder = NULL;
#ifndef OFFSCREEN_RENDER
	ctx->surface_view = NULL;
#endif
}

// ---------------------------------------------------------------------------
// Bitmap upload (called during init, before rendering starts)
// ---------------------------------------------------------------------------
// Records the bitmap's size and data offset; the GPU work happens in
// render_webgpu_finalize_bitmaps, once every static bitmap's size is known
// and the size-class pools can be dimensioned (see "Bitmap texture pools").
void render_webgpu_upload_bitmap(WebGPURenderContext* ctx, const u8* pixels,
                                 size_t size, u32 width, u32 height)
{
	(void) size;
	if (!ctx->renderer_ok || ctx->bitmap_static_built) return;
	// A loaded child's bitmaps never get here: the static pools are finalized at
	// the end of the ROOT movie's tagInit (bitmap_static_built above) and the
	// slot table is sized by the root's BITMAP_COUNT (below). `pixels` still
	// carries the defining movie's base so the slot table cannot inherit the
	// ambiguity if that ever changes. Measured on
	// regression/avm1_parent_child_bitmap: the root uploads 4x4 then finalizes,
	// then the child's 2x2 arrives with BOTH gates already closed
	// (built=1, cur=1 cnt=1) and every movie's tagInit calls finalizeBitmaps.
	// Lifting these two gates alone would render nothing: a child's SHAPE
	// vertices are not in the vertex buffer either (it is uploaded once from
	// the root's shape_data), and the bitmap index baked into a child's fill
	// style is movie-local. The whole feature is per-movie render tables --
	// SWFRecomp-CC-history:SWFRecompDocs/status/child-embedded-asset-lookup.md, section
	// "Half B: what it actually needs".
	if (ctx->current_bitmap >= ctx->bitmap_count) return;

	// Every defineBitmap call owns the next slot (the recompiler numbers bitmap
	// ids in emission order), so a degenerate 0x0 bitmap still consumes its
	// index; build_static_bitmap_pools skips its upload.
	size_t i = ctx->current_bitmap;
	ctx->bitmap_ptrs[i] = pixels;
	ctx->bitmap_sizes[8 * i]     = width;
	ctx->bitmap_sizes[8 * i + 1] = height;
	ctx->bitmap_sizes[8 * i + 2] = 0;
	ctx->bitmap_sizes[8 * i + 3] = 0;
	ctx->bitmap_sizes[8 * i + 4] = 0;
	ctx->bitmap_sizes[8 * i + 5] = 0;
	ctx->bitmap_sizes[8 * i + 6] = 0;
	ctx->bitmap_sizes[8 * i + 7] = 0;
	ctx->current_bitmap++;
}

// Fill one static bitmap slot directly, bypassing the sequential
// `current_bitmap` cursor. This is how a LOADED CHILD movie's bitmaps get into
// the size-class pools: the pools are dimensioned once, at the root's
// finalizeBitmaps, and a child's own defineBitmap does not run until
// loadMovie -- so the child's slots are pre-declared from static descriptors
// (ng_predeclareChildBitmaps) before the root's tagInit ever runs.
//
// ctx->bitmap_count is the COMBINED count (ng_buildMovieRenderTables), so the
// child's slots are inside the table and inside bitmap_sizes_buffer; the root's
// own uploads keep the low slots and the cursor, untouched.
void render_webgpu_predeclare_bitmap(WebGPURenderContext* ctx, u32 slot,
                                     const u8* pixels, u32 width, u32 height)
{
	if (ctx == NULL || !ctx->renderer_ok || ctx->bitmap_static_built) return;
	if (pixels == NULL || slot >= (u32) ctx->bitmap_count) return;
	ctx->bitmap_ptrs[slot] = pixels;
	ctx->bitmap_sizes[8 * slot]     = width;
	ctx->bitmap_sizes[8 * slot + 1] = height;
	ctx->bitmap_sizes[8 * slot + 2] = 0;
	ctx->bitmap_sizes[8 * slot + 3] = 0;
	ctx->bitmap_sizes[8 * slot + 4] = 0;
	ctx->bitmap_sizes[8 * slot + 5] = 0;
	ctx->bitmap_sizes[8 * slot + 6] = 0;
	ctx->bitmap_sizes[8 * slot + 7] = 0;
	if (slot + 1 > ctx->bitmap_predeclared_end) ctx->bitmap_predeclared_end = slot + 1;
}

void render_webgpu_finalize_bitmaps(WebGPURenderContext* ctx)
{
	if (!ctx->renderer_ok || ctx->bitmap_count == 0) return;
	build_static_bitmap_pools(ctx);
}

// ---------------------------------------------------------------------------
// Extra transform / cxform uploads (used for text rendering)
// Data is uploaded to GPU buffers (matching flashbang behavior) but not yet
// bound to bind groups or used by shaders. Shader/bind-group integration is
// deferred until both backends' shaders are updated.
// ---------------------------------------------------------------------------
void render_webgpu_upload_extra_transform_id(WebGPURenderContext* ctx, u32 transform_id)
{
	if (!ctx->renderer_ok) return;
	// Upload to GPU buffer (matching flashbang behavior).
	// Not yet bound to shaders — deferred until both backends' shaders are updated.
	u32 id_data[4] = {transform_id, 0, 0, 0};
	wgpuQueueWriteBuffer(ctx->queue, ctx->extra_transform_id_buf, 0, id_data, 16);
}

void render_webgpu_upload_extra_transform(WebGPURenderContext* ctx, float* transform)
{
	if (!ctx->renderer_ok) return;
	// Upload mat4 to GPU buffer (matching flashbang behavior).
	// Not yet bound to shaders — deferred until both backends' shaders are updated.
	wgpuQueueWriteBuffer(ctx->queue, ctx->extra_transform_buf, 0, transform, 16 * sizeof(float));
}

void render_webgpu_upload_cxform_id(WebGPURenderContext* ctx, u32 cxform_id)
{
	if (!ctx->renderer_ok) return;
	// Upload to GPU buffer (matching flashbang behavior).
	// Not yet bound to shaders — deferred until both backends' shaders are updated.
	u32 id_data[4] = {cxform_id, 0, 0, 0};
	wgpuQueueWriteBuffer(ctx->queue, ctx->cxform_id_buf, 0, id_data, 16);
}

void render_webgpu_upload_cxform(WebGPURenderContext* ctx, float* cxform)
{
	if (!ctx->renderer_ok) return;
	// Upload 20 floats (5x4 color transform) to GPU buffer (matching flashbang behavior).
	// Not yet bound to shaders — deferred until both backends' shaders are updated.
	wgpuQueueWriteBuffer(ctx->queue, ctx->cxform_uniform_buf, 0, cxform, 20 * sizeof(float));
}

// ---------------------------------------------------------------------------
// mat4_multiply: C = A * B (column-major 4x4)
// ---------------------------------------------------------------------------
static void mat4_multiply(float* out, const float* A, const float* B)
{
	for (int col = 0; col < 4; col++)
	{
		for (int row = 0; row < 4; row++)
		{
			out[col * 4 + row] =
				A[0 * 4 + row] * B[col * 4 + 0] +
				A[1 * 4 + row] * B[col * 4 + 1] +
				A[2 * 4 + row] * B[col * 4 + 2] +
				A[3 * 4 + row] * B[col * 4 + 3];
		}
	}
}

// ---------------------------------------------------------------------------
// xform_slot_write: write one composed 16-float matrix to GPU xform_buffer at
// `transform_id` (up_write sends it, if it changed). The one place for ALL per-frame
// xform_buffer writers (compose_text/sprite/write_transform).
// ---------------------------------------------------------------------------
static inline void xform_slot_write(WebGPURenderContext* ctx, u32 transform_id,
                                    const float composed[16])
{
	hairline_note_xform(transform_id, composed);
	if (ctx->xform_mirror_valid != NULL && transform_id < ctx->xform_slot_count)
		ctx->xform_mirror_valid[transform_id] = 1;
	uint64_t offset = (uint64_t)transform_id * 16 * sizeof(float);
	wgpuQueueWriteBuffer(ctx->queue, ctx->xform_buffer, offset,
	                     composed, 16 * sizeof(float));
}

// ---------------------------------------------------------------------------
// render_webgpu_compose_text_transforms: compose PlaceObject2 transform with
// each glyph transform and write composed results to GPU xform_buffer.
// Called before renderer_open_pass so all writes happen before the render pass.
// Does NOT modify CPU-side transform_data (safe for multi-frame rendering).
// ---------------------------------------------------------------------------
void render_webgpu_compose_text_transforms(WebGPURenderContext* ctx,
                                            const char* transform_data,
                                            u32 place_transform_id,
                                            u32 glyph_start,
                                            size_t count)
{
	if (!ctx->renderer_ok) return;
	const float* transforms = (const float*)transform_data;
	const float* place_xform = &transforms[place_transform_id * 16];

	for (size_t i = 0; i < count; i++)
	{
		u32 glyph_xform_id = glyph_start + (u32)i;
		const float* glyph_xform = &transforms[glyph_xform_id * 16];

		float composed[16];
		mat4_multiply(composed, place_xform, glyph_xform);
		// Whole-twip glyph translation, as tag.c tag_text_glyph_compose
		// (Ruffle `Matrix * Matrix` rounds the composed tx/ty).
		{
			float tx = place_xform[0] * glyph_xform[12] + place_xform[4] * glyph_xform[13];
			float ty = place_xform[1] * glyph_xform[12] + place_xform[5] * glyph_xform[13];
			if (fabsf(tx) < 2.0e9f && fabsf(ty) < 2.0e9f)
			{
				composed[12] = rintf(tx) + place_xform[12];
				composed[13] = rintf(ty) + place_xform[13];
			}
		}

		// Write composed transform to the GPU buffer at the glyph's slot
		xform_slot_write(ctx, glyph_xform_id, composed);
	}
}

// ---------------------------------------------------------------------------
// render_webgpu_compose_sprite_transform: compose parent PlaceObject2 transform
// with a single child transform and write the result to the child's xform slot
// in the GPU buffer.  Called before renderer_open_pass.
// ---------------------------------------------------------------------------
void render_webgpu_compose_sprite_transform(WebGPURenderContext* ctx,
                                            const char* transform_data,
                                            u32 parent_transform_id,
                                            u32 child_transform_id)
{
	if (!ctx->renderer_ok) return;
	const float* transforms = (const float*)transform_data;
	const float* parent_xform = &transforms[parent_transform_id * 16];
	const float* child_xform  = &transforms[child_transform_id * 16];

	float composed[16];
	mat4_multiply(composed, parent_xform, child_xform);

	xform_slot_write(ctx, child_transform_id, composed);
}

// ---------------------------------------------------------------------------
// render_webgpu_write_transform: write a pre-computed composed transform to the
// GPU xform_buffer at the given slot.  Used by tag.c's recursive composition.
// ---------------------------------------------------------------------------
void render_webgpu_write_transform(WebGPURenderContext* ctx,
                                   u32 transform_id, const float composed[16])
{
	if (!ctx->renderer_ok) return;
	xform_slot_write(ctx, transform_id, composed);
}

// ---------------------------------------------------------------------------
// render_webgpu_write_cxform: write a 20-float cxform entry to the GPU
// cxform_buffer at the given slot.  Used for runtime Color.setRGB/setTransform.
// ---------------------------------------------------------------------------
void render_webgpu_write_cxform(WebGPURenderContext* ctx,
                                u32 cxform_slot, const float cxform[20])
{
	if (!ctx->renderer_ok) return;
#if MSAA_SAMPLES != 1
	hqs_note_cxform(cxform_slot, cxform);
#if SCN
	scn_note_cxform(cxform_slot, cxform);
#endif
#endif
#if OVER_ON
	over_note_cxform(cxform_slot, cxform);
#endif
#if MSAA_SAMPLES == 1 || HIGH_SCAN
	lqa_note_cxform(cxform_slot, cxform);
#endif
	uint64_t offset = (uint64_t)cxform_slot * 20 * sizeof(float);
	wgpuQueueWriteBuffer(ctx->queue, ctx->cxform_buffer, offset,
	                     cxform, 20 * sizeof(float));
}

// ---------------------------------------------------------------------------
// render_webgpu_update_vertices / render_webgpu_update_colors
// Write interpolated morph data into GPU buffers before the render pass.
// ---------------------------------------------------------------------------
void render_webgpu_update_vertices(WebGPURenderContext* ctx,
	size_t byte_offset, const void* data, size_t byte_size)
{
	if (!ctx->renderer_ok) return;
	g_ext_blind = 1;
	wgpuQueueWriteBuffer(ctx->queue, ctx->vertex_buffer, byte_offset, data, byte_size);
}

void render_webgpu_update_colors(WebGPURenderContext* ctx,
	size_t byte_offset, const void* data, size_t byte_size)
{
	if (!ctx->renderer_ok) return;
	wgpuQueueWriteBuffer(ctx->queue, ctx->color_buffer, byte_offset, data, byte_size);
}

// ---------------------------------------------------------------------------
// Filter support: WGSL shaders, resource creation, blur + composite passes
// ---------------------------------------------------------------------------

// Flash's blur is a BOX blur, not a gaussian: one pass averages a window
// `full_size` texels wide, the two outermost texels carry a fractional weight,
// and the filter's `quality` counts how many times that box runs per axis.
// Weights and the linear-sampling fusion are ported from ruffle
// render/wgpu/shaders/filter/blur.wgsl + render/wgpu/src/filters/blur.rs,
// which follow fgiesen's "fast blurs 2" fractional-box formulation. The C-side
// half of the port is blur_box_kernel() next to render_webgpu_run_blur().
static const char* blur_wgsl =
	"struct Params {\n"
	"  direction: vec2f,\n"     // (1,0) for H, (0,1) for V
	"  pad0: vec2f,\n"
	"  full_size: f32,\n"       // box width in texels; the weights sum to this
	"  m: f32,\n"               // unit-weight texels either side of the centre
	"  pad1: f32,\n"
	"  end_weight: f32,\n"      // fractional weight of the two outermost texels
	"  pad2: vec2f,\n"
	"  strength: f32,\n"
	"  colorize: f32,\n"        // 0=blur, 1=colorize alpha
	"  color: vec4f,\n"         // for colorize
	"  shift: vec2f,\n"         // whole-texel read offset (set_blur_shift)
	"  border: f32,\n"          // 1 = texels outside the layer read as empty
	"  invert: f32,\n"          // 1 = read 1 - texel, 2 = the input is inverted already
	"}\n"
	"@group(0) @binding(0) var in_tex: texture_2d<f32>;\n"
	"@group(0) @binding(1) var in_samp: sampler;\n"
	"@group(0) @binding(2) var<uniform> params: Params;\n"
	"\n"
	"struct VSOut { @builtin(position) pos: vec4f, @location(0) uv: vec2f }\n"
	"\n"
	"@vertex fn vs_main(@builtin(vertex_index) vi: u32) -> VSOut {\n"
	"  var positions = array<vec2f, 6>(\n"
	"    vec2f(-1.0, -1.0), vec2f(1.0, -1.0), vec2f(-1.0, 1.0),\n"
	"    vec2f(-1.0, 1.0), vec2f(1.0, -1.0), vec2f(1.0, 1.0)\n"
	"  );\n"
	"  var uvs = array<vec2f, 6>(\n"
	"    vec2f(0.0, 1.0), vec2f(1.0, 1.0), vec2f(0.0, 0.0),\n"
	"    vec2f(0.0, 0.0), vec2f(1.0, 1.0), vec2f(1.0, 0.0)\n"
	"  );\n"
	"  var out: VSOut;\n"
	"  out.pos = vec4f(positions[vi], 0.0, 1.0);\n"
	"  out.uv = uvs[vi];\n"
	"  return out;\n"
	"}\n"
	"\n"
	// An inverted run is 1 outside the layer (alpha 0 inverted).
	"fn texel(ip: vec2i) -> vec4f {\n"
	"  let dims = vec2i(textureDimensions(in_tex));\n"
	"  let inside = all(ip >= vec2i(0)) && all(ip < dims);\n"
	"  var c = textureLoad(in_tex, clamp(ip, vec2i(0), dims - vec2i(1)), 0);\n"
	"  if (!inside && params.border > 0.5) { c = vec4f(select(0.0, 1.0, params.invert > 1.5)); }\n"
	"  if (params.invert > 0.5 && params.invert < 1.5) { c = vec4f(1.0) - c; }\n"
	"  return c;\n"
	"}\n"
	"\n"
	// One pass of Flash's box blur: floor(sum / size) on whole levels, the
	// model applyFilter runs on the CPU (avm2_bitmap.c fb_axis_pass). Whole
	// texels are loaded: a linear sampler's sub-texel weights have 8 bits and
	// leak into the sum. The 0.0005 takes up float noise under a whole level.
	"@fragment fn fs_main(@location(0) uv: vec2f) -> @location(0) vec4f {\n"
	"  let p = vec2i(floor(uv * vec2f(textureDimensions(in_tex)) + params.shift));\n"
	"  let d = vec2i(params.direction);\n"
	"  var result = vec4f(0.0);\n"
	"  if (params.full_size > 1.0) {\n"
	"    let m = i32(params.m);\n"
	"    for (var t = -m; t <= m; t = t + 1) { result += texel(p + d * t); }\n"
	"    if (params.end_weight > 0.0) {\n"
	"      result += (texel(p - d * (m + 1)) + texel(p + d * (m + 1))) * params.end_weight;\n"
	"    }\n"
	"    result = floor(result / params.full_size * 255.0 + 0.0005) / 255.0;\n"
	"  } else {\n"
	"    result = texel(p);\n"
	"  }\n"
	"  result = clamp(result * params.strength, vec4f(0.0), vec4f(1.0));\n"
	"  if (params.colorize > 0.5) {\n"
	"    let a2 = result.a * params.color.a;\n"
	"    result = vec4f(params.color.rgb * a2, a2);\n"  // pre-multiplied alpha
	"  }\n"
	"  return result;\n"
	"}\n"
	// The usual pass, without the shift, border, inversion or colour.
	"@fragment fn fs_plain(@location(0) uv: vec2f) -> @location(0) vec4f {\n"
	"  let dims = vec2i(textureDimensions(in_tex));\n"
	"  let last = dims - vec2i(1);\n"
	"  let p = vec2i(floor(uv * vec2f(dims)));\n"
	"  let d = vec2i(params.direction);\n"
	"  let m = i32(params.m);\n"
	"  let e = d * (m + 1);\n"
	"  var sum = (textureLoad(in_tex, clamp(p - e, vec2i(0), last), 0)\n"
	"           + textureLoad(in_tex, clamp(p + e, vec2i(0), last), 0)) * params.end_weight;\n"
	"  for (var t = -m; t <= m; t = t + 1) { sum += textureLoad(in_tex, clamp(p + d * t, vec2i(0), last), 0); }\n"
	"  return floor(sum / params.full_size * 255.0 + 0.0005) / 255.0;\n"
	"}\n";

static const char* composite_wgsl =
	HQM_WGSL("1")
	"struct Params {\n"
	"  offset_and_mode: vec4f,\n"  // xy=NDC offset, z=tint_mode (0=passthrough, 1=tint), w=group alpha (0 = none = 1.0)
	"  tint: vec4f,\n"             // RGBA tint color (used when tint_mode > 0.5)
	"}\n"
	"@group(0) @binding(0) var in_tex: texture_2d<f32>;\n"
	"@group(0) @binding(1) var in_samp: sampler;\n"
	"@group(0) @binding(2) var<uniform> params: Params;\n"
	"\n"
	"struct VSOut { @builtin(position) pos: vec4f, @location(0) uv: vec2f }\n"
	"\n"
	"@vertex fn vs_main(@builtin(vertex_index) vi: u32) -> VSOut {\n"
	"  var positions = array<vec2f, 6>(\n"
	"    vec2f(-1.0, -1.0), vec2f(1.0, -1.0), vec2f(-1.0, 1.0),\n"
	"    vec2f(-1.0, 1.0), vec2f(1.0, -1.0), vec2f(1.0, 1.0)\n"
	"  );\n"
	"  var uvs = array<vec2f, 6>(\n"
	"    vec2f(0.0, 1.0), vec2f(1.0, 1.0), vec2f(0.0, 0.0),\n"
	"    vec2f(0.0, 0.0), vec2f(1.0, 1.0), vec2f(1.0, 0.0)\n"
	"  );\n"
	"  var out: VSOut;\n"
	"  out.pos = vec4f(positions[vi] + params.offset_and_mode.xy, 0.0, 1.0);\n"
	"  out.uv = uvs[vi];\n"
	"  return out;\n"
	"}\n"
	"\n"
	"@fragment fn fs_main(@location(0) uv: vec2f) -> @location(0) vec4f {\n"
	"  let ga = select(1.0, params.offset_and_mode.w, params.offset_and_mode.w > 0.0);\n"
	"  let raw = textureSample(in_tex, in_samp, uv);\n"
	// Flash scales a bitmap by a group alpha in 8.8 fixed point, floored: a black
	// clip under BlurFilter(4,4,1) and _alpha = 40 has edge levels 12, 37, 63, 88,
	// 101 = c * 102 >> 8 (visual/filters/empty_child_filter_bounds).
	"  let scaled = floor(floor(raw * 255.0 + 0.5) * floor(ga * 256.0 + 0.01) / 256.0) / 255.0;\n"
	"  let c = select(raw, scaled, ga < 1.0);\n"
	"  let a_tinted = c.a * params.tint.a;\n"
	"  let tinted = vec4f(params.tint.rgb * a_tinted, a_tinted);\n"
	// s27 w2b: z > 1.5 = group ALPHA ROW, a' = clamp(a*ga + tint.a) on the
	// unpremultiplied group (an empty texel stays empty).
	"  let a_row = clamp(raw.a * ga + params.tint.a, 0.0, 1.0);\n"
	"  let rowed = select(vec4f(0.0), raw * (a_row / max(raw.a, 1e-6)), raw.a > 0.0);\n"
	"  return " HQM_CUT("select(select(c, tinted, params.offset_and_mode.z > 0.5), rowed,\n"
	"                params.offset_and_mode.z > 1.5)") ";\n"
	"}\n";

#if MSAA_SAMPLES == 1
// quality=LOW: Flash puts a filtered bitmap on the stage in whole levels,
// src + (dst * (256 - src.a) >> 8), floored. The fixed-function blend rounds
// dst * (255 - src.a) / 255 to nearest, one level high on most non-white
// backgrounds, and no blend factor can floor. So the stage is copied into
// filter_tex_b (free once the filters have run) and the shader blends. Fitted on
// from_shumway/acid/acid-filter (two blurred strips overlap); visual/filters/
// bevel* and glow_with_alpha_strength have a grey and coloured background.
#define LOWQ_STAGE_BLEND_WGSL \
"@group(0) @binding(4) var stage_tex: texture_2d<f32>;\n" \
"fn stage_blend(c: vec4f, p: vec2i) -> vec4f {\n" \
"  let s = vec4u(round(clamp(c, vec4f(0.0), vec4f(1.0)) * 255.0));\n" \
"  if (all(s == vec4u(0u))) { discard; }\n" \
"  let d = vec4u(round(textureLoad(stage_tex, p, 0) * 255.0));\n" \
"  return vec4f(min(s + ((d * (256u - s.a)) >> vec4u(8u)), vec4u(255u))) / 255.0;\n" \
"}\n"

// `c` below is composite_wgsl's: a group alpha or alpha row still applies.
static const char* lowq_composite_wgsl =
	"struct Params { offset_and_mode: vec4f, tint: vec4f }\n"
	"@group(0) @binding(0) var in_tex: texture_2d<f32>;\n"
	"@group(0) @binding(2) var<uniform> params: Params;\n"
	LOWQ_STAGE_BLEND_WGSL
	"@vertex fn vs_main(@builtin(vertex_index) vi: u32) -> @builtin(position) vec4f {\n"
	"  return vec4f(f32((vi << 1u) & 2u) * 2.0 - 1.0, f32(vi & 2u) * 2.0 - 1.0, 0.0, 1.0);\n"
	"}\n"
	"@fragment fn fs_main(@builtin(position) pos: vec4f) -> @location(0) vec4f {\n"
	"  let p = vec2i(pos.xy);\n"
	"  let raw = textureLoad(in_tex, p, 0);\n"
	"  let ga = select(1.0, params.offset_and_mode.w, params.offset_and_mode.w > 0.0);\n"
	"  let a_row = clamp(raw.a * ga + params.tint.a, 0.0, 1.0);\n"
	"  let rowed = select(vec4f(0.0), raw * (a_row / max(raw.a, 1e-6)), raw.a > 0.0);\n"
	"  let scaled = floor(floor(raw * 255.0 + 0.5) * floor(ga * 256.0 + 0.01) / 256.0) / 255.0;\n"
	"  let c = select(select(raw, scaled, ga < 1.0), rowed, params.offset_and_mode.z > 1.5);\n"
	"  return stage_blend(c, p);\n"
	"}\n";
#endif

// Flash's glow/drop-shadow/bevel filters do not simply draw a blurred copy
// behind the object: the SWF filter flag byte carries inner, knockout and
// compositeSource bits that decide how the filter output is combined with the
// UNBLURRED source. This shader is a direct port of ruffle
// render/wgpu/shaders/filter/{glow,bevel}.wgsl, fused into one module with a
// `kind` selector, since we have a single composite pipeline slot.
//
// The blurred texture contributes only its ALPHA; strength and the filter
// colour are applied here (ruffle does the same), which is why
// render_webgpu_run_blur is now called with strength=1/colorize=0 for these
// filter kinds. `src_tex` is the snapshot taken by
// render_webgpu_snapshot_filter_source() before the blur ping-pong ran.
//
// compositeSource=0 is also how the caller asks for "filter output only" when
// it intends to draw the crisp source itself with a normal draw call — the
// over-blend then reproduces the compositeSource=1 formula exactly, so the
// common outer+compositeSource case keeps its MSAA-sharp source.
static const char* compose_wgsl =
	HQM_WGSL("1")
	"struct Params {\n"
	"  color1: vec4f,\n"   // glow colour / bevel highlight (straight alpha in .a)
	"  color2: vec4f,\n"   // bevel shadow
	"  blur_off: vec4f,\n" // xy = UV offset added to the blurred sample
	"  mode: vec4f,\n"     // x=kind (0 glow, 1 bevel), y=variant, z=knockout, w=composite_source
	"  misc: vec4f,\n"     // x=strength
	"}\n"
	"@group(0) @binding(0) var blur_tex: texture_2d<f32>;\n"
	"@group(0) @binding(1) var in_samp: sampler;\n"
	"@group(0) @binding(2) var<uniform> params: Params;\n"
	"@group(0) @binding(3) var src_tex: texture_2d<f32>;\n"
	"\n"
	"struct VSOut { @builtin(position) pos: vec4f, @location(0) uv: vec2f }\n"
	"\n"
	"@vertex fn vs_main(@builtin(vertex_index) vi: u32) -> VSOut {\n"
	"  var positions = array<vec2f, 6>(\n"
	"    vec2f(-1.0, -1.0), vec2f(1.0, -1.0), vec2f(-1.0, 1.0),\n"
	"    vec2f(-1.0, 1.0), vec2f(1.0, -1.0), vec2f(1.0, 1.0)\n"
	"  );\n"
	"  var uvs = array<vec2f, 6>(\n"
	"    vec2f(0.0, 1.0), vec2f(1.0, 1.0), vec2f(0.0, 0.0),\n"
	"    vec2f(0.0, 0.0), vec2f(1.0, 1.0), vec2f(1.0, 0.0)\n"
	"  );\n"
	"  var out: VSOut;\n"
	"  out.pos = vec4f(positions[vi], 0.0, 1.0);\n"
	"  out.uv = uvs[vi];\n"
	"  return out;\n"
	"}\n"
	"\n"
	// The arithmetic is Flash's, on whole 0..255 levels: the model applyFilter
	// runs on the CPU (avm2_bitmap.c fb_alpha_level, fb_glow_amount,
	// fb_glow_composite), which was fitted to Flash Player 32 captures.
	//
	// The blurred alpha at p + off, bilinear at 1/256 px, floored to a level;
	// `outside` is the level past the layer's edge.
	"fn blur_texel(ip: vec2i, outside: f32) -> f32 {\n"
	"  let dims = vec2i(textureDimensions(blur_tex));\n"
	"  if (any(ip < vec2i(0)) || any(ip >= dims)) { return outside; }\n"
	"  return round(textureLoad(blur_tex, ip, 0).a * 255.0);\n"
	"}\n"
	"fn blur_level(p: vec2i, off: vec2f, outside: f32) -> f32 {\n"
	"  let i = floor(off);\n"
	"  let t = off - i;\n"
	"  let q = p + vec2i(i);\n"
	"  if (all(t == vec2f(0.0))) { return blur_texel(q, outside); }\n"
	"  let a = blur_texel(q, outside); let b = blur_texel(q + vec2i(1, 0), outside);\n"
	"  let c = blur_texel(q + vec2i(0, 1), outside); let d = blur_texel(q + vec2i(1, 1), outside);\n"
	"  return floor((a * (1.0 - t.x) + b * t.x) * (1.0 - t.y) + (c * (1.0 - t.x) + d * t.x) * t.y + 0.00001);\n"
	"}\n"
	// avm2_bitmap.c FLASH_PREMUL_FACTOR: Flash's 16.16 factors to un-premultiply.
	"var<private> UNMUL: array<u32, 256> = array<u32, 256>(\n"
	"0,16678912,8339456,5559638,4169728,3335783,2779819,2386603,2086230,1855488,1667892,1518251,1391151,1285234,1193302,1111928,\n"
	"1043895,981113,927744,879275,834621,795535,759126,726358,695839,668183,642538,618737,596651,576171,555964,538706,\n"
	"522104,506319,490557,477321,464038,451353,439544,428244,417582,407500,397768,388535,379630,371117,363179,355235,\n"
	"348050,340965,334052,327038,321269,315077,309159,303586,298189,293092,287981,283080,278251,273892,269268,265179,\n"
	"261087,256971,253160,249322,245508,242164,238575,235245,231859,228848,225785,222712,219616,216827,213985,211432,\n"
	"208835,206075,203750,201196,198895,196223,194301,191987,189686,187636,185559,183426,181453,179444,177638,175855,\n"
	"174054,171948,170489,168695,166889,165365,163519,162045,160508,158970,157429,156150,154610,153081,151803,150511,\n"
	"148986,147709,146420,145116,143868,142586,141545,140277,139194,137957,136954,135676,134652,133621,132604,131577,\n"
	"130552,129527,128508,127476,126451,125432,124670,123645,122818,121847,121082,120060,119288,118263,117502,116720,\n"
	"115967,115195,114424,113655,112893,112125,111356,110563,109811,109048,108287,107766,107004,106236,105724,104953,\n"
	"104434,103676,102904,102375,101879,101119,100604,99834,99321,98813,98112,97533,97019,96509,95994,95486,\n"
	"94713,94185,93689,93179,92667,92149,91643,91129,90621,90068,89597,89342,88829,88318,87804,87294,\n"
	"87034,86523,85994,85499,85245,84732,84222,83956,83450,82937,82685,82173,81840,81405,80889,80638,\n"
	"80127,79862,79354,79103,78590,78332,78077,77565,77308,76795,76541,76284,75766,75518,75262,74748,\n"
	"74493,74238,73691,73470,73214,72959,72447,72189,71935,71671,71166,70911,70651,70399,70140,69886,\n"
	"69615,69116,68861,68603,68350,68093,67839,67576,67326,67070,66813,66556,66302,66046,65791,65408);\n"
	// (x a + 127) / 255; the multiply and shift equal that division below 65,536.
	"fn mul8(x: vec4u, a: u32) -> vec4u { return ((x * a + 127u) * 32897u) >> vec4u(23u); }\n"
	"\n"
	// The premultiplied filter colour at p, before it meets the source.
	"fn effect(p: vec2i, dims: vec2f, inner: bool) -> vec4u {\n"
	"  let off = round(params.blur_off.xy * dims * 256.0) / 256.0;\n"
	"  let bevel = params.mode.x > 0.5;\n"
	// An inner glow's blur ran on the inverted alpha.
	"  let l = blur_level(p, off, select(0.0, 255.0, inner && !bevel));\n"
	"  var level = l;\n"
	"  var color = params.color1;\n"
	// The bevel is the difference of the blurred alpha either side of the
	// light's direction: positive lights, negative shades.
	"  if (bevel) {\n"
	"    level = l - blur_level(p, -off, 0.0);\n"
	"    if (level < 0.0) { color = params.color2; level = -level; }\n"
	"  }\n"
	"  let cc = vec4u(round(clamp(color, vec4f(0.0), vec4f(1.0)) * 255.0));\n"
	"  let amount = u32(floor(min(level * params.misc.x + 0.0001, 255.0)));\n"
	// The colour is premultiplied by its own alpha first, then scaled.
	"  return mul8(mul8(vec4u(cc.rgb, 255u), cc.a), amount);\n"
	"}\n"
	"fn compose_main(uv: vec2f) -> vec4f {\n"
	"  let knockout = params.mode.z > 0.5;\n"
	"  let composite_source = params.mode.w > 0.5;\n"
	"  let dims = vec2f(textureDimensions(blur_tex));\n"
	"  let p = vec2i(floor(uv * dims));\n"
	"  let d = vec4u(round(textureLoad(src_tex, p, 0) * 255.0));\n"
	"  let inner = params.mode.y > 0.5 && params.mode.y < 1.5;\n"
	"  let full = params.mode.y > 1.5;\n"
	"  var o = effect(p, dims, inner);\n"
	"  if (full) {\n"
	"    if (!knockout && composite_source) { o += (d * (256u - o.a)) >> vec4u(8u); }\n"
	"  } else if (inner) {\n"
	"    o = mul8(o, d.a);\n"
	"  } else if (knockout) {\n"
	"    o = mul8(o, 255u - d.a);\n"
	"  } else if (composite_source) {\n"
	"    o = ((o * (256u - d.a)) >> vec4u(8u)) + d;\n"
	"  }\n"
	"  return vec4f(min(o, vec4u(255u))) / 255.0;\n"
	"}\n"
	// An inner filter over its source: source-atop, on the straight colour. It has its
	// own entry points, because UNMUL is initialised for every pixel of a shader that
	// names it (a fifth of a filter-heavy frame on a software renderer).
	"fn compose_atop(uv: vec2f) -> vec4f {\n"
	"  let dims = vec2f(textureDimensions(blur_tex));\n"
	"  let p = vec2i(floor(uv * dims));\n"
	"  let d = vec4u(round(textureLoad(src_tex, p, 0) * 255.0));\n"
	"  if (d.a == 0u) { return vec4f(0.0); }\n"
	"  let o = effect(p, dims, true);\n"
	"  let sc = min((d * UNMUL[d.a] + 32768u) >> vec4u(16u), vec4u(255u));\n"
	"  let v = min((o * 256u + sc * (256u - o.a)) >> vec4u(8u), vec4u(255u));\n"
	"  return vec4f(vec4u(mul8(v, d.a).rgb, d.a)) / 255.0;\n"
	"}\n"
	"@fragment fn fs_main(@location(0) uv: vec2f) -> @location(0) vec4f { return " HQM_CUT("compose_main(uv)") "; }\n"
	"@fragment fn fs_atop(@location(0) uv: vec2f) -> @location(0) vec4f { return " HQM_CUT("compose_atop(uv)") "; }\n"
#if MSAA_SAMPLES == 1
	LOWQ_STAGE_BLEND_WGSL
	"@fragment fn fs_main_stage(@location(0) uv: vec2f, @builtin(position) pos: vec4f) -> @location(0) vec4f {\n"
	"  return stage_blend(compose_main(uv), vec2i(pos.xy));\n"
	"}\n"
	"@fragment fn fs_atop_stage(@location(0) uv: vec2f, @builtin(position) pos: vec4f) -> @location(0) vec4f {\n"
	"  return stage_blend(compose_atop(uv), vec2i(pos.xy));\n"
	"}\n"
#endif
	;


// --- Filter uniform ring ---
// See the `filter_uniform_ring` comment in render_webgpu.h: a uniform buffer
// that is re-written between draws of the SAME frame does not work, because
// wgpuQueueWriteBuffer is ordered against Submit rather than against the
// commands already on the encoder. Every filter draw takes its own slot.
//
// This was the mechanism behind three separate wrong renders: the blur's H
// pass ran with the V pass's direction/kernel (so every blur was one-axis),
// a bevel's shadow composite ran with the highlight's tint, and every filter
// composition in a frame ran with the last object's inner/knockout flags.
#define FILTER_UNIFORM_SLOT   256u   // >= minUniformBufferOffsetAlignment
// A filtered object uses 2*quality blur slots + 1 composition slot, so 1024
// slots covers ~145 filtered objects in a single frame. Beyond that the ring
// wraps and the aliasing returns; no test in the corpus comes close.
#define FILTER_UNIFORM_SLOTS  1024u  // 256 KB

static u32 filter_uniform_push(WebGPURenderContext* ctx, const void* data, size_t size)
{
	u32 offset = ctx->filter_uniform_cursor * FILTER_UNIFORM_SLOT;
	ctx->filter_uniform_cursor = (ctx->filter_uniform_cursor + 1) % FILTER_UNIFORM_SLOTS;
	wgpuQueueWriteBuffer(ctx->queue, ctx->filter_uniform_ring, offset, data, size);
	return offset;
}

void render_webgpu_ensure_filter_resources(WebGPURenderContext* ctx)
{
	if (!ctx->renderer_ok) return;
	if (ctx->filter_resources_created) return;
	ctx->filter_resources_created = 1;

	// --- Filter textures (non-MSAA, RGBA8) ---
	WGPUTextureDescriptor ftex_desc = {0};
	ftex_desc.label = WGPU_LABEL("filter_tex_a");
	ftex_desc.dimension = WGPUTextureDimension_2D;
	ftex_desc.size = (WGPUExtent3D){(u32)ctx->width, (u32)ctx->height, 1};
	ftex_desc.format = ctx->surface_format;
	ftex_desc.mipLevelCount = 1;
	ftex_desc.sampleCount = 1;
	// CopyDst so filter_tex_b can receive the backdrop snapshot the complex blend
	// shaders sample (render_webgpu_capture_backdrop); CopySrc so filter_tex_a
	// can be snapshotted into filter_src_tex before the blur overwrites it.
	ftex_desc.usage = WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_TextureBinding
	                | WGPUTextureUsage_CopyDst | WGPUTextureUsage_CopySrc;
	ctx->filter_tex_a = wgpuDeviceCreateTexture(ctx->device, &ftex_desc);
	ftex_desc.label = WGPU_LABEL("filter_tex_b");
	ctx->filter_tex_b = wgpuDeviceCreateTexture(ctx->device, &ftex_desc);
	// The unblurred source the composition shader needs as `dest`.
	ftex_desc.label = WGPU_LABEL("filter_src");
	ftex_desc.usage = WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
	ctx->filter_src_tex = wgpuDeviceCreateTexture(ctx->device, &ftex_desc);

	WGPUTextureViewDescriptor fview_desc = {0};
	fview_desc.mipLevelCount = 1;
	fview_desc.arrayLayerCount = 1;
	ctx->filter_view_a = wgpuTextureCreateView(ctx->filter_tex_a, &fview_desc);
	ctx->filter_view_b = wgpuTextureCreateView(ctx->filter_tex_b, &fview_desc);
	ctx->filter_src_view = wgpuTextureCreateView(ctx->filter_src_tex, &fview_desc);

	// --- Separate MSAA texture for offscreen rendering ---
	{
		WGPUTextureDescriptor msaa_desc = {0};
		msaa_desc.label = WGPU_LABEL("filter_msaa");
		msaa_desc.dimension = WGPUTextureDimension_2D;
		msaa_desc.size = (WGPUExtent3D){(u32)ctx->width, (u32)ctx->height, 1};
		msaa_desc.format = ctx->surface_format;
		msaa_desc.mipLevelCount = 1;
		msaa_desc.sampleCount = MSAA_SAMPLES;
		msaa_desc.usage = WGPUTextureUsage_RenderAttachment;
		ctx->filter_msaa_texture = wgpuDeviceCreateTexture(ctx->device, &msaa_desc);
		ctx->filter_msaa_view = wgpuTextureCreateView(ctx->filter_msaa_texture, NULL);
	}

	// --- Filter sampler ---
	WGPUSamplerDescriptor samp_desc = {0};
	samp_desc.label = WGPU_LABEL("filter_sampler");
	samp_desc.addressModeU = WGPUAddressMode_ClampToEdge;
	samp_desc.addressModeV = WGPUAddressMode_ClampToEdge;
	samp_desc.magFilter = WGPUFilterMode_Linear;
	samp_desc.minFilter = WGPUFilterMode_Linear;
	samp_desc.maxAnisotropy = 1;
	ctx->filter_sampler = wgpuDeviceCreateSampler(ctx->device, &samp_desc);

	// --- Filter uniform ring (blur params, composite params, compose params) ---
	{
		WGPUBufferDescriptor buf_desc = {0};
		buf_desc.label = WGPU_LABEL("filter_uniform_ring");
		buf_desc.size = (u64)FILTER_UNIFORM_SLOT * FILTER_UNIFORM_SLOTS;
		buf_desc.usage = WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst;
		ctx->filter_uniform_ring = wgpuDeviceCreateBuffer(ctx->device, &buf_desc);
		up_register(ctx->filter_uniform_ring, NULL, 0, (size_t) FILTER_UNIFORM_SLOT * FILTER_UNIFORM_SLOTS, 8);
		ctx->filter_uniform_cursor = 0;
	}

	// --- Blur pipeline ---
	{
		WGPUBindGroupLayoutEntry entries[3] = {0};
		entries[0].binding = 0;
		entries[0].visibility = WGPUShaderStage_Fragment;
		entries[0].texture.sampleType = WGPUTextureSampleType_Float;
		entries[0].texture.viewDimension = WGPUTextureViewDimension_2D;
		entries[1].binding = 1;
		entries[1].visibility = WGPUShaderStage_Fragment;
		entries[1].sampler.type = WGPUSamplerBindingType_Filtering;
		entries[2].binding = 2;
		entries[2].visibility = WGPUShaderStage_Fragment;
		entries[2].buffer.type = WGPUBufferBindingType_Uniform;
		entries[2].buffer.minBindingSize = 80;

		WGPUBindGroupLayoutDescriptor bgl_desc = {0};
		bgl_desc.entryCount = 3;
		bgl_desc.entries = entries;
		ctx->blur_bgl = wgpuDeviceCreateBindGroupLayout(ctx->device, &bgl_desc);

		WGPUPipelineLayoutDescriptor pl_desc = {0};
		pl_desc.bindGroupLayoutCount = 1;
		pl_desc.bindGroupLayouts = &ctx->blur_bgl;
		ctx->blur_pipeline_layout = wgpuDeviceCreatePipelineLayout(ctx->device, &pl_desc);

		WGPUShaderModule blur_sm = create_shader(ctx->device, blur_wgsl, "blur_shader");

		WGPUColorTargetState ct = {0};
		ct.format = ctx->surface_format;
		ct.writeMask = WGPUColorWriteMask_All;
		// Pre-multiplied alpha blending for blur output
		WGPUBlendState blend = {0};
		blend.color.srcFactor = WGPUBlendFactor_One;
		blend.color.dstFactor = WGPUBlendFactor_Zero;
		blend.color.operation = WGPUBlendOperation_Add;
		blend.alpha.srcFactor = WGPUBlendFactor_One;
		blend.alpha.dstFactor = WGPUBlendFactor_Zero;
		blend.alpha.operation = WGPUBlendOperation_Add;
		ct.blend = &blend;

		WGPUFragmentState fs = {0};
		fs.module = blur_sm;
		fs.entryPoint = WGPU_LABEL("fs_main");
		fs.targetCount = 1;
		fs.targets = &ct;

		WGPURenderPipelineDescriptor rpd = {0};
		rpd.label = WGPU_LABEL("blur_pipeline");
		rpd.layout = ctx->blur_pipeline_layout;
		rpd.vertex.module = blur_sm;
		rpd.vertex.entryPoint = WGPU_LABEL("vs_main");
		rpd.fragment = &fs;
		rpd.primitive.topology = WGPUPrimitiveTopology_TriangleList;
		rpd.multisample.count = 1;
		rpd.multisample.mask = 0xFFFFFFFF;
		ctx->blur_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rpd);
		fs.entryPoint = WGPU_LABEL("fs_plain");
		ctx->blur_plain_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rpd);
		wgpuShaderModuleRelease(blur_sm);
	}

	// --- Composite pipeline (draws into MSAA 4x main pass) ---
	{
		WGPUBindGroupLayoutEntry entries[3] = {0};
		entries[0].binding = 0;
		entries[0].visibility = WGPUShaderStage_Fragment;
		entries[0].texture.sampleType = WGPUTextureSampleType_Float;
		entries[0].texture.viewDimension = WGPUTextureViewDimension_2D;
		entries[1].binding = 1;
		entries[1].visibility = WGPUShaderStage_Fragment;
		entries[1].sampler.type = WGPUSamplerBindingType_Filtering;
		entries[2].binding = 2;
		entries[2].visibility = WGPUShaderStage_Vertex | WGPUShaderStage_Fragment;
		entries[2].buffer.type = WGPUBufferBindingType_Uniform;
		entries[2].buffer.minBindingSize = 32;

		WGPUBindGroupLayoutDescriptor bgl_desc = {0};
		bgl_desc.entryCount = 3;
		bgl_desc.entries = entries;
		ctx->composite_bgl = wgpuDeviceCreateBindGroupLayout(ctx->device, &bgl_desc);

		WGPUPipelineLayoutDescriptor pl_desc = {0};
		WGPUBindGroupLayout bgls[2] = { ctx->composite_bgl, hqm_bgl };
		pl_desc.bindGroupLayoutCount = HQM_LAYOUTS;
		pl_desc.bindGroupLayouts = bgls;
		ctx->composite_pipeline_layout = wgpuDeviceCreatePipelineLayout(ctx->device, &pl_desc);

		WGPUShaderModule comp_sm = create_shader(ctx->device, composite_wgsl, "composite_shader");

		WGPUColorTargetState ct = {0};
		ct.format = ctx->surface_format;
		ct.writeMask = WGPUColorWriteMask_All;
		// Pre-multiplied alpha blending (over operator)
		WGPUBlendState blend = {0};
		blend.color.srcFactor = WGPUBlendFactor_One;
		blend.color.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
		blend.color.operation = WGPUBlendOperation_Add;
		blend.alpha.srcFactor = WGPUBlendFactor_One;
		blend.alpha.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
		blend.alpha.operation = WGPUBlendOperation_Add;
		ct.blend = &blend;

		WGPUFragmentState fs = {0};
		fs.module = comp_sm;
		fs.entryPoint = WGPU_LABEL("fs_main");
		fs.targetCount = 1;
		fs.targets = &ct;

		// Depth-stencil: test stencil (so clip masks work) but don't write
		WGPUDepthStencilState ds = {0};
		ds.format = WGPUTextureFormat_Depth24PlusStencil8;
		ds.depthWriteEnabled = 0;
		ds.depthCompare = WGPUCompareFunction_Always;
		ds.stencilFront.compare = WGPUCompareFunction_Equal;
		ds.stencilFront.failOp = WGPUStencilOperation_Keep;
		ds.stencilFront.depthFailOp = WGPUStencilOperation_Keep;
		ds.stencilFront.passOp = WGPUStencilOperation_Keep;
		ds.stencilBack = ds.stencilFront;
		ds.stencilReadMask = 0xFF;
		ds.stencilWriteMask = 0x00;

		WGPURenderPipelineDescriptor rpd = {0};
		rpd.label = WGPU_LABEL("composite_pipeline");
		rpd.layout = ctx->composite_pipeline_layout;
		rpd.vertex.module = comp_sm;
		rpd.vertex.entryPoint = WGPU_LABEL("vs_main");
		rpd.fragment = &fs;
		rpd.primitive.topology = WGPUPrimitiveTopology_TriangleList;
		rpd.multisample.count = MSAA_SAMPLES;
		rpd.multisample.mask = 0xFFFFFFFF;
		rpd.depthStencil = &ds;
		ctx->composite_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rpd);
		wgpuShaderModuleRelease(comp_sm);
	}

	// --- Filter composition pipeline (inner / knockout / compositeSource) ---
	// Same target, blend and stencil configuration as composite_pipeline; the
	// only structural difference is the 4th binding (the source snapshot).
	{
		WGPUBindGroupLayoutEntry entries[4] = {0};
		entries[0].binding = 0;
		entries[0].visibility = WGPUShaderStage_Fragment;
		entries[0].texture.sampleType = WGPUTextureSampleType_Float;
		entries[0].texture.viewDimension = WGPUTextureViewDimension_2D;
		entries[1].binding = 1;
		entries[1].visibility = WGPUShaderStage_Fragment;
		entries[1].sampler.type = WGPUSamplerBindingType_Filtering;
		entries[2].binding = 2;
		entries[2].visibility = WGPUShaderStage_Fragment;
		entries[2].buffer.type = WGPUBufferBindingType_Uniform;
		entries[2].buffer.minBindingSize = 80;
		entries[3].binding = 3;
		entries[3].visibility = WGPUShaderStage_Fragment;
		entries[3].texture.sampleType = WGPUTextureSampleType_Float;
		entries[3].texture.viewDimension = WGPUTextureViewDimension_2D;

		WGPUBindGroupLayoutDescriptor bgl_desc = {0};
		bgl_desc.entryCount = 4;
		bgl_desc.entries = entries;
		ctx->compose_bgl = wgpuDeviceCreateBindGroupLayout(ctx->device, &bgl_desc);

		WGPUPipelineLayoutDescriptor pl_desc = {0};
		WGPUBindGroupLayout bgls[2] = { ctx->compose_bgl, hqm_bgl };
		pl_desc.bindGroupLayoutCount = HQM_LAYOUTS;
		pl_desc.bindGroupLayouts = bgls;
		ctx->compose_pipeline_layout = wgpuDeviceCreatePipelineLayout(ctx->device, &pl_desc);

		WGPUShaderModule sm = create_shader(ctx->device, compose_wgsl, "compose_shader");

		WGPUColorTargetState ct = {0};
		ct.format = ctx->surface_format;
		ct.writeMask = WGPUColorWriteMask_All;
		WGPUBlendState blend = {0};
		blend.color.srcFactor = WGPUBlendFactor_One;
		blend.color.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
		blend.color.operation = WGPUBlendOperation_Add;
		blend.alpha.srcFactor = WGPUBlendFactor_One;
		blend.alpha.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
		blend.alpha.operation = WGPUBlendOperation_Add;
		ct.blend = &blend;

		WGPUFragmentState fs = {0};
		fs.module = sm;
		fs.entryPoint = WGPU_LABEL("fs_main");
		fs.targetCount = 1;
		fs.targets = &ct;

		WGPUDepthStencilState ds = {0};
		ds.format = WGPUTextureFormat_Depth24PlusStencil8;
		ds.depthWriteEnabled = 0;
		ds.depthCompare = WGPUCompareFunction_Always;
		ds.stencilFront.compare = WGPUCompareFunction_Equal;
		ds.stencilFront.failOp = WGPUStencilOperation_Keep;
		ds.stencilFront.depthFailOp = WGPUStencilOperation_Keep;
		ds.stencilFront.passOp = WGPUStencilOperation_Keep;
		ds.stencilBack = ds.stencilFront;
		ds.stencilReadMask = 0xFF;
		ds.stencilWriteMask = 0x00;

		WGPURenderPipelineDescriptor rpd = {0};
		rpd.label = WGPU_LABEL("compose_pipeline");
		rpd.layout = ctx->compose_pipeline_layout;
		rpd.vertex.module = sm;
		rpd.vertex.entryPoint = WGPU_LABEL("vs_main");
		rpd.fragment = &fs;
		rpd.primitive.topology = WGPUPrimitiveTopology_TriangleList;
		rpd.multisample.count = MSAA_SAMPLES;
		rpd.multisample.mask = 0xFFFFFFFF;
		rpd.depthStencil = &ds;
		ctx->compose_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rpd);
		fs.entryPoint = WGPU_LABEL("fs_atop");
		ctx->compose_atop_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rpd);
		fs.entryPoint = WGPU_LABEL("fs_main");
		// Twin for composing INTO filter_tex_b (a non-final filter of a chain;
		// render_webgpu_compose_filter_to_layer). Sample count 1 and no
		// depth-stencil are deliberate, not a stand-in for MSAA_SAMPLES: the
		// target is the single-sample, stencil-less filter texture. Every
		// pipeline that draws into an MSAA target keeps MSAA_SAMPLES.
		rpd.label = WGPU_LABEL("compose_layer_pipeline");
		rpd.multisample.count = 1;
		rpd.depthStencil = NULL;
		ctx->compose_layer_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rpd);
		fs.entryPoint = WGPU_LABEL("fs_atop");
		ctx->compose_atop_layer_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rpd);
		fs.entryPoint = WGPU_LABEL("fs_main");
		rpd.multisample.count = MSAA_SAMPLES;
		rpd.depthStencil = &ds;
		wgpuShaderModuleRelease(sm);
#if MSAA_SAMPLES == 1
		// The same bindings and the stage's copy at 4.
		{
			WGPUBindGroupLayoutEntry le[5];
			memcpy(le, entries, 4 * sizeof(le[0]));
			le[4] = le[3];
			le[4].binding = 4;
			WGPUBindGroupLayoutDescriptor ld = {0};
			ld.entryCount = 5;
			ld.entries = le;
			ctx->lowq_stage_bgl = wgpuDeviceCreateBindGroupLayout(ctx->device, &ld);
			WGPUPipelineLayoutDescriptor pd = {0};
			pd.bindGroupLayoutCount = 1;
			pd.bindGroupLayouts = &ctx->lowq_stage_bgl;
			WGPUPipelineLayout layout = wgpuDeviceCreatePipelineLayout(ctx->device, &pd);
			WGPUShaderModule cs = create_shader(ctx->device, lowq_composite_wgsl, "lowq_composite_shader");
			WGPUShaderModule ms = create_shader(ctx->device, compose_wgsl, "compose_shader");
			rpd.layout = layout;
			ct.blend = NULL;
			rpd.label = WGPU_LABEL("lowq_composite_pipeline");
			rpd.vertex.module = fs.module = cs;
			ctx->lowq_composite_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rpd);
			rpd.label = WGPU_LABEL("lowq_compose_pipeline");
			rpd.vertex.module = fs.module = ms;
			fs.entryPoint = WGPU_LABEL("fs_main_stage");
			ctx->lowq_compose_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rpd);
			fs.entryPoint = WGPU_LABEL("fs_atop_stage");
			ctx->lowq_compose_atop_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rpd);
			fs.entryPoint = WGPU_LABEL("fs_main");
			ct.blend = &blend;
			rpd.layout = ctx->compose_pipeline_layout;
			wgpuShaderModuleRelease(cs);
			wgpuShaderModuleRelease(ms);
			wgpuPipelineLayoutRelease(layout);
		}
#endif

		// --- Alpha-mask composite (s17 P3) -------------------------------
		// Ruffle's SECOND masking mechanism. display_object.rs::get_render_mask
		// picks RenderMask::Alpha over RenderMask::Stencil when the maskee AND
		// the masker are BOTH bitmap-cached, and apply_standard_mask_and_scroll
		// then renders the two into separate command lists and calls
		// commands.render_alpha_mask(maskee, mask) instead of pushing a stencil.
		// The wgpu backend draws each into its own texture and multiplies the
		// maskee by the mask's ALPHA — so a semi-transparent masker produces a
		// semi-transparent result, which a binary stencil can never express.
		//
		// Same pipeline layout, blend and stencil state as compose_pipeline;
		// binding 0 is the maskee layer, binding 3 the mask layer, and the
		// uniform at binding 2 is unused (the layout still requires it to be
		// bound). Both layers are premultiplied, so scaling all four channels
		// by the mask's alpha keeps the result premultiplied and the ordinary
		// One / OneMinusSrcAlpha over-blend below is correct.
		static const char* alpha_mask_wgsl =
			HQM_WGSL("1")
			"@group(0) @binding(0) var maskee_tex: texture_2d<f32>;\n"
			"@group(0) @binding(1) var in_samp: sampler;\n"
			"@group(0) @binding(3) var mask_tex: texture_2d<f32>;\n"
			"@group(0) @binding(2) var<uniform> mask_row: vec4f;\n"
			"struct VSOut { @builtin(position) pos: vec4f, @location(0) uv: vec2f }\n"
			"@vertex fn vs_main(@builtin(vertex_index) vi: u32) -> VSOut {\n"
			"  var positions = array<vec2f, 6>(\n"
			"    vec2f(-1.0, -1.0), vec2f(1.0, -1.0), vec2f(-1.0, 1.0),\n"
			"    vec2f(-1.0, 1.0), vec2f(1.0, -1.0), vec2f(1.0, 1.0)\n"
			"  );\n"
			"  var uvs = array<vec2f, 6>(\n"
			"    vec2f(0.0, 1.0), vec2f(1.0, 1.0), vec2f(0.0, 0.0),\n"
			"    vec2f(0.0, 0.0), vec2f(1.0, 1.0), vec2f(1.0, 0.0)\n"
			"  );\n"
			"  var out: VSOut;\n"
			"  out.pos = vec4f(positions[vi], 0.0, 1.0);\n"
			"  out.uv = uvs[vi];\n"
			"  return out;\n"
			"}\n"
			"@fragment fn fs_main(@location(0) uv: vec2f) -> @location(0) vec4f {\n"
			"  let c = textureSample(maskee_tex, in_samp, uv);\n"
			"  let m = textureSample(mask_tex, in_samp, uv);\n"
			"  let a8 = clamp(floor(round(m.a * 255.0) * mask_row.x + mask_row.y * 255.0), 0.0, 255.0);\n"
			"  return " HQM_CUT("floor(round(c * 255.0) * a8 / 256.0) / 255.0") ";\n"
			"}\n";

		WGPUShaderModule am_sm = create_shader(ctx->device, alpha_mask_wgsl,
		                                       "alpha_mask_shader");
		WGPUFragmentState am_fs = fs;
		am_fs.module = am_sm;
		rpd.label = WGPU_LABEL("alpha_mask_pipeline");
		rpd.vertex.module = am_sm;
		rpd.fragment = &am_fs;
		ctx->alpha_mask_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rpd);
		wgpuShaderModuleRelease(am_sm);
	}
}

// ---------------------------------------------------------------------------
// Blend-mode LAYER compositing
// ---------------------------------------------------------------------------
// Flash does NOT blend each of an object's draw calls against the live backdrop.
// It renders the object's whole subtree into a transparent layer and composites
// that layer against the backdrop exactly once (ruffle
// render/wgpu/src/surface/commands.rs:679-790). Doing it per draw makes an
// object's own overlapping sub-shapes blend with themselves — that was the
// blown-out overlap inside the wordmark in visual/blend_modes/add.
//
// Three of the fourteen modes composite with fixed hardware blend factors
// ("trivial", ruffle render/wgpu/src/blend.rs:76-105); seven need a shader that
// samples BOTH the layer and the backdrop ("complex",
// render/wgpu/shaders/blend/*.wgsl). Alpha (11) and Erase (12) are handled by
// the caller: with no Layer above them Flash ignores the object entirely
// (surface.rs:239-244), and we have no layer groups yet, so that is always true.
// Layer (2) itself still falls through to normal.
//
// The layer texture is filter_tex_a, which begin_offscreen_pass clears to
// (0,0,0,0) and draws into with SrcAlpha/OneMinusSrcAlpha — so it comes out
// PREMULTIPLIED, exactly ruffle's layer surface.

// SCREEN cuts to a whole level, the blend unit rounds: exact blending uses the shader,
// a run without it keeps the blend unit, which needs no copy of the backdrop.
#define SCREEN_SHADER exact_blend_on()
#define LAYER_SHADER (MSAA_SAMPLES == 1 || exact_blend_on())   // LAYER, for the same reason
#define BLEND_TEXT 15   // not a mode of Flash: render_webgpu_end_text_layer
static int blend_mode_is_trivial_layer(u8 m)
{
	return (m == 2 && !LAYER_SHADER) || (m == 4 && !SCREEN_SHADER) || m == 8 || m == 9;
}
static int blend_mode_is_complex(u8 m)
{
	if (m == 2) return LAYER_SHADER;
	if (m == 4) return SCREEN_SHADER;
	return m == 3 || m == 5 || m == 6 || m == 7 || m == 10 || m == 13 || m == 14 || m == BLEND_TEXT;
}

int render_webgpu_blend_mode_is_layered(WebGPURenderContext* ctx, u8 blend_mode)
{
	if (!ctx->renderer_ok) return 0;
	// Nested layers would need a texture pool; an inner blend object falls back to
	// the legacy per-draw pipeline rather than clobbering the outer layer.
	if (ctx->offscreen_depth > 0) return 0;
	if (blend_mode_is_trivial_layer(blend_mode)) return 1;
	// A complex blend samples the backdrop, so the resolved main colour target has
	// to be copyable. It always is headless; in the browser it depends on the
	// surface configuration.
	// LAYER (LOW's fs_layer) falls back to fixed-function blending without it.
	if (blend_mode_is_complex(blend_mode)) return blend_mode == 2 || ctx->main_color_texture != NULL;
	return 0;
}

// Fragment stage of the seven complex blends, ported from ruffle
// render/wgpu/shaders/blend/{multiply,lighten,darken,difference,invert,overlay,
// hardlight}.wgsl. Both inputs are premultiplied; `s`/`d` are the
// un-premultiplied colours the Flash blend function is defined on.
//
// `discard` where the layer is empty is what lets these run with NO hardware
// blending (ruffle's BlendState::REPLACE) without erasing the frame outside the
// object. dst.a == 0 returns src, which is exactly the limit of compose() there
// and avoids 0/0 in dst.rgb/dst.a.
static const char* blend_shader_wgsl_head =
	HQM_WGSL("1")
	"@group(0) @binding(0) var parent_tex: texture_2d<f32>;\n"
	"@group(0) @binding(1) var current_tex: texture_2d<f32>;\n"
	"@group(0) @binding(2) var tex_samp: sampler;\n"
	// s27 w2b: the group alpha row (composite_wgsl's layout: offset_and_mode.w =
	// m (0 = 1), .z > 1.5 = with offset tint.a). All zero = untouched.
	"struct GroupParams { offset_and_mode: vec4f, tint: vec4f }\n"
	"@group(0) @binding(3) var<uniform> gparams: GroupParams;\n"
	// The layer in whole levels with that row applied, cut: a multiplier alone scales
	// the premultiplied levels, an offset goes through the plain colour (Flash Player 32,
	// regression/group_alpha_multiply: 255 at 50 % is 127).
	"fn group_row(raw: vec4f) -> vec4i {\n"
	"  let c = round(raw * 255.0);\n"
	"  let ga = select(1.0, gparams.offset_and_mode.w, gparams.offset_and_mode.w > 0.0);\n"
	"  if (gparams.offset_and_mode.z < 1.5 || c.a == 0.0) { return vec4i(floor(c * ga + 0.004)); }\n"
	"  let a = clamp(floor(c.a * ga + gparams.tint.a * 255.0 + 0.004), 0.0, 255.0);\n"
	"  return vec4i(vec4f(floor(round(c.rgb * 255.0 / c.a) * a / 255.0 + 0.004), a));\n"
	"}\n"
	// The same for an alpha that only cuts: of a child in ALPHA or ERASE, which may count more
	// than once. `k` of 255 is how much of the pixel it covers; the offset is as much of itself, and nothing where it is clear.
	"fn group_alpha(a: f32, k: f32) -> f32 {\n"
	"  let ga = select(1.0, gparams.offset_and_mode.w, gparams.offset_and_mode.w > 0.0);\n"
	"  let o = select(gparams.tint.a, 0.0, gparams.offset_and_mode.z < 1.5 || a <= 0.0);\n"
	"  return clamp(floor(a * ga + o * k + 0.004), 0.0, 255.0);\n"
	"}\n"
	"\n"
	"struct VSOut { @builtin(position) pos: vec4f, @location(0) uv: vec2f }\n"
	"\n"
	"@vertex fn vs_main(@builtin(vertex_index) vi: u32) -> VSOut {\n"
	"  var positions = array<vec2f, 6>(\n"
	"    vec2f(-1.0, -1.0), vec2f(1.0, -1.0), vec2f(-1.0, 1.0),\n"
	"    vec2f(-1.0, 1.0), vec2f(1.0, -1.0), vec2f(1.0, 1.0)\n"
	"  );\n"
	"  var uvs = array<vec2f, 6>(\n"
	"    vec2f(0.0, 1.0), vec2f(1.0, 1.0), vec2f(0.0, 0.0),\n"
	"    vec2f(0.0, 0.0), vec2f(1.0, 1.0), vec2f(1.0, 0.0)\n"
	"  );\n"
	"  var out: VSOut;\n"
	"  out.pos = vec4f(positions[vi], 0.0, 1.0);\n"
	"  out.uv = uvs[vi];\n"
	"  return out;\n"
	"}\n"
	"\n"
	// Flash Player 32 works on whole premultiplied levels, over one common divisor,
	// and cuts: (s * (255 - da) + d * (255 - sa) + t) / 255, where t stands for
	// sa * da * B(s / sa, d / da). The CPU twin is avm2_bitmap.c blend_complex_channel.
	"fn compose(s: vec4i, d: vec4i, t: vec3i) -> vec4f {\n"
	"  let v = (s.rgb * (255 - d.a) + d.rgb * (255 - s.a) + t) / 255;\n"
	"  return vec4f(vec4i(clamp(v, vec3i(0), vec3i(255)), s.a + d.a * (255 - s.a) / 255)) / 255.0;\n"
	"}\n"
	// The - 1: an exact multiple of 255 comes out one lower.
	"fn hard_mix(s: vec4i, d: vec4i, sel: vec3<bool>) -> vec3i {\n"
	"  return select(s.a * d.a - 2 * (d.a - d.rgb) * (s.a - s.rgb) - 1, 2 * s.rgb * d.rgb, sel);\n"
	"}\n";

// %s = entry-point name, %s = t of compose() over the levels `s` (src) and `d` (dst)
// Where the group is still clear, SUBTRACT, INVERT and HARDLIGHT put the child's own colour
// (Flash Player 32, regression/avm1_empty_layer_high), t = 0. Not where two paints of the child
// lie one on the other: there the formula holds, INVERT gives white and SUBTRACT black, and
// cnt_flag has left a red level in the clear pixel. In a cached bitmap it always holds
// (regression/avm1_child_rest_high).
static const char* blend_shader_wgsl_frag =
	"@fragment fn %s(@location(0) uv: vec2f) -> @location(0) vec4f {\n"
	"  let dst = textureSample(parent_tex, tex_samp, uv);\n"
	"  let s = group_row(textureSample(current_tex, tex_samp, uv));\n"
	"  if (s.a <= 0) { discard; }\n"
	"  var d = vec4i(round(dst * 255.0));\n"
	"  let once = d.a == 0 && d.r == 0;\n"
	"  if (d.a == 0) { d = vec4i(0); }\n"
	"  return " HQM_MIX("compose(s, d, %s)") ";\n"
	"}\n";

#if EXACT_BLEND || MSAA_SAMPLES == 1
// The groups in Flash's integers. A LAYER over what is below it: s + (d * (256 - a) >> 8),
// so the backdrop is never rounded up (visual/blend_modes/layer_alpha, Flash golden:
// fixed-function blending left up to 3 levels too much). An ALPHA or ERASE child
// scales the group by its own alpha, cut (layer_alpha and layer_erase), which has its alpha row applied first, as in
// any other group (regression/avm1_child_alpha_high); where it painted nothing the group is kept
// (fs_alpha: paint of alpha 0 counts, fs_alpha_mark marked it in red); what it covers in part is cut in part.
static const char* blend_layer_wgsl_frag =
	"@fragment fn fs_layer(@location(0) uv: vec2f) -> @location(0) vec4f {\n"
	"  let dst = textureSample(parent_tex, tex_samp, uv);\n"
	"  let s = group_row(textureSample(current_tex, tex_samp, uv));\n"
	"  if (s.a <= 0) { discard; }\n"
	"  let d = vec4i(round(dst * 255.0));\n"
	"  return " HQM_MIX("vec4f(s + d * (256 - s.a) / 256) / 255.0") ";\n"
	"}\n"
	// The blend unit does the same, but for the clear group (blend_shader_wgsl_frag).
	"@fragment fn fs_subtract(@location(0) uv: vec2f) -> @location(0) vec4f {\n"
	"  let dst = textureSample(parent_tex, tex_samp, uv);\n"
	"  let s = group_row(textureSample(current_tex, tex_samp, uv));\n"
	"  if (s.a <= 0) { discard; }\n"
	"  let d = vec4i(round(dst * 255.0));\n"
	"  var v = select(vec4i(max(d.rgb - s.rgb, vec3i(0)), min(d.a + s.a, 255)), s, d.a == 0 && d.r == 0);\n"
	"  if (d.a == 0 && d.r > 0) { v = vec4i(0, 0, 0, s.a); }\n"
	"  return " HQM_MIX("vec4f(v) / 255.0") ";\n"
	"}\n"
	"@fragment fn fs_alpha(@location(0) uv: vec2f) -> @location(0) vec4f {\n"
	"  let dst = textureSample(parent_tex, tex_samp, uv);\n"
	"  let c = textureSample(current_tex, tex_samp, uv);\n"
	"  if (c.a <= 0.0 && c.r <= 0.0) { discard; }\n"
	"  let d = vec4i(round(dst * 255.0));\n"
	// What the child covers in part, it cuts in part.
	"  let k = select(255.0, round(c.r * 255.0), gparams.tint.r > 0.5);\n"
	"  let f = min(i32(group_alpha(round(c.a * 255.0), k) + 255.0 - k), 255);\n"
	"  return " HQM_MIX("vec4f(d * f / 255) / 255.0") ";\n"
	"}\n"
	"@fragment fn fs_erase(@location(0) uv: vec2f) -> @location(0) vec4f {\n"
	"  let dst = textureSample(parent_tex, tex_samp, uv);\n"
	"  let c = textureSample(current_tex, tex_samp, uv);\n"
	"  if (c.a <= 0.0) { discard; }\n"
	"  let d = vec4i(round(dst * 255.0));\n"
	"  let f = 255 - i32(group_alpha(round(c.a * 255.0), 255.0));\n"
	"  return " HQM_MIX("vec4f(d * f / 255) / 255.0") ";\n"
	"}\n";
#endif

// "cff" text (avm2/cff_raster.h cff_mix): the layer's alpha is the coverage, tint the ink.
static const char* blend_text_wgsl_frag =
	"fn text_lin(v: vec3i) -> vec3i { return vec3i(floor(255.0 * pow(vec3f(v) / 255.0, vec3f(1.8)) + 0.5)); }\n"
	"@fragment fn fs_text(@location(0) uv: vec2f) -> @location(0) vec4f {\n"
	"  let dst = textureSample(parent_tex, tex_samp, uv);\n"
	"  let c = i32(round(textureSample(current_tex, tex_samp, uv).a * 255.0));\n"
	"  if (c <= 0) { discard; }\n"
	"  let b = vec3i(round(dst.rgb * 255.0));\n"
	"  let f = vec3i(round(gparams.tint.rgb * 255.0));\n"
	"  let ink = i32(round(gparams.tint.a * 256.0));\n"
	"  let below = text_lin(b);\n"
	"  let v = below + (((text_lin(b - ((b * ink) >> vec3u(8u)) + ((f * ink) >> vec3u(8u))) - below) * c) >> vec3u(8u));\n"
	"  let o = floor(255.0 * pow(vec3f(v) / 255.0, vec3f(1.0 / 1.8)) + 0.5);\n"
	"  return " HQM_MIX("vec4f(o / 255.0, dst.a)") ";\n"
	"}\n";

typedef struct { u8 mode; const char* entry; const char* func; } BlendShaderDef;

static const BlendShaderDef blend_shader_defs[] = {
	{  3, "fs_multiply",   "s.rgb * d.rgb" },
	{  5, "fs_lighten",    "max(s.rgb * d.a, d.rgb * s.a)" },
	{  6, "fs_darken",     "min(s.rgb * d.a, d.rgb * s.a)" },
	{  7, "fs_difference", "abs(s.rgb * d.a - d.rgb * s.a)" },
	{ 10, "fs_invert",     "select((d.a - d.rgb) * s.a + (s.a - s.rgb) * (255 - d.a), vec3i(0), once)" },
	{ 13, "fs_overlay",    "hard_mix(s, d, 2 * d.rgb <= vec3i(d.a))" },
	{ 14, "fs_hardlight",  "select(hard_mix(s, d, 2 * s.rgb <= vec3i(s.a)), vec3i(0), once)" },
	{ BLEND_TEXT, "fs_text", NULL },
#if EXACT_BLEND || MSAA_SAMPLES == 1
	{  2, "fs_layer",      NULL },
#endif
#if EXACT_BLEND   // blend_shader_wanted
	{  4, "fs_screen",     "s.rgb * (d.a - d.rgb) + d.rgb * s.a" },
	{  9, "fs_subtract",   NULL },
	{ 11, "fs_alpha",      NULL },
	{ 12, "fs_erase",      NULL },
#endif
};
#define BLEND_SHADER_COUNT ((int)(sizeof(blend_shader_defs) / sizeof(blend_shader_defs[0])))
static int blend_shader_wanted(int i)
{
	const u8 m = blend_shader_defs[i].mode;
	return m == 2 ? LAYER_SHADER : (m != 4 && m != 9 && m != 11 && m != 12) || exact_blend_on();
}

static void render_webgpu_ensure_blend_resources(WebGPURenderContext* ctx)
{
	if (!ctx->renderer_ok) return;
	if (ctx->blend_resources_created) return;
	render_webgpu_ensure_filter_resources(ctx);
	ctx->blend_resources_created = 1;

	// The offscreen pass needs its OWN depth-stencil (see begin_offscreen_pass).
	{
		WGPUTextureDescriptor td = {0};
		td.label = WGPU_LABEL("filter_depth_stencil");
		td.dimension = WGPUTextureDimension_2D;
		td.size = (WGPUExtent3D){(u32)ctx->width, (u32)ctx->height, 1};
		td.format = WGPUTextureFormat_Depth24PlusStencil8;
		td.mipLevelCount = 1;
		td.sampleCount = MSAA_SAMPLES;
		td.usage = WGPUTextureUsage_RenderAttachment;
		ctx->filter_ds_texture = wgpuDeviceCreateTexture(ctx->device, &td);
		WGPUTextureViewDescriptor vd = {0};
		vd.mipLevelCount = 1;
		vd.arrayLayerCount = 1;
		ctx->filter_ds_view = wgpuTextureCreateView(ctx->filter_ds_texture, &vd);
	}

	// composite_wgsl's params, permanently zero (no offset, no tint). A dedicated
	// buffer keeps blend composites independent of the filter path's per-call
	// writes into the filter uniform ring.
	{
		WGPUBufferDescriptor bd = {0};
		bd.label = WGPU_LABEL("blend_params");
		bd.size = 32;
		bd.usage = WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst;
		ctx->blend_params_buf = wgpuDeviceCreateBuffer(ctx->device, &bd);
		float zeros[8] = {0};
		wgpuQueueWriteBuffer(ctx->queue, ctx->blend_params_buf, 0, zeros, 32);
	}

	// --- Trivial layer composites: composite_pipeline with a different blend
	//     state. Colour factors from ruffle render/wgpu/src/blend.rs:76-105; alpha is OVER on all
	//     three, so an opaque backdrop stays opaque. ---
	{
		WGPUShaderModule sm = create_shader(ctx->device, composite_wgsl, "blend_layer_shader");

		WGPUColorTargetState ct = {0};
		ct.format = ctx->surface_format;
		ct.writeMask = WGPUColorWriteMask_All;

		WGPUFragmentState fs = {0};
		fs.module = sm;
		fs.entryPoint = WGPU_LABEL("fs_main");
		fs.targetCount = 1;
		fs.targets = &ct;

		// Same stencil-Equal / no-write depth-stencil as composite_pipeline, so a
		// blend-mode object inside a clip mask stays clipped.
		WGPUDepthStencilState ds = {0};
		ds.format = WGPUTextureFormat_Depth24PlusStencil8;
		ds.depthWriteEnabled = 0;
		ds.depthCompare = WGPUCompareFunction_Always;
		ds.stencilFront.compare = WGPUCompareFunction_Equal;
		ds.stencilFront.failOp = WGPUStencilOperation_Keep;
		ds.stencilFront.depthFailOp = WGPUStencilOperation_Keep;
		ds.stencilFront.passOp = WGPUStencilOperation_Keep;
		ds.stencilBack = ds.stencilFront;
		ds.stencilReadMask = 0xFF;
		ds.stencilWriteMask = 0x00;

		WGPURenderPipelineDescriptor rpd = {0};
		rpd.layout = ctx->composite_pipeline_layout;
		rpd.vertex.module = sm;
		rpd.vertex.entryPoint = WGPU_LABEL("vs_main");
		rpd.fragment = &fs;
		rpd.primitive.topology = WGPUPrimitiveTopology_TriangleList;
		rpd.multisample.count = MSAA_SAMPLES;
		rpd.multisample.mask = 0xFFFFFFFF;
		rpd.depthStencil = &ds;

		static const struct {
			u8 mode; WGPUBlendFactor dst; WGPUBlendOperation op; const char* label;
		} trivial[] = {
			{ 4, WGPUBlendFactor_OneMinusSrc, WGPUBlendOperation_Add,             "blend_layer_screen" },
			{ 8, WGPUBlendFactor_One,         WGPUBlendOperation_Add,             "blend_layer_add" },
			{ 9, WGPUBlendFactor_One,         WGPUBlendOperation_ReverseSubtract, "blend_layer_subtract" },
			{ 2, WGPUBlendFactor_OneMinusSrcAlpha, WGPUBlendOperation_Add,         "blend_layer_layer" },
		};
		for (int i = 0; i < 4; i++)
		{
			WGPUBlendState bs = {0};
			bs.color.srcFactor = WGPUBlendFactor_One;
			bs.color.dstFactor = trivial[i].dst;
			bs.color.operation = trivial[i].op;
			bs.alpha.srcFactor = WGPUBlendFactor_One;
			// The alphas of ADD and SUBTRACT add up (avm2_bitmap.c blend_add); it
			// shows inside a LAYER only.
			bs.alpha.dstFactor = trivial[i].mode == 8 || trivial[i].mode == 9
				? WGPUBlendFactor_One : WGPUBlendFactor_OneMinusSrcAlpha;
			bs.alpha.operation = WGPUBlendOperation_Add;
			ct.blend = &bs;
			rpd.label = WGPU_LABEL(trivial[i].label);
			ctx->blend_layer_pipeline[trivial[i].mode] =
				wgpuDeviceCreateRenderPipeline(ctx->device, &rpd);
		}
		wgpuShaderModuleRelease(sm);
	}

	// --- Complex blends: one pipeline per mode, no hardware blending. ---
	{
		WGPUBindGroupLayoutEntry entries[4] = {0};
		entries[0].binding = 0;
		entries[0].visibility = WGPUShaderStage_Fragment;
		entries[0].texture.sampleType = WGPUTextureSampleType_Float;
		entries[0].texture.viewDimension = WGPUTextureViewDimension_2D;
		entries[1].binding = 1;
		entries[1].visibility = WGPUShaderStage_Fragment;
		entries[1].texture.sampleType = WGPUTextureSampleType_Float;
		entries[1].texture.viewDimension = WGPUTextureViewDimension_2D;
		entries[2].binding = 2;
		entries[2].visibility = WGPUShaderStage_Fragment;
		entries[2].sampler.type = WGPUSamplerBindingType_Filtering;
		// s27 w2b: group alpha row (blend_params_buf zeros = none).
		entries[3].binding = 3;
		entries[3].visibility = WGPUShaderStage_Fragment;
		entries[3].buffer.type = WGPUBufferBindingType_Uniform;
		entries[3].buffer.minBindingSize = 32;

		WGPUBindGroupLayoutDescriptor bgl_desc = {0};
		bgl_desc.label = WGPU_LABEL("blend_shader_bgl");
		bgl_desc.entryCount = 4;
		bgl_desc.entries = entries;
		ctx->blend_shader_bgl = wgpuDeviceCreateBindGroupLayout(ctx->device, &bgl_desc);

		WGPUPipelineLayoutDescriptor pl_desc = {0};
		WGPUBindGroupLayout bgls[2] = { ctx->blend_shader_bgl, hqm_bgl };
		pl_desc.bindGroupLayoutCount = HQM_LAYOUTS;
		pl_desc.bindGroupLayouts = bgls;
		ctx->blend_shader_pl = wgpuDeviceCreatePipelineLayout(ctx->device, &pl_desc);

		// One module holding all seven fragment entry points.
		size_t cap = strlen(blend_shader_wgsl_head) + 1;
		for (int i = 0; i < BLEND_SHADER_COUNT; i++)
			cap += strlen(blend_shader_wgsl_frag) + strlen(blend_shader_defs[i].entry)
			     + (blend_shader_defs[i].func ? strlen(blend_shader_defs[i].func) : 0) + 8;
#if EXACT_BLEND || MSAA_SAMPLES == 1
		cap += strlen(blend_layer_wgsl_frag);
#endif
		cap += strlen(blend_text_wgsl_frag);
		char* src = (char*) malloc(cap);
		size_t len = (size_t) snprintf(src, cap, "%s%s", blend_shader_wgsl_head, blend_text_wgsl_frag);
		for (int i = 0; i < BLEND_SHADER_COUNT; i++)
			if (blend_shader_defs[i].func && blend_shader_wanted(i))
				len += (size_t) snprintf(src + len, cap - len, blend_shader_wgsl_frag,
					blend_shader_defs[i].entry, blend_shader_defs[i].func);
#if EXACT_BLEND || MSAA_SAMPLES == 1
		if (LAYER_SHADER) len += (size_t) snprintf(src + len, cap - len, "%s", blend_layer_wgsl_frag);
#endif

		WGPUShaderModule sm = create_shader(ctx->device, src, "blend_shader");
		free(src);

		WGPUColorTargetState ct = {0};
		ct.format = ctx->surface_format;
		ct.writeMask = WGPUColorWriteMask_All;
		ct.blend = NULL;   // == ruffle's BlendState::REPLACE; `discard` masks it

		WGPUDepthStencilState ds = {0};
		ds.format = WGPUTextureFormat_Depth24PlusStencil8;
		ds.depthWriteEnabled = 0;
		ds.depthCompare = WGPUCompareFunction_Always;
		ds.stencilFront.compare = WGPUCompareFunction_Equal;
		ds.stencilFront.failOp = WGPUStencilOperation_Keep;
		ds.stencilFront.depthFailOp = WGPUStencilOperation_Keep;
		ds.stencilFront.passOp = WGPUStencilOperation_Keep;
		ds.stencilBack = ds.stencilFront;
		ds.stencilReadMask = 0xFF;
		ds.stencilWriteMask = 0x00;

		for (int i = 0; i < BLEND_SHADER_COUNT; i++)
		{
			if (!blend_shader_wanted(i)) continue;
			WGPUFragmentState fs = {0};
			fs.module = sm;
			fs.entryPoint = WGPU_LABEL(blend_shader_defs[i].entry);
			fs.targetCount = 1;
			fs.targets = &ct;

			WGPURenderPipelineDescriptor rpd = {0};
			rpd.label = WGPU_LABEL("blend_shader_pipeline");
			rpd.layout = ctx->blend_shader_pl;
			rpd.vertex.module = sm;
			rpd.vertex.entryPoint = WGPU_LABEL("vs_main");
			rpd.fragment = &fs;
			rpd.primitive.topology = WGPUPrimitiveTopology_TriangleList;
			rpd.multisample.count = MSAA_SAMPLES;
			rpd.multisample.mask = 0xFFFFFFFF;
			rpd.depthStencil = &ds;
			ctx->blend_shader_pipeline[blend_shader_defs[i].mode] =
				wgpuDeviceCreateRenderPipeline(ctx->device, &rpd);
		}
		wgpuShaderModuleRelease(sm);
	}
}

// The px box of the target that the layer closed last can change; 0 = nothing.
static int layer_box(const WebGPURenderContext* ctx, int box[4])
{
	const int w = (int) ctx->width, h = (int) ctx->height;
	box[0] = box[1] = 0; box[2] = w; box[3] = h;
	if (turned_layer_open()) return 1;
	if (!g_ext.full)
	{
		if (g_ext.empty) return 0;
		box[0] = (int) fmin(fmax(floor(g_ext.x0), 0.0), w); box[1] = (int) fmin(fmax(floor(g_ext.y0), 0.0), h);
		box[2] = (int) fmin(fmax(ceil(g_ext.x1), box[0]), w); box[3] = (int) fmin(fmax(ceil(g_ext.y1), box[1]), h);
	}
#if SCN
	else if (scn_last_ok)
		for (int i = 0; i < 4; i++)
			if (i < 2 ? scn_last[i] > box[i] : scn_last[i] < box[i]) box[i] = scn_last[i];
#endif
	return box[2] > box[0] && box[3] > box[1];
}

// Draws the full-screen quad of a composite inside the box only.
static void draw_in_box(WebGPURenderContext* ctx, const int box[4])
{
	const int cut = box[0] > 0 || box[1] > 0 || box[2] < (int) ctx->width || box[3] < (int) ctx->height;
	if (cut)
	{
#if SCN
		scn_flush(ctx);   // the draw would do it, inside the box
#endif
		rp_scissor_own(ctx->render_pass, (u32) box[0], (u32) box[1], (u32) (box[2] - box[0]), (u32) (box[3] - box[1]));
	}
	wgpuRenderPassEncoderDraw(ctx->render_pass, 6, 1, 0, 0);
	if (cut) rp_scissor_own(ctx->render_pass, 0, 0, (u32) ctx->width, (u32) ctx->height);
}

static void copy_box(WebGPURenderContext* ctx, WGPUTexture from, WGPUTexture to, const int box[4])
{
	WGPUTexelCopyTextureInfo src = {0}, dst = {0};
	src.texture = from;
	src.aspect = WGPUTextureAspect_All;
	src.origin = (WGPUOrigin3D){(u32) box[0], (u32) box[1], 0};
	dst.texture = to;
	dst.aspect = WGPUTextureAspect_All;
	dst.origin = src.origin;
	const WGPUExtent3D extent = {(u32) (box[2] - box[0]), (u32) (box[3] - box[1]), 1};
	wgpuCommandEncoderCopyTextureToTexture(ctx->encoder, &src, &dst, &extent);
}

// The frame so far goes into filter_tex_b, the "parent" the complex blends sample,
// but only when the layer is complete and its box known (backdrop_copy): the main
// target does not change while the layer is open.
void render_webgpu_capture_backdrop(WebGPURenderContext* ctx, u8 blend_mode)
{
	if (!ctx->renderer_ok) return;
	if (!blend_mode_is_complex(blend_mode)) return;   // trivial modes blend in HW
	if (ctx->main_color_texture == NULL) return;
	render_webgpu_ensure_blend_resources(ctx);
	g_backdrop_due = 1;
}

// Before the main pass goes on (render_webgpu_resume_pass).
static void backdrop_copy(WebGPURenderContext* ctx)
{
	int box[4];
	if (!g_backdrop_due || ctx->offscreen_depth != 0) return;
	g_backdrop_due = 0;
	if (ctx->main_color_texture == NULL || !layer_box(ctx, box)) return;
#if SCN
	if (scn_lay_known(ctx)) return;
#endif
	copy_box(ctx, ctx->main_color_texture, ctx->filter_tex_b, box);
}

// s27 w2-layer-alpha-group: Flash renders a blendMode = LAYER object as a
// TRANSPARENCY GROUP: its subtree is composited opaquely into the group, and
// the object's (concatenated) alpha multiplier is applied ONCE to the group
// at the composite. Flash Player 32 oracle, n3_layer_alpha: two overlapping
// opaque rects in a 50% LAYER clip read (128,128,255) at the overlap, the
// blue alone, where the per-child model (and Ruffle) shows red under blue
// (127,63,191). tag.c / avm2_display.c strip that multiplier from the
// subtree's colour transforms and hand it here just before the composite.
// composite_wgsl's params.w is the group alpha (premultiplied: rgb AND a
// scale), so the LAYER pipelines' over blend gives dst*(1 - a*ga) + c*ga.
//
// s27 w2b-group-alpha-triggers: the pending value is a general alpha ROW
// a' = a*m + o (Flash Player 32: an alpha OFFSET on a LAYER also groups,
// n3g_layer_aadd), and every blend group (not only LAYER) and the filter
// layer consume it (n3g_multiply, n3g_filter_cm group in Flash).
static float g_group_alpha_pending = 1.0f;
static float g_group_alpha_offset_pending = 0.0f;

void render_webgpu_set_group_alpha(WebGPURenderContext* ctx, float group_alpha)
{
	(void) ctx;
	g_group_alpha_pending = group_alpha;
	g_group_alpha_offset_pending = 0.0f;
}

void render_webgpu_set_group_alpha_row(WebGPURenderContext* ctx, float m, float o)
{
	(void) ctx;
	g_group_alpha_pending = m;
	g_group_alpha_offset_pending = o;
}

// Consume the pending group alpha; returns a value in (0, 1) or 1 (= none).
// *o_out (may be NULL) receives the pending offset (0 = none); an offset
// forces the row path even at m == 1.
static int g_group_masks;   // the row of an ALPHA or ERASE child, which may be more than 1
static float take_group_alpha_row(float* o_out)
{
	float ga = g_group_alpha_pending;
	float o = g_group_alpha_offset_pending;
	g_group_alpha_pending = 1.0f;
	g_group_alpha_offset_pending = 0.0f;
	if (!(ga > 0.0f)) { o = 0.0f; ga = 1.0f; }
	if (ga > 1.0f && !g_group_masks) ga = 1.0f;
	if (o_out != NULL) *o_out = o;
	return ga;
}

// Whether a taken (ga, o) is a real group alpha.
static inline int group_row_active(float ga, float o) { return ga != 1.0f || o != 0.0f; }

// The params binding for a composite with group alpha row (ga, o): its own
// filter-ring slot (a queue write to the shared, permanently zero
// blend_params_buf would land on EVERY composite of the frame). o == 0 keeps
// the s27 multiplier-only encoding byte-for-byte.
// `covered`: an ALPHA child whose layer holds its coverage in red (fs_alpha_mark).
static void group_alpha_row_params(WebGPURenderContext* ctx, float ga, float o, int covered,
                                   WGPUBindGroupEntry* e)
{
	float params[8] = { 0.0f, 0.0f, o != 0.0f ? 2.0f : 0.0f, ga, covered ? 1.0f : 0.0f, 0.0f, 0.0f, o };
	e->buffer = ctx->filter_uniform_ring;
	e->offset = filter_uniform_push(ctx, params, 32);
	e->size = 32;
}

static float g_text_ink[4];   // of the text layer about to be composited

// Composite the layer in filter_tex_a onto the resumed main pass.
void render_webgpu_composite_blend(WebGPURenderContext* ctx, u8 blend_mode, u32 stencil_ref)
{
	float group_off = 0.0f;
	float group_alpha = take_group_alpha_row(&group_off);
	int group_row = group_row_active(group_alpha, group_off);
	if (!ctx->renderer_ok) return;
	render_webgpu_ensure_blend_resources(ctx);

	int box[4];
	if (!layer_box(ctx, box)) return;
#if SCN
	if (scn_lay_known(ctx))
	{
		scn_how.mode = blend_mode; scn_how.mul = group_alpha; scn_how.add = group_off;
		scn_lay(ctx);
		scn_last_ok = 0;
		return;
	}
#endif
	WGPUBindGroup bg = NULL;
	WGPURenderPipeline pipeline = NULL;

	if (blend_mode_is_complex(blend_mode) && !(blend_mode == 2 && ctx->main_color_texture == NULL))
	{
		pipeline = ctx->blend_shader_pipeline[blend_mode];
		WGPUBindGroupEntry e[4] = {0};
		e[0].binding = 0;
		e[0].textureView = ctx->filter_view_b;   // backdrop ("parent")
		e[1].binding = 1;
		e[1].textureView = ctx->filter_view_a;   // this object's layer ("current")
		e[2].binding = 2;
		e[2].sampler = ctx->filter_sampler;
		e[3].binding = 3;
		e[3].buffer = ctx->blend_params_buf;
		e[3].size = 32;
		if (group_row)   // s27 w2b: a complex blend group's alpha
			group_alpha_row_params(ctx, group_alpha, group_off, 0, &e[3]);
		if (blend_mode == BLEND_TEXT)
		{
			const float params[8] = { 0, 0, 0, 0, g_text_ink[0], g_text_ink[1], g_text_ink[2], g_text_ink[3] };
			e[3].buffer = ctx->filter_uniform_ring;
			e[3].offset = filter_uniform_push(ctx, params, 32);
		}
		WGPUBindGroupDescriptor bd = {0};
		bd.layout = ctx->blend_shader_bgl;
		bd.entryCount = 4;
		bd.entries = e;
		bg = wgpuDeviceCreateBindGroup(ctx->device, &bd);
	}
	else
	{
		pipeline = ctx->blend_layer_pipeline[blend_mode];
		WGPUBindGroupEntry e[3] = {0};
		e[0].binding = 0;
		e[0].textureView = ctx->filter_view_a;
		e[1].binding = 1;
		e[1].sampler = ctx->filter_sampler;
		e[2].binding = 2;
		e[2].buffer = ctx->blend_params_buf;
		e[2].size = 32;
		if (group_row)   // s27: LAYER; w2b: every trivial blend group too
			group_alpha_row_params(ctx, group_alpha, group_off, 0, &e[2]);
		WGPUBindGroupDescriptor bd = {0};
		bd.layout = ctx->composite_bgl;
		bd.entryCount = 3;
		bd.entries = e;
		bg = wgpuDeviceCreateBindGroup(ctx->device, &bd);
	}

	if (pipeline == NULL || bg == NULL)
	{
		if (bg) wgpuBindGroupRelease(bg);
		return;
	}

	wgpuRenderPassEncoderSetPipeline(ctx->render_pass, pipeline);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 0, bg, 0, NULL);
	HQM_BIND(ctx->render_pass, 1, hqm_group(ctx));
	// The caller's stencil_ref is only a boolean "is a clip active" (it passed a
	// literal 1 back when every mask wrote 1). The reference is per-mask now, so
	// take it from the context — 0 when no clip is open, which is exactly what
	// the caller's "no clip" case meant.
	(void)stencil_ref;
	wgpuRenderPassEncoderSetStencilReference(ctx->render_pass, ctx->mask_ref);
#if SCN
	if (scn_last_ok) scn_last_ok = 2;
	scn_how.mode = blend_mode; scn_how.mul = group_alpha; scn_how.add = group_off;
#endif
	draw_in_box(ctx, box);

	// Restore the normal pipeline + bind groups the display loop expects.
	restore_draw_pipeline(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 0, ctx->vertex_storage_bg, 0, NULL);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 2, ctx->fragment_sampler_bg, 0, NULL);
	HQM_BIND_NONE(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 1, ctx->vertex_uniform_bg, 0, NULL);

	wgpuBindGroupRelease(bg);
}

int render_webgpu_begin_text_layer(WebGPURenderContext* ctx)
{
	if (ctx->render_pass == NULL || ctx->mask_capture_depth > 0) return 0;
	if (!render_webgpu_blend_mode_is_layered(ctx, BLEND_TEXT)) return 0;
	render_webgpu_suspend_pass(ctx);
	render_webgpu_capture_backdrop(ctx, BLEND_TEXT);
	render_webgpu_begin_offscreen_pass(ctx);
	return 1;
}

void render_webgpu_end_text_layer(WebGPURenderContext* ctx, float r, float g, float b, float a)
{
	render_webgpu_end_offscreen_pass(ctx);
	render_webgpu_resume_pass(ctx);
	g_text_ink[0] = r; g_text_ink[1] = g; g_text_ink[2] = b; g_text_ink[3] = a;
	render_webgpu_composite_blend(ctx, BLEND_TEXT, 0);
}

// --- s25 w2 exact layer groups: a child layer NESTED in the open offscreen ---
//
// Flash/Ruffle apply ALPHA (11) / ERASE (12) to the child's OWN composite
// (ruffle render/wgpu/src/surface.rs: the child is drawn into its own surface,
// then shaders/blend/{alpha,erase}.wgsl writes `parent * src.a` /
// `parent * (1 - src.a)` into the nearest LAYER, discarding where src.a == 0).
// The per-draw pipelines (blend_alpha/erase_pipeline) match that only when the
// child's draws do not overlap. begin_child_layer ends the open offscreen pass
// (the LAYER group, or a filter/blend layer that a LAYER child sits in), swaps
// a child texture set (child_layers[level]) in for filter_tex_a/msaa/ds and
// opens a fresh cleared offscreen pass on it; end_child_layer closes it, swaps
// back, resumes the parent offscreen with loadOp=Load and composites the child
// layer with one fullscreen quad. Mode 2 (a LAYER nested in an offscreen) uses
// premultiplied over. Up to CHILD_LAYER_MAX levels, each nested directly in
// the previous one: when the open offscreen is not the outermost one or our
// own innermost child layer, with a padded filter capture open, or with the
// stack full, begin returns 0 and the caller keeps the per-draw model.
#define CHILD_SWAP(T, a, b) do { T t_ = (a); (a) = (b); (b) = t_; } while (0)

static const char* child_layer_wgsl =
	HQM_WGSL("1")
	"@group(0) @binding(0) var in_tex: texture_2d<f32>;\n"
	"@group(0) @binding(1) var in_samp: sampler;\n"
	// The child's alpha row, as in blend_shader_wgsl group_row: only the alpha counts here.
	"struct Params { offset_and_mode: vec4f, tint: vec4f }\n"
	"@group(0) @binding(2) var<uniform> params: Params;\n"
	"fn alpha_row(a: f32, k: f32) -> f32 {\n"
	"  let ga = select(1.0, params.offset_and_mode.w, params.offset_and_mode.w > 0.0);\n"
	"  let o = select(params.tint.a, 0.0, params.offset_and_mode.z < 1.5 || a <= 0.0);\n"
	"  return clamp(floor(round(a * 255.0) * ga + o * k * 255.0 + 0.004) / 255.0, 0.0, 1.0);\n"
	"}\n"
	"struct VSOut { @builtin(position) pos: vec4f, @location(0) uv: vec2f }\n"
	"@vertex fn vs_main(@builtin(vertex_index) vi: u32) -> VSOut {\n"
	"  var positions = array<vec2f, 6>(\n"
	"    vec2f(-1.0, -1.0), vec2f(1.0, -1.0), vec2f(-1.0, 1.0),\n"
	"    vec2f(-1.0, 1.0), vec2f(1.0, -1.0), vec2f(1.0, 1.0)\n"
	"  );\n"
	"  var uvs = array<vec2f, 6>(\n"
	"    vec2f(0.0, 1.0), vec2f(1.0, 1.0), vec2f(0.0, 0.0),\n"
	"    vec2f(0.0, 0.0), vec2f(1.0, 1.0), vec2f(1.0, 0.0)\n"
	"  );\n"
	"  var out: VSOut;\n"
	"  out.pos = vec4f(positions[vi], 0.0, 1.0);\n"
	"  out.uv = uvs[vi];\n"
	"  return out;\n"
	"}\n"
	// alpha.wgsl / erase.wgsl: `if (src.a > 0.0) { ... } else { discard; }`
	"@fragment fn fs_alpha_erase(@location(0) uv: vec2f) -> @location(0) vec4f {\n"
	"  var c = textureSample(in_tex, in_samp, uv);\n"
	"  if (c.a <= 0.0) { discard; }\n"
	"  c.a = alpha_row(c.a, 1.0);\n"
	"  return " HQM_CUT("c") ";\n"
	"}\n"
	// Flash Player 32: paint of alpha 0 in an ALPHA child erases the group
	// (visual/blend_modes/layer_alpha, golden, x 116..124: the clear end of a
	// gradient); only where the child painted nothing is the group kept.
	// fs_alpha_mark marks all paint in red. Checked at LOW and at HIGH.
	"@fragment fn fs_alpha(@location(0) uv: vec2f) -> @location(0) vec4f {\n"
	"  var c = textureSample(in_tex, in_samp, uv);\n"
	"  if (c.a <= 0.0 && c.r <= 0.0) { discard; }\n"
	"  let k = select(1.0, c.r, params.tint.r > 0.5);\n"
	"  c.a = min(alpha_row(c.a, k) + 1.0 - k, 1.0);\n"
	"  return " HQM_ALPHA ";\n"
	"}\n"
	// cnt_flag, over a pixel painted more than once; in_tex = the group.
	"@fragment fn fs_twice(@location(0) uv: vec2f) -> @location(0) vec4f {\n"
	"  if (textureSampleLevel(in_tex, in_samp, uv, 0.0).a > 0.0) { discard; }\n"
	"  return vec4f(1.0, 0.0, 0.0, 0.0);\n"
	"}\n"
	"@fragment fn fs_over(@location(0) uv: vec2f) -> @location(0) vec4f {\n"
	"  return " HQM_CUT("textureSample(in_tex, in_samp, uv)") ";\n"
	"}\n";

#define CHILD_LAYER_MAX ((int) (sizeof(((WebGPURenderContext*)0)->child_layers) / sizeof(((WebGPURenderContext*)0)->child_layers[0])))

static int ensure_child_layer_resources(WebGPURenderContext* ctx, int level)
{
	render_webgpu_ensure_filter_resources(ctx);
	render_webgpu_ensure_blend_resources(ctx);
	struct WebGPUChildLayerSet* cs = &ctx->child_layers[level];
	if (cs->tex == NULL)
	{
		WGPUTextureDescriptor td = {0};
		td.label = WGPU_LABEL("child_layer_tex");
		td.dimension = WGPUTextureDimension_2D;
		td.size = (WGPUExtent3D){(u32)ctx->width, (u32)ctx->height, 1};
		td.format = ctx->surface_format;
		td.mipLevelCount = 1;
		td.sampleCount = 1;
		td.usage = WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_TextureBinding
		         | WGPUTextureUsage_CopyDst | WGPUTextureUsage_CopySrc;
		cs->tex = wgpuDeviceCreateTexture(ctx->device, &td);
		td.label = WGPU_LABEL("child_layer_msaa");
		td.sampleCount = MSAA_SAMPLES;
		td.usage = WGPUTextureUsage_RenderAttachment;
		cs->msaa = wgpuDeviceCreateTexture(ctx->device, &td);
		td.label = WGPU_LABEL("child_layer_ds");
		td.format = WGPUTextureFormat_Depth24PlusStencil8;
		cs->ds = wgpuDeviceCreateTexture(ctx->device, &td);
		WGPUTextureViewDescriptor vd = {0};
		vd.mipLevelCount = 1;
		vd.arrayLayerCount = 1;
		cs->view = wgpuTextureCreateView(cs->tex, &vd);
		cs->msaa_view = wgpuTextureCreateView(cs->msaa, NULL);
		cs->ds_view = wgpuTextureCreateView(cs->ds, &vd);
	}
	if (ctx->child_layer_pipeline[0] != NULL) return cs->view != NULL;

	WGPUShaderModule sm = create_shader(ctx->device, child_layer_wgsl, "child_layer_shader");
	WGPUColorTargetState ct = {0};
	ct.format = ctx->surface_format;
	ct.writeMask = WGPUColorWriteMask_All;
	WGPUFragmentState fs = {0};
	fs.module = sm;
	fs.targetCount = 1;
	fs.targets = &ct;
	WGPUDepthStencilState ds = {0};
	ds.format = WGPUTextureFormat_Depth24PlusStencil8;
	ds.depthWriteEnabled = 0;
	ds.depthCompare = WGPUCompareFunction_Always;
	ds.stencilFront.compare = WGPUCompareFunction_Equal;
	ds.stencilFront.failOp = WGPUStencilOperation_Keep;
	ds.stencilFront.depthFailOp = WGPUStencilOperation_Keep;
	ds.stencilFront.passOp = WGPUStencilOperation_Keep;
	ds.stencilBack = ds.stencilFront;
	ds.stencilReadMask = 0xFF;
	ds.stencilWriteMask = 0x00;
	WGPURenderPipelineDescriptor rpd = {0};
	rpd.layout = ctx->composite_pipeline_layout;
	rpd.vertex.module = sm;
	rpd.vertex.entryPoint = WGPU_LABEL("vs_main");
	rpd.fragment = &fs;
	rpd.primitive.topology = WGPUPrimitiveTopology_TriangleList;
	rpd.multisample.count = MSAA_SAMPLES;
	rpd.multisample.mask = 0xFFFFFFFF;
	rpd.depthStencil = &ds;
	for (int k = 0; k < 3; k++)
	{
		// 0 = ALPHA: dst *= src.a; 1 = ERASE: dst *= 1 - src.a (colour AND
		// alpha); 2 = LAYER: premultiplied over.
		WGPUBlendState bs = {0};
		bs.color.srcFactor = k == 2 ? WGPUBlendFactor_One : WGPUBlendFactor_Zero;
		bs.color.dstFactor = k == 0 ? WGPUBlendFactor_SrcAlpha : WGPUBlendFactor_OneMinusSrcAlpha;
		bs.color.operation = WGPUBlendOperation_Add;
		bs.alpha = bs.color;
		ct.blend = &bs;
		fs.entryPoint = k == 2 ? WGPU_LABEL("fs_over") : WGPU_LABEL("fs_alpha_erase");
		if (k == 0) fs.entryPoint = WGPU_LABEL("fs_alpha");
		rpd.label = WGPU_LABEL(k == 0 ? "child_layer_alpha" : k == 1 ? "child_layer_erase" : "child_layer_over");
		ctx->child_layer_pipeline[k] = wgpuDeviceCreateRenderPipeline(ctx->device, &rpd);
	}
#if EXACT_BLEND
	ct.blend = NULL;
	fs.entryPoint = WGPU_LABEL("fs_twice");
	ds.stencilFront.compare = WGPUCompareFunction_LessEqual;   // 2 <= the count
	ds.stencilBack = ds.stencilFront;
	rpd.multisample.count = 1;
	rpd.label = WGPU_LABEL("paint_count_flag");
	g_cnt.flag = wgpuDeviceCreateRenderPipeline(ctx->device, &rpd);
#endif
	wgpuShaderModuleRelease(sm);
	return ctx->child_layer_pipeline[0] != NULL && cs->view != NULL;
}

// LIFO: level L's set holds the PARENT's textures while L is open.
static void child_layer_swap(WebGPURenderContext* ctx, int level)
{
	struct WebGPUChildLayerSet* cs = &ctx->child_layers[level];
	CHILD_SWAP(WGPUTexture, ctx->filter_tex_a, cs->tex);
	CHILD_SWAP(WGPUTextureView, ctx->filter_view_a, cs->view);
	CHILD_SWAP(WGPUTexture, ctx->filter_msaa_texture, cs->msaa);
	CHILD_SWAP(WGPUTextureView, ctx->filter_msaa_view, cs->msaa_view);
	CHILD_SWAP(WGPUTexture, ctx->filter_ds_texture, cs->ds);
	CHILD_SWAP(WGPUTextureView, ctx->filter_ds_view, cs->ds_view);
}

#if EXACT_BLEND
// The group a child layer goes into, copied for the shaders that need to read it.
static WGPUTexture g_child_under_tex;
static WGPUTextureView g_child_under_view;
static WGPUDevice g_child_under_dev;
static u32 g_child_under_w, g_child_under_h;
static int child_under_copy(WebGPURenderContext* ctx, const int box[4])
{
	const u32 w = (u32) ctx->width, h = (u32) ctx->height;
	if (g_child_under_tex != NULL && (g_child_under_dev != ctx->device || g_child_under_w != w || g_child_under_h != h))
	{
		wgpuTextureViewRelease(g_child_under_view);
		wgpuTextureRelease(g_child_under_tex);
		g_child_under_tex = NULL;
	}
	if (g_child_under_tex == NULL)
	{
		WGPUTextureDescriptor td = {0};
		td.label = WGPU_LABEL("child_under");
		td.dimension = WGPUTextureDimension_2D;
		td.size = (WGPUExtent3D){w, h, 1};
		td.format = ctx->surface_format;
		td.mipLevelCount = 1;
		td.sampleCount = 1;
		td.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst | WGPUTextureUsage_RenderAttachment;
		g_child_under_tex = wgpuDeviceCreateTexture(ctx->device, &td);
		if (g_child_under_tex == NULL) return 0;
		g_child_under_view = wgpuTextureCreateView(g_child_under_tex, NULL);
		g_child_under_dev = ctx->device;
		g_child_under_w = w;
		g_child_under_h = h;
	}
	copy_box(ctx, ctx->filter_tex_a, g_child_under_tex, box);
	return 1;
}

static int cnt_cached_now(void)
{
#if MSAA_SAMPLES == 1
	return lqs_cached;
#else
	return hqs_cached;
#endif
}

// The child that opens next is followed; 0 ends that.
static void cnt_follow(const WebGPURenderContext* ctx, int on)
{
	g_cnt.ctx = on && exact_blend_on() ? ctx : NULL;
	g_cnt.level = ctx->child_layer_open;
	g_cnt.cached = cnt_cached_now();
	g_cnt.n = g_cnt.id = 0;   // an ending one leaves nothing to an outer one
}

// The child is closed and no pass is open: marks the pixels of g_child_under_tex.
static void cnt_flag(WebGPURenderContext* ctx)
{
	const int all = ground_cached();
	if ((!all && (g_cnt.n < 2 || g_cnt.draw[0].id == g_cnt.draw[g_cnt.n - 1].id)) || g_cnt.count == NULL || g_cnt.flag == NULL) return;
	const u32 w = (u32) ctx->width, h = (u32) ctx->height;
	if (g_cnt.ds == NULL || g_cnt.dev != ctx->device || g_cnt.w != w || g_cnt.h != h)
	{
		if (g_cnt.ds != NULL) { wgpuTextureViewRelease(g_cnt.ds_view); wgpuTextureRelease(g_cnt.ds); }
		WGPUTextureDescriptor td = {0};
		td.label = WGPU_LABEL("paint_count");
		td.dimension = WGPUTextureDimension_2D;
		td.size = (WGPUExtent3D){ w, h, 1 };
		td.format = WGPUTextureFormat_Depth24PlusStencil8;
		td.mipLevelCount = 1;
		td.sampleCount = 1;
		td.usage = WGPUTextureUsage_RenderAttachment;
		g_cnt.ds = wgpuDeviceCreateTexture(ctx->device, &td);
		if (g_cnt.ds == NULL) return;
		g_cnt.ds_view = wgpuTextureCreateView(g_cnt.ds, NULL);
		g_cnt.dev = ctx->device; g_cnt.w = w; g_cnt.h = h;
	}
	WGPUBindGroupEntry e[3] = {0};
	e[0].binding = 0; e[0].textureView = ctx->filter_view_a;
	e[1].binding = 1; e[1].sampler = ctx->filter_sampler;
	e[2].binding = 2; e[2].buffer = ctx->blend_params_buf; e[2].size = 32;
	WGPUBindGroupDescriptor bd = {0};
	bd.layout = ctx->composite_bgl;
	bd.entryCount = 3;
	bd.entries = e;
	WGPUBindGroup bg = wgpuDeviceCreateBindGroup(ctx->device, &bd);
	if (bg == NULL) return;
	WGPURenderPassColorAttachment color = {0};
	color.depthSlice = WGPU_DEPTH_SLICE_UNDEFINED;
	color.view = g_child_under_view;
	color.loadOp = WGPULoadOp_Load;
	color.storeOp = WGPUStoreOp_Store;
	WGPURenderPassDepthStencilAttachment ds = {0};
	ds.view = g_cnt.ds_view;
	ds.depthLoadOp = WGPULoadOp_Clear;
	ds.depthStoreOp = WGPUStoreOp_Discard;
	ds.depthClearValue = 0.0f;
	ds.stencilLoadOp = WGPULoadOp_Clear;
	ds.stencilStoreOp = WGPUStoreOp_Discard;
	WGPURenderPassDescriptor pd = {0};
	pd.label = WGPU_LABEL("paint_count_pass");
	pd.colorAttachmentCount = 1;
	pd.colorAttachments = &color;
	pd.depthStencilAttachment = &ds;
	const WebGPURenderContext* mark = g_mark_ctx;
	g_mark_ctx = NULL;
#if SCN
	const int own = scn_own;
	scn_own = 1;
#endif
	WGPURenderPassEncoder pass = wgpuCommandEncoderBeginRenderPass(ctx->encoder, &pd);
	wgpuRenderPassEncoderSetPipeline(pass, g_cnt.count);
	wgpuRenderPassEncoderSetBindGroup(pass, 0, ctx->vertex_storage_bg, 0, NULL);
	wgpuRenderPassEncoderSetBindGroup(pass, 1, ctx->vertex_uniform_bg, 0, NULL);
	wgpuRenderPassEncoderSetBindGroup(pass, 2, ctx->fragment_sampler_bg, 0, NULL);
	HQM_BIND(pass, 3, hqm_none.bg);
	u32 id = ~0u;
	for (size_t i = 0; i < (all ? 0 : g_cnt.n); i++)
	{
		const CntDraw* d = &g_cnt.draw[i];
		if (d->id != id)
		{
			id = d->id;
			rp_send();
			const float z = (float) ((id < 65534 ? id : 65534) + 1) / 65536.0f;
			wgpuRenderPassEncoderSetViewport(pass, 0.0f, 0.0f, (float) w, (float) h, z, z);
		}
		wgpuRenderPassEncoderSetVertexBuffer(pass, 0, d->vb, 0, WGPU_WHOLE_SIZE);
		wgpuRenderPassEncoderDraw(pass, d->n, 1, d->first, d->instance);
	}
	rp_send();
	wgpuRenderPassEncoderSetViewport(pass, 0.0f, 0.0f, (float) w, (float) h, 0.0f, 1.0f);
	wgpuRenderPassEncoderSetPipeline(pass, g_cnt.flag);
	wgpuRenderPassEncoderSetBindGroup(pass, 0, bg, 0, NULL);
	HQM_BIND(pass, 1, hqm_none.bg);
	wgpuRenderPassEncoderSetStencilReference(pass, all ? 0 : 2);
	wgpuRenderPassEncoderDraw(pass, 6, 1, 0, 0);
	wgpuRenderPassEncoderEnd(pass);
	wgpuRenderPassEncoderRelease(pass);
	wgpuBindGroupRelease(bg);
#if SCN
	scn_own = own;
#endif
	g_mark_ctx = mark;
}
#endif

int render_webgpu_begin_child_layer(WebGPURenderContext* ctx, u8 blend_mode)
{
	if (!ctx->renderer_ok || ctx->render_pass == NULL) return 0;
	if (blend_mode > 14) return 0;   // no pipeline: the tables end at HARDLIGHT
	int level = ctx->child_layer_open;
	// The open offscreen must be the outermost one or a child layer of ours:
	// any other nesting (a filter/blend offscreen opened INSIDE a child layer)
	// is not on this stack.
	if (level >= CHILD_LAYER_MAX || ctx->offscreen_depth != 1 + level
	    || ctx->filter_pad != 0) return 0;
	if (blend_mode != 2 && blend_mode != 11 && blend_mode != 12 && !exact_layer_room()) return 0;   // needs a copy of the group
	if (!ensure_child_layer_resources(ctx, level)) return 0;
	wgpuRenderPassEncoderEnd(ctx->render_pass);
	wgpuRenderPassEncoderRelease(ctx->render_pass);
	ctx->render_pass = NULL;
	child_layer_swap(ctx, level);
	int saved_pad_request = ctx->filter_pad_request;
	ctx->filter_pad_request = 0;
#if SCN
	scn_layer_mode = blend_mode;
#endif
	render_webgpu_begin_offscreen_pass(ctx);   // clears; offscreen_depth -> 2; parks clip
#if SCN
	scn_layer_mode = 0;
#endif
	ctx->filter_pad_request = saved_pad_request;
	ctx->child_layer_open = level + 1;
	g_child_layer_mark[level] = blend_mode == 11;
	g_mark_other &= ~(1u << level);
	if (blend_mode == 11) g_mark_ctx = ctx;
#if EXACT_BLEND
	if (cnt_mode(blend_mode)) cnt_follow(ctx, 1);   // the draws of any other layer in such a child belong to it
#endif
	restore_draw_pipeline(ctx);
	return 1;
}

static void note_pass_target(WGPUTextureView view, WGPUTextureView msaa, WGPUTextureView ds);
void render_webgpu_end_child_layer(WebGPURenderContext* ctx, u8 blend_mode)
{
	float group_off = 0.0f;
	g_group_masks = blend_mode == 11 || blend_mode == 12;
	float group_alpha = take_group_alpha_row(&group_off);
	g_group_masks = 0;
	if (!ctx->renderer_ok || ctx->child_layer_open <= 0) return;
	int level = --ctx->child_layer_open;
	const int covered = blend_mode == 11 && (g_mark_other >> level & 1) == 0;
	if (level == 0) g_mark_ctx = NULL;
	render_webgpu_end_offscreen_pass(ctx);      // offscreen_depth -> parent; un-parks clip
	child_layer_swap(ctx, level);
	int box[4], drawn = layer_box(ctx, box), known = 0;
#if SCN
	known = drawn && scn_lay_known(ctx);
#endif
#if EXACT_BLEND
	const int exact = exact_blend_on(), copied = exact && drawn && !known && blend_mode != 8
	                                             && child_under_copy(ctx, box);
	if (g_cnt.ctx != NULL && level + 1 == g_cnt.level)
	{
		if (copied) cnt_flag(ctx);
		cnt_follow(ctx, 0);
	}
#endif

	// Resume the parent offscreen (its colour AND its stencil: begin_offscreen
	// stores the stencil so a clip open around this child survives the break).
	WGPURenderPassColorAttachment color_att = {0};
	color_att.depthSlice = WGPU_DEPTH_SLICE_UNDEFINED;
#if MSAA_SAMPLES == 1
	color_att.view = ctx->filter_view_a;
	color_att.resolveTarget = NULL;
#else
	color_att.view = ctx->filter_msaa_view;
	color_att.resolveTarget = ctx->filter_view_a;
#endif
	color_att.loadOp = WGPULoadOp_Load;
	color_att.storeOp = WGPUStoreOp_Store;
	WGPURenderPassDepthStencilAttachment ds_att = {0};
	ds_att.view = ctx->filter_ds_view;
	ds_att.depthLoadOp = WGPULoadOp_Clear;
	ds_att.depthStoreOp = WGPUStoreOp_Discard;
	ds_att.depthClearValue = 1.0f;
	ds_att.stencilLoadOp = WGPULoadOp_Load;
	ds_att.stencilStoreOp = WGPUStoreOp_Store;
	WGPURenderPassDescriptor rp_desc = {0};
	note_pass_target(ctx->filter_view_a, ctx->filter_msaa_view, ctx->filter_ds_view);
	rp_desc.label = WGPU_LABEL("offscreen_pass_resume");
	rp_desc.colorAttachmentCount = 1;
	rp_desc.colorAttachments = &color_att;
	rp_desc.depthStencilAttachment = &ds_att;
	ctx->render_pass = wgpuCommandEncoderBeginRenderPass(ctx->encoder, &rp_desc);
#if SCN
	if (known)
	{
		scn_how.mode = blend_mode; scn_how.mul = group_alpha; scn_how.add = group_off;
		scn_lay(ctx);
		scn_last_ok = 0;
	}
#endif

	int k = blend_mode == 11 ? 0 : blend_mode == 12 ? 1 : 2;
	WGPUBindGroupEntry e[3] = {0};
	e[0].binding = 0;
	e[0].textureView = ctx->child_layers[level].view;   // swapped back: the child's layer
	e[1].binding = 1;
	e[1].sampler = ctx->filter_sampler;
	e[2].binding = 2;
	e[2].buffer = ctx->blend_params_buf;
	e[2].size = 32;
	// s27: a LAYER child layer with group alpha composites through
	// blend_layer_pipeline[2] (composite_wgsl, which reads params.w): the
	// same premultiplied-over blend, layout and stencil as child_layer_over.
	// The shaders of ALPHA and ERASE read the row themselves.
	WGPURenderPipeline pl = ctx->child_layer_pipeline[k];
	if (covered || group_row_active(group_alpha, group_off))
	{
		group_alpha_row_params(ctx, group_alpha, group_off, covered, &e[2]);
		if (k == 2 && ctx->blend_layer_pipeline[2] != NULL) pl = ctx->blend_layer_pipeline[2];
	}
	WGPUBindGroupDescriptor bd = {0};
	bd.layout = ctx->composite_bgl;
	bd.entryCount = 3;
	bd.entries = e;
#if EXACT_BLEND
	WGPUBindGroupEntry x[4] = {0};   // blend_shader_wgsl's layout: the group as it was, the child
	if (exact && (blend_mode == 8 || (blend_mode == 9 && !copied))) pl = ctx->blend_layer_pipeline[blend_mode];   // the blend unit is exact
	else if (copied && ctx->blend_shader_pipeline[blend_mode] != NULL)
	{
		x[0].binding = 0;
		x[0].textureView = g_child_under_view;
		for (int i = 0; i < 3; i++) { x[i + 1] = e[i]; x[i + 1].binding = (u32) i + 1; }
		bd.layout = ctx->blend_shader_bgl;
		bd.entryCount = 4;
		bd.entries = x;
		pl = ctx->blend_shader_pipeline[blend_mode];
	}
#endif
	WGPUBindGroup bg = wgpuDeviceCreateBindGroup(ctx->device, &bd);
	if (bg != NULL && pl != NULL && drawn && !known)
	{
		wgpuRenderPassEncoderSetPipeline(ctx->render_pass, pl);
		wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 0, bg, 0, NULL);
		HQM_BIND(ctx->render_pass, 1, hqm_group(ctx));
		wgpuRenderPassEncoderSetStencilReference(ctx->render_pass, ctx->mask_ref);
#if SCN
		if (scn_last_ok) scn_last_ok = 2;
		scn_how.mode = blend_mode; scn_how.mul = group_alpha; scn_how.add = group_off;
#endif
		draw_in_box(ctx, box);
	}
	if (bg != NULL) wgpuBindGroupRelease(bg);
	restore_draw_pipeline(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 0, ctx->vertex_storage_bg, 0, NULL);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 2, ctx->fragment_sampler_bg, 0, NULL);
	HQM_BIND_NONE(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 1, ctx->vertex_uniform_bg, 0, NULL);
}

// s26 w1-pixel-layer-colour (layer-group lead N1): a FILTERED object inside an
// open layered offscreen (a LAYER/ADD/MULTIPLY/... group, or a child layer).
// The filter capture's begin_offscreen_pass renders into filter_tex_a, which IS
// the open group: it cleared everything the group had drawn so far, and the
// filter's resume_pass then resumed the MAIN surface, so the filtered object and
// every later group child landed outside the group. Fix: park the group's
// texture set in the next child-layer slot (fresh textures become filter_tex_a
// for the capture + ping-pong), and while parked, resume_pass resumes the
// GROUP (colour + stencil Load) instead of the main surface, so the filter
// composite lands in the group. end_nested_filter swaps back and resumes it.
static int g_nested_filter_level = -1;
// The group's complex-blend BACKDROP lives in filter_tex_b (capture_backdrop),
// which the filter's blur ping-pong overwrites: park it too.
static WGPUTexture g_nested_b_tex[CHILD_LAYER_MAX];
static WGPUTextureView g_nested_b_view[CHILD_LAYER_MAX];
static int nested_b_swap(WebGPURenderContext* ctx, int level)
{
	if (g_nested_b_tex[level] == NULL)
	{
		WGPUTextureDescriptor td = {0};
		td.label = WGPU_LABEL("nested_filter_b");
		td.dimension = WGPUTextureDimension_2D;
		td.size = (WGPUExtent3D){(u32)ctx->width, (u32)ctx->height, 1};
		td.format = ctx->surface_format;
		td.mipLevelCount = 1;
		td.sampleCount = 1;
		td.usage = WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_TextureBinding
		         | WGPUTextureUsage_CopyDst | WGPUTextureUsage_CopySrc;
		g_nested_b_tex[level] = wgpuDeviceCreateTexture(ctx->device, &td);
		if (g_nested_b_tex[level] == NULL) return 0;
		WGPUTextureViewDescriptor vd = {0};
		vd.mipLevelCount = 1;
		vd.arrayLayerCount = 1;
		g_nested_b_view[level] = wgpuTextureCreateView(g_nested_b_tex[level], &vd);
		if (g_nested_b_view[level] == NULL) return 0;
	}
	WGPUTexture t = ctx->filter_tex_b; ctx->filter_tex_b = g_nested_b_tex[level]; g_nested_b_tex[level] = t;
	WGPUTextureView v = ctx->filter_view_b; ctx->filter_view_b = g_nested_b_view[level]; g_nested_b_view[level] = v;
	return 1;
}

// Where the open pass draws, NULL = the main surface: begin_turned_layer comes back to it.
static WGPUTextureView g_pass_view, g_pass_msaa, g_pass_ds;
static void note_pass_target(WGPUTextureView view, WGPUTextureView msaa, WGPUTextureView ds)
{
	g_pass_view = view;
	g_pass_msaa = msaa;
	g_pass_ds = ds;
}

static void begin_group_pass_on(WebGPURenderContext* ctx, WGPUTextureView view,
                                WGPUTextureView msaa_view, WGPUTextureView ds_view)
{
	WGPURenderPassColorAttachment color_att = {0};
	color_att.depthSlice = WGPU_DEPTH_SLICE_UNDEFINED;
#if MSAA_SAMPLES == 1
	(void)msaa_view;
	color_att.view = view;
	color_att.resolveTarget = NULL;
#else
	color_att.view = msaa_view;
	color_att.resolveTarget = view;
#endif
	color_att.loadOp = WGPULoadOp_Load;
	color_att.storeOp = WGPUStoreOp_Store;
	WGPURenderPassDepthStencilAttachment ds_att = {0};
	ds_att.view = ds_view;
	ds_att.depthLoadOp = WGPULoadOp_Clear;
	ds_att.depthStoreOp = WGPUStoreOp_Discard;
	ds_att.depthClearValue = 1.0f;
	ds_att.stencilLoadOp = WGPULoadOp_Load;
	ds_att.stencilStoreOp = WGPUStoreOp_Store;
	WGPURenderPassDescriptor rp_desc = {0};
	note_pass_target(view, msaa_view, ds_view);
	rp_desc.label = WGPU_LABEL("nested_filter_group_resume");
	rp_desc.colorAttachmentCount = 1;
	rp_desc.colorAttachments = &color_att;
	rp_desc.depthStencilAttachment = &ds_att;
	ctx->render_pass = wgpuCommandEncoderBeginRenderPass(ctx->encoder, &rp_desc);
	restore_draw_pipeline(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 0, ctx->vertex_storage_bg, 0, NULL);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 2, ctx->fragment_sampler_bg, 0, NULL);
	HQM_BIND_NONE(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 1, ctx->vertex_uniform_bg, 0, NULL);
}

int render_webgpu_begin_nested_filter(WebGPURenderContext* ctx)
{
	if (!ctx->renderer_ok || ctx->render_pass == NULL || g_nested_filter_level >= 0) return 0;
	int level = ctx->child_layer_open;
	if (ctx->offscreen_depth < 1 || level >= CHILD_LAYER_MAX
	    || ctx->offscreen_depth != 1 + level || ctx->filter_pad != 0) return 0;
	if (!ensure_child_layer_resources(ctx, level)) return 0;
	if (!nested_b_swap(ctx, level)) return 0;
	wgpuRenderPassEncoderEnd(ctx->render_pass);
	wgpuRenderPassEncoderRelease(ctx->render_pass);
	ctx->render_pass = NULL;
	child_layer_swap(ctx, level);       // slot `level` now holds the GROUP's set
	ctx->child_layer_open = level + 1;
	g_child_layer_mark[level] = 0;
	g_nested_filter_level = level;
	if (level > 0) g_mark_other |= 1u << (level - 1);   // what the filter puts down is colour
	return 1;
}

void render_webgpu_end_nested_filter(WebGPURenderContext* ctx)
{
	if (!ctx->renderer_ok || g_nested_filter_level < 0) return;
	int level = g_nested_filter_level;
	g_nested_filter_level = -1;
	if (ctx->render_pass)
	{
		wgpuRenderPassEncoderEnd(ctx->render_pass);
		wgpuRenderPassEncoderRelease(ctx->render_pass);
		ctx->render_pass = NULL;
	}
	child_layer_swap(ctx, level);       // the group is filter_tex_a again
	nested_b_swap(ctx, level);          // and its backdrop filter_tex_b
	ctx->child_layer_open = level;
	begin_group_pass_on(ctx, ctx->filter_view_a, ctx->filter_msaa_view, ctx->filter_ds_view);
}

static void pad_finish(WebGPURenderContext* ctx); // padded filter layer, below
static int turned_layer_resume(WebGPURenderContext* ctx);   // with begin_turned_layer
static int turned_layer_open(void);

#if MSAA_SAMPLES == 1
static int g_lowq_stage_copied = 0;   // filter_tex_b holds the stage as it is now
#define LOWQ_COPY_GROW 32.0
static void lowq_copy_stage(WebGPURenderContext* ctx, double grow);
#endif

void render_webgpu_suspend_pass(WebGPURenderContext* ctx)
{
	if (!ctx->renderer_ok) return;
#if HQM
	if (hqm_collecting && ctx->render_pass != NULL) hqm_replay(ctx);   // this stencil is about to be parked
#endif
#if MSAA_SAMPLES == 1
	g_lowq_stage_copied = 0;
#endif
	if (ctx->render_pass)
	{
		wgpuRenderPassEncoderEnd(ctx->render_pass);
		wgpuRenderPassEncoderRelease(ctx->render_pass);
		ctx->render_pass = NULL;
	}
}

void render_webgpu_resume_pass(WebGPURenderContext* ctx)
{
	if (!ctx->renderer_ok) return;
	pad_finish(ctx);
	backdrop_copy(ctx);
	if (g_nested_filter_level >= 0)
	{
		struct WebGPUChildLayerSet* cs = &ctx->child_layers[g_nested_filter_level];
		begin_group_pass_on(ctx, cs->view, cs->msaa_view, cs->ds_view);
		return;
	}
	if (turned_layer_resume(ctx)) return;
	// Resume the main render pass with loadOp=Load to preserve existing content + stencil
	WGPURenderPassColorAttachment color_att = {0};
	color_att.depthSlice = WGPU_DEPTH_SLICE_UNDEFINED;
#if MSAA_SAMPLES == 1
	color_att.view = ctx->surface_view;
	color_att.resolveTarget = NULL;
#else
	color_att.view = ctx->msaa_view;
	color_att.resolveTarget = ctx->surface_view;
#endif
	color_att.loadOp = WGPULoadOp_Load;
	color_att.storeOp = WGPUStoreOp_Store;

	WGPURenderPassDepthStencilAttachment ds_att = {0};
	ds_att.view = ctx->depth_stencil_view;
	ds_att.depthLoadOp = WGPULoadOp_Load;
	ds_att.depthStoreOp = WGPUStoreOp_Discard;
	ds_att.stencilLoadOp = WGPULoadOp_Load;
	ds_att.stencilStoreOp = WGPUStoreOp_Store;

	WGPURenderPassDescriptor rp_desc = {0};
	note_pass_target(NULL, NULL, NULL);
	rp_desc.label = WGPU_LABEL("resume_pass");
	rp_desc.colorAttachmentCount = 1;
	rp_desc.colorAttachments = &color_att;
	rp_desc.depthStencilAttachment = &ds_att;

	ctx->render_pass = wgpuCommandEncoderBeginRenderPass(ctx->encoder, &rp_desc);

	// Re-bind everything. The stencil is reloaded (loadOp = Load), so the clip
	// mask that was open when the pass was suspended is still there — come back
	// to it rather than to a bare render_pipeline.
	restore_draw_pipeline(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 0, ctx->vertex_storage_bg, 0, NULL);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 2, ctx->fragment_sampler_bg, 0, NULL);
	HQM_BIND_NONE(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 1, ctx->vertex_uniform_bg, 0, NULL);
}

// render_webgpu_resume_pass for a caller whose next draw is the filtered layer:
// at LOW that draw needs a copy of the stage, cheapest while the pass is closed.
void render_webgpu_resume_pass_filtered(WebGPURenderContext* ctx)
{
#if MSAA_SAMPLES == 1
	if (ctx->renderer_ok && ctx->render_pass == NULL && ctx->offscreen_depth == 0
	    && g_nested_filter_level < 0 && !turned_layer_open() && ctx->main_color_texture != NULL)
	{
		pad_finish(ctx);
		render_webgpu_ensure_filter_resources(ctx);
		lowq_copy_stage(ctx, LOWQ_COPY_GROW);
	}
#endif
	render_webgpu_resume_pass(ctx);
}

// ---------------------------------------------------------------------------
// PADDED filter layer (s23 w1/w2-padded-filter). See the struct comment
// in render_webgpu.h. filter_tex_w/h are the size of the ping-pong textures
// CURRENTLY bound as filter_tex_*: the stage size, or W+2P/H+2P while a padded
// capture is open.
// ---------------------------------------------------------------------------
static inline u32 filter_tex_w(const WebGPURenderContext* ctx)
{
	return (u32) (ctx->width + 2 * ctx->filter_pad);
}
static inline u32 filter_tex_h(const WebGPURenderContext* ctx)
{
	return (u32) (ctx->height + 2 * ctx->filter_pad);
}

// growth_px = how far (device px) the filter list reaches past the object's
// own bounds (blur window, shadow/bevel distance, displacement reach). The pad
// P is that, rounded UP to a multiple of FILTER_PAD_BUCKET (one lazily made
// resource set per bucket, see render_webgpu.h), clamped to
// [FILTER_PAD_BUCKET, FILTER_PAD_MAX].
// Off-stage content farther than `growth` from the stage edge cannot reach an
// on-stage pixel through the filter, so P = growth is sufficient (measured:
// P = 16 already saturates visual/filters/{drop_shadow_angles,displacement_map}).
#define FILTER_PAD_BUCKET 16
#define FILTER_PAD_MAX 128
void render_webgpu_set_filter_pad(WebGPURenderContext* ctx, double growth_px)
{
	if (ctx == NULL) return;
	int P = 0;
	if (growth_px > 0.0)
	{
		double b = ceil(growth_px / (double) FILTER_PAD_BUCKET) * FILTER_PAD_BUCKET;
		if (b > (double) FILTER_PAD_MAX) b = FILTER_PAD_MAX;
		P = (int) b;
		if (P < FILTER_PAD_BUCKET) P = FILTER_PAD_BUCKET;
	}
	ctx->filter_pad_request = P;
}

typedef struct WebGPUFilterPadSet FilterPadSet;

static void pad_set_release(FilterPadSet* ps)
{
	if (ps->view_a) wgpuTextureViewRelease(ps->view_a);
	if (ps->view_b) wgpuTextureViewRelease(ps->view_b);
	if (ps->src_view) wgpuTextureViewRelease(ps->src_view);
	if (ps->msaa_view) wgpuTextureViewRelease(ps->msaa_view);
	if (ps->ds_view) wgpuTextureViewRelease(ps->ds_view);
	if (ps->tex_a) wgpuTextureRelease(ps->tex_a);
	if (ps->tex_b) wgpuTextureRelease(ps->tex_b);
	if (ps->src_tex) wgpuTextureRelease(ps->src_tex);
	if (ps->msaa_texture) wgpuTextureRelease(ps->msaa_texture);
	if (ps->ds_texture) wgpuTextureRelease(ps->ds_texture);
	ps->view_a = ps->view_b = ps->src_view = ps->msaa_view = ps->ds_view = NULL;
	ps->tex_a = ps->tex_b = ps->src_tex = ps->msaa_texture = ps->ds_texture = NULL;
	ps->w = ps->h = 0;
}

// (Re)creates the textures of a set at pw_i x ph_i. A turned layer has a set too.
static void pad_set_textures(WebGPURenderContext* ctx, FilterPadSet* ps, int pw_i, int ph_i)
{
	pad_set_release(ps);
	u32 pw = (u32) pw_i, ph = (u32) ph_i;

	WGPUTextureDescriptor ftex_desc = {0};
	ftex_desc.label = WGPU_LABEL("pad_tex_a");
	ftex_desc.dimension = WGPUTextureDimension_2D;
	ftex_desc.size = (WGPUExtent3D){pw, ph, 1};
	ftex_desc.format = ctx->surface_format;
	ftex_desc.mipLevelCount = 1;
	ftex_desc.sampleCount = 1;
	ftex_desc.usage = WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_TextureBinding
	                | WGPUTextureUsage_CopyDst | WGPUTextureUsage_CopySrc;
	ps->tex_a = wgpuDeviceCreateTexture(ctx->device, &ftex_desc);
	ftex_desc.label = WGPU_LABEL("pad_tex_b");
	ps->tex_b = wgpuDeviceCreateTexture(ctx->device, &ftex_desc);
	// The padded source snapshot is also copied OUT of (stage window).
	ftex_desc.label = WGPU_LABEL("pad_src");
	ftex_desc.usage = WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst
	                | WGPUTextureUsage_CopySrc;
	ps->src_tex = wgpuDeviceCreateTexture(ctx->device, &ftex_desc);
	WGPUTextureViewDescriptor fview_desc = {0};
	fview_desc.mipLevelCount = 1;
	fview_desc.arrayLayerCount = 1;
	ps->view_a = wgpuTextureCreateView(ps->tex_a, &fview_desc);
	ps->view_b = wgpuTextureCreateView(ps->tex_b, &fview_desc);
	ps->src_view = wgpuTextureCreateView(ps->src_tex, &fview_desc);

	WGPUTextureDescriptor msaa_desc = {0};
	msaa_desc.label = WGPU_LABEL("pad_msaa");
	msaa_desc.dimension = WGPUTextureDimension_2D;
	msaa_desc.size = (WGPUExtent3D){pw, ph, 1};
	msaa_desc.format = ctx->surface_format;
	msaa_desc.mipLevelCount = 1;
	msaa_desc.sampleCount = MSAA_SAMPLES;
	msaa_desc.usage = WGPUTextureUsage_RenderAttachment;
	ps->msaa_texture = wgpuDeviceCreateTexture(ctx->device, &msaa_desc);
	ps->msaa_view = wgpuTextureCreateView(ps->msaa_texture, NULL);

	WGPUTextureDescriptor td = {0};
	td.label = WGPU_LABEL("pad_depth_stencil");
	td.dimension = WGPUTextureDimension_2D;
	td.size = (WGPUExtent3D){pw, ph, 1};
	td.format = WGPUTextureFormat_Depth24PlusStencil8;
	td.mipLevelCount = 1;
	td.sampleCount = MSAA_SAMPLES;
	td.usage = WGPUTextureUsage_RenderAttachment;
	ps->ds_texture = wgpuDeviceCreateTexture(ctx->device, &td);
	WGPUTextureViewDescriptor vd = {0};
	vd.mipLevelCount = 1;
	vd.arrayLayerCount = 1;
	ps->ds_view = wgpuTextureCreateView(ps->ds_texture, &vd);

	ps->w = pw_i;
	ps->h = ph_i;
}

// The pad set for bucket P, (re)created when missing or when the stage size
// changed. Only ever called with no padded capture open, so the set holds its
// own padded textures, never the swapped-in stage-sized ones.
static FilterPadSet* ensure_pad_resources(WebGPURenderContext* ctx, int P)
{
	int k = P / FILTER_PAD_BUCKET - 1;
	if (k < 0 || k >= (int) (sizeof(ctx->pad_sets) / sizeof(ctx->pad_sets[0])))
		return NULL;
	FilterPadSet* ps = &ctx->pad_sets[k];
	int pw_i = ctx->width + 2 * P, ph_i = ctx->height + 2 * P;
	if (ps->tex_a != NULL && ps->w == pw_i && ps->h == ph_i) return ps;
	pad_set_textures(ctx, ps, pw_i, ph_i);
	if (ps->stage_buf == NULL)
	{
		WGPUBufferDescriptor bd = {0};
		bd.label = WGPU_LABEL("pad_stage_to_ndc");
		bd.size = 64;
		bd.usage = WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst;
		ps->stage_buf = wgpuDeviceCreateBuffer(ctx->device, &bd);
		WGPUBindGroupEntry e[2] = {0};
		e[0].binding = 0;
		e[0].buffer = ps->stage_buf;
		e[0].size = 64;
		e[1].binding = 1;
		e[1].buffer = ctx->transform_id_buf;
		e[1].size = 16;
		WGPUBindGroupDescriptor bgd = {0};
		bgd.label = WGPU_LABEL("pad_vertex_uniform_bg");
		bgd.layout = ctx->vertex_uniform_bgl;
		bgd.entryCount = 2;
		bgd.entries = e;
		ps->vertex_uniform_bg = wgpuDeviceCreateBindGroup(ctx->device, &bgd);
	}
	return ps;
}

#define PAD_SWAP(T, a, b) do { T t_ = (a); (a) = (b); (b) = t_; } while (0)
static void pad_swap(WebGPURenderContext* ctx, FilterPadSet* ps)
{
	PAD_SWAP(WGPUTexture, ctx->filter_tex_a, ps->tex_a);
	PAD_SWAP(WGPUTexture, ctx->filter_tex_b, ps->tex_b);
	PAD_SWAP(WGPUTexture, ctx->filter_src_tex, ps->src_tex);
	PAD_SWAP(WGPUTexture, ctx->filter_msaa_texture, ps->msaa_texture);
	PAD_SWAP(WGPUTexture, ctx->filter_ds_texture, ps->ds_texture);
	PAD_SWAP(WGPUTextureView, ctx->filter_view_a, ps->view_a);
	PAD_SWAP(WGPUTextureView, ctx->filter_view_b, ps->view_b);
	PAD_SWAP(WGPUTextureView, ctx->filter_src_view, ps->src_view);
	PAD_SWAP(WGPUTextureView, ctx->filter_msaa_view, ps->msaa_view);
	PAD_SWAP(WGPUTextureView, ctx->filter_ds_view, ps->ds_view);
	PAD_SWAP(WGPUBindGroup, ctx->vertex_uniform_bg, ps->vertex_uniform_bg);
}

// Copies the stage window of a padded layer into the stage-sized one: only what holds
// something, and what the stage-sized one still holds of the object before.
static void pad_copy_window(WebGPURenderContext* ctx, int which, WGPUTexture from, WGPUTexture to, WGPUTextureView to_view)
{
	const u32 P = (u32) ctx->filter_pad, w = (u32) ctx->width, h = (u32) ctx->height;
	u32 r[4];
	filter_ext_rect(ctx, 0.0, 0.0, r);
	#define PAD_CLIP(v, hi) ((v) < P ? 0 : (v) - P > (hi) ? (hi) : (v) - P)
	const u32 x0 = PAD_CLIP(r[0], w), y0 = PAD_CLIP(r[1], h);
	const u32 x1 = PAD_CLIP(r[0] + r[2], w), y1 = PAD_CLIP(r[1] + r[3], h);
	#undef PAD_CLIP
	u32 cx0 = x0, cy0 = y0, cx1 = x1, cy1 = y1;
	if (g_kept_rect[which].tex != to || g_kept_rect[which].view != to_view)
	{
		cx0 = cy0 = 0;
		cx1 = w; cy1 = h;
	}
	else if (g_kept_rect[which].x0 < g_kept_rect[which].x1 && g_kept_rect[which].y0 < g_kept_rect[which].y1)
	{
		const int empty = x0 >= x1 || y0 >= y1;
		if (empty || g_kept_rect[which].x0 < cx0) cx0 = g_kept_rect[which].x0;
		if (empty || g_kept_rect[which].y0 < cy0) cy0 = g_kept_rect[which].y0;
		if (empty || g_kept_rect[which].x1 > cx1) cx1 = g_kept_rect[which].x1;
		if (empty || g_kept_rect[which].y1 > cy1) cy1 = g_kept_rect[which].y1;
	}
	if (cx0 < cx1 && cy0 < cy1)
	{
		WGPUTexelCopyTextureInfo src = {0}, dst = {0};
		src.texture = from;
		src.aspect = WGPUTextureAspect_All;
		src.origin = (WGPUOrigin3D){cx0 + P, cy0 + P, 0};
		dst.texture = to;
		dst.aspect = WGPUTextureAspect_All;
		dst.origin = (WGPUOrigin3D){cx0, cy0, 0};
		const WGPUExtent3D extent = {cx1 - cx0, cy1 - cy0, 1};
		wgpuCommandEncoderCopyTextureToTexture(ctx->encoder, &src, &dst, &extent);
	}
	g_kept_rect[which].tex = filter_bounds_on() ? to : NULL;
	g_kept_rect[which].view = to_view;
	g_kept_rect[which].x0 = x0; g_kept_rect[which].y0 = y0;
	g_kept_rect[which].x1 = x1; g_kept_rect[which].y1 = y1;
}

static int g_pad_snapped = 0;   // the padded capture has a source snapshot

// Close a padded capture: copy the stage window of the padded layer (and of
// the padded source snapshot) into the stage-sized textures, then unswap.
// Encoder-level copies: the caller must have no render pass open.
static void pad_finish(WebGPURenderContext* ctx)
{
	if (ctx->filter_pad <= 0) return;
	FilterPadSet* ps = &ctx->pad_sets[ctx->filter_pad_set];
	const int P = ctx->filter_pad;
	pad_copy_window(ctx, 0, ctx->filter_tex_a, ps->tex_a, ps->view_a);
	if (g_pad_snapped) pad_copy_window(ctx, 1, ctx->filter_src_tex, ps->src_tex, ps->src_view);
	pad_swap(ctx, ps);
	ctx->filter_pad = 0;
	g_ext.x0 -= P; g_ext.x1 -= P;
	g_ext.y0 -= P; g_ext.y1 -= P;
}

void render_webgpu_begin_offscreen_pass(WebGPURenderContext* ctx)
{
	if (!ctx->renderer_ok) return;
#if HQM
	if (hqm_collecting && ctx->render_pass != NULL) hqm_replay(ctx);   // this stencil is about to be parked
#endif
	render_webgpu_ensure_filter_resources(ctx);
	render_webgpu_ensure_blend_resources(ctx);
	{
		int P = ctx->filter_pad_request;
		ctx->filter_pad_request = 0;
		if (turned_layer_open()) P = 0;   // its box has the filters' reach already
		if (P > 0 && ctx->offscreen_depth == 0 && ctx->filter_pad == 0)
		{
			FilterPadSet* ps = ensure_pad_resources(ctx, P);
			if (ps != NULL && ps->tex_a != NULL && ps->vertex_uniform_bg != NULL)
			{
				// Centre the stage in the padded target: a pure NDC scale of
				// the CURRENT stage matrix (hairline_stage tracks every
				// stage_to_ndc upload, including the _root AS transform).
				float m[16];
				memcpy(m, hairline_stage, sizeof(m));
				float kx = (float) ctx->width / (float) (ctx->width + 2 * P);
				float ky = (float) ctx->height / (float) (ctx->height + 2 * P);
				m[0] *= kx; m[4] *= kx; m[8] *= kx; m[12] *= kx;
				m[1] *= ky; m[5] *= ky; m[9] *= ky; m[13] *= ky;
#if MSAA_SAMPLES == 1
				lowq_put_target(m, ctx->width + 2 * P, ctx->height + 2 * P, 0);
#else
				high_put_target(m, ctx->width + 2 * P, ctx->height + 2 * P);
				high_put_ground(ctx, m);
#endif
				wgpuQueueWriteBuffer(ctx->queue, ps->stage_buf, 0, m, sizeof(m));
				pad_swap(ctx, ps);
				ctx->filter_pad = P;
				g_pad_snapped = 0;
				ctx->filter_pad_set = (int) (ps - ctx->pad_sets);
			}
		}
	}
	// A capture opened inside another one, and what is left of the outer one, keep
	// the whole layer.
	g_ext.full = ctx->offscreen_depth != 0 || g_ext_blind || !filter_bounds_on();
	g_ext.empty = 1;
	g_ext.on = 1;
	ctx->offscreen_depth++;
#if SCN
	scn_push(ctx);
#endif

	// The offscreen pass has its OWN depth-stencil, which it CLEARS below — the
	// main pass's clip mask does not exist in it, and any mask opened inside it
	// belongs to that cleared stencil. Park the clip state so (a) draws inside
	// the offscreen pass are not stencil-tested against a level that no texel
	// there has reached, and (b) an inner mask cannot pop the outer clip that
	// the resumed main pass still needs. The parked value is a NESTING LEVEL,
	// and the offscreen pass's own stencilClearValue = 0 is exactly the level
	// it is parked to, so the two agree without any geometry replay.
	if (ctx->mask_save_sp >= 0
	    && ctx->mask_save_sp < (int)(sizeof(ctx->mask_save_ref) / sizeof(ctx->mask_save_ref[0])))
	{
		ctx->mask_save_ref[ctx->mask_save_sp] = ctx->mask_ref;
		ctx->mask_save_cap[ctx->mask_save_sp] = ctx->mask_capture_depth;
#if HQM
		hqm_enter(ctx);
#endif
	}
	ctx->mask_save_sp++;
	ctx->mask_ref = 0;
	ctx->mask_capture_depth = 0;

	// Use a SEPARATE MSAA texture (filter_msaa_view) so we don't clobber
	// the main pass content stored in ctx->msaa_view during suspend.
	WGPURenderPassColorAttachment color_att = {0};
	color_att.depthSlice = WGPU_DEPTH_SLICE_UNDEFINED;
#if MSAA_SAMPLES == 1
	color_att.view = ctx->filter_view_a;
	color_att.resolveTarget = NULL;
#else
	color_att.view = ctx->filter_msaa_view;
	color_att.resolveTarget = ctx->filter_view_a;
#endif
	color_att.loadOp = WGPULoadOp_Clear;
	color_att.storeOp = WGPUStoreOp_Store;
	color_att.clearValue = (WGPUColor){0.0, 0.0, 0.0, 0.0};

	// Depth-stencil required because render_pipeline was created with it. It has
	// to be the offscreen pass's OWN texture: this pass clears + discards the
	// stencil, and doing that to depth_stencil_view would destroy the main pass's
	// active clip mask (the resumed pass reloads it with loadOp=Load).
	WGPURenderPassDepthStencilAttachment ds_att = {0};
	ds_att.view = ctx->filter_ds_view ? ctx->filter_ds_view : ctx->depth_stencil_view;
	ds_att.depthLoadOp = WGPULoadOp_Clear;
	ds_att.depthStoreOp = WGPUStoreOp_Discard;
	ds_att.depthClearValue = 1.0f;
	ds_att.stencilLoadOp = WGPULoadOp_Clear;
	ds_att.stencilStoreOp = WGPUStoreOp_Store;   // s25: end_child_layer reloads it
	ds_att.stencilClearValue = 0;

	WGPURenderPassDescriptor rp_desc = {0};
	note_pass_target(ctx->filter_view_a, ctx->filter_msaa_view, ds_att.view);
	rp_desc.label = WGPU_LABEL("offscreen_pass");
	rp_desc.colorAttachmentCount = 1;
	rp_desc.colorAttachments = &color_att;
	rp_desc.depthStencilAttachment = &ds_att;

	ctx->render_pass = wgpuCommandEncoderBeginRenderPass(ctx->encoder, &rp_desc);

	// Bind the main pipeline (MSAA 4x compatible). mask_ref was just parked at 0,
	// so this resolves to render_pipeline — routed through the helper so the one
	// rule about which pipeline a draw starts from lives in one place.
	restore_draw_pipeline(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 0, ctx->vertex_storage_bg, 0, NULL);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 2, ctx->fragment_sampler_bg, 0, NULL);
	HQM_BIND_NONE(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 1, ctx->vertex_uniform_bg, 0, NULL);
}

void render_webgpu_end_offscreen_pass(WebGPURenderContext* ctx)
{
	if (!ctx->renderer_ok) return;
	g_ext.on = 0;
	if (ctx->offscreen_depth > 0) ctx->offscreen_depth--;
	// Un-park the main pass's clip state (see begin_offscreen_pass).
	if (ctx->mask_save_sp > 0)
	{
		ctx->mask_save_sp--;
		if (ctx->mask_save_sp < (int)(sizeof(ctx->mask_save_ref) / sizeof(ctx->mask_save_ref[0])))
		{
			ctx->mask_ref = ctx->mask_save_ref[ctx->mask_save_sp];
			ctx->mask_capture_depth = ctx->mask_save_cap[ctx->mask_save_sp];
#if HQM
			hqm_leave(ctx);
#endif
		}
	}
	if (ctx->render_pass)
	{
		wgpuRenderPassEncoderEnd(ctx->render_pass);
		wgpuRenderPassEncoderRelease(ctx->render_pass);
		ctx->render_pass = NULL;
	}
#if SCN
	scn_pop();
#endif
}

// One axis of Flash's fractional box blur: `out` receives {full_size, m, 0,
// end_weight, 0, 0} for blur_wgsl.
static int g_blur_invert_once = 0;   // render_webgpu_set_blur_invert

static void blur_box_kernel(float full_size, float out[6])
{
	// FP caps the window at 255 texels.
	if (full_size > 255.0f) full_size = 255.0f;
	// Flash keeps 6 significant bits of the size, as in avm2_bitmap.c fb_kernel.
	if (full_size > 1.0f)
	{
		int e;
		frexpf(full_size, &e);
		const float step = ldexpf(1.0f, e - 6);
		full_size = floorf(full_size / step) * step;
	}
	if (!(full_size > 1.0f))
	{
		// A window of 1 texel or less is a no-op. The pass still runs, as an
		// exact copy, because the ping-pong needs an even number of passes to
		// land back in filter_tex_a.
		out[0] = 1.0f; out[1] = -1.0f; out[2] = 0.0f; out[3] = 0.0f; out[4] = 0.0f; out[5] = 1.0f;
		return;
	}
	// Unit-weight taps -m .. m and one at each end with the fraction left.
	const float radius = (full_size - 1.0f) * 0.5f;
	const float m = ceilf(radius) - 1.0f;
	out[0] = full_size; out[1] = m; out[2] = 0.0f; out[3] = radius - m; out[4] = 0.0f; out[5] = 0.0f;
}

void render_webgpu_run_blur(WebGPURenderContext* ctx,
	float blur_x, float blur_y, u8 quality,
	float strength, float r, float g, float b, float a, int colorize)
{
#if SCN
	scn_filter_ran = g_ext.full || !g_ext.empty;
#endif
	if (!ctx->renderer_ok) return;

	// blur_x/blur_y arrive in the filtered object's own coordinate space, and
	// are the FULL width of Flash's box window (not a radius). Flash scales
	// filter sizes with the STAGE matrix, and scales (size - 1) so a 1px window
	// stays a no-op at any zoom — ruffle swf/src/types/blur_filter.rs
	// ::scale_blur. The passes run in TARGET pixels, so without this a 2x render
	// would halve the apparent blur; that is what the *_scales_with_screen
	// tests assert. stage_scale is 1.0 whenever the target is the stage size.
	float stage_scale = ctx->stage_scale > 0.0f ? ctx->stage_scale : 1.0f;
	float kx[6], ky[6];
	blur_box_kernel((blur_x - 1.0f) * stage_scale + 1.0f, kx);
	blur_box_kernel((blur_y - 1.0f) * stage_scale + 1.0f, ky);

	// One-shot whole-texel shift (render_webgpu_set_blur_shift): applied on
	// the first H pass (x) and the first V pass (y) only — a shift commutes
	// with the box passes, so once is the whole of it.
	const float shift_x = (float) ctx->blur_shift_x, shift_y = (float) ctx->blur_shift_y;
	ctx->blur_shift_x = 0; ctx->blur_shift_y = 0;
	// The whole shifted run reads empty past the layer edge.
	const float border = (shift_x != 0.0f || shift_y != 0.0f) ? 1.0f : 0.0f;
	const int invert = g_blur_invert_once;
	g_blur_invert_once = 0;

	// Two 1 px windows only copy the layer.
	if (kx[0] <= 1.0f && ky[0] <= 1.0f && shift_x == 0.0f && shift_y == 0.0f
	    && !invert && !colorize && strength == 1.0f)
		return;

	// Flash runs every X pass before the first Y pass (avm2_bitmap.c
	// fb_blur_window_ex); each pass floors, so the order shows.
	const int passes = 2 * (int) quality;
	// How far each pass reaches. An inverted layer is 1 outside the object, so all
	// its passes need the final rect, and it must be right as far as the composite reads.
	const double reach_x = kx[0] > 1.0f ? (double) kx[1] + 1.0 : 0.0, reach_y = ky[0] > 1.0f ? (double) ky[1] + 1.0 : 0.0;
	if (passes > 0) filter_ext_grow(fabs((double) shift_x) + 1.0, fabs((double) shift_y) + 1.0);
	if (invert) filter_ext_grow(quality * reach_x + invert, quality * reach_y + invert);
	for (int i = 0; i < passes; i++)
	{
		if (!invert) filter_ext_grow(i < (int) quality ? reach_x : 0.0, i < (int) quality ? 0.0 : reach_y);
		const int horizontal = i < (int) quality, first = (i == 0 || i == (int) quality), last = (i == passes - 1);
		const float* k = horizontal ? kx : ky;
		// 80 bytes, see blur_wgsl's Params.
		float params[20] = {0};
		params[0] = horizontal ? 1.0f : 0.0f; params[1] = horizontal ? 0.0f : 1.0f;
		params[4] = k[0]; params[5] = k[1]; params[7] = k[3];
		// Strength and colour apply once, after every pass.
		params[10] = last ? strength : 1.0f;
		params[11] = last && colorize ? 1.0f : 0.0f;
		params[12] = r; params[13] = g; params[14] = b; params[15] = a;
		params[16] = first && horizontal ? shift_x : 0.0f;
		params[17] = first && !horizontal ? shift_y : 0.0f;
		params[18] = border;
		params[19] = !invert ? 0.0f : i == 0 ? 1.0f : 2.0f;
		const int plain = k[0] > 1.0f && !invert && border == 0.0f && params[10] == 1.0f && params[11] == 0.0f;

		// filter_tex_a -> filter_tex_b on even passes, back on odd ones.
		WGPUBindGroupEntry bg_entries[3] = {0};
		bg_entries[0].binding = 0;
		bg_entries[0].textureView = (i & 1) ? ctx->filter_view_b : ctx->filter_view_a;
		bg_entries[1].binding = 1;
		bg_entries[1].sampler = ctx->filter_sampler;
		bg_entries[2].binding = 2;
		bg_entries[2].buffer = ctx->filter_uniform_ring;
		bg_entries[2].offset = filter_uniform_push(ctx, params, 80);
		bg_entries[2].size = 80;

		WGPUBindGroupDescriptor bg_desc = {0};
		bg_desc.layout = ctx->blur_bgl;
		bg_desc.entryCount = 3;
		bg_desc.entries = bg_entries;
		WGPUBindGroup bg = wgpuDeviceCreateBindGroup(ctx->device, &bg_desc);

		WGPURenderPassColorAttachment color_att = {0};
		color_att.depthSlice = WGPU_DEPTH_SLICE_UNDEFINED;
		color_att.view = (i & 1) ? ctx->filter_view_a : ctx->filter_view_b;
		color_att.loadOp = WGPULoadOp_Clear;
		color_att.storeOp = WGPUStoreOp_Store;
		color_att.clearValue = (WGPUColor){0, 0, 0, 0};

		WGPURenderPassDescriptor rp_desc = {0};
		rp_desc.label = horizontal ? WGPU_LABEL("blur_h") : WGPU_LABEL("blur_v");
		rp_desc.colorAttachmentCount = 1;
		rp_desc.colorAttachments = &color_att;

		WGPURenderPassEncoder pass = wgpuCommandEncoderBeginRenderPass(ctx->encoder, &rp_desc);
		wgpuRenderPassEncoderSetPipeline(pass, plain ? ctx->blur_plain_pipeline : ctx->blur_pipeline);
		wgpuRenderPassEncoderSetBindGroup(pass, 0, bg, 0, NULL);
		filter_ext_scissor(ctx, pass, 0.0, 0.0);
		wgpuRenderPassEncoderDraw(pass, 6, 1, 0, 0);
		wgpuRenderPassEncoderEnd(pass);
		wgpuRenderPassEncoderRelease(pass);
		wgpuBindGroupRelease(bg);
	}
}

// on = 0, or 1 + how far (px) the composite reads the blurred layer sideways.
void render_webgpu_set_blur_invert(WebGPURenderContext* ctx, int on)
{
	(void)ctx;
	g_blur_invert_once = on;
}

// Bevel sample offset in px, on Flash's 1/256 grid: avm2_bitmap.c
// fb_bevel_offset (where the rule and its captures are described).
void render_webgpu_bevel_offset(double angle_rad, double dist_px, float out[2])
{
	const double deg = floor(angle_rad * (180.0 / 3.14159265358979323846) * 100.0 + 0.5) / 100.0;
	const double rad = deg * (3.14159265358979323846 / 180.0);
	const double v[2] = { cos(rad) * dist_px * 256.0, sin(rad) * dist_px * 256.0 };
	for (int i = 0; i < 2; i++)
	{
		const double r = floor(v[i] + 0.5);
		out[i] = (float) ((fabs(v[i] - r) < 1e-3 ? r : floor(v[i] + 1.4)) / 256.0);
	}
}

void render_webgpu_set_blur_shift(WebGPURenderContext* ctx, int sx, int sy)
{
	if (ctx == NULL) return;
	ctx->blur_shift_x = sx;
	ctx->blur_shift_y = sy;
}

static void composite_filtered_impl(WebGPURenderContext* ctx,
	float offset_x, float offset_y,
	float tint_r, float tint_g, float tint_b, float tint_a, float group_alpha);

void render_webgpu_composite_filtered(WebGPURenderContext* ctx,
	float offset_x, float offset_y,
	float tint_r, float tint_g, float tint_b, float tint_a)
{
	composite_filtered_impl(ctx, offset_x, offset_y, tint_r, tint_g, tint_b, tint_a, 0.0f);
}

// The filter layer blitted at a GROUP alpha (premultiplied: rgba * alpha).
// AVM1 runtime filters on a dynamic clip: Flash caches the filtered clip as
// one bitmap and applies its `_alpha` to that bitmap, not per leaf. alpha
// must be in (0, 1]; params.w == 0 is the "no group alpha" encoding every
// other caller (and blend_layer_shader) keeps.
void render_webgpu_composite_filtered_alpha(WebGPURenderContext* ctx, float group_alpha)
{
	if (!(group_alpha > 0.0f)) return;
	if (group_alpha > 1.0f) group_alpha = 1.0f;
	composite_filtered_impl(ctx, 0.0f, 0.0f, 0, 0, 0, 0, group_alpha);
}

// s27 w2b-group-alpha-triggers: a TIMELINE filtered clip is a transparency
// group in Flash (Flash Player 32, n3g_filter_cm: an identity ColorMatrix +
// 50% alpha shows only the top child at the overlap, (128,128,255)): the
// pending group alpha row is applied once to the filter layer. Row-free
// (m == 1, o == 0): byte-identical to composite_filtered(0, 0, no tint).
static void composite_filtered_params(WebGPURenderContext* ctx, const float params[8]);
void render_webgpu_composite_filtered_group(WebGPURenderContext* ctx)
{
	float o = 0.0f;
	float ga = take_group_alpha_row(&o);
	if (!ctx->renderer_ok) return;
	if (o == 0.0f) { composite_filtered_impl(ctx, 0.0f, 0.0f, 0, 0, 0, 0, ga < 1.0f ? ga : 0.0f); return; }
	float params[8] = { 0.0f, 0.0f, 2.0f, ga, 0.0f, 0.0f, 0.0f, o };
	composite_filtered_params(ctx, params);
}

static void composite_filtered_impl(WebGPURenderContext* ctx,
	float offset_x, float offset_y,
	float tint_r, float tint_g, float tint_b, float tint_a, float group_alpha)
{
	if (!ctx->renderer_ok) return;
	// offset_x/y are in NDC space; tint rgba = 0 means passthrough
	float has_tint = (tint_r != 0 || tint_g != 0 || tint_b != 0 || tint_a != 0) ? 1.0f : 0.0f;
	float params[8] = {offset_x, offset_y, has_tint, group_alpha, tint_r, tint_g, tint_b, tint_a};
	composite_filtered_params(ctx, params);
}

#if MSAA_SAMPLES == 1
// Whether the open pass draws on the main surface, whose texture can be copied.
static int lowq_can_composite(const WebGPURenderContext* ctx)
{
	return ctx->render_pass != NULL && ctx->offscreen_depth == 0 && g_pass_view == NULL
	    && ctx->main_color_texture != NULL && ctx->filter_pad == 0
	    && ctx->lowq_composite_pipeline != NULL;
}

// The stage as it is now, into filter_tex_b. The main pass must be closed. Only
// the layer's rect, and LOWQ_COPY_GROW px around it for the composite's offset.
static void lowq_copy_stage(WebGPURenderContext* ctx, double grow)
{
	filter_ext_copy(ctx, ctx->main_color_texture, ctx->filter_tex_b, grow, grow);
	g_lowq_stage_copied = 1;
}

// Draws `pipeline` over the stage with compose_wgsl's bindings and the copy.
// gx, gy: how far past the layer's rect the filter paints.
static void lowq_stage_draw(WebGPURenderContext* ctx, WGPURenderPipeline pipeline,
                            const float params[20], double gx, double gy)
{
	if (!g_lowq_stage_copied || gx > LOWQ_COPY_GROW || gy > LOWQ_COPY_GROW)
	{
		render_webgpu_suspend_pass(ctx);
		lowq_copy_stage(ctx, fmax(gx, gy));
		render_webgpu_resume_pass(ctx);
	}
	g_lowq_stage_copied = 0;
	WGPUBindGroupEntry e[5] = {0};
	e[0].binding = 0;
	e[0].textureView = ctx->filter_view_a;
	e[1].binding = 1;
	e[1].sampler = ctx->filter_sampler;
	e[2].binding = 2;
	e[2].buffer = ctx->filter_uniform_ring;
	e[2].offset = filter_uniform_push(ctx, params, 80);
	e[2].size = 80;
	e[3].binding = 3;
	e[3].textureView = ctx->filter_src_view;
	e[4].binding = 4;
	e[4].textureView = ctx->filter_view_b;
	WGPUBindGroupDescriptor bgd = {0};
	bgd.layout = ctx->lowq_stage_bgl;
	bgd.entryCount = 5;
	bgd.entries = e;
	WGPUBindGroup bg = wgpuDeviceCreateBindGroup(ctx->device, &bgd);
	wgpuRenderPassEncoderSetPipeline(ctx->render_pass, pipeline);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 0, bg, 0, NULL);
	HQM_BIND(ctx->render_pass, 1, hqm_group(ctx));
	wgpuRenderPassEncoderSetStencilReference(ctx->render_pass, ctx->mask_ref);
	const int cut = filter_ext_scissor(ctx, ctx->render_pass, gx, gy);
	wgpuRenderPassEncoderDraw(ctx->render_pass, pipeline == ctx->lowq_composite_pipeline ? 3 : 6, 1, 0, 0);
	if (cut) filter_ext_unscissor(ctx);
	restore_draw_pipeline(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 0, ctx->vertex_storage_bg, 0, NULL);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 2, ctx->fragment_sampler_bg, 0, NULL);
	HQM_BIND_NONE(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 1, ctx->vertex_uniform_bg, 0, NULL);
	wgpuBindGroupRelease(bg);
}
#endif

static void composite_layer(WebGPURenderContext* ctx, const float params[8]);
static void composite_filtered_params(WebGPURenderContext* ctx, const float params[8])
{
#if SCN
	scn_filtered = scn_filter_ran;
#endif
	composite_layer(ctx, params);
#if SCN
	scn_filtered = scn_filter_ran = 0;
#endif
}

static void composite_layer(WebGPURenderContext* ctx, const float params[8])
{
	filter_ext_spoil();
	if (params[0] != 0.0f || params[1] != 0.0f) g_ext.full = 1;   // no caller moves the layer
#if MSAA_SAMPLES == 1
	// Every caller passes no offset and no tint (z == 1).
	if (params[0] == 0.0f && params[1] == 0.0f && params[2] != 1.0f && lowq_can_composite(ctx))
	{
		float p20[20] = {0};
		memcpy(p20, params, 8 * sizeof(float));
		lowq_stage_draw(ctx, ctx->lowq_composite_pipeline, p20, 0.0, 0.0);
		return;
	}
#endif
	u32 params_offset = filter_uniform_push(ctx, params, 32);

	// Create bind group for composite: read filter_tex_a
	WGPUBindGroupEntry bg_entries[3] = {0};
	bg_entries[0].binding = 0;
	bg_entries[0].textureView = ctx->filter_view_a;
	bg_entries[1].binding = 1;
	bg_entries[1].sampler = ctx->filter_sampler;
	bg_entries[2].binding = 2;
	bg_entries[2].buffer = ctx->filter_uniform_ring;
	bg_entries[2].offset = params_offset;
	bg_entries[2].size = 32;

	WGPUBindGroupDescriptor bg_desc = {0};
	bg_desc.layout = ctx->composite_bgl;
	bg_desc.entryCount = 3;
	bg_desc.entries = bg_entries;
	WGPUBindGroup bg = wgpuDeviceCreateBindGroup(ctx->device, &bg_desc);

	wgpuRenderPassEncoderSetPipeline(ctx->render_pass, ctx->composite_pipeline);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 0, bg, 0, NULL);
	HQM_BIND(ctx->render_pass, 1, hqm_group(ctx));
	// composite_pipeline stencil-tests Equal, so a hard-coded 0 composited a
	// filtered object OUTSIDE any enclosing mask. Use the active clip's
	// reference; it is 0 when no clip is open, i.e. unchanged in the common case.
	wgpuRenderPassEncoderSetStencilReference(ctx->render_pass, ctx->mask_ref);
	const int cut = filter_ext_scissor(ctx, ctx->render_pass, 1.0, 1.0);
	wgpuRenderPassEncoderDraw(ctx->render_pass, 6, 1, 0, 0);
	if (cut) filter_ext_unscissor(ctx);

	// Restore normal pipeline (and the active clip with it)
	restore_draw_pipeline(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 0, ctx->vertex_storage_bg, 0, NULL);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 2, ctx->fragment_sampler_bg, 0, NULL);
	HQM_BIND_NONE(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 1, ctx->vertex_uniform_bg, 0, NULL);

	wgpuBindGroupRelease(bg);
}

// Copy the offscreen source out of filter_tex_a before run_blur's ping-pong
// overwrites it. Must run with the main pass suspended (a texture-to-texture
// copy cannot be encoded inside a render pass).
void render_webgpu_snapshot_filter_source(WebGPURenderContext* ctx)
{
#if SCN
	scn_filter_ran = 0;   // set again by the blur that follows
#endif
	if (!ctx->renderer_ok) return;
	render_webgpu_ensure_filter_resources(ctx);
	if (!g_ext.full)
	{
		// Only the rect is copied: the rest must not keep an older source.
		WGPURenderPassColorAttachment color_att = {0};
		color_att.depthSlice = WGPU_DEPTH_SLICE_UNDEFINED;
		color_att.view = ctx->filter_src_view;
		color_att.loadOp = WGPULoadOp_Clear;
		color_att.storeOp = WGPUStoreOp_Store;
		WGPURenderPassDescriptor rp_desc = {0};
		rp_desc.label = WGPU_LABEL("filter_src_clear");
		rp_desc.colorAttachmentCount = 1;
		rp_desc.colorAttachments = &color_att;
		WGPURenderPassEncoder pass = wgpuCommandEncoderBeginRenderPass(ctx->encoder, &rp_desc);
		wgpuRenderPassEncoderEnd(pass);
		wgpuRenderPassEncoderRelease(pass);
	}
	filter_ext_copy(ctx, ctx->filter_tex_a, ctx->filter_src_tex, 0.0, 0.0);
	if (ctx->filter_pad > 0) g_pad_snapped = 1;
}

// Compose the blurred filter against the snapshotted source; see compose_wgsl.
static void compose_filter(WebGPURenderContext* ctx, int kind,
	float blur_off_x, float blur_off_y,
	float c1r, float c1g, float c1b, float c1a,
	float c2r, float c2g, float c2b, float c2a,
	float strength, int variant, int knockout, int composite_source);
void render_webgpu_compose_filter(WebGPURenderContext* ctx, int kind,
	float blur_off_x, float blur_off_y,
	float c1r, float c1g, float c1b, float c1a,
	float c2r, float c2g, float c2b, float c2a,
	float strength, int variant, int knockout, int composite_source)
{
	if (!ctx->renderer_ok) return;
#if SCN
	scn_filtered = scn_filter_ran;
#endif
	compose_filter(ctx, kind, blur_off_x, blur_off_y, c1r, c1g, c1b, c1a, c2r, c2g, c2b, c2a,
	               strength, variant, knockout, composite_source);
#if SCN
	scn_filtered = scn_filter_ran = 0;
#endif
}

static void compose_filter(WebGPURenderContext* ctx, int kind,
	float blur_off_x, float blur_off_y,
	float c1r, float c1g, float c1b, float c1a,
	float c2r, float c2g, float c2b, float c2a,
	float strength, int variant, int knockout, int composite_source)
{
	filter_ext_spoil();
	const double gx = ceil(fabs((double) blur_off_x) * ctx->width) + 1.0, gy = ceil(fabs((double) blur_off_y) * ctx->height) + 1.0;
	if (g_ext_reach[0] >= 0.0) { g_ext_reach[0] += gx; g_ext_reach[1] += gy; }
	// 80 bytes: color1, color2, blur_off, mode, misc — five vec4f.
	float params[20] = {0};
	params[0] = c1r; params[1] = c1g; params[2] = c1b; params[3] = c1a;
	params[4] = c2r; params[5] = c2g; params[6] = c2b; params[7] = c2a;
	params[8] = blur_off_x; params[9] = blur_off_y;
	params[12] = (float)kind;
	params[13] = (float)variant;
	params[14] = knockout ? 1.0f : 0.0f;
	params[15] = composite_source ? 1.0f : 0.0f;
	params[16] = strength;
#if MSAA_SAMPLES == 1
	if (lowq_can_composite(ctx))
	{
		lowq_stage_draw(ctx, variant == 1 && !knockout && composite_source
			? ctx->lowq_compose_atop_pipeline : ctx->lowq_compose_pipeline, params, gx, gy);
		return;
	}
#endif
	u32 params_offset = filter_uniform_push(ctx, params, 80);

	WGPUBindGroupEntry bg_entries[4] = {0};
	bg_entries[0].binding = 0;
	bg_entries[0].textureView = ctx->filter_view_a;   // blurred
	bg_entries[1].binding = 1;
	bg_entries[1].sampler = ctx->filter_sampler;
	bg_entries[2].binding = 2;
	bg_entries[2].buffer = ctx->filter_uniform_ring;
	bg_entries[2].offset = params_offset;
	bg_entries[2].size = 80;
	bg_entries[3].binding = 3;
	bg_entries[3].textureView = ctx->filter_src_view; // unblurred source

	WGPUBindGroupDescriptor bg_desc = {0};
	bg_desc.layout = ctx->compose_bgl;
	bg_desc.entryCount = 4;
	bg_desc.entries = bg_entries;
	WGPUBindGroup bg = wgpuDeviceCreateBindGroup(ctx->device, &bg_desc);

	wgpuRenderPassEncoderSetPipeline(ctx->render_pass,
		variant == 1 && !knockout && composite_source ? ctx->compose_atop_pipeline : ctx->compose_pipeline);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 0, bg, 0, NULL);
	HQM_BIND(ctx->render_pass, 1, hqm_group(ctx));
	// Same stencil-reference rule as render_webgpu_composite_filtered: honour
	// the enclosing clip mask instead of a hard-coded 0.
	wgpuRenderPassEncoderSetStencilReference(ctx->render_pass, ctx->mask_ref);
	const int cut = filter_ext_scissor(ctx, ctx->render_pass, gx, gy);
	wgpuRenderPassEncoderDraw(ctx->render_pass, 6, 1, 0, 0);
	if (cut) filter_ext_unscissor(ctx);

	restore_draw_pipeline(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 0, ctx->vertex_storage_bg, 0, NULL);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 2, ctx->fragment_sampler_bg, 0, NULL);
	HQM_BIND_NONE(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 1, ctx->vertex_uniform_bg, 0, NULL);

	wgpuBindGroupRelease(bg);
}

void render_webgpu_compose_filter_to_layer(WebGPURenderContext* ctx, int kind,
	float blur_off_x, float blur_off_y,
	float c1r, float c1g, float c1b, float c1a,
	float c2r, float c2g, float c2b, float c2a,
	float strength, int variant, int knockout, int composite_source)
{
	if (!ctx->renderer_ok || ctx->compose_layer_pipeline == NULL) return;
	// The caller's UV offset is stage px / stage size; a padded layer's UV
	// unit is (W+2P), so rescale (it stays a whole-texel offset).
	if (ctx->filter_pad > 0)
	{
		blur_off_x *= (float) ctx->width / (float) filter_tex_w(ctx);
		blur_off_y *= (float) ctx->height / (float) filter_tex_h(ctx);
	}

	filter_ext_grow(ceil(fabs((double) blur_off_x) * filter_tex_w(ctx)) + 1.0, ceil(fabs((double) blur_off_y) * filter_tex_h(ctx)) + 1.0);

	float params[20] = {0};
	params[0] = c1r; params[1] = c1g; params[2] = c1b; params[3] = c1a;
	params[4] = c2r; params[5] = c2g; params[6] = c2b; params[7] = c2a;
	params[8] = blur_off_x; params[9] = blur_off_y;
	params[12] = (float)kind;
	params[13] = (float)variant;
	params[14] = knockout ? 1.0f : 0.0f;
	params[15] = composite_source ? 1.0f : 0.0f;
	params[16] = strength;
	u32 params_offset = filter_uniform_push(ctx, params, 80);

	WGPUBindGroupEntry bg_entries[4] = {0};
	bg_entries[0].binding = 0;
	bg_entries[0].textureView = ctx->filter_view_a;   // blurred
	bg_entries[1].binding = 1;
	bg_entries[1].sampler = ctx->filter_sampler;
	bg_entries[2].binding = 2;
	bg_entries[2].buffer = ctx->filter_uniform_ring;
	bg_entries[2].offset = params_offset;
	bg_entries[2].size = 80;
	bg_entries[3].binding = 3;
	bg_entries[3].textureView = ctx->filter_src_view; // unblurred source

	WGPUBindGroupDescriptor bg_desc = {0};
	bg_desc.layout = ctx->compose_bgl;
	bg_desc.entryCount = 4;
	bg_desc.entries = bg_entries;
	WGPUBindGroup bg = wgpuDeviceCreateBindGroup(ctx->device, &bg_desc);

	WGPURenderPassColorAttachment color_att = {0};
	color_att.depthSlice = WGPU_DEPTH_SLICE_UNDEFINED;
	color_att.view = ctx->filter_view_b;
	color_att.loadOp = WGPULoadOp_Clear;
	color_att.storeOp = WGPUStoreOp_Store;
	color_att.clearValue = (WGPUColor){0, 0, 0, 0};
	WGPURenderPassDescriptor rp_desc = {0};
	rp_desc.label = WGPU_LABEL("compose_to_layer");
	rp_desc.colorAttachmentCount = 1;
	rp_desc.colorAttachments = &color_att;
	WGPURenderPassEncoder pass = wgpuCommandEncoderBeginRenderPass(ctx->encoder, &rp_desc);
	wgpuRenderPassEncoderSetPipeline(pass,
		variant == 1 && !knockout && composite_source ? ctx->compose_atop_layer_pipeline : ctx->compose_layer_pipeline);
	wgpuRenderPassEncoderSetBindGroup(pass, 0, bg, 0, NULL);
	HQM_BIND(pass, 1, hqm_none.bg);   // the mask cuts the layer when it is drawn
	filter_ext_scissor(ctx, pass, 0.0, 0.0);
	wgpuRenderPassEncoderDraw(pass, 6, 1, 0, 0);
	wgpuRenderPassEncoderEnd(pass);
	wgpuRenderPassEncoderRelease(pass);
	wgpuBindGroupRelease(bg);

	filter_ext_copy(ctx, ctx->filter_tex_b, ctx->filter_tex_a, 0.0, 0.0);
}

// Composite an ALPHA MASK (s17 P3): filter_tex_a holds the maskee layer and
// filter_src_tex the mask layer (put there by snapshot_filter_source before the
// second offscreen pass overwrote filter_tex_a). Draws maskee * mask.a over the
// resumed main pass, honouring any enclosing clip.
//
// This is ruffle's CommandList::render_alpha_mask — the arm
// apply_standard_mask_and_scroll takes when both maskee and masker are
// bitmap-cached (display_object.rs::get_render_mask). The uniform at binding 2
// holds what the mask's own alpha does to the layer's: a' = a * mask_alpha + mask_add,
// 1 and 0 when it is in the layer already.
void render_webgpu_composite_alpha_mask(WebGPURenderContext* ctx, float mask_alpha, float mask_add)
{
	if (!ctx->renderer_ok || ctx->render_pass == NULL) return;
	if (ctx->alpha_mask_pipeline == NULL) return;

	float params[20] = { mask_alpha, mask_add };
	u32 params_offset = filter_uniform_push(ctx, params, 80);

	WGPUBindGroupEntry bg_entries[4] = {0};
	bg_entries[0].binding = 0;
	bg_entries[0].textureView = ctx->filter_view_a;   // maskee layer
	bg_entries[1].binding = 1;
	bg_entries[1].sampler = ctx->filter_sampler;
	bg_entries[2].binding = 2;
	bg_entries[2].buffer = ctx->filter_uniform_ring;
	bg_entries[2].offset = params_offset;
	bg_entries[2].size = 80;
	bg_entries[3].binding = 3;
	bg_entries[3].textureView = ctx->filter_src_view; // mask layer

	WGPUBindGroupDescriptor bg_desc = {0};
	bg_desc.layout = ctx->compose_bgl;
	bg_desc.entryCount = 4;
	bg_desc.entries = bg_entries;
	WGPUBindGroup bg = wgpuDeviceCreateBindGroup(ctx->device, &bg_desc);
	if (bg == NULL) return;

	wgpuRenderPassEncoderSetPipeline(ctx->render_pass, ctx->alpha_mask_pipeline);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 0, bg, 0, NULL);
	HQM_BIND(ctx->render_pass, 1, hqm_group(ctx));
	wgpuRenderPassEncoderSetStencilReference(ctx->render_pass, ctx->mask_ref);
	wgpuRenderPassEncoderDraw(ctx->render_pass, 6, 1, 0, 0);

	restore_draw_pipeline(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 0, ctx->vertex_storage_bg, 0, NULL);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 2, ctx->fragment_sampler_bg, 0, NULL);
	HQM_BIND_NONE(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 1, ctx->vertex_uniform_bg, 0, NULL);

	wgpuBindGroupRelease(bg);
}

// ---------------------------------------------------------------------------
// DisplacementMapFilter (filters cut 2).
//
// Port of ruffle render/wgpu/shaders/filter/displacement_map.wgsl +
// render/wgpu/src/filters/displacement_map.rs, with ONE structural adaptation
// that the whole cut turns on.
//
// Ruffle draws a filtered DisplayObject into a cache texture sized to its
// render bounds *under the stage view matrix* (display_object.rs render_base),
// so its FilterSource is object-sized and every rect-relative rule in the
// shader - the map offset, the /source_size normalisation, the out-of-bounds
// test, and the REPEAT sampler that implements `wrap` - is defined on the
// OBJECT. We have one stage-sized ping-pong layer instead (filters cut 1), and
// for blur/glow/dropShadow/bevel that is provably the same computation
// (glow_pass_scaling lands byte-identical). For displacement it is NOT: a
// stage-sized port would wrap around the STAGE.
//
// So the object's screen rect is passed in as a uniform and the shader works in
// rect-local pixels: `local = frag_pixel - rect_origin` is ruffle's
// `source_pos`, `rect_size` replaces `source_size`, and the source fetch is a
// MANUAL bilinear tap with explicit wrap/clamp inside the rect (textureLoad, no
// sampler) instead of leaning on an address mode that can only wrap the whole
// texture. Everything outside the rect returns transparent, exactly like
// ruffle's fresh CommandTarget::FreshWithColor(TRANSPARENT).
//
// The tap arithmetic is deliberately the same as the CPU twin in
// avm2_bitmap.c::bd_displace_source_region / dm_sample_repeat (s15), which is
// already CI-graded against the same content through
// visual/filters/displacement_map_through_applyFilter: nearest+ClampToEdge on
// the map, the neutral vec4(0.5) = 127.5 (half a level, not 128) for a map_uv
// outside 0..1, channels read AS STORED (premultiplied both sides), and
// bilinear+repeat on the source.
static const char* displace_wgsl =
	"struct DParams {\n"
	"  color: vec4f,\n"      // mode 3 colour, straight rgb + alpha
	"  comp: vec4f,\n"       // x=componentX, y=componentY, z=mode, w=1 if the window scales
	"  rect: vec4f,\n"       // xy = rect origin (texture px), zw = rect size (px)
	"  mapinfo: vec4f,\n"    // xy = map size (px), zw = mapPoint (stage px)
	"  misc: vec4f,\n"       // xy = viewscale, zw = scaleX/scaleY
	"  texsize: vec4f,\n"    // xy = source texture size (px), zw = mode 3's band (px)
	"}\n"
	"@group(0) @binding(0) var src_tex: texture_2d<f32>;\n"
	"@group(0) @binding(1) var map_tex: texture_2d<f32>;\n"
	"@group(0) @binding(2) var<uniform> p: DParams;\n"
	"\n"
	"struct VSOut { @builtin(position) pos: vec4f, @location(0) uv: vec2f }\n"
	"\n"
	"@vertex fn vs_main(@builtin(vertex_index) vi: u32) -> VSOut {\n"
	"  var positions = array<vec2f, 6>(\n"
	"    vec2f(-1.0, -1.0), vec2f(1.0, -1.0), vec2f(-1.0, 1.0),\n"
	"    vec2f(-1.0, 1.0), vec2f(1.0, -1.0), vec2f(1.0, 1.0)\n"
	"  );\n"
	"  var uvs = array<vec2f, 6>(\n"
	"    vec2f(0.0, 1.0), vec2f(1.0, 1.0), vec2f(0.0, 0.0),\n"
	"    vec2f(0.0, 0.0), vec2f(1.0, 1.0), vec2f(1.0, 0.0)\n"
	"  );\n"
	"  var out: VSOut;\n"
	"  out.pos = vec4f(positions[vi], 0.0, 1.0);\n"
	"  out.uv = uvs[vi];\n"
	"  return out;\n"
	"}\n"
	"\n"
	// ruffle get_component(): 1=R, 2=G, 4=B, 8=A, anything else = 128 (which
	// here means "zero displacement on this axis"). componentX/Y of 0 is
	// undocumented but real - visual/filters/displacement_map's last two tiles.
	"fn get_component(m: vec4f, c: f32) -> f32 {\n"
	"  if (c == 1.0) { return m.r; }\n"
	"  if (c == 2.0) { return m.g; }\n"
	"  if (c == 4.0) { return m.b; }\n"
	"  if (c == 8.0) { return m.a; }\n"
	"  return 128.0;\n"
	"}\n"
	"\n"
	"fn wrapi(v: i32, n: i32) -> i32 {\n"
	"  let r = v % n;\n"
	"  if (r < 0) { return r + n; }\n"
	"  return r;\n"
	"}\n"
	"\n"
	// Flash's bilinear tap at q, in 1/256 px from the rect's corner: each weight
	// tx * ty is floored to 8 bits and so is the sum, for every premultiplied
	// channel. The four weights sum to less than 256, so an opaque source comes
	// out at alpha 253..255 and the stage shows through it. No channel of
	// visual/filters/displacement_map_through_filters (Flash Player 32) differs.
	// Mode "color" gives each tap outside the source the colour, so the edge blends.
	"fn sample_src(q: vec2i, mode: f32) -> vec4f {\n"
	"  let n = vec2i(p.rect.zw);\n"
	"  let o = vec2i(p.rect.xy);\n"
	"  let i = q >> vec2u(8u);\n"
	"  let t = vec2u(q & vec2i(255));\n"
	"  let f = vec2u(256u) - t;\n"
	"  let w = vec4u(f.x * f.y, t.x * f.y, f.x * t.y, t.x * t.y) >> vec4u(8u);\n"
	"  var sum = vec4u(0u);\n"
	"  for (var k = 0; k < 4; k = k + 1) {\n"
	"    var a = i + vec2i(k & 1, k >> 1u);\n"
	"    if (mode == 3.0 && (any(a < vec2i(0)) || any(a >= n))) {\n"
	"      sum += vec4u(round(vec4f(p.color.rgb, 1.0) * p.color.a * 255.0)) * w[k];\n"
	"      continue;\n"
	"    }\n"
	"    if (mode != 1.0) { a = vec2i(wrapi(a.x, n.x), wrapi(a.y, n.y)); } else { a = clamp(a, vec2i(0), n - vec2i(1)); }\n"
	"    sum += vec4u(round(textureLoad(src_tex, o + a, 0) * 255.0)) * w[k];\n"
	"  }\n"
	"  return vec4f(sum >> vec4u(8u)) / 255.0;\n"
	"}\n"
	"\n"
	"@fragment fn fs_main(@location(0) uv: vec2f) -> @location(0) vec4f {\n"
	"  let pix = uv * p.texsize.xy;\n"
	"  let local = pix - p.rect.xy;\n"
	// Outside the object's own rect there is no FilterSource at all.
	// Mode "color" also paints the band the displacement can reach.
	"  let band = p.texsize.zw;\n"
	"  if (local.x < -band.x || local.x > p.rect.z + band.x\n"
	"      || local.y < -band.y || local.y > p.rect.w + band.y) {\n"
	"    return vec4f(0.0, 0.0, 0.0, 0.0);\n"
	"  }\n"
	"  let vs = p.misc.xy;\n"
	// ruffle: map_uv = (source_pos - offset) / viewscale / map_size. When the window
	// scales the stage, Flash stretches the map over one device px more than that:
	// past the middle of the map its cells begin one px late (Flash Player 32,
	// visual/filters/displacement_map_scales_with_screen).
	"  let mu = (local.x - p.mapinfo.z) / (vs.x * p.mapinfo.x + p.comp.w);\n"
	"  let mv = (local.y - p.mapinfo.w) / (vs.y * p.mapinfo.y + p.comp.w);\n"
	"  var cv = vec2f(128.0, 128.0);\n"
	"  if (mu >= 0.0 && mu <= 1.0 && mv >= 0.0 && mv <= 1.0) {\n"
	"    let mw = i32(p.mapinfo.x);\n"
	"    let mh = i32(p.mapinfo.y);\n"
	"    let mx = clamp(i32(floor(mu * p.mapinfo.x)), 0, mw - 1);\n"
	"    let my = clamp(i32(floor(mv * p.mapinfo.y)), 0, mh - 1);\n"
	"    let mc = textureLoad(map_tex, vec2i(mx, my), 0) * 255.0;\n"
	"    cv = vec2f(get_component(mc, p.comp.x), get_component(mc, p.comp.y));\n"
	"  }\n"
	"  let c = vec2i(floor(local)) * 256;\n"
	"  var q = c + vec2i(floor((cv - vec2f(128.0)) * vec2f(p.misc.z, p.misc.w) * vs + vec2f(0.5)));\n"
	"  let oob = (q < vec2i(0)) | (q >= vec2i(p.rect.zw) * 256);\n"
	"  let mode = p.comp.z;\n"
	// Mode "ignore", axis by axis: back to the own pixel, but with the fraction
	// of the displaced position (Flash Player 32, regression/avm2_displacement_modes).
	"  if (mode == 2.0) { q = select(q, c | (q & vec2i(255)), oob); }\n"
	"  return sample_src(q, mode);\n"
	"}\n";

// Lazily built on the first displacement filter in the movie: an AVM2 movie
// that never uses one pays nothing (no pipeline, no map texture).
static void ensure_displace_resources(WebGPURenderContext* ctx)
{
	if (ctx->displace_resources_created) return;
	ctx->displace_resources_created = 1;

	WGPUBindGroupLayoutEntry entries[3] = {0};
	entries[0].binding = 0;
	entries[0].visibility = WGPUShaderStage_Fragment;
	entries[0].texture.sampleType = WGPUTextureSampleType_Float;
	entries[0].texture.viewDimension = WGPUTextureViewDimension_2D;
	entries[1].binding = 1;
	entries[1].visibility = WGPUShaderStage_Fragment;
	entries[1].texture.sampleType = WGPUTextureSampleType_Float;
	entries[1].texture.viewDimension = WGPUTextureViewDimension_2D;
	entries[2].binding = 2;
	entries[2].visibility = WGPUShaderStage_Fragment;
	entries[2].buffer.type = WGPUBufferBindingType_Uniform;
	entries[2].buffer.minBindingSize = 96;

	WGPUBindGroupLayoutDescriptor bgl_desc = {0};
	bgl_desc.entryCount = 3;
	bgl_desc.entries = entries;
	ctx->displace_bgl = wgpuDeviceCreateBindGroupLayout(ctx->device, &bgl_desc);

	WGPUPipelineLayoutDescriptor pl_desc = {0};
	pl_desc.bindGroupLayoutCount = 1;
	pl_desc.bindGroupLayouts = &ctx->displace_bgl;
	ctx->displace_pipeline_layout = wgpuDeviceCreatePipelineLayout(ctx->device, &pl_desc);

	WGPUShaderModule sm = create_shader(ctx->device, displace_wgsl, "displace_shader");

	WGPUColorTargetState ct = {0};
	ct.format = ctx->surface_format;
	ct.writeMask = WGPUColorWriteMask_All;
	WGPUBlendState blend = {0};
	blend.color.srcFactor = WGPUBlendFactor_One;
	blend.color.dstFactor = WGPUBlendFactor_Zero;
	blend.color.operation = WGPUBlendOperation_Add;
	blend.alpha.srcFactor = WGPUBlendFactor_One;
	blend.alpha.dstFactor = WGPUBlendFactor_Zero;
	blend.alpha.operation = WGPUBlendOperation_Add;
	ct.blend = &blend;

	WGPUFragmentState fs = {0};
	fs.module = sm;
	fs.entryPoint = WGPU_LABEL("fs_main");
	fs.targetCount = 1;
	fs.targets = &ct;

	WGPURenderPipelineDescriptor rpd = {0};
	rpd.label = WGPU_LABEL("displace_pipeline");
	rpd.layout = ctx->displace_pipeline_layout;
	rpd.vertex.module = sm;
	rpd.vertex.entryPoint = WGPU_LABEL("vs_main");
	rpd.fragment = &fs;
	rpd.primitive.topology = WGPUPrimitiveTopology_TriangleList;
	// The ping-pong targets (filter_tex_a/b) are single-sampled, exactly like
	// the blur pipeline next door; MSAA_SAMPLES belongs to the OFFSCREEN pass
	// that produced them, never to a filter pass.
	rpd.multisample.count = 1;
	rpd.multisample.mask = 0xFFFFFFFF;
	ctx->displace_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rpd);
	wgpuShaderModuleRelease(sm);
}

// Upload the filter's map BitmapData into a dedicated RGBA8 texture. Format is
// pinned to RGBA8Unorm (not ctx->surface_format) so the byte order below is the
// channel order the shader reads, whatever the swapchain happens to be. Pixels
// are premultiplied ARGB u32, exactly as Avm2BitmapDataExt stores them and as
// bd_displace_source_region reads them.
static void upload_displace_map(WebGPURenderContext* ctx,
	const uint32_t* argb_pixels, u32 map_w, u32 map_h)
{
	// A new texture for every pass: queue writes land before the frame's encoder
	// runs, so a reused one would give every filter of the frame the last map.
	if (ctx->displace_map_view) wgpuTextureViewRelease(ctx->displace_map_view);
	if (ctx->displace_map_tex) wgpuTextureRelease(ctx->displace_map_tex);
	ctx->displace_map_view = NULL;
	ctx->displace_map_tex = NULL;
	WGPUTextureDescriptor td = {0};
	td.label = WGPU_LABEL("displace_map");
	td.dimension = WGPUTextureDimension_2D;
	td.size = (WGPUExtent3D){map_w, map_h, 1};
	td.format = WGPUTextureFormat_RGBA8Unorm;
	td.mipLevelCount = 1;
	td.sampleCount = 1;
	td.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
	ctx->displace_map_tex = wgpuDeviceCreateTexture(ctx->device, &td);
	WGPUTextureViewDescriptor vd = {0};
	vd.mipLevelCount = 1;
	vd.arrayLayerCount = 1;
	ctx->displace_map_view = wgpuTextureCreateView(ctx->displace_map_tex, &vd);

	size_t n = (size_t)map_w * (size_t)map_h;
	u8* temp = (u8*)malloc(n * 4);
	if (temp == NULL) return;
	u32* dst = (u32*)temp;
	for (size_t i = 0; i < n; i++)
	{
		u32 argb = argb_pixels[i];
		u32 a = (argb >> 24) & 0xFF;
		u32 r = (argb >> 16) & 0xFF;
		u32 g = (argb >> 8) & 0xFF;
		u32 b = argb & 0xFF;
		dst[i] = r | (g << 8) | (b << 16) | (a << 24);
	}
	WGPUTexelCopyTextureInfo dest = {0};
	dest.texture = ctx->displace_map_tex;
	dest.origin = (WGPUOrigin3D){0, 0, 0};
	WGPUTexelCopyBufferLayout layout = {0};
	layout.bytesPerRow = map_w * 4;
	layout.rowsPerImage = map_h;
	WGPUExtent3D extent = {map_w, map_h, 1};
	wgpuQueueWriteTexture(ctx->queue, &dest, temp, n * 4, &layout, &extent);
	free(temp);
}

// One DisplacementMapFilter pass over the offscreen layer: filter_tex_a ->
// filter_tex_b, then copied back so the ping-pong invariant ("the layer always
// ends up in filter_tex_a") holds and the pass chains with run_blur.
//
// rect_* are the filtered object's screen rect in RENDER-TARGET pixels
// (ruffle's cache-texture geometry); map_point is in STAGE pixels, as the AS
// property is; viewscale is the stage view matrix's scale, the same factor
// run_blur applies to blur sizes.
void render_webgpu_run_displacement(WebGPURenderContext* ctx,
	const uint32_t* map_pixels, u32 map_w, u32 map_h,
	float rect_x, float rect_y, float rect_w, float rect_h,
	float map_point_x, float map_point_y,
	float scale_x, float scale_y, float viewscale,
	int comp_x, int comp_y, int mode,
	float cr, float cg, float cb, float ca)
{
	if (!ctx->renderer_ok) return;
	if (map_pixels == NULL || map_w == 0 || map_h == 0) return;
	if (rect_w < 1.0f || rect_h < 1.0f) return;
	render_webgpu_ensure_filter_resources(ctx);
	ensure_displace_resources(ctx);
	if (ctx->displace_pipeline == NULL) return;
	upload_displace_map(ctx, map_pixels, map_w, map_h);
	if (ctx->displace_map_view == NULL) return;

	// 96 bytes: color, comp, rect, mapinfo, misc, texsize - six vec4f.
	float params[24] = {0};
	params[0] = cr; params[1] = cg; params[2] = cb; params[3] = ca;
	params[4] = (float)comp_x; params[5] = (float)comp_y; params[6] = (float)mode;
	params[7] = viewscale != 1.0f ? 1.0f : 0.0f;
	params[8] = rect_x; params[9] = rect_y; params[10] = rect_w; params[11] = rect_h;
	params[12] = (float)map_w; params[13] = (float)map_h;
	params[14] = map_point_x; params[15] = map_point_y;
	params[16] = viewscale; params[17] = viewscale;
	params[18] = scale_x; params[19] = scale_y;
	// Padded layer: the rect is in STAGE px; the layer's stage window starts
	// at the integer (P, P), so the shift is exact.
	params[8] += (float) ctx->filter_pad; params[9] += (float) ctx->filter_pad;
	params[20] = (float)filter_tex_w(ctx); params[21] = (float)filter_tex_h(ctx);
	if (mode == 3)
	{
		// The band of mode "color": the longest displacement the map's own values
		// give, the same on both sides (Flash Player 32, regression/
		// avm2_displacement_modes: values 100 to 156 at scale 50 give 5 px, 0 to 255 give 25).
		const int shift[2] = { comp_x == 1 ? 16 : comp_x == 2 ? 8 : comp_x == 4 ? 0 : comp_x == 8 ? 24 : -1,
		                       comp_y == 1 ? 16 : comp_y == 2 ? 8 : comp_y == 4 ? 0 : comp_y == 8 ? 24 : -1 };
		const float scale[2] = { scale_x, scale_y };
		for (int axis = 0; axis < 2; axis++)
		{
			int far = 0;
			for (size_t i = 0; shift[axis] >= 0 && i < (size_t) map_w * map_h; i++)
			{
				const int d = abs((int) ((map_pixels[i] >> shift[axis]) & 0xFF) - 128);
				if (d > far) far = d;
			}
			params[22 + axis] = floorf((float) far * fabsf(scale[axis] * viewscale) / 256.0f);
		}
	}
	u32 params_offset = filter_uniform_push(ctx, params, 96);
	// A pixel reads at most half the scale away; "wrap" and "clamp" can fill all of
	// the object's rect, "color" a band around it too.
	g_ext_reach[0] = -1.0;
	filter_ext_add(params[8], params[9], params[8] + params[10], params[9] + params[11]);
	filter_ext_grow(ceil(0.5 * fabs((double) scale_x * viewscale)) + 2.0, ceil(0.5 * fabs((double) scale_y * viewscale)) + 2.0);

	WGPUBindGroupEntry bg_entries[3] = {0};
	bg_entries[0].binding = 0;
	bg_entries[0].textureView = ctx->filter_view_a;
	bg_entries[1].binding = 1;
	bg_entries[1].textureView = ctx->displace_map_view;
	bg_entries[2].binding = 2;
	bg_entries[2].buffer = ctx->filter_uniform_ring;
	bg_entries[2].offset = params_offset;
	bg_entries[2].size = 96;

	WGPUBindGroupDescriptor bg_desc = {0};
	bg_desc.layout = ctx->displace_bgl;
	bg_desc.entryCount = 3;
	bg_desc.entries = bg_entries;
	WGPUBindGroup bg = wgpuDeviceCreateBindGroup(ctx->device, &bg_desc);

	WGPURenderPassColorAttachment color_att = {0};
	color_att.depthSlice = WGPU_DEPTH_SLICE_UNDEFINED;
	color_att.view = ctx->filter_view_b;
	color_att.loadOp = WGPULoadOp_Clear;
	color_att.storeOp = WGPUStoreOp_Store;
	color_att.clearValue = (WGPUColor){0, 0, 0, 0};

	WGPURenderPassDescriptor rp_desc = {0};
	rp_desc.label = WGPU_LABEL("displace");
	rp_desc.colorAttachmentCount = 1;
	rp_desc.colorAttachments = &color_att;

	WGPURenderPassEncoder pass = wgpuCommandEncoderBeginRenderPass(ctx->encoder, &rp_desc);
	wgpuRenderPassEncoderSetPipeline(pass, ctx->displace_pipeline);
	wgpuRenderPassEncoderSetBindGroup(pass, 0, bg, 0, NULL);
	filter_ext_scissor(ctx, pass, 0.0, 0.0);
	wgpuRenderPassEncoderDraw(pass, 6, 1, 0, 0);
	wgpuRenderPassEncoderEnd(pass);
	wgpuRenderPassEncoderRelease(pass);
	wgpuBindGroupRelease(bg);

	// Back into filter_tex_a. Both ping-pong textures carry CopySrc|CopyDst
	// (see render_webgpu_ensure_filter_resources), and this runs with the main
	// pass suspended, so the copy is legal here for the same reason
	// render_webgpu_snapshot_filter_source's is.
	filter_ext_copy(ctx, ctx->filter_tex_b, ctx->filter_tex_a, 0.0, 0.0);
}

// ---------------------------------------------------------------------------
// ColorMatrixFilter pass (s25 w2-avm2-cm-copyfrom)
// ---------------------------------------------------------------------------
// The integers of flash_color_matrix.h. One texel out, read with its partner in
// the pair (no sampler, no filtering), filter_tex_a -> filter_tex_b,
// then copied back like the displacement pass so the ping-pong invariant
// ("the layer ends up in filter_tex_a") holds and it chains with run_blur.
//
// Resources are file-static and lazily built on the first colour-matrix
// filter (a movie that never uses one pays nothing). They hang off the device
// they were made on, and are released in render_webgpu_free.
static const char* color_matrix_wgsl =
	"struct CMParams { r: vec4f, g: vec4f, b: vec4f, a: vec4f, bias: vec4f }\n"
	"@group(0) @binding(0) var src_tex: texture_2d<f32>;\n"
	"@group(0) @binding(1) var<uniform> p: CMParams;\n"
	"struct VSOut { @builtin(position) pos: vec4f }\n"
	"@vertex fn vs_main(@builtin(vertex_index) vi: u32) -> VSOut {\n"
	"  var positions = array<vec2f, 6>(\n"
	"    vec2f(-1.0, -1.0), vec2f(1.0, -1.0), vec2f(-1.0, 1.0),\n"
	"    vec2f(-1.0, 1.0), vec2f(1.0, -1.0), vec2f(1.0, 1.0)\n"
	"  );\n"
	"  var out: VSOut;\n"
	"  out.pos = vec4f(positions[vi], 0.0, 1.0);\n"
	"  return out;\n"
	"}\n"
	"fn cm_row(m: vec4f, bias: f32, s: vec4i, alone: bool) -> u32 {\n"
	"  if (alone) { return u32(clamp(floor(dot(m, vec4f(s)) + bias + 0.5), 0.0, 255.0)); }\n"
	"  let k = vec4i(clamp(floor(m * 2048.0 + 0.5), vec4f(-8000000.0), vec4f(8000000.0)));\n"
	"  let t = (k * s) >> vec4u(8u);\n"
	"  let v = (t.x + t.y + t.z + t.w + i32(floor(clamp(bias, -65536.0, 65536.0) * 8.0)) + 4) >> 3u;\n"
	"  return u32(clamp(v, 0, 255));\n"
	"}\n"
	"@fragment fn fs_main(@builtin(position) fp: vec4f) -> @location(0) vec4f {\n"
	"  let src = textureLoad(src_tex, vec2i(i32(fp.x), i32(fp.y)), 0);\n"
	"  if (p.bias.w > 32768.0 && src.a <= 0.0) { return vec4f(0.0); }\n"
	"  var bias = p.bias;\n"
	// s31 w1-lowq-pixels: on a transparent texel Flash adds the GREEN offset
	// into red (wrapping at 256) and leaves green 0 (FP32: every cell of
	// visual/filters/color_matrix_transparent; twin of avm2_bitmap.c
	// color_matrix_pixel).
	"  if (bias.w > 32768.0) { bias.w = bias.w - 65536.0; }\n"
	"  if (src.a <= 0.0) {\n"
	"    let rg = bias.x + bias.y; bias.x = rg - 256.0 * max(floor(rg / 256.0), 0.0); bias.y = 0.0;\n"
	"    let c = clamp(bias / 255.0, vec4f(0.0), vec4f(1.0));\n"
	"    return vec4f(c.rgb * c.a, c.a);\n"
	"  }\n"
	// flash_color_matrix.h.
	"  let px = vec4u(round(src * 255.0));\n"
	"  let s = vec4i(vec4u(min((px.rgb * unmul_factor[px.a] + 0xFFFFu) >> vec3u(16u), vec3u(255u)), px.a));\n"
	"  if (all(p.r == vec4f(1.0, 0.0, 0.0, 0.0)) && all(p.g == vec4f(0.0, 1.0, 0.0, 0.0))\n"
	"      && all(p.b == vec4f(0.0, 0.0, 1.0, 0.0)) && all(p.a == vec4f(0.0, 0.0, 0.0, 1.0)) && all(bias == vec4f(0.0))) { return src; }\n"
	"  let alone = textureLoad(src_tex, vec2i(i32(fp.x) ^ 1, i32(fp.y)), 0).a <= 0.0;\n"
	"  let c = vec4u(cm_row(p.r, bias.x, s, alone), cm_row(p.g, bias.y, s, alone),\n"
	"                cm_row(p.b, bias.z, s, alone), cm_row(p.a, bias.w, s, alone));\n"
	"  return vec4f(vec4u(c.rgb * c.a / 255u, c.a)) / 255.0;\n"
	"}\n";

static WGPUDevice          g_cm_device;
static WGPUBindGroupLayout g_cm_bgl;
static WGPUPipelineLayout  g_cm_pipeline_layout;
static WGPURenderPipeline  g_cm_pipeline;

static void release_color_matrix_resources(void)
{
	if (g_cm_pipeline) wgpuRenderPipelineRelease(g_cm_pipeline);
	if (g_cm_pipeline_layout) wgpuPipelineLayoutRelease(g_cm_pipeline_layout);
	if (g_cm_bgl) wgpuBindGroupLayoutRelease(g_cm_bgl);
	g_cm_pipeline = NULL;
	g_cm_pipeline_layout = NULL;
	g_cm_bgl = NULL;
	g_cm_device = NULL;
}

static void ensure_color_matrix_resources(WebGPURenderContext* ctx)
{
	if (g_cm_device == ctx->device && g_cm_pipeline != NULL) return;
	release_color_matrix_resources();
	g_cm_device = ctx->device;

	WGPUBindGroupLayoutEntry entries[2] = {0};
	entries[0].binding = 0;
	entries[0].visibility = WGPUShaderStage_Fragment;
	entries[0].texture.sampleType = WGPUTextureSampleType_Float;
	entries[0].texture.viewDimension = WGPUTextureViewDimension_2D;
	entries[1].binding = 1;
	entries[1].visibility = WGPUShaderStage_Fragment;
	entries[1].buffer.type = WGPUBufferBindingType_Uniform;
	entries[1].buffer.minBindingSize = 80;

	WGPUBindGroupLayoutDescriptor bgl_desc = {0};
	bgl_desc.entryCount = 2;
	bgl_desc.entries = entries;
	g_cm_bgl = wgpuDeviceCreateBindGroupLayout(ctx->device, &bgl_desc);

	WGPUPipelineLayoutDescriptor pl_desc = {0};
	pl_desc.bindGroupLayoutCount = 1;
	pl_desc.bindGroupLayouts = &g_cm_bgl;
	g_cm_pipeline_layout = wgpuDeviceCreatePipelineLayout(ctx->device, &pl_desc);

	// The factor table goes in front of the source.
	static char src[256 * 12 + 8192];
	size_t len = (size_t) snprintf(src, sizeof(src), "const unmul_factor = array<u32, 256>(");
	for (int i = 0; i < 256; i++) len += (size_t) snprintf(src + len, sizeof(src) - len, "%uu,", FLASH_PREMUL_FACTOR[i]);
	len += (size_t) snprintf(src + len, sizeof(src) - len, ");\n%s", color_matrix_wgsl);
	assert(len < sizeof(src));
	WGPUShaderModule sm = create_shader(ctx->device, src, "color_matrix_shader");

	WGPUColorTargetState ct = {0};
	ct.format = ctx->surface_format;
	ct.writeMask = WGPUColorWriteMask_All;
	WGPUBlendState blend = {0};
	blend.color.srcFactor = WGPUBlendFactor_One;
	blend.color.dstFactor = WGPUBlendFactor_Zero;
	blend.color.operation = WGPUBlendOperation_Add;
	blend.alpha.srcFactor = WGPUBlendFactor_One;
	blend.alpha.dstFactor = WGPUBlendFactor_Zero;
	blend.alpha.operation = WGPUBlendOperation_Add;
	ct.blend = &blend;

	WGPUFragmentState fs = {0};
	fs.module = sm;
	fs.entryPoint = WGPU_LABEL("fs_main");
	fs.targetCount = 1;
	fs.targets = &ct;

	WGPURenderPipelineDescriptor rpd = {0};
	rpd.label = WGPU_LABEL("color_matrix_pipeline");
	rpd.layout = g_cm_pipeline_layout;
	rpd.vertex.module = sm;
	rpd.vertex.entryPoint = WGPU_LABEL("vs_main");
	rpd.fragment = &fs;
	rpd.primitive.topology = WGPUPrimitiveTopology_TriangleList;
	// Single-sampled, like every pass over the ping-pong pair (see the
	// displacement pipeline above); MSAA_SAMPLES is the offscreen pass's.
	rpd.multisample.count = 1;
	rpd.multisample.mask = 0xFFFFFFFF;
	g_cm_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rpd);
	wgpuShaderModuleRelease(sm);
}

// s27 w2-applyfilter-cm: one-shot "keep empty texels empty" for the NEXT
// run_color_matrix. A matrix with an alpha bias > 0 would otherwise give every
// a = 0 texel of the stage-sized layer alpha = bias (our pass pins the
// unpremultiplied colour of an empty texel to 0) and paint the bias over the
// whole stage. Flash and Ruffle run the pass on a cache bounded to the
// object, and Ruffle's unguarded divide leaves a = 0 texels empty (exporter);
// with the flag set, a = 0 texels stay (0,0,0,0). Signalled to the shader by
// lifting the alpha bias by 65536 (a real bias is far below 32768), so the
// pipeline and its uniform layout are unchanged.
static int g_cm_keep_empty = 0;
void render_webgpu_set_cm_keep_empty(WebGPURenderContext* ctx, int on)
{
	(void)ctx;
	g_cm_keep_empty = on ? 1 : 0;
}

// s27 w2b-avm1-applyfilter-flash: one-shot "the object's cache rect" for the
// NEXT run_color_matrix, in DEVICE pixels (inclusive; the filter pad is added
// here). Flash runs a CM pass over the object's whole cache bitmap, so an
// alpha bias tints the EMPTY texels inside it (FP32 capture of
// regression/avm1_po3_color_matrix_live: the 20 px gap between quadrant 2's
// two bars reads (127,127,255), and so do column 170 / row 50 -- the cache
// spans floor(xmin)..floor(xmax) of the 110..170 x 10..50 px bounds), while
// texels outside it stay empty. With the rect set, the keep-empty pass runs
// as before and a second, scissored pass without keep-empty rewrites the
// rect, so the result is identical outside it.
static int g_cm_bias_rect_on = 0;
static int g_cm_bias_rect[4];
void render_webgpu_set_cm_bias_rect(WebGPURenderContext* ctx, int x0, int y0, int x1, int y1)
{
	(void)ctx;
	g_cm_bias_rect_on = 1;
	g_cm_bias_rect[0] = x0; g_cm_bias_rect[1] = y0;
	g_cm_bias_rect[2] = x1; g_cm_bias_rect[3] = y1;
}

void render_webgpu_run_color_matrix(WebGPURenderContext* ctx, const float* m20)
{
	int keep_empty = g_cm_keep_empty;
	g_cm_keep_empty = 0;
	int bias_rect = g_cm_bias_rect_on;
	g_cm_bias_rect_on = 0;
	// An alpha offset paints the empty texels: all of them, or the object's rect.
	if (m20 != NULL && m20[19] > 0.0f && !keep_empty) g_ext.full = 1;
	if (bias_rect)
		filter_ext_add((double) g_cm_bias_rect[0] + ctx->filter_pad, (double) g_cm_bias_rect[1] + ctx->filter_pad,
		               (double) g_cm_bias_rect[2] + ctx->filter_pad + 1.0, (double) g_cm_bias_rect[3] + ctx->filter_pad + 1.0);
	if (!ctx->renderer_ok || m20 == NULL) return;
#if SCN
	scn_filter_ran = g_ext.full || !g_ext.empty;
	if (m20[19] > 0.0f) g_ext_reach[0] = -1.0;   // it fills more than what was painted
#endif
	render_webgpu_ensure_filter_resources(ctx);
	ensure_color_matrix_resources(ctx);
	if (g_cm_pipeline == NULL) return;

	// Rows r, g, b, a (the four multipliers), then the bias column.
	float params[20];
	for (int row = 0; row < 4; row++)
	{
		for (int col = 0; col < 4; col++) params[row * 4 + col] = m20[row * 5 + col];
		params[16 + row] = m20[row * 5 + 4];
	}
	u32 rect_params_offset = 0;
	if (keep_empty && bias_rect) rect_params_offset = filter_uniform_push(ctx, params, 80);
	else bias_rect = 0;
	if (keep_empty) params[19] += 65536.0f;
	u32 params_offset = filter_uniform_push(ctx, params, 80);

	WGPUBindGroupEntry bg_entries[2] = {0};
	bg_entries[0].binding = 0;
	bg_entries[0].textureView = ctx->filter_view_a;
	bg_entries[1].binding = 1;
	bg_entries[1].buffer = ctx->filter_uniform_ring;
	bg_entries[1].offset = params_offset;
	bg_entries[1].size = 80;

	WGPUBindGroupDescriptor bg_desc = {0};
	bg_desc.layout = g_cm_bgl;
	bg_desc.entryCount = 2;
	bg_desc.entries = bg_entries;
	WGPUBindGroup bg = wgpuDeviceCreateBindGroup(ctx->device, &bg_desc);

	WGPURenderPassColorAttachment color_att = {0};
	color_att.depthSlice = WGPU_DEPTH_SLICE_UNDEFINED;
	color_att.view = ctx->filter_view_b;
	color_att.loadOp = WGPULoadOp_Clear;
	color_att.storeOp = WGPUStoreOp_Store;
	color_att.clearValue = (WGPUColor){0, 0, 0, 0};

	WGPURenderPassDescriptor rp_desc = {0};
	rp_desc.label = WGPU_LABEL("color_matrix");
	rp_desc.colorAttachmentCount = 1;
	rp_desc.colorAttachments = &color_att;

	WGPURenderPassEncoder pass = wgpuCommandEncoderBeginRenderPass(ctx->encoder, &rp_desc);
	wgpuRenderPassEncoderSetPipeline(pass, g_cm_pipeline);
	wgpuRenderPassEncoderSetBindGroup(pass, 0, bg, 0, NULL);
	filter_ext_scissor(ctx, pass, 0.0, 0.0);
	wgpuRenderPassEncoderDraw(pass, 6, 1, 0, 0);
	wgpuRenderPassEncoderEnd(pass);
	wgpuRenderPassEncoderRelease(pass);
	wgpuBindGroupRelease(bg);

	if (bias_rect)
	{
		// The bias rect: the same matrix WITHOUT keep-empty, scissored to the
		// object's cache rect, over the keep-empty result.
		int P = ctx->filter_pad;
		int tw = (int) filter_tex_w(ctx), th = (int) filter_tex_h(ctx);
		int x0 = g_cm_bias_rect[0] + P, y0 = g_cm_bias_rect[1] + P;
		int x1 = g_cm_bias_rect[2] + P + 1, y1 = g_cm_bias_rect[3] + P + 1;
		if (x0 < 0) x0 = 0;
		if (y0 < 0) y0 = 0;
		if (x1 > tw) x1 = tw;
		if (y1 > th) y1 = th;
		if (x1 > x0 && y1 > y0)
		{
			bg_entries[1].offset = rect_params_offset;
			WGPUBindGroup bg2 = wgpuDeviceCreateBindGroup(ctx->device, &bg_desc);
			color_att.loadOp = WGPULoadOp_Load;
			WGPURenderPassEncoder p2 = wgpuCommandEncoderBeginRenderPass(ctx->encoder, &rp_desc);
			wgpuRenderPassEncoderSetPipeline(p2, g_cm_pipeline);
			wgpuRenderPassEncoderSetBindGroup(p2, 0, bg2, 0, NULL);
			wgpuRenderPassEncoderSetScissorRect(p2, (uint32_t) x0, (uint32_t) y0,
			                                    (uint32_t) (x1 - x0), (uint32_t) (y1 - y0));
			wgpuRenderPassEncoderDraw(p2, 6, 1, 0, 0);
			wgpuRenderPassEncoderEnd(p2);
			wgpuRenderPassEncoderRelease(p2);
			wgpuBindGroupRelease(bg2);
		}
	}

	// Back into filter_tex_a (same legality argument as the displacement pass).
	filter_ext_copy(ctx, ctx->filter_tex_b, ctx->filter_tex_a, 0.0, 0.0);
}

// ---------------------------------------------------------------------------
// The bitmap of an object with a 3D property. Flash paints such an object flat, one
// texel per local pixel, and stretches that over the projected quad, from the centre
// of the first texel to the centre of the last, with a bilinear filter (FP32,
// regression/avm2_turned_paint, avm2_turned_text). Between begin and end every draw
// lands in the bitmap, whose own stage is the box (x0, y0, w, h), in whole pixels of
// the object's space. At LOW the bitmap is read with the nearest texel. With `filters`
// the filter layer (filter_tex_*) is the bitmap's size too while it is open, so filters
// in it run on the flat picture (regression/avm2_turned_layers_*). The textures are kept
// from frame to frame by size, so an object that stays the same size allocates nothing.
// Not nested; the caller draws the geometry itself when begin returns 0.
// ---------------------------------------------------------------------------
#define TURNED_LAYER_MAX 64
#define TURNED_LAYER_TEXELS (4u << 20)

typedef struct
{
	u32 w, h;
	u32 frame;   // the frame that used it last
	WGPUTexture tex, msaa, ds;
	WGPUTextureView view, msaa_view, ds_view;
	WGPUBuffer stage_buf, quad_buf;
	WGPUBindGroup stage_bg, quad_bg;
	FilterPadSet filters;   // made on first use
} TurnedLayer;

static TurnedLayer g_turned_layers[TURNED_LAYER_MAX];
static u32 g_turned_frame = 1;
static WGPURenderPipeline g_turned_pipeline;
static WGPUSampler g_turned_sampler;
static struct
{
	TurnedLayer* open;
	int width, height;
	float x0, y0, scale;   // the box's corner (twips); the outer stage_scale
	const float* stage;
	float stage_copy[16], own[16];
	WGPUBindGroup uniform_bg;
	WGPUTextureView view, msaa, ds;
	u32 mask_ref;
	int mask_capture_depth;
	int filters, offscreen_depth, child_layer_open, nested_level, filter_pad;
	FilterSurface surface;
	LowqBox box;
} g_turned;

static void turned_layers_new_frame(void)
{
	g_turned_frame++;
	note_pass_target(NULL, NULL, NULL);
}

// The quad (FP32, regression/avm2_turned_layers_*): its outline is filled like any
// shape's, corners on whole pixels at LOW and on quarters at HIGH, while the picture in
// it is read half a pixel off. `pts`: the outline, clipped to the target, relative to
// `box`; `inv`: pixel (relative to `box`) -> texel, homogeneous.
#define TURNED_QUAD_POINTS 12
#define TURNED_QUAD_FLOATS (12 + 4 + 4 + TURNED_QUAD_POINTS * 4)
static const char* turned_layer_wgsl =
	HQM_WGSL("1")
	"struct Q { inv: array<vec4f, 3>, box: vec4f, size: vec4f, pts: array<vec4f, 12> };\n"
	"@group(0) @binding(0) var tex: texture_2d<f32>;\n"
	"@group(0) @binding(1) var samp: sampler;\n"
	"@group(0) @binding(2) var<uniform> q: Q;\n"
	"@vertex fn vs_main(@builtin(vertex_index) vi: u32) -> @builtin(position) vec4f {\n"
	"  var c = array<vec2f, 6>(vec2f(0.0, 0.0), vec2f(1.0, 0.0), vec2f(0.0, 1.0),\n"
	"                          vec2f(1.0, 0.0), vec2f(1.0, 1.0), vec2f(0.0, 1.0));\n"
	"  let p = mix(q.box.xy, q.box.zw, c[vi]) / q.size.zw;\n"
	"  return vec4f(p.x * 2.0 - 1.0, 1.0 - p.y * 2.0, 0.0, 1.0);\n"
	"}\n"
	"fn span(y: f32) -> vec2f {\n"
	"  var r = vec2f(1e9, -1e9);\n"
	"  for (var i = 0; i < 12; i++) {\n"
	"    let e = q.pts[i];\n"
	"    if (min(e.y, e.w) <= y && y < max(e.y, e.w)) {\n"
	"      let x = e.x + (e.z - e.x) * ((y - e.y) / (e.w - e.y));\n"
	"      r = vec2f(min(r.x, x), max(r.y, x));\n"
	"    }\n"
	"  }\n"
	"  return r;\n"
	"}\n"
	"@fragment fn fs_main(@builtin(position) pos: vec4f) -> @location(0) vec4f {\n"
	"  let p = floor(pos.xy) - q.box.xy;\n"
#if MSAA_SAMPLES == 1
	"  let s = round(span(p.y));\n"   // ties to even
	"  let cov = select(0.0, 1.0, s.x <= p.x && p.x < s.y);\n"
#else
	"  var cov = 0.0;\n"
	"  for (var k = 0; k < 4; k++) {\n"
	"    let s = span(p.y + f32(k) * 0.25);\n"
	"    cov += clamp(min(p.x + 1.0, s.y) - max(p.x, s.x), 0.0, 1.0);\n"
	"  }\n"
	"  cov = floor(cov * 4.0 + 0.5) / 16.0;\n"
#if HQM
	HQ_PICK("  cov = cov * hqm_at(vec2i(pos.xy));\n", "")
#endif
#endif
	"  let h = vec3f(p + 0.5, 1.0);\n"
	"  let w = dot(q.inv[2].xyz, h);\n"
	"  if (cov == 0.0 || w <= 0.0) { discard; }\n"
	"  let t = vec2f(dot(q.inv[0].xyz, h), dot(q.inv[1].xyz, h)) / w;\n"
	"  return textureSampleLevel(tex, samp, t / q.size.xy, 0.0) * cov;\n"
	"}\n";

// Clips the polygon p[0..n) of (x, y, w) to a x + b y + c w >= 0. At most one more point.
static int turned_clip(double p[][3], int n, double a, double b, double c)
{
	double o[TURNED_QUAD_POINTS + 1][3];
	int k = 0;
	for (int i = 0; i < n; i++)
	{
		const double* u = p[i];
		const double* v = p[(i + 1) % n];
		const double du = a * u[0] + b * u[1] + c * u[2], dv = a * v[0] + b * v[1] + c * v[2];
		if (du >= 0.0) { memcpy(o[k++], u, sizeof(o[0])); }
		if ((du >= 0.0) != (dv >= 0.0))
		{
			const double t = du / (du - dv);
			for (int j = 0; j < 3; j++) o[k][j] = u[j] + (v[j] - u[j]) * t;
			k++;
		}
		if (k >= TURNED_QUAD_POINTS) break;
	}
	memcpy(p, o, sizeof(o[0]) * (size_t) k);
	return k;
}

// The uniforms of a layer's quad. `m`: its space (twips) -> clip space, column-major;
// tw x th: the target. 0 = nothing to see.
static int turned_quad_params(const double m[16], double x0, double y0, u32 w, u32 h,
                              double tw, double th, float q[TURNED_QUAD_FLOATS])
{
	// Local twips -> pixels, homogeneous, with the half pixel in it.
	double a[3][3];
	for (int c = 0; c < 3; c++)
	{
		const int k = c < 2 ? c * 4 : 12;
		a[2][c] = m[k + 3];
		a[0][c] = (m[k] + m[k + 3]) * 0.5 * tw;
		a[1][c] = (m[k + 3] - m[k + 1]) * 0.5 * th;
	}
	double p[TURNED_QUAD_POINTS + 1][3];
	for (int i = 0; i < 4; i++)
	{
		const double x = x0 + (i == 1 || i == 2 ? (double) w * 20.0 : 0.0);
		const double y = y0 + (i >= 2 ? (double) h * 20.0 : 0.0);
		for (int r = 0; r < 3; r++) p[i][r] = a[r][0] * x + a[r][1] * y + a[r][2];
	}
	int n = turned_clip(p, 4, 0.0, 0.0, 1.0);
	// Not quite to the eye's plane, where the points are at infinity.
	double wmax = 0.0;
	for (int i = 0; i < n; i++) if (p[i][2] > wmax) wmax = p[i][2];
	if (n < 3 || !(wmax > 0.0) || !isfinite(wmax)) return 0;
	for (int i = 0; i < n; i++)
	{
		double d = p[i][2] > wmax * 1e-6 ? p[i][2] : wmax * 1e-6;
		for (int r = 0; r < 2; r++)
		{
			p[i][r] = p[i][r] / d - 0.5;
#if MSAA_SAMPLES == 1
			p[i][r] = nearbyint(p[i][r]);
#else
			p[i][r] = nearbyint(p[i][r] * 4.0) / 4.0;
#endif
		}
		p[i][2] = 1.0;
	}
	n = turned_clip(p, n, 1.0, 0.0, 2.0);
	n = turned_clip(p, n, -1.0, 0.0, tw + 2.0);
	n = turned_clip(p, n, 0.0, 1.0, 2.0);
	n = turned_clip(p, n, 0.0, -1.0, th + 2.0);
	if (n < 3) return 0;
	double lo[2] = { 1e9, 1e9 }, hi[2] = { -1e9, -1e9 };
	for (int i = 0; i < n; i++)
		for (int r = 0; r < 2; r++)
		{
			if (p[i][r] < lo[r]) lo[r] = p[i][r];
			if (p[i][r] > hi[r]) hi[r] = p[i][r];
		}
	for (int r = 0; r < 2; r++) { lo[r] = floor(lo[r]) - 1.0; hi[r] = ceil(hi[r]) + 1.0; }

	// Texel -> local twips: the centres of the first and last texel lie on the edges.
	double b[3][3];
	const double kx = (double) w * 20.0 / (w > 1 ? (double) w - 1.0 : 1.0);
	const double ky = (double) h * 20.0 / (h > 1 ? (double) h - 1.0 : 1.0);
	for (int r = 0; r < 3; r++)
	{
		b[r][0] = a[r][0] * kx;
		b[r][1] = a[r][1] * ky;
		b[r][2] = a[r][2] + a[r][0] * (x0 - 0.5 * kx) + a[r][1] * (y0 - 0.5 * ky);
	}
	for (int c = 0; c < 3; c++)
	{
		b[0][c] -= lo[0] * b[2][c];
		b[1][c] -= lo[1] * b[2][c];
	}
	const double det = b[0][0] * (b[1][1] * b[2][2] - b[1][2] * b[2][1])
	                   - b[0][1] * (b[1][0] * b[2][2] - b[1][2] * b[2][0])
	                   + b[0][2] * (b[1][0] * b[2][1] - b[1][1] * b[2][0]);
	if (det == 0.0 || !isfinite(det)) return 0;
	memset(q, 0, sizeof(float) * TURNED_QUAD_FLOATS);
	for (int r = 0; r < 3; r++)
		for (int c = 0; c < 3; c++)
		{
			const int r1 = (c + 1) % 3, r2 = (c + 2) % 3, c1 = (r + 1) % 3, c2 = (r + 2) % 3;
			q[r * 4 + c] = (float) ((b[r1][c1] * b[r2][c2] - b[r1][c2] * b[r2][c1]) / det);
		}
#if MSAA_SAMPLES == 1
	// Between two texels: the lower one (regression/avm2_turned_vary_low, cell 36).
	for (int r = 0; r < 2; r++)
		for (int c = 0; c < 3; c++) q[r * 4 + c] -= 3e-5f * q[8 + c];
#endif
	q[12] = (float) lo[0]; q[13] = (float) lo[1];
	q[14] = (float) hi[0]; q[15] = (float) hi[1];
	q[16] = (float) w; q[17] = (float) h;
	q[18] = (float) tw; q[19] = (float) th;
	for (int i = 0; i < n; i++)
	{
		const double* u = p[i];
		const double* v = p[(i + 1) % n];
		float* e = q + 20 + i * 4;
		e[0] = (float) (u[0] - lo[0]); e[1] = (float) (u[1] - lo[1]);
		e[2] = (float) (v[0] - lo[0]); e[3] = (float) (v[1] - lo[1]);
	}
	return 1;
}

static int turned_pipeline_ready(WebGPURenderContext* ctx)
{
	if (g_turned_pipeline != NULL) return 1;
	WGPUSamplerDescriptor sd = {0};
	sd.label = WGPU_LABEL("turned_layer_sampler");
	sd.addressModeU = sd.addressModeV = sd.addressModeW = WGPUAddressMode_ClampToEdge;
#if MSAA_SAMPLES == 1
	sd.magFilter = sd.minFilter = WGPUFilterMode_Nearest;
#else
	sd.magFilter = sd.minFilter = WGPUFilterMode_Linear;
#endif
	sd.mipmapFilter = WGPUMipmapFilterMode_Nearest;
	sd.lodMaxClamp = 32.0f;
	sd.maxAnisotropy = 1;
	g_turned_sampler = wgpuDeviceCreateSampler(ctx->device, &sd);

	WGPUShaderModule sm = create_shader(ctx->device, turned_layer_wgsl, "turned_layer_shader");
	WGPUBlendState bs = {0};   // premultiplied over
	bs.color.srcFactor = WGPUBlendFactor_One;
	bs.color.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
	bs.color.operation = WGPUBlendOperation_Add;
	bs.alpha = bs.color;
	WGPUColorTargetState ct = {0};
	ct.format = ctx->surface_format;
	ct.blend = &bs;
	ct.writeMask = WGPUColorWriteMask_All;
	WGPUFragmentState fs = {0};
	fs.module = sm;
	fs.entryPoint = WGPU_LABEL("fs_main");
	fs.targetCount = 1;
	fs.targets = &ct;
	WGPUDepthStencilState ds = {0};   // inside the clip that is open
	ds.format = WGPUTextureFormat_Depth24PlusStencil8;
	ds.depthWriteEnabled = 0;
	ds.depthCompare = WGPUCompareFunction_Always;
	ds.stencilFront.compare = WGPUCompareFunction_Equal;
	ds.stencilFront.failOp = WGPUStencilOperation_Keep;
	ds.stencilFront.depthFailOp = WGPUStencilOperation_Keep;
	ds.stencilFront.passOp = WGPUStencilOperation_Keep;
	ds.stencilBack = ds.stencilFront;
	ds.stencilReadMask = 0xFF;
	ds.stencilWriteMask = 0x00;
	WGPURenderPipelineDescriptor rpd = {0};
	rpd.label = WGPU_LABEL("turned_layer_pipeline");
	rpd.vertex.module = sm;
	rpd.vertex.entryPoint = WGPU_LABEL("vs_main");
	rpd.fragment = &fs;
	rpd.primitive.topology = WGPUPrimitiveTopology_TriangleList;
	rpd.multisample.count = MSAA_SAMPLES;
	rpd.multisample.mask = 0xFFFFFFFF;
	rpd.depthStencil = &ds;
#if HQM
	WGPUBindGroupLayoutEntry le[3] = {0};
	le[0].binding = 0;
	le[0].visibility = WGPUShaderStage_Fragment;
	le[0].texture.sampleType = WGPUTextureSampleType_Float;
	le[0].texture.viewDimension = WGPUTextureViewDimension_2D;
	le[1].binding = 1;
	le[1].visibility = WGPUShaderStage_Fragment;
	le[1].sampler.type = WGPUSamplerBindingType_Filtering;
	le[2].binding = 2;
	le[2].visibility = WGPUShaderStage_Vertex | WGPUShaderStage_Fragment;
	le[2].buffer.type = WGPUBufferBindingType_Uniform;
	WGPUBindGroupLayoutDescriptor ld = {0};
	ld.label = WGPU_LABEL("turned_layer_bgl");
	ld.entryCount = 3;
	ld.entries = le;
	WGPUBindGroupLayout bgls[2] = { wgpuDeviceCreateBindGroupLayout(ctx->device, &ld), hqm_bgl };
	WGPUPipelineLayoutDescriptor pld = {0};
	pld.bindGroupLayoutCount = 2;
	pld.bindGroupLayouts = bgls;
	WGPUPipelineLayout pl = wgpuDeviceCreatePipelineLayout(ctx->device, &pld);
	if (edge_scan_on()) rpd.layout = pl;   // else the pipeline's own
#endif
	g_turned_pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &rpd);
#if HQM
	wgpuPipelineLayoutRelease(pl);
	wgpuBindGroupLayoutRelease(bgls[0]);
#endif
	wgpuShaderModuleRelease(sm);
	return g_turned_pipeline != NULL && g_turned_sampler != NULL;
}

static void turned_layer_release(TurnedLayer* l)
{
	if (l->quad_bg) wgpuBindGroupRelease(l->quad_bg);
	if (l->stage_bg) wgpuBindGroupRelease(l->stage_bg);
	if (l->quad_buf) wgpuBufferRelease(l->quad_buf);
	if (l->stage_buf) wgpuBufferRelease(l->stage_buf);
	if (l->view) wgpuTextureViewRelease(l->view);
	if (l->msaa_view) wgpuTextureViewRelease(l->msaa_view);
	if (l->ds_view) wgpuTextureViewRelease(l->ds_view);
	if (l->tex) wgpuTextureRelease(l->tex);
	if (l->msaa) wgpuTextureRelease(l->msaa);
	if (l->ds) wgpuTextureRelease(l->ds);
	pad_set_release(&l->filters);
	memset(l, 0, sizeof(*l));
}

static void turned_layers_free(void)
{
	for (int i = 0; i < TURNED_LAYER_MAX; i++) turned_layer_release(&g_turned_layers[i]);
	if (g_turned_pipeline) { wgpuRenderPipelineRelease(g_turned_pipeline); g_turned_pipeline = NULL; }
	if (g_turned_sampler) { wgpuSamplerRelease(g_turned_sampler); g_turned_sampler = NULL; }
}

static WGPUTexture turned_texture(WebGPURenderContext* ctx, u32 w, u32 h, WGPUTextureFormat format,
                                  u32 samples, WGPUTextureUsage usage)
{
	WGPUTextureDescriptor td = {0};
	td.label = WGPU_LABEL("turned_layer");
	td.dimension = WGPUTextureDimension_2D;
	td.size = (WGPUExtent3D){w, h, 1};
	td.format = format;
	td.mipLevelCount = 1;
	td.sampleCount = samples;
	td.usage = usage;
	return wgpuDeviceCreateTexture(ctx->device, &td);
}

// A layer of that size this frame has not used yet: a kept one, else a new one in a
// free slot or in place of the one unused for longest.
static TurnedLayer* turned_layer_acquire(WebGPURenderContext* ctx, u32 w, u32 h)
{
	TurnedLayer* pick = NULL;
	for (int i = 0; i < TURNED_LAYER_MAX; i++)
	{
		TurnedLayer* l = &g_turned_layers[i];
		if (l->frame == g_turned_frame) continue;
		if (l->w == w && l->h == h) { l->frame = g_turned_frame; return l; }
		if (pick == NULL || l->frame < pick->frame) pick = l;
	}
	if (pick == NULL) return NULL;
	turned_layer_release(pick);
	pick->tex = turned_texture(ctx, w, h, ctx->surface_format, 1,
		WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_TextureBinding);
	pick->ds = turned_texture(ctx, w, h, WGPUTextureFormat_Depth24PlusStencil8, MSAA_SAMPLES,
		WGPUTextureUsage_RenderAttachment);
#if MSAA_SAMPLES != 1
	pick->msaa = turned_texture(ctx, w, h, ctx->surface_format, MSAA_SAMPLES,
		WGPUTextureUsage_RenderAttachment);
#endif
	WGPUBufferDescriptor bd = {0};
	bd.label = WGPU_LABEL("turned_layer_uniform");
	bd.usage = WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst;
	bd.size = 64;
	pick->stage_buf = wgpuDeviceCreateBuffer(ctx->device, &bd);
	bd.size = sizeof(float) * TURNED_QUAD_FLOATS;
	pick->quad_buf = wgpuDeviceCreateBuffer(ctx->device, &bd);
	if (pick->tex == NULL || pick->ds == NULL || pick->stage_buf == NULL || pick->quad_buf == NULL)
	{
		turned_layer_release(pick);
		return NULL;
	}
	pick->view = wgpuTextureCreateView(pick->tex, NULL);
	pick->ds_view = wgpuTextureCreateView(pick->ds, NULL);
	if (pick->msaa != NULL) pick->msaa_view = wgpuTextureCreateView(pick->msaa, NULL);

	WGPUBindGroupEntry e[3] = {0};
	e[0].binding = 0;
	e[0].buffer = pick->stage_buf;
	e[0].size = 64;
	e[1].binding = 1;
	e[1].buffer = ctx->transform_id_buf;
	e[1].size = 16;
	WGPUBindGroupDescriptor bgd = {0};
	bgd.label = WGPU_LABEL("turned_layer_bg");
	bgd.layout = ctx->vertex_uniform_bgl;
	bgd.entryCount = 2;
	bgd.entries = e;
	pick->stage_bg = wgpuDeviceCreateBindGroup(ctx->device, &bgd);
	memset(e, 0, sizeof(e));
	e[0].binding = 0;
	e[0].textureView = pick->view;
	e[1].binding = 1;
	e[1].sampler = g_turned_sampler;
	e[2].binding = 2;
	e[2].buffer = pick->quad_buf;
	e[2].size = sizeof(float) * TURNED_QUAD_FLOATS;
	WGPUBindGroupLayout bgl = wgpuRenderPipelineGetBindGroupLayout(g_turned_pipeline, 0);
	bgd.layout = bgl;
	bgd.entryCount = 3;
	pick->quad_bg = wgpuDeviceCreateBindGroup(ctx->device, &bgd);
	wgpuBindGroupLayoutRelease(bgl);
	pick->w = w;
	pick->h = h;
	pick->frame = g_turned_frame;
	return pick;
}

static int turned_layer_open(void)
{
	return g_turned.open != NULL;
}

// A filter in the bitmap is done: go on painting the bitmap.
static int turned_layer_resume(WebGPURenderContext* ctx)
{
	const TurnedLayer* l = g_turned.open;
	if (l == NULL || !g_turned.filters) return 0;
	begin_group_pass_on(ctx, l->view, l->msaa_view, l->ds_view);
	return 1;
}

int render_webgpu_begin_turned_layer(WebGPURenderContext* ctx, int x0, int y0, u32 w, u32 h, int filters)
{
	if (!ctx->renderer_ok || ctx->render_pass == NULL || g_turned.open != NULL
	    || ctx->mask_capture_depth > 0) return 0;
	const u32 dmax = ctx->max_texture_dimension_2d ? ctx->max_texture_dimension_2d : 8192;
	if (w == 0 || h == 0 || w > dmax || h > dmax || w > TURNED_LAYER_TEXELS / h) return 0;
	if (!turned_pipeline_ready(ctx)) return 0;
	TurnedLayer* l = turned_layer_acquire(ctx, w, h);
	if (l == NULL) return 0;
	if (filters)
	{
		// Made here, where ctx->width is still the stage's.
		render_webgpu_ensure_filter_resources(ctx);
		render_webgpu_ensure_blend_resources(ctx);
		if (l->filters.tex_a == NULL) pad_set_textures(ctx, &l->filters, (int) w, (int) h);
		if (l->filters.tex_a == NULL || l->filters.ds_texture == NULL) return 0;
	}

	render_webgpu_suspend_pass(ctx);
	g_turned.open = l;
#if MSAA_SAMPLES == 1
	// Painted in the bitmap's own frame, not in that of a filtered parent.
	g_turned.surface = g_filter_surface;
	g_filter_surface.on = 0;
	g_turned.box = g_lowq_box;
	g_lowq_box.on = 0;
#endif
	g_turned.filters = filters;
	g_turned.offscreen_depth = ctx->offscreen_depth;
	g_turned.width = ctx->width;
	g_turned.height = ctx->height;
	g_turned.scale = ctx->stage_scale;
	g_turned.stage = ctx->stage_to_ndc;
	memcpy(g_turned.stage_copy, hairline_stage, sizeof(g_turned.stage_copy));
	g_turned.uniform_bg = ctx->vertex_uniform_bg;
	g_turned.view = g_pass_view;
	g_turned.msaa = g_pass_msaa;
	g_turned.ds = g_pass_ds;
#if HQM
	hqm_enter(ctx);
#endif
	g_turned.mask_ref = ctx->mask_ref;
	g_turned.mask_capture_depth = ctx->mask_capture_depth;
	g_turned.x0 = (float) x0 * 20.0f;
	g_turned.y0 = (float) y0 * 20.0f;

	float* m = g_turned.own;
	memset(m, 0, sizeof(g_turned.own));
	m[0] = 0.1f / (float) w;
	m[5] = -0.1f / (float) h;
	m[10] = m[15] = 1.0f;
	m[12] = -1.0f - g_turned.x0 * m[0];
	m[13] = 1.0f - g_turned.y0 * m[5];
	ctx->width = (int) w;
	ctx->height = (int) h;
	ctx->stage_scale = 1.0f;
	ctx->stage_to_ndc = m;
	ctx->mask_ref = 0;
	ctx->offscreen_depth++;
	if (filters)
	{
		// The bitmap is a stage of its own.
		pad_swap(ctx, &l->filters);
		g_turned.child_layer_open = ctx->child_layer_open;
		g_turned.nested_level = g_nested_filter_level;
		g_turned.filter_pad = ctx->filter_pad;
		ctx->offscreen_depth = ctx->child_layer_open = ctx->filter_pad = 0;
		g_nested_filter_level = -1;
	}
	ctx->vertex_uniform_bg = l->stage_bg;
#if SCN
	scn_push(ctx);
#endif
	hairline_note_stage(m);
	float t[16];
	memcpy(t, m, sizeof(t));
#if MSAA_SAMPLES == 1
	lowq_put_target(t, (int) w, (int) h, 0);
#else
	high_put_target(t, (int) w, (int) h);
#endif
	wgpuQueueWriteBuffer(ctx->queue, l->stage_buf, 0, t, sizeof(t));

	WGPURenderPassColorAttachment color_att = {0};
	color_att.depthSlice = WGPU_DEPTH_SLICE_UNDEFINED;
#if MSAA_SAMPLES == 1
	color_att.view = l->view;
	color_att.storeOp = WGPUStoreOp_Store;
#else
	color_att.view = l->msaa_view;
	color_att.resolveTarget = l->view;
	color_att.storeOp = filters ? WGPUStoreOp_Store : WGPUStoreOp_Discard;
#endif
	color_att.loadOp = WGPULoadOp_Clear;
	WGPURenderPassDepthStencilAttachment ds_att = {0};
	ds_att.view = l->ds_view;
	ds_att.depthLoadOp = WGPULoadOp_Clear;
	ds_att.depthStoreOp = WGPUStoreOp_Discard;
	ds_att.depthClearValue = 1.0f;
	ds_att.stencilLoadOp = WGPULoadOp_Clear;
	ds_att.stencilStoreOp = filters ? WGPUStoreOp_Store : WGPUStoreOp_Discard;
	WGPURenderPassDescriptor rp_desc = {0};
	rp_desc.label = WGPU_LABEL("turned_layer_pass");
	rp_desc.colorAttachmentCount = 1;
	rp_desc.colorAttachments = &color_att;
	rp_desc.depthStencilAttachment = &ds_att;
	ctx->render_pass = wgpuCommandEncoderBeginRenderPass(ctx->encoder, &rp_desc);
	restore_draw_pipeline(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 0, ctx->vertex_storage_bg, 0, NULL);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 2, ctx->fragment_sampler_bg, 0, NULL);
	HQM_BIND_NONE(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 1, ctx->vertex_uniform_bg, 0, NULL);
	return 1;
}

// Back to the pass that was open, and draws the bitmap there. `world`: the object's
// space (twips) -> stage twips, column-major, its fourth row the perspective divisor.
// NULL = draw nothing.
void render_webgpu_end_turned_layer(WebGPURenderContext* ctx, const float* world)
{
	TurnedLayer* l = g_turned.open;
	if (l == NULL) return;
	g_turned.open = NULL;
#if MSAA_SAMPLES == 1
	g_filter_surface = g_turned.surface;
	g_lowq_box = g_turned.box;
#endif
	render_webgpu_suspend_pass(ctx);
#if SCN
	scn_pop();
#endif
	ctx->width = g_turned.width;
	ctx->height = g_turned.height;
	ctx->stage_scale = g_turned.scale;
	ctx->stage_to_ndc = g_turned.stage;
	if (g_turned.filters)
	{
		pad_swap(ctx, &l->filters);
		l->filters.vertex_uniform_bg = NULL;   // it was only lent
		ctx->child_layer_open = g_turned.child_layer_open;
		ctx->filter_pad = g_turned.filter_pad;
		g_nested_filter_level = g_turned.nested_level;
	}
	ctx->vertex_uniform_bg = g_turned.uniform_bg;
	ctx->mask_ref = g_turned.mask_ref;
	ctx->mask_capture_depth = g_turned.mask_capture_depth;
#if HQM
	hqm_leave(ctx);
#endif
	ctx->offscreen_depth = g_turned.offscreen_depth;
	hairline_note_stage(g_turned.stage_copy);
	g_ext.full = 1;   // a capture inside the bitmap has replaced the rect
	if (g_turned.view != NULL)
		begin_group_pass_on(ctx, g_turned.view, g_turned.msaa, g_turned.ds);
	else
		render_webgpu_resume_pass(ctx);
	if (world == NULL) return;

	float q[TURNED_QUAD_FLOATS], s[16];
	double m[16];
	memcpy(s, g_turned.stage_copy, sizeof(s));
	if (ctx->filter_pad > 0)   // the padded target's stage matrix (begin_offscreen_pass)
	{
		const float kx = (float) ctx->width / (float) (ctx->width + 2 * ctx->filter_pad);
		const float ky = (float) ctx->height / (float) (ctx->height + 2 * ctx->filter_pad);
		s[0] *= kx; s[4] *= kx; s[12] *= kx;
		s[1] *= ky; s[5] *= ky; s[13] *= ky;
	}
	for (int c = 0; c < 4; c++)
		for (int r = 0; r < 4; r++)
			m[c * 4 + r] = (double) s[r] * world[c * 4] + (double) s[4 + r] * world[c * 4 + 1]
			             + (double) s[8 + r] * world[c * 4 + 2] + (double) s[12 + r] * world[c * 4 + 3];
	if (!turned_quad_params(m, g_turned.x0, g_turned.y0, l->w, l->h, (double) filter_tex_w(ctx),
	                        (double) filter_tex_h(ctx), q)) return;
	wgpuQueueWriteBuffer(ctx->queue, l->quad_buf, 0, q, sizeof(q));
	wgpuRenderPassEncoderSetPipeline(ctx->render_pass, g_turned_pipeline);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 0, l->quad_bg, 0, NULL);
	HQM_BIND(ctx->render_pass, 1, hqm_group(ctx));
	wgpuRenderPassEncoderSetStencilReference(ctx->render_pass, ctx->mask_ref);
	wgpuRenderPassEncoderDraw(ctx->render_pass, 6, 1, 0, 0);
	restore_draw_pipeline(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 0, ctx->vertex_storage_bg, 0, NULL);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 2, ctx->fragment_sampler_bg, 0, NULL);
	HQM_BIND_NONE(ctx);
	wgpuRenderPassEncoderSetBindGroup(ctx->render_pass, 1, ctx->vertex_uniform_bg, 0, NULL);
}

// ---------------------------------------------------------------------------
// render_webgpu_free: release all GPU resources
// ---------------------------------------------------------------------------
void render_webgpu_free(SWFAppContext* app_context, WebGPURenderContext* ctx)
{
	(void)app_context;
	turned_layers_free();
#if HQM
	hqm_free();
#endif
#if SCN
	scn_free();
#endif
#if OVER_ON
	over_free();
#endif
	release_color_matrix_resources();
	up_free();
	memset(g_kept_rect, 0, sizeof(g_kept_rect));

	// Nested-filter backdrop twins (render_webgpu_begin_nested_filter). Only
	// unparked twins live here; a parked one is in ctx->filter_tex_b.
	for (int k = 0; k < CHILD_LAYER_MAX; k++)
	{
		if (g_nested_b_view[k]) { wgpuTextureViewRelease(g_nested_b_view[k]); g_nested_b_view[k] = NULL; }
		if (g_nested_b_tex[k]) { wgpuTextureRelease(g_nested_b_tex[k]); g_nested_b_tex[k] = NULL; }
	}

	// Release pipelines
	if (ctx->render_pipeline)
		wgpuRenderPipelineRelease(ctx->render_pipeline);
	if (ctx->stencil_write_pipeline)
		wgpuRenderPipelineRelease(ctx->stencil_write_pipeline);
	if (ctx->stencil_test_pipeline)
		wgpuRenderPipelineRelease(ctx->stencil_test_pipeline);
	for (int i = 0; i < 2; i++)
	{
		if (g_alpha_mark_pipeline[i]) wgpuRenderPipelineRelease(g_alpha_mark_pipeline[i]);
		g_alpha_mark_pipeline[i] = NULL;
#if EXACT_BLEND
		if (g_cnt.count) wgpuRenderPipelineRelease(g_cnt.count);
		if (g_cnt.flag) wgpuRenderPipelineRelease(g_cnt.flag);
		g_cnt.count = g_cnt.flag = NULL;
#endif
#if FILL_PREMUL
		if (g_fill_premul.pipeline[i]) wgpuRenderPipelineRelease(g_fill_premul.pipeline[i]);
		g_fill_premul.pipeline[i] = NULL;
#endif
	}
	if (ctx->blend_premul_pipeline)
		wgpuRenderPipelineRelease(ctx->blend_premul_pipeline);
	for (int bm = 0; bm < 15; bm++)
	{
		if (ctx->blend_layer_pipeline[bm])
			wgpuRenderPipelineRelease(ctx->blend_layer_pipeline[bm]);
		if (ctx->blend_shader_pipeline[bm])
			wgpuRenderPipelineRelease(ctx->blend_shader_pipeline[bm]);
	}
	if (ctx->blend_shader_pipeline[BLEND_TEXT]) wgpuRenderPipelineRelease(ctx->blend_shader_pipeline[BLEND_TEXT]);
	if (ctx->blend_shader_pl) wgpuPipelineLayoutRelease(ctx->blend_shader_pl);
	if (ctx->blend_shader_bgl) wgpuBindGroupLayoutRelease(ctx->blend_shader_bgl);
	if (ctx->blend_params_buf) wgpuBufferRelease(ctx->blend_params_buf);
	if (ctx->filter_ds_view) wgpuTextureViewRelease(ctx->filter_ds_view);
	if (ctx->filter_ds_texture) wgpuTextureRelease(ctx->filter_ds_texture);
	for (int k = 0; k < 3; k++)
		if (ctx->child_layer_pipeline[k]) wgpuRenderPipelineRelease(ctx->child_layer_pipeline[k]);
	for (int k = 0; k < CHILD_LAYER_MAX; k++)
	{
		struct WebGPUChildLayerSet* cs = &ctx->child_layers[k];
		if (cs->view) wgpuTextureViewRelease(cs->view);
		if (cs->msaa_view) wgpuTextureViewRelease(cs->msaa_view);
		if (cs->ds_view) wgpuTextureViewRelease(cs->ds_view);
		if (cs->tex) wgpuTextureRelease(cs->tex);
		if (cs->msaa) wgpuTextureRelease(cs->msaa);
		if (cs->ds) wgpuTextureRelease(cs->ds);
	}
	if (ctx->compute_pipeline)
		wgpuComputePipelineRelease(ctx->compute_pipeline);

	// Release bind groups
	if (ctx->vertex_storage_bg) wgpuBindGroupRelease(ctx->vertex_storage_bg);
	if (ctx->vertex_uniform_bg) wgpuBindGroupRelease(ctx->vertex_uniform_bg);
	if (ctx->fragment_sampler_bg) wgpuBindGroupRelease(ctx->fragment_sampler_bg);
	if (ctx->compute_read_bg) wgpuBindGroupRelease(ctx->compute_read_bg);
	if (ctx->compute_write_bg) wgpuBindGroupRelease(ctx->compute_write_bg);

	// Release bind group layouts
	if (ctx->vertex_storage_bgl) wgpuBindGroupLayoutRelease(ctx->vertex_storage_bgl);
	if (ctx->vertex_uniform_bgl) wgpuBindGroupLayoutRelease(ctx->vertex_uniform_bgl);
	if (ctx->fragment_sampler_bgl) wgpuBindGroupLayoutRelease(ctx->fragment_sampler_bgl);
	if (ctx->compute_read_bgl) wgpuBindGroupLayoutRelease(ctx->compute_read_bgl);
	if (ctx->compute_write_bgl) wgpuBindGroupLayoutRelease(ctx->compute_write_bgl);

	// Release pipeline layouts
	if (ctx->render_pipeline_layout) wgpuPipelineLayoutRelease(ctx->render_pipeline_layout);
	if (ctx->compute_pipeline_layout) wgpuPipelineLayoutRelease(ctx->compute_pipeline_layout);

	// Release buffers
	if (ctx->vertex_buffer) wgpuBufferRelease(ctx->vertex_buffer);
	if (ctx->xform_buffer) wgpuBufferRelease(ctx->xform_buffer);
	if (ctx->color_buffer) wgpuBufferRelease(ctx->color_buffer);
	if (ctx->uninv_mat_buffer) wgpuBufferRelease(ctx->uninv_mat_buffer);
	if (ctx->inv_mat_buffer) wgpuBufferRelease(ctx->inv_mat_buffer);
	if (ctx->bitmap_sizes_buffer) wgpuBufferRelease(ctx->bitmap_sizes_buffer);
	if (ctx->cxform_buffer) wgpuBufferRelease(ctx->cxform_buffer);
	if (ctx->stage_to_ndc_buf) wgpuBufferRelease(ctx->stage_to_ndc_buf);
	if (ctx->transform_id_buf) wgpuBufferRelease(ctx->transform_id_buf);
	if (ctx->extra_transform_id_buf) wgpuBufferRelease(ctx->extra_transform_id_buf);
	if (ctx->extra_transform_buf) wgpuBufferRelease(ctx->extra_transform_buf);
	if (ctx->cxform_id_buf) wgpuBufferRelease(ctx->cxform_id_buf);
	if (ctx->cxform_uniform_buf) wgpuBufferRelease(ctx->cxform_uniform_buf);

	// Release textures and views
	if (ctx->gradient_tex_view) wgpuTextureViewRelease(ctx->gradient_tex_view);
	if (ctx->gradient_tex) wgpuTextureRelease(ctx->gradient_tex);
	if (ctx->gradient_sampler) wgpuSamplerRelease(ctx->gradient_sampler);
	for (u32 i = 0; i < BITMAP_POOL_COUNT; i++)
	{
		if (ctx->bitmap_pools[i].view) wgpuTextureViewRelease(ctx->bitmap_pools[i].view);
		if (ctx->bitmap_pools[i].tex) wgpuTextureRelease(ctx->bitmap_pools[i].tex);
		free(ctx->bitmap_pools[i].kept);
		ctx->bitmap_pools[i].kept = NULL;
	}
	if (ctx->bitmap_sampler) wgpuSamplerRelease(ctx->bitmap_sampler);
	if (ctx->bitmap_sampler_linear) wgpuSamplerRelease(ctx->bitmap_sampler_linear);
	if (ctx->dummy_tex_view) wgpuTextureViewRelease(ctx->dummy_tex_view);
	if (ctx->dummy_tex_2d_view) wgpuTextureViewRelease(ctx->dummy_tex_2d_view);
	if (ctx->dummy_tex) wgpuTextureRelease(ctx->dummy_tex);
	if (ctx->dummy_sampler) wgpuSamplerRelease(ctx->dummy_sampler);
	if (ctx->msaa_view) wgpuTextureViewRelease(ctx->msaa_view);
	if (ctx->msaa_texture) wgpuTextureRelease(ctx->msaa_texture);
	if (ctx->depth_stencil_view) wgpuTextureViewRelease(ctx->depth_stencil_view);
	if (ctx->depth_stencil_texture) wgpuTextureRelease(ctx->depth_stencil_texture);

	// Release filter resources
	if (ctx->filter_msaa_view) wgpuTextureViewRelease(ctx->filter_msaa_view);
	if (ctx->filter_msaa_texture) wgpuTextureRelease(ctx->filter_msaa_texture);
	if (ctx->filter_view_a) wgpuTextureViewRelease(ctx->filter_view_a);
	if (ctx->filter_pad > 0) pad_swap(ctx, &ctx->pad_sets[ctx->filter_pad_set]);
	for (size_t k = 0; k < sizeof(ctx->pad_sets) / sizeof(ctx->pad_sets[0]); k++)
	{
		FilterPadSet* ps = &ctx->pad_sets[k];
		pad_set_release(ps);
		if (ps->vertex_uniform_bg) wgpuBindGroupRelease(ps->vertex_uniform_bg);
		if (ps->stage_buf) wgpuBufferRelease(ps->stage_buf);
	}
	if (ctx->filter_tex_a) wgpuTextureRelease(ctx->filter_tex_a);
	if (ctx->filter_view_b) wgpuTextureViewRelease(ctx->filter_view_b);
	if (ctx->filter_tex_b) wgpuTextureRelease(ctx->filter_tex_b);
	if (ctx->filter_sampler) wgpuSamplerRelease(ctx->filter_sampler);
	if (ctx->filter_uniform_ring) wgpuBufferRelease(ctx->filter_uniform_ring);
	if (ctx->blur_pipeline) wgpuRenderPipelineRelease(ctx->blur_pipeline);
	if (ctx->blur_plain_pipeline) wgpuRenderPipelineRelease(ctx->blur_plain_pipeline);
	if (ctx->blur_bgl) wgpuBindGroupLayoutRelease(ctx->blur_bgl);
	if (ctx->blur_pipeline_layout) wgpuPipelineLayoutRelease(ctx->blur_pipeline_layout);
	if (ctx->composite_pipeline) wgpuRenderPipelineRelease(ctx->composite_pipeline);
	if (ctx->composite_bgl) wgpuBindGroupLayoutRelease(ctx->composite_bgl);
	if (ctx->composite_pipeline_layout) wgpuPipelineLayoutRelease(ctx->composite_pipeline_layout);
	if (ctx->filter_src_view) wgpuTextureViewRelease(ctx->filter_src_view);
	if (ctx->filter_src_tex) wgpuTextureRelease(ctx->filter_src_tex);
	if (ctx->alpha_mask_pipeline) wgpuRenderPipelineRelease(ctx->alpha_mask_pipeline);
	if (ctx->compose_pipeline) wgpuRenderPipelineRelease(ctx->compose_pipeline);
	if (ctx->compose_layer_pipeline) wgpuRenderPipelineRelease(ctx->compose_layer_pipeline);
	if (ctx->compose_atop_pipeline) wgpuRenderPipelineRelease(ctx->compose_atop_pipeline);
	if (ctx->compose_atop_layer_pipeline) wgpuRenderPipelineRelease(ctx->compose_atop_layer_pipeline);
	if (ctx->lowq_composite_pipeline) wgpuRenderPipelineRelease(ctx->lowq_composite_pipeline);
	if (ctx->lowq_compose_pipeline) wgpuRenderPipelineRelease(ctx->lowq_compose_pipeline);
	if (ctx->lowq_compose_atop_pipeline) wgpuRenderPipelineRelease(ctx->lowq_compose_atop_pipeline);
	if (ctx->lowq_stage_bgl) wgpuBindGroupLayoutRelease(ctx->lowq_stage_bgl);
	if (ctx->compose_bgl) wgpuBindGroupLayoutRelease(ctx->compose_bgl);
	if (ctx->compose_pipeline_layout) wgpuPipelineLayoutRelease(ctx->compose_pipeline_layout);
	// DisplacementMapFilter (cut 2) — all NULL unless the movie used one.
	if (ctx->displace_map_view) wgpuTextureViewRelease(ctx->displace_map_view);
	if (ctx->displace_map_tex) wgpuTextureRelease(ctx->displace_map_tex);
	if (ctx->displace_pipeline) wgpuRenderPipelineRelease(ctx->displace_pipeline);
	if (ctx->displace_bgl) wgpuBindGroupLayoutRelease(ctx->displace_bgl);
	if (ctx->displace_pipeline_layout) wgpuPipelineLayoutRelease(ctx->displace_pipeline_layout);

	// Release surface
	if (ctx->surface) wgpuSurfaceRelease(ctx->surface);

	// Release device, adapter, instance
	if (ctx->queue) wgpuQueueRelease(ctx->queue);
	if (ctx->device) wgpuDeviceRelease(ctx->device);
	if (ctx->adapter) wgpuAdapterRelease(ctx->adapter);
	if (ctx->instance) wgpuInstanceRelease(ctx->instance);

	// Release heap-allocated data
	FREE(ctx->bitmap_sizes);

	// Destroy SDL window (native only)
#if !defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)
	if (ctx->window)
		SDL_DestroyWindow(ctx->window);
#endif

#ifdef OFFSCREEN_RENDER
	// Release headless resources
	if (ctx->offscreen_view) wgpuTextureViewRelease(ctx->offscreen_view);
	if (ctx->offscreen_texture) wgpuTextureRelease(ctx->offscreen_texture);
	if (ctx->readback_buffer) wgpuBufferRelease(ctx->readback_buffer);
#endif

#if defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)
	if (ctx->browser_capture_view) wgpuTextureViewRelease(ctx->browser_capture_view);
	if (ctx->browser_capture_texture) wgpuTextureRelease(ctx->browser_capture_texture);
	if (ctx->browser_capture_readback) wgpuBufferRelease(ctx->browser_capture_readback);
	if (ctx->browser_capture_rgba) free(ctx->browser_capture_rgba);
#endif

	free(ctx);
}

// ---------------------------------------------------------------------------
// Headless framebuffer capture and PNG output
// ---------------------------------------------------------------------------
#ifdef OFFSCREEN_RENDER

// Synchronous callback state for buffer mapping
static volatile int g_map_done = 0;
static volatile WGPUMapAsyncStatus g_map_status;

static void on_map_callback(WGPUMapAsyncStatus status,
                            WGPUStringView message,
                            void* userdata1, void* userdata2)
{
	(void)message;
	(void)userdata1;
	(void)userdata2;
	g_map_status = status;
	g_map_done = 1;
}

void render_webgpu_request_capture(WebGPURenderContext* ctx)
{
	ctx->capture_requested = 1;
}

int render_webgpu_save_png(WebGPURenderContext* ctx, const char* path)
{
	if (!ctx->readback_buffer) return 0;

	// Map the staging buffer synchronously
	g_map_done = 0;
	WGPUBufferMapCallbackInfo map_info = {0};
	map_info.mode = WGPUCallbackMode_AllowProcessEvents;
	map_info.callback = on_map_callback;
	wgpuBufferMapAsync(ctx->readback_buffer, WGPUMapMode_Read, 0,
	                   ctx->readback_row_stride * ctx->height, map_info);

	// Poll until mapped (synchronous spin — fine for headless test runner)
	while (!g_map_done) {
		wgpuInstanceProcessEvents(ctx->instance);
	}

	if (g_map_status != WGPUMapAsyncStatus_Success) {
		fprintf(stderr, "render_webgpu_save_png: buffer map failed (status %d)\n",
		        (int)g_map_status);
		return 0;
	}

	const void* mapped = wgpuBufferGetConstMappedRange(ctx->readback_buffer, 0,
	                                                   ctx->readback_row_stride * ctx->height);
	if (!mapped) {
		wgpuBufferUnmap(ctx->readback_buffer);
		return 0;
	}

	// Convert BGRA8 (GPU format) to RGBA8 (PNG format), stripping row padding
	int w = ctx->width;
	int h = ctx->height;
	unsigned char* rgba = malloc(w * h * 4);
	if (!rgba) {
		wgpuBufferUnmap(ctx->readback_buffer);
		return 0;
	}

	for (int y = 0; y < h; y++) {
		const unsigned char* src_row = (const unsigned char*)mapped + y * ctx->readback_row_stride;
		unsigned char* dst_row = rgba + y * w * 4;
		for (int x = 0; x < w; x++) {
			dst_row[x * 4 + 0] = src_row[x * 4 + 2]; // R <- B
			dst_row[x * 4 + 1] = src_row[x * 4 + 1]; // G <- G
			dst_row[x * 4 + 2] = src_row[x * 4 + 0]; // B <- R
			dst_row[x * 4 + 3] = src_row[x * 4 + 3]; // A <- A
		}
	}

	wgpuBufferUnmap(ctx->readback_buffer);

	// Write PNG
	int ok = stbi_write_png(path, w, h, 4, rgba, w * 4);
	free(rgba);

	ctx->capture_requested = 0;
	return ok;
}

#endif // OFFSCREEN_RENDER

// ---------------------------------------------------------------------------
// Browser on-demand framebuffer capture (debug; HAS_DISPLAY_BRIDGE)
//
// copyTextureToBuffer on the rendered color target → mapAsync → CPU RGBA,
// returned to JS. This is a DIRECT GPU copy, not a present, so it bypasses the
// browser compositor and the software present queue that makes a busy board's
// page/CDP screenshot hang in WSL2 (Chrome WebGPU has no GPU path there). The
// whole thing is driven from render_webgpu_close_pass across frames so this
// code never calls emscripten_sleep — the render loop already owns the single
// ASYNCIFY suspended stack, and a second suspension from dbgCapturePNG would
// corrupt it. JS polls render_webgpu_browser_capture_ready() instead.
// ---------------------------------------------------------------------------
#if defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)

static volatile int g_browser_map_done = 0;
static volatile WGPUMapAsyncStatus g_browser_map_status;

static void on_browser_map_callback(WGPUMapAsyncStatus status,
                                    WGPUStringView message,
                                    void* userdata1, void* userdata2)
{
	(void)message; (void)userdata1; (void)userdata2;
	g_browser_map_status = status;
	g_browser_map_done = 1;
}

// Lazily create the capture render target + readback staging buffer (once).
static int ensure_browser_capture_resources(WebGPURenderContext* ctx)
{
	if (!ctx->device || ctx->width <= 0 || ctx->height <= 0) return 0;
	if (ctx->browser_capture_texture && ctx->browser_capture_readback) return 1;

	WGPUTextureDescriptor tex_desc = {0};
	tex_desc.label = WGPU_LABEL("browser_capture_target");
	tex_desc.dimension = WGPUTextureDimension_2D;
	tex_desc.size = (WGPUExtent3D){(uint32_t)ctx->width, (uint32_t)ctx->height, 1};
	tex_desc.format = ctx->surface_format;   // BGRA8Unorm — matches the MSAA target
	tex_desc.usage = WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_CopySrc;
	tex_desc.mipLevelCount = 1;
	tex_desc.sampleCount = 1;                 // resolve target for the 4x MSAA pass
	ctx->browser_capture_texture = wgpuDeviceCreateTexture(ctx->device, &tex_desc);
	if (!ctx->browser_capture_texture) return 0;
	ctx->browser_capture_view = wgpuTextureCreateView(ctx->browser_capture_texture, NULL);

	size_t row_bytes = (size_t)ctx->width * 4;
	size_t aligned_row = (row_bytes + 255) & ~(size_t)255;   // WebGPU 256-align
	ctx->browser_capture_row_stride = aligned_row;

	WGPUBufferDescriptor buf_desc = {0};
	buf_desc.label = WGPU_LABEL("browser_capture_readback");
	buf_desc.size = aligned_row * (size_t)ctx->height;
	buf_desc.usage = WGPUBufferUsage_CopyDst | WGPUBufferUsage_MapRead;
	buf_desc.mappedAtCreation = false;
	ctx->browser_capture_readback = wgpuDeviceCreateBuffer(ctx->device, &buf_desc);
	if (!ctx->browser_capture_readback) return 0;

	if (!ctx->browser_capture_rgba)
		ctx->browser_capture_rgba = malloc((size_t)ctx->width * ctx->height * 4);

	return ctx->browser_capture_rgba != NULL;
}

// Map the readback buffer and block (via emscripten_sleep) until it completes,
// then harvest BGRA→RGBA into the CPU buffer (state → 3). Called from close_pass,
// i.e. from the main loop's ASYNCIFY stack, so the sleep pauses frame submission
// and lets the GPU backlog drain — without that pause the copy is perpetually
// queued behind present work on a busy board and the map never fires.
static void browser_capture_finish(WebGPURenderContext* ctx)
{
	ctx->browser_capture_state = 2;   // mapping
	g_browser_map_done = 0;
	WGPUBufferMapCallbackInfo map_info = {0};
	// AllowSpontaneous so the callback fires during emscripten_sleep event-loop
	// turns — the browser never calls wgpuInstanceProcessEvents, so
	// AllowProcessEvents would never fire. Matches the adapter/device requests.
	map_info.mode = WGPUCallbackMode_AllowSpontaneous;
	map_info.callback = on_browser_map_callback;
	wgpuBufferMapAsync(ctx->browser_capture_readback, WGPUMapMode_Read, 0,
	                   ctx->browser_capture_row_stride * (size_t)ctx->height, map_info);

	int guard = 0;
	while (!g_browser_map_done && !g_device_lost && guard++ < 2500)   // up to ~20s, then give up
		emscripten_sleep(8);

	if (!g_browser_map_done || g_browser_map_status != WGPUMapAsyncStatus_Success)
	{
		fprintf(stderr, "browser capture: map failed (done=%d status %d)\n",
		        g_browser_map_done, (int)g_browser_map_status);
		ctx->browser_capture_state = 0;   // give up; JS poll will time out
		return;
	}

	size_t map_size = ctx->browser_capture_row_stride * (size_t)ctx->height;
	const void* mapped = wgpuBufferGetConstMappedRange(ctx->browser_capture_readback, 0, map_size);
	if (mapped && ctx->browser_capture_rgba)
	{
		int w = ctx->width, h = ctx->height;
		for (int y = 0; y < h; y++)
		{
			const unsigned char* src_row = (const unsigned char*)mapped + (size_t)y * ctx->browser_capture_row_stride;
			unsigned char* dst_row = ctx->browser_capture_rgba + (size_t)y * w * 4;
			for (int x = 0; x < w; x++)
			{
				dst_row[x * 4 + 0] = src_row[x * 4 + 2]; // R <- B
				dst_row[x * 4 + 1] = src_row[x * 4 + 1]; // G <- G
				dst_row[x * 4 + 2] = src_row[x * 4 + 0]; // B <- R
				dst_row[x * 4 + 3] = 255;                // opaque stage screenshot
			}
		}
		ctx->browser_capture_state = 3;   // ready
	}
	else
	{
		ctx->browser_capture_state = 0;
	}
	wgpuBufferUnmap(ctx->browser_capture_readback);
}

void render_webgpu_request_browser_capture(WebGPURenderContext* ctx)
{
	if (!ctx || !ctx->renderer_ok || g_device_lost) return;
	ctx->browser_capture_state = 1;   // requested — open_pass picks it up next frame
}

int render_webgpu_browser_capture_ready(WebGPURenderContext* ctx)
{
	return (ctx && ctx->browser_capture_state == 3) ? 1 : 0;
}

unsigned char* render_webgpu_browser_capture_data(WebGPURenderContext* ctx)
{
	if (!ctx || ctx->browser_capture_state != 3) return NULL;
	return ctx->browser_capture_rgba;
}

#endif // __EMSCRIPTEN__ && !OFFSCREEN_RENDER
