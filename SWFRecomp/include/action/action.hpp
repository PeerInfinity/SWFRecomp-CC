#pragma once

#include <fstream>
#include <sstream>
#include <map>
#include <utility>
#include <vector>

#include <common.h>
#include <stackvalue.hpp>

using std::string;
using std::ofstream;
using std::ostream;
using std::stringstream;

namespace SWFRecomp
{
	enum SWFActionType
	{
		SWF_ACTION_END_OF_ACTIONS = 0x00,
		SWF_ACTION_NEXT_FRAME = 0x04,
		SWF_ACTION_PREV_FRAME = 0x05,
		SWF_ACTION_PLAY = 0x06,
		SWF_ACTION_STOP = 0x07,
		SWF_ACTION_TOGGLE_QUALITY = 0x08,
		SWF_ACTION_STOP_SOUNDS = 0x09,
		SWF_ACTION_ADD = 0x0A,
		SWF_ACTION_SUBTRACT = 0x0B,
		SWF_ACTION_MULTIPLY = 0x0C,
		SWF_ACTION_DIVIDE = 0x0D,
		SWF_ACTION_EQUALS = 0x0E,
		SWF_ACTION_LESS = 0x0F,
		SWF_ACTION_AND = 0x10,
		SWF_ACTION_OR = 0x11,
		SWF_ACTION_NOT = 0x12,
		SWF_ACTION_STRING_EQUALS = 0x13,
		SWF_ACTION_STRING_LENGTH = 0x14,
		SWF_ACTION_STRING_EXTRACT = 0x15,
		SWF_ACTION_POP = 0x17,
		SWF_ACTION_TO_INTEGER = 0x18,
		SWF_ACTION_GET_VARIABLE = 0x1C,
		SWF_ACTION_SET_VARIABLE = 0x1D,
		SWF_ACTION_SET_TARGET2 = 0x20,
		SWF_ACTION_STRING_ADD = 0x21,
		SWF_ACTION_GET_PROPERTY = 0x22,
		SWF_ACTION_SET_PROPERTY = 0x23,
		SWF_ACTION_CLONE_SPRITE = 0x24,
		SWF_ACTION_REMOVE_SPRITE = 0x25,
		SWF_ACTION_TRACE = 0x26,
		SWF_ACTION_START_DRAG = 0x27,
		SWF_ACTION_END_DRAG = 0x28,
		SWF_ACTION_STRING_LESS = 0x29,
		SWF_ACTION_THROW = 0x2A,
		SWF_ACTION_CAST_OP = 0x2B,
		SWF_ACTION_IMPLEMENTS_OP = 0x2C,
		SWF_ACTION_RANDOM_NUMBER = 0x30,
		SWF_ACTION_MB_STRING_LENGTH = 0x31,
		SWF_ACTION_CHAR_TO_ASCII = 0x32,
		SWF_ACTION_ASCII_TO_CHAR = 0x33,
		SWF_ACTION_GET_TIME = 0x34,
		SWF_ACTION_MB_STRING_EXTRACT = 0x35,
		SWF_ACTION_MB_CHAR_TO_ASCII = 0x36,
		SWF_ACTION_MB_ASCII_TO_CHAR = 0x37,
		SWF_ACTION_DELETE = 0x3A,
		SWF_ACTION_DELETE2 = 0x3B,
		SWF_ACTION_DEFINE_LOCAL = 0x3C,
		SWF_ACTION_CALL_FUNCTION = 0x3D,
		SWF_ACTION_RETURN = 0x3E,
		SWF_ACTION_MODULO = 0x3F,
		SWF_ACTION_NEW_OBJECT = 0x40,
		SWF_ACTION_DECLARE_LOCAL = 0x41,
		SWF_ACTION_INIT_ARRAY = 0x42,
		SWF_ACTION_INIT_OBJECT = 0x43,
		SWF_ACTION_TYPEOF = 0x44,
		SWF_ACTION_TARGET_PATH = 0x45,
		SWF_ACTION_ENUMERATE = 0x46,
		SWF_ACTION_ADD2 = 0x47,
		SWF_ACTION_LESS2 = 0x48,
		SWF_ACTION_EQUALS2 = 0x49,
		SWF_ACTION_TO_NUMBER = 0x4A,
		SWF_ACTION_TO_STRING = 0x4B,
		SWF_ACTION_DUPLICATE = 0x4C,
		SWF_ACTION_STACK_SWAP = 0x4D,
		SWF_ACTION_GET_MEMBER = 0x4E,
		SWF_ACTION_SET_MEMBER = 0x4F,
		SWF_ACTION_INCREMENT = 0x50,
		SWF_ACTION_DECREMENT = 0x51,
		SWF_ACTION_NEW_METHOD = 0x53,
		SWF_ACTION_INSTANCEOF = 0x54,
		SWF_ACTION_ENUMERATE2 = 0x55,
		SWF_ACTION_BIT_AND = 0x60,
		SWF_ACTION_BIT_OR = 0x61,
		SWF_ACTION_BIT_XOR = 0x62,
		SWF_ACTION_BIT_LSHIFT = 0x63,
		SWF_ACTION_BIT_RSHIFT = 0x64,
		SWF_ACTION_BIT_URSHIFT = 0x65,
		SWF_ACTION_STRICT_EQUALS = 0x66,
		SWF_ACTION_GREATER = 0x67,
		SWF_ACTION_STRING_GREATER = 0x68,
		SWF_ACTION_EXTENDS = 0x69,
		SWF_ACTION_GOTO_FRAME = 0x81,
		SWF_ACTION_GET_URL = 0x83,
		SWF_ACTION_STORE_REGISTER = 0x87,
		SWF_ACTION_CONSTANT_POOL = 0x88,
		SWF_ACTION_WAIT_FOR_FRAME = 0x8A,
		SWF_ACTION_SET_TARGET = 0x8B,
		SWF_ACTION_GOTO_LABEL = 0x8C,
		SWF_ACTION_WAIT_FOR_FRAME2 = 0x8D,
		SWF_ACTION_DEFINE_FUNCTION2 = 0x8E,
		SWF_ACTION_TRY = 0x8F,
		SWF_ACTION_WITH = 0x94,
		SWF_ACTION_PUSH = 0x96,
		SWF_ACTION_JUMP = 0x99,
		SWF_ACTION_GET_URL2 = 0x9A,
		SWF_ACTION_DEFINE_FUNCTION = 0x9B,
		SWF_ACTION_IF = 0x9D,
		SWF_ACTION_CALL = 0x9E,
		SWF_ACTION_GOTO_FRAME2 = 0x9F,
		SWF_ACTION_CALL_METHOD = 0x52
	};
	
	class SWFAction
	{
	public:
		size_t next_str_i;
		size_t func_counter;
		size_t try_counter;  // Counter for jmp_buf variables in try-catch blocks
		bool needs_setjmp;  // Flag to track if script uses try-catch
		std::map<std::string, size_t> string_to_id;  // Track declared strings for deduplication
		std::vector<size_t> constant_pool;  // Maps constant pool index to string ID
		stringstream pending_string_defs;  // Buffer string definitions for file-scope emission
		int parse_depth;  // Track parseActions nesting depth
		size_t with_counter;  // Counter for unique WITH block label prefixes
		std::string label_prefix;  // Label prefix for current parseActions scope (e.g., "W3_")

		// --- try-helper emission mode (Context::try_helper) -----------------
		// A lifted try body becomes a file-scope `static int _swftryN(void*)`
		// that the runtime helper (avm1_try_run) calls with the setjmp in ITS
		// frame, so generated code never executes a setjmp of its own. The
		// definitions accumulate here and the caller that owns the output file
		// writes them at file scope, ahead of the function that uses them.
		std::string lifted_try_defs;
		size_t lift_counter = 0;
		// 0 = top-level script, 1 = DefineFunction, 2 = DefineFunction2. Says
		// which of regs/args/arg_count/this_obj exist in the enclosing frame
		// (only a DefineFunction2 has them), so the lifted body's env carries
		// exactly what the enclosing function can hand it.
		int lift_fn_kind = 0;
		// One entry per lifted try body currently being captured (nested trys
		// stack). Public because parseActions recurses through WITH blocks.
		struct LiftFrame
		{
			size_t id;
			char* buf_start;    // action_buffer_start of the scope that owns it
			char* body_start;
			char* body_end;
			// external jump targets, in order: (label name, target byte)
			std::vector<std::pair<std::string, char*>> exits;
		};
		std::vector<LiftFrame> lift_stack;

		// Drains lifted_try_defs (the caller writes it at file scope).
		std::string takeLiftedTryDefs()
		{
			std::string s;
			s.swap(lifted_try_defs);
			return s;
		}

		// Cross-DoAction jump support. When a JUMP/IF in DoAction k targets the
		// absolute SWF position of an earlier DoAction's body start (negative
		// target_offset), emit a call to that DoAction's script function instead
		// of `return;`. Mirrors Flash's reader.seek-into-prior-bytes semantics
		// for the jump_to_prev_block test (Gnash misc-swfmill suite).
		// Set by the DoAction case in swf.cpp before each parseActions call;
		// only consulted at parse_depth==1 (top-level body, not nested).
		char* abs_swf_buffer_start_ptr = nullptr;
		std::map<char*, std::string>* doaction_script_map_ptr = nullptr;

		// Jumps out of a DoAction body into any other bytes of the file (an
		// unknown tag, the header, the middle of another tag): Flash runs what
		// it finds there until an END byte. Each such target becomes a script
		// function of its own; swf.cpp emits the pending ones after the body
		// that asked for them (SWF::emitOutOfBodyJumps).
		struct OutOfBodyJump
		{
			char* target;                // absolute position in the SWF buffer
			std::string func;            // the function that runs from there
			std::vector<size_t> pool;    // constant pool at the jump
		};
		u32 abs_body_len = 0;            // bytes in the body being parsed
		char* abs_file_start = nullptr;  // the SWF buffer, header included
		char* abs_file_end = nullptr;
		size_t next_jump_func_i = 0;
		std::vector<OutOfBodyJump> pending_jumps;
		std::vector<size_t> constantPool() const { return constant_pool; }
		void setConstantPool(const std::vector<size_t>& p) { constant_pool = p; }

		// Does a jump to body offset `off` leave the body being parsed?
		bool jumpLeavesBody(s64 off);
		// The function that runs the bytes at body offset `off`, or "" when
		// `off` is inside the body or outside the file.
		std::string outOfBodyJumpFunc(s64 off);

		SWFAction();

		void parseActions(Context& context, char*& action_buffer, ostream& out_script);
		void declareVariable(Context& context, char* var_name);
		void declareString(Context& context, char* str);
		void declareEmptyString(Context& context, size_t size);
		size_t getStringId(const char* str);  // Get ID for a previously declared string
		char actionCodeLookAhead(char* action_buffer, int lookAhead);
		size_t actionCodeLookAheadIndex(char* action_buffer, int lookAhead);
	};
};