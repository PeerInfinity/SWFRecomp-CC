#include <actionmodern/action_queue.h>
#include <sprite_frame_scripts.h>

#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdint.h>

// Single dynamic-growth array. Drain scans for highest-priority non-empty
// bucket. For tens-of-entries scale (typical frame queue is <20 entries)
// this beats three separate ring buffers on simplicity with negligible cost.
// See SWFRecomp-CC-history:ruffle-tests/tests/swfs/from_shumway/_investigation/complete/ACTION_QUEUE_PLAN.md §"Data structure" for the rationale.

typedef struct {
	ActionQueueFn fn;
	void* user;
	MovieClip* clip;
	ActionQueuePriority priority;
	int is_unload;
	int queued_in_catchup;  // captured catch_up_mode at queue time
	ActionQueueKind kind;
	size_t order_key;       // s29 browser-attach-order: advancing clip's place_seq (0 = none)
	size_t exec_key;        // s30 w1-exec-order: order_key kept after the block sort (0 = none)
	int late;               // s31 w1-exec-order: runs after every script the tick queued
	int held;               // no drain sees it while > 0 (actionQueueHoldPending)
	int wait_load;          // waits until the loaded movies' frames have queued their scripts
} ActionQueueEntry;

// Read from libswf — global goto-catchup flag set during ng_executeGotoCatchUp.
extern int catch_up_mode;

// A clip of a loaded movie runs its frame script in the sprite pass, and the loaded
// movies run their frames one after the other; Flash queues all those scripts, then runs
// them. So what such a script queues (unloads, frame 1 of what it attaches) is held until
// the last loaded movie's frame has queued its script (FP32, regression/
// avm1_loaded_movie_spawn_deep: `t.in change`, `t change`, `t.in.c1 unload`; two movies:
// avm1_clone_clip_events `h again`, `t again`, `h.c1 unload`).
static MovieClip* g_aq_script_clip = NULL;   // the clip whose queued script is running
int g_aq_attach_live = 0;                    // the browser runs an attach's frame 1 live
static int g_aq_release_due = 0;             // release at the next drain
static size_t g_aq_wait_load_n = 0;
extern int actionLoadedFramePending(MovieClip* mc);
extern MovieClip* actionChildMovieAdvancing(void);

int g_aq_catchup_constructs = 0;
static ActionQueueEntry* g_aq = NULL;
static size_t g_aq_count = 0;
static size_t g_aq_cap = 0;
// Entries taken out leave one hole in the array, g_aq_hole_n slots before the entry
// with index g_aq_hole_at. Drains take neighbours one after the other, so the hole
// only grows, and no entry moves. Reach an entry with aq_at.
static size_t g_aq_hole_at = 0, g_aq_hole_n = 0;
// No entry of the kind has an index below this.
static size_t g_aq_from[AQ_KIND_COUNT];
// How many queued entries have each kind and priority, and how many are unloads.
static size_t g_aq_kind_n[AQ_KIND_COUNT], g_aq_pri_n[AQ_PRIORITY_COUNT], g_aq_unload_n = 0;
// s29 browser-attach-order: pops since start (a mark is valid only while no
// entry was removed) and the order key stamped on every new entry.
static size_t g_aq_pops = 0;
static size_t g_aq_order_key = 0;

// Drain-suppress depth (Path A foundation for GOTO_FIFO_UNIFICATION).
// Counter, not flag — see action_queue.h's docstring on
// actionDrainSuppressEnter for rationale.
static int g_drain_suppress_depth = 0;

// s26 n-exec-order: fire _root's deferred onEnterFrame (action.c
// g_defer_root_enterframe) right before the first root DoAction of the tick
// pops, so every child frame script queued ahead of it has already run —
// Ruffle's exec-list order (clips newest-first, _root last; per clip
// enterFrame THEN frame script).
static void aq_dispatch_script(SWFAppContext* app_context, void* user);
extern void actionFireDeferredRootEnterFrame(SWFAppContext* app_context);
static inline void aq_pre_dispatch(SWFAppContext* app_context, const ActionQueueEntry* e)
{
	if (e->fn == aq_dispatch_script && !e->is_unload)
		actionFireDeferredRootEnterFrame(app_context);
}

// A goto on a loaded movie replays that movie's frames in the middle of the script
// that issued it, and the replay drains the queue (tagShowFrame). It may run what it
// queued itself, but not what was waiting before: those scripts belong to other
// timelines, and Flash runs them after the issuing script (FP32,
// regression/avm1_enterframe_handler_goto, avm1_loaded_goto_in_queue). A waiting
// unload handler keeps its clip until it has run, so the removals that wait for
// run_pending_finalize are held with it (ngPendingFinalizeHold, tag.c). Calls nest.
static int g_aq_hold_depth = 0;
int actionQueueHeld(void) { return g_aq_hold_depth > 0; }
int g_aq_script_depth = 0;
int actionQueueHoldDepth(void) { return g_aq_hold_depth; }

void actionDrainSuppressEnter(void) { g_drain_suppress_depth++; }
void actionDrainSuppressLeave(void) { g_drain_suppress_depth--; }
int  actionDrainSuppressed(void)    { return g_drain_suppress_depth; }

// Browser-WASM frame-entry gate for the root timeline's DoAction.
// In real Flash a frame's DoAction runs ONCE when the playhead enters the
// frame, then the frame sits parked (no re-execution) until the playhead
// advances. The browser-WASM main loop (swf.c) re-runs frame_funcs[current_frame]
// every tick to keep rendering + sprite advance pumping (tagShowFrame lives
// inside the frame_func body), so without a gate the recompiler-emitted
// actionQueueScript would re-queue the root DoAction every tick — a Stop() on
// a parked frame would re-fire and clobber a sprite-driven _root.play().
// swf.c sets this to 1 while re-running a parked root frame and back to 0 on a
// fresh frame entry. Always 0 under NO_GRAPHICS / OFFSCREEN_RENDER, whose loops
// gate the whole frame_func on (is_playing || manual_next_frame) instead.
// See [[browser-wasm-frame-func-rerun]].
int g_suppress_root_doaction = 0;

// Phase D (GOTO_FIFO_UNIFICATION_INCREMENTAL): default flipped from 0 → 1.
// Activates the unified sprite-script dispatch path: gotos issued from inside
// sprite frame scripts FIFO-interleave with the surrounding drain instead of
// firing on the next tick.
static int g_unify_sprite_drain_flag = 1;
void actionSetUnifySpriteDrain(int v) { g_unify_sprite_drain_flag = v ? 1 : 0; }
int  actionUnifySpriteDrain(void)     { return g_unify_sprite_drain_flag; }

static inline ActionQueueEntry* aq_at(size_t i)
{
	return &g_aq[i < g_aq_hole_at ? i : i + g_aq_hole_n];
}

extern void ngPendingFinalizeHold(int step);
void actionQueueHoldPending(void)
{
	g_aq_hold_depth++;
	for (size_t i = 0; i < g_aq_count; i++) aq_at(i)->held++;
	ngPendingFinalizeHold(1);
}
void actionQueueReleasePending(void)
{
	g_aq_hold_depth--;
	for (size_t i = 0; i < g_aq_count; i++)
		if (aq_at(i)->held > 0) aq_at(i)->held--;
	ngPendingFinalizeHold(-1);
}

static void aq_close_hole(void)
{
	if (g_aq_hole_n > 0 && g_aq_hole_at < g_aq_count)
		memmove(&g_aq[g_aq_hole_at], &g_aq[g_aq_hole_at + g_aq_hole_n],
		        (g_aq_count - g_aq_hole_at) * sizeof(*g_aq));
	g_aq_hole_at = g_aq_hole_n = 0;
}

// Before code that puts entries in another order: g_aq[i] is the entry i after it.
static void aq_begin_reorder(void)
{
	aq_close_hole();
	memset(g_aq_from, 0, sizeof(g_aq_from));
}

static int aq_grow(size_t needed)
{
	if (needed + g_aq_hole_n <= g_aq_cap) return 1;
	const int half = g_aq_hole_n >= g_aq_cap / 2;
	aq_close_hole();
	if (needed <= g_aq_cap && half) return 1;
	size_t new_cap = g_aq_cap ? g_aq_cap * 2 : 32;
	while (new_cap < needed) new_cap *= 2;
	ActionQueueEntry* p = (ActionQueueEntry*)realloc(g_aq, new_cap * sizeof(*p));
	if (!p) return needed <= g_aq_cap;
	g_aq = p;
	g_aq_cap = new_cap;
	return 1;
}

static void aq_count_entry(const ActionQueueEntry* e, int added)
{
	const size_t one = added ? 1 : (size_t) -1;
	g_aq_kind_n[e->kind] += one;
	g_aq_pri_n[e->priority] += one;
	if (e->is_unload) g_aq_unload_n += one;
}

// Takes the entry at `idx` out; the order of the others stays.
static ActionQueueEntry aq_take(size_t idx)
{
	const ActionQueueEntry e = *aq_at(idx);
	const size_t at = g_aq_hole_at, n = g_aq_hole_n;
	aq_count_entry(&e, 0);
	if (n > 0 && idx > at)
		memmove(&g_aq[at], &g_aq[at + n], (idx - at) * sizeof(*g_aq));
	else if (n > 0 && idx < at)
		memmove(&g_aq[idx + 1 + n], &g_aq[idx + 1], (at - idx - 1) * sizeof(*g_aq));
	g_aq_hole_at = idx;
	g_aq_hole_n = n + 1;
	g_aq_count--; g_aq_pops++;
	if (idx == g_aq_count) g_aq_hole_at = g_aq_hole_n = 0;
	for (int k = 0; k < AQ_KIND_COUNT; k++)
		if (g_aq_from[k] > idx) g_aq_from[k]--;
	return e;
}

#ifdef SWF_CLIP_INDEX_VERIFY
#include <stdio.h>
// Compares the counts and first indexes with a walk over the queue.
static void aq_verify(void)
{
	size_t kinds[AQ_KIND_COUNT] = {0}, pris[AQ_PRIORITY_COUNT] = {0}, unloads = 0;
	int ok = 1;
	for (size_t i = 0; i < g_aq_count; i++) {
		const ActionQueueEntry* e = aq_at(i);
		ok &= i >= g_aq_from[e->kind];
		kinds[e->kind]++; pris[e->priority]++; unloads += e->is_unload != 0;
	}
	if (!ok || memcmp(kinds, g_aq_kind_n, sizeof(kinds)) != 0
	    || memcmp(pris, g_aq_pri_n, sizeof(pris)) != 0 || unloads != g_aq_unload_n) {
		fprintf(stderr, "queue check failed\n"); abort();
	}
}
#else
#define aq_verify() ((void) 0)
#endif

// The index of the oldest entry of the kind, or g_aq_count.
static size_t aq_first_of_kind(int kind)
{
	aq_verify();
	if (g_aq_kind_n[kind] == 0) return g_aq_count;
	while (g_aq_from[kind] < g_aq_count && (int)aq_at(g_aq_from[kind])->kind != kind) g_aq_from[kind]++;
	return g_aq_from[kind];
}

static int aq_top_priority(void)
{
	for (int p = AQ_PRIORITY_COUNT - 1; p > 0; p--)
		if (g_aq_pri_n[p] != 0) return p;
	return 0;
}

// The ONLOAD or SCRIPT entry that runs next, from index `floor` on: the highest
// priority, the oldest first. -1 when there is none.
static int aq_next_onload_or_script(size_t floor)
{
	const size_t onload = aq_first_of_kind(AQ_KIND_ONLOAD), script = aq_first_of_kind(AQ_KIND_SCRIPT);
	const size_t first = onload < script ? onload : script;
	const int top = aq_top_priority();
	int best = -1;
	int best_pri = -1;
	for (size_t i = first > floor ? first : floor; i < g_aq_count && best_pri < top; i++) {
		const ActionQueueEntry* e = aq_at(i);
		if ((e->kind != AQ_KIND_ONLOAD && e->kind != AQ_KIND_SCRIPT) || e->late || e->held || e->wait_load) continue;
		if ((int)e->priority > best_pri) {
			best_pri = (int)e->priority;
			best = (int)i;
		}
	}
	return best;
}

static int aq_has_construction(void)
{
	if (g_aq_hold_depth > 0) {   // the counts include held entries
		for (size_t i = 0; i < g_aq_count; i++) {
			const ActionQueueEntry* e = aq_at(i);
			if (!e->held && (e->kind == AQ_KIND_CLIP_INIT || e->kind == AQ_KIND_CLIP_CONSTRUCT
			                 || e->kind == AQ_KIND_REGISTER_CTOR)) return 1;
		}
		return 0;
	}
	return g_aq_kind_n[AQ_KIND_CLIP_INIT] + g_aq_kind_n[AQ_KIND_CLIP_CONSTRUCT]
	       + g_aq_kind_n[AQ_KIND_REGISTER_CTOR] != 0;
}

static int aq_has_unload(void)
{
	if (g_aq_hold_depth > 0 && g_aq_unload_n != 0) {   // the count includes held entries
		for (size_t i = 0; i < g_aq_count; i++)
			if (aq_at(i)->is_unload && !aq_at(i)->held) return 1;
		return 0;
	}
	return g_aq_unload_n != 0;
}

void actionQueueCallbackEx(SWFAppContext* app_context,
                           ActionQueueFn fn,
                           void* user,
                           ActionQueuePriority priority,
                           MovieClip* clip,
                           int is_unload,
                           ActionQueueKind kind)
{
	(void)app_context;
	if (!fn) return;
	if (priority >= AQ_PRIORITY_COUNT) priority = AQ_PRIORITY_NORMAL;
	if (kind >= AQ_KIND_COUNT) kind = AQ_KIND_ONLOAD;
	if (!aq_grow(g_aq_count + 1)) return;
	ActionQueueEntry* e = aq_at(g_aq_count++);
	e->fn = fn;
	e->user = user;
	e->clip = clip;
	e->priority = priority;
	e->is_unload = is_unload ? 1 : 0;
	e->queued_in_catchup = catch_up_mode ? 1 : 0;
	e->kind = kind;
	e->order_key = g_aq_order_key;
	e->exec_key = 0;
	e->late = 0;
	e->held = is_unload ? g_aq_hold_depth : 0;   // the replay's own removals wait too
	e->wait_load = 0;
	if (g_aq_script_clip != NULL
	    && (is_unload || kind == AQ_KIND_ATTACH_INIT || (g_aq_attach_live && kind == AQ_KIND_SCRIPT))) {
		e->wait_load = actionLoadedFramePending(g_aq_script_clip);
		g_aq_wait_load_n += (size_t)e->wait_load;
	}
	aq_count_entry(e, 1);
	if (kind == AQ_KIND_CLIP_CONSTRUCT && catch_up_mode) g_aq_catchup_constructs = 1;
}

