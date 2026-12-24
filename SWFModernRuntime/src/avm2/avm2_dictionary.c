// flash.utils.Dictionary — port of Ruffle
// core/src/avm2/object/dictionary_object.rs + core/src/avm2/globals/flash/utils/Dictionary.as.
//
// Dictionary instances are plain dynamic ScriptObjects whose expando list
// additionally accepts OBJECT keys (identity semantics, no namespace —
// Avm2DynProp.key_obj). Primitive keys coerce to strings exactly like a
// plain Object. Object and string keys share one insertion-ordered list,
// so for-in interleaves them in insertion order. Stringified properties
// are always enumerable (setPropertyIsEnumerable is a no-op).
//
// `new Dictionary(true)` holds its object keys weakly: the collector drops an
// entry once nothing else reaches the key (avm2_gc.c weak_dict_sweep).

#include <string.h>

#include <avm2/avm2_class.h>
#include <avm2/avm2_gc.h>
#include <avm2/avm2_globals.h>
#include <avm2/avm2_main.h>
#include <avm2/avm2_object.h>
#include <avm2/avm2_ops.h>

int avm2_is_dictionary(Avm2Object* obj)
{
	Avm2Context* ctx = avm2_get_context();
	if (ctx->builtins.dictionary_class == NULL) return 0;
	for (Avm2Class* c = obj->cls; c != NULL; c = c->super_class)
	{
		if (c == ctx->builtins.dictionary_class) return 1;
	}
	return 0;
}

// Dictionary(weakKeys:Boolean = false)
static Avm2Value dictionary_init(Avm2Activation* act)
{
	if (act->argc > 0 && avm2_coerce_to_boolean(act->args[0])
	    && act->this_val.kind == AVM2_VALUE_OBJECT)
		avm2_gc_set_weak_keys(act->this_val.u.obj);
	return avm2_undefined();
}

static Avm2Value dictionary_proto_to_json(Avm2Activation* act)
{
	return avm2_string(avm2_string_from_literal(act->ctx, "Dictionary"));
}

void avm2_register_dictionary(Avm2Context* ctx)
{
	Avm2Builtins* b = &ctx->builtins;
	Avm2Class* cls = avm2_builtin_class(ctx, "flash.utils", "Dictionary",
	                                    b->object_class);
	b->dictionary_class = cls;
	cls->instance_init.fn = dictionary_init;
	cls->instance_init.debug_name = "Dictionary";
	avm2_proto_add_function(ctx, cls->prototype_obj, "toJSON",
	                        dictionary_proto_to_json);
}
