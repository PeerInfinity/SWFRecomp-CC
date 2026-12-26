#pragma once

#include <common.h>
#include <actionmodern/variables.h>

// Forward declaration
typedef struct SWFAppContext SWFAppContext;

/**
 * ASObject - ActionScript Object with Reference Counting
 *
 * This structure implements compile-time reference counting for object/array opcodes.
 * The recompiler (SWFRecomp) emits inline refcount increment/decrement operations,
 * providing deterministic memory management without runtime GC.
 */

// Forward declaration for property structure
typedef struct ASProperty ASProperty;

/**
 * Property Attribute Flags (ECMA-262 compliant)
 *
 * These flags control property behavior during enumeration, deletion, and assignment.
 */
#define PROPERTY_FLAG_ENUMERABLE  0x01  // Property appears in for..in loops (default for user properties)
#define PROPERTY_FLAG_WRITABLE    0x02  // Property can be modified (default for user properties)
#define PROPERTY_FLAG_CONFIGURABLE 0x04 // Property can be deleted (default for user properties)

// Permanently non-writable — survives ASSetPropFlags clearing READ_ONLY.
// Used for NetConnection.__proto__ and similar deeply protected properties.
// ASSetPropFlags only touches bits 0x01-0x04, so this bit is never cleared by script.
#define PROPERTY_FLAG_PERM_READONLY 0x80

// Permanently non-enumerable — survives ASSetPropFlags clearing DontEnum.
// Used for the `arguments` object's callee/caller/__proto__ slots: Flash's
// arguments object exposes NO enumerable properties, and
// `ASSetPropFlags(arguments, null, 6, 1)` does not make them visible
// (gnash actionscript.all/Function.as:487-500 — Flash traces 0 both before and
// after the ASSetPropFlags call, while gnash itself expects 5).
// ASSetPropFlags only touches bits 0x01-0x04, so this bit is never cleared by
// script. Only the ARRAY for-in walkers honor it (arguments is an ASArray).
#define PROPERTY_FLAG_PERM_DONTENUM 0x40

// Default flags for user-created properties (fully mutable and enumerable)
#define PROPERTY_FLAGS_DEFAULT (PROPERTY_FLAG_ENUMERABLE | PROPERTY_FLAG_WRITABLE | PROPERTY_FLAG_CONFIGURABLE)

// Flags for DontEnum properties (internal/built-in properties)
#define PROPERTY_FLAGS_DONTENUM (PROPERTY_FLAG_WRITABLE | PROPERTY_FLAG_CONFIGURABLE)

// Native backing type (for __initializeNative detection)
// Objects created by native constructors cannot be re-initialized as a different native type.
enum NativeType {
	NATIVE_NONE = 0,
	NATIVE_ARRAY = 1,
	NATIVE_STRING = 2,
	NATIVE_NUMBER = 3,
	NATIVE_BOOLEAN = 4,
	NATIVE_DATE = 5,
	NATIVE_SOUND = 6,
	NATIVE_XML = 7,
	NATIVE_XMLNODE = 8,
	NATIVE_TEXTFIELD = 9,
	NATIVE_TEXTFORMAT = 10,
	NATIVE_BITMAPDATA = 11,
	NATIVE_LOADVARS = 12,
	NATIVE_LOCALCONNECTION = 13,
	NATIVE_MOVIECLIPLOADER = 14,
	NATIVE_PRINTJOB = 15,
	NATIVE_BUTTON = 16,
	NATIVE_TEXTSNAPSHOT = 17,
	NATIVE_COLORTRANSFORM = 18,
	NATIVE_TRANSFORM = 19,
	NATIVE_FILTER = 20,
	NATIVE_STYLESHEET = 21,
	NATIVE_FILEREF = 22,
	NATIVE_RANDO = 23,  // Archipelago Rando client (see rando.c, WITH_AP)
};