// s31 w1-exec-order: the constructs of a goto's clips run when the first
// function the script calls after the goto returns, not at the end of the tick
// (gnash displaylist_depths_test2: after note(); _test3: after check_equals();
// both FP32, both a GotoFrame opcode followed by CallFunction).
void actionAQDrainGotoConstructs(SWFAppContext* app_context)
{
	extern int ng_goto_construct_early_enabled(void);
	g_aq_catchup_constructs = 0;
	if (ng_goto_construct_early_enabled())
		actionDrainActionQueueByKind(app_context, AQ_KIND_CLIP_CONSTRUCT);
}

// s31 w1-exec-order: a class clip placed without clip events (or attached by a
// DoInitAction) runs its onLoad after every script and attach init of the tick
// (FP32 registerClassTest2, ActionOrderTest5). The script drains skip a late
// entry; tagShowFrame's actionFlushPendingOnLoads runs it.
void actionAQMarkLastLate(void)
{
	if (g_aq_count > 0) aq_at(g_aq_count - 1)->late = 1;
}

// Moves every entry of `fn` whose user data matches to the back, in order.
void actionAQMoveMatchingToBack(void (*fn)(SWFAppContext*, void*),
                                int (*match)(void* user, void* ud), void* ud)
{
	size_t n = g_aq_count;
	aq_begin_reorder();
	for (size_t i = 0, seen = 0; seen < n; seen++) {
		if (g_aq[i].fn != fn || !match(g_aq[i].user, ud)) { i++; continue; }
		ActionQueueEntry t = g_aq[i];
		memmove(&g_aq[i], &g_aq[i + 1], (n - i - 1) * sizeof(*g_aq));
		g_aq[n - 1] = t;
	}
}

// A goto starting inside a script: the pending loads run before the target
// frame's scripts (ActionOrderTest5 `dynamic load` before `Frame 2 actions`),
// so they become ordinary entries at the back of the queue.
void actionAQSettleLate(void)
{
	size_t n = g_aq_count;
	aq_begin_reorder();
	for (size_t i = 0, seen = 0; seen < n; seen++) {
		if (!g_aq[i].late) { i++; continue; }
		ActionQueueEntry t = g_aq[i];
		memmove(&g_aq[i], &g_aq[i + 1], (n - i - 1) * sizeof(*g_aq));
		t.late = 0;
		t.exec_key = 0;
		g_aq[n - 1] = t;
	}
}

void actionQueueCallback(SWFAppContext* app_context,
                         ActionQueueFn fn,
                         void* user,
                         ActionQueuePriority priority,
                         MovieClip* clip,
                         int is_unload)
{
	actionQueueCallbackEx(app_context, fn, user, priority, clip,
	                      is_unload, AQ_KIND_ONLOAD);
}

// Puts the held entries at the back, in order; 1 when there were any. An attach init then
// keeps its place among the unloads and scripts.
int actionAQReleaseHeld(void)
{
	if (g_aq_wait_load_n == 0) return 0;
	size_t n = g_aq_count;
	aq_begin_reorder();
	for (size_t i = 0, seen = 0; seen < n; seen++) {
		if (!g_aq[i].wait_load) { i++; continue; }
		ActionQueueEntry t = g_aq[i];
		memmove(&g_aq[i], &g_aq[i + 1], (n - i - 1) * sizeof(*g_aq));
		aq_count_entry(&t, 0);
		t.wait_load = 0;
		if (t.kind == AQ_KIND_ATTACH_INIT) t.kind = AQ_KIND_SCRIPT;
		aq_count_entry(&t, 1);
		g_aq[n - 1] = t;
	}
	g_aq_wait_load_n = 0;
	return 1;
}

int actionQueueScriptWaitsForLoaded(void)
{
	return g_aq_script_clip != NULL && actionLoadedFramePending(g_aq_script_clip);
}

void actionQueueGotoScript(ActionQueueFn fn, void* user)
{
	for (size_t i = 0; i < g_aq_count; i++) {
		ActionQueueEntry* e = aq_at(i);
		if (e->kind != AQ_KIND_ATTACH_INIT || e->wait_load || e->held) continue;
		aq_count_entry(e, 0);
		e->kind = AQ_KIND_SCRIPT;
		aq_count_entry(e, 1);
		if (g_aq_from[AQ_KIND_SCRIPT] > i) g_aq_from[AQ_KIND_SCRIPT] = i;
	}
	actionQueueCallbackEx(NULL, fn, user, AQ_PRIORITY_NORMAL, NULL, 0, AQ_KIND_SCRIPT);
	ActionQueueEntry* e = aq_at(g_aq_count - 1);
	if (e->fn != fn || e->user != user || g_aq_script_clip == NULL || e->wait_load) return;
	e->wait_load = actionLoadedFramePending(g_aq_script_clip);
	g_aq_wait_load_n += (size_t)e->wait_load;
}

// Release at the next drain: the last frame function is about to run, and drains once
// the frame's script is queued.
void actionAQReleaseHeldAtDrain(int on) { g_aq_release_due = on; }

static void aq_release_due(void)
{
	if (!g_aq_release_due) return;
	g_aq_release_due = 0;
	actionAQReleaseHeld();
}

// 1 when a script of the sorted exec block waits for a clip inside `holder`.
static void aq_dispatch_sprite_script(SWFAppContext* app_context, void* user);
static MovieClip* aq_sprite_script_clip(const void* user);
int actionAQExecPendingInside(const MovieClip* holder)
{
	for (size_t i = 0; i < g_aq_count; i++) {
		const ActionQueueEntry* e = aq_at(i);
		if (e->exec_key == 0 || e->fn != aq_dispatch_sprite_script) continue;
		for (MovieClip* m = aq_sprite_script_clip(e->user); m != NULL; m = m->parent)
			if (m->parent == holder) return 1;
	}
	return 0;
}

// Drain predicate. kind_filter == -1 means "any kind"; is_unload_filter == -1
// means "any is_unload value".
typedef struct {
	int kind_filter;
	int is_unload_filter;
} DrainFilter;

static int aq_entry_matches(const ActionQueueEntry* e, const DrainFilter* f)
{
	if (e->held) return 0;
	if (f->kind_filter >= 0 && (int)e->kind != f->kind_filter) return 0;
	if (f->is_unload_filter >= 0 && e->is_unload != f->is_unload_filter) return 0;
	return 1;
}

static int aq_pop_index(int* out_index, const DrainFilter* f)
{
	// Ruffle drains highest priority first, FIFO within priority. Scan all
	// entries; track the earliest index at the highest priority seen,
	// restricted to entries matching the filter.
	const int top = aq_top_priority();
	int best = -1;
	int best_pri = -1;
	for (size_t i = f->kind_filter >= 0 ? aq_first_of_kind(f->kind_filter) : 0;
	     i < g_aq_count && best_pri < top; i++) {
		if (!aq_entry_matches(aq_at(i), f) || aq_at(i)->held || aq_at(i)->wait_load) continue;
		int pri = (int)aq_at(i)->priority;
		if (pri > best_pri) {
			best_pri = pri;
			best = (int)i;
		}
	}
	if (best < 0) return 0;
	*out_index = best;
	return 1;
}

static void aq_drain(SWFAppContext* app_context, const DrainFilter* f)
{
	// Loop until no matching entries remain. Re-entrant queues (dispatch
	// pushes more entries) are handled naturally: each iteration re-scans.
	for (;;) {
		int idx = 0;
		if (!aq_pop_index(&idx, f)) break;
		ActionQueueEntry entry = aq_take((size_t)idx);

		// is_unload gating: skip if clip was removed before this entry ran,
		// unless this entry is itself an unload event.
		// CLIP_INIT/CLIP_CONSTRUCT/REGISTER_CTOR queued during natural play
		// (not catch_up_mode) fire chronologically — their placement was real,
		// and Flash semantics fire INIT/CTOR even if the clip is unloaded
		// later in the same drain window. Catch-up-queued entries keep the
		// existing skip filter so goto_commands aggregation (place+remove in
		// same goto sweep) remains canceled.
		// Exception: CLIP_CONSTRUCT always fires. Flash runs
		// onClipEvent(construct) for every clip placed during a goto sweep,
		// even one the same sweep removes (gnash misc-ming.all/action_order/
		// action_execution_order_test6: C1,C2,C3 precede L1..U3). Load and
		// unload stay canceled. CLIP_INIT/REGISTER_CTOR keep the skip: no
		// corpus row measures them against Flash.
		int fires_chronologically =
			entry.kind == AQ_KIND_CLIP_CONSTRUCT
			|| ((entry.kind == AQ_KIND_CLIP_INIT
			     || entry.kind == AQ_KIND_REGISTER_CTOR)
			    && !entry.queued_in_catchup);
		// ... but not a clip the sweep DESTROYED: with no unload handler it is
		// gone at once and never constructs (gnash loop_test6 `movieClip1`, FP32).
		// test6's clips have unload handlers, so they are still pending.
		extern int ng_replay_remove_enabled(void);
		if (entry.kind == AQ_KIND_CLIP_CONSTRUCT && entry.queued_in_catchup
		    && entry.clip && entry.clip->depth == INT_MIN && ng_replay_remove_enabled())
			continue;
		// The initialize event follows the same rule (loop_test6 `movieClip2
		// initialized` for a clip the replay placed and removed).
		if (entry.kind == AQ_KIND_CLIP_INIT && entry.clip
		    && entry.clip->depth != INT_MIN && ng_replay_remove_enabled())
			fires_chronologically = 1;
		if (!entry.is_unload && entry.clip && !fires_chronologically) {
			if (entry.clip->avm1_removed || entry.clip->pending_removal) {
				continue;
			}
		}
		aq_pre_dispatch(app_context, &entry);
		entry.fn(app_context, entry.user);
	}
}

void actionDrainActionQueue(SWFAppContext* app_context)
{
	DrainFilter f = { .kind_filter = -1, .is_unload_filter = -1 };
	aq_drain(app_context, &f);
}

void actionDrainActionQueueFiltered(SWFAppContext* app_context,
                                    int is_unload_filter)
{
	// Clamp defensively to {0,1}; any other value means "any is_unload".
	if (is_unload_filter != 0 && is_unload_filter != 1) is_unload_filter = -1;
	// Phase 1/2 semantics: only drain ONLOAD-kind entries. Other kinds
	// (LOAD, ATTACH_INIT, ROLL) are owned by their own drain sites.
	DrainFilter f = {
		.kind_filter = (int)AQ_KIND_ONLOAD,
		.is_unload_filter = is_unload_filter,
	};
	aq_drain(app_context, &f);
}

// Drain ONLOAD + SCRIPT entries together in FIFO order (used at the
// recompiler-emitted SHOW_FRAME drain site). Preserves the relative
// queue-time order between RemoveObject2-queued unload handlers and
// recompiler-queued DoAction scripts so that their trace output appears
// in the order Flash's ActionQueue model produces. Drain predicate:
//   (kind == AQ_KIND_ONLOAD || kind == AQ_KIND_SCRIPT) AND any is_unload.
//
// After the last unload entry dispatches (no more is_unload entries remain),
// run_pending_finalize() fires so MC Mark/Invalidate happens BEFORE any
// subsequent SCRIPT entry — matching Flash's "MC is removed by the time
// the next-tag DoAction reads its properties" semantics.
extern void run_pending_finalize(SWFAppContext* app_context);

extern int g_natural_wrap_cleanup_pending;
extern int catch_up_backward;
extern size_t catch_up_target;

static int aq_drain_one_onload_or_script(SWFAppContext* app_context);

// Phase 3 of CLIP_EVENT_ROUND_DISPATCH: unified frame-end priority drain.
// Drains INIT → CONSTRUCT → REGISTER_CTOR rounds, then ONLOAD+SCRIPT in
// FIFO. Mirrors Ruffle's Player::run_actions priority pop loop.
// Honors g_drain_suppress_depth so nested drains under an outer drain
// (ng_executeGotoCatchUp's inline target script call) are no-op'd.
//
// Loops until all queues are empty. SCRIPT execution can queue more
// CLIP_INIT/CLIP_CONSTRUCT/REGISTER_CTOR entries (e.g. via gotoAndStop's
// goto catch-up replaying placement tags); those higher-priority entries
// must drain BEFORE any subsequent SCRIPT entry queued in the same round.
// Mirrors Ruffle's run_actions priority-pop loop semantics.
// Key test: displaylist_depths/displaylist_depths_test3 (the gotoAndStop's
// deferred CLIP_CONSTRUCT must fire between the calling script and the
// inline target frame's queued DoAction).
void actionDrainAllInPriorityOrder(SWFAppContext* app_context)
{
	if (g_drain_suppress_depth > 0) return;
	aq_release_due();
#if !defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)
	// Browser-WASM: construct just-placed registerClass timeline sprites (e.g.
	// Minesweeper's FRadioButton components) before this frame's queued root
	// DoAction runs, so a same-frame `group.setValue(...)` sees the constructed
	// component group. NO_GRAPHICS/OFFSCREEN build these at placement time
	// (process_sprite_needs_init); browser-WASM otherwise builds them later in
	// tagShowFrame's advance, after this drain. Idempotent + re-entrancy-guarded.
	// s31 w2-init-action-order: this frame's init actions register the classes
	// this pass looks up, so they run first.
	{
		extern int tagInitActionsQueued(void);
		if (tagInitActionsQueued())
			actionDrainActionQueueByKind(app_context, AQ_KIND_CLIP_INIT);
	}
	{
		extern void ng_construct_pending_registerclass_sprites(SWFAppContext*);
		ng_construct_pending_registerclass_sprites(app_context);
	}
#endif
	// Phase 4 (TRANSFORMED_BY_SCRIPT_WRAP_BACK): preserved from the
	// original actionDrainOnloadAndScript path. Run unsurvivor cleanup
	// before scripts run on natural-wrap catch-up.
	if (g_natural_wrap_cleanup_pending && catch_up_backward) {
		g_natural_wrap_cleanup_pending = 0;
		extern void ng_display_cleanup_unplaced_after(SWFAppContext*, size_t);
		ng_display_cleanup_unplaced_after(app_context, catch_up_target);
	}
	for (;;) {
		const int had_work = aq_has_construction();
		if (had_work) {
			actionDrainActionQueueByKind(app_context, AQ_KIND_CLIP_INIT);
			actionDrainActionQueueByKind(app_context, AQ_KIND_CLIP_CONSTRUCT);
			actionDrainActionQueueByKind(app_context, AQ_KIND_REGISTER_CTOR);
		}
		// Flush deferred sprite scripts before checking for ONLOAD/SCRIPT
		// entries — Phase D unification: gotos issued from sprite frame
		// scripts queue into the deferred list and become visible only
		// after this flush.
		if (g_unify_sprite_drain_flag) {
			actionFlushPendingSpriteScriptsToScriptQueue(app_context);
		}
		// Pop a single ONLOAD/SCRIPT entry, then loop back so any new
		// CLIP_INIT/CLIP_CONSTRUCT/REGISTER_CTOR entries that the SCRIPT
		// queued get drained before the next SCRIPT entry.
		if (aq_next_onload_or_script(0) < 0) {
			if (!had_work) break;
			else continue;
		}
		aq_drain_one_onload_or_script(app_context);
	}
	// No root DoAction this tick (or it already ran): fire any still-deferred
	// root onEnterFrame now, after the drained child scripts.
	actionFireDeferredRootEnterFrame(app_context);
}

// Pop and dispatch a single ONLOAD/SCRIPT entry (highest priority, FIFO).
// Returns 1 if an entry was dispatched (or skipped due to avm1_removed),
// 0 if no matching entries remain. Used by actionDrainAllInPriorityOrder
// to interleave priority-bucket drains between SCRIPT pops.
static int aq_drain_one_onload_or_script(SWFAppContext* app_context)
{
	const int best = aq_next_onload_or_script(0);
	if (best < 0) return 0;
	ActionQueueEntry entry = aq_take((size_t)best);
	if (!entry.is_unload && entry.clip) {
		if (entry.clip->avm1_removed || entry.clip->pending_removal) {
			return 1;
		}
	}
	aq_pre_dispatch(app_context, &entry);
	entry.fn(app_context, entry.user);
	if (entry.is_unload) {
		if (!aq_has_unload()) {
			run_pending_finalize(app_context);
		}
	}
	return 1;
}

void actionDrainOnloadAndScriptOne(SWFAppContext* app_context)
{
	if (g_drain_suppress_depth > 0) return;
	if (g_unify_sprite_drain_flag) {
		actionFlushPendingSpriteScriptsToScriptQueue(app_context);
	}
	aq_drain_one_onload_or_script(app_context);
}

// Returns the current number of entries in the action queue. Used as a
// snapshot value for actionDrainOnloadScriptAbove (see below).
size_t actionAQCount(void)
{
	return g_aq_count;
}

// ---------------------------------------------------------------------------
// s29 browser-attach-order: one AVM1 exec list for the natural advance.
// Flash (FP32 fixture regression/avm1_attach_timeline_frame_order) and Ruffle
// (avm1/runtime.rs run_frame: clip_exec_list, newest-instantiated first, _root
// last) run every child clip's natural-advance frame script in ONE order:
// newest instantiation (place_seq) first, whether the clip is timeline-placed,
// nested or attachMovie'd. Our per-tick advance runs three passes (nested
// early, timeline sprites, the attached pump), each sorted by place_seq on its
// own, so their scripts landed as three blocks (timeline before attached).
// The advance loops stamp every entry they queue with the advancing clip's
// place_seq (actionAQSetOrderKey); the frame loop marks the queue before the
// pre-frame-func advance block and stable-sorts the block's entries by that key
// (desc) after it. Entries queued while a clip advances (its own frame script,
// a newly placed child's init script) keep that clip's slot, as in Ruffle,
// where run_frame_avm1 queues them at the clip's position in the walk.
// Kill switch SWF_EXEC_ORDER_MERGED=0 (A/B only).
// ---------------------------------------------------------------------------
size_t actionAQSetOrderKey(size_t key)
{
	size_t prev = g_aq_order_key;
	g_aq_order_key = key;
	return prev;
}

size_t actionAQGetOrderKey(void) { return g_aq_order_key; }

int actionAQOrderMergedEnabled(void)
{
	static int s = -1;
#ifdef SWF_EXEC_ORDER_MERGED_OFF
	s = 0;  // browser A/B build (no env there): EMCC_CFLAGS=-DSWF_EXEC_ORDER_MERGED_OFF
#endif
	if (s < 0) { const char* e = getenv("SWF_EXEC_ORDER_MERGED"); s = !(e && e[0] == '0'); }
	return s;
}

void actionAQOrderMark(ActionQueueOrderMark* m)
{
	m->count = g_aq_count;
	m->pops = g_aq_pops;
	m->key = actionAQSetOrderKey(0);
}

void actionAQOrderSortSince(const ActionQueueOrderMark* m)
{
	g_aq_order_key = m->key;
	if (!actionAQOrderMergedEnabled()) return;
	// Something drained (or reset) the queue inside the block: the mark's
	// index no longer names the block's first entry. Leave the order alone.
	if (g_aq_pops != m->pops || g_aq_count < m->count) return;
	size_t n = g_aq_count - m->count;
	if (n == 0) return;
	aq_begin_reorder();
	ActionQueueEntry* b = &g_aq[m->count];
	// An entry queued with no advancing clip (key 0) rides with the entry before it.
	for (size_t i = 1; i < n; i++)
		if (b[i].order_key == 0) b[i].order_key = b[i - 1].order_key;
	// Stable insertion sort, key DESC (blocks are tens of entries).
	for (size_t i = 1; i < n; i++) {
		ActionQueueEntry t = b[i];
		size_t j = i;
		while (j > 0 && b[j - 1].order_key < t.order_key) { b[j] = b[j - 1]; j--; }
		b[j] = t;
	}
	for (size_t i = 0; i < n; i++) { b[i].exec_key = b[i].order_key; b[i].order_key = 0; }
}

// ---------------------------------------------------------------------------
// s30 w1-exec-order: per-clip enterFrame immediately before that clip's own
// queued frame script (SWFRecomp-CC-history:SWFRecompDocs/plans/n-exec-order-report.md section 2b, reqs 1 and 3).
// Flash (gnash misc-ming action_order/action_execution_order_test11, Flash-
// verified) and Ruffle (avm1/runtime.rs run_frame -> movie_clip.rs
// run_frame_avm1) walk ONE exec list, newest instantiation first: each clip's
// enterFrame (clip event + onEnterFrame), THEN what its advance queued (its
// frame script, a newly placed child's onClipEvent(load)). Ours advances every
// clip first (the s29-sorted exec block, entries tagged exec_key = advancing
// clip's place_seq) and fires every enterFrame later, at the pre-DoAction
// flush. The enterFrame dispatchers call actionAQRunExecNewer(bound) right
// before each enterFrame with place_seq p, bound = max(p, every enterFrame
// still pending this pass): it runs the queue-front ONLOAD/SCRIPT entries the
// drain would pop next anyway, while their exec_key > bound. The queue order
// itself never changes; only the enterFrames move later, between the block
// entries. Kill switch SWF_EXEC_ORDER_EF=0 (browser -DSWF_EXEC_ORDER_EF_OFF);
// also off with SWF_EXEC_ORDER_MERGED=0 (no exec block).
// ---------------------------------------------------------------------------
int actionAQExecEFEnabled(void)
{
	static int s = -1;
#ifdef SWF_EXEC_ORDER_EF_OFF
	s = 0;
#endif
	if (s < 0) {
		const char* e = getenv("SWF_EXEC_ORDER_EF");
		s = !(e && e[0] == '0') && actionAQOrderMergedEnabled();
	}
	return s;
}

int actionAQExecHasPending(void)
{
	if (!actionAQExecEFEnabled()) return 0;
	for (size_t i = 0; i < g_aq_count; i++)
		if (aq_at(i)->exec_key != 0
		    && !aq_at(i)->late
		    && (aq_at(i)->kind == AQ_KIND_ONLOAD || aq_at(i)->kind == AQ_KIND_SCRIPT)) return 1;
	return 0;
}

