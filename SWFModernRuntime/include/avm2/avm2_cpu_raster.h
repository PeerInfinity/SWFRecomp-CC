#ifndef AVM2_CPU_RASTER_H
#define AVM2_CPU_RASTER_H

#include <stdint.h>

// AVM2 CPU shape rasterizer (T5). Dawn-free triangle rasterizer for the
// headless AVM2 render path (AVM2_CPU_DUMP) and BitmapData.draw() of a shape
// source. Composites a resident, pre-tessellated timeline-shape vertex range
// (shape_data[vert_offset .. vert_offset+vert_count)) into a premultiplied-ARGB
// target, mirroring the WGSL fragment shader (render_webgpu.c) so the CPU output
// is identical to the GPU/Dawn sink — hence to Ruffle (which the GPU path is
// already pixel-matched against).
//
// `w*` are the node's world matrix (shape-local twips -> target twips); the
// raster divides by 20 to reach device pixels, the same convention
// avm2_cpu_composite_bitmap uses (1 px = 20 twips, pixel centres at +0.5).
// `node_alpha` (0..1) is the concatenated display-tree alpha. `transparent` is
// the target BitmapData's transparency flag (kept for the store representation;
// blending itself always uses the true source alpha).
//
// Fill classes this tranche: solid (0x00), strokes (packed 0x80000000 -> low
// byte 0x00 -> solid via colour index), and gradients (0x10 linear / 0x12
// radial / 0x13 focal, pad/reflect/repeat), bitmap fills (0x40-0x43: style id
// = low 16 bits, fill matrix = uninv_mat_data[high 16 bits]; texels from
// ng_getBitmapByIndex, else (AVM2) avm2_cpu_raster_embedded_rgba). Masks
// (clip_depth, T7) are skipped.
// 4x-sample anti-aliasing for the shape / tris / morph entry points below.
// Off by default; BitmapData.draw() turns it on around its source walk, at every
// quality but LOW (avm2/bitmapdata_opaque, avm2/blend_scroll).
// 0 = LOW, 1 = HIGH, 2 = MEDIUM (2 x 2 samples where the scan paints, else as HIGH).
// Returns the previous setting.
int avm2_cpu_raster_set_aa(int on);

// The translation (px) of a draw() matrix as Flash Player 32 takes it: cut toward zero to
// the grid of the quality, a px at LOW, 1/2 at MEDIUM, 1/4 at HIGH. Everything drawn moves
// with it, paint too (regression/avm*_draw_text; avm2_gradient_focal_steps: 0.9 and -0.9 are 0).
double avm2_cpu_raster_cut(double px);
// What the scroll of a scrollRect adds to the place (px) of a clip's content above LOW, as
// on the stage (tag.c tag_scroll_offset_twips): rounded to the grid of the quality, then
// taken up to a whole px (FP32, regression/avm{1,2}_draw_scrollrect*).
double avm2_cpu_raster_scroll(double px);
// 1 = what Flash does in AVM1's draw() only: the scan steps edges in 16.16, and a colour is
// premultiplied as c * (a + 1) >> 8. Reset it after the draw.
void avm2_cpu_raster_set_avm1(int on);

// Flash scan-converts paths, it does not rasterise triangles (render_webgpu.c
// lowq_scan, draw_scan_*), in graded graphics builds at every quality. The path the next
// avm2_cpu_raster_tris call holds, arguments as renderer_lowq_*_path
// (decl_twips < 0 = a fill). A no-op without graphics.
void avm2_cpu_raster_lowq_path(const float (*path)[3], unsigned n, int nonzero,
                               double decl_twips, unsigned flags, unsigned style);

// Between (1) and (0) the avm2_cpu_raster_tris calls are the paths of one object:
// a HIGH draw() averages their colours together. A no-op without the scan.
void avm2_cpu_raster_group(int open);
// Inside a crop (avm2_cpu_raster_crop_begin) every such path waits for the next, whatever
// object it is of. This paints what waits: before the pixels are used in another way.
void avm2_cpu_raster_sync(void);

// draw() of text: one run of glyphs in the renderer's format (render_webgpu.c
// lowq_scan_glyphs), painted with the straight colour argb at the quality of
// avm2_cpu_raster_set_aa. w = path space -> target twips; clip = target px
// {x0, y0, x1, y1}, or NULL. 0 = not painted: no renderer, or no scan. Call
// avm2_cpu_raster_group(0) after the last run of a text object.
int avm2_cpu_raster_glyphs(uint32_t* buf, int W, int H, const float (*path)[3], uint32_t n,
                           uint32_t argb, const double w[6], const int clip[4]);

// Radial ramps as Flash Player for Windows reads them, whose recordings the AVM1 goldens
// are: gradient_radial_entry (gradient_ramp.h). Off, as the Linux player does.
void avm2_cpu_raster_set_radial_cut(int on);

// The clip of a field drawn at w: `field` = {x0, y0, x1, y1} in its own twips. Upright,
// it is the whole px box: at LOW the px whose centre is inside, at HIGH all it touches
// (render_webgpu_high_text_clip). 1 = turned: box is the whole target, and the glyphs
// are painted into a clear layer that avm2_cpu_raster_text_layer puts onto buf, px by px.
int avm2_cpu_raster_text_box(const double w[6], const double field[4], int W, int H, int box[4]);
void avm2_cpu_raster_text_layer(uint32_t* buf, const uint32_t* layer, int W, int H, const double w[6], const double field[4]);

// AVM2 builds only (defined under SWF_AVM2): embedded bitmap `i` as straight
// RGBA (inflated once and cached); NULL if absent or undecodable.
const uint8_t* avm2_cpu_raster_embedded_rgba(uint32_t i, uint32_t* out_w, uint32_t* out_h);

void avm2_cpu_raster_shape(uint32_t* buf, int W, int H, int transparent,
                           uint32_t vert_offset, uint32_t vert_count,
                           double wa, double wb, double wc, double wd,
                           double wtx, double wty, double node_alpha);

// T4 Part B — fill descriptor for runtime (flash.display.Graphics) triangles.
// kind: 1 solid, 2 gradient. Solid uses r/g/b/a (straight 0..1). Gradient uses
// grad_type (0x10/0x12/0x13), spread (0/1/2), interp (0 rgb / 1 linearRGB),
// focal, a 256*4 RGBA8 `ramp`, and `inv2d` (the normalized inverse 2D affine
// mapping shape-local twips -> UV[0,1], as render_webgpu.c's dynamic path does).
typedef struct
{
	int kind;
	float r, g, b, a;
	unsigned char grad_type, spread, interp;
	float focal;
	const unsigned char* ramp;   // 256*4
	double inv2d[6];             // a,b,c,d,tx,ty
} Avm2GfxFill;

// Rasterize an explicit runtime triangle list (`xy_twips`, shape-local twips,
// vert_count % 3 == 0) into a premultiplied-ARGB target under the node world
// matrix (shape-local twips -> target twips; /20 -> device px) + concatenated
// alpha, shaded per `fill`. Mirrors avm2_cpu_raster_shape but for script-built
// geometry (no static shape_data range).
void avm2_cpu_raster_tris(uint32_t* buf, int W, int H, int transparent,
                          const float* xy_twips, uint32_t vert_count,
                          const Avm2GfxFill* fill,
                          double wa, double wb, double wc, double wd,
                          double wtx, double wty, double node_alpha);

// T6 — rasterize a DefineMorphShape at placement `ratio` (0..1): per-vertex
// lerp of the START vertex range (shape_data[vert_offset..]) with its paired
// END range (morph_end_shape_data[morph_end_offset..]), and per-triangle lerp
// of the solid fill colour. Solid fills only (gradient/stroke morph deferred).
void avm2_cpu_raster_morph(uint32_t* buf, int W, int H, int transparent,
                           uint32_t vert_offset, uint32_t vert_count,
                           uint32_t morph_end_offset, double ratio,
                           double wa, double wb, double wc, double wd,
                           double wtx, double wty, double node_alpha);

// Native TEXT/EDITTEXT — composite a timeline-placed TextField's laid-out glyphs
// (avm2_edittext_collect_glyphs -> flattened outlines, non-zero winding scanline)
// into a premultiplied-ARGB target under the node world matrix (`w*`: field-local
// TWIPS -> target TWIPS; /20 -> device px) + concatenated `node_alpha`. Impl lives
// in avm2_bitmap.c (needs the glyph rasterizer + cxform/blend helpers); this is the
// walk-facing entry (identity cxform, normal blend). Device-font (no outlines) and
// GPU-side x-clip are skipped (see avm2-native-text-render-plan.md).
typedef struct Avm2Context Avm2Context;
typedef struct Avm2Object Avm2Object;
void avm2_cpu_raster_text(uint32_t* buf, int W, int H, int transparent,
                          Avm2Context* ctx, Avm2Object* tf_obj,
                          double wa, double wb, double wc, double wd,
                          double wtx, double wty, double node_alpha);

// Native static TEXT (DefineText/2 -> StaticText) — walk-facing twin of
// avm2_cpu_raster_text, sharing the same glyph-scanline core. Sources placements
// from the node's resolved ext->statictext (avm2_generated_static_glyphs) rather
// than the EditText layout engine. Unclipped; identity cxform, normal blend.
void avm2_cpu_raster_statictext(uint32_t* buf, int W, int H, int transparent,
                                Avm2Context* ctx, Avm2Object* obj,
                                double wa, double wb, double wc, double wd,
                                double wtx, double wty, double node_alpha);

// s27 w2-draw-cx-text: a TextField's background + border for BitmapData.draw()
// (AVM2 avm2_bitmap.c and AVM1 action.c share it). The matrix maps field-local
// PIXELS -> target PIXELS; (x, y, w, h) is the box in field-local pixels.
// Composited source-over into a premultiplied-ARGB target with `node_alpha`.
// Flash Player 32 measured (s27 w1 oracles avm1_bitmapdata_draw_edittext /
// avm2_bitmapdata_draw_edittext_box): in draw() neither the draw()
// colorTransform nor any ancestor's / the field's own colour transform tints
// the box, so callers pass the field's raw colours.
void avm2_cpu_raster_textbox(uint32_t* buf, int W, int H, int transparent,
                             double ma, double mb, double mc, double md,
                             double mtx, double mty,
                             double x, double y, double w, double h,
                             int has_bg, uint32_t bg_rgb,
                             int has_border, uint32_t border_rgb,
                             double node_alpha);

// A scrollRect inside draw(): what is painted between begin and end stays only within the
// rect (0, 0)-(w, h) twips under m (its space -> target twips), scanned like a fill at the
// quality of avm2_cpu_raster_set_aa. FP32: regression/avm1_draw_scrollrect. 0 = no memory;
// then there is nothing to end.
typedef struct { uint32_t* keep; uint32_t* cover; } CpuRasterCrop;
int avm2_cpu_raster_crop_begin(CpuRasterCrop* crop, const uint32_t* buf, int W, int H,
                               const double m[6], double w, double h);
void avm2_cpu_raster_crop_end(CpuRasterCrop* crop, uint32_t* buf, int W, int H);

#endif // AVM2_CPU_RASTER_H