typedef struct ASObject
{
	u32 refcount;           // Reference count (starts at 1 on allocation)
	u32 num_properties;     // Number of properties allocated
	u32 num_live;           // Number of properties
	u32 num_slots;          // Slots of properties[] in use: the properties, in insertion
	                        // order, and the holes that deletes left between them.
	                        // Walk with propNext / propPrev, which pass over the holes.
	ASProperty* properties; // Dynamic array of properties

	// Optional open-addressing name_hash->slot index, built lazily once an
	// object grows large (see PROP_HASH_THRESHOLD in object.c). NULL/0 means
	// "use the linear scan" (the common case for small objects).
	u32* hash_index;        // table of slot indices, or NULL
	u32 hash_capacity;      // power-of-2 capacity of hash_index, or 0

	// Interface support (for ActionScript 2.0 implements keyword)
	u32 interface_count;           // Number of interfaces this class implements
	struct ASObject** interfaces;  // Array of interface constructors

	// Native backing type (0 = pure ActionScript object, >0 = native-backed)
	u8 native_type;
	// 1 once a native constructor (or placement) has defined its lazy prototype
	// members on this object: at most once per object, whatever the class
	// (action.c lazyProtoDefine; avm1/lazy_prototype_shared).
	u8 lazy_props_defined;
	// Groups of names (MOUSE_NAMES_*) of which the object was ever given one: set by
	// setProperty, never cleared. See chainHasMouseNames.
	u8 mouse_names;

	// --- Memory-reclamation instrumentation (Stage 0 of
	// SWFRecomp-CC-history:SWFRecompDocs/plans/memory-reclamation-plan.md). Also the sweep
	// infrastructure for the (measurement-gated) Stage 3 collector. ---
	u8 mt_kind;             // MT_KIND_* allocation-site tag (leak attribution)
	u8 mt_mark;             // scratch mark bit (report classifier / future sweep)
	u8 mt_pending;          // queued for tick-boundary destruction (see releaseObject)
	u32 mt_pending_idx;     // its slot in that queue, so an inline destroy can tombstone it
	struct ASObject* mt_prev;  // intrusive all-objects list (O(1) link/unlink)
	struct ASObject* mt_next;
} ASObject;

// Allocation-site tags for leak attribution (mt_kind)
#define MT_KIND_PLAIN  0   // ordinary script object
#define MT_KIND_DPROPS 1   // allocated as a MovieClip's dynamic_props
// Poison tag stamped on swept-but-quarantined objects/arrays by the Stage 3
// collector (SWF_GC=quarantine). Any runtime access to a poisoned object is a
// missed GC root — swfGcPoisonTrap aborts loudly so soak runs surface it.
#define MT_KIND_GC_POISONED 0xDD

struct ASProperty
{
	char* name;             // Property name (heap-allocated)
	u32 name_length;        // Length of property name
	u32 name_hash;          // Case-folded hash of name (fast pre-filter for lookups; see name_fold_hash in object.c)
	u8 flags;               // Property attribute flags (PROPERTY_FLAG_*)
	u16 flash_flags;        // Flash property flags (for ASSetPropFlags version visibility)
	ActionVar value;        // Property value (can be any type)
	void* getter;           // ASFunction* or NULL (for addProperty virtual properties)
	void* setter;           // ASFunction* or NULL (for addProperty virtual properties)
	u32 vprop_id;           // Unique id of this addProperty registration (0 = unassigned;
	                        // lazily assigned on first accessor dispatch). Keys the SWF7+
	                        // getter/setter re-entry counter: delete + re-addProperty
	                        // creates a new zeroed slot and therefore a fresh counter.
};

/**
 * Holes
 *
 * deleteProperty leaves a hole in a large object instead of moving every later
 * property down, so a delete costs the same whatever the size. A hole has no name.
 * The last slot in use is never a hole. setProperty closes the holes when the array
 * is full, at the point where it may move the properties anyway. A delete in a small
 * object (PROP_HOLE_MIN_SLOTS in object.c) still closes the gap at once.
 *
 * Every walk has this form, or the same with propPrev from num_slots:
 *     for (u32 i = propNext(o, 0); i < o->num_slots; i = propNext(o, i + 1))
 *
 * -DSWF_PROP_HOLES_VERIFY=1 or =2 tests the walks: every new property gets a hole in
 * front of it, in every object, and a hole holds a name that cannot be read. With =2
 * the holes are closed as usual, with =1 never.
 */
#ifdef SWF_PROP_HOLES_VERIFY
#define PROP_HOLE_NAME ((char*)(uintptr_t)0xDEAD000000000000ull)
#else
#define PROP_HOLE_NAME ((char*)0)
#endif

static inline int propIsHole(const ASObject* obj, u32 i)
{
	return obj->properties[i].name == PROP_HOLE_NAME;
}

// The first property at slot i or after it; num_slots (or i, if larger) if there is none.
static inline u32 propNext(const ASObject* obj, u32 i)
{
	while (i < obj->num_slots && propIsHole(obj, i)) i++;
	return i;
}

// The last property before slot i; -1 if there is none.
static inline s32 propPrev(const ASObject* obj, u32 i)
{
	if (i > obj->num_slots) i = obj->num_slots;
	while (i > 0 && propIsHole(obj, i - 1)) i--;
	return (s32)i - 1;
}

/**
 * Global Objects
 *
 * Global singleton objects available in ActionScript.
 */

// Global object (_global in ActionScript)
// Initialized on first use via initTime()
extern ASObject* global_object;

/**
 * Object Lifecycle Primitives
 *
 * These functions are called by generated code to manage object lifetimes.
 */

// Allocate new object with initial capacity
// Returns object with refcount = 1
ASObject* allocObject(SWFAppContext* app_context, u32 initial_capacity);

// allocObject + tags the object MT_KIND_DPROPS for leak attribution.
// Use for every `mc->dynamic_props = ...` attach site (behavior-identical to
// allocObject otherwise).
ASObject* allocDynamicProps(SWFAppContext* app_context, u32 initial_capacity);

/**
 * Memory-reclamation instrumentation (Stage 0)
 *
 * Cheap always-on counters + intrusive live lists, maintained by
 * allocObject/allocArray and the two release-at-zero blocks. The report is
 * emitted at exit only when the SWF_MEM_REPORT env var is set (native), so
 * default builds/CI output is byte-identical.
 */

// Live counts (total allocs minus frees) — cheap enough for a per-frame HUD.
u32 swfMemLiveObjects(void);
u32 swfMemLiveArrays(void);

// Classified live-set summary to stderr (native; also callable manually).
void swfMemReport(void);

// swfMemReport if SWF_MEM_REPORT is set (native builds; no-op otherwise).
// Called by the frame loops just before heap_shutdown — must NOT run from
// atexit, because heap_shutdown unmaps the pool that MovieClips live in.
// (An env-gated atexit fallback covers abnormal exits while the pool is
// still mapped, e.g. heap_alloc OOM exit(1).)
void swfMemReportAtExitIfEnabled(void);

// Called by heap_shutdown: the MC pool is about to be unmapped, so the
// report's registry walk is no longer safe (disables the atexit fallback).
void swfMemMarkUnsafeToWalk(void);

// Increment reference count
// Should be called when:
// - Storing object in a variable
// - Adding object to an array/container
// - Assigning object to a property
// - Returning object from a function
void retainObject(ASObject* obj);

// Decrement reference count, free if zero
// Should be called when:
// - Popping object from stack (if not stored)
// - Overwriting a variable that held an object
// - Removing object from array
// - Function/scope cleanup
void releaseObject(SWFAppContext* app_context, ASObject* obj);

/**
 * Property Management
 *
 * Functions for manipulating object properties.
 */

// Get property by name (returns NULL if not found)
ActionVar* getProperty(ASObject* obj, const char* name, u32 name_length);

// getProperty with the hash of the name given: for a literal that is read often, whose
// hash the caller keeps.
u32 propertyNameHash(const char* name, u32 name_length);
ActionVar* getPropertyHashed(ASObject* obj, const char* name, u32 name_length, u32 name_hash);

// Get property by name with prototype chain traversal (returns NULL if not found)
// Walks up the __proto__ chain to find inherited properties
ActionVar* getPropertyWithPrototype(ASObject* obj, const char* name, u32 name_length);

// The mouse asks every clip of a movie for its handlers, and most have none.
#define MOUSE_NAMES_BUTTON 1   // onPress, onRelease, onReleaseOutside, onRollOver, onRollOut, onDragOver, onDragOut
#define MOUSE_NAMES_CLIP   2   // onMouseMove, onMouseDown, onMouseUp
#define MOUSE_NAMES_PROTO  4   // __proto__
// 0: getPropertyWithPrototype finds none of the group's names. 1: ask it.
int chainHasMouseNamesAbove(ASObject* obj, u8 group);
static inline int chainHasMouseNames(ASObject* obj, u8 group)
{
	if (obj == NULL || (obj->mouse_names & (group | MOUSE_NAMES_PROTO)) == 0) return 0;
	return (obj->mouse_names & group) != 0 || chainHasMouseNamesAbove(obj, group);
}

// Find property struct with prototype chain traversal (returns ASProperty* or NULL)
// Unlike getPropertyWithPrototype which returns just the value, this returns the full
// property struct including getter/setter for addProperty virtual properties.
ASProperty* findPropertyStructWithPrototype(ASObject* obj, const char* name, u32 name_length);

// Set property by name (creates if not exists)
// Handles refcount management if value is an object
void setProperty(SWFAppContext* app_context, ASObject* obj, const char* name, u32 name_length, ActionVar* value);

// Set property with explicit flags (creates if not exists, sets flags on creation)
void setPropertyWithFlags(SWFAppContext* app_context, ASObject* obj, const char* name, u32 name_length, ActionVar* value, u8 flags);

// Check if property exists ignoring flash_flags visibility (for hasOwnProperty)
bool hasPropertyRaw(ASObject* obj, const char* name, u32 name_length);
ASProperty* findPropertyRaw(ASObject* obj, const char* name, u32 name_length);

// Rebuild the property lookup index after directly reordering/removing entries
// in obj->properties[] outside object.c (no-op if the object has no index).
void objectRehashIndex(ASObject* obj);

// Close the holes, for code that moves the properties itself. Moves them.
void objectCloseHoles(ASObject* obj);

// Check if a property with given flash_flags is hidden at the current SWF version
int isPropertyHiddenAtVersion(u16 flash_flags);

// Delete property by name (returns true if deleted or not found, false if protected)
// Handles refcount management if value is an object
bool deleteProperty(SWFAppContext* app_context, ASObject* obj, const char* name, u32 name_length);

// SWF version-aware name comparison (case-insensitive for SWF <= 6 with Unicode case folding)
int swf_name_match(const char* a, const char* b);

/**
 * Interface Management (ActionScript 2.0)
 *
 * Functions for implementing interface support via the implements keyword.
 */

// Set the list of interfaces that a constructor implements
// Used by ActionImplementsOp (0x2C)
// Takes ownership of the interfaces array
void setInterfaceList(SWFAppContext* app_context, ASObject* constructor, ASObject** interfaces, u32 count);

// Check if an object implements a specific interface
// Returns 1 if the object's constructor implements the interface, 0 otherwise
// Performs recursive check for interface inheritance
int implementsInterface(ASObject* obj, ASObject* interface_ctor);

// Get the constructor function for an object
// Returns the constructor property if it exists, NULL otherwise
ASObject* getConstructor(ASObject* obj);

/**
 * ASArray - ActionScript Array with Reference Counting
 *
 * Arrays store elements in a dynamic array with automatic growth.
 * Like objects, arrays use reference counting for memory management.
 */

typedef struct ASArray
{
	u32 refcount;           // Reference count (starts at 1 on allocation)
	u32 length;             // Logical length (stored as u32, displayed as i32)
	u32 capacity;           // Allocated capacity
	ActionVar* elements;    // Dynamic array of elements
	ASObject* props;        // Non-index string properties (lazily allocated)
	char** enum_keys;       // Insertion-ordered key names for enumeration (NULL until first set)
	u32 enum_count;         // Number of entries in enum_keys
	u32 enum_capacity;      // Allocated capacity of enum_keys

	// Memory-reclamation instrumentation (see ASObject counterparts)
	u8 mt_mark;             // scratch mark bit (report classifier / GC sweep)
	u8 mt_kind;             // MT_KIND_* tag (poison marker for the GC quarantine)
	u8 mt_pending;          // queued for tick-boundary destruction (see releaseArray)
	u32 mt_pending_idx;     // its slot in that queue, so an inline destroy can tombstone it
	struct ASArray* mt_prev;   // intrusive all-arrays list (O(1) link/unlink)
	struct ASArray* mt_next;

	// Creation-time `_global.Array` (Ruffle dd4e73d59; see arrayResolveGlobalCtor
	// in action.c). virt_ctor is a VIRTUAL own `constructor` (DONT_ENUM |
	// DONT_DELETE) kept out of props so array literals allocate nothing extra;
	// it is materialised into props on write. no_proto_fallback: the array was
	// created while `_global.Array` was replaced, so member reads must not fall
	// back to the builtin Array.prototype.
	struct ASFunction* virt_ctor;
	u8 no_proto_fallback;

	// Hash table over enum_keys (index + 1, 0 = free), built once an array has many
	// keys. enum_hash_cap 0 = none; see arrayFindKey.
	u32* enum_hash;
	u32 enum_hash_cap;
} ASArray;

/**
 * Array Lifecycle Primitives
 */

// Allocate new array with initial capacity
// Returns array with refcount = 1
ASArray* allocArray(SWFAppContext* app_context, u32 initial_capacity);

// Increment reference count for array
void retainArray(ASArray* arr);

// Decrement reference count for array, free if zero
void releaseArray(SWFAppContext* app_context, ASArray* arr);

// Get element at index (returns NULL if out of bounds)
ActionVar* getArrayElement(ASArray* arr, u32 index);

// Set element at index (grows array if needed)
void setArrayElement(SWFAppContext* app_context, ASArray* arr, u32 index, ActionVar* value);

// setArrayElement for an index that has never been set on this array, such as
// one past the end while filling a new array. Setting n elements is then linear.
void setNewArrayElement(SWFAppContext* app_context, ASArray* arr, u32 index, ActionVar* value);

// Track key insertion order for Flash-compatible for-in enumeration
void arrayTrackKey(ASArray* arr, const char* key, u32 key_len);
// Remove a key from the enumeration order (compacts the list).
void arrayUntrackKey(ASArray* arr, const char* key, u32 key_len);
// Move a key to the end of the enumeration order (Flash re-insert on assign).
void arrayReinsertKey(ASArray* arr, const char* key, u32 key_len);

/**
 * Debug/Testing Functions
 */

#ifdef DEBUG
// Verify object refcount matches expected value (assertion)
void assertRefcount(ASObject* obj, u32 expected);

// Print object state for debugging
void printObject(ASObject* obj);

// Print array state for debugging
void printArray(ASArray* arr);
#endif

/**
 * Stage 3 root-traced mark-sweep collector (memory-reclamation plan §Stage 3).
 *
 * Liveness = reachability from the root set; refcounts are advisory (borrowed
 * edges everywhere) and are IGNORED for the collection decision. Runs only
 * between frames (VM quiescent), at a tunable tick cadence. Default-off;
 * enabled via env vars on native builds:
 *   SWF_GC=count       mark + report would-sweep set, free nothing
 *   SWF_GC=quarantine  poison + park swept objects, free K collections later;
 *                      any access to a poisoned object aborts (missed root!)
 *   SWF_GC=1|free|on   real free
 *   SWF_GC_CADENCE=N   collect every N ticks (default 60)
 *   SWF_GC_VERBOSE=1   per-collection stderr line
 */

// Mark primitives (idempotent; safe on NULL). MarkVar handles OBJECT/ARRAY/
// FUNCTION-typed values and ignores everything else (MOVIECLIP values are
// non-owning and may dangle — never traced). MarkFunctionPtr takes an
// ASFunction* as void* and traces its prototype_obj/own_props/captured_scope.
void swfGcMarkObject(ASObject* obj);
void swfGcMarkArray(ASArray* arr);
void swfGcMarkVar(ActionVar* v);
void swfGcMarkFunctionPtr(void* fn);

// Per-tick entry point — env config on first call, cadence + quiescence gate,
// then a full collection. Call at tick boundaries only (after the eval-stack
// reset). The collection itself is a no-op unless SWF_GC is set, but the call
// ALWAYS drains pending destroys first (see swfDrainPendingDestroys), so it is
// not a no-op even with the collector off.
void swfGcMaybeCollect(SWFAppContext* app_context);
int swfGcVisitClips(SWFAppContext* app_context, void (*visit)(const void* clip));

// Destroy everything that reached refcount 0 since the last call. Safe ONLY at
// a tick boundary, where the VM is quiescent (eval stack reset, no script frame
// alive) — the same precondition as actionDrainDpropsReleases. Called from
// swfGcMaybeCollect (every tick-boundary path already calls that) and once
// after each frame loop exits.
void swfDrainPendingDestroys(SWFAppContext* app_context);

// Loud abort on access to a quarantined (swept) object — a missed GC root.
void swfGcPoisonTrap(const void* p, const char* where);

// Root markers implemented by the owning translation units (called by the
// collector in object.c). Each marks its file-scope object references.
void actionGcMarkRoots(void);            // action.c: registries, singletons, MC dprops, stacks
int  actionGcVmQuiescent(SWFAppContext* app_context);  // action.c: eval/scope/this/super stacks empty
int  actionGcRootsEnumerable(void);      // action.c: 0 if child_mc_cache overflowed (uncacheable MCs exist)
void variablesGcMarkRoots(void);         // variables.c: var_map + var_array
void timerGcMarkRoots(void);             // timer.c: active TimerEntry func/object/extra_args
void registeredClassGcMarkRoots(void);   // registered_class.c: registered constructors
void mathGcMarkRoots(void);              // math.c: g_math_object singleton
void dateGcMarkRoots(void);              // date.c: g_date_prototype + constructor

// Scrub-on-free (collector on only): clear borrowed C stashes pointing at a
// just-freed object/array so the next mark phase cannot read freed memory.
void actionGcScrubStashes(const void* p);  // action.c: registers, watch, LC, NS, sounds, BMD
void timerGcScrubStashes(const void* p);   // timer.c: active timer func/object/extra_args