void actionAQRunExecNewer(SWFAppContext* app_context, size_t bound)
{
	static int s_active = 0;
	if (s_active || g_drain_suppress_depth > 0 || !actionAQExecEFEnabled()) return;
	s_active = 1;
	// Queued actions run outside the enterFrame dispatch window (the goto
	// deferral rules key on it), as they do in the drain.
	extern int g_inside_enterframe_dispatch;
	int saved_inside = g_inside_enterframe_dispatch;
	g_inside_enterframe_dispatch = 0;
	for (;;) {
		// Mirror actionDrainAllInPriorityOrder: construction kinds first.
		const int ctor = aq_has_construction();
		if (g_unify_sprite_drain_flag)
			actionFlushPendingSpriteScriptsToScriptQueue(app_context);
		// The entry the drain pops next (aq_drain_one_onload_or_script).
		const int best = aq_next_onload_or_script(0);
		if (best < 0 || aq_at((size_t)best)->exec_key <= bound) break;
		if (ctor) {
			actionDrainActionQueueByKind(app_context, AQ_KIND_CLIP_INIT);
			actionDrainActionQueueByKind(app_context, AQ_KIND_CLIP_CONSTRUCT);
			actionDrainActionQueueByKind(app_context, AQ_KIND_REGISTER_CTOR);
			continue;
		}
		aq_drain_one_onload_or_script(app_context);
	}
	g_inside_enterframe_dispatch = saved_inside;
	s_active = 0;
}

// Drain ONLOAD + SCRIPT entries whose queue index is >= `floor`. Used by
// actionCall's CALL_FRAME_FUNC to drain only the entries newly queued by the
// invoked frame's tags, leaving the outer drain's pre-existing pending entries
// untouched. Without this isolation, the inner frame's actionDrainOnloadAndScript
// would leak into the outer queue and process scripts out of order — e.g.
// frame_label_test's `call('/:1')` would re-fire the parent frame's check_equals
// scripts before the called frame's variable-reset script ran. Mirrors Ruffle's
// per-call action stack semantics where each call() pushes/pops a private
// action layer.
void actionDrainOnloadScriptAbove(SWFAppContext* app_context, size_t floor)
{
	for (;;) {
		if (g_unify_sprite_drain_flag) {
			actionFlushPendingSpriteScriptsToScriptQueue(app_context);
		}
		const int best = aq_next_onload_or_script(floor);
		if (best < 0) break;
		ActionQueueEntry entry = aq_take((size_t)best);
		if (!entry.is_unload && entry.clip) {
			if (entry.clip->avm1_removed || entry.clip->pending_removal) {
				continue;
			}
		}
		aq_pre_dispatch(app_context, &entry);
		entry.fn(app_context, entry.user);
		if (entry.is_unload) {
			if (!aq_has_unload()) {
				run_pending_finalize(app_context);
			}
		}
	}
}

void actionDrainOnloadAndScript(SWFAppContext* app_context)
{
	// Path A: when an outer drain is in progress (e.g. ng_executeGotoCatchUp
	// runs funcs[target] inline to queue its DoAction), suppress the nested
	// recompiler-emitted SHOW_FRAME drain so the outer drain picks up the
	// new entries in FIFO order.
	if (g_drain_suppress_depth > 0) return;

	// Phase 4 (TRANSFORMED_BY_SCRIPT_WRAP_BACK): when a natural backward wrap
	// triggered the catch-up (g_natural_wrap_cleanup_pending=1), clean up
	// unsurvivors BEFORE scripts run. Otherwise AS lookups like
	// `_root.mc_green` resolve to a placed-at-later-frame entry that should
	// have been removed by the implicit goto's survives_rewind. Mirrors
	// Ruffle's run_goto remove_child(unsurvivor) ordering: the unsurvivor
	// list is computed from goto_commands aggregation BEFORE running target's
	// run_frame_internal. We approximate by running target's tags (which
	// updates placed_at_frame for survivors) BEFORE the drain, then doing
	// the cleanup here. One-shot: cleared after first drain so later drains
	// (e.g. timer callbacks within the same frame) don't re-run cleanup.
	if (g_natural_wrap_cleanup_pending && catch_up_backward) {
		g_natural_wrap_cleanup_pending = 0;
		extern void ng_display_cleanup_unplaced_after(SWFAppContext*, size_t);
		ng_display_cleanup_unplaced_after(app_context, catch_up_target);
	}

	for (;;) {
		// Phase C (GOTO_FIFO_UNIFICATION_INCREMENTAL): when the unify flag is
		// set, transfer any pending deferred sprite-script entries (queued via
		// ng_gotoFrameCurrentSprite during script execution) into the
		// AQ_KIND_SCRIPT bucket so they FIFO-interleave with the rest of this
		// drain's pops. Per-iteration flush picks up entries queued by scripts
		// that just dispatched. Default-off: with g_unify_sprite_drain=0 the
		// pending queue stays untouched and is cleaned up at end of tick.
		if (g_unify_sprite_drain_flag) {
			actionFlushPendingSpriteScriptsToScriptQueue(app_context);
		}

		const int best = aq_next_onload_or_script(0);
		if (best < 0) break;
		ActionQueueEntry entry = aq_take((size_t)best);
		if (!entry.is_unload && entry.clip) {
			if (entry.clip->avm1_removed || entry.clip->pending_removal) {
				continue;
			}
		}
		aq_pre_dispatch(app_context, &entry);
		entry.fn(app_context, entry.user);
		// After dispatching an UNLOAD, if no more unload entries remain in the
		// queue, fire pending Mark/Invalidate so the next SCRIPT sees the
		// MC's pending_removal/avm1_removed flags.
		if (entry.is_unload) {
			if (!aq_has_unload()) {
				run_pending_finalize(app_context);
			}
		}
	}
}

// Set while the first frame of an AVM1 movie inside an AVM2 Loader is placed: all
// its scripts, init actions included, wait for the next tick (avm1UnderAvm2RunFrame).
int g_aq_hold_scripts = 0;

// Take the entries queued since `from` out of the queue; the caller owns them until
// it puts them back. No other movie's drain can run them meanwhile.
struct AQStash { size_t count; ActionQueueEntry entries[]; };
struct AQStash* actionQueueStash(size_t from)
{
	if (from >= g_aq_count) return NULL;
	size_t n = g_aq_count - from;
	struct AQStash* s = (struct AQStash*) malloc(sizeof(*s) + n * sizeof(ActionQueueEntry));
	if (s == NULL) return NULL;
	s->count = n;
	aq_begin_reorder();
	memcpy(s->entries, &g_aq[from], n * sizeof(ActionQueueEntry));
	for (size_t i = 0; i < n; i++) aq_count_entry(&s->entries[i], 0);
	g_aq_count = from; g_aq_pops++;
	return s;
}

void actionQueueUnstash(struct AQStash* s)
{
	if (s == NULL) return;
	if (aq_grow(g_aq_count + s->count)) {
		aq_close_hole();
		memcpy(&g_aq[g_aq_count], s->entries, s->count * sizeof(ActionQueueEntry));
		g_aq_count += s->count;
		for (size_t i = 0; i < s->count; i++) aq_count_entry(&s->entries[i], 1);
	}
	free(s);
}

void actionDrainActionQueueByKind(SWFAppContext* app_context,
                                  ActionQueueKind kind_filter)
{
	if (kind_filter >= AQ_KIND_COUNT) return;
	if (g_aq_hold_scripts) return;
	DrainFilter f = {
		.kind_filter = (int)kind_filter,
		.is_unload_filter = -1,
	};
	aq_drain(app_context, &f);
	if (kind_filter == AQ_KIND_SCRIPT)
		actionFireDeferredRootEnterFrame(app_context);
}

void* actionQueuePopMatching(ActionQueueKind kind_filter,
                             int (*pred)(void* user, void* ctx),
                             void* ctx)
{
	if (kind_filter >= AQ_KIND_COUNT) return NULL;
	if (pred == NULL) return NULL;
	// Highest-priority, FIFO-within-priority scan matching both kind and
	// the predicate. Pops the chosen entry by sliding the tail. Caller is
	// responsible for dispatching + freeing the user payload.
	int best = -1;
	int best_pri = -1;
	for (size_t i = aq_first_of_kind((int)kind_filter); i < g_aq_count; i++) {
		if ((int)aq_at(i)->kind != (int)kind_filter || aq_at(i)->held) continue;
		if (!pred(aq_at(i)->user, ctx)) continue;
		int pri = (int)aq_at(i)->priority;
		if (pri > best_pri) {
			best_pri = pri;
			best = (int)i;
		}
	}
	if (best < 0) return NULL;
	return aq_take((size_t)best).user;
}

void actionResetActionQueue(SWFAppContext* app_context)
{
	(void)app_context;
	g_aq_count = 0; g_aq_pops++;
	aq_begin_reorder();
	memset(g_aq_kind_n, 0, sizeof(g_aq_kind_n));
	memset(g_aq_pri_n, 0, sizeof(g_aq_pri_n));
	g_aq_unload_n = 0;
}

size_t actionActionQueuePending(void)
{
	return g_aq_count;
}

void* actionQueueFindUserByKind(ActionQueueKind kind,
                                int (*pred)(void* user, void* ctx),
                                void* ctx)
{
	if (pred == NULL) return NULL;
	if (kind >= AQ_KIND_COUNT) return NULL;
	for (size_t i = aq_first_of_kind((int)kind); i < g_aq_count; i++) {
		if (aq_at(i)->kind != kind) continue;
		if (pred(aq_at(i)->user, ctx)) return aq_at(i)->user;
	}
	return NULL;
}

// Phase 6: AQ_KIND_SCRIPT dispatcher. The payload is just the function
// pointer boxed so the generic ActionQueueFn signature can carry it.
typedef struct {
	void (*fn)(SWFAppContext*);
} PendingScript;

static void aq_dispatch_script(SWFAppContext* app_context, void* user)
{
	PendingScript* p = (PendingScript*)user;
	MovieClip* saved_script_clip = g_aq_script_clip;
	g_aq_script_clip = actionChildMovieAdvancing();
	// A script of a loaded movie's own timeline: tellTarget("") comes back to that movie,
	// not to the root (FP32, regression/avm1_field_variable_loaded).
	extern void actionSetBaseClip(MovieClip* mc);
	extern MovieClip* actionGetBaseClip(void);
	MovieClip* saved_base = actionGetBaseClip();
	if (saved_base == NULL && g_aq_script_clip != NULL) actionSetBaseClip(g_aq_script_clip);
	g_aq_script_depth++;
	if (p && p->fn) p->fn(app_context);
	g_aq_script_depth--;
	actionSetBaseClip(saved_base);
	g_aq_script_clip = saved_script_clip;
	free(p);
}

// Non-zero while actionImportAssets replays an IMPORTED movie's frame 0 to
// register its character definitions. Flash's ImportAssets imports SYMBOLS
// only — the imported movie's own timeline never plays — so the root DoAction
// the recompiler queues out of that frame must be dropped
// (import_assets/avm1_imports_avm1 otherwise traces the loadee's own
// "Hello from right_eye.swf"). The imported movie's DoInitAction scripts are
// unaffected: those run from `entry->init_func`, not from this replay.
int g_import_assets_frame0 = 0;

void actionQueueScript(SWFAppContext* app_context,
                       void (*fn)(SWFAppContext*))
{
	if (!fn) return;
	if (g_import_assets_frame0) return;
	// Browser-WASM: skip re-queueing the root DoAction while the playhead is
	// parked on a stopped frame (set by swf.c). See g_suppress_root_doaction.
	if (g_suppress_root_doaction) return;
	PendingScript* p = (PendingScript*)malloc(sizeof(*p));
	if (!p) return;
	p->fn = fn;
	actionQueueCallbackEx(app_context, aq_dispatch_script, p,
	                      AQ_PRIORITY_NORMAL, NULL, 0, AQ_KIND_SCRIPT);
}

// Phase 7b: sprite DoAction dispatcher. Restores the sprite's MC context
// (captured at queue time) before firing the script, then restores whatever
// context was active at drain time. Required because the SHOW_FRAME
// pre-drain runs with root-level g_current_context, but sprite scripts
// expect to see their sprite's MC — they resolve `this`, `_parent`,
// local vars, etc. against it.
typedef struct {
	void (*fn)(SWFAppContext*);
	MovieClip* ctx_mc;
	MovieClip* ctx_base;
	DisplayObject* ctx_sprite_obj;
} PendingSpriteScript;

extern MovieClip* g_current_context;
extern DisplayObject* g_current_sprite_obj;
extern void actionSetCurrentContext(MovieClip* mc);
extern void actionSetBaseClip(MovieClip* mc);
extern MovieClip* actionGetBaseClip(void);

extern int g_settarget_explicit_root;
extern int g_settarget_invalid;
extern int g_settarget_none;
extern int g_settarget_context_changed;
extern MovieClip* g_settarget_saved_context;

// Phase 7b fix: bump sprite-init depth during sprite-script dispatch so
// ng_isInsideSpriteInit() reports true for the duration. Pre-7b ran sprite
// DoActions from inside process_sprite_init_at_depth (g_sprite_init_depth>0),
// which made actionGotoFrame / actionNextFrame / CallMethod("nextFrame" etc.)
// take the inline-goto-catch-up path inside the script — so removing _root
// went through tagRemoveObject2 synchronously, updating avm1_removed before
// the next halt check. Under 7b, the script runs from the drain at root
// level where sprite_init_depth was 0, and those paths silently deferred the
// goto — the MC stayed alive for the rest of the script, so continuation
// lines like "clip 6 BAD" printed that pre-7b halted at.
extern int ng_isInsideSpriteInit(void);
extern void ng_bumpSpriteInitDepth(void);
extern void ng_unbumpSpriteInitDepth(void);

// Phase 7b fix: return 1 if the captured MC or any ancestor has been removed
// (avm1_removed, pending_removal, or depth==INT_MIN marker). Covers nested
// children whose own avm1_removed isn't set because fire_recursive_child_unloads
// invalidates by (name, parent-DL-depth) and the child MC's depth field wasn't
// synced to that DL depth. Pre-7b, timeline sprite scripts fired via
// tagShowFrame's Phase 2 which was a no-op if sprite_needs_init was cleared by
// removal; 7b queues scripts at Phase 1 eager and fires them at root-level
// drain, where a mid-drain GotoFrame can remove the MC before its script runs.
// Key canary: avm1/register_and_init_order — script_4's GotoFrame(1) removes
// timeline "a"/"b" before the FIFO drain reaches their queued sprite DoActions.
static int aq_sprite_ctx_removed(MovieClip* mc)
{
	for (MovieClip* cur = mc; cur != NULL; cur = cur->parent) {
		if (cur->avm1_removed || cur->pending_removal || cur->depth == INT_MIN)
			return 1;
	}
	return 0;
}

// s23 w2-attached-timeline (Flash fp10, gnash movieclip_destruction_test3): a
// clip removed by removeMovieClip that is kept alive by its OWN onUnload (the
// deferred-removal branch: pending_removal, shifted depth, not INT_MIN) still
// runs a frame action that was already queued for it this tick. A clip whose
// ANCESTOR was removed (or that is alive only because a descendant defines
// onUnload) does not. Ruffle and fp9 drop both; output.txt is fp10.
static int aq_removed_but_self_kept_alive(MovieClip* mc)
{
	extern int actionMcHasOwnOnUnload(MovieClip* mc);
	if (mc->depth == INT_MIN || !mc->pending_removal || !actionMcHasOwnOnUnload(mc))
		return 0;
	for (MovieClip* a = mc->parent; a != NULL; a = a->parent)
		if (a->avm1_removed || a->pending_removal || a->depth == INT_MIN)
			return 0;
	return 1;
}

static MovieClip* aq_sprite_script_clip(const void* user)
{
	return user != NULL ? ((const PendingSpriteScript*)user)->ctx_mc : NULL;
}

static void aq_dispatch_sprite_script(SWFAppContext* app_context, void* user)
{
	PendingSpriteScript* p = (PendingSpriteScript*)user;
	if (!p) return;
	// Skip if the captured MC (or any ancestor) was removed between queue and
	// dispatch — see aq_sprite_ctx_removed above.
	if (p->ctx_mc != NULL && aq_sprite_ctx_removed(p->ctx_mc)
	    && !aq_removed_but_self_kept_alive(p->ctx_mc)) {
		free(p);
		return;
	}
	MovieClip* saved_ctx = g_current_context;
	MovieClip* saved_base = actionGetBaseClip();
	DisplayObject* saved_obj = g_current_sprite_obj;
	// Save g_settarget_* flags so any SetTarget state mutated by the sprite
	// script (e.g. SetTarget("") against a removed base_clip which sets
	// g_settarget_none=1) doesn't leak out to sibling scripts in the same
	// drain batch (script_10 actionPlay would early-return and root stays
	// stopped). Pre-7b's process_sprite_init_at_depth Phase 2 path already
	// did this; aq_dispatch_sprite_script needs to match.
	int saved_explicit_root = g_settarget_explicit_root;
	int saved_invalid = g_settarget_invalid;
	int saved_none = g_settarget_none;
	int saved_ctx_changed = g_settarget_context_changed;
	MovieClip* saved_ctx_save = g_settarget_saved_context;
	g_settarget_explicit_root = 0;
	g_settarget_invalid = 0;
	g_settarget_none = 0;
	g_settarget_context_changed = 0;
	g_settarget_saved_context = NULL;
	if (p->ctx_mc) {
		actionSetCurrentContext(p->ctx_mc);
		actionSetBaseClip(p->ctx_base ? p->ctx_base : p->ctx_mc);
	}
	// Restore g_current_sprite_obj unconditionally. In browser-WASM
	// (USE_WEBGPU without OFFSCREEN_RENDER) the exec_sprite_frame stub
	// in graphics_stubs.c sets g_current_sprite_obj but doesn't swap
	// g_current_context, so ctx_mc captured here is NULL even though
	// ctx_sprite_obj is valid. Without restoring it, the dispatched
	// sprite script sees g_current_sprite_obj == NULL and an inline
	// actionStop()/actionPlay() routes via the root-timeline fallback
	// (is_playing = 0) instead of stopping the sprite — Doodle Jump's
	// hero kept cycling through its 4-frame timeline.
	g_current_sprite_obj = p->ctx_sprite_obj;
	ng_bumpSpriteInitDepth();
	MovieClip* saved_script_clip = g_aq_script_clip;
	g_aq_script_clip = p->ctx_mc;
	g_aq_script_depth++;
	if (p->fn) p->fn(app_context);
	g_aq_script_depth--;
	g_aq_script_clip = saved_script_clip;
	ng_unbumpSpriteInitDepth();
	actionSetCurrentContext(saved_ctx);
	actionSetBaseClip(saved_base);
	g_current_sprite_obj = saved_obj;
	g_settarget_explicit_root = saved_explicit_root;
	g_settarget_invalid = saved_invalid;
	g_settarget_none = saved_none;
	g_settarget_context_changed = saved_ctx_changed;
	g_settarget_saved_context = saved_ctx_save;
	free(p);
}

void actionQueueSpriteScriptCaptured(SWFAppContext* app_context,
                                      void (*fn)(SWFAppContext*),
                                      void* ctx_mc,
                                      void* ctx_base,
                                      void* ctx_sprite_obj)
{
	if (!fn) return;
	PendingSpriteScript* p = (PendingSpriteScript*)malloc(sizeof(*p));
	if (!p) return;
	p->fn = fn;
	p->ctx_mc = (MovieClip*)ctx_mc;
	p->ctx_base = (MovieClip*)ctx_base;
	p->ctx_sprite_obj = (DisplayObject*)ctx_sprite_obj;
	actionQueueCallbackEx(app_context, aq_dispatch_sprite_script, p,
	                      AQ_PRIORITY_NORMAL, NULL, 0, AQ_KIND_SCRIPT);
}

void actionQueueSpriteScript(SWFAppContext* app_context,
                              void (*fn)(SWFAppContext*))
{
	// Capture at queue time. During Phase 1 eager init, g_current_context is
	// the sprite whose frame_0 is executing; exec_sprite_frame sets it via
	// actionSetCurrentContext + actionSetBaseClip; g_current_sprite_obj tracks
	// the DisplayObject.
	actionQueueSpriteScriptCaptured(app_context, fn,
	                                 (void*)g_current_context,
	                                 (void*)actionGetBaseClip(),
	                                 (void*)g_current_sprite_obj);
}

// Stage 3 collector root helper: expose every queued entry's (fn, user) so
// action.c can mark object references held inside heap payloads (e.g. the
// deferred XML-load payload's doc pointer). Entries are opaque here — the
// callback owner knows which dispatch fns carry object-bearing payloads.
void actionQueueGcForEach(void (*cb)(void* fn, void* user))
{
	for (size_t i = 0; i < g_aq_count; i++)
		cb((void*)aq_at(i)->fn, aq_at(i)->user);
}

// Sprite display-list realloc rebase (see swf.h ALIASING RULE): queued
// sprite-script payloads capture ctx_sprite_obj = a DisplayObject* into a
// sprite display list. When that list's buffer moves, still-queued payloads
// must be repointed or the dispatch dereferences freed memory. Safe to call
// mid-drain: aq_drain pops an entry before dispatching it, so every entry
// still in g_aq[] holds a live payload.
void actionQueueRebaseSpriteObjPayloads(void* old_base, size_t old_bytes,
                                        void* new_base)
{
	uintptr_t lo = (uintptr_t)old_base;
	uintptr_t hi = lo + old_bytes;
	for (size_t i = 0; i < g_aq_count; i++) {
		if (aq_at(i)->fn != aq_dispatch_sprite_script || aq_at(i)->user == NULL)
			continue;
		PendingSpriteScript* p = (PendingSpriteScript*)aq_at(i)->user;
		uintptr_t v = (uintptr_t)p->ctx_sprite_obj;
		if (v >= lo && v < hi)
			p->ctx_sprite_obj = new_base
				? (DisplayObject*)((char*)new_base + (v - lo))
				: NULL;  // new_base==NULL: buffer being FREED, not moved
	}
}
