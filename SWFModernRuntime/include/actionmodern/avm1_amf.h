#pragma once

// avm1_amf.h — AVM1 AMF0 serialization, SharedObject, and the
// NetConnection.call remoting wire.
//
// Three subsystems that all sit on one AMF0 codec, carved out of action.c the
// same way math.c / date.c / registered_class.c were:
//
//   * writer/reader — ActionVar <-> AMF0, one codec for LocalConnection,
//     NetConnection and SharedObject. The channels differ in how arrays are
//     shaped and in how the reference table is scoped (see avm1_amf.c).
//   * SharedObject — a same-run getLocal cache, plus .sol files read and written
//     through the test harness's store when there is one (amf_lso.h).
//   * NetConnection.call/addHeader — a per-connection message queue drained
//     once per tick into a single AMF0 packet (amf_packet.h does the framing),
//     reported through the Ruffle test-navigator fetch log; scripted response
//     packets come back from bundled data files.
//
// Byte-level behaviour is pinned by the AVM1 amf_* / netconnection_* /
// localconnection_top_level tests, whose expectations were recorded from Flash
// Player itself. Where Flash and Ruffle disagree (nested ECMAArray-vs-Flash's
// uniform array rule, nested typed objects, the reference-table counter) these
// follow Flash — those tests are `known_failure` upstream precisely because
// Ruffle does not match them.

#include <actionmodern/action_internal.h>

// ------------------------------------------------------------------
// Writer / reader
// ------------------------------------------------------------------

// The first exception an XML attribute conversion raised while a value was
// being written. The value is completed and queued regardless; the caller then
// raises the error with avm1Rethrow.
typedef struct
{
	int set;
	ActionVar value;
} Avm1AmfError;

// Script-defined Dates a read produced, waiting for their constructor.
typedef struct
{
	ASFunction* ctor;
	ASObject* obj;
} Avm1AmfDate;

typedef struct
{
	Avm1AmfDate* items;
	int count, cap;
} Avm1AmfDates;

// Serialize the `data` bag of a SharedObject as an LSO body: for each property
// a u16-prefixed name, the value and a zero byte. Malloc'd. The first form
// raises an XML attribute error itself; the second leaves it in *err so the
// caller can store the body first, as flush() does.
unsigned char* avm1AmfWriteLsoBody(SWFAppContext* app_context, ASObject* data,
                                   size_t* out_len);
unsigned char* avm1AmfWriteLsoBodyDeferred(SWFAppContext* app_context, ASObject* data,
                                           size_t* out_len, Avm1AmfError* err);

// Read such a body (the bytes after the .sol header) into a new `data` object.
typedef enum
{
	AVM1_AMF_LSO_OK,
	AVM1_AMF_LSO_MALFORMED,  // treat as if nothing was saved
	AVM1_AMF_LSO_DECLINED,   // holds a Date while `Date` is a script function:
	                         // getLocal returns undefined and caches nothing
} Avm1AmfLsoResult;
Avm1AmfLsoResult avm1AmfReadLsoBody(SWFAppContext* app_context, const unsigned char* p,
                                    size_t n, ASObject** out_data);

// ------------------------------------------------------------------
// SharedObject
// ------------------------------------------------------------------

// Install SharedObject.getLocal + the prototype methods that need real
// behaviour (flush / getSize / clear) onto an already-built prototype.
// `ctor` is action.c's SharedObject stub constructor.
void avm1AmfInitSharedObject(SWFAppContext* app_context, ASFunction* ctor);

// ------------------------------------------------------------------
// NetConnection.call / addHeader
// ------------------------------------------------------------------

// Install the real call/addHeader onto NetConnection.prototype.
void avm1AmfInitNetConnection(SWFAppContext* app_context, ASObject* proto);

// Forget the queue + response index for a connection that just (re)connected or
// closed. Called from builtin_nc_connect / builtin_nc_close.
void avm1AmfNetConnectionReset(ASObject* nc);

// Per-tick drain: build one packet per connection with queued messages, report
// it through the fetch log, then dispatch whatever the scripted response says.
// Called from the frame loops right before LocalConnection delivery.
void avm1AmfFlushNetConnections(SWFAppContext* app_context);

// 1 while any connection still has queued messages (keeps the exit gate open).
int avm1AmfNetConnectionsPending(void);

// ------------------------------------------------------------------
// LocalConnection argument marshalling (used by builtin_lc_send)
// ------------------------------------------------------------------

// LocalConnection is a wire channel: arguments are serialized at send() time
// and deserialized at delivery, so the receiver gets a deep copy with Flash's
// own type translations (display objects become undefined, functions become
// plain objects, and so on). Arguments are processed last to first and share
// one reference table; `shared_refs = 0` gives each its own, which is how the
// AVM2 half of the registry encodes and decodes them.
void avm1AmfSerializeArgs(SWFAppContext* app_context, ActionVar* args, int count,
                          int shared_refs, unsigned char** out, size_t* out_len,
                          Avm1AmfError* err);
void avm1AmfDeserializeArgs(SWFAppContext* app_context, unsigned char* const* data,
                            const size_t* len, int count, int shared_refs,
                            ActionVar* out, Avm1AmfDates* dates);

// Run the constructors a read deferred, newest first (`run` = 0 only frees
// them, for when the receiving callback threw).
void avm1AmfFinishDates(SWFAppContext* app_context, Avm1AmfDates* dates, int run);

// ------------------------------------------------------------------
// Runtime hooks the codec calls (action.c)
// ------------------------------------------------------------------

typedef void (*Avm1ProtectedFn)(SWFAppContext* app_context, void* env);
int avm1ProtectedCall(SWFAppContext* app_context, Avm1ProtectedFn fn, void* env, ActionVar* exc);
void avm1Rethrow(SWFAppContext* app_context, Avm1AmfError* err);
void avm1ReportUncaught(SWFAppContext* app_context, ActionVar* exc);
char* avm1AmfXmlMarkup(SWFAppContext* app_context, ASObject* doc, Avm1AmfError* err, u32* out_len);
int avm1AmfDateBinding(SWFAppContext* app_context, int ignore_hidden, ActionVar* out, ActionVar* exc);
int avm1AmfIsNativeFunction(const ASFunction* fn);
ActionVar avm1AmfConstructNative(SWFAppContext* app_context, ASFunction* ctor);
int avm1AmfRunDeferredDate(SWFAppContext* app_context, ASFunction* ctor, ASObject* obj);
