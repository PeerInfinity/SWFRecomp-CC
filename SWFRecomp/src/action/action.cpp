#include <cstring>
#include <string>
#include <sstream>
#include <iomanip>
#include <vector>
#include <set>

#include <action.hpp>

#define VAL(type, x) *((type*) x)

using std::stringstream;
using std::to_string;
using std::endl;

namespace SWFRecomp
{
	// Constant-pool slot marker: an entry declared past the ConstantPool
	// action's end reads as the number 0 (Flash Player 9/10).
	static const size_t CONSTANT_POOL_ZERO = (size_t) -1;
	// Struct for tracking try/catch/finally block boundaries during inline parsing
	struct TryBlockBoundary {
		char* catch_start;      // Start of catch body (nullptr if no catch)
		char* finally_start;    // Start of finally body (nullptr if no finally)
		char* after_end;        // First byte after the entire try-catch-finally construct
		bool has_catch;
		bool has_finally;
		bool catch_in_register;
		std::string catch_name;
		u8 catch_register;
		// State: 0=in try, 1=in catch, 2=in finally, 3=done
		int state;
		// Try-helper mode: this try's body is being captured into a lifted
		// function (see SWFAction::lift_stack). Zero/false when the mode is
		// off or the body could not be lifted safely.
		bool lift = false;
		size_t lift_id = 0;
		ostream* lift_prev_out = nullptr;
		std::ostringstream* lift_buf = nullptr;
	};

	// Escape a raw string for use inside C string literals
	// For SWF < 6 (Latin-1/Win-1252 encoding), convert bytes 0x80-0xFF to UTF-8
	static std::string escape_c_string(const char* str, int swf_version = 6)
	{
		std::string result;
		// C's \xNN hex escape greedily consumes all trailing hex digits,
		// so "\x1eA" is parsed as a single 28-bit escape and rejected.
		// After any \x..., emit "" to break the sequence iff the next
		// source character is itself a hex digit (0-9, a-f, A-F).
		auto needs_break = [](unsigned char next) {
			return (next >= '0' && next <= '9') ||
			       (next >= 'a' && next <= 'f') ||
			       (next >= 'A' && next <= 'F');
		};
		for (const char* p = str; *p; ++p)
		{
			unsigned char c = (unsigned char)*p;
			switch (c)
			{
				case '"':  result += "\\\""; break;
				case '\\': result += "\\\\"; break;
				case '\n': result += "\\n"; break;
				case '\r': result += "\\r"; break;
				case '\t': result += "\\t"; break;
				case '\0':
					result += "\\0";
					// \0 has the same greedy-digit problem ("\012" = octal 012)
					if (p[1] >= '0' && p[1] <= '9') result += "\"\"";
					break;
				default:
					if (c < 0x20 || c == 0x7f)
					{
						char buf[5];
						snprintf(buf, sizeof(buf), "\\x%02x", c);
						result += buf;
						if (needs_break((unsigned char)p[1])) result += "\"\"";
					}
					else if (c >= 0x80 && swf_version < 6)
					{
						// Latin-1/Win-1252 byte → UTF-8
						// For 0x80-0x9F (Win-1252 specific), use the standard mapping
						// For 0xA0-0xFF (shared Latin-1), direct conversion
						static const unsigned short win1252_map[32] = {
							0x20AC, 0x0081, 0x201A, 0x0192, 0x201E, 0x2026, 0x2020, 0x2021,
							0x02C6, 0x2030, 0x0160, 0x2039, 0x0152, 0x008D, 0x017D, 0x008F,
							0x0090, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022, 0x2013, 0x2014,
							0x02DC, 0x2122, 0x0161, 0x203A, 0x0153, 0x009D, 0x017E, 0x0178
						};
						unsigned int codepoint;
						if (c >= 0x80 && c <= 0x9F)
							codepoint = win1252_map[c - 0x80];
						else
							codepoint = c; // Latin-1: codepoint == byte value

						char buf[13];
						if (codepoint < 0x80) {
							snprintf(buf, sizeof(buf), "%c", (char)codepoint);
						} else if (codepoint < 0x800) {
							snprintf(buf, sizeof(buf), "\\x%02x\\x%02x",
								0xC0 | (codepoint >> 6),
								0x80 | (codepoint & 0x3F));
						} else {
							snprintf(buf, sizeof(buf), "\\x%02x\\x%02x\\x%02x",
								0xE0 | (codepoint >> 12),
								0x80 | ((codepoint >> 6) & 0x3F),
								0x80 | (codepoint & 0x3F));
						}
						result += buf;
					}
					else
					{
						result += (char)c;
					}
					break;
			}
		}
		return result;
	}

	// Sanitize a string to be a valid C identifier (replace non-alnum with '_')
	static std::string sanitize_identifier(const std::string& name)
	{
		std::string result;
		result.reserve(name.size());
		for (char c : name)
		{
			result += (isalnum(c) || c == '_') ? c : '_';
		}
		return result;
	}

	SWFAction::SWFAction() : next_str_i(0), parse_depth(0), with_counter(0)
	{

	}
	
	// Redirectable emission target. In try-helper mode the try body is
	// captured into a side buffer (it becomes a lifted function), so every
	// `out_script << ...` in this function has to be able to change stream
	// mid-parse; a reference cannot be rebound, so this thin proxy stands in
	// for one. It converts to ostream& so the recursive parseActions calls
	// (WITH blocks) keep writing wherever emission currently points.
	struct OutProxy
	{
		ostream* p;
		template <typename T> OutProxy& operator<<(const T& v) { (*p) << v; return *this; }
		OutProxy& operator<<(ostream& (*f)(ostream&)) { (*p) << f; return *this; }
		operator ostream&() { return *p; }
	};

	void SWFAction::parseActions(Context& context, char*& action_buffer, ostream& out_script_dest)
	{
		OutProxy out_script{ &out_script_dest };
		parse_depth++;

		// Save and clear constant pool at script boundary.
		// Nested parseActions calls (DefineFunction2, Try, With) will inherit the
		// parent's pool since we save it here and restore it after the call returns.
		std::vector<size_t> saved_pool = constant_pool;

		SWFActionType code = SWF_ACTION_CONSTANT_POOL;
		u16 length;

		char* action_buffer_start = action_buffer;

		std::set<char*> labels;
		// (source action, target) for every jump the second pass will emit.
		// Try-helper mode needs them to prove no jump from OUTSIDE a try body
		// lands INSIDE it before lifting that body into its own function.
		std::vector<std::pair<char*, char*>> jump_edges;

		// Parse action bytes once to mark labels
		while (true)
		{
			code = (SWFActionType) (u8) action_buffer[0];
			action_buffer += 1;
			length = 0;

			if (code == SWF_ACTION_END_OF_ACTIONS)
			{
				// Check if any collected label points beyond current position.
				// If so, continue parsing past END (Flash allows jumps past END).
				bool has_beyond = false;
				for (const char* ptr : labels) {
					if (ptr >= action_buffer) { has_beyond = true; break; }
				}
				if (!has_beyond) break;
				continue; // treat END as no-op, keep parsing
			}

			if ((code & 0b10000000) != 0)
			{
				length = VAL(u16, action_buffer);
				action_buffer += 2;
			}

			switch (code)
			{
				case SWF_ACTION_JUMP:
				case SWF_ACTION_IF:
				{
					s16 offset = VAL(s16, action_buffer);
					char* target = action_buffer + length + ((s64) offset);
					if (target >= action_buffer_start)
					{
						labels.insert(target);
						jump_edges.push_back(std::make_pair(action_buffer, target));
					}
					break;
				}

				case SWF_ACTION_WAIT_FOR_FRAME:
				{
					// Skip past frame (u16) and skip_count (u8)
					u16 frame = VAL(u16, action_buffer);
					u8 skip_count = VAL(u8, action_buffer + 2);

					// Calculate skip target by parsing ahead through skip_count actions
					char* skip_ptr = action_buffer + length;
					for (u8 i = 0; i < skip_count && *skip_ptr != SWF_ACTION_END_OF_ACTIONS; i++)
					{
						u8 next_code = *skip_ptr;
						skip_ptr += 1;

						if ((next_code & 0b10000000) != 0)
						{
							u16 next_length = VAL(u16, skip_ptr);
							skip_ptr += 2;
							skip_ptr += next_length;
						}
					}

					// Add skip target as a label
					labels.insert(skip_ptr);
					jump_edges.push_back(std::make_pair(action_buffer, skip_ptr));
					break;
				}

			case SWF_ACTION_TRY:
			{
				// Register finally_start and after_end as labels for goto targets
				// NOTE: Must use byte-by-byte reads here because action_buffer+1 etc.
				// are NOT aligned for u16 reads, and VAL macro's pointer cast causes
				// incorrect values due to strict aliasing / alignment UB.
				u8 try_flags = (u8)action_buffer[0];
				bool try_has_finally = (try_flags & 0x02) != 0;
				u16 p1_try_size = (u8)action_buffer[1] | ((u8)action_buffer[2] << 8);
				u16 p1_catch_size = (u8)action_buffer[3] | ((u8)action_buffer[4] << 8);
				u16 p1_finally_size = (u8)action_buffer[5] | ((u8)action_buffer[6] << 8);
				char* body_start = action_buffer + length;
				char* p1_finally_start = body_start + p1_try_size + p1_catch_size;
				char* p1_after_end = p1_finally_start + p1_finally_size;
				if (try_has_finally) {
					labels.insert(p1_finally_start);
				}
				labels.insert(p1_after_end);
				break;
			}

			case SWF_ACTION_DEFINE_FUNCTION:   // 0x9B
			case SWF_ACTION_DEFINE_FUNCTION2:  // 0x8E
			{
				// The 'length' field covers the function header (name, params, code_size).
				// code_size is always the last 2 bytes of the header.
				// The function BODY is code_size additional bytes AFTER the header
				// that we must skip so Phase 1 doesn't try to scan them as top-level actions.
				u16 code_size = (u8)action_buffer[length - 2] | ((u8)action_buffer[length - 1] << 8);
				action_buffer += code_size;  // skip body; generic += length below skips header
				break;
			}

			case SWF_ACTION_WAIT_FOR_FRAME2:
			{
				// Calculate skip target by parsing ahead skip_count actions
				u8 skip_count = (u8) action_buffer[0];

				// Parse ahead to find where we'd land after skipping
				char* skip_ptr = action_buffer + length;
				for (u8 i = 0; i < skip_count && skip_ptr < action_buffer_start + 65536; i++)
				{
					SWFActionType skip_code = (SWFActionType) (u8) skip_ptr[0];
					skip_ptr += 1;

					u16 skip_length = 0;
					if ((skip_code & 0b10000000) != 0)
					{
						skip_length = VAL(u16, skip_ptr);
						skip_ptr += 2;
					}

					skip_ptr += skip_length;
				}

				// Mark the skip target as a label
				labels.insert(skip_ptr);
				jump_edges.push_back(std::make_pair(action_buffer, skip_ptr));
				break;
			}
			}
			
			action_buffer += length;
		}
		
		action_buffer = action_buffer_start;
		code = SWF_ACTION_CONSTANT_POOL;

		// Stack of active try/catch/finally block boundaries for inline parsing
		std::vector<TryBlockBoundary> try_boundaries;

		// Labels pre-emitted by boundary handler (skip in generic label code)
		std::set<char*> emitted_labels;

		// --- try-helper emission mode --------------------------------------
		// Mirrors AVM1_TRY_EXIT_GOTO_BASE in actionmodern/action.h.
		const int kTryExitGotoBase = 100;

		// A `return` out of the enclosing generated function. Inside a lifted
		// try body it becomes an exit code the enclosing frame's dispatch
		// replays (the lifted body is a different C function).
		auto retStmt = [&](const std::string& expr) -> std::string
		{
			if (lift_stack.empty())
			{
				return expr.empty() ? std::string("return;")
				                    : ("return " + expr + ";");
			}
			if (expr.empty()) return std::string("return AVM1_TRY_EXIT_RETURN;");
			return "_env->ret = " + expr + "; return AVM1_TRY_EXIT_RETURN_VALUE;";
		};
		// A jump. Targets inside the lifted body stay plain gotos; a target
		// outside it becomes an exit, because the label only exists in the
		// enclosing function. A jump emitted while parsing a NESTED buffer
		// (a WITH body) is always internal to that buffer.
		auto gotoStmt = [&](char* target, const std::string& label) -> std::string
		{
			if (!lift_stack.empty())
			{
				SWFAction::LiftFrame& lf = lift_stack.back();
				bool internal = lf.buf_start != action_buffer_start
					|| (target >= lf.body_start && target < lf.body_end);
				if (!internal)
				{
					size_t k = lf.exits.size();
					for (size_t j = 0; j < lf.exits.size(); j++)
					{
						if (lf.exits[j].first == label) { k = j; break; }
					}
					if (k == lf.exits.size())
						lf.exits.push_back(std::make_pair(label, target));
					return "return " + to_string(kTryExitGotoBase + (int) k) + ";";
				}
			}
			return "goto " + label + ";";
		};
		// Closes a lifted try body: writes the lifted function out at file
		// scope and emits, in its place, the runtime-helper call plus the
		// dispatch that replays whatever control flow left the body. Runs
		// with the lift frame already popped, so a nested lift sees its own
		// enclosing frame when it emits returns/gotos here.
		auto finishLift = [&](TryBlockBoundary& tb)
		{
			if (!tb.lift) return;
			tb.lift = false;
			// A label inside the body that the walk never reached (dead code)
			// would otherwise be emitted at the END of the enclosing function
			// by the leftover-label pass, out of reach of any goto that stayed
			// in the lifted body. Emit those here instead.
			for (char* ptr : labels)
			{
				if (ptr < lift_stack.back().body_start) continue;
				if (ptr >= lift_stack.back().body_end) continue;
				if (emitted_labels.count(ptr)) continue;
				out_script << "label_" << label_prefix
				           << to_string((s32) (ptr - action_buffer_start)) << ":;" << endl;
				emitted_labels.insert(ptr);
			}
			std::string body = tb.lift_buf->str();
			std::vector<std::pair<std::string, char*>> exits = lift_stack.back().exits;
			lift_stack.pop_back();
			out_script.p = tb.lift_prev_out;
			delete tb.lift_buf;
			tb.lift_buf = nullptr;

			const string id = to_string(tb.lift_id);
			const string fn = "_swftry_" + id;
			const string te = "_te" + id;
			const string rc = "_trc" + id;
			bool has_regs = (lift_fn_kind == 2);

			std::ostringstream d;
			d << endl
			  << "// Lifted try body #" << id << " (try-helper mode: the setjmp"
			  << " runs in avm1_try_run, not here)" << endl
			  << "static int " << fn << "(void* _p)" << endl
			  << "{" << endl
			  << "\tAvm1TryEnv* _env = (Avm1TryEnv*) _p;" << endl
			  << "\tSWFAppContext* app_context = _env->app_context;" << endl
			  << "\tchar* str_buffer = _env->str_buffer;" << endl
			  << "\t(void) app_context; (void) str_buffer;" << endl;
			if (has_regs)
			{
				d << "\tActionVar* args = _env->args;" << endl
				  << "\tu32 arg_count = _env->arg_count;" << endl
				  << "\tActionVar* regs = _env->regs;" << endl
				  << "\tvoid* this_obj = _env->this_obj;" << endl
				  << "\t(void) args; (void) arg_count; (void) regs; (void) this_obj;"
				  << endl;
			}
			d << body
			  << "\treturn AVM1_TRY_EXIT_FALLTHROUGH;" << endl
			  << "}" << endl;
			lifted_try_defs += d.str();

			out_script << "\t" << "// Try-Catch-Finally (lifted body " << fn << ")" << endl
			           << "\t" << "actionTryBegin(app_context);" << endl
			           << "\t" << "Avm1TryEnv " << te << " = {0};" << endl
			           << "\t" << te << ".app_context = app_context; "
			           << te << ".str_buffer = str_buffer;" << endl;
			if (has_regs)
			{
				out_script << "\t" << te << ".args = args; " << te
				           << ".arg_count = arg_count; " << te << ".regs = regs; "
				           << te << ".this_obj = this_obj;" << endl;
			}
			out_script << "\t" << "int " << rc << " = avm1_try_run(app_context, "
			           << fn << ", &" << te << ");" << endl
			           << "\t" << "if (" << rc << " != AVM1_TRY_THROWN) {" << endl
			           << "\t\t" << "switch (" << rc << ") {" << endl;
			// Both return exits are dispatched in both contexts: a void
			// `return;` inside a function body returns undefined, and a
			// valued return inside a void script drops the value — exactly
			// what the emitter does for those shapes outside a try.
			if (context.in_function_body)
			{
				out_script << "\t\t" << "case AVM1_TRY_EXIT_RETURN_VALUE: "
				           << retStmt(te + ".ret") << endl
				           << "\t\t" << "case AVM1_TRY_EXIT_RETURN: { ActionVar _tr"
				           << id << " = {0}; _tr" << id
				           << ".type = ACTION_STACK_VALUE_UNDEFINED; "
				           << retStmt("_tr" + id) << " }" << endl;
			}
			else
			{
				out_script << "\t\t" << "case AVM1_TRY_EXIT_RETURN: "
				           << retStmt("") << endl
				           << "\t\t" << "case AVM1_TRY_EXIT_RETURN_VALUE: "
				           << retStmt("") << endl;
			}
			for (size_t k = 0; k < exits.size(); k++)
			{
				out_script << "\t\t" << "case " << (kTryExitGotoBase + (int) k)
				           << ": " << gotoStmt(exits[k].second, exits[k].first) << endl;
			}
			out_script << "\t\t" << "default: break;" << endl
			           << "\t\t" << "}" << endl;
		};
		// Track dead code after unconditional jumps (for ConstantPool skip)
		bool in_dead_code = false;
		// Ming CloneSprite SWF-bias strip: when a `Push(int 16384) Add{,2} CloneSprite`
		// triplet is detected, skip emitting the bias Push and the subsequent Add,
		// so the runtime sees raw AS depth uniformly.
		bool skip_next_add_for_clone_bias = false;
		// Phase 2c: when the strip fires, the next CloneSprite must emit a
		// `actionMarkCloneStripped()` call first so the runtime knows the popped
		// depth is raw AS depth (skipping the legacy `>= 16384` heuristic).
		bool emit_clone_stripped_marker = false;
		
		// Lambda to check if any label beyond current position hasn't been emitted yet
		auto hasUnvisitedLabelsAhead = [&]() -> bool {
			for (const char* ptr : labels) {
				if (ptr >= action_buffer && emitted_labels.count(const_cast<char*>(ptr)) == 0)
					return true;
			}
			return false;
		};

		while (code != SWF_ACTION_END_OF_ACTIONS || hasUnvisitedLabelsAhead())
		{
			// Check try/catch/finally block boundaries before processing next action
			while (!try_boundaries.empty())
			{
				TryBlockBoundary& tb = try_boundaries.back();
				if (tb.state == 0 && tb.has_catch && action_buffer >= tb.catch_start)
				{
					// Transition from try body to catch body
					finishLift(tb);
					out_script << "\t" << "} else {" << endl;
					out_script << "\t\t" << "// Catch block" << endl;
					out_script << "\t\t" << "actionCatchEnter(app_context);" << endl;
					if (tb.catch_in_register)
					{
						if (context.inside_function2 && (int)tb.catch_register < context.function2_register_count)
						{
							// DefineFunction2, local register — get exception value directly
							out_script << "\t\t" << "actionCatchGetException(app_context, &regs[" << (int)tb.catch_register << "]);" << endl;
						}
						else
						{
							out_script << "\t\t" << "actionCatchToRegister(app_context, " << (int)tb.catch_register << ");" << endl;
						}
					}
					else
					{
						out_script << "\t\t" << "actionCatchToVariable(app_context, \"" << tb.catch_name << "\");" << endl;
					}
					tb.state = 1;
				}
				else if ((tb.state == 0 || tb.state == 1) && tb.has_finally && action_buffer >= tb.finally_start)
				{
					// Transition to finally body
					if (tb.state == 0)
					{
						// try-only -> finally (no catch block)
						finishLift(tb);
						out_script << "\t" << "}" << endl;
					}
					else
					{
						// catch -> finally
						out_script << "\t" << "}" << endl;
					}
					out_script << "\t" << "// Finally block" << endl;
					tb.state = 2;
				}
				else if (tb.state <= 2 && action_buffer >= tb.after_end)
				{
					// End of entire try-catch-finally construct
					if (tb.state == 0 || tb.state == 1)
					{
						// Close the if or else block
						if (tb.state == 0) finishLift(tb);
						out_script << "\t" << "}" << endl;
					}
					// For try-catch without finally: emit the after_end label BEFORE
					// actionTryEnd so goto from try body doesn't skip cleanup
					if (!tb.has_finally && labels.count(tb.after_end))
					{
						out_script << "label_" << label_prefix << to_string((s32)(tb.after_end - action_buffer_start)) << ":" << endl;
						emitted_labels.insert(tb.after_end);
					}
					out_script << "\t" << "actionTryEnd(app_context);" << endl;
					if (tb.has_finally)
					{
						out_script << "\t" << "if (actionReturnPending(app_context)) {" << endl;
						// A top-level script is void: a RETURN deferred to
						// finally has no return target, so the pending value is
						// dropped (same rule SWF_ACTION_RETURN applies at top
						// level). Emitting `return <value>;` there is a
						// constraint violation gcc only warns about under -w,
						// but the in-browser clang rejects outright.
						if (context.in_function_body)
						{
							out_script << "\t\t"
							           << retStmt("actionGetPendingReturn(app_context)")
							           << endl;
						}
						else
						{
							out_script << "\t\t"
							           << "(void) actionGetPendingReturn(app_context); "
							           << retStmt("") << endl;
						}
						out_script << "\t" << "}" << endl;
					}
					tb.state = 3;
					try_boundaries.pop_back();
					continue; // Check next boundary in stack
				}
				else
				{
					break; // No boundary reached
				}
			}

			for (const char* ptr : labels)
			{
				if (action_buffer == ptr && emitted_labels.count(const_cast<char*>(ptr)) == 0)
				{
					out_script << "label_" << label_prefix << to_string((s32) (ptr - action_buffer_start)) << ":" << endl;
					emitted_labels.insert(const_cast<char*>(ptr));
					in_dead_code = false;  // Label reached: code is reachable again
				}
			}
			
			code = (SWFActionType) (u8) action_buffer[0];
			action_buffer += 1;
			length = 0;
			
			if ((code & 0b10000000) != 0)
			{
				length = VAL(u16, action_buffer);
				action_buffer += 2;
			}
			
			switch (code)
			{
				case SWF_ACTION_END_OF_ACTIONS:
				{
					// If continuing past END (labels beyond), emit return to stop fall-through
					if (hasUnvisitedLabelsAhead())
					{
						if (context.in_function_body)
							out_script << "\t" << "{ ActionVar _hr = {0}; _hr.type = ACTION_STACK_VALUE_UNDEFINED; "
							           << retStmt("_hr") << " }" << endl;
						else
							out_script << "\t" << retStmt("") << endl;
					}
					break;
				}

				case SWF_ACTION_NEXT_FRAME:
				{
					out_script << "\t" << "// NextFrame" << endl
							   << "\t" << "actionNextFrame(app_context);" << endl;

					break;
				}

				case SWF_ACTION_PREV_FRAME:
				{
					out_script << "\t" << "// Prev Frame" << endl
							   << "\t" << "actionPrevFrame(app_context);" << endl;

					break;
				}

				case SWF_ACTION_PLAY:
				{
					out_script << "\t" << "// Play" << endl
							   << "\t" << "actionPlay(app_context);" << endl;

					break;
				}

				case SWF_ACTION_STOP:
				{
					out_script << "\t" << "// Stop" << endl
							   << "\t" << "actionStop(app_context);" << endl;

					break;
				}

				case SWF_ACTION_TOGGLE_QUALITY:
				{
					out_script << "\t" << "// Toggle Quality" << endl
							   << "\t" << "actionToggleQuality(app_context);" << endl;

					break;
				}

				case SWF_ACTION_STOP_SOUNDS:
				{
					out_script << "\t" << "// Stop Sounds" << endl
							   << "\t" << "actionStopSounds(app_context);" << endl;

					break;
				}

				case SWF_ACTION_ADD:
				{
					if (skip_next_add_for_clone_bias)
					{
						out_script << "\t" << "// Add  [Ming CloneSprite bias — stripped]" << endl;
						skip_next_add_for_clone_bias = false;
						emit_clone_stripped_marker = true;
						break;
					}
					out_script << "\t" << "// Add" << endl
							   << "\t" << "actionAdd(app_context);" << endl;

					break;
				}
				
				case SWF_ACTION_SUBTRACT:
				{
					out_script << "\t" << "// Subtract" << endl
							   << "\t" << "actionSubtract(app_context);" << endl;
					
					break;
				}
				
				case SWF_ACTION_MULTIPLY:
				{
					out_script << "\t" << "// Multiply" << endl
							   << "\t" << "actionMultiply(app_context);" << endl;
					
					break;
				}
				
				case SWF_ACTION_DIVIDE:
				{
					out_script << "\t" << "// Divide" << endl
							   << "\t" << "actionDivide(app_context);" << endl;
					
					break;
				}
				
				case SWF_ACTION_EQUALS:
				{
					out_script << "\t" << "// Equals" << endl
							   << "\t" << "actionEquals(app_context);" << endl;
					
					break;
				}
				
				case SWF_ACTION_LESS:
				{
					out_script << "\t" << "// Less" << endl
							   << "\t" << "actionLess(app_context);" << endl;
					
					break;
				}
				
				case SWF_ACTION_AND:
				{
					out_script << "\t" << "// And" << endl
							   << "\t" << "actionAnd(app_context);" << endl;
					
					break;
				}
				
				case SWF_ACTION_OR:
				{
					out_script << "\t" << "// Or" << endl
							   << "\t" << "actionOr(app_context);" << endl;
					
					break;
				}
				
				case SWF_ACTION_NOT:
				{
					out_script << "\t" << "// Not" << endl
							   << "\t" << "actionNot(app_context);" << endl;
					
					break;
				}
				
				case SWF_ACTION_STRING_EQUALS:
				{
					declareEmptyString(context, 17);
					declareEmptyString(context, 17);
					
					out_script << "\t" << "// StringEquals" << endl
							   << "\t" << "actionStringEquals(app_context, "
							   << "str_" << to_string(next_str_i - 2) << ", "
							   << "str_" << to_string(next_str_i - 1) << ");" << endl;
					
					break;
				}
				
				case SWF_ACTION_STRING_LENGTH:
				{
					declareEmptyString(context, 17);
					
					out_script << "\t" << "// StringLength" << endl
							   << "\t" << "actionStringLength(app_context, str_"
							   << to_string(next_str_i - 1) << ");" << endl;
					
					break;
				}
				

			case SWF_ACTION_STRING_EXTRACT:
			{
				declareEmptyString(context, 17);

				out_script << "\t" << "// StringExtract" << endl
						   << "\t" << "actionStringExtract(app_context, str_"
						   << to_string(next_str_i - 1) << ");" << endl;

				break;
			}
				case SWF_ACTION_STRING_ADD:
				{
					declareEmptyString(context, 17);
					declareEmptyString(context, 17);

					out_script << "\t" << "// StringAdd" << endl
							   << "\t" << "actionStringAdd(app_context, "
							   << "str_" << to_string(next_str_i - 2) << ", "
							   << "str_" << to_string(next_str_i - 1) << ");" << endl;

					break;
				}

				case SWF_ACTION_GET_PROPERTY:
				{
					out_script << "\t" << "// GetProperty" << endl
							   << "\t" << "actionGetProperty(app_context);" << endl;

					break;
				}

				case SWF_ACTION_POP:
				{
					out_script << "\t" << "// Pop" << endl
							   << "\t" << "POP();" << endl;

					break;
				}

				case SWF_ACTION_TO_INTEGER:
				{
					out_script << "\t" << "// ToInteger" << endl
							   << "\t" << "actionToInteger(app_context);" << endl;

					break;
				}

				case SWF_ACTION_GET_VARIABLE:
				{
					out_script << "\t" << "// GetVariable" << endl
							   << "\t" << "actionGetVariable(app_context);" << endl;

					break;
				}

				case SWF_ACTION_SET_VARIABLE:
				{
					out_script << "\t" << "// SetVariable" << endl
							   << "\t" << "actionSetVariable(app_context);" << endl;

					break;
				}

				case SWF_ACTION_SET_TARGET2:
				{
					out_script << "\t" << "// SetTarget2" << endl
							   << "\t" << "actionSetTarget2(app_context);" << endl;

					break;
				}

				case SWF_ACTION_SET_PROPERTY:
				{
					out_script << "\t" << "// SetProperty" << endl
							   << "\t" << "actionSetProperty(app_context);" << endl;

					break;
				}

				case SWF_ACTION_CLONE_SPRITE:
				{
					if (emit_clone_stripped_marker)
					{
						out_script << "\t" << "// [Phase 2c marker: depth is raw AS depth]" << endl
								   << "\t" << "actionMarkCloneStripped(app_context);" << endl;
						emit_clone_stripped_marker = false;
					}
					out_script << "\t" << "// CloneSprite" << endl
							   << "\t" << "actionCloneSprite(app_context);" << endl;

					break;
				}

				case SWF_ACTION_REMOVE_SPRITE:
				{
					out_script << "\t" << "// RemoveSprite" << endl
						   << "\t" << "actionRemoveSprite(app_context);" << endl;

					break;
				}

				case SWF_ACTION_TRACE:
				{
					out_script << "\t" << "// Trace" << endl
							   << "\t" << "actionTrace(app_context);" << endl;

				break;
				}

				case SWF_ACTION_START_DRAG:
				{
					out_script << "\t" << "// StartDrag" << endl
							   << "\t" << "actionStartDrag(app_context);" << endl;

					break;
				}

				case SWF_ACTION_END_DRAG:
				{
					out_script << "\t" << "// End Drag" << endl
							   << "\t" << "actionEndDrag(app_context);" << endl;

					break;
				}

				case SWF_ACTION_CAST_OP:
				{
					out_script << "\t" << "// CastOp" << endl
							   << "\t" << "actionCastOp(app_context);" << endl;

					break;
				}

				case SWF_ACTION_STRING_LESS:
				{
					out_script << "\t" << "// StringLess" << endl
							   << "\t" << "actionStringLess(app_context);" << endl;

					break;
				}

				case SWF_ACTION_THROW:
				{
					// Check if inside a catch block with a finally clause
					bool in_catch_with_finally = false;
					char* throw_finally_ptr = nullptr;
					for (int i = (int)try_boundaries.size() - 1; i >= 0; i--) {
						if (try_boundaries[i].state == 1 && try_boundaries[i].has_finally) {
							in_catch_with_finally = true;
							throw_finally_ptr = try_boundaries[i].finally_start;
							break;
						}
					}

					if (in_catch_with_finally && throw_finally_ptr) {
						out_script << "\t" << "// Throw (deferred to finally)" << endl
								   << "\t" << "actionThrowPending(app_context);" << endl
								   << "\t"
								   << gotoStmt(throw_finally_ptr, "label_" + label_prefix
								               + to_string((s32)(throw_finally_ptr - action_buffer_start)))
								   << endl;
					} else {
						out_script << "\t" << "// Throw" << endl
								   << "\t" << "actionThrow(app_context);" << endl;
					}

					break;
				}

				case SWF_ACTION_IMPLEMENTS_OP:
				{
					out_script << "\t" << "// ImplementsOp" << endl
							   << "\t" << "actionImplementsOp(app_context);" << endl;

					break;
				}

				case SWF_ACTION_RANDOM_NUMBER:
				{
					out_script << "\t" << "// Random Number" << endl
							   << "\t" << "actionRandomNumber(app_context);" << endl;

					break;
				}

				case SWF_ACTION_CHAR_TO_ASCII:
				{
					out_script << "\t" << "// CharToAscii" << endl
							   << "\t" << "actionCharToAscii(app_context);" << endl;

					break;
				}

				case SWF_ACTION_ASCII_TO_CHAR:
				{
					declareEmptyString(context, 17);

					out_script << "\t" << "// AsciiToChar" << endl
							   << "\t" << "actionAsciiToChar(app_context, str_"
							   << to_string(next_str_i - 1) << ");" << endl;

					break;
				}

				case SWF_ACTION_MB_CHAR_TO_ASCII:
				{
					declareEmptyString(context, 17);

					out_script << "\t" << "// MbCharToAscii" << endl
							   << "\t" << "actionMbCharToAscii(app_context, str_"
							   << to_string(next_str_i - 1) << ");" << endl;

					break;
				}

				case SWF_ACTION_GET_TIME:
				{
					out_script << "\t" << "// GetTime" << endl
							   << "\t" << "actionGetTime(app_context);" << endl;

					break;
				}

				case SWF_ACTION_MB_STRING_LENGTH:
				{
					declareEmptyString(context, 17);

					out_script << "\t" << "// MbStringLength" << endl
							   << "\t" << "actionMbStringLength(app_context, str_"
							   << to_string(next_str_i - 1) << ");" << endl;

					break;
				}

				case SWF_ACTION_MB_STRING_EXTRACT:
				{
					declareEmptyString(context, 17);

					out_script << "\t" << "// MbStringExtract" << endl
							   << "\t" << "actionMbStringExtract(app_context, str_"
							   << to_string(next_str_i - 1) << ");" << endl;

					break;
				}

				case SWF_ACTION_MB_ASCII_TO_CHAR:
				{
					declareEmptyString(context, 5);  // Max 4 bytes for UTF-8 + null terminator

					out_script << "\t" << "// MbAsciiToChar" << endl
							   << "\t" << "actionMbAsciiToChar(app_context, "
							   << "str_" << to_string(next_str_i - 1) << ");" << endl;

					break;
				}

				case SWF_ACTION_DELETE:
				{
					out_script << "\t" << "// Delete" << endl
							   << "\t" << "actionDelete(app_context);" << endl;

					break;
				}

				case SWF_ACTION_DELETE2:
				{
					declareEmptyString(context, 256);  // Buffer for variable name operations

					out_script << "\t" << "// Delete2" << endl
							   << "\t" << "actionDelete2(app_context, "
							   << "str_" << to_string(next_str_i - 1) << ");" << endl;

					break;
				}

				case SWF_ACTION_DEFINE_LOCAL:
				{
					out_script << "\t" << "// DefineLocal" << endl
							   << "\t" << "actionDefineLocal(app_context);" << endl;

					break;
				}

				case SWF_ACTION_TYPEOF:
				{
					declareEmptyString(context, 17);

					out_script << "\t" << "// Typeof" << endl
							   << "\t" << "actionTypeof(app_context, str_"
							   << to_string(next_str_i - 1) << ");" << endl;

					break;
				}

				case SWF_ACTION_DUPLICATE:
				{
					out_script << "\t" << "// Duplicate" << endl
							   << "\t" << "actionDuplicate(app_context);" << endl;

					break;
				}

				case SWF_ACTION_RETURN:
				{
					// Check if inside a try/catch block with a finally clause
					bool in_try_with_finally = false;
					char* ret_finally_ptr = nullptr;
					for (int i = (int)try_boundaries.size() - 1; i >= 0; i--) {
						if (try_boundaries[i].has_finally && try_boundaries[i].state <= 1) {
							in_try_with_finally = true;
							ret_finally_ptr = try_boundaries[i].finally_start;
							break;
						}
					}

					if (in_try_with_finally && ret_finally_ptr) {
						out_script << "\t" << "// Return (deferred to finally)" << endl
								   << "\t" << "{" << endl
								   << "\t\t" << "ActionVar ret_val;" << endl
								   << "\t\t" << "popVar(app_context, &ret_val);" << endl
								   << "\t\t" << "actionSetReturnPending(app_context, &ret_val);" << endl
								   << "\t\t"
								   << gotoStmt(ret_finally_ptr, "label_" + label_prefix
								               + to_string((s32)(ret_finally_ptr - action_buffer_start)))
								   << endl
								   << "\t" << "}" << endl;
					} else {
						// Count active try boundaries that need cleanup before returning
						// (e.g., return inside a finally block that would skip actionTryEnd)
						int try_cleanup_count = 0;
						for (int i = (int)try_boundaries.size() - 1; i >= 0; i--) {
							if (try_boundaries[i].state == 2) {
								// Inside a finally block — need to clean up this try level
								try_cleanup_count++;
							}
						}

						out_script << "\t" << "// Return" << endl
								   << "\t" << "{" << endl
								   << "\t\t" << "ActionVar ret_val;" << endl
								   << "\t\t" << "popVar(app_context, &ret_val);" << endl;
						if (try_cleanup_count > 0) {
							// Return inside finally suppresses any pending exception
							// and must clean up try state before returning
							out_script << "\t\t" << "actionClearException(app_context);" << endl;
							for (int j = 0; j < try_cleanup_count; j++) {
								out_script << "\t\t" << "actionTryEnd(app_context);" << endl;
							}
						}
						// Top-level scripts (parse_depth==1, not inside a function body)
						// are void; if obfuscated bytecode emits a RETURN at top level
						// (typically in unreachable junk after another return), emit
						// `return;` instead of `return ret_val;` to satisfy the void
						// signature. The popped value is dropped — matches Flash's
						// "RETURN at top level pops a value but has no return target."
						if (context.in_function_body) {
							out_script << "\t\t" << retStmt("ret_val") << endl;
						} else {
							out_script << "\t\t" << "(void)ret_val;" << endl
									   << "\t\t" << retStmt("") << endl;
						}
						out_script << "\t" << "}" << endl;
					}

					break;
				}

				case SWF_ACTION_MODULO:
				{
					out_script << "\t" << "// Modulo" << endl
							   << "\t" << "actionModulo(app_context);" << endl;

					break;
				}

			case SWF_ACTION_NEW_OBJECT:
			{
				out_script << "\t" << "// NewObject" << endl
						   << "\t" << "actionNewObject(app_context);" << endl;
				if (context.in_function_body)
					out_script << "\t" << "if (actionBaseClipRemoved()) { ActionVar _hr = {0}; _hr.type = ACTION_STACK_VALUE_UNDEFINED; "
							   << retStmt("_hr") << " }" << endl;
				else
					out_script << "\t" << "if (actionBaseClipRemoved()) " << retStmt("") << endl;

				break;
			}

			case SWF_ACTION_NEW_METHOD:
			{
				out_script << "\t" << "// NewMethod" << endl
						   << "\t" << "actionNewMethod(app_context);" << endl;
				if (context.in_function_body)
					out_script << "\t" << "if (actionBaseClipRemoved()) { ActionVar _hr = {0}; _hr.type = ACTION_STACK_VALUE_UNDEFINED; "
							   << retStmt("_hr") << " }" << endl;
				else
					out_script << "\t" << "if (actionBaseClipRemoved()) " << retStmt("") << endl;

				break;
			}

			case SWF_ACTION_DECLARE_LOCAL:
			{
				out_script << "\t" << "// DeclareLocal" << endl
						   << "\t" << "actionDeclareLocal(app_context);" << endl;

				break;
			}

			case SWF_ACTION_INIT_ARRAY:
			{
				out_script << "\t" << "// InitArray" << endl
						   << "\t" << "actionInitArray(app_context);" << endl;

				break;
			}

			case SWF_ACTION_INIT_OBJECT:
			{
				out_script << "\t" << "// InitObject" << endl
						   << "\t" << "actionInitObject(app_context);" << endl;

				break;
			}

				case SWF_ACTION_TARGET_PATH:
				{
					declareEmptyString(context, 17);

					out_script << "\t" << "// TargetPath" << endl
							   << "\t" << "actionTargetPath(app_context, str_"
							   << to_string(next_str_i - 1) << ");" << endl;

					break;
				}


				case SWF_ACTION_ENUMERATE:
				{
					declareEmptyString(context, 17);

					out_script << "\t" << "// Enumerate" << endl
							   << "\t" << "actionEnumerate(app_context, str_"
							   << to_string(next_str_i - 1) << ");" << endl;

					break;
				}

				case SWF_ACTION_ADD2:
				{
					if (skip_next_add_for_clone_bias)
					{
						out_script << "\t" << "// Add2  [Ming CloneSprite bias — stripped]" << endl;
						skip_next_add_for_clone_bias = false;
						emit_clone_stripped_marker = true;
						break;
					}
					declareEmptyString(context, 17);

					out_script << "\t" << "// Add2 (Type-Aware Addition)" << endl
							   << "\t" << "actionAdd2(app_context, str_"
							   << to_string(next_str_i - 1) << ");" << endl;

					break;
				}

				case SWF_ACTION_LESS2:
				{
					out_script << "\t" << "// Less2" << endl
							   << "\t" << "actionLess2(app_context);" << endl;

					break;
				}

				case SWF_ACTION_EQUALS2:
				{
					out_script << "\t" << "// Equals2" << endl
							   << "\t" << "actionEquals2(app_context);" << endl;

					break;
				}

				case SWF_ACTION_TO_NUMBER:
				{
					out_script << "\t" << "// ToNumber" << endl
							   << "\t" << "actionToNumber(app_context);" << endl;

					break;
				}

				case SWF_ACTION_TO_STRING:
				{
					declareEmptyString(context, 17);

					out_script << "\t" << "// ToString" << endl
							   << "\t" << "actionToString(app_context, str_"
							   << to_string(next_str_i - 1) << ");" << endl;

					break;
				}

				case SWF_ACTION_STACK_SWAP:
				{
					out_script << "\t" << "// Stack Swap" << endl
							   << "\t" << "actionStackSwap(app_context);" << endl;

					break;
				}

				case SWF_ACTION_GET_MEMBER:
				{
					out_script << "\t" << "// GetMember" << endl
							   << "\t" << "actionGetMember(app_context);" << endl;

					break;
				}

				case SWF_ACTION_SET_MEMBER:
				{
					out_script << "\t" << "// SetMember" << endl
							   << "\t" << "actionSetMember(app_context);" << endl;

					break;
				}

				case SWF_ACTION_INCREMENT:
				{
					out_script << "\t" << "// Increment" << endl
							   << "\t" << "actionIncrement(app_context);" << endl;

					break;
				}

				case SWF_ACTION_DECREMENT:
				{
					out_script << "\t" << "// Decrement" << endl
							   << "\t" << "actionDecrement(app_context);" << endl;

					break;
				}

				case SWF_ACTION_INSTANCEOF:
				{
					out_script << "\t" << "// InstanceOf" << endl
							   << "\t" << "actionInstanceOf(app_context);" << endl;

					break;
				}

				case SWF_ACTION_ENUMERATE2:
				{
					declareEmptyString(context, 17);

					out_script << "\t" << "// Enumerate2" << endl
							   << "\t" << "actionEnumerate2(app_context, str_"
							   << to_string(next_str_i - 1) << ");" << endl;

					break;
				}

				case SWF_ACTION_BIT_AND:
				{
					out_script << "\t" << "// Bit And" << endl
							   << "\t" << "actionBitAnd(app_context);" << endl;

					break;
				}

				case SWF_ACTION_BIT_OR:
				{
					out_script << "\t" << "// Bit Or" << endl
							   << "\t" << "actionBitOr(app_context);" << endl;

					break;
				}

				case SWF_ACTION_BIT_XOR:
				{
					out_script << "\t" << "// BitXor" << endl
							   << "\t" << "actionBitXor(app_context);" << endl;

					break;
				}

				case SWF_ACTION_BIT_LSHIFT:
				{
					out_script << "\t" << "// BitLShift" << endl
							   << "\t" << "actionBitLShift(app_context);" << endl;

					break;
				}

				case SWF_ACTION_BIT_RSHIFT:
				{
					out_script << "\t" << "// BitRShift" << endl
							   << "\t" << "actionBitRShift(app_context);" << endl;

					break;
				}

				case SWF_ACTION_BIT_URSHIFT:
				{
					out_script << "\t" << "// BitURShift" << endl
							   << "\t" << "actionBitURShift(app_context);" << endl;

					break;
				}

				case SWF_ACTION_STRICT_EQUALS:
				{
					out_script << "\t" << "// StrictEquals" << endl
							   << "\t" << "actionStrictEquals(app_context);" << endl;

					break;
				}

				case SWF_ACTION_GREATER:
				{
					out_script << "\t" << "// Greater" << endl
							   << "\t" << "actionGreater(app_context);" << endl;

					break;
				}

				case SWF_ACTION_STRING_GREATER:
				{
					out_script << "\t" << "// StringGreater" << endl
							   << "\t" << "actionStringGreater(app_context);" << endl;

					break;
				}

				case SWF_ACTION_EXTENDS:
				{
					out_script << "\t" << "// Extends - Set up prototype chain for inheritance" << endl
							   << "\t" << "actionExtends(app_context);" << endl;

					break;
				}

				case SWF_ACTION_GOTO_FRAME:
				{
					// Read the frame index from the action record
					u16 frame_index = VAL(u16, action_buffer);

					out_script << "	" << "// GotoFrame: " << frame_index << endl
							   << "	" << "actionGotoFrame(app_context, " << frame_index << ");" << endl;

					action_buffer += length;
					break;
				}

			case SWF_ACTION_GET_URL:
			{
				// Anchor at the start of the payload so we always land on
				// `payload_start + length` regardless of what the actual
				// strings consumed. Obfuscated SWFs sometimes pad the
				// payload past the two null-terminated strings; the
				// label-collection pass advances by `length`, so the emit
				// pass must too or it'll fall behind and walk the padding
				// as bogus opcodes.
				char* payload_start = action_buffer;

				// Read UrlString (null-terminated)
				char* url_string = action_buffer;
				size_t url_len = strlen(url_string);
				action_buffer += url_len + 1;

				// Read TargetString (null-terminated)
				char* target_string = action_buffer;
				size_t target_len = strlen(target_string);
				action_buffer += target_len + 1;

				std::string url_esc = escape_c_string(url_string, context.swf_version);
				std::string target_esc = escape_c_string(target_string, context.swf_version);

				out_script << "\t" << "// GetURL: \"" << url_esc
						   << "\" -> \"" << target_esc << "\"" << endl
						   << "\t" << "actionGetURL(app_context, "
						   << "\"" << url_esc << "\", "
						   << "\"" << target_esc << "\");" << endl;

				action_buffer = payload_start + length;
				break;
			}

				case SWF_ACTION_STORE_REGISTER:
				{
					// Read register number from bytecode
					u8 register_num = (u8) action_buffer[0];

					out_script << "\t" << "// StoreRegister " << (int)register_num << endl;

					if (context.inside_function2)
					{
						if ((int)register_num < context.function2_register_count)
						{
							// Inside DefineFunction2, register is local: store to local registers array
							out_script << "\t" << "peekVar(app_context, &regs[" << (int)register_num << "]);" << endl;
						}
						else
						{
							// Inside DefineFunction2, register bleeds through to caller: use global
							out_script << "\t" << "actionStoreRegister(app_context, " << (int)register_num << ");" << endl;
						}
					}
					else
					{
						// Outside functions: store to global registers
						out_script << "\t" << "actionStoreRegister(app_context, " << (int)register_num << ");" << endl;
					}

					action_buffer += length;
					break;
				}

				case SWF_ACTION_CONSTANT_POOL:
				{
					// Malformed-bytecode bounds (Flash Player 9/10, upstream Ruffle
					// tests avm1/malformed_actions/constant_pool_{overlong,overspill}):
					// - execution always resumes at the declared action end, so
					//   trailing bytes after the last string are ignored;
					// - an entry whose NUL terminator is not inside the action (and
					//   every entry after it) is the NUMBER 0, not a string.
					char* cp_body = action_buffer;
					char* cp_end = cp_body + length;

					// Read count of strings (16-bit)
					u16 count = (length >= 2) ? VAL(u16, action_buffer) : 0;
					action_buffer += 2;

					out_script << "\t" << "// ConstantPool (" << count << " strings)" << endl;

					// Skip pool replacement if this ConstantPool is in dead code
					// (e.g., after an unconditional Jump). Flash only processes
					// ConstantPool when it's actually executed.
					if (in_dead_code) {
						for (u16 i = 0; i < count && action_buffer < cp_end; i++) {
							char* nul = (char*) memchr(action_buffer, 0, cp_end - action_buffer);
							if (nul == NULL) break;
							declareString(context, action_buffer);
							action_buffer = nul + 1;
						}
						action_buffer = cp_end;
						break;
					}

					// ConstantPool REPLACES the entire pool (Flash semantics)
					constant_pool.clear();

					// Read each null-terminated string
					for (u16 i = 0; i < count; i++)
					{
						char* str = action_buffer;
						char* nul = (str < cp_end) ? (char*) memchr(str, 0, cp_end - str) : NULL;
						if (nul == NULL)
						{
							// Out of the action's bounds: this and every later
							// entry reads as the number 0.
							for (; i < count; i++)
							{
								constant_pool.push_back(CONSTANT_POOL_ZERO);
							}
							break;
						}

						// Declare the string
						declareString(context, str);
						size_t str_id = getStringId(str);

						// Add to constant pool
						constant_pool.push_back(str_id);

						// Advance past string and null terminator
						action_buffer = nul + 1;
					}

					action_buffer = cp_end;
					break;
				}

				case SWF_ACTION_WAIT_FOR_FRAME:
				{
					// Read frame number (u16) and skip count (u8)
					u16 frame = VAL(u16, action_buffer);
					u8 skip_count = VAL(u8, action_buffer + 2);

					// Calculate skip target (same logic as first pass)
					char* skip_ptr = action_buffer + length;
					for (u8 i = 0; i < skip_count && *skip_ptr != SWF_ACTION_END_OF_ACTIONS; i++)
					{
						u8 next_code = *skip_ptr;
						skip_ptr += 1;

						if ((next_code & 0b10000000) != 0)
						{
							u16 next_length = VAL(u16, skip_ptr);
							skip_ptr += 2;
							skip_ptr += next_length;
						}
					}

					s32 skip_label = (s32)(skip_ptr - action_buffer_start);

					out_script << "\t" << "// WaitForFrame: frame=" << frame
							   << ", skip=" << (int)skip_count << " actions" << endl
							   << "\t" << "if (!actionWaitForFrame(app_context, " << frame << "))" << endl
							   << "\t" << "{" << endl
							   << "\t" << "\t"
							   << gotoStmt(skip_ptr, "label_" + label_prefix + to_string(skip_label))
							   << endl
							   << "\t" << "}" << endl;

					action_buffer += length;

					break;
				}

				case SWF_ACTION_SET_TARGET:
				{
					// Anchor at start of payload so we always land at
					// payload_start + length (see GET_URL comment above —
					// obfuscated SWFs pad past the null terminator).
					char* payload_start = action_buffer;

					// Read TargetName (null-terminated string)
					std::string target_name;
					char ch;
					while ((ch = *action_buffer++) != '\0') {
						target_name += ch;
					}

					std::string escaped_target = escape_c_string(target_name.c_str(), context.swf_version);

					out_script << "\t" << "// SetTarget: \"" << escaped_target << "\"" << endl
							   << "\t" << "actionSetTarget(app_context, \"" << escaped_target << "\");" << endl;

					action_buffer = payload_start + length;
					break;
				}

				case SWF_ACTION_GOTO_LABEL:
				{
					// Read Label (null-terminated string)
					std::string label;
					char ch;
					char* label_ptr = action_buffer;
					while ((ch = *label_ptr++) != '\0') {
						label += ch;
					}

					std::string label_esc = escape_c_string(label.c_str(), context.swf_version);

					out_script << "\t" << "// GoToLabel: \"" << label_esc << "\"" << endl
							   << "\t" << "actionGoToLabel(app_context, \"" << label_esc << "\");" << endl;

					action_buffer += length;
					break;
				}

			case SWF_ACTION_WAIT_FOR_FRAME2:
			{
				// Read skip count parameter
				u8 skip_count = (u8) action_buffer[0];

				// Calculate skip target by parsing ahead skip_count actions
				char* skip_ptr = action_buffer + length;
				for (u8 i = 0; i < skip_count && skip_ptr < action_buffer_start + 65536; i++)
				{
					SWFActionType skip_code = (SWFActionType) (u8) skip_ptr[0];
					skip_ptr += 1;

					u16 skip_length = 0;
					if ((skip_code & 0b10000000) != 0)
					{
						skip_length = VAL(u16, skip_ptr);
						skip_ptr += 2;
					}

					skip_ptr += skip_length;
				}

				out_script << "\t" << "// WaitForFrame2: skip=" << (int)skip_count << endl
						   << "\t" << "if (!actionWaitForFrame2(app_context)) {" << endl
						   << "\t\t" << "// Frame not loaded, skip next " << (int)skip_count << " action(s)" << endl
						   << "\t\t"
						   << gotoStmt(skip_ptr, "label_" + label_prefix
						               + to_string((s32) (skip_ptr - action_buffer_start)))
						   << endl
						   << "\t" << "}" << endl;

				action_buffer += length;
				break;
			}

			case SWF_ACTION_DEFINE_FUNCTION2:
			{
				// Parse function metadata
				char* func_name = action_buffer;
				size_t name_len = strlen(func_name);
				action_buffer += name_len + 1;

				u16 num_params = VAL(u16, action_buffer);
				action_buffer += 2;

				u8 register_count = VAL(u8, action_buffer);
				action_buffer += 1;

				u16 flags = VAL(u16, action_buffer);
				action_buffer += 2;

				// Parse parameters
				std::vector<std::pair<u8, std::string>> params;
				for (u16 i = 0; i < num_params; i++)
				{
					u8 reg = VAL(u8, action_buffer);
					action_buffer += 1;

					char* param_name = action_buffer;
					size_t param_len = strlen(param_name);
					action_buffer += param_len + 1;

					params.push_back(std::make_pair(reg, std::string(param_name)));
				}

				u16 code_size = VAL(u16, action_buffer);
				action_buffer += 2;

				// Generate unique function ID
				static int func2_counter = 0;
				std::string func_id = std::string("func2_") + (name_len > 0 ? sanitize_identifier(func_name) : "anonymous") + "_" + std::to_string(func2_counter++);

			// Add function declaration to header (uses app_context)
			context.out_script_decls << endl << "ActionVar " << func_id << "(SWFAppContext* app_context, ActionVar* args, u32 arg_count, ActionVar* registers, void* this_obj);" << endl;

				// Buffer entire function definition in a stringstream so that
				// nested function definitions (written to context.out_script_defs)
				// appear BEFORE this function in the output file.
				stringstream func_def;

				// Generate function definition
				func_def << endl << endl
					<< "// DefineFunction2: " << (name_len > 0 ? func_name : "(anonymous)") << endl
					<< "ActionVar " << func_id << "(SWFAppContext* app_context, ActionVar* args, u32 arg_count, ActionVar* registers, void* this_obj)" << endl
					<< "{" << endl
					<< "\tchar str_buffer[17];" << endl;

				// Parse flags (SWF spec bit layout)
				bool preload_this       = (flags & 0x0001); // Bit 0
				bool suppress_this      = (flags & 0x0002); // Bit 1
				bool preload_arguments  = (flags & 0x0004); // Bit 2
				bool suppress_arguments = (flags & 0x0008); // Bit 3
				bool preload_super      = (flags & 0x0010); // Bit 4
				bool suppress_super     = (flags & 0x0020); // Bit 5
				bool preload_root       = (flags & 0x0040); // Bit 6
				bool preload_parent     = (flags & 0x0080); // Bit 7
				bool preload_global     = (flags & 0x0100); // Bit 8

				// Scan function body for maximum register index used
				int max_body_reg = 0;
				{
					char* scan = action_buffer;
					char* scan_end = action_buffer + code_size;
					while (scan < scan_end)
					{
						u8 op = (u8)*scan;
						if (op < 0x80)
						{
							// No-data action
							scan++;
						}
						else
						{
							// Action with length
							if (scan + 3 > scan_end) break;
							u16 act_len = VAL(u16, (scan + 1));
							char* act_data = scan + 3;
							if (op == 0x87 && act_len >= 1) // StoreRegister
							{
								int reg = (u8)act_data[0];
								if (reg > max_body_reg) max_body_reg = reg;
							}
							else if (op == 0x96) // Push
							{
								// Scan push data for register type (type byte = 4)
								char* p = act_data;
								char* p_end = act_data + act_len;
								while (p < p_end)
								{
									u8 ptype = (u8)*p; p++;
									if (ptype == 0) { while (p < p_end && *p) p++; p++; } // String
									else if (ptype == 1) { p += 4; } // Float
									else if (ptype == 2) { } // Null
									else if (ptype == 3) { } // Undefined
									else if (ptype == 4) { if (p < p_end) { int reg = (u8)*p; if (reg > max_body_reg) max_body_reg = reg; } p++; } // Register
									else if (ptype == 5) { p++; } // Boolean
									else if (ptype == 6) { p += 8; } // Double
									else if (ptype == 7) { p += 4; } // Integer
									else if (ptype == 8) { p++; } // ConstantPool8
									else if (ptype == 9) { p += 2; } // ConstantPool16
									else break;
								}
							}
							scan += 3 + act_len;
						}
					}
				}

				// Calculate actual register count needed
				int next_reg = 1; // Register 0 is reserved
				if (preload_this) next_reg++;
				if (preload_arguments) next_reg++;
				if (preload_super) next_reg++;
				if (preload_root) next_reg++;
				if (preload_global) next_reg++;
				if (preload_parent) next_reg++;
				int actual_reg_count = next_reg > (int)register_count ? next_reg : (int)register_count;
				// Ensure array is large enough for all registers used in the body
				if (max_body_reg + 1 > actual_reg_count) actual_reg_count = max_body_reg + 1;

				// Initialize local registers to undefined
				if (actual_reg_count > 0)
				{
					func_def << "\tActionVar regs[" << actual_reg_count << "];" << endl;
					func_def << "\tfor (int _ri = 0; _ri < " << actual_reg_count << "; _ri++) { regs[_ri].type = ACTION_STACK_VALUE_UNDEFINED; regs[_ri].data.numeric_value = 0; regs[_ri].str_size = 0; }" << endl;
				}

				// Save and clear g_override_this at function entry to prevent leaking to nested calls
				func_def << "\textern ActionVar g_override_this;" << endl;
				func_def << "\textern int g_override_this_set;" << endl;
				func_def << "\tint _ot_flag = g_override_this_set; g_override_this_set = 0;" << endl;
				func_def << "\tActionVar _ot_val; if (_ot_flag) _ot_val = g_override_this;" << endl;

				// Preload special variables into registers
				next_reg = 1; // Reset for actual emission

				if (preload_this)
				{
					if (!suppress_this)
					{
						func_def << "\t// Preload 'this' into register " << next_reg << endl;
						func_def << "\tif (_ot_flag) {" << endl;
						func_def << "\t\tregs[" << next_reg << "] = _ot_val;" << endl;
						func_def << "\t} else if (this_obj != NULL) {" << endl;
						func_def << "\t\tregs[" << next_reg << "].type = ACTION_STACK_VALUE_OBJECT;" << endl;
						func_def << "\t\tregs[" << next_reg << "].data.numeric_value = (u64)this_obj;" << endl;
						func_def << "\t} else {" << endl;
						func_def << "\t\textern MovieClip root_movieclip;" << endl;
						func_def << "\t\textern MovieClip* g_event_this_mc;" << endl;
						func_def << "\t\tif (g_event_this_mc != NULL) {" << endl;
						func_def << "\t\t\tregs[" << next_reg << "].type = ACTION_STACK_VALUE_MOVIECLIP;" << endl;
						func_def << "\t\t\tregs[" << next_reg << "].data.numeric_value = (u64)g_event_this_mc;" << endl;
						func_def << "\t\t\tg_event_this_mc = NULL;" << endl;
						func_def << "\t\t} else {" << endl;
						func_def << "\t\t\textern MovieClip* g_current_context;" << endl;
						func_def << "\t\t\tregs[" << next_reg << "].type = ACTION_STACK_VALUE_MOVIECLIP;" << endl;
						func_def << "\t\t\tregs[" << next_reg << "].data.numeric_value = (u64)(g_current_context ? g_current_context : &root_movieclip);" << endl;
						func_def << "\t\t}" << endl;
						func_def << "\t}" << endl;
					}
					next_reg++;
				}

				if (preload_arguments)
				{
					func_def << "\t// Preload 'arguments' into register " << next_reg << endl;
					func_def << "\t// Create arguments array object" << endl;
					func_def << "\tASArray* arguments_array = allocArray(app_context, arg_count);" << endl;
					func_def << "\tfor (u32 i = 0; i < arg_count; i++) {" << endl;
					func_def << "\t\tsetArrayElement(app_context, arguments_array, i, &args[i]);" << endl;
					func_def << "\t}" << endl;
					func_def << "\tregs[" << next_reg << "].type = ACTION_STACK_VALUE_ARRAY;" << endl;
					func_def << "\tregs[" << next_reg << "].data.numeric_value = (u64)arguments_array;" << endl;
					func_def << "\tswf_setup_arguments_props(app_context, arguments_array);" << endl;
					next_reg++;
				}

				if (preload_super)
				{
					if (!suppress_super)
					{
						func_def << "\t// Preload 'super' into register " << next_reg << endl;
						func_def << "\t{" << endl;
						func_def << "\t\tu64 _super_this; u32 _super_depth;" << endl;
						func_def << "\t\tactionGetCurrentSuperInfo(&_super_this, &_super_depth);" << endl;
						func_def << "\t\tif (_super_this) {" << endl;
						func_def << "\t\t\tregs[" << next_reg << "].type = ACTION_STACK_VALUE_SUPER;" << endl;
						func_def << "\t\t\tregs[" << next_reg << "].data.numeric_value = _super_this;" << endl;
						func_def << "\t\t\tregs[" << next_reg << "].str_size = _super_depth;" << endl;
						func_def << "\t\t} else {" << endl;
						func_def << "\t\t\tregs[" << next_reg << "].type = ACTION_STACK_VALUE_UNDEFINED;" << endl;
						func_def << "\t\t\tregs[" << next_reg << "].data.numeric_value = 0;" << endl;
						func_def << "\t\t}" << endl;
						func_def << "\t}" << endl;
					}
					next_reg++;
				}

				if (preload_root)
				{
					func_def << "\t// Preload '_root' into register " << next_reg << endl;
					func_def << "\tregs[" << next_reg << "].type = ACTION_STACK_VALUE_MOVIECLIP;" << endl;
					func_def << "\tregs[" << next_reg << "].data.numeric_value = (u64)actionGetLockRoot();" << endl;
					next_reg++;
				}

				// _parent and _global use runtime register assignment because
				// Flash Player skips _parent preload when parent is NULL,
				// causing _global to shift into _parent's register slot
				if (preload_parent && preload_global)
				{
					func_def << "\t// Preload '_parent' and '_global' (runtime register assignment)" << endl;
					func_def << "\t{" << endl;
					func_def << "\t\textern MovieClip* g_current_context;" << endl;
					func_def << "\t\textern MovieClip root_movieclip;" << endl;
					func_def << "\t\textern ASObject* global_object;" << endl;
					func_def << "\t\tMovieClip* _ctx = g_current_context ? g_current_context : &root_movieclip;" << endl;
					func_def << "\t\tint _pr = " << next_reg << ";" << endl;
					func_def << "\t\tif (_ctx->parent != NULL && _ctx->parent->depth != INT_MIN) {" << endl;
					func_def << "\t\t\tregs[_pr].type = ACTION_STACK_VALUE_MOVIECLIP;" << endl;
					func_def << "\t\t\tregs[_pr].data.numeric_value = (u64)_ctx->parent;" << endl;
					func_def << "\t\t\t_pr++;" << endl;
					func_def << "\t\t}" << endl;
					func_def << "\t\tregs[_pr].type = ACTION_STACK_VALUE_OBJECT;" << endl;
					func_def << "\t\tregs[_pr].data.numeric_value = (u64)global_object;" << endl;
					func_def << "\t}" << endl;
					next_reg += 2;
				}
				else if (preload_parent)
				{
					func_def << "\t// Preload '_parent' into register " << next_reg << endl;
					func_def << "\t{" << endl;
					func_def << "\t\textern MovieClip* g_current_context;" << endl;
					func_def << "\t\textern MovieClip root_movieclip;" << endl;
					func_def << "\t\tMovieClip* _ctx = g_current_context ? g_current_context : &root_movieclip;" << endl;
					func_def << "\t\tif (_ctx->parent != NULL && _ctx->parent->depth != INT_MIN) {" << endl;
					func_def << "\t\t\tregs[" << next_reg << "].type = ACTION_STACK_VALUE_MOVIECLIP;" << endl;
					func_def << "\t\t\tregs[" << next_reg << "].data.numeric_value = (u64)_ctx->parent;" << endl;
					func_def << "\t\t}" << endl;
					func_def << "\t}" << endl;
					next_reg++;
				}
				else if (preload_global)
				{
					func_def << "\t// Preload '_global' into register " << next_reg << endl;
					func_def << "\textern ASObject* global_object;" << endl;
					func_def << "\tregs[" << next_reg << "].type = ACTION_STACK_VALUE_OBJECT;" << endl;
					func_def << "\tregs[" << next_reg << "].data.numeric_value = (u64)global_object;" << endl;
					next_reg++;
				}

				// Create 'arguments' as named local variable when not preloaded and not suppressed
				// (MTASC uses this pattern — accesses arguments via GetVariable("arguments"))
				if (!preload_arguments && !suppress_arguments)
				{
					func_def << "\t// Create 'arguments' as local variable (not preloaded, not suppressed)" << endl;
					func_def << "\t{" << endl;
					func_def << "\t\tASArray* _args_arr = allocArray(app_context, arg_count);" << endl;
					func_def << "\t\tfor (u32 _ai = 0; _ai < arg_count; _ai++) {" << endl;
					func_def << "\t\t\tsetArrayElement(app_context, _args_arr, _ai, &args[_ai]);" << endl;
					func_def << "\t\t}" << endl;
					func_def << "\t\tswf_setup_arguments_props(app_context, _args_arr);" << endl;
					func_def << "\t\tActionVar _args_var;" << endl;
					func_def << "\t\t_args_var.type = ACTION_STACK_VALUE_ARRAY;" << endl;
					func_def << "\t\t_args_var.data.numeric_value = (u64)_args_arr;" << endl;
					func_def << "\t\t_args_var.str_size = 0;" << endl;
					func_def << "\t\tsetVariableByName(\"arguments\", &_args_var);" << endl;
					func_def << "\t}" << endl;
				}

				// Bind parameters to registers or variables. Parameters not
				// supplied by the caller bind to undefined in the local scope,
				// matching ECMAScript / Flash: an unset named parameter must
				// shadow any outer binding of the same name (Function.as:1024
				// `function inc(a,b) { ... }` called as `inc(a)` — `b` must
				// be the function's `undefined`, not the outer `b`).
				for (size_t i = 0; i < params.size(); i++)
				{
					if (params[i].first == 0)
					{
						// Variable parameter
						func_def << "\tif (" << i << " < arg_count) {" << endl;
						func_def << "\t\tsetVariableByName(\"" << params[i].second << "\", &args[" << i << "]);" << endl;
						func_def << "\t} else {" << endl;
						func_def << "\t\tActionVar _undef_" << i << " = {0};" << endl;
						func_def << "\t\t_undef_" << i << ".type = ACTION_STACK_VALUE_UNDEFINED;" << endl;
						func_def << "\t\tsetVariableByName(\"" << params[i].second << "\", &_undef_" << i << ");" << endl;
						func_def << "\t}" << endl;
					}
					else if ((int)params[i].first >= (int)register_count)
					{
						// Malformed DefineFunction2: the parameter's register is
						// outside the function's register_count. regs[] is sized
						// from register_count / preloads / body register uses
						// only, so storing here wrote past the C array and
						// smashed the stack. Ruffle ignores the write
						// (avm1/function.rs param loop -> Activation::
						// set_local_register, a no-op past local_registers),
						// so the parameter is simply not bound.
						func_def << "\t// param " << i << " register " << (int)params[i].first
						         << " >= register_count " << (int)register_count << ": ignored (Ruffle set_local_register)" << endl;
					}
					else
					{
						// Register parameter (regs[] is already zeroed to UNDEFINED)
						func_def << "\tif (" << i << " < arg_count) {" << endl;
						func_def << "\t\tregs[" << (int)params[i].first << "] = args[" << i << "];" << endl;
						func_def << "\t}" << endl;
					}
				}

				// Parse function body recursively into func_def so that
				// nested function definitions go to context.out_script_defs (before us)
				// while our body opcodes stay in the correct function scope.
				func_def << endl << "\t// Function body (" << code_size << " bytes)" << endl;

				// Save the function body boundaries
				char* func_body_start = action_buffer;
				char* func_body_end = action_buffer + code_size;

				// Create a temporary buffer for the function body that ends with END_OF_ACTIONS
				// This ensures parseActions stops at the right place
				char* temp_buffer = (char*)malloc(code_size + 1);
				memcpy(temp_buffer, func_body_start, code_size);
				temp_buffer[code_size] = 0x00; // Add END_OF_ACTIONS marker

				// Set flag to indicate we're inside a DefineFunction2 (for local register handling)
				bool prev_inside_function2 = context.inside_function2;
				int prev_function2_register_count = context.function2_register_count;
				bool prev_in_function_body = context.in_function_body;
				context.inside_function2 = true;
				context.function2_register_count = (int)register_count;
				context.in_function_body = true;

				// A nested function body is its own C function: an enclosing
				// lifted try body must not capture its returns/gotos.
				std::vector<LiftFrame> prev_lift_stack;
				prev_lift_stack.swap(lift_stack);
				int prev_lift_fn_kind = lift_fn_kind;
				lift_fn_kind = 2;
				// Lifted bodies are static, so each must be flushed into the
				// file that USES it. Park the enclosing scope's pending
				// definitions so this function's flush cannot steal them.
				std::string prev_lift_defs;
				prev_lift_defs.swap(lifted_try_defs);

				char* temp_ptr = temp_buffer;
				parseActions(context, temp_ptr, func_def);
				free(temp_buffer);

				lift_stack.swap(prev_lift_stack);
				lift_fn_kind = prev_lift_fn_kind;

				// Restore previous state
				context.inside_function2 = prev_inside_function2;
				context.function2_register_count = prev_function2_register_count;
				context.in_function_body = prev_in_function_body;

				// Advance the actual buffer past the function body
				action_buffer = func_body_end;

				func_def << endl << "\t// Return undefined if no explicit return" << endl;
				func_def << "\tActionVar ret;" << endl;
				func_def << "\tret.type = ACTION_STACK_VALUE_UNDEFINED;" << endl;
				func_def << "\tret.data.numeric_value = 0;" << endl;
				func_def << "\treturn ret;" << endl;
				func_def << "}" << endl;

				// Flush the complete function definition to out_script_defs.
				// Nested function defs have already been written there by recursive calls,
				// so this function appears AFTER its dependencies. Try-helper mode's
				// lifted bodies go out first, at file scope, ahead of their user.
				context.out_script_defs << takeLiftedTryDefs();
				lifted_try_defs.swap(prev_lift_defs);
				context.out_script_defs << func_def.str();

				// Generate runtime call to register function
				out_script << "\t// DefineFunction2: " << (name_len > 0 ? func_name : "(anonymous)") << endl;
				out_script << "\tactionDefineFunction2(app_context, \"" << (name_len > 0 ? func_name : "") << "\", "
						   << func_id << ", " << num_params << ", " << (int)register_count << ", " << flags << ");" << endl;

				// action_buffer has already been advanced by parseActions
				break;
			}

			case SWF_ACTION_TRY:
			{
				// Read flags byte
				u8 flags = VAL(u8, action_buffer);
				action_buffer += 1;

				bool catch_in_register = (flags & 0x04) != 0;
				bool has_finally = (flags & 0x02) != 0;
				bool has_catch = (flags & 0x01) != 0;

				// Read block sizes
				u16 try_size = VAL(u16, action_buffer);
				action_buffer += 2;
				u16 catch_size = VAL(u16, action_buffer);
				action_buffer += 2;
				u16 finally_size = VAL(u16, action_buffer);
				action_buffer += 2;

				// Always read catch name or register (field is present regardless of has_catch)
				std::string catch_name;
				u8 catch_register = 0;
				if (catch_in_register)
				{
					catch_register = VAL(u8, action_buffer);
					action_buffer += 1;
				}
				else
				{
					catch_name = std::string(action_buffer);
					action_buffer += catch_name.length() + 1; // +1 for null terminator
				}

				// Compute block boundary addresses
				char* try_body = action_buffer;
				char* catch_body = try_body + try_size;
				char* finally_body = catch_body + catch_size;
				char* after_try = finally_body + finally_size;

				// Push boundary info for inline parsing (no temp buffers)
				TryBlockBoundary boundary;
				boundary.catch_start = has_catch ? catch_body : nullptr;
				boundary.finally_start = has_finally ? finally_body : nullptr;
				boundary.after_end = after_try;
				boundary.has_catch = has_catch;
				boundary.has_finally = has_finally;
				boundary.catch_in_register = catch_in_register;
				boundary.catch_name = catch_name;
				boundary.catch_register = catch_register;
				boundary.state = 0; // Starting in try body

				// Try-helper mode: capture the try body into a side buffer
				// and lift it into its own function, so the setjmp can live in
				// the runtime instead of here. Refused when a jump from
				// OUTSIDE the body targets a label INSIDE it — such a label
				// moves into the lifted function and would be unreachable.
				bool do_lift = context.try_helper;
				if (do_lift)
				{
					for (size_t ei = 0; ei < jump_edges.size(); ei++)
					{
						char* src = jump_edges[ei].first;
						char* dst = jump_edges[ei].second;
						bool src_in = src >= try_body && src < catch_body;
						bool dst_in = dst >= try_body && dst < catch_body;
						if (dst_in && !src_in) { do_lift = false; break; }
					}
				}

				if (do_lift)
				{
					boundary.lift = true;
					boundary.lift_id = ++lift_counter;
					boundary.lift_prev_out = out_script.p;
					boundary.lift_buf = new std::ostringstream();
					try_boundaries.push_back(boundary);

					SWFAction::LiftFrame lf;
					lf.id = boundary.lift_id;
					lf.buf_start = action_buffer_start;
					lf.body_start = try_body;
					lf.body_end = catch_body;
					lift_stack.push_back(lf);
					out_script.p = boundary.lift_buf;
					out_script << "\t\t" << "// Try block" << endl;
					break;
				}

				try_boundaries.push_back(boundary);

				// Emit try block header
				out_script << "\t" << "// Try-Catch-Finally" << endl;
				out_script << "\t" << "actionTryBegin(app_context);" << endl;
				out_script << "\t" << "if (ACTION_TRY_SETJMP(app_context) == 0) {" << endl;
				out_script << "\t\t" << "// Try block" << endl;

				// action_buffer now points to try_body start
				// The main loop will continue parsing try body actions inline
				// Boundary transitions (catch/finally/end) are handled at the top of the loop
				break;
			}

				case SWF_ACTION_WITH:
				{
					// Read block size from bytecode
					u16 block_size = VAL(u16, action_buffer);

					// Calculate where the WITH block ends
					// block_end = current position + 2 (block_size field) + block_size (actions)
					// But we need to account for the fact that 'length' already includes everything
					// So block_end should just be: action_buffer + length
					char* block_end = action_buffer + length;

					// Now advance past the block_size field to the start of the actions
					action_buffer += 2;

					// Emit actionWithStart to push object onto scope chain
					// Returns 1 if body should execute, 0 to skip (null/undefined)
					out_script << "\t" << "// WITH block (size=" << block_size << ")" << endl;
					out_script << "\t" << "if (actionWithStartK(app_context, " << lift_fn_kind << ")) {" << endl;

					// Copy the WITH block content and add END marker for parseActions
					// This is necessary because parseActions parses until it hits END (0x00)
					char* temp_buffer = (char*) malloc(block_size + 1);
					memcpy(temp_buffer, action_buffer, block_size);
					temp_buffer[block_size] = 0x00; // Add END_OF_ACTIONS marker

					char* temp_ptr = temp_buffer;
					// Set unique label prefix for this WITH block to avoid duplicate
					// labels when multiple WITH blocks have jumps at the same offset.
					std::string saved_prefix = label_prefix;
					label_prefix = "W" + to_string(with_counter++) + "_";
					parseActions(context, temp_ptr, out_script);
					label_prefix = saved_prefix;
					free(temp_buffer);

					// Emit actionWithEnd to pop object from scope chain
					out_script << "\t" << "}" << endl;
					out_script << "\t" << "actionWithEnd(app_context);" << endl;

					// Move action_buffer past the WITH body.
					// Length only covers the 2-byte Size field (not the body),
					// so block_end = data_start + 2 = start of body.
					// We need to skip past the body too.
					action_buffer = block_end + block_size;

					break;
				}

				case SWF_ACTION_PUSH:
				{
					u64 push_value;
					size_t push_length = 0;
					size_t push_emit_limit = length;
					bool packed_bias_stripped = false;

					// Ming SWF-bias strip: detect a single-value `Push(int 16384)` Push
					// followed by Add{,2} + CloneSprite. Ming emits this prefix to bias
					// raw AS depths into SWF depth space; stripping it hands the runtime
					// the unbiased AS depth, matching the method-form
					// `mc.duplicateMovieClip(name, depth)` contract.
					// The literal `+ 16384` is uniquely a SWF-bias artifact (no AS
					// source adds 16384 to a depth), so this is structurally safe
					// for non-Ming SWFs.
					if (length == 5
						&& (u8) action_buffer[0] == ACTION_STACK_VALUE_I32
						&& VAL(s32, &action_buffer[1]) == 16384)
					{
						u8 next_op = (u8) action_buffer[5];
						u8 next_next_op = (u8) action_buffer[6];
						bool is_add = (next_op == SWF_ACTION_ADD || next_op == SWF_ACTION_ADD2);
						bool is_clone = (next_next_op == SWF_ACTION_CLONE_SPRITE);
						bool no_label_at_add = (labels.count(action_buffer + 5) == 0);
						bool no_label_at_clone = (labels.count(action_buffer + 6) == 0);
						if (is_add && is_clone && no_label_at_add && no_label_at_clone)
						{
							out_script << "\t" << "// Push (integer: 16384)  [Ming CloneSprite bias — stripped]" << endl;
							action_buffer += length;
							skip_next_add_for_clone_bias = true;
							break;
						}
					}

					// Packed-Push variant: when the LAST value of a multi-value Push
					// is I32(16384) and the next two opcodes are Add{,2} + CloneSprite,
					// strip just that trailing literal from the C emission. The earlier
					// packed values are still emitted; the runtime stack ends up with
					// raw AS depth at top instead of (AS depth + 16384). Then the Add
					// opcode is skipped (skip_next_add_for_clone_bias) so CloneSprite
					// consumes the unbiased value. Same constant-folding rationale as
					// the single-value strip above; see SWFRecomp-CC-history:ruffle-tests/tests/swfs/from_gnash/_investigation/complete/CLONESPRITE_DEPTH_BIAS_PLAN.md
					// (Phase 2a).
					if (length > 5)
					{
						size_t scan_pos = 0;
						size_t last_value_start = 0;
						bool scan_ok = true;
						while (scan_pos < length && scan_ok)
						{
							last_value_start = scan_pos;
							u8 vt = (u8) action_buffer[scan_pos];
							scan_pos += 1;
							switch (vt)
							{
								case ACTION_STACK_VALUE_STRING:
								{
									size_t i = scan_pos;
									while (i < length && action_buffer[i] != 0) i++;
									if (i >= length) { scan_ok = false; break; }
									scan_pos = i + 1;
									break;
								}
								case ACTION_STACK_VALUE_F32:       scan_pos += 4; break;
								case ACTION_STACK_VALUE_F64:       scan_pos += 8; break;
								case ACTION_STACK_VALUE_I32:       scan_pos += 4; break;
								case ACTION_STACK_VALUE_REGISTER:  scan_pos += 1; break;
								case ACTION_STACK_VALUE_NULL:      break;
								case ACTION_STACK_VALUE_UNDEFINED: break;
								case ACTION_STACK_VALUE_BOOLEAN:   scan_pos += 1; break;
								case 8:                            scan_pos += 1; break;
								case 9:                            scan_pos += 2; break;
								default:                           scan_ok = false; break;
							}
							if (scan_pos > length) scan_ok = false;
						}

						if (scan_ok && last_value_start > 0
							&& last_value_start + 5 == length
							&& (u8) action_buffer[last_value_start] == ACTION_STACK_VALUE_I32
							&& VAL(s32, &action_buffer[last_value_start + 1]) == 16384)
						{
							u8 next_op = (u8) action_buffer[length];
							u8 next_next_op = (u8) action_buffer[length + 1];
							bool is_add = (next_op == SWF_ACTION_ADD || next_op == SWF_ACTION_ADD2);
							bool is_clone = (next_next_op == SWF_ACTION_CLONE_SPRITE);
							bool no_label_at_add = (labels.count(action_buffer + length) == 0);
							bool no_label_at_clone = (labels.count(action_buffer + length + 1) == 0);
							if (is_add && is_clone && no_label_at_add && no_label_at_clone)
							{
								push_emit_limit = last_value_start;
								packed_bias_stripped = true;
								skip_next_add_for_clone_bias = true;
							}
						}
					}

					while (push_length < push_emit_limit)
					{
						ActionStackValueType push_type = (ActionStackValueType) action_buffer[push_length];
						push_length += 1;
						
						out_script << "\t" << "// Push ";
						
						switch (push_type)
						{
							case ACTION_STACK_VALUE_STRING:
							{
								out_script << "(String)" << endl;

								push_value = (u64) &action_buffer[push_length];
								declareString(context, (char*) push_value);
								size_t push_str_len = strlen((char*) push_value);
								push_length += push_str_len + 1;

								// Get the actual string ID (handles deduplication)
								size_t str_id = getStringId((char*) push_value);

								out_script << "\t" << "PUSH_STR_ID(str_" << to_string(str_id) << ", "
								           << "strlen(str_" << to_string(str_id) << "), " << str_id << ");" << endl;

								break;
							}
							
							case ACTION_STACK_VALUE_F32:
							{
								out_script << "(float)" << endl;
								
								push_value = (u64) VAL(u32, &action_buffer[push_length]);
								push_length += 4;
								
								char hex_float[11];
								snprintf(hex_float, 11, "0x%08X", (u32) push_value);
								
								out_script << "\t" << "PUSH(ACTION_STACK_VALUE_F32, " << hex_float << ");" << endl;

								break;
							}

							case ACTION_STACK_VALUE_F64:
							{
								out_script << "(double)" << endl;

								// SWF stores doubles in middle-endian (word-swapped) format:
								// the two 32-bit halves are stored high-word first, then low-word
								u64 raw = VAL(u64, &action_buffer[push_length]);
								push_length += 8;
								// Swap the two 32-bit halves to get correct IEEE 754 double
								u32 lo = (u32)(raw & 0xFFFFFFFF);
								u32 hi = (u32)((raw >> 32) & 0xFFFFFFFF);
								raw = ((u64)lo << 32) | (u64)hi;

								char hex_double[19];
								snprintf(hex_double, 19, "0x%016llX", (unsigned long long) raw);

								out_script << "\t" << "PUSH(ACTION_STACK_VALUE_F64, " << hex_double << "ULL);" << endl;

								break;
							}

							case ACTION_STACK_VALUE_I32:
							{
								s32 int_value = VAL(s32, &action_buffer[push_length]);
								push_length += 4;

								out_script << "(integer: " << int_value << ")" << endl;

								// Push as F64 via bit-cast of the double value
								double d = (double) int_value;
								u64 raw;
								memcpy(&raw, &d, sizeof(raw));

								char hex_double[19];
								snprintf(hex_double, 19, "0x%016llX", (unsigned long long) raw);

								out_script << "\t" << "PUSH(ACTION_STACK_VALUE_F64, " << hex_double << "ULL);" << endl;

								break;
							}

						case ACTION_STACK_VALUE_REGISTER:
						{
							u8 register_num = (u8) action_buffer[push_length];
							push_length += 1;

							out_script << "(Register " << (int)register_num << ")" << endl;

							if (context.inside_function2)
							{
								if ((int)register_num < context.function2_register_count)
								{
									// Inside DefineFunction2, register is local: use local registers array
									out_script << "\t" << "pushVar(app_context, &regs[" << (int)register_num << "]);" << endl;
								}
								else
								{
									// Inside DefineFunction2, register bleeds through to caller: use global
									out_script << "\t" << "actionPushRegister(app_context, " << (int)register_num << ");" << endl;
								}
							}
							else
							{
								// Outside functions: use global registers
								out_script << "\t" << "actionPushRegister(app_context, " << (int)register_num << ");" << endl;
							}

							break;
						}

						case ACTION_STACK_VALUE_NULL:
						{
							out_script << "(null)" << endl;
							out_script << "\t" << "PUSH(ACTION_STACK_VALUE_NULL, 0);" << endl;

							break;
						}

						case ACTION_STACK_VALUE_UNDEFINED:
						{
							out_script << "(undefined)" << endl;
							out_script << "\t" << "PUSH(ACTION_STACK_VALUE_UNDEFINED, 0);" << endl;

							break;
						}

						case ACTION_STACK_VALUE_BOOLEAN:
						{
							u8 bool_value = (u8) action_buffer[push_length];
							push_length += 1;

							out_script << "(boolean: " << (bool_value ? "true" : "false") << ")" << endl;
							out_script << "\t" << "PUSH(ACTION_STACK_VALUE_BOOLEAN, " << (int)bool_value << ");" << endl;

							break;
						}

						case 8:  // Constant pool index (8-bit)
						{
							u8 pool_index = (u8) action_buffer[push_length];
							push_length += 1;

							if (pool_index >= constant_pool.size())
							{
								// Out-of-range index — common in obfuscated/protected
								// SWFs where unreachable code (after a `return`) contains
								// junk that the recompiler still has to walk past.
								// Push undefined as a placeholder rather than aborting
								// the whole script's emission.
								fprintf(stderr, "Constant pool index %d out of range (pool size: %zu); pushing undefined.\n",
									pool_index, constant_pool.size());
								out_script << "(ConstantPool8[" << (int)pool_index << "] OOR -> undefined)" << endl;
								out_script << "\t" << "PUSH(ACTION_STACK_VALUE_UNDEFINED, 0);" << endl;
								break;
							}

							size_t str_id = constant_pool[pool_index];

							if (str_id == CONSTANT_POOL_ZERO)
							{
								// Pool entry past the ConstantPool action's end (FP9/10): number 0.
								out_script << "(ConstantPool8[" << (int)pool_index << "] out of action bounds -> 0)" << endl;
								out_script << "\t" << "PUSH(ACTION_STACK_VALUE_F64, 0x0000000000000000ULL);" << endl;
								break;
							}

							out_script << "(ConstantPool8[" << (int)pool_index << "])" << endl;
							out_script << "\t" << "PUSH_STR_ID(str_" << to_string(str_id) << ", "
									   << "strlen(str_" << to_string(str_id) << "), " << str_id << ");" << endl;

							break;
						}

						case 9:  // Constant pool index (16-bit)
						{
							u16 pool_index = VAL(u16, &action_buffer[push_length]);
							push_length += 2;

							if (pool_index >= constant_pool.size())
							{
								fprintf(stderr, "Constant pool index %d out of range (pool size: %zu); pushing undefined.\n",
									pool_index, constant_pool.size());
								out_script << "(ConstantPool16[" << (int)pool_index << "] OOR -> undefined)" << endl;
								out_script << "\t" << "PUSH(ACTION_STACK_VALUE_UNDEFINED, 0);" << endl;
								break;
							}

							size_t str_id = constant_pool[pool_index];

							if (str_id == CONSTANT_POOL_ZERO)
							{
								// Pool entry past the ConstantPool action's end (FP9/10): number 0.
								out_script << "(ConstantPool16[" << (int)pool_index << "] out of action bounds -> 0)" << endl;
								out_script << "\t" << "PUSH(ACTION_STACK_VALUE_F64, 0x0000000000000000ULL);" << endl;
								break;
							}

							out_script << "(ConstantPool16[" << (int)pool_index << "])" << endl;
							out_script << "\t" << "PUSH_STR_ID(str_" << to_string(str_id) << ", "
									   << "strlen(str_" << to_string(str_id) << "), " << str_id << ");" << endl;

							break;
						}

							default:
							{
								fprintf(stderr, "Undefined push type: %d\n", push_type);
								out_script << "\t" << "// Undefined push type: " << (int)push_type << endl;
								// Skip remaining push data since we don't know the size
								push_length = length;
								break;
							}
						}
					}

					if (packed_bias_stripped)
					{
						out_script << "\t" << "// Push (integer: 16384)  [Ming CloneSprite bias — stripped from packed Push]" << endl;
						// Account for the trailing 5 bytes (1 type + 4 I32) skipped by the strip
						push_length = length;
					}

					// Execution resumes at the declared action end even when the
					// last value spilled past it (Flash Player 9/10, upstream Ruffle
					// test avm1/malformed_actions/push_overspill: the spilled value
					// is read from the following bytes, which then still execute).
					action_buffer += length;

					break;
				}
				
				case SWF_ACTION_JUMP:
				{
					s16 offset = VAL(s16, action_buffer);
					s32 target_offset = (s32)(action_buffer + length - action_buffer_start + offset);

					out_script << "\t" << "// Jump" << endl;
					if (target_offset < 0)
					{
						// Cross-tag backward jump: if the absolute SWF target lands
						// on the body-start of an earlier DoAction, replay it as a
						// function call (Flash semantics: reader.seek runs from the
						// target position until the next END byte, which for a
						// body-start target is the END of that DoAction's body).
						std::string prev_script;
						if (parse_depth == 1 && abs_swf_buffer_start_ptr != nullptr && doaction_script_map_ptr != nullptr)
						{
							char* target_swf_ptr = abs_swf_buffer_start_ptr + target_offset;
							auto it = doaction_script_map_ptr->find(target_swf_ptr);
							if (it != doaction_script_map_ptr->end())
								prev_script = it->second;
						}
						if (!prev_script.empty())
							out_script << "\t" << prev_script << "(app_context);" << endl;
						out_script << "\t" << retStmt("") << endl;
					}
					else
						out_script << "\t"
						           << gotoStmt(action_buffer_start + target_offset,
						                       "label_" + label_prefix + to_string(target_offset))
						           << endl;
					in_dead_code = true;  // Code after unconditional jump is dead until next label

					action_buffer += length;

					break;
				}

				case SWF_ACTION_IF:
				{
					s16 offset = VAL(s16, action_buffer);
					s32 target_offset = (s32)(action_buffer + length - action_buffer_start + offset);

					out_script << "\t" << "// If" << endl
							   << "\t" << "if (evaluateCondition(app_context))" << endl
							   << "\t" << "{" << endl;
					if (target_offset < 0)
					{
						std::string prev_script;
						if (parse_depth == 1 && abs_swf_buffer_start_ptr != nullptr && doaction_script_map_ptr != nullptr)
						{
							char* target_swf_ptr = abs_swf_buffer_start_ptr + target_offset;
							auto it = doaction_script_map_ptr->find(target_swf_ptr);
							if (it != doaction_script_map_ptr->end())
								prev_script = it->second;
						}
						if (!prev_script.empty())
							out_script << "\t" << "\t" << prev_script << "(app_context);" << endl;
						out_script << "\t" << "\t" << retStmt("") << endl;
					}
					else
						out_script << "\t" << "\t"
						           << gotoStmt(action_buffer_start + target_offset,
						                       "label_" + label_prefix + to_string(target_offset))
						           << endl;
					out_script << "\t" << "}" << endl;

					action_buffer += length;

					break;
				}

				case SWF_ACTION_CALL:
				{
					out_script << "\t" << "// Call" << endl;
					if (parse_depth > 1) {
						// Inside a DefineFunction body (returns ActionVar)
						out_script << "\t" << "if (actionCall(app_context)) { ActionVar _cr = {0}; _cr.type = ACTION_STACK_VALUE_UNDEFINED; "
							   << retStmt("_cr") << " }" << endl;
					} else {
						// Top-level frame script (void function)
						out_script << "\t" << "if (actionCall(app_context)) " << retStmt("") << endl;
					}
					// Also halt if base clip was removed during the call
					if (context.in_function_body)
						out_script << "\t" << "if (actionBaseClipRemoved()) { ActionVar _hr = {0}; _hr.type = ACTION_STACK_VALUE_UNDEFINED; "
							   << retStmt("_hr") << " }" << endl;
					else
						out_script << "\t" << "if (actionBaseClipRemoved()) " << retStmt("") << endl;

					break;
				}

				case SWF_ACTION_GOTO_FRAME2:
				{
					// Parse opcode data byte
					u8 flags = VAL(u8, action_buffer);

					u8 play_flag = flags & 0x01;
					u8 scene_bias_flag = (flags >> 1) & 0x01;

					u16 scene_bias = 0;
					if (scene_bias_flag) {
						// Read scene_bias byte-by-byte to avoid potential alignment issues
						scene_bias = (u8)action_buffer[1] | ((u16)(u8)action_buffer[2] << 8);
					}

					out_script << "\t" << "// GotoFrame2 (play=" << (int)play_flag
							   << ", sceneBias=" << scene_bias << ")" << endl
							   << "\t" << "actionGotoFrame2(app_context, "
							   << (int)play_flag << ", " << scene_bias << ");" << endl;

					action_buffer += length;

					break;
				}

				case SWF_ACTION_GET_URL2:
				{
					// Read flags byte
					u8 flags = VAL(u8, action_buffer);

					u8 send_vars_method = (flags & 0x03);        // Bits 0-1
					u8 load_target_flag = (flags & 0x40) >> 6;   // Bit 6
					u8 load_variables_flag = (flags & 0x80) >> 7; // Bit 7

					const char* method_str = "NONE";
					if (send_vars_method == 1) method_str = "GET";
					else if (send_vars_method == 2) method_str = "POST";

					out_script << "\t" << "// GetURL2: method=" << method_str
							   << ", loadTarget=" << (int)load_target_flag
							   << ", loadVars=" << (int)load_variables_flag << endl
							   << "\t" << "actionGetURL2(app_context, "
							   << (int)send_vars_method << ", "
							   << (int)load_target_flag << ", "
							   << (int)load_variables_flag << ");" << endl;

					action_buffer += length;

					break;
				}

			case SWF_ACTION_DEFINE_FUNCTION:
			{
				// Parse function metadata
				char* func_name = action_buffer;
				size_t name_len = strlen(func_name);
				action_buffer += name_len + 1;

				u16 num_params = VAL(u16, action_buffer);
				action_buffer += 2;

				// Parse parameter names
				std::vector<std::string> params;
				for (u16 i = 0; i < num_params; i++)
				{
					char* param_name = action_buffer;
					size_t param_len = strlen(param_name);
					action_buffer += param_len + 1;
					params.push_back(std::string(param_name));
				}

				u16 code_size = VAL(u16, action_buffer);
				action_buffer += 2;

				// Generate unique function ID
				static int func_counter = 0;
				std::string func_id = std::string("func_") + (name_len > 0 ? sanitize_identifier(func_name) : "anonymous") + "_" + std::to_string(func_counter++);

				// Add function declaration to header (uses app_context)
				context.out_script_decls << endl << "ActionVar " << func_id << "(SWFAppContext* app_context);" << endl;

				// Buffer entire function definition in a stringstream so that
				// nested function definitions appear BEFORE this function in the output.
				stringstream func_def;

				// Generate function definition (returns ActionVar for consistency with DefineFunction2)
				func_def << endl << endl
					<< "// DefineFunction: " << (name_len > 0 ? func_name : "(anonymous)") << endl
					<< "ActionVar " << func_id << "(SWFAppContext* app_context)" << endl
					<< "{" << endl
					<< "\tchar str_buffer[17];" << endl;

				// Bind parameters (simple DefineFunction uses variables, not registers)
				// Parameters are pushed onto the stack by actionCallFunction in order
				// Pop them in reverse order and set as local variables
				if (params.size() > 0)
				{
					func_def << "\t// Bind " << params.size() << " parameter(s) from stack" << endl;
					func_def << "\t{" << endl;
					for (int i = (int)params.size() - 1; i >= 0; i--)
					{
						func_def << "\t\tActionVar _param_" << i << ";" << endl;
						func_def << "\t\tpopVar(app_context, &_param_" << i << ");" << endl;
						func_def << "\t\tsetVariableByName(\"" << params[i] << "\", &_param_" << i << ");" << endl;
					}
					func_def << "\t}" << endl;
				}

				// Parse function body recursively into func_def so that
				// nested function definitions go to context.out_script_defs (before us)
				// while our body opcodes stay in the correct function scope.
				func_def << endl << "\t// Function body (" << code_size << " bytes)" << endl;

				char* func_body_start = action_buffer;
				char* func_body_end = action_buffer + code_size;

				// Create temporary buffer with END_OF_ACTIONS marker
				char* temp_buffer = (char*)malloc(code_size + 1);
				memcpy(temp_buffer, func_body_start, code_size);
				temp_buffer[code_size] = 0x00;

				bool prev_in_function_body = context.in_function_body;
				context.in_function_body = true;
				std::vector<LiftFrame> prev_lift_stack;
				prev_lift_stack.swap(lift_stack);
				int prev_lift_fn_kind = lift_fn_kind;
				lift_fn_kind = 1;
				std::string prev_lift_defs;
				prev_lift_defs.swap(lifted_try_defs);
				char* temp_ptr = temp_buffer;
				parseActions(context, temp_ptr, func_def);
				free(temp_buffer);
				lift_stack.swap(prev_lift_stack);
				lift_fn_kind = prev_lift_fn_kind;
				context.in_function_body = prev_in_function_body;

				action_buffer = func_body_end;

				// Default return for functions without explicit Return action
				func_def << "\tActionVar _default_ret = {0};" << endl;
				func_def << "\t_default_ret.type = ACTION_STACK_VALUE_UNDEFINED;" << endl;
				func_def << "\treturn _default_ret;" << endl;
				func_def << "}" << endl;

				// Flush the complete function definition to out_script_defs.
				// Nested function defs have already been written there by recursive calls.
				context.out_script_defs << takeLiftedTryDefs();
				lifted_try_defs.swap(prev_lift_defs);
				context.out_script_defs << func_def.str();

				// Generate runtime call to register function
				out_script << "\t// DefineFunction: " << (name_len > 0 ? func_name : "(anonymous)") << endl;
				out_script << "\tactionDefineFunction(app_context, \"" << (name_len > 0 ? func_name : "") << "\", "
						   << "(void(*)(SWFAppContext*))" << func_id << ", " << num_params << ");" << endl;

				break;
			}

			case SWF_ACTION_CALL_FUNCTION:
			{
				out_script << "\t" << "// CallFunction" << endl
						   << "\t" << "actionCallFunction(app_context, str_buffer);" << endl;
				if (context.in_function_body)
					out_script << "\t" << "if (actionBaseClipRemoved()) { ActionVar _hr = {0}; _hr.type = ACTION_STACK_VALUE_UNDEFINED; "
							   << retStmt("_hr") << " }" << endl;
				else
					out_script << "\t" << "if (actionBaseClipRemoved()) " << retStmt("") << endl;

				break;
			}

			case SWF_ACTION_CALL_METHOD:
			{
				out_script << "\t" << "// CallMethod" << endl
						   << "\t" << "actionCallMethod(app_context, str_buffer);" << endl;
				if (context.in_function_body)
					out_script << "\t" << "if (actionBaseClipRemoved()) { ActionVar _hr = {0}; _hr.type = ACTION_STACK_VALUE_UNDEFINED; "
							   << retStmt("_hr") << " }" << endl;
				else
					out_script << "\t" << "if (actionBaseClipRemoved()) " << retStmt("") << endl;

				break;
			}

				default:
				{
					fprintf(stderr, "Unimplemented action 0x%02X (length=%u)\n", code, (unsigned)length);
					out_script << "\t" << "// Unimplemented action 0x"
							   << std::hex << (int)code << std::dec
							   << " (length=" << length << ")" << endl;

					// Advance past the opcode's payload so the emit pass stays
					// aligned with the label-collection pass (which always
					// advances by length at the bottom of its loop). Without
					// this, high-bit unimplemented opcodes leak `length` bytes
					// into the parse stream; the parser then misinterprets the
					// payload as further opcodes, and any JUMP/IF the emit
					// pass invents from that garbage emits `goto label_X`
					// references to labels the collection pass never saw.
					action_buffer += length;

					break;
				}
			}
		}

		// Emit any labels that were never reached during the second pass.
		// This handles jumps into mid-instruction positions (e.g., into Push data)
		// or past END_OF_ACTIONS. Flash re-interprets bytes at the target position,
		// but our compiled code just falls through to the end of the function.
		for (const char* ptr : labels)
		{
			if (emitted_labels.count(const_cast<char*>(ptr)) == 0)
			{
				s32 off = (s32)(ptr - action_buffer_start);
				out_script << "label_" << label_prefix << to_string(off) << ": ; // unreachable label" << endl;
			}
		}

		parse_depth--;

		// Only emit string definitions and MAX_STRING_ID at the outermost level
		// (not inside recursive calls from DefineFunction/DefineFunction2/Try)
		if (parse_depth == 0)
		{
			// Flush pending string definitions at file scope
			std::string defs = pending_string_defs.str();
			if (!defs.empty())
			{
				context.out_script_defs << defs;
				pending_string_defs.str("");
				pending_string_defs.clear();
			}

			// Generate MAX_STRING_ID constant for runtime initialization
			context.out_script_defs << endl << endl
			                        << "// Maximum string ID for variable array allocation" << endl
			                        << "#define MAX_STRING_ID " << next_str_i << endl;
			context.out_script_decls << endl
			                         << "#define MAX_STRING_ID " << next_str_i << endl;
		}

		// Restore parent's constant pool for nested calls (DefineFunction2/Try/With)
		// so they don't destroy the caller's pool. But for top-level DoAction calls
		// (parse_depth == 0 after decrement), preserve the pool so that subsequent
		// frames can reference constants defined in earlier frames (cross-frame pool).
		if (parse_depth > 0)
			constant_pool = saved_pool;
	}

	void SWFAction::declareVariable(Context& context, char* var_name)
	{
		context.out_script_defs << endl << "#ifndef DEF_VAR_" << var_name << endl
								<< "#define DEF_VAR_" << var_name << endl
								<< "var " << var_name << ";" << endl
								<< "#endif";
		
		context.out_script_decls << endl << "extern var " << var_name << ";";
	}
	
	void SWFAction::declareString(Context& context, char* str)
	{
		// Check if this string was already declared (deduplication)
		auto it = string_to_id.find(str);
		if (it != string_to_id.end())
		{
			// String already exists - don't create duplicate
			return;
		}

		// New string - assign ID and declare
		string_to_id[str] = next_str_i;
		pending_string_defs << endl << "char* str_" << next_str_i << " = \"" << escape_c_string(str, context.swf_version) << "\";";
		context.out_script_decls << endl << "extern char* str_" << next_str_i << ";";
		next_str_i += 1;
	}
	
	void SWFAction::declareEmptyString(Context& context, size_t size)
	{
		pending_string_defs << endl << "char str_" << next_str_i << "[" << to_string(size) << "];";
		context.out_script_decls << endl << "extern char str_" << next_str_i << "[];";
		next_str_i += 1;
	}

	size_t SWFAction::getStringId(const char* str)
	{
		auto it = string_to_id.find(str);
		if (it != string_to_id.end())
		{
			return it->second;
		}

		// This shouldn't happen if declareString was called first
		// Return 0 for "no ID" (dynamic strings)
		return 0;
	}

	char SWFAction::actionCodeLookAhead(char* action_buffer, int lookAhead)
	{
		return action_buffer[actionCodeLookAheadIndex(action_buffer, lookAhead)];
	}
	
	size_t SWFAction::actionCodeLookAheadIndex(char* action_buffer, int lookAhead)
	{
		size_t action_buffer_i = 0;
		
		for (int i = 0; i < lookAhead; ++i)
		{
			if ((action_buffer[action_buffer_i] & 0b10000000) != 0)
			{
				action_buffer_i += 1;
				action_buffer_i += VAL(u16, &action_buffer[action_buffer_i]);
				action_buffer_i += 2;
			}
			
			else
			{
				action_buffer_i += 1;
			}
		}
		
		return action_buffer_i;
	}
};
