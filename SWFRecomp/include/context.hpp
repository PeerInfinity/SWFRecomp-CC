#pragma once

#include <fstream>
#include <cstdint>
#include <set>
#include <sstream>

using std::string;
using std::ofstream;
using std::ostream;
using std::stringstream;

namespace SWFRecomp
{
	struct Context
	{
		string swf_path;
		string output_tags_folder;
		string output_scripts_folder;

		// Multi-SWF emission (loader-arc tranche 6): see Config. Empty prefix
		// and zero base = the main movie, and every emitter's output is then
		// bit-for-bit what it was before these existed.
		string avm2_symbol_prefix;
		// Named without the avm2_ prefix its sibling carries because it is no
		// longer AVM2-only: since the stride-unification slice it also reaches
		// the TAG pipeline, through swf.cpp's charId().
		uint32_t char_id_base = 0;

		// Try-helper emission mode (Config::try_helper). At false the emitted
		// C is byte-for-bit what it was before the option existed.
		bool try_helper = false;

		// TU-split emission (Config::tu_split), bytes per body chunk. 0 = off,
		// and the emitted C is then byte-for-bit what it was before.
		uint32_t tu_split = 0;

		// Dead-payload skip (Config::skip_avm1_payload). At false the emitted
		// C is byte-for-bit what it was before the option existed; on, an AS3
		// SWF drops the AVM2-dead bitmap/sound/video byte payloads.
		bool skip_avm1_payload = false;
		// Config::child_movie — this recompile is a child movie of another
		// SWF. Only the dead-payload skip reads it (see SWF::dropPayload).
		bool child_movie = false;

		// tag_main is buffered in memory (stringstream) rather than written
		// directly to disk so the per-frame init prologue placeholder can
		// be replaced once each frame's DoInitAction / ImportAssets calls
		// are known. recompile() flushes the buffer to tagMain.c at the end
		// of parseAllTags.
		std::stringstream tag_main;
		ofstream constants;
		ofstream constants_header;
		ofstream out_script_header;
		ofstream out_script_defs;
		ofstream out_script_decls;
		ofstream out_draws;
		ofstream out_draws_header;

		// Track if we're inside a DefineFunction2 (for local register handling)
		bool inside_function2;

		// RegisterCount of the current DefineFunction2 (registers >= this bleed through to caller)
		int function2_register_count;

		// Track if we're inside any function body (for halt check return type)
		bool in_function_body;

		// SWF version (needed for string encoding: SWF<6 uses Latin-1/Win-1252)
		uint8_t swf_version;

		// Char IDs of DefineShape / DefineMorphShape definitions seen so far.
		std::set<uint16_t> shape_char_ids;

		Context() : inside_function2(false), function2_register_count(0), in_function_body(false), swf_version(0) {}
	};
};