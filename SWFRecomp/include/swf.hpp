#pragma once

#include <fstream>
#include <sstream>
#include <streambuf>
#include <string>
#include <set>
#include <map>
#include <unordered_map>
#include <vector>

#include <common.h>
#include <tag.hpp>
#include <action.hpp>
#include <abc/abc_timeline.hpp>

namespace SWFRecomp
{
	namespace abc
	{
		class AbcEmitter;
	}

	// Sink for byte payloads the chosen emission mode is going to drop
	// (Config::skip_avm1_payload). Writes are discarded without allocating, so
	// an AS3 SWF's 84 MB of bitmap hex never exists in the recompiler either.
	class NullStreamBuf : public std::streambuf
	{
	public:
		int overflow(int c) override { return c; }
		std::streamsize xsputn(const char*, std::streamsize n) override { return n; }
	};

	struct RECT
	{
		u8 nbits;
		s32 xmin;
		s32 xmax;
		s32 ymin;
		s32 ymax;
	};
	
	struct MATRIX
	{
		float scale_x;
		float scale_y;
		float rotateskew_0;
		float rotateskew_1;
		s32 translate_x;
		s32 translate_y;
	};
	
	struct Vertex
	{
		s32 x;
		s32 y;
		s32 morph_index = -1;
		// Sub-twip remainder of the unquantized position, in 1/16384 twip
		// (same y-up frame as x/y): exact = x + fx_frac/16384. Nonzero only
		// where a vertex is computed rather than read from the SWF (the Levien
		// curve flattener, the stroke builders, libtess2 fill output); x/y stay
		// the integer copy the fill graph keys on. Strokes and fills are emitted
		// from the exact value, the way lyon tessellates Ruffle's f32 path.
		// Two s16 keep sizeof(Vertex) at 16: heavy_tesselation's path graph
		// already peaks near the recompiler's 4 GB address-space cap.
		s16 fx_frac = 0;
		s16 fy_frac = 0;
	};
	
	static_assert(sizeof(Vertex) == 16,
	              "Vertex must stay 16 bytes: a 24-byte Vertex pushes "
	              "heavy_tesselation's recompile past verify_output.py's "
	              "4 GB ulimit -v (std::bad_alloc, the shape silently blanks)");
	
	struct Tri
	{
		Vertex verts[3];
	};
	
	struct Node;
	
	struct Path
	{
		std::vector<Vertex> verts;
		u32 fill_style_list;
		u32 line_style_list;
		u32 fill_styles[2];
		u32 line_style;
		bool self_closed;
		bool backward;
		// This path's edges in path_data: [path_entry, path_entry_end).
		size_t path_entry = 0;
		size_t path_entry_end = 0;
		Node* front;
		Node* back;
	};
	
	struct Node
	{
		Path* path;
		std::vector<Node*> neighbors;
		bool used;
	};
	
	struct Shape
	{
		std::vector<Vertex> verts;
		std::vector<Shape*> holes;
		Vertex min;
		Vertex max;
		bool got_min_max;
		u32 fill_style_list;
		u32 inner_fill;
		u32 nesting_depth;
		bool fill_right;
		bool closed;
		bool hole;
		bool invalid;
	};
	
	struct GradientRecord
	{
		u8 ratio;
		u8 r;
		u8 g;
		u8 b;
		u8 a;
	};
	
	struct Gradient
	{
		u8 spread_mode;
		u8 interpolation_mode;
		u8 num_grads;
		GradientRecord records[15];
	};
	
	enum FillType
	{
		FILL_SOLID = 0x00,
		FILL_GRAD_LINEAR = 0x10,
		FILL_GRAD_RADIAL = 0x12,
		FILL_GRAD_FOCAL = 0x13,
		FILL_BITMAP_REPEAT = 0x40,
		FILL_BITMAP_CLIPPED = 0x41,
		FILL_BITMAP_REPEAT_NONSMOOTH = 0x42,
		FILL_BITMAP_CLIPPED_NONSMOOTH = 0x43,
	};
	
	struct FillStyle
	{
		u8 type;
		size_t index;
		// Morph (DefineMorphShape) solid fills: index into morph_end_color_data
		// for this fill's END colour (parallels `index` into color_data for the
		// START colour). 0 for non-morph fills.
		size_t morph_end_index = 0;
		size_t morph_paint = 0;   // its record in morph_paint_data
		u8 r;
		u8 g;
		u8 b;
		u8 a;
		Gradient gradient;
	};
	
	struct LineStyle
	{
		u16 width;
		u16 end_width = 0; // morph end width (0 for non-morph)
		size_t index;
		u8 r;
		u8 g;
		u8 b;
		u8 a;
		// LINESTYLE2 HasFillFlag: the stroke is painted with a full FILLSTYLE,
		// not an RGBA. For a gradient FILLSTYLE the r/g/b/a above are never
		// populated (they stay {0,0,0,0} = transparent black), so the stroke
		// has to carry the gradient's (or bitmap's) own style type + texture/matrix index.
		// fill_type == 0 means "plain colour stroke" (the pre-existing path).
		u8 fill_type = 0;
		u8 fill_spread_mode = 0;
		u8 fill_interp = 0;      // gradient interpolation_mode (1 = linearRGB)
		size_t fill_index = 0;
		// LINESTYLE2 (DefineShape4) cap/join styles, SWF spec codes:
		//   cap  0 = round, 1 = none (butt), 2 = square
		//   join 0 = round, 1 = bevel,       2 = miter (+ MiterLimitFactor)
		// Shape1/2/3 and MORPHLINESTYLE1 carry no such record at all, so these
		// defaults keep every pre-v4 stroke on the historical round geometry.
		u8 start_cap = 0;
		u8 end_cap = 0;
		u8 line_join = 0;
		double miter_limit = 3.0;
		// LINESTYLE2 PixelHintingFlag (bit 0), NoHScaleFlag (bit 1),
		// NoVScaleFlag (bit 2). Read by the runtime's device-space stroke
		// pass (stroke_run_flags; s28 n-stroke-snap). 0 before DefineShape4.
		u8 scale_flags = 0;
		size_t morph_paint = 0;   // morph strokes: record in morph_paint_data
	};
	
	class SWFHeader
	{
	public:
		u8 compression;
		u8 w;  // If not 'W', invalid SWF
		u8 s;  // If not 'S', invalid SWF
		
		u8 version;
		u32 file_length;
		RECT frame_size;
		u16 framerate;
		u16 frame_count;
		
		SWFHeader();
		SWFHeader(char* swf_buffer);
		
		void loadOtherData(char*& swf_buffer);
	};
	
	class SWF
	{
	public:
		SWFHeader header;
		char* swf_buffer;
		size_t swf_buffer_len = 0;
		char* cur_pos;
		// First RECORDHEADER after the SWF header (AVM2 timeline pass).
		char* tags_start = nullptr;
		size_t num_finished_tags;
		size_t next_frame_i;
		bool another_frame;
		size_t next_script_i;
		size_t last_queued_script;

		std::stringstream tag_init;
		std::stringstream tag_init_scripts;  // DoInitAction calls (emitted after initVarArray)

		// Per-frame init prologue buffer: top-level DoInitAction /
		// ImportAssets calls accumulated for the current frame, replacing a
		// placeholder marker at frame open. This places them at the top of
		// frame_N's body (before that frame's PlaceObject*/RemoveObject*/
		// DoAction emissions), matching Ruffle's preload pass timing.
		// See SWFRecomp-CC-history:ruffle-tests/tests/swfs/from_gnash/_investigation/complete/DOINITACTION_PER_FRAME_PROLOGUE_PLAN.md.
		std::stringstream current_frame_init_actions;
		size_t current_frame_marker_id = 0;
		bool frame_init_emitted = false;

		std::stringstream shape_data;
		size_t current_tri;
		std::stringstream transform_data;
		size_t current_transform;
		std::stringstream color_data;
		size_t current_color;
		// The matrices of the gradient fills, one per ramp of gradient_data and with
		// its index: the shader reads both with it. The bitmap fills' matrices are
		// numbered apart and come after them in uninv_mat_data. How many gradients
		// there are is known at the end only, so putStyleIndex() notes where a bitmap
		// style word stands in shape_data, and shapeRows() adds that number.
		std::stringstream uninv_mat_data;
		std::stringstream bitmap_mat_data;
		size_t current_bitmap_mat = 0;
		std::vector<size_t> bitmap_style_at;
		std::stringstream gradient_data;
		size_t current_gradient;
		std::stringstream bitmap_data;
		size_t current_bitmap_pixel;
		size_t current_bitmap;
		std::stringstream glyph_data;
		size_t current_glyph;
		// s31 w1-lowq-pixels: Flash's LOW rasteriser flattens a glyph's curves
		// coarsely: a quadratic whose largest deviation from its chord is d
		// device px becomes ceil(d / 0.5) equal-parameter lines (fit on FP32).
		// Per glyph: D = its largest d in em units (float bits), then for every
		// tier r of GLYPH_LOW_TIER a tessellation {shape offset, size} with
		// ceil(d / (D / r)) lines per curve (r = 1: every curve is its chord).
		// The runtime takes the first tier fine enough at the drawn size.
		// glyph_low_tol: D / r of the pass interpretShape is on, < 0 = the
		// normal flattening.
		static constexpr u32 GLYPH_LOW_TIERS = 4;
		static constexpr float GLYPH_LOW_TIER[GLYPH_LOW_TIERS] = { 1.0f, 2.0f, 4.0f, 8.0f };
		std::stringstream glyph_low_data;
		float glyph_low_tol = -1.0f;
		// s31 w3-low-residues: each glyph's raw outline ({5, x, y} moveTo,
		// {2, ..} lineTo, {3, ..} control, {4, ..} anchor) for the LOW scan
		// (render_webgpu.c lowq_scan), and its {start, count} per glyph.
		std::stringstream glyph_path_data;
		std::stringstream glyph_path_index;
		size_t current_glyph_path = 0;
		float glyph_max_dev = 0.0f;
		std::stringstream text_data;
		std::stringstream text_char_codes;  // parallel to text_data: Unicode code point per glyph
		size_t current_text;
		std::vector<std::pair<u16, u32>> text_glyph_entries;  // (font_id, glyph_index) for deferred char code lookup
		std::stringstream cxform_data;
		size_t current_cxform;

		std::stringstream path_data;  // vector path data for hit testing (fills + strokes)
		size_t current_path_entry;

		// Timeline stroke runs for the runtime's device-scale minimum width
		// (render_webgpu.c hairline_*): one {vert_start, vert_count,
		// centre_start, width_twips, emitted_width_twips} row per drawLines
		// call of a plain DefineShape, plus the centreline point of every
		// stroke vertex in that run.
		std::stringstream stroke_run_data;
		std::stringstream stroke_centre_data;
		// Per stroke run: LineStyle::scale_flags. Per centre vertex: bit 0 =
		// its path vertex ends a VERTICAL segment (x snappable), bit 1 = a
		// HORIZONTAL one (y snappable). See render_webgpu.c stroke_snap.
		std::stringstream stroke_run_flags;
		std::stringstream stroke_snap_data;
		size_t current_stroke_run = 0;
		// Timeline fill runs {vert_start, vert_count, path_start, path_count,
		// layer << 16 | fill index, nonzero winding}: which path_data edges
		// bound each tessellated fill. The runtime scan-converts the raw
		// path instead of drawing the triangles (render_webgpu.c, lowq_scan, hqs_*).
		std::stringstream fill_run_data;
		size_t current_fill_run = 0;
		// Per stroke run {path_start, path_count, x, y (float bits of the start
		// point), cap / join codes}: the raw centreline for the same pass.
		std::stringstream stroke_path_data;
		size_t current_stroke_centre = 0;

		// Morph shapes for the scan (render_webgpu.c morph_scan_*). One run per
		// fill and per line style that has edges, fills first, in drawing order:
		// {the character's first vertex, one vertex of the run or ~0, path_start,
		// path_count, stroke << 31 | nonzero << 30 | style id, paint, bitmap slot
		// or start width | end width << 16, cap / join codes as in
		// stroke_path_data, LineStyle::scale_flags | a stroke's bitmap slot << 16}. `paint` indexes
		// morph_paint_data (SWF::morphPaint*), which has both ends of each colour,
		// gradient and matrix.
		std::stringstream morph_run_data;
		size_t current_morph_run = 0;
		std::vector<s32> morph_paint_data;

		std::stringstream morph_end_shape_data;
		size_t current_morph_end_vertex;
		std::stringstream morph_end_color_data;
		size_t current_morph_end_color;

		std::stringstream sound_data;
		size_t current_sound_byte;
		size_t current_sound_id;
		bool has_streaming_sound;

		// DefineVideoStream + VideoFrame embedded video. Encoded payload bytes
		// concatenated across all VideoFrame tags in the SWF; each tagVideoFrame
		// emission references a (offset, length) slice.
		std::stringstream video_data;
		size_t current_video_byte;

		std::stringstream sprite_definitions;
		std::stringstream sprite_forward_decls;
		// Accumulates SpriteFrameScriptEntry initializers — one per
		// sprite-DoAction-script emission. Phase A of GOTO_FIFO_UNIFICATION
		// incremental plan: side table feeding actionGetSpriteFrameScript().
		// Dead until later phases consume it.
		std::stringstream sprite_frame_scripts_table;
		size_t sprite_frame_scripts_count = 0;

		u8* jpeg_tables;
		size_t jpeg_tables_size;
		
		std::unordered_map<u16, size_t> char_id_to_bitmap_id;
		std::vector<Vertex> bitmap_sizes;

		// Static descriptor per static-bitmap slot: {byte offset into
		// bitmap_data, byte size, width, height}, flat, 4 entries per slot and
		// indexed by the same `current_bitmap` the fill styles bake. Emitted as
		// `bitmap_descs` in draws.c.
		//
		// Its reader is the multi-SWF render slice: a LOADED CHILD's bitmaps
		// are pre-declared into the renderer's size-class pools before the
		// root's tagInit finalizes them, because the child's own defineBitmap
		// call does not run until loadMovie -- long after the pools are latched.
		// A slot whose bitmap carried no payload stays {0,0,0,0} and is skipped.
		std::vector<size_t> bitmap_descs;

		void recordBitmapDesc(size_t slot, size_t offset, size_t size,
		                      size_t width, size_t height)
		{
			if (bitmap_descs.size() < 4 * (slot + 1))
				bitmap_descs.resize(4 * (slot + 1), 0);
			bitmap_descs[4*slot + 0] = offset;
			bitmap_descs[4*slot + 1] = size;
			bitmap_descs[4*slot + 2] = width;
			bitmap_descs[4*slot + 3] = height;
		}

		// --- Embedded video (DefineVideoStream / VideoFrame) ---------------
		//
		// SWF character id 0 is a legal id for a Define* tag, but the runtime
		// display list uses `char_id == 0` as its "this depth is empty"
		// sentinel (188 read sites across tag.c / tag_stubs.c / action.c /
		// avm2_display.c). A PlaceObject2 carrying HasCharacter with
		// CharacterId 0 therefore populates a depth that every render walk
		// then skips, and the object never draws.
		//
		// A corpus-wide scan (all 4949 SWFs, every Define* family plus every
		// PlaceObject{,2,3} with HasCharacter) found character id 0 used in
		// exactly 5 files, all of them DefineVideoStream-based video tests.
		// So instead of reworking the runtime sentinel we give character id 0
		// a synthetic non-zero runtime id, decided here and applied at the
		// three places the id travels (DefineVideoStream, VideoFrame stream
		// id, PlaceObject character id). Every other SWF in the corpus is
		// bit-for-bit unaffected because `video_zero_alias` stays 0.
		//
		// The alias must stay small: several runtime walks index
		// `dictionary[obj->char_id]` unconditionally, so an id outside the
		// dictionary capacity would be an OOB read rather than a blank frame.
		// tagDefineVideoStream ENSURE_SIZEs the dictionary to cover it.
		static const u16 VIDEO_ZERO_ALIAS = 0x4000;
		u16 video_zero_alias = 0;   // 0 = no DefineVideoStream used id 0

		// Largest declared DefineVideoStream dimensions in this SWF (0 if the
		// movie has no embedded video). Emitted as VIDEO_HIGHEST_W/H so the
		// runtime can raise dynamic_bitmap_max_{w,h} for video frames WITHOUT
		// raising it corpus-wide (that value feeds the bitmap texture array's
		// padded dimensions, which the shader's UV normalisation divides by).
		size_t video_highest_w = 0;
		size_t video_highest_h = 0;

		std::unordered_map<u16, float> font_em_square;  // font_id → EM square size
		std::unordered_map<u16, std::vector<u16>> font_code_tables;  // font_id → code table (index=glyph, value=char code)
		// Per-glyph advance widths. The DefineFont2/3 layout advance is an
		// UNSIGNED 16-bit value (Ruffle `swf/src/read.rs` `Glyph::advance: u16`),
		// so a 33000-twip advance must survive as 33000, not −32536. Stored as
		// s32 so the widened range fits and the "no advance" sentinel (−1)
		// used by the runtime lookups stays out of band.
		std::unordered_map<u16, std::vector<s32>> font_advance_tables;  // font_id → per-glyph advance widths
		std::unordered_map<u16, size_t> font_glyph_bases;  // font_id → base index in global glyph_data
		std::unordered_map<u16, std::string> font_names;  // font_id → font name string
		std::unordered_map<u16, bool> font_bold_flags;    // font_id → bold flag
		std::unordered_map<u16, bool> font_italic_flags;  // font_id → italic flag
		std::unordered_map<u16, bool> font_smalltext_flags;  // font_id → DefineFont2/3 SmallText (0x20)
		std::unordered_map<u16, s16> font_ascent;         // font_id → ascent (EM units)
		std::unordered_map<u16, s16> font_descent;        // font_id → descent (EM units)
		std::unordered_map<u16, s16> font_leading;        // font_id → leading (EM units)

		// Frame label storage: label name -> frame number
		std::unordered_map<std::string, size_t> frame_labels;

		// Character IDs that have been registered by a Define* tag encountered so
		// far in tag-stream order. PlaceObject{,2,3} that references a char_id NOT
		// yet in this set is treated as a failed placement (matches Flash, where
		// the character dictionary is built sequentially as tags are processed).
		// Currently tracks DefineSprite only — that is the case our fuzz suite
		// exercises and other character types either follow a different runtime
		// registration path or do not appear before a referencing Place tag in
		// our test corpus. See `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md`.
		std::set<u16> defined_chars;
		std::set<u16> taken_ids;   // of every definition tag so far (interpretTag)

		// A character of a button's hit area, under its matrix in button space.
		struct HitPiece { u16 char_id; u16 ratio; MATRIX matrix; };
		// Frame 1 of every DefineSprite so far, by depth (expandHitRecord).
		std::map<u16, std::map<u16, HitPiece>> hit_sprite_frames;
		static MATRIX identityMatrix();
		void expandHitRecord(const HitPiece& rec, std::vector<HitPiece>& out, int depth);

		// Cross-DoAction backward-jump support: maps the absolute SWF address of
		// each DoAction body's first byte to the script function name we emitted
		// for that DoAction. Consulted by parseActions when a JUMP/IF target
		// would otherwise be `return;` (negative target_offset crossing the
		// current DoAction's body) — see action.cpp JUMP/IF handlers for the
		// corresponding `script_N(); return;` emission. Populated as each
		// DoAction is recompiled, so DoAction k can target any earlier
		// DoAction j (j < k).
		std::map<char*, std::string> doaction_script_map;

		SWFAction action;

		SWFTag RGB;
		SWFTag RGBA;
		bool shape_has_alpha;
		bool shape_is_v4;
		bool shape_is_morph2;
		bool shape_uses_nonzero_winding;
		bool use_network;
		// FileAttributes AS3 bit: the SWF's code is AVM2 (DoABC tags).
		bool is_as3;
		// Dead-payload skip (Context::skip_avm1_payload, assessment §2.2).
		// `payloadSink` routes bitmap/sound/video bytes to the bit bucket for
		// an AS3 SWF when the option is on, and the emission sites that would
		// reference those arrays (defineBitmap / tagDefineSound /
		// tagSoundStreamBlock / tagVideoFrame / finalizeBitmaps) are skipped
		// with it. `avm1_payload_kept` latches the moment one of those sites
		// DOES emit: a SWF whose FileAttributes tag arrived after its first
		// payload tag (not legal for SWF 8+, but nothing enforces it here)
		// then falls back to full emission rather than emitting calls whose
		// backing bytes are gone.
		NullStreamBuf null_payload_buf;
		std::ostream null_payload_stream;
		bool skip_avm1_payload = false;
		bool avm1_payload_kept = false;
		// True when this recompile is a CHILD movie (Context::child_movie, or
		// either multi-SWF emission key being non-default — a main movie sets
		// neither). See isChildRecompile()'s use below.
		bool child_movie = false;
		// A child movie NEVER drops its payload, whatever the option says.
		// `is_as3` is the SWF's own VM, not a statement about whether its
		// tagInit runs: the AVM1 loader calls a loaded child's init_func
		// (`entry->init_func`, five sites in actionmodern/action.c), so an AS3
		// child of an AVM1 parent needs its AVM1-side bitmap/sound dictionary
		// even though its own code is AVM2 — and in that configuration the
		// AVM2 copies of those bytes are not even linked (an AVM1 parent's
		// build compiles no RecompiledABC for its children). Locked by
		// regression/avm1_parent_as3_child_payload, which fails without this.
		// Cost: a child keeps its payload bytes. Children are rare and small
		// (one AS3 child in the whole Ruffle corpus carries one), and the
		// mode's win is a root-movie win — the page recompiles one SWF.
		bool isChildRecompile() const
		{
			return child_movie || !abc_symbol_prefix.empty() || abc_char_id_base != 0;
		}
		bool dropPayload() const
		{
			return skip_avm1_payload && is_as3 && !isChildRecompile();
		}
		std::ostream& payloadSink(std::stringstream& real)
		{
			if (dropPayload()) return null_payload_stream;
			avm1_payload_kept = true;
			return real;
		}
		// True when this site should emit its reference into one of those
		// arrays (and latch that the payload is being kept).
		bool emitPayloadRef()
		{
			if (dropPayload()) return false;
			avm1_payload_kept = true;
			return true;
		}
		// SymbolClass (tag 76) bindings: (char_id, AS3 class name).
		// Consumed by the AVM2 emitter's finalize (abc_registry.c).
		std::vector<std::pair<u16, std::string>> symbol_class_bindings;
		// 0-based frame index each SymbolClass row above lives in (parallel to
		// symbol_class_bindings). Ruffle resolves a frame's SymbolClass rows
		// when that frame FIRST executes, not at load
		// (movie_clip.rs::run_abc_and_symbol_tags).
		std::vector<u32> symbol_class_frames;
		// Per emitted ABC tag: {0-based frame index, LAZY_INITIALIZE bit}.
		// Parallel to avm2_generated_abc_files[].
		std::vector<std::pair<u32, u8>> abc_tag_frames;
		// AVM2 C emitter (RecompiledABC/), created on the first DoABC tag.
		// finalizeAbcEmit() writes the registry after all tags are parsed
		// (called from recompile()).
		abc::AbcEmitter* abc_emitter;
		// Multi-SWF emission keys (loader-arc tranche 6), copied from the
		// Context in the constructor. Empty/zero for the main movie.
		std::string abc_symbol_prefix;
		u32 abc_char_id_base = 0;
		// Per-DefineShape geometry (char_id -> shape_data vertex range),
		// recorded during interpretShape's tessellation pass and handed to the
		// AVM2 timeline emitter (finalizeAbcEmit) so the AVM2 render walk can
		// dispatch renderer_draw_shape. Populated for every SWF but only
		// consumed for AS3 output. See abc::Avm2ShapeGeomRec.
		std::vector<abc::Avm2ShapeGeomRec> avm2_shape_geom;

		SWF();
		SWF(Context& context);

		void finalizeAbcEmit();
		// Emits one script function per pending jump out of a DoAction body
		// (SWFAction::OutOfBodyJump), until none is left.
		void emitOutOfBodyJumps(Context& context, SWFAction& action,
		                        std::map<char*, std::string>& script_map);
		
		void parseMatrix(MATRIX& matrix_out);
		void parseAllTags(Context& context);
		void interpretTag(Context& context, SWFTag& tag);
		// Per-frame init prologue helpers. writeFrameInitMarker emits a
		// unique placeholder into context.tag_main at the top of the
		// current frame body. flushFrameInitPrologue replaces that
		// placeholder with the accumulated DoInitAction / ImportAssets
		// calls (from current_frame_init_actions), then resets the buffer.
		void writeFrameInitMarker(Context& context);
		void flushFrameInitPrologue(Context& context);
		void recompileMatrix(MATRIX matrix, std::stringstream& out);
		void recompileGradientMatrix(MATRIX matrix, std::stringstream& out);
		void putStyleIndex(u8 fill_type, u32 index);
		std::string shapeRows();
		FillStyle* parseFillStyles(u16 fill_style_count);
		FillStyle* parseMorphFillStyles(u16 fill_style_count);
		static s32 morphPaintColor(u8 r, u8 g, u8 b, u8 a);
		void morphPaintMatrix(const MATRIX& m);
		LineStyle* parseLineStyles(u16 line_style_count);
		LineStyle* parseMorphLineStyles(u16 line_style_count);
		LineStyle* parseLineStyles2(u16 line_style_count);
		void interpretShape(Context& context, SWFTag& shape_tag);
		bool isInShape(const Vertex& v, const Shape* shape);
		void addCurvedEdge(Path* path, Vertex current, Vertex control, Vertex anchor, u32 passes, s32* morph_counter = nullptr);
		void processShape(Shape& shape, u32* fill_styles);
		void constructEdges(std::vector<Path>& paths, std::vector<Node>& nodes);
		void johnson(std::vector<Node>& nodes, std::vector<Path>& path_stack, std::unordered_map<Node*, bool>& blocked, std::unordered_map<Node*, std::vector<Node*>>& blocked_map, std::vector<std::vector<Path>>& closed_paths, size_t max_iterations = 100000, size_t max_cycles = 8000);
		void fillShape(Shape& shape, std::vector<Tri>& tris);
		// seam_owner (s29 n-seam-caps): non-null = emit a closed path's seam as
		// two caps (round caps + round joins only) and tag each output tri: 0,
		// 1 = edge 0's seam end (its quad / start cap), 2 = the last edge's.
		bool drawLinesLyon(const Path& path, const LineStyle& style, std::vector<Tri>& tris,
		                   double offset_scale, std::vector<u8>* seam_owner = nullptr);
		void drawLines(const Path& path, const LineStyle& style, std::vector<Tri>& tris,
		               double offset_scale = 1.0, std::vector<u8>* seam_owner = nullptr);
	};
};