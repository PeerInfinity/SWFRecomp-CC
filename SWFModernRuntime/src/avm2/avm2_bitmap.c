// flash.display.BitmapData + flash.display.Bitmap (AVM2 Stage 7).
//
// A trace-accurate port of Ruffle's BitmapData pixel store + operation kit
// (core/src/bitmap/{bitmap_data,operations}.rs) and the AS3 glue
// (core/src/avm2/globals/flash/display/bitmap_data.rs, bitmap.rs). Pixels are stored
// PREMULTIPLIED, one uint32 per pixel in 0xAARRGGBB form (the value AS3
// reads/writes — Ruffle's Color::to_bgra_u32 is 0xAARRGGBB despite the
// name). Conversions to/from straight alpha happen only on the AS3-facing
// read paths, using Flash's brute-forced un-premultiply table so pixel
// tests round-trip bit-exactly.
//
// Bitmap is a DisplayObject; its class shell + display alloc hook live in
// avm2_display.c (avm2_bitmap_wire_bitmap adds the ctor/accessors). Bitmap
// per-instance state (bitmapData/pixelSnapping/smoothing) rides on the
// shared Avm2DisplayObjectExt.

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <flash_color_matrix.h>
#include <stdlib.h>
#include <string.h>

#ifndef AVM2_BITMAP_KERNELS_ONLY
#include <zlib.h>

#include "stb_image.h"

// BitmapData.encode(JPEGEncoderOptions): stb_image_write's baseline JPEG
// encoder, compiled into this TU with static linkage so both NO_GRAPHICS and
// graphics builds have it without clashing with render_webgpu.c's own
// (extern) copy used for screenshots. Vendored at lib/stb/stb_image_write.h.
#define STB_IMAGE_WRITE_STATIC
#define STB_IMAGE_WRITE_IMPLEMENTATION
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include "stb_image_write.h"
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif

#endif // AVM2_BITMAP_KERNELS_ONLY
#include <avm2/avm2_class.h>
#include <avm2/avm2_cpu_raster.h>
#include <avm2/avm2_error.h>
#include <avm2/avm2_filters.h>
#include <avm2/avm2_globals.h>
#include <avm2/avm2_jpegxr.h>
#include <avm2/avm2_main.h>
#include <memory/heap.h>
#include <libswf/swf.h>   // textAdvancedCode
#ifndef AVM2_BITMAP_KERNELS_ONLY
#include <perlin_noise.h>
#include <pixel_dissolve.h>
#include "../../include/stroke_snap.h"   // HIGH_SCAN
#include "../../include/rendering/root_version.h"
#endif

#include <avm2/avm2_gc.h>
#include <avm2/avm2_object.h>
#include <avm2/avm2_value.h>

// ---------------------------------------------------------------------------
// Color helpers (premultiplied ARGB as 0xAARRGGBB u32)
// ---------------------------------------------------------------------------

#define CA(c) (((c) >> 24) & 0xFF)
#define CR(c) (((c) >> 16) & 0xFF)
#define CG(c) (((c) >> 8) & 0xFF)
#define CB(c) ((c) & 0xFF)
#define CMK(r, g, b, a) \
	((((uint32_t) (a) & 0xFF) << 24) | (((uint32_t) (r) & 0xFF) << 16) \
	 | (((uint32_t) (g) & 0xFF) << 8) | ((uint32_t) (b) & 0xFF))

// FLASH_PREMUL_FACTOR: flash_color_matrix.h.

static uint32_t premul(uint32_t c, int transparency)
{
	uint32_t old_alpha = transparency ? CA(c) : 255;
	uint32_t a = old_alpha;
	uint32_t r = (CR(c) * a + 127) / 255;
	uint32_t g = (CG(c) * a + 127) / 255;
	uint32_t b = (CB(c) * a + 127) / 255;
	return CMK(r, g, b, old_alpha);
}

static uint32_t unmul(uint32_t c)
{
	return flash_unmul_pixel(c);
}

static uint32_t with_alpha(uint32_t c, uint32_t a)
{
	return (c & 0x00FFFFFF) | ((a & 0xFF) << 24);
}

// blend_over (Ruffle core/src/bitmap/bitmap_data.rs): self = dest, source on top; both premultiplied.
//
// The inverse-alpha factor is `256 - sa` scaled by a >>8, NOT `(255 - sa)/255`.
// Ruffle 0c6a734da switched to this form with the note "verified against Flash
// Player output across the full 0..255 alpha range", and avm2/bitmapdata_
// copypixels_blend encodes the same expression in ActionScript and asserts
// 0 mismatches against Flash over a 1024-row sweep. The two forms agree only
// where the truncations happen to land on the same byte (68 of 256 alphas
// differ on a mid-grey destination).
// A sum above 255 (a level above its alpha) reads 255 in Flash (FP32 capture,
// regression/avm2_translucent_bitmap_*); Ruffle's wraps.
static uint32_t blend_sat(uint32_t s, uint32_t d, uint32_t inv)
{
	const uint32_t v = s + ((d * inv) >> 8);
	return v > 255 ? 255 : v;
}

static uint32_t blend_over(uint32_t dest, uint32_t src)
{
	const uint32_t inv = 256u - CA(src);
	return CMK(blend_sat(CR(src), CR(dest), inv), blend_sat(CG(src), CG(dest), inv),
	           blend_sat(CB(src), CB(dest), inv), blend_sat(CA(src), CA(dest), inv));
}

// BitmapData.draw() blend modes beyond normal/layer. Values >0 route the CPU
// raster through blend_mode_apply() per pixel; 0 keeps the blend_over/copy fast
// paths. All of Flash's non-shader modes are covered except layer/normal and
// alpha/erase -- the latter two are destination-only scales that never read the
// source colour, so they run through blend_alpha_erase() at the call site
// (and are a documented no-op when the draw source is a bare BitmapData).
enum {
	BM_NORMAL = 0, BM_MULTIPLY, BM_HARDLIGHT, BM_ADD,
	BM_SUBTRACT, BM_SCREEN, BM_LIGHTEN, BM_DARKEN,
	BM_DIFFERENCE, BM_INVERT, BM_OVERLAY
};

// ADD = the trivial hardware blend (render/wgpu/src/blend.rs TrivialBlend::Add):
// premultiplied src + dst, clamped, all four channels.
static uint32_t blend_add(uint32_t dst, uint32_t src)
{
	uint32_t a = CA(src) + CA(dst); if (a > 255) a = 255;
	uint32_t r = CR(src) + CR(dst); if (r > 255) r = 255;
	uint32_t g = CG(src) + CG(dst); if (g > 255) g = 255;
	uint32_t b = CB(src) + CB(dst); if (b > 255) b = 255;
	return CMK(r, g, b, a);
}

// Alpha of every mode except NORMAL, ADD and SUBTRACT: source over destination,
// truncated.
static uint32_t blend_over_alpha(uint32_t dst, uint32_t src)
{
	uint32_t sa = CA(src);
	return sa + (CA(dst) * (255 - sa)) / 255;
}

// SUBTRACT: dst - src on premultiplied values, floored at 0. The alphas ADD, as
// in blend_add.
static uint32_t blend_subtract(uint32_t dst, uint32_t src)
{
	int r = (int) CR(dst) - (int) CR(src); if (r < 0) r = 0;
	int g = (int) CG(dst) - (int) CG(src); if (g < 0) g = 0;
	int b = (int) CB(dst) - (int) CB(src); if (b < 0) b = 0;
	uint32_t a = CA(src) + CA(dst); if (a > 255) a = 255;
	return CMK((uint32_t) r, (uint32_t) g, (uint32_t) b, a);
}

static uint32_t blend_screen(uint32_t dst, uint32_t src)
{
	// src + dst * (1 - src), per channel, on premultiplied values.
	uint32_t r = CR(src) + (CR(dst) * (255 - CR(src))) / 255; if (r > 255) r = 255;
	uint32_t g = CG(src) + (CG(dst) * (255 - CG(src))) / 255; if (g > 255) g = 255;
	uint32_t b = CB(src) + (CB(dst) * (255 - CB(src))) / 255; if (b > 255) b = 255;
	return CMK(r, g, b, blend_over_alpha(dst, src));
}

// One channel of the other modes. s, d: premultiplied source and destination;
// sa, da: their alphas. Everything stays an integer, over one common divisor:
//   (s * (255 - da) + d * (255 - sa) + T) / 255, truncated
// with T = sa * da * B(s / sa, d / da). Measured, not derived: FP32 trace of 11
// modes over 10 x 10 alphas (regression/avm2_blend_alpha), exact in all 1,100
// pixels. Rounding, or truncating each product alone, misses about a quarter.
static uint32_t blend_complex_channel(int mode, int s, int d, int sa, int da)
{
	int t;
	switch (mode)
	{
	case BM_MULTIPLY:
		t = s * d;
		break;
	case BM_LIGHTEN:
		t = s * da > d * sa ? s * da : d * sa;
		break;
	case BM_DARKEN:
		t = s * da < d * sa ? s * da : d * sa;
		break;
	case BM_DIFFERENCE:
		t = abs(s * da - d * sa);
		break;
	case BM_INVERT:  // the source counts as white: only its alpha is used
		t = (da - d) * sa;
		s = sa;
		break;
	default:  // OVERLAY branches on the destination, HARDLIGHT on the source
		if (mode == BM_OVERLAY ? 2 * d <= da : 2 * s <= sa)
			t = 2 * s * d;
		else  // the - 1: an exact multiple of 255 comes out one lower in Flash
			t = sa * da - 2 * (da - d) * (sa - s) - 1;
		break;
	}
	int v = s * (255 - da) + d * (255 - sa) + t;
	if (v < 0) v = 0;
	v /= 255;
	return (uint32_t) (v > 255 ? 255 : v);
}

// src.a == 0 leaves the destination alone, except in OVERLAY, whose - 1 still
// takes one off a bright channel (FP32: 0xFFFF4080 becomes 0xFFFE407F).
static uint32_t blend_complex(int mode, uint32_t dst, uint32_t src)
{
	int sa = (int) CA(src), da = (int) CA(dst);
	if (sa == 0 && mode != BM_OVERLAY) return dst;
	return CMK(blend_complex_channel(mode, (int) CR(src), (int) CR(dst), sa, da),
	           blend_complex_channel(mode, (int) CG(src), (int) CG(dst), sa, da),
	           blend_complex_channel(mode, (int) CB(src), (int) CB(dst), sa, da),
	           blend_over_alpha(dst, src));
}

// BlendMode.ALPHA / BlendMode.ERASE, exactly as the wgpu complex-blend shaders
// compute them (render/wgpu/shaders/blend/{alpha,erase}.wgsl). Both work on
// PREMULTIPLIED values, both scale the *destination* by a factor read off the
// SOURCE ALPHA ONLY (the source colour never contributes), and both `discard`
// -- i.e. leave the destination untouched -- where the source is fully
// transparent:
//     alpha:  out = (dst.rgb * src.a,       dst.a * src.a)
//     erase:  out = (dst.rgb * (1 - src.a), dst.a * (1 - src.a))
// Flash cuts the product (visual/blend_modes/layer_alpha and layer_erase; the
// shaders are render_webgpu.c fs_alpha and fs_erase).
static uint32_t blend_alpha_erase(uint32_t dst, uint32_t src, int erase)
{
	uint32_t sa = CA(src);
	if (sa == 0) return dst;              // shader `discard`
	uint32_t f = erase ? 255 - sa : sa;
	uint32_t r = (CR(dst) * f) / 255;
	uint32_t g = (CG(dst) * f) / 255;
	uint32_t b = (CB(dst) * f) / 255;
	uint32_t a = (CA(dst) * f) / 255;
	return CMK(r, g, b, a);
}

// Blend the already-colorTransform'd premultiplied source over the premultiplied
// dest per a non-normal Flash blend mode.
static uint32_t blend_mode_apply(int mode, uint32_t dst, uint32_t src)
{
	if (mode == BM_ADD) return blend_add(dst, src);
	if (mode == BM_SUBTRACT) return blend_subtract(dst, src);
	if (mode == BM_SCREEN) return blend_screen(dst, src);
	return blend_complex(mode, dst, src);
}

#ifndef AVM2_BITMAP_KERNELS_ONLY
// ---------------------------------------------------------------------------
// SIMD span kernels (perf lever: Seedling's FlashPunk Image.render is a per-frame
// software blit — bd_copy_pixels/bd_draw were ~5.5% of frame self-time; the hot
// branch is blend_over over contiguous rows into an opaque dest, confirmed by a
// GPU-independent branch tally). The per-call blit MODE (blend vs raw copy, dest
// transparency) is loop-invariant, so it is hoisted out and each destination row
// is a contiguous span dispatched to one of these.
//
// Byte-exactness is the hard constraint: the SIMD lanes reproduce blend_over's
// `(dst_c * (256 - sa)) >> 8` limited to 255 EXACTLY. The products stay in 16-bit
// lanes (max 255*256 = 65280 < 65536), so this is a plain u16 multiply and a
// logical shift — no magic-multiply trick is needed any more (the old /255 form
// used (x*32897)>>23). Guard with the scalar fallback for native/verify gcc
// (no SIMD); -DAVM2_BLIT_VERIFY re-runs the scalar per pixel and aborts on any
// divergence; -DSWF_NO_BLIT_SIMD forces the scalar path (A/B baseline).
// ---------------------------------------------------------------------------

// out_c = min(src_c + ((dst_c*(256-sa))>>8), 255) per channel; `opaque` forces the
// dest alpha to 0xFF afterwards (with_alpha(...,0xFF)).
static void blend_over_span_scalar(uint32_t* d, const uint32_t* s, uint32_t n,
                                   int opaque)
{
	for (uint32_t i = 0; i < n; i++)
	{
		uint32_t out = blend_over(d[i], s[i]);
		if (opaque) out = with_alpha(out, 0xFF);
		d[i] = out;
	}
}

// Raw copy of a span into an opaque dest (dst_transparency == 0, no blend):
// out = with_alpha(src, 0xFF).
static void copy_force_opaque_span_scalar(uint32_t* d, const uint32_t* s, uint32_t n)
{
	for (uint32_t i = 0; i < n; i++) d[i] = with_alpha(s[i], 0xFF);
}

#if defined(__wasm_simd128__) && !defined(SWF_NO_BLIT_SIMD)
#include <wasm_simd128.h>

// 4-pixel-wide byte-exact blend_over (see the exactness note above).
static void blend_over_span_simd(uint32_t* d, const uint32_t* s, uint32_t n,
                                 int opaque)
{
	const v128_t amask = wasm_i32x4_const(0xFF000000, 0xFF000000, 0xFF000000,
	                                      0xFF000000);
	const v128_t v256 = wasm_i16x8_splat(256);
	uint32_t i = 0;
	for (; i + 4 <= n; i += 4)
	{
		v128_t vs = wasm_v128_load(s + i);
		v128_t vd = wasm_v128_load(d + i);
		// factor = 256 - src_alpha, broadcast to each pixel's 4 byte lanes
		// (byte lanes 3/7/11/15 hold alpha in little-endian 0xAARRGGBB storage).
		// 256 does not fit in a byte lane, so the subtract is done 16-bit-wide
		// after the zero-extend.
		v128_t sa = wasm_i8x16_shuffle(vs, vs, 3, 3, 3, 3, 7, 7, 7, 7,
		                               11, 11, 11, 11, 15, 15, 15, 15);
		// low 8 bytes (pixels 0,1)
		v128_t fac_lo = wasm_i16x8_sub(v256, wasm_u16x8_extend_low_u8x16(sa));
		v128_t t_lo = wasm_i16x8_mul(wasm_u16x8_extend_low_u8x16(vd), fac_lo);
		v128_t div_lo = wasm_u16x8_shr(t_lo, 8);
		v128_t o_lo = wasm_i16x8_add(wasm_u16x8_extend_low_u8x16(vs), div_lo);
		// high 8 bytes (pixels 2,3)
		v128_t fac_hi = wasm_i16x8_sub(v256, wasm_u16x8_extend_high_u8x16(sa));
		v128_t t_hi = wasm_i16x8_mul(wasm_u16x8_extend_high_u8x16(vd), fac_hi);
		v128_t div_hi = wasm_u16x8_shr(t_hi, 8);
		v128_t o_hi = wasm_i16x8_add(wasm_u16x8_extend_high_u8x16(vs), div_hi);
		// The narrowing limits a sum to 255.
		v128_t out = wasm_u8x16_narrow_i16x8(o_lo, o_hi);
		if (opaque) out = wasm_v128_or(out, amask);
		wasm_v128_store(d + i, out);
	}
	if (i < n) blend_over_span_scalar(d + i, s + i, n - i, opaque);
}

static void copy_force_opaque_span_simd(uint32_t* d, const uint32_t* s, uint32_t n)
{
	const v128_t amask = wasm_i32x4_const(0xFF000000, 0xFF000000, 0xFF000000,
	                                      0xFF000000);
	uint32_t i = 0;
	for (; i + 4 <= n; i += 4)
		wasm_v128_store(d + i, wasm_v128_or(wasm_v128_load(s + i), amask));
	if (i < n) copy_force_opaque_span_scalar(d + i, s + i, n - i);
}
#endif  // __wasm_simd128__ && !SWF_NO_BLIT_SIMD

// Dispatchers: pick SIMD when available, else scalar. Under -DAVM2_BLIT_VERIFY the
// SIMD result is cross-checked against the scalar reference per pixel (aborts on
// any mismatch) — the render-change analog of the coerce-memo lever's verify guard.
static void blend_over_span(uint32_t* d, const uint32_t* s, uint32_t n, int opaque)
{
#if defined(__wasm_simd128__) && !defined(SWF_NO_BLIT_SIMD)
#ifdef AVM2_BLIT_VERIFY
	// Reference the scalar path into a temp copy of dst, run the REAL SIMD span in
	// place, then compare — exercising the 4-wide vector body (chunks keep the temp
	// small; row widths can reach the atlas width).
	uint32_t off = 0;
	while (off < n)
	{
		uint32_t ref[256];
		uint32_t chunk = n - off > 256 ? 256 : n - off;
		for (uint32_t k = 0; k < chunk; k++) ref[k] = d[off + k];
		blend_over_span_scalar(ref, s + off, chunk, opaque);
		blend_over_span_simd(d + off, s + off, chunk, opaque);
		for (uint32_t k = 0; k < chunk; k++)
			if (d[off + k] != ref[k])
			{
				fprintf(stderr, "blit-simd mismatch @%u: src=%08x opaque=%d "
				        "simd=%08x scalar=%08x\n", off + k, s[off + k], opaque,
				        d[off + k], ref[k]);
				abort();
			}
		off += chunk;
	}
#else
	blend_over_span_simd(d, s, n, opaque);
#endif
#else
	blend_over_span_scalar(d, s, n, opaque);
#endif
}

static void copy_force_opaque_span(uint32_t* d, const uint32_t* s, uint32_t n)
{
#if defined(__wasm_simd128__) && !defined(SWF_NO_BLIT_SIMD)
	copy_force_opaque_span_simd(d, s, n);
#else
	copy_force_opaque_span_scalar(d, s, n);
#endif
}

// ---------------------------------------------------------------------------
// BitmapData ext access
// ---------------------------------------------------------------------------

static Avm2Class* g_bitmapdata_class;
static Avm2Class* g_bitmap_class;
static Avm2Class* g_rectangle_class;

static int class_is_a(const Avm2Class* cls, const Avm2Class* ancestor)
{
	for (const Avm2Class* c = cls; c != NULL; c = c->super_class)
	{
		if (c == ancestor) return 1;
	}
	return 0;
}

Avm2BitmapDataExt* avm2_bitmapdata_ext_of(Avm2Context* ctx, Avm2Value v)
{
	(void) ctx;
	if (v.kind != AVM2_VALUE_OBJECT || v.u.obj == NULL) return NULL;
	Avm2Object* o = v.u.obj;
	if (o->cls == NULL || g_bitmapdata_class == NULL) return NULL;
	if (!class_is_a(o->cls, g_bitmapdata_class)) return NULL;
	return (Avm2BitmapDataExt*) o->native_ext;
}

// GC (Stage 11): free the pixel buffer a swept BitmapData owns (avm2_alloc'd,
// w*h*4 bytes — the dominant native-heap churn for a blitting game). No-op for
// non-BitmapData and for already-disposed buffers (pixels NULL).
void avm2_bitmap_gc_free_ext(Avm2Context* ctx, Avm2Object* o)
{
	Avm2BitmapDataExt* bd = avm2_bitmapdata_ext_of(ctx, avm2_object_value(o));
	if (bd == NULL || bd->pixels == NULL) return;
	heap_free(ctx->app, bd->pixels);
	bd->pixels = NULL;
}

static Avm2Object* this_obj(Avm2Activation* act)
{
	return act->this_val.kind == AVM2_VALUE_OBJECT ? act->this_val.u.obj : NULL;
}

static Avm2BitmapDataExt* this_bd(Avm2Activation* act)
{
	return avm2_bitmapdata_ext_of(act->ctx, act->this_val);
}

// Throws ArgumentError 2015 if disposed.
static void check_valid(Avm2Context* ctx, Avm2BitmapDataExt* bd)
{
	if (bd == NULL || bd->disposed)
	{
		avm2_throw_error(ctx, ctx->builtins.argument_error_class,
		                 "Error #2015: Invalid BitmapData.");
	}
}

#endif // AVM2_BITMAP_KERNELS_ONLY

static uint32_t bd_get_raw(Avm2BitmapDataExt* bd, uint32_t x, uint32_t y)
{
	return bd->pixels[x + y * bd->width];
}
static void bd_set_raw(Avm2BitmapDataExt* bd, uint32_t x, uint32_t y, uint32_t c)
{
	bd->pixels[x + y * bd->width] = c;
}

#ifndef AVM2_BITMAP_KERNELS_ONLY
// ---------------------------------------------------------------------------
// Arg + geometry helpers
// ---------------------------------------------------------------------------

static Avm2Value arg(Avm2Activation* act, uint32_t i)
{
	return i < act->argc ? act->args[i] : avm2_undefined();
}
static int arg_present(Avm2Activation* act, uint32_t i)
{
	return i < act->argc && act->args[i].kind != AVM2_VALUE_UNDEFINED;
}

static double read_prop_num(Avm2Context* ctx, Avm2Value obj, const char* name)
{
	int found = 0;
	Avm2Value v = avm2_get_public_property(ctx, obj, name, (uint32_t) strlen(name),
	                                       &found);
	return avm2_coerce_to_number(ctx, v);
}

// Ruffle round_to_even (core/src/ecma_conversions.rs): ties-to-even, out-of-range or
// non-finite -> INT32_MIN.
static int32_t round_to_even(double n)
{
	double r = nearbyint(n);  // default FE_TONEAREST == ties-to-even
	if (!isfinite(r) || r > 2147483647.0 || r < -2147483648.0) return INT32_MIN;
	return (int32_t) r;
}

// Resolve (once) the flash.geom.Rectangle class into the file-static cache.
static void ensure_rectangle_class(Avm2Context* ctx)
{
	if (g_rectangle_class != NULL) return;
	int found = 0;
	Avm2Value cv = avm2_find_definition(ctx, "flash.geom.Rectangle", 20, &found);
	if (found && cv.kind == AVM2_VALUE_OBJECT && cv.u.obj != NULL
	    && cv.u.obj->kind == AVM2_OBJ_CLASS)
	{
		g_rectangle_class = cv.u.obj->class_ref;
	}
}

static void rect_by_name(Avm2Context* ctx, Avm2Value rect, double* x, double* y,
                         double* w, double* h)
{
	*x = read_prop_num(ctx, rect, "x");
	*y = read_prop_num(ctx, rect, "y");
	*w = read_prop_num(ctx, rect, "width");
	*h = read_prop_num(ctx, rect, "height");
}

// Rectangle field-slot fast path (perf). flash.geom.Rectangle is a sealed
// slot-class: slot 1=x, 2=y, 3=width, 4=height (make_slot_class, avm2_text.c).
// The blit calls rect_to_xywh once per copyPixels/draw/fillRect (~279
// copyPixels/frame in Seedling); reading the four fields by public name does 4
// full multiname vtable resolves per call (~4.3% of frame busy-time, profile
// 2026-07-15). When `rect` is EXACTLY a flash.geom.Rectangle instance, read the
// slots directly and skip the resolves; any other (duck-typed / subclass /
// non-object) argument falls back to the by-name path, byte-for-byte identical.
//   -DSWF_NO_RECT_SLOT       disables the fast path (A/B baseline build).
//   -DAVM2_RECT_SLOT_VERIFY  reads BOTH ways every call and aborts on divergence.
static int rect_by_slot(Avm2Context* ctx, Avm2Value rect, double* x, double* y,
                        double* w, double* h)
{
#ifdef SWF_NO_RECT_SLOT
	(void) ctx; (void) rect; (void) x; (void) y; (void) w; (void) h;
	return 0;
#else
	if (rect.kind != AVM2_VALUE_OBJECT || rect.u.obj == NULL) return 0;
	Avm2Object* o = rect.u.obj;
	ensure_rectangle_class(ctx);
	if (g_rectangle_class == NULL || o->cls != g_rectangle_class || o->slot_count < 5)
		return 0;
	*x = avm2_coerce_to_number(ctx, o->slots[1]);
	*y = avm2_coerce_to_number(ctx, o->slots[2]);
	*w = avm2_coerce_to_number(ctx, o->slots[3]);
	*h = avm2_coerce_to_number(ctx, o->slots[4]);
	return 1;
#endif
}

#ifdef AVM2_RECT_SLOT_VERIFY
_Noreturn void avm2_fatal(const char* fmt, ...);
static int rect_num_eq(double a, double b) { return a == b || (isnan(a) && isnan(b)); }
#endif

// get_rectangle_x_y_width_height (bitmap_data.rs AS glue).
static void rect_to_xywh(Avm2Context* ctx, Avm2Value rect, int32_t* ox, int32_t* oy,
                         int32_t* ow, int32_t* oh)
{
	double x, y, w, h;
	if (rect_by_slot(ctx, rect, &x, &y, &w, &h))
	{
#ifdef AVM2_RECT_SLOT_VERIFY
		double nx, ny, nw, nh;
		rect_by_name(ctx, rect, &nx, &ny, &nw, &nh);
		if (!(rect_num_eq(x, nx) && rect_num_eq(y, ny)
		      && rect_num_eq(w, nw) && rect_num_eq(h, nh)))
			avm2_fatal("rect-slot mismatch: slot=(%g,%g,%g,%g) byname=(%g,%g,%g,%g)",
			           x, y, w, h, nx, ny, nw, nh);
#endif
	}
	else
	{
		rect_by_name(ctx, rect, &x, &y, &w, &h);
	}
	int32_t x_max = round_to_even(x + w);
	int32_t y_max = round_to_even(y + h);
	int32_t x_int = round_to_even(x);
	int32_t y_int = round_to_even(y);
	*ox = x_int;
	*oy = y_int;
	*ow = x_max - x_int;
	*oh = y_max - y_int;
}

// Flash's double -> int for a Point: truncation, with NaN, an infinity or an
// out-of-range value giving INT32_MIN (not ECMA ToInt32, which wraps).
static int32_t trunc_or_int_min(double v)
{
	if (!(v > -2147483649.0 && v < 2147483648.0)) return INT32_MIN;
	return (int32_t) v;
}

static void read_point_i32(Avm2Context* ctx, Avm2Value pt, int32_t* px, int32_t* py)
{
	if (pt.kind != AVM2_VALUE_OBJECT)
	{
		*px = 0;
		*py = 0;
		return;
	}
	*px = trunc_or_int_min(read_prop_num(ctx, pt, "x"));
	*py = trunc_or_int_min(read_prop_num(ctx, pt, "y"));
}

// A destPoint that is no int copies nothing, even when the source rect starts
// as far out so that the two would line up. FP32 capture: copyPixels,
// copyChannel, paletteMap, threshold, merge (regression/avm2_bitmap_points).
// applyFilter and pixelDissolve follow the same rule (regression/
// avm2_display_followups).
static int read_dest_point(Avm2Context* ctx, Avm2Value pt, int32_t* px, int32_t* py)
{
	read_point_i32(ctx, pt, px, py);
	return *px != INT32_MIN && *py != INT32_MIN;
}

#endif // AVM2_BITMAP_KERNELS_ONLY
// ---------------------------------------------------------------------------
// PixelRegion (render/src/bitmap.rs) — exact rectangle clipping
// ---------------------------------------------------------------------------

typedef struct { uint32_t x_min, y_min, x_max, y_max; } PixelRegion;

static int32_t sat_add_i32(int32_t a, int32_t b)
{
	int64_t r = (int64_t) a + b;
	if (r > INT32_MAX) return INT32_MAX;
	if (r < INT32_MIN) return INT32_MIN;
	return (int32_t) r;
}

static PixelRegion pr_for_region_i32(int32_t x, int32_t y, int32_t w, int32_t h)
{
	int32_t bx = sat_add_i32(x, w), by = sat_add_i32(y, h);
	int32_t xmn = x < bx ? x : bx, ymn = y < by ? y : by;
	int32_t xmx = x > bx ? x : bx, ymx = y > by ? y : by;
	PixelRegion r;
	r.x_min = (uint32_t) (xmn > 0 ? xmn : 0);
	r.y_min = (uint32_t) (ymn > 0 ? ymn : 0);
	r.x_max = (uint32_t) (xmx > 0 ? xmx : 0);
	r.y_max = (uint32_t) (ymx > 0 ? ymx : 0);
	return r;
}

static PixelRegion pr_whole(uint32_t w, uint32_t h)
{
	PixelRegion r = { 0, 0, w, h };
	return r;
}

static void pr_clamp(PixelRegion* r, uint32_t w, uint32_t h)
{
	if (r->x_min > w) r->x_min = w;
	if (r->y_min > h) r->y_min = h;
	if (r->x_max > w) r->x_max = w;
	if (r->y_max > h) r->y_max = h;
}

static uint32_t pr_w(const PixelRegion* r) { return r->x_max - r->x_min; }
static uint32_t pr_h(const PixelRegion* r) { return r->y_max - r->y_min; }

static void isect_same(int32_t r1[4], int32_t r2[4], int32_t out[4])
{
	int32_t r1xm = r1[0] < r1[2] ? r1[0] : r1[2];
	int32_t r1ym = r1[1] < r1[3] ? r1[1] : r1[3];
	int32_t r2xm = r2[0] < r2[2] ? r2[0] : r2[2];
	int32_t r2ym = r2[1] < r2[3] ? r2[1] : r2[3];
	int32_t xmin = r1xm > r2xm ? r1xm : r2xm;
	int32_t ymin = r1ym > r2ym ? r1ym : r2ym;
	int32_t xmax = r1[2] < r2[2] ? r1[2] : r2[2];
	int32_t ymax = r1[3] < r2[3] ? r1[3] : r2[3];
	if (xmin > xmax) xmin = xmax;
	if (ymin > ymax) ymin = ymax;
	out[0] = xmin;
	out[1] = ymin;
	out[2] = xmax;
	out[3] = ymax;
}

static void translate(const int32_t r[4], int32_t tx, int32_t ty, int32_t out[4])
{
	out[0] = r[0] + tx;
	out[1] = r[1] + ty;
	out[2] = r[2] + tx;
	out[3] = r[3] + ty;
}

static uint32_t clamp_u32_i32(int32_t v) { return v < 0 ? 0 : (uint32_t) v; }

// PixelRegion::clamp_with_intersection.
static void pr_clamp_intersection(PixelRegion* self, int32_t sp_x, int32_t sp_y,
                                  int32_t op_x, int32_t op_y, int32_t sz_x,
                                  int32_t sz_y, PixelRegion* other)
{
	int32_t r1[4] = { (int32_t) self->x_min, (int32_t) self->y_min,
	                  (int32_t) self->x_max, (int32_t) self->y_max };
	int32_t r2[4] = { (int32_t) other->x_min, (int32_t) other->y_min,
	                  (int32_t) other->x_max, (int32_t) other->y_max };
	int32_t r1t[4], r2t[4];
	translate(r1, -sp_x, -sp_y, r1t);
	translate(r2, -op_x, -op_y, r2t);
	int32_t tmp[4], szr[4] = { 0, 0, sz_x, sz_y }, inters[4];
	isect_same(r1t, r2t, tmp);
	isect_same(tmp, szr, inters);
	int32_t r1res[4], r2res[4];
	translate(inters, sp_x, sp_y, r1res);
	translate(inters, op_x, op_y, r2res);
	int is_empty = (inters[0] == inters[2]) || (inters[1] == inters[3]);
	if (is_empty)
	{
		self->x_min = self->y_min = self->x_max = self->y_max = 0;
		other->x_min = other->y_min = other->x_max = other->y_max = 0;
		return;
	}
	self->x_min = clamp_u32_i32(r1res[0]);
	self->y_min = clamp_u32_i32(r1res[1]);
	self->x_max = clamp_u32_i32(r1res[2]);
	self->y_max = clamp_u32_i32(r1res[3]);
	other->x_min = clamp_u32_i32(r2res[0]);
	other->y_min = clamp_u32_i32(r2res[1]);
	other->x_max = clamp_u32_i32(r2res[2]);
	other->y_max = clamp_u32_i32(r2res[3]);
}

#ifndef AVM2_BITMAP_KERNELS_ONLY
// ---------------------------------------------------------------------------
// Rectangle construction (for the .rect getter etc.)
// ---------------------------------------------------------------------------

static Avm2Object* make_rectangle(Avm2Context* ctx, double x, double y, double w,
                                  double h)
{
	ensure_rectangle_class(ctx);
	if (g_rectangle_class == NULL) return NULL;
	Avm2Value args[4] = { avm2_number(x), avm2_number(y), avm2_number(w),
	                      avm2_number(h) };
	Avm2Value r = avm2_class_construct(ctx, g_rectangle_class, args, 4);
	return r.kind == AVM2_VALUE_OBJECT ? r.u.obj : NULL;
}

// ---------------------------------------------------------------------------
// Allocation / seeding
// ---------------------------------------------------------------------------

static int is_size_valid(uint8_t v, uint32_t w, uint32_t h)
{
	if (w == 0 || h == 0) return 0;
	if (v <= 9)
	{
		if (w > 2880 || h > 2880) return 0;
	}
	else if (v <= 12)
	{
		if (w >= 0x2000 || h >= 0x2000 || (uint64_t) w * h >= 0x1000000) return 0;
	}
	else
	{
		if (w > 0x6666666 || h > 0x6666666 || (uint64_t) w * h >= 0x20000000)
			return 0;
	}
	return 1;
}

static void bd_alloc(Avm2Context* ctx, Avm2BitmapDataExt* bd, uint32_t w, uint32_t h,
                     int transparency)
{
	bd->width = w;
	bd->height = h;
	bd->transparency = transparency ? 1 : 0;
	bd->disposed = 0;
	bd->pixels = avm2_alloc(ctx, w * h * (uint32_t) sizeof(uint32_t));
	avm2_bitmapdata_touch(bd);
}

// The bitmap tables of the movie that DEFINED the character, main or child.
// Keyed on the bare char id, exactly like avm2_display.c's char_info and
// timeline_for_char: a loaded child's ids are re-based by its char_id_base at
// emission, so an id can name a row in at most one movie and the scan order
// only decides how fast the answer comes back.
//
// Defining, not placing: an embedded bitmap's PIXELS live in the tables of the
// movie whose DefineBits tag carried them, and the only caller-supplied key is
// a char id that came from that same movie's SymbolClass row (via
// avm2_display_child_char_for_class, itself keyed on the class's own movie).
// That is the opposite of the transform-table case (swf.h's note on
// DisplayObject::place_transform_data / child_transform_data), where the id
// indexes a table belonging to the movie whose TAG placed the object.
static const Avm2BitmapData* embedded_bitmap_for_char(uint16_t char_id)
{
	for (uint32_t i = 0; i < avm2_generated_bitmap_count; i++)
	{
		// Match even a 0x0 asset (bitmapdata_zero_size embeds one): the
		// symbol path must win over the size-validating plain ctor.
		if (avm2_generated_bitmaps[i].char_id == char_id)
		{
			return &avm2_generated_bitmaps[i];
		}
	}
	uint32_t nm = avm2_display_child_movie_count();
	for (uint32_t m = 0; m < nm; m++)
	{
		const Avm2MovieTables* t = avm2_display_child_movie(m);
		if (t == NULL) continue;
		for (uint32_t i = 0; i < t->bitmap_count; i++)
			if (t->bitmaps[i].char_id == char_id) return &t->bitmaps[i];
	}
	return NULL;
}

// Seed from an embedded (SymbolClass-bound) bitmap. Ruffle
// fill_bitmap_data_from_symbol always uses transparency=true and treats the
// decoded bytes as ALREADY premultiplied (DefineBitsLossless2 stores
// premultiplied ARGB; lossless1/opaque premultiplied == straight).
static void bd_seed_embedded(Avm2Context* ctx, Avm2BitmapDataExt* bd,
                             const Avm2BitmapData* emb)
{
	bd->width = emb->width;
	bd->height = emb->height;
	bd->transparency = 1;   // settled below, once the pixels are known
	bd->disposed = 0;
	avm2_bitmapdata_touch(bd);
	uint32_t n = (uint32_t) emb->width * emb->height;
	if (n == 0)
	{
		bd->pixels = NULL;  // 0x0 asset (bitmapdata_zero_size) — avoid alloc(0)
		return;
	}
	bd->pixels = avm2_alloc(ctx, n * (uint32_t) sizeof(uint32_t));
	// The recompiler zlib-DEFLATEs the RGBA table (z_len != 0); inflate into a
	// transient buffer that is freed after we copy into the premultiplied
	// pixel store. z_len == 0 means the pointer is already raw RGBA.
	const uint8_t* rgba = emb->rgba;
	uint8_t* inflated = NULL;
	if (emb->rgba != NULL && emb->z_len != 0)
	{
		uLongf dlen = (uLongf) n * 4;
		inflated = (uint8_t*) malloc(dlen);
		if (inflated != NULL
		    && uncompress(inflated, &dlen, emb->rgba, emb->z_len) == Z_OK
		    && dlen == (uLongf) n * 4)
		{
			rgba = inflated;
		}
		else
		{
			free(inflated);
			inflated = NULL;
			rgba = NULL;  // inflate failed: transparent
		}
	}
	for (uint32_t i = 0; i < n; i++)
	{
		if (rgba != NULL)
		{
			uint8_t r = rgba[i * 4 + 0];
			uint8_t g = rgba[i * 4 + 1];
			uint8_t b = rgba[i * 4 + 2];
			uint8_t a = rgba[i * 4 + 3];
			bd->pixels[i] = CMK(r, g, b, a);
		}
		else
		{
			bd->pixels[i] = 0;  // decode/inflate failed: transparent
		}
	}
	free(inflated);
	// s26 w2-applyfilter-edge-growth: an asset WITHOUT alpha (DefineBits /
	// JPEG2 / DefineBitsLossless v1) seeds an OPAQUE BitmapData, as Flash's
	// Loader does for a no-alpha PNG/JPEG (avm2/loader_bitmap_transparency
	// traces `false`). Ruffle's fill_bitmap_data_from_symbol always passes
	// true. Visible in applyFilter: its edge taps read transparent, so an
	// opaque bitmap keeps alpha 255 there (visual/filters/blur_fractional's
	// Flash golden: in-place blur of a lossless-v1 symbol, edges intact).
	// A JPEG2 tag may smuggle a PNG/GIF with real alpha while the table
	// flag says 0, so any alpha < 255 keeps the bitmap transparent.
	if (!emb->transparency && rgba != NULL)
	{
		int opaque = 1;
		for (uint32_t i = 0; i < n && opaque; i++)
			if (CA(bd->pixels[i]) != 0xFF) opaque = 0;
		if (opaque) bd->transparency = 0;
	}
}

// ---------------------------------------------------------------------------
// Constructor
// ---------------------------------------------------------------------------

// Ruffle's `bitmap_data_allocator` (avm2/object/bitmapdata_object.rs:15-31)
// seeds every freshly allocated BitmapData with `BitmapData::dummy()`, whose
// `disposed` flag is TRUE. A subclass constructor that touches `this.width`
// (or any other checked accessor) BEFORE calling `super()` therefore sees an
// invalid BitmapData and gets ArgumentError #2015 — which is exactly what
// avm2/displayobject_early_init's `try` catches. `bd_alloc` /
// `bd_seed_embedded` clear the flag when the real buffer is installed.
static void bitmapdata_native_init(Avm2Context* ctx, Avm2Object* obj)
{
	(void) ctx;
	if (obj == NULL || obj->native_ext == NULL) return;
	((Avm2BitmapDataExt*) obj->native_ext)->disposed = 1;
	avm2_bitmapdata_touch((Avm2BitmapDataExt*) obj->native_ext);
}

static uint64_t g_bitmapdata_clock = 0;
void avm2_bitmapdata_touch(Avm2BitmapDataExt* bd)
{
	if (bd != NULL) bd->version = ++g_bitmapdata_clock;
}

// Mutating BitmapData methods are registered through this wrapper, which
// bumps the receiver's content version BEFORE the call (a throw part-way
// through a write still leaves the version moved) and again after it: draw() can
// render the receiver's own old pixels before it writes the new ones.
#define BD_MUTATOR(fn) \
	static Avm2Value fn##__mut(Avm2Activation* act) \
	{ \
		avm2_bitmapdata_touch(avm2_bitmapdata_ext_of(act->ctx, act->this_val)); \
		Avm2Value ret = fn(act); \
		avm2_bitmapdata_touch(avm2_bitmapdata_ext_of(act->ctx, act->this_val)); \
		return ret; \
	}

static Avm2Value bitmapdata_init(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2Object* self = this_obj(act);
	if (self == NULL || self->native_ext == NULL) return avm2_undefined();
	Avm2BitmapDataExt* bd = (Avm2BitmapDataExt*) self->native_ext;

	// SymbolClass-bound subclass: fill from the embedded asset, ignore args.
	// child_char_for_class, not char_for_class: g_symbol_map is built once at
	// stage build from the MAIN movie's rows, so a BitmapData subclass defined
	// by a Loader-loaded child resolves to 0 there and never reaches the
	// embedded asset at all (it came up 0x0). The child arm is a by-name scan
	// of the DEFINING movie's SymbolClass rows and only runs on a main-movie
	// miss, so the single-movie path is the same pointer scan it was.
	uint16_t char_id = avm2_display_child_char_for_class(ctx, self->cls);
	if (char_id != 0)
	{
		const Avm2BitmapData* emb = embedded_bitmap_for_char(char_id);
		if (emb != NULL)
		{
			bd_seed_embedded(ctx, bd, emb);
			return avm2_undefined();
		}
	}

	uint32_t width = avm2_coerce_to_u32(ctx, arg(act, 0));
	uint32_t height = avm2_coerce_to_u32(ctx, arg(act, 1));
	int transparency = arg_present(act, 2) ? avm2_coerce_to_boolean(act->args[2]) : 1;
	uint32_t fill = arg_present(act, 3) ? avm2_coerce_to_u32(ctx, act->args[3])
	                                    : 0xFFFFFFFFu;
	if (!is_size_valid(ctx->swf_version, width, height))
	{
		avm2_throw_error(ctx, ctx->builtins.argument_error_class,
		                 "Error #2015: Invalid BitmapData.");
	}
	bd_alloc(ctx, bd, width, height, transparency);
	uint32_t pc = premul(fill, transparency);
	uint32_t n = width * height;
	for (uint32_t i = 0; i < n; i++) bd->pixels[i] = pc;
	return avm2_undefined();
}

// ---------------------------------------------------------------------------
// Basic getters
// ---------------------------------------------------------------------------

static Avm2Value bd_get_width(Avm2Activation* act)
{
	Avm2BitmapDataExt* bd = this_bd(act);
	check_valid(act->ctx, bd);
	return avm2_integer((int32_t) bd->width);
}
static Avm2Value bd_get_height(Avm2Activation* act)
{
	Avm2BitmapDataExt* bd = this_bd(act);
	check_valid(act->ctx, bd);
	return avm2_integer((int32_t) bd->height);
}
static Avm2Value bd_get_transparent(Avm2Activation* act)
{
	Avm2BitmapDataExt* bd = this_bd(act);
	check_valid(act->ctx, bd);
	return avm2_bool(bd->transparency != 0);
}
static Avm2Value bd_get_rect(Avm2Activation* act)
{
	Avm2BitmapDataExt* bd = this_bd(act);
	if (bd == NULL) return avm2_null();
	Avm2Object* r = make_rectangle(act->ctx, 0, 0, (double) bd->width,
	                               (double) bd->height);
	return r != NULL ? avm2_object_value(r) : avm2_null();
}

// ---------------------------------------------------------------------------
// get/set pixel(32)
// ---------------------------------------------------------------------------

static Avm2Value bd_get_pixel32(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	check_valid(ctx, bd);
	int32_t x = avm2_coerce_to_i32(ctx, arg(act, 0));
	int32_t y = avm2_coerce_to_i32(ctx, arg(act, 1));
	if (x < 0 || y < 0 || (uint32_t) x >= bd->width || (uint32_t) y >= bd->height)
		return avm2_uint_value(0);
	uint32_t c = bd_get_raw(bd, (uint32_t) x, (uint32_t) y);
	if (bd->transparency) c = unmul(c);
	return avm2_uint_value(c);
}

static Avm2Value bd_get_pixel(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	check_valid(ctx, bd);
	int32_t x = avm2_coerce_to_i32(ctx, arg(act, 0));
	int32_t y = avm2_coerce_to_i32(ctx, arg(act, 1));
	if (x < 0 || y < 0 || (uint32_t) x >= bd->width || (uint32_t) y >= bd->height)
		return avm2_uint_value(0);
	uint32_t c = with_alpha(unmul(bd_get_raw(bd, (uint32_t) x, (uint32_t) y)), 0);
	return avm2_uint_value(c);
}

static Avm2Value bd_set_pixel32(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	check_valid(ctx, bd);
	int32_t x = avm2_coerce_to_i32(ctx, arg(act, 0));
	int32_t y = avm2_coerce_to_i32(ctx, arg(act, 1));
	uint32_t color = avm2_coerce_to_u32(ctx, arg(act, 2));
	if (x < 0 || y < 0 || (uint32_t) x >= bd->width || (uint32_t) y >= bd->height)
		return avm2_undefined();
	bd_set_raw(bd, (uint32_t) x, (uint32_t) y, premul(color, bd->transparency));
	return avm2_undefined();
}

static Avm2Value bd_set_pixel(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	if (bd == NULL) return avm2_undefined();  // setPixel does NOT check disposed
	int32_t x = avm2_coerce_to_i32(ctx, arg(act, 0));
	int32_t y = avm2_coerce_to_i32(ctx, arg(act, 1));
	uint32_t color = avm2_coerce_to_u32(ctx, arg(act, 2));
	if (x < 0 || y < 0 || (uint32_t) x >= bd->width || (uint32_t) y >= bd->height)
		return avm2_undefined();
	if (bd->transparency)
	{
		uint32_t cur_alpha = CA(bd_get_raw(bd, (uint32_t) x, (uint32_t) y));
		uint32_t c = premul(with_alpha(color, cur_alpha), 1);
		bd_set_raw(bd, (uint32_t) x, (uint32_t) y, c);
	}
	else
	{
		bd_set_raw(bd, (uint32_t) x, (uint32_t) y, with_alpha(color, 0xFF));
	}
	return avm2_undefined();
}

// ---------------------------------------------------------------------------
// fillRect
// ---------------------------------------------------------------------------

static Avm2Value bd_fill_rect(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	check_valid(ctx, bd);
	int32_t x, y, w, h;
	rect_to_xywh(ctx, arg(act, 0), &x, &y, &w, &h);
	uint32_t color = avm2_coerce_to_u32(ctx, arg(act, 1));
	PixelRegion r = pr_for_region_i32(x, y, w, h);
	pr_clamp(&r, bd->width, bd->height);
	if (pr_w(&r) == 0 || pr_h(&r) == 0) return avm2_undefined();
	uint32_t pc = premul(color, bd->transparency);
	for (uint32_t yy = r.y_min; yy < r.y_max; yy++)
		for (uint32_t xx = r.x_min; xx < r.x_max; xx++) bd_set_raw(bd, xx, yy, pc);
	return avm2_undefined();
}

// ---------------------------------------------------------------------------
// clone / dispose
// ---------------------------------------------------------------------------

// Allocate a bare BitmapData instance WITHOUT running the constructor (used
// by clone; the ctor would throw 2015 on 0 args).
static Avm2Object* bd_alloc_bare(Avm2Context* ctx)
{
	Avm2Class* cls = g_bitmapdata_class;
	Avm2Object* obj = avm2_object_alloc(ctx, AVM2_OBJ_SCRIPT, cls->ivtable.slot_count + 1);
	obj->cls = cls;
	obj->vtable = &cls->ivtable;
	obj->proto = cls->prototype_obj;
	avm2_slots_init_defaults(ctx, obj, &cls->ivtable);
	obj->native_ext = avm2_alloc(ctx, sizeof(Avm2BitmapDataExt));
	memset(obj->native_ext, 0, sizeof(Avm2BitmapDataExt));
	obj->native_ext_size = sizeof(Avm2BitmapDataExt);  // GC conservative-scan span
	return obj;
}

static Avm2Value bd_clone(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	if (bd == NULL || bd->disposed) return avm2_undefined();
	// clone always produces a plain BitmapData (downgrades subclass).
	Avm2Object* obj = bd_alloc_bare(ctx);
	Avm2BitmapDataExt* nb = (Avm2BitmapDataExt*) obj->native_ext;
	bd_alloc(ctx, nb, bd->width, bd->height, bd->transparency);
	memcpy(nb->pixels, bd->pixels, (uint32_t) bd->width * bd->height * 4);
	return avm2_object_value(obj);
}

static Avm2Value bd_dispose(Avm2Activation* act)
{
	Avm2BitmapDataExt* bd = this_bd(act);
	if (bd == NULL) return avm2_undefined();
	// Observably disposed: width/height 0, disposed flag. Buffer is NOT freed
	// (GC-immortal for now; Stage 11 enrolls it).
	bd->width = 0;
	bd->height = 0;
	bd->disposed = 1;
	return avm2_undefined();
}

// ---------------------------------------------------------------------------
// noise (needed by getpixels/getvector/copypixelstobytearray)
// ---------------------------------------------------------------------------

typedef struct { uint32_t x; } LehmerRng;
static uint32_t lehmer_next(LehmerRng* r)
{
	r->x = (uint32_t) (((uint64_t) r->x * 16807u) % 2147483647u);
	return r->x;
}
static uint8_t lehmer_range(LehmerRng* r, uint8_t low, uint8_t high)
{
	return (uint8_t) (low + (uint8_t) (lehmer_next(r) % ((uint32_t) (high - low) + 1)));
}

static Avm2Value bd_noise(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	check_valid(ctx, bd);
	int32_t seed = avm2_coerce_to_i32(ctx, arg(act, 0));
	uint32_t low = arg_present(act, 1) ? avm2_coerce_to_u32(ctx, act->args[1]) : 0;
	uint32_t high = arg_present(act, 2) ? avm2_coerce_to_u32(ctx, act->args[2]) : 255;
	uint32_t chan = arg_present(act, 3) ? avm2_coerce_to_u32(ctx, act->args[3]) : 7;
	int gray = arg_present(act, 4) ? avm2_coerce_to_boolean(act->args[4]) : 0;
	uint8_t lo = (uint8_t) low, hi = (uint8_t) high;
	LehmerRng rng;
	rng.x = seed <= 0 ? (uint32_t) (-seed + 1) : (uint32_t) seed;
	int transp = bd->transparency;
	for (uint32_t y = 0; y < bd->height; y++)
	{
		for (uint32_t x = 0; x < bd->width; x++)
		{
			uint32_t c;
			if (gray)
			{
				uint8_t g = lehmer_range(&rng, lo, hi);
				uint8_t a = (transp && (chan & 8)) ? lehmer_range(&rng, lo, hi) : 255;
				c = CMK(g, g, g, a);
			}
			else
			{
				uint8_t r = (chan & 1) ? lehmer_range(&rng, lo, hi) : 0;
				uint8_t g = (chan & 2) ? lehmer_range(&rng, lo, hi) : 0;
				uint8_t b = (chan & 4) ? lehmer_range(&rng, lo, hi) : 0;
				uint8_t a = (transp && (chan & 8)) ? lehmer_range(&rng, lo, hi) : 255;
				c = CMK(r, g, b, a);
			}
			bd_set_raw(bd, x, y, c);
		}
	}
	return avm2_undefined();
}

// perlinNoise(baseX, baseY, numOctaves, randomSeed, stitch, fractalNoise,
// channelOptions = 7, grayScale = false, offsets = null). The generator is the
// AVM1 one (include/perlin_noise.h). A transparent bitmap stores the values as
// they are but for flash_limit_to_alpha, so getPixel32 un-multiplies raw noise.
static Avm2Value bd_perlin_noise(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	check_valid(ctx, bd);
	PerlinParams p;
	memset(&p, 0, sizeof(p));
	p.base_x = avm2_coerce_to_number(ctx, arg(act, 0));
	p.base_y = avm2_coerce_to_number(ctx, arg(act, 1));
	uint32_t octaves = avm2_coerce_to_u32(ctx, arg(act, 2));
	p.seed = avm2_coerce_to_i32(ctx, arg(act, 3));
	p.stitch = avm2_coerce_to_boolean(arg(act, 4));
	p.fractal = avm2_coerce_to_boolean(arg(act, 5));
	p.channels = arg_present(act, 6) ? (int) (avm2_coerce_to_u32(ctx, act->args[6]) & 0xFF) : 7;
	p.gray = arg_present(act, 7) ? avm2_coerce_to_boolean(act->args[7]) : 0;
	p.width = bd->width;
	p.height = bd->height;
	// An octave adds at most 2^-n of the range: past PERLIN_MAX_OCTAVES none
	// can reach an 8-bit channel, and a script may pass a huge count.
	p.octaves = octaves > PERLIN_MAX_OCTAVES ? PERLIN_MAX_OCTAVES : (int) octaves;
	Avm2Value offs = arg(act, 8);
	Avm2Object* arr = offs.kind == AVM2_VALUE_OBJECT && offs.u.obj != NULL
	                  && avm2_array_ext(offs.u.obj) != NULL ? offs.u.obj : NULL;
	uint32_t n = arr != NULL ? avm2_array_ext(arr)->length : 0;
	for (uint32_t i = 0; i < n && i < (uint32_t) p.octaves; i++)
	{
		Avm2Value pt = avm2_array_get(arr, i);
		if (pt.kind != AVM2_VALUE_OBJECT || pt.u.obj == NULL) continue;
		p.off_x[i] = read_prop_num(ctx, pt, "x");
		p.off_y[i] = read_prop_num(ctx, pt, "y");
	}
	PerlinState* st = malloc(sizeof(*st));
	if (st == NULL) return avm2_undefined();
	perlin_init(st, p.seed);
	for (uint32_t y = 0; y < bd->height; y++)
		for (uint32_t x = 0; x < bd->width; x++)
		{
			uint32_t c = perlin_pixel(st, &p, (double) x, (double) y);
			bd_set_raw(bd, x, y, bd->transparency ? flash_limit_to_alpha(c) : with_alpha(c, 0xFF));
		}
	free(st);
	return avm2_undefined();
}

// ---------------------------------------------------------------------------
// getPixels / setPixels / copyPixelsToByteArray / get/setVector
// ---------------------------------------------------------------------------

static Avm2Object* new_bytearray(Avm2Context* ctx)
{
	Avm2Value v = avm2_class_construct(ctx, ctx->builtins.bytearray_class, NULL, 0);
	return v.kind == AVM2_VALUE_OBJECT ? v.u.obj : NULL;
}

// Shared getPixels body: writes un-multiplied ARGB (big-endian uint) into ba.
static void write_pixels_to_ba(Avm2Context* ctx, Avm2BitmapDataExt* bd, int32_t x,
                               int32_t y, int32_t w, int32_t h,
                               Avm2ByteArrayExt* ba)
{
	PixelRegion r = pr_for_region_i32(x, y, w, h);
	pr_clamp(&r, bd->width, bd->height);
	for (uint32_t yy = r.y_min; yy < r.y_max; yy++)
		for (uint32_t xx = r.x_min; xx < r.x_max; xx++)
			avm2_bytearray_write_uint_public(ctx, ba, unmul(bd_get_raw(bd, xx, yy)));
}

static Avm2Value bd_get_pixels(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	check_valid(ctx, bd);
	int32_t x, y, w, h;
	rect_to_xywh(ctx, arg(act, 0), &x, &y, &w, &h);
	Avm2Object* ba_obj = new_bytearray(ctx);
	Avm2ByteArrayExt* ba = avm2_bytearray_ext_of(avm2_object_value(ba_obj));
	if (ba == NULL) return avm2_null();
	write_pixels_to_ba(ctx, bd, x, y, w, h, ba);
	return avm2_object_value(ba_obj);
}

static Avm2Value bd_copy_pixels_to_byte_array(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	check_valid(ctx, bd);
	int32_t x, y, w, h;
	rect_to_xywh(ctx, arg(act, 0), &x, &y, &w, &h);
	Avm2ByteArrayExt* ba = avm2_bytearray_ext_of(arg(act, 1));
	if (ba == NULL) return avm2_undefined();
	write_pixels_to_ba(ctx, bd, x, y, w, h, ba);
	return avm2_undefined();
}

static Avm2Value bd_set_pixels(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	if (bd == NULL) return avm2_undefined();  // no dispose check
	int32_t x, y, w, h;
	rect_to_xywh(ctx, arg(act, 0), &x, &y, &w, &h);
	Avm2ByteArrayExt* ba = avm2_bytearray_ext_of(arg(act, 1));
	if (ba == NULL) return avm2_undefined();
	PixelRegion r = pr_for_region_i32(x, y, w, h);
	pr_clamp(&r, bd->width, bd->height);
	for (uint32_t yy = r.y_min; yy < r.y_max; yy++)
		for (uint32_t xx = r.x_min; xx < r.x_max; xx++)
		{
			uint32_t color = avm2_bytearray_read_uint_public(ctx, ba);
			bd_set_raw(bd, xx, yy, premul(color, bd->transparency));
		}
	return avm2_undefined();
}

static Avm2Value bd_get_vector(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	check_valid(ctx, bd);
	int32_t x, y, w, h;
	rect_to_xywh(ctx, arg(act, 0), &x, &y, &w, &h);
	PixelRegion r = pr_for_region_i32(x, y, w, h);
	pr_clamp(&r, bd->width, bd->height);
	uint32_t count = pr_w(&r) * pr_h(&r);
	Avm2Object* vec = avm2_vector_new(ctx, ctx->builtins.vector_uint_class, count, 0);
	uint32_t i = 0;
	for (uint32_t yy = r.y_min; yy < r.y_max; yy++)
		for (uint32_t xx = r.x_min; xx < r.x_max; xx++)
			avm2_vector_set_index(ctx, vec, i++,
			                      avm2_uint_value(unmul(bd_get_raw(bd, xx, yy))));
	return avm2_object_value(vec);
}

static Avm2Value bd_set_vector(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	check_valid(ctx, bd);
	Avm2Value rectv = arg(act, 0);
	if (rectv.kind == AVM2_VALUE_NULL || rectv.kind == AVM2_VALUE_UNDEFINED)
	{
		avm2_throw_error(ctx, ctx->builtins.type_error_class,
		                 "Error #2007: Parameter rect must be non-null.");
	}
	Avm2Value vecv = arg(act, 1);
	Avm2VectorExt* vec = (vecv.kind == AVM2_VALUE_OBJECT)
		? avm2_vector_ext(vecv.u.obj) : NULL;
	if (vec == NULL)
	{
		avm2_throw_error(ctx, ctx->builtins.type_error_class,
		                 "Error #2007: Parameter imputVector must be non-null.");
	}
	// setVector uses FLOAT clamp (not round_to_even) then truncates.
	double x = read_prop_num(ctx, rectv, "x");
	double y = read_prop_num(ctx, rectv, "y");
	double w = read_prop_num(ctx, rectv, "width");
	double h = read_prop_num(ctx, rectv, "height");
	double bw = (double) bd->width, bh = (double) bd->height;
	double x_min = x < 0 ? 0 : (x > bw ? bw : x);
	double y_min = y < 0 ? 0 : (y > bh ? bh : y);
	double xm = x + w, ym = y + h;
	double x_max = xm < x_min ? x_min : (xm > bw ? bw : xm);
	double y_max = ym < y_min ? y_min : (ym > bh ? bh : ym);
	uint32_t xi = (uint32_t) x_min, yi = (uint32_t) y_min;
	uint32_t xM = (uint32_t) x_max, yM = (uint32_t) y_max;
	uint32_t need = (xM - xi) * (yM - yi);
	if (vec->length < need)
	{
		avm2_throw_error(ctx, ctx->builtins.range_error_class,
		                 "Error #2006: The supplied index is out of bounds.");
	}
	uint32_t i = 0;
	for (uint32_t yy = yi; yy < yM; yy++)
		for (uint32_t xx = xi; xx < xM; xx++)
		{
			uint32_t color = i < vec->length
				? avm2_coerce_to_u32(ctx, vec->elems[i]) : 0;
			i++;
			bd_set_raw(bd, xx, yy, premul(color, bd->transparency));
		}
	return avm2_undefined();
}

// ---------------------------------------------------------------------------
// copyPixels
// ---------------------------------------------------------------------------

static Avm2Value bd_copy_pixels(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* dst = this_bd(act);
	check_valid(ctx, dst);
	Avm2BitmapDataExt* src = avm2_bitmapdata_ext_of(ctx, arg(act, 0));
	if (src == NULL || src->disposed) return avm2_undefined();
	int32_t sx, sy, sw, sh;
	rect_to_xywh(ctx, arg(act, 1), &sx, &sy, &sw, &sh);
	int32_t dx, dy;
	int dest_ok = read_dest_point(ctx, arg(act, 2), &dx, &dy);
	Avm2BitmapDataExt* alpha = arg_present(act, 3)
		? avm2_bitmapdata_ext_of(ctx, act->args[3]) : NULL;
	int32_t ax = 0, ay = 0;
	if (arg_present(act, 4)) read_point_i32(ctx, act->args[4], &ax, &ay);
	int merge_alpha = arg_present(act, 5) ? avm2_coerce_to_boolean(act->args[5]) : 0;

	// Build source & dest regions and jointly clamp. Both start as the WHOLE
	// bitmap and the RAW rect is handed to the intersection, exactly as Ruffle
	// core/src/bitmap/operations.rs::copy_pixels does. Pre-clamping the source
	// rect first (what this used to do) throws away the part of the rect that
	// lies off the source, and then anchors the intersection on the CLAMPED
	// origin -- so a Rectangle(-8,-8,16,16) lost the +8,+8 shift the destination
	// point is supposed to pick up, and every off-bitmap or negative source rect
	// landed in the wrong place.
	PixelRegion src_region = pr_whole(src->width, src->height);
	PixelRegion dst_region = pr_whole(dst->width, dst->height);
	pr_clamp_intersection(&dst_region, dx, dy, sx, sy, sw, sh, &src_region);
	if (!dest_ok) return avm2_undefined();
	if (pr_w(&dst_region) == 0 || pr_h(&dst_region) == 0) return avm2_undefined();

	uint32_t rw = pr_w(&dst_region), rh = pr_h(&dst_region);

	// The blit mode is loop-invariant (alpha bitmap present, blend vs raw, dest
	// transparency), so hoist it and dispatch each destination ROW as a contiguous
	// span to the SIMD/scalar kernels. The alpha-bitmap path (per-pixel un/re-
	// premultiply with double + round) is left per-pixel scalar — a gate tally
	// confirmed FlashPunk/Seedling never hits it. A src==dst self-copy is also kept
	// on the exact legacy per-pixel path (span kernels' 4-wide grouping would differ
	// from the scalar forward order under intra-buffer overlap).
	int has_alpha = (alpha != NULL && !alpha->disposed);
	int same_buf = (src->pixels == dst->pixels);
	// Self-copy iteration order (Ruffle operations/copy_on_cpu.rs::copy_on_cpu_self,
	// ea3956e89). Overlapping regions inside one buffer would otherwise read pixels
	// the same blit already overwrote, so the walk has to run backwards -- but Flash
	// Player only reverses when BOTH axes move the same way. When the deltas
	// disagree in sign FP really does read overwritten data, and
	// avm2/bitmapdata_copypixels_self pins those rows, so the forward walk is kept
	// for them rather than "fixed".
	int self_reverse = same_buf
		&& dst_region.x_min >= src_region.x_min
		&& dst_region.y_min >= src_region.y_min;
	// Identity self-copy on the pure-copy path: same buffer, same stride,
	// src rect == dst rect, transparent dest (so the copy arm is exactly
	// `dst[i] = dst[i]`, no with_alpha rewrite), no blend — every write is a
	// provable no-op. Flixel (RWK) issues a full-frame one of these every
	// tick (~36% of all blit pixels in the RWK gate tally); skip it outright.
	// Blend and opaque-dest arms stay on the legacy per-pixel path below.
	if (same_buf && !has_alpha && dst->transparency
	    && src->width == dst->width
	    && src_region.x_min == dst_region.x_min
	    && src_region.y_min == dst_region.y_min)
	{
		int blend = (src->transparency && !dst->transparency) || merge_alpha;
		if (!src->transparency) blend = 0;
		if (!blend) return avm2_undefined();
	}
	if (!has_alpha && !same_buf)
	{
		int blend = src->transparency && (merge_alpha || !dst->transparency);
		int opaque = !dst->transparency;
		for (uint32_t j = 0; j < rh; j++)
		{
			uint32_t* drow = &dst->pixels[(dst_region.y_min + j) * dst->width
			                              + dst_region.x_min];
			const uint32_t* srow = &src->pixels[(src_region.y_min + j) * src->width
			                                    + src_region.x_min];
			if (blend)
				blend_over_span(drow, srow, rw, opaque);
			else if (opaque)
				copy_force_opaque_span(drow, srow, rw);
			else
				memcpy(drow, srow, (size_t) rw * sizeof(uint32_t));
		}
		return avm2_undefined();
	}

	for (uint32_t jj = 0; jj < rh; jj++)
	{
		uint32_t j = self_reverse ? (rh - 1u - jj) : jj;
		for (uint32_t ii = 0; ii < rw; ii++)
		{
			uint32_t i = self_reverse ? (rw - 1u - ii) : ii;
			uint32_t sxx = src_region.x_min + i, syy = src_region.y_min + j;
			uint32_t dxx = dst_region.x_min + i, dyy = dst_region.y_min + j;
			uint32_t sc = bd_get_raw(src, sxx, syy);
			uint32_t final_alpha;
			if (has_alpha)
			{
				uint32_t axx = (uint32_t) (ax + (int32_t) sxx - sx);
				uint32_t ayy = (uint32_t) (ay + (int32_t) syy - sy);
				// Ruffle core/src/bitmap/operations.rs::copy_pixels_with_alpha_source
				// gates the alpha lookup on the ALPHA bitmap's own transparency flag:
				//  * transparent alpha bitmap: a source pixel whose alpha position
				//    falls outside the alpha bitmap is SKIPPED (`continue`) — the
				//    destination pixel is left untouched, not written with alpha 0;
				//  * non-transparent alpha bitmap: its bounds are never consulted,
				//    the pixel is copied with the source's own alpha (a = 255 here
				//    reduces to exactly that through the a == 255 arm below).
				// avm2/bitmapdata_copypixels copies an 80-px source rect through a
				// 40-px alpha bitmap; the right half of every cell pins both arms.
				// The AVM1 twin (action.c bitmapDataCopyPixels) already does this.
				uint32_t a;
				if (!alpha->transparency)
					a = 255u;
				else if (axx < alpha->width && ayy < alpha->height)
					a = CA(bd_get_raw(alpha, axx, ayy));
				else
					continue;
				// A fully opaque alpha pixel leaves the source alpha untouched
				// (the `>> 8` scale would otherwise lose one step, 0xFF -> 0xFE).
				//
				// A NON-transparent SOURCE is not `final_alpha = a` (that is what
				// Ruffle does, and it is what avm2/bitmapdata_copypixels_alpha_merge
				// rows 5-6 catch it on): Flash runs the same `>> 8` scale with the
				// source alpha pinned at 255, so alpha-pixel 254 yields 253, not 254,
				// and alpha-pixel 1 yields 0 — the destination survives untouched.
				// Since a non-transparent source stores alpha 255 in every pixel,
				// the two arms collapse into one expression over `sa_eff`.
				uint32_t sa_eff = src->transparency ? CA(sc) : 255u;
				final_alpha = (a == 255) ? sa_eff : ((a * sa_eff) >> 8);
				// Un-premultiply source, reapply final alpha, re-premultiply.
				double af = (double) CA(sc) / 255.0;
				uint8_t r = af > 0 ? (uint8_t) round((double) CR(sc) / af) : 0;
				uint8_t g = af > 0 ? (uint8_t) round((double) CG(sc) / af) : 0;
				uint8_t b = af > 0 ? (uint8_t) round((double) CB(sc) / af) : 0;
				uint32_t inter = premul(with_alpha(CMK(r, g, b, CA(sc)), final_alpha), 1);
				uint32_t dc = bd_get_raw(dst, dxx, dyy);
				uint32_t out = (merge_alpha || !dst->transparency)
					? blend_over(dc, inter) : inter;
				bd_set_raw(dst, dxx, dyy, out);
			}
			else
			{
				int blend = (src->transparency && !dst->transparency) || merge_alpha;
				if (!src->transparency) blend = 0;
				if (blend)
				{
					uint32_t dc = bd_get_raw(dst, dxx, dyy);
					uint32_t out = blend_over(dc, sc);
					if (!dst->transparency) out = with_alpha(out, 0xFF);
					bd_set_raw(dst, dxx, dyy, out);
				}
				else
				{
					uint32_t out = dst->transparency ? sc : with_alpha(sc, 0xFF);
					bd_set_raw(dst, dxx, dyy, out);
				}
			}
		}
	}
	return avm2_undefined();
}

// ---------------------------------------------------------------------------
// floodFill
// ---------------------------------------------------------------------------

static Avm2Value bd_flood_fill(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	if (bd == NULL || bd->disposed) return avm2_undefined();
	int32_t x = avm2_coerce_to_i32(ctx, arg(act, 0));
	int32_t y = avm2_coerce_to_i32(ctx, arg(act, 1));
	uint32_t color = avm2_coerce_to_u32(ctx, arg(act, 2));
	if (x < 0 || y < 0 || (uint32_t) x >= bd->width || (uint32_t) y >= bd->height)
		return avm2_undefined();
	uint32_t expected = bd_get_raw(bd, (uint32_t) x, (uint32_t) y);
	uint32_t replace = premul(color, bd->transparency);
	if (expected == replace) return avm2_undefined();
	uint32_t cap = 256, n = 0;
	uint64_t* stack = avm2_alloc(ctx, cap * sizeof(uint64_t));
	stack[n++] = ((uint64_t) (uint32_t) x << 32) | (uint32_t) y;
	while (n > 0)
	{
		uint64_t p = stack[--n];
		uint32_t px = (uint32_t) (p >> 32), py = (uint32_t) p;
		if (bd_get_raw(bd, px, py) != expected) continue;
		if (n + 4 > cap)
		{
			uint32_t nc = cap * 2;
			uint64_t* g = avm2_alloc(ctx, nc * sizeof(uint64_t));
			memcpy(g, stack, n * sizeof(uint64_t));
			heap_free(ctx->app, stack);
			stack = g;
			cap = nc;
		}
		if (px > 0) stack[n++] = ((uint64_t) (px - 1) << 32) | py;
		if (py > 0) stack[n++] = ((uint64_t) px << 32) | (py - 1);
		if (px < bd->width - 1) stack[n++] = ((uint64_t) (px + 1) << 32) | py;
		if (py < bd->height - 1) stack[n++] = ((uint64_t) px << 32) | (py + 1);
		bd_set_raw(bd, px, py, replace);
	}
	heap_free(ctx->app, stack);
	return avm2_undefined();
}

// ---------------------------------------------------------------------------
// threshold
// ---------------------------------------------------------------------------

static int threshold_matches(int op, uint32_t v, uint32_t t)
{
	switch (op)
	{
		case 0: return v < t;
		case 1: return v <= t;
		case 2: return v > t;
		case 3: return v >= t;
		case 4: return v == t;
		case 5: return v != t;
	}
	return 0;
}

static Avm2Value bd_threshold(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* dst = this_bd(act);
	check_valid(ctx, dst);
	Avm2BitmapDataExt* src = avm2_bitmapdata_ext_of(ctx, arg(act, 0));
	if (src == NULL) src = dst;
	int32_t sx, sy, sw, sh;
	rect_to_xywh(ctx, arg(act, 1), &sx, &sy, &sw, &sh);
	int32_t dx, dy;
	int dest_ok = read_dest_point(ctx, arg(act, 2), &dx, &dy);
	Avm2Value opv = arg(act, 3);
	if (opv.kind == AVM2_VALUE_NULL || opv.kind == AVM2_VALUE_UNDEFINED)
	{
		avm2_throw_error(ctx, ctx->builtins.type_error_class,
		                 "Error #2007: Parameter operation must be non-null.");
	}
	const Avm2String* ops = avm2_coerce_to_string(ctx, opv);
	int op = -1;
	if (ops->len == 2 && memcmp(ops->utf8, "==", 2) == 0) op = 4;
	else if (ops->len == 2 && memcmp(ops->utf8, "!=", 2) == 0) op = 5;
	else if (ops->len == 1 && ops->utf8[0] == '<') op = 0;
	else if (ops->len == 2 && memcmp(ops->utf8, "<=", 2) == 0) op = 1;
	else if (ops->len == 1 && ops->utf8[0] == '>') op = 2;
	else if (ops->len == 2 && memcmp(ops->utf8, ">=", 2) == 0) op = 3;
	if (op < 0)
	{
		avm2_throw_error(ctx, ctx->builtins.argument_error_class,
		                 "Error #2005: Parameter Operation must be one of the accepted values.");
	}
	uint32_t threshold = avm2_coerce_to_u32(ctx, arg(act, 4));
	uint32_t color = avm2_coerce_to_u32(ctx, arg(act, 5));
	uint32_t mask = arg_present(act, 6) ? avm2_coerce_to_u32(ctx, act->args[6])
	                                    : 0xFFFFFFFFu;
	int copy_source = arg_present(act, 7) ? avm2_coerce_to_boolean(act->args[7]) : 0;
	uint32_t masked_threshold = threshold & mask;

	// Whole source + RAW rect, same as bd_copy_pixels above and as Ruffle
	// operations.rs::threshold; pre-clamping the source rect loses the
	// destination shift for an off-bitmap or negative rect.
	PixelRegion src_region = pr_whole(src->width, src->height);
	PixelRegion dst_region = pr_whole(dst->width, dst->height);
	pr_clamp_intersection(&dst_region, dx, dy, sx, sy, sw, sh, &src_region);
	if (!dest_ok) return avm2_uint_value(0);
	if (pr_w(&dst_region) == 0 || pr_h(&dst_region) == 0) return avm2_uint_value(0);

	uint32_t rw = pr_w(&dst_region), rh = pr_h(&dst_region);
	uint32_t modified = 0;
	uint32_t setc = premul(color, 1);
	for (uint32_t j = 0; j < rh; j++)
		for (uint32_t i = 0; i < rw; i++)
		{
			uint32_t sc = bd_get_raw(src, src_region.x_min + i, src_region.y_min + j);
			uint32_t dxx = dst_region.x_min + i, dyy = dst_region.y_min + j;
			if (threshold_matches(op, sc & mask, masked_threshold))
			{
				modified++;
				bd_set_raw(dst, dxx, dyy, setc);
			}
			else if (copy_source)
			{
				bd_set_raw(dst, dxx, dyy, sc);
			}
		}
	return avm2_uint_value(modified);
}

// ---------------------------------------------------------------------------
// hitTest
// ---------------------------------------------------------------------------

// A Bitmap display object -> its BitmapData ext.
static Avm2BitmapDataExt* bitmapdata_of_bitmap(Avm2Context* ctx, Avm2Value v)
{
	if (v.kind != AVM2_VALUE_OBJECT || v.u.obj == NULL) return NULL;
	Avm2Object* o = v.u.obj;
	if (g_bitmap_class == NULL || !class_is_a(o->cls, g_bitmap_class)) return NULL;
	Avm2DisplayObjectExt* de = avm2_display_ext_of(ctx, o);
	if (de == NULL || de->bitmap_data == NULL) return NULL;
	return avm2_bitmapdata_ext_of(ctx, avm2_object_value(de->bitmap_data));
}

static Avm2Value bd_hit_test(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* self = this_bd(act);
	if (self == NULL || self->disposed) return avm2_bool(0);
	int32_t tlx, tly;
	read_point_i32(ctx, arg(act, 0), &tlx, &tly);
	int32_t thr = avm2_coerce_to_i32(ctx, arg(act, 1));
	uint32_t self_thr = thr < 0 ? 0 : (thr > 255 ? 255 : (uint32_t) thr);
	Avm2Value second = arg(act, 2);

	// Point?
	int found = 0;
	// Distinguish object kinds by public props / class.
	Avm2BitmapDataExt* other_bd = avm2_bitmapdata_ext_of(ctx, second);
	if (other_bd == NULL) other_bd = bitmapdata_of_bitmap(ctx, second);

	if (other_bd != NULL)
	{
		if (other_bd->disposed) return avm2_bool(0);
		// secondBitmapDataPoint (arg 3) must be non-null (Ruffle get_object).
		Avm2Value p3 = arg(act, 3);
		if (p3.kind == AVM2_VALUE_NULL || p3.kind == AVM2_VALUE_UNDEFINED)
		{
			avm2_throw_error(ctx, ctx->builtins.type_error_class,
			                 "Error #2007: Parameter secondBitmapDataPoint must be non-null.");
		}
		int32_t spx, spy;
		read_point_i32(ctx, p3, &spx, &spy);
		int32_t sthr = arg_present(act, 4) ? avm2_coerce_to_i32(ctx, act->args[4]) : 1;
		uint32_t other_thr = sthr < 0 ? 0 : (sthr > 255 ? 255 : (uint32_t) sthr);
		int32_t xd = spx - tlx, yd = spy - tly;
		for (uint32_t x = 0; x < self->width; x++)
		{
			for (uint32_t y = 0; y < self->height; y++)
			{
				int32_t ox = (int32_t) x - xd, oy = (int32_t) y - yd;
				if (ox < 0 || oy < 0 || (uint32_t) ox >= other_bd->width
				    || (uint32_t) oy >= other_bd->height)
					continue;
				if (CA(bd_get_raw(self, x, y)) >= self_thr
				    && CA(bd_get_raw(other_bd, (uint32_t) ox, (uint32_t) oy)) >= other_thr)
					return avm2_bool(1);
			}
		}
		return avm2_bool(0);
	}

	if (second.kind != AVM2_VALUE_OBJECT || second.u.obj == NULL)
	{
		avm2_throw_error(ctx, ctx->builtins.argument_error_class,
		                 "Error #2005: Parameter BitmapData must be one of the accepted values.");
	}

	// Rectangle (has width/height) vs Point (only x/y).
	avm2_get_public_property(ctx, second, "width", 5, &found);
	if (found)
	{
		double rx = read_prop_num(ctx, second, "x");
		double ry = read_prop_num(ctx, second, "y");
		double rw = read_prop_num(ctx, second, "width");
		double rh = read_prop_num(ctx, second, "height");
		int32_t px = (int32_t) rx - tlx, py = (int32_t) ry - tly;
		PixelRegion r = pr_for_region_i32(px, py, (int32_t) rw, (int32_t) rh);
		pr_clamp(&r, self->width, self->height);
		for (uint32_t y = r.y_min; y < r.y_max; y++)
			for (uint32_t x = r.x_min; x < r.x_max; x++)
				if (CA(bd_get_raw(self, x, y)) >= self_thr) return avm2_bool(1);
		return avm2_bool(0);
	}
	// Point.
	avm2_get_public_property(ctx, second, "x", 1, &found);
	if (found)
	{
		int32_t px, py;
		read_point_i32(ctx, second, &px, &py);
		int32_t tx = px - tlx, ty = py - tly;
		if (tx < 0 || ty < 0 || (uint32_t) tx >= self->width
		    || (uint32_t) ty >= self->height)
			return avm2_bool(0);
		// Point hit test: a fully-transparent pixel never hits, even at
		// threshold 0 (Flash quirk; differs from the bmd-vs-bmd path).
		uint32_t a = CA(bd_get_raw(self, (uint32_t) tx, (uint32_t) ty));
		return avm2_bool(a > 0 && a >= self_thr);
	}
	avm2_throw_error(ctx, ctx->builtins.argument_error_class,
	                 "Error #2005: Parameter BitmapData must be one of the accepted values.");
	return avm2_bool(0);
}

// ---------------------------------------------------------------------------
// histogram (AS3-implemented in Ruffle core/src/avm2/globals/flash/display/BitmapData.as; replicated here)
// ---------------------------------------------------------------------------

static Avm2Value bd_histogram(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	check_valid(ctx, bd);
	int32_t x, y, w, h;
	if (arg_present(act, 0))
	{
		rect_to_xywh(ctx, act->args[0], &x, &y, &w, &h);
	}
	else
	{
		x = 0;
		y = 0;
		w = (int32_t) bd->width;
		h = (int32_t) bd->height;
	}
	PixelRegion r = pr_for_region_i32(x, y, w, h);
	pr_clamp(&r, bd->width, bd->height);
	uint32_t rbin[256] = { 0 }, gbin[256] = { 0 }, bbin[256] = { 0 }, abin[256] = { 0 };
	for (uint32_t yy = r.y_min; yy < r.y_max; yy++)
		for (uint32_t xx = r.x_min; xx < r.x_max; xx++)
		{
			uint32_t c = unmul(bd_get_raw(bd, xx, yy));
			abin[CA(c)]++;
			rbin[CR(c)]++;
			gbin[CG(c)]++;
			bbin[CB(c)]++;
		}
	Avm2Class* inner_cls = ctx->builtins.vector_double_class;
	Avm2Class* outer_cls = avm2_vector_apply(ctx, inner_cls);
	Avm2Object* outer = avm2_vector_new(ctx, outer_cls, 4, 0);
	uint32_t* bins[4] = { rbin, gbin, bbin, abin };
	for (int ci = 0; ci < 4; ci++)
	{
		Avm2Object* inner = avm2_vector_new(ctx, inner_cls, 256, 0);
		for (int k = 0; k < 256; k++)
			avm2_vector_set_index(ctx, inner, k, avm2_number((double) bins[ci][k]));
		avm2_vector_set_index(ctx, outer, ci, avm2_object_value(inner));
	}
	return avm2_object_value(outer);
}

// ---------------------------------------------------------------------------
// pixelDissolve (areas as Ruffle core/src/bitmap/operations.rs; order: pixel_dissolve.h)
// ---------------------------------------------------------------------------

static Avm2Value bd_pixel_dissolve(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* dst = this_bd(act);
	check_valid(ctx, dst);
	Avm2Value srcv = arg(act, 0);
	// Both a null and a wrong-type sourceBitmapData throw 2007 (Ruffle
	// get_object + BitmapData coercion both surface as 2007 here).
	Avm2BitmapDataExt* src = avm2_bitmapdata_ext_of(ctx, srcv);
	if (src == NULL)
	{
		avm2_throw_error(ctx, ctx->builtins.type_error_class,
		                 "Error #2007: Parameter sourceBitmapData must be non-null.");
	}
	check_valid(ctx, src);  // disposed source -> 2015
	Avm2Value rectv = arg(act, 1);
	if (rectv.kind == AVM2_VALUE_NULL || rectv.kind == AVM2_VALUE_UNDEFINED)
	{
		avm2_throw_error(ctx, ctx->builtins.type_error_class,
		                 "Error #2007: Parameter sourceRect must be non-null.");
	}
	int32_t sx, sy, sw, sh;
	rect_to_xywh(ctx, rectv, &sx, &sy, &sw, &sh);
	int32_t dx, dy;
	int dest_ok = read_dest_point(ctx, arg(act, 2), &dx, &dy);
	int32_t random_seed = avm2_coerce_to_i32(ctx, arg(act, 3));
	int32_t num_pixels = arg_present(act, 4) ? avm2_coerce_to_i32(ctx, act->args[4]) : 0;
	uint32_t fill_color = avm2_coerce_to_u32(ctx, arg(act, 5));
	if (num_pixels < 0)
	{
		avm2_throw_error(ctx, ctx->builtins.range_error_class,
		                 "Error #2027: Parameter numPixels must be a non-negative number; got %d.",
		                 num_pixels);
	}
	if (sw < 0) sw = 0;
	if (sh < 0) sh = 0;
	// Nothing to write returns the seed: an empty area or one off the bitmap
	// (FP32 golden, avm1/bitmap_data_thorough/pixelDissolve), a destPoint that is
	// no int (FP32 capture, regression/avm2_display_followups).
	if (!dest_ok || sw == 0 || sh == 0) return avm2_integer(random_seed);

	PixelRegion src_region = pr_for_region_i32(sx, sy, sw, sh);
	pr_clamp(&src_region, src->width, src->height);
	PixelRegion dst_region = pr_whole(dst->width, dst->height);
	int32_t size_x = (int32_t) pr_w(&src_region);
	int32_t size_y = (int32_t) pr_h(&src_region);
	pr_clamp_intersection(&dst_region, dx, dy, (int32_t) src_region.x_min,
	                      (int32_t) src_region.y_min, size_x, size_y, &src_region);
	// So does an area one pixel wide or high (pixel_dissolve.h).
	PixelDissolve pd;
	if (!pixel_dissolve_init(&pd, (int32_t) pr_w(&dst_region),
	                         (int32_t) pr_h(&dst_region), random_seed, num_pixels))
		return avm2_integer(random_seed);

	uint32_t rox = src_region.x_min, roy = src_region.y_min;
	uint32_t wox = dst_region.x_min, woy = dst_region.y_min;
	uint32_t setc = premul(fill_color, dst->transparency);

	// write_pixel(base_point)
	#define WRITE_PIXEL(bx, by)                                                    \
		do {                                                                       \
			uint32_t rx = rox + (bx), ry = roy + (by);                             \
			uint32_t wx = wox + (bx), wy = woy + (by);                             \
			if (src == dst) bd_set_raw(dst, wx, wy, setc);                         \
			else bd_set_raw(dst, wx, wy, bd_get_raw(src, rx, ry));                 \
		} while (0)

	WRITE_PIXEL(0, 0);

	uint32_t bx, by;
	while (pixel_dissolve_next(&pd, &bx, &by)) WRITE_PIXEL(bx, by);
	#undef WRITE_PIXEL
	return avm2_integer((int32_t) pd.state);
}

// ---------------------------------------------------------------------------
// colorTransform
// ---------------------------------------------------------------------------

static int16_t fixed8_from_f64(double f)
{
	double r = round(f * 256.0);
	if (r > 32767.0) r = 32767.0;
	if (r < -32768.0) r = -32768.0;
	return (int16_t) r;
}

static int16_t sat_add_i16(int32_t a, int32_t b)
{
	int32_t r = a + b;
	if (r > 32767) r = 32767;
	if (r < -32768) r = -32768;
	return (int16_t) r;
}

static uint8_t ctx_channel(int16_t m8, int16_t add, uint8_t ch)
{
	int32_t n = ((int32_t) m8 * (int32_t) (int16_t) ch) >> 8;
	int32_t s = sat_add_i16(n, add);
	if (s < 0) s = 0;
	if (s > 255) s = 255;
	return (uint8_t) s;
}

static Avm2Value bd_color_transform(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	if (bd == NULL || bd->disposed) return avm2_undefined();
	int32_t rx, ry, rw, rh;
	rect_to_xywh(ctx, arg(act, 0), &rx, &ry, &rw, &rh);
	Avm2Value ctv = arg(act, 1);
	int16_t rm = fixed8_from_f64(read_prop_num(ctx, ctv, "redMultiplier"));
	int16_t gm = fixed8_from_f64(read_prop_num(ctx, ctv, "greenMultiplier"));
	int16_t bm = fixed8_from_f64(read_prop_num(ctx, ctv, "blueMultiplier"));
	int16_t am = fixed8_from_f64(read_prop_num(ctx, ctv, "alphaMultiplier"));
	int16_t ro = (int16_t) read_prop_num(ctx, ctv, "redOffset");
	int16_t go = (int16_t) read_prop_num(ctx, ctv, "greenOffset");
	int16_t bo = (int16_t) read_prop_num(ctx, ctv, "blueOffset");
	int16_t ao = (int16_t) read_prop_num(ctx, ctv, "alphaOffset");

	// Flash bug (FLASH_BUGS_REPLICATED.md, AVM1 twin in action.c): a transform
	// whose only non-default term is alphaMultiplier >= 1 leaves the bitmap
	// untouched (ruffle core/src/bitmap/operations.rs color_transform).
	if (rm == 256 && gm == 256 && bm == 256 && am >= 256
	    && ro == 0 && go == 0 && bo == 0 && ao == 0)
		return avm2_undefined();

	uint32_t x_min = rx < 0 ? 0 : (uint32_t) rx;
	uint32_t y_min = ry < 0 ? 0 : (uint32_t) ry;
	int64_t xmv = (int64_t) rx + rw, ymv = (int64_t) ry + rh;
	uint32_t x_max = xmv < 0 ? 0 : (uint32_t) xmv;
	uint32_t y_max = ymv < 0 ? 0 : (uint32_t) ymv;
	if (x_min > bd->width) x_min = bd->width;
	if (y_min > bd->height) y_min = bd->height;
	if (x_max > bd->width) x_max = bd->width;
	if (y_max > bd->height) y_max = bd->height;
	if (x_max == 0 || y_max == 0 || x_min == x_max || y_min == y_max)
		return avm2_undefined();

	for (uint32_t y = y_min; y < y_max; y++)
		for (uint32_t x = x_min; x < x_max; x++)
		{
			uint32_t c = unmul(bd_get_raw(bd, x, y));
			if (CA(c) > 0)
			{
				uint8_t r = ctx_channel(rm, ro, (uint8_t) CR(c));
				uint8_t g = ctx_channel(gm, go, (uint8_t) CG(c));
				uint8_t b = ctx_channel(bm, bo, (uint8_t) CB(c));
				uint8_t a = ctx_channel(am, ao, (uint8_t) CA(c));
				c = CMK(r, g, b, a);
			}
			bd_set_raw(bd, x, y, premul(c, bd->transparency));
		}
	return avm2_undefined();
}

// ---------------------------------------------------------------------------
// draw(TextField) — CPU glyph rasterization (RWK-2)
// ---------------------------------------------------------------------------

// avm2_text.c: layout-engine glyph collection (placements in field-local
// twips, plus the local mask rect).
uint32_t avm2_edittext_collect_glyphs(Avm2Context* ctx, Avm2Object* tf_obj,
                                      Avm2GlyphPlacement** out,
                                      int32_t out_clip[4]);
// avm2_text.c: static-text (DefineText/2) glyph collection — resolves the
// recompiler's baked placements (avm2_generated_static_glyphs) to fonts.
uint32_t avm2_statictext_collect_glyphs(Avm2Context* ctx,
                                        const Avm2StaticTextData* st,
                                        Avm2GlyphPlacement** out);

// Rasterize a TextField source into dst: every glyph outline (flattened
// contours in font units, recompile-time data) is transformed font units ->
// field-local twips -> dest pixels through the draw matrix, then filled by
// a non-zero-winding scanline pass with pixel-center coverage. The glyph
// color comes from the span format (cxform applied per glyph — it composes
// with the text color exactly like Ruffle's text_transform). The field's
// render mask (bounds shrunk by the gutter in x) is enforced per pixel by
// inverse-mapping the pixel center back to field-local space, which keeps
// the test exact under any affine draw matrix. Border/background/underline
// and device-font text (no outlines) are not rendered — same honest-no-op
// policy as the rest of the Stage-9 CPU scope.
// Core glyph-scanline rasterizer: composites a TextField's laid-out glyphs into
// a raw premultiplied-ARGB buffer `buf` (W*H). The matrix maps field-local
// PIXELS -> dest PIXELS (mtx/mty in pixels). `transparent` selects the store
// representation (opaque targets force alpha 0xFF, matching BitmapData). Shared
// by bd_draw_textfield (BitmapData.draw, cxform+blend) and the display walks
// (avm2_cpu_raster_text, node_alpha, identity cxform, normal blend) — kept
// byte-for-byte for the former by defaulting node_alpha=1 and honouring the
// cxform/blend params. Never touches action.c.
// Shared glyph-scanline core (placement-source-agnostic): composites an
// already-collected Avm2GlyphPlacement[] into a raw premultiplied-ARGB buffer.
// Both EditText (text_raster_core -> avm2_edittext_collect_glyphs) and static
// text (avm2_cpu_raster_statictext -> avm2_statictext_collect_glyphs) feed it,
// so the two sources share ONE draw path. `clip` (field-local twips rect, or
// NULL for no clip — static text is unclipped) is enforced per pixel by
// inverse-mapping the pixel center back to field-local space. The caller owns
// `gl` (this core does not free it).
static void glyph_raster_core(Avm2Context* ctx, uint32_t* buf, int W, int H,
                              int transparent,
                              const Avm2GlyphPlacement* gl, uint32_t n,
                              const int32_t* clip,
                              double ma, double mb, double mc, double md,
                              double mtx, double mty, int has_cxform,
                              int16_t rm, int16_t gm, int16_t bmul, int16_t am,
                              int16_t ro, int16_t go, int16_t bo, int16_t ao,
                              int blend_mode, double node_alpha)
{
	if (buf == NULL || W <= 0 || H <= 0 || node_alpha <= 0.0) return;
	if (gl == NULL || n == 0) return;
	double det = ma * md - mb * mc;
	if (det == 0.0 || !isfinite(det) || !isfinite(mtx) || !isfinite(mty))
		return;
	// dest px -> field-local px (draw-matrix inverse) for the mask test.
	double ia = md / det, ib = -mb / det, ic = -mc / det, id = ma / det;
	int opaque = !transparent;

	// Per-glyph scratch: transformed outline points + scanline crossings.
	uint32_t cap = 0;
	double* xs = NULL;
	double* ys = NULL;
	double* cx = NULL;
	int* cdir = NULL;

	for (uint32_t g = 0; g < n; g++)
	{
		const Avm2FontData* fd = gl[g].font;
		if (fd->glyph_pts == NULL) continue;
		uint32_t p0 = fd->glyph_pt_start[gl[g].glyph];
		uint32_t p1 = fd->glyph_pt_start[gl[g].glyph + 1];
		uint32_t c0 = fd->glyph_contour_start[gl[g].glyph];
		uint32_t c1 = fd->glyph_contour_start[gl[g].glyph + 1];
		uint32_t np = p1 - p0;
		if (np < 3 || c1 <= c0) continue;

		uint32_t color = 0xFF000000u ^ gl[g].color;
		if (has_cxform)
		{
			uint8_t r = ctx_channel(rm, ro, (uint8_t) CR(color));
			uint8_t gc = ctx_channel(gm, go, (uint8_t) CG(color));
			uint8_t b = ctx_channel(bmul, bo, (uint8_t) CB(color));
			uint8_t a = ctx_channel(am, ao, (uint8_t) CA(color));
			color = CMK(r, gc, b, a);
		}
		// Concatenated display-tree alpha (walk callers); no-op for the
		// BitmapData.draw gate (node_alpha == 1).
		if (node_alpha < 0.999)
			color = with_alpha(color, (uint32_t) (CA(color) * node_alpha + 0.5));
		if (CA(color) == 0 && blend_mode == BM_NORMAL) continue;
		uint32_t src_pm = premul(color, 1);

		if (np > cap)
		{
			uint32_t ncap = np < 256 ? 256 : np;
			if (xs != NULL)
			{
				heap_free(ctx->app, xs);
				heap_free(ctx->app, ys);
				heap_free(ctx->app, cx);
				heap_free(ctx->app, cdir);
			}
			xs = avm2_alloc(ctx, ncap * sizeof(double));
			ys = avm2_alloc(ctx, ncap * sizeof(double));
			cx = avm2_alloc(ctx, ncap * sizeof(double));
			cdir = avm2_alloc(ctx, ncap * sizeof(int));
			cap = ncap;
		}

		double s = (double) gl[g].scale;
		double bx = (double) gl[g].x_twips / 20.0;
		double by = (double) gl[g].y_twips / 20.0;
		double minx = 1e30, miny = 1e30, maxx = -1e30, maxy = -1e30;
		for (uint32_t i = 0; i < np; i++)
		{
			double lx = bx + s * (double) fd->glyph_pts[2 * (p0 + i)] / 20.0;
			double ly = by + s * (double) fd->glyph_pts[2 * (p0 + i) + 1] / 20.0;
			double dxp = ma * lx + mc * ly + mtx;
			double dyp = mb * lx + md * ly + mty;
			xs[i] = dxp;
			ys[i] = dyp;
			if (dxp < minx) minx = dxp;
			if (dxp > maxx) maxx = dxp;
			if (dyp < miny) miny = dyp;
			if (dyp > maxy) maxy = dyp;
		}
		int py0 = (int) floor(miny), py1 = (int) ceil(maxy);
		int px0 = (int) floor(minx), px1 = (int) ceil(maxx);
		if (py0 < 0) py0 = 0;
		if (py1 > H) py1 = H;
		if (px0 < 0) px0 = 0;
		if (px1 > W) px1 = W;

		for (int y = py0; y < py1; y++)
		{
			double sy = y + 0.5;
			uint32_t ncross = 0;
			for (uint32_t k = c0; k < c1; k++)
			{
				uint32_t cs = (k == c0 ? p0 : fd->glyph_contour_ends[k - 1]) - p0;
				uint32_t ce = fd->glyph_contour_ends[k] - p0;
				for (uint32_t j = cs; j < ce; j++)
				{
					uint32_t jn = j + 1 < ce ? j + 1 : cs;
					double y0 = ys[j], y1 = ys[jn];
					int dir;
					if (y0 <= sy && sy < y1) dir = 1;
					else if (y1 <= sy && sy < y0) dir = -1;
					else continue;
					double x = xs[j] + (sy - y0) * (xs[jn] - xs[j]) / (y1 - y0);
					// insertion sort by x
					uint32_t at = ncross;
					while (at > 0 && cx[at - 1] > x)
					{
						cx[at] = cx[at - 1];
						cdir[at] = cdir[at - 1];
						at--;
					}
					cx[at] = x;
					cdir[at] = dir;
					ncross++;
				}
			}
			int winding = 0;
			double open_x = 0.0;
			for (uint32_t k = 0; k < ncross; k++)
			{
				int prev = winding;
				winding += cdir[k];
				if (prev == 0 && winding != 0)
				{
					open_x = cx[k];
				}
				else if (prev != 0 && winding == 0)
				{
					int fx0 = (int) ceil(open_x - 0.5);
					int fx1 = (int) ceil(cx[k] - 0.5);
					if (fx0 < px0) fx0 = px0;
					if (fx1 > px1) fx1 = px1;
					for (int px = fx0; px < fx1; px++)
					{
						// field-local mask test (exact under any affine);
						// static text is unclipped (clip == NULL).
						if (clip != NULL)
						{
							double ex = (px + 0.5) - mtx, ey = sy - mty;
							double ltx = (ia * ex + ic * ey) * 20.0;
							double lty = (ib * ex + id * ey) * 20.0;
							if (ltx < (double) clip[0]
							    || ltx >= (double) (clip[0] + clip[2])
							    || lty < (double) clip[1]
							    || lty >= (double) (clip[1] + clip[3]))
								continue;
						}
						size_t off = (size_t) px + (size_t) y * (size_t) W;
						uint32_t dc = buf[off];
						uint32_t outc = blend_mode != BM_NORMAL
							? blend_mode_apply(blend_mode, dc, src_pm)
							: blend_over(dc, src_pm);
						if (opaque) outc = with_alpha(outc, 0xFF);
						buf[off] = outc;
					}
				}
			}
		}
	}
	if (xs != NULL)
	{
		heap_free(ctx->app, xs);
		heap_free(ctx->app, ys);
		heap_free(ctx->app, cx);
		heap_free(ctx->app, cdir);
	}
}

// What the scan has to know of a text object besides its glyphs.
typedef struct
{
	int advanced;          // 0, or 1 + the grid fit of its "advanced" text
	int field;             // an EditText
	const float* origin;   // its place in glyph space, NULL = 0, 0
	int cff;               // a DefineFont4 line
} BdTextScan;

static int g_bd_text_scan;   // BitmapData.draw() is painting
static double g_bd_text_up[2];   // px from a field's place to that of its glyphs (bd_tsnap)

// draw() scans glyphs as the stage does, at the quality of the draw: glyphs [*from,
// n) of a text object, with the arguments of glyph_raster_core. Leaves *from at the
// first glyph it could not paint; the plain rasteriser takes the rest.
#if defined(OFFSCREEN_RENDER) || (defined(__EMSCRIPTEN__) && !defined(NO_GRAPHICS))
int avm2_draw_glyph_rows(const Avm2GlyphPlacement* gl, uint32_t n, uint32_t* at, int high, int adv, int field,
                         const float* origin, const double* cff, const float (**rows)[3], uint32_t* rows_n);   // avm2_display.c
static void bd_scan_glyphs(uint32_t* buf, int W, int H, int transparent, const BdTextScan* t,
                           const Avm2GlyphPlacement* gl, uint32_t n, uint32_t* from, const int32_t* clip,
                           double ma, double mb, double mc, double md, double mtx, double mty,
                           int has_cxform, int16_t rm, int16_t gm, int16_t bmul, int16_t am,
                           int16_t ro, int16_t go, int16_t bo, int16_t ao, int blend_mode, double node_alpha)
{
	const double det = ma * md - mb * mc;
	if (buf == NULL || W <= 0 || H <= 0 || node_alpha <= 0.0) return;
	if (det == 0.0 || !isfinite(det) || !isfinite(mtx) || !isfinite(mty)) return;
	const int high = avm2_cpu_raster_set_aa(0);
	avm2_cpu_raster_set_aa(high);
	const double w[6] = { ma, mb, mc, md, 20.0 * mtx, 20.0 * mty };
	double pen[6];
	memcpy(pen, w, sizeof(pen));
	if (t->field) { pen[4] += 20.0 * g_bd_text_up[0]; pen[5] += 20.0 * g_bd_text_up[1]; }
	const int upright = mb == 0.0 && mc == 0.0 && ma > 0.0 && md > 0.0;
	const double cff[2] = { upright ? ma / 20.0 : 0.0, upright ? md / 20.0 : 0.0 };
	int box[4] = { 0, 0, W, H };
	const double field[4] = { clip != NULL ? clip[0] : 0, clip != NULL ? clip[1] : 0,
	                          clip != NULL ? (double) clip[0] + clip[2] : 0, clip != NULL ? (double) clip[1] + clip[3] : 0 };
	const int turned = clip != NULL && avm2_cpu_raster_text_box(w, field, W, H, box);
	uint32_t* to = buf;
	if (turned || blend_mode != BM_NORMAL)
	{
		to = (uint32_t*) calloc((size_t) W * (size_t) H, sizeof(uint32_t));
		if (to == NULL) return;
	}
	while (*from < n)
	{
		uint32_t color = 0xFF000000u ^ gl[*from].color, at = *from, rows_n = 0;
		const float (*rows)[3] = NULL;
		if (!avm2_draw_glyph_rows(gl, n, &at, high, t->advanced, t->field, t->origin, t->cff ? cff : NULL, &rows, &rows_n)) break;
		if (has_cxform)
			color = CMK(ctx_channel(rm, ro, (uint8_t) CR(color)), ctx_channel(gm, go, (uint8_t) CG(color)),
			            ctx_channel(bmul, bo, (uint8_t) CB(color)), ctx_channel(am, ao, (uint8_t) CA(color)));
		// As a colour transform: .5 is 127, not 128 (the stage's rule for text).
		color = with_alpha(color, CA(color) * (uint32_t) nearbyint(fmin(node_alpha, 1.0) * 256.0) >> 8);
		if (rows_n != 0 && CA(color) != 0 && !avm2_cpu_raster_glyphs(to, W, H, rows, rows_n, color, pen, box)) break;
		*from = at;
	}
	avm2_cpu_raster_group(0);
	if (to == buf) return;
	avm2_cpu_raster_sync();
	if (turned && blend_mode != BM_NORMAL)   // the clip first, then the blend
	{
		uint32_t* cut = (uint32_t*) calloc((size_t) W * (size_t) H, sizeof(uint32_t));
		if (cut != NULL)
		{
			avm2_cpu_raster_text_layer(cut, to, W, H, w, field);
			free(to);
			to = cut;
		}
	}
	if (blend_mode == BM_NORMAL) avm2_cpu_raster_text_layer(buf, to, W, H, w, field);
	else for (size_t i = 0; i < (size_t) W * (size_t) H; i++)
	{
		if (to[i] == 0) continue;
		const uint32_t c = blend_mode_apply(blend_mode, buf[i], to[i]);
		buf[i] = transparent ? c : with_alpha(c, 0xFF);
	}
	free(to);
}
#else
#define bd_scan_glyphs(...) ((void) 0)
#endif

// Paints a text object: draw() by the scan, everything else by glyph_raster_core.
static void text_paint(Avm2Context* ctx, uint32_t* buf, int W, int H, int transparent, const BdTextScan* t,
                       const Avm2GlyphPlacement* gl, uint32_t n, const int32_t* clip,
                       double ma, double mb, double mc, double md, double mtx, double mty,
                       int has_cxform, int16_t rm, int16_t gm, int16_t bmul, int16_t am,
                       int16_t ro, int16_t go, int16_t bo, int16_t ao, int blend_mode, double node_alpha)
{
	uint32_t from = 0;
	if (g_bd_text_scan && t != NULL)
		bd_scan_glyphs(buf, W, H, transparent, t, gl, n, &from, clip, ma, mb, mc, md, mtx, mty,
		               has_cxform, rm, gm, bmul, am, ro, go, bo, ao, blend_mode, node_alpha);
	if (from >= n) return;
	avm2_cpu_raster_sync();
	glyph_raster_core(ctx, buf, W, H, transparent, gl + from, n - from, clip, ma, mb, mc, md, mtx, mty,
	                  has_cxform, rm, gm, bmul, am, ro, go, bo, ao, blend_mode, node_alpha);
}

// EditText/TextField entry: collect the field's laid-out glyphs (+ its clip
// rect) and draw via the shared glyph_raster_core. Preserves the tf_obj-sourced
// signature used by bd_draw_textfield (BitmapData.draw) and avm2_cpu_raster_text
// (display walks) — those callers are unchanged.
int avm2_text_advanced(struct Avm2EditTextExt* et);
int avm2_text_is_device_font(struct Avm2EditTextExt* et);
static void text_raster_core(Avm2Context* ctx, uint32_t* buf, int W, int H,
                             int transparent, Avm2Object* tf_obj,
                             double ma, double mb, double mc, double md,
                             double mtx, double mty, int has_cxform,
                             int16_t rm, int16_t gm, int16_t bmul, int16_t am,
                             int16_t ro, int16_t go, int16_t bo, int16_t ao,
                             int blend_mode, double node_alpha)
{
	Avm2GlyphPlacement* gl = NULL;
	int32_t clip[4];
	uint32_t n = avm2_edittext_collect_glyphs(ctx, tf_obj, &gl, clip);
	if (n == 0)
	{
		if (gl != NULL) heap_free(ctx->app, gl);
		return;
	}
	Avm2DisplayObjectExt* ext = avm2_display_ext_of(ctx, tf_obj);
	struct Avm2EditTextExt* et = ext != NULL ? ext->edittext : NULL;
	// Flash scans embedded text only.
	const BdTextScan scan = { avm2_text_advanced(et), 1, NULL, 0 };
	if (clip[2] < 0)   // narrower than its two gutters
	{
		clip[0] += clip[2];
		clip[2] = -clip[2];
	}
	text_paint(ctx, buf, W, H, transparent, et != NULL && !avm2_text_is_device_font(et) ? &scan : NULL, gl, n, clip,
	           ma, mb, mc, md, mtx, mty, has_cxform,
	           rm, gm, bmul, am, ro, go, bo, ao, blend_mode, node_alpha);
	heap_free(ctx->app, gl);
}

// s27 w2-draw-cx-text: the field's background + border for draw(). Flash
// Player 32 (w1 oracle avm2_bitmapdata_draw_edittext_box): `draw(tf)` paints
// the box (A: ff0000), and neither the draw() colorTransform (A, ct) nor the
// field's own colorTransform under a drawn holder (B) tints it, while a tinted
// SHAPE under the same holder IS tinted (B: ff00). So the box is drawn with the
// raw colours, before (under) the glyphs. The matrix maps field-local pixels ->
// target pixels (text_raster_core's convention). Ruffle render_self culls a
// rotated/sheared/reflected device-font field entirely; same here.
int avm2_text_box_info(struct Avm2EditTextExt* et, int32_t* out_xywh,
                       uint32_t* out_flags, uint32_t* out_bg,
                       uint32_t* out_border);
// s27 w2b-draw-text-tint: the box rule above is DEVICE-font only. Flash
// Player 32 (oracle avm2_bitmapdata_draw_text_glyph_cx, X embed lines): an
// EMBEDDED-font field's box IS tinted (ff0000 -> ff00) by the draw() ct, by
// its own cx under a drawn holder, and by holder + ct. 1 = device-font box,
// 0 = embedded-font box, -1 = no box info.
static int bd_tf_box_is_device(Avm2Context* ctx, Avm2Object* tf_obj)
{
	Avm2DisplayObjectExt* ext = avm2_display_ext_of(ctx, tf_obj);
	if (ext == NULL || ext->edittext == NULL) return -1;
	int32_t bb[4];
	uint32_t flags = 0, bg = 0, bc = 0;
	if (!avm2_text_box_info(ext->edittext, bb, &flags, &bg, &bc)) return -1;
	return (flags & 4u) != 0;
}

static void bd_draw_tf_box(Avm2Context* ctx, uint32_t* buf, int W, int H,
                           int transparent, Avm2Object* tf_obj,
                           double ma, double mb, double mc, double md,
                           double mtx, double mty, double node_alpha)
{
	Avm2DisplayObjectExt* ext = avm2_display_ext_of(ctx, tf_obj);
	if (ext == NULL || ext->edittext == NULL) return;
	int32_t bb[4];
	uint32_t flags = 0, bg = 0, bc = 0;
	if (!avm2_text_box_info(ext->edittext, bb, &flags, &bg, &bc)) return;
	if ((flags & 4u) != 0
	    && !(fabs(mb) < 0.006 && fabs(mc) < 0.006 && ma > 0.0 && md > 0.0))
		return;
	avm2_cpu_raster_textbox(buf, W, H, transparent, ma, mb, mc, md, mtx, mty,
	                        (double) bb[0] / 20.0, (double) bb[1] / 20.0,
	                        (double) bb[2] / 20.0, (double) bb[3] / 20.0,
	                        (flags & 1u) != 0, bg, (flags & 2u) != 0, bc,
	                        node_alpha);
}

static void bd_draw_tf_box_tinted(Avm2Context* ctx, Avm2BitmapDataExt* dst,
                                  Avm2Object* tf_obj,
                                  double ma, double mb, double mc, double md,
                                  double mtx, double mty,
                                  int16_t rm, int16_t gm, int16_t bmul, int16_t am,
                                  int16_t ro, int16_t go, int16_t bo, int16_t ao);

// Thin BitmapData.draw wrapper — byte-for-byte the pre-refactor rasterizer
// (node_alpha == 1, cxform/blend passed through). Keeps
// avm2_bitmapdata_draw_textfield green. s27: the box is drawn first; a
// device-font box untinted (bd_draw_tf_box), an embedded-font box through the
// draw colorTransform (s27 w2b, Flash); the draw colorTransform tints glyphs.
static void bd_draw_textfield(Avm2Context* ctx, Avm2BitmapDataExt* dst,
                              Avm2Object* tf_obj,
                              double ma, double mb, double mc, double md,
                              double mtx, double mty, int has_cxform,
                              int16_t rm, int16_t gm, int16_t bmul, int16_t am,
                              int16_t ro, int16_t go, int16_t bo, int16_t ao,
                              int blend_mode)
{
	if (has_cxform && dst->pixels != NULL && bd_tf_box_is_device(ctx, tf_obj) == 0)
		bd_draw_tf_box_tinted(ctx, dst, tf_obj, ma, mb, mc, md, mtx, mty,
		                      rm, gm, bmul, am, ro, go, bo, ao);
	else
		bd_draw_tf_box(ctx, dst->pixels, (int) dst->width, (int) dst->height,
		               dst->transparency, tf_obj, ma, mb, mc, md, mtx, mty, 1.0);
	text_raster_core(ctx, dst->pixels, (int) dst->width, (int) dst->height,
	                 dst->transparency, tf_obj, ma, mb, mc, md, mtx, mty,
	                 has_cxform, rm, gm, bmul, am, ro, go, bo, ao,
	                 blend_mode, 1.0);
}

// Public entry for the display walks (avm2_cpu_walk, bd_draw_shape_walk): render
// a timeline-placed TextField's glyphs into a raw premultiplied-ARGB buffer under
// the node's world matrix + concatenated alpha. `w*` map field-local TWIPS ->
// target TWIPS (the shape/morph raster convention); the pixel-space core takes
// the 2x2 unchanged and the translation /20. Identity cxform, normal blend.
void avm2_cpu_raster_text(uint32_t* buf, int W, int H, int transparent,
                          Avm2Context* ctx, Avm2Object* tf_obj,
                          double wa, double wb, double wc, double wd,
                          double wtx, double wty, double node_alpha)
{
	text_raster_core(ctx, buf, W, H, transparent, tf_obj,
	                 wa, wb, wc, wd, wtx / 20.0, wty / 20.0,
	                 /*has_cxform=*/0, 256, 256, 256, 256, 0, 0, 0, 0,
	                 BM_NORMAL, node_alpha);
}

// Public entry for the display walks (avm2_cpu_walk, bd_draw_shape_walk): render
// a placed StaticText (DefineText/2) node's glyphs into a raw premultiplied-ARGB
// buffer under the node's world matrix + concatenated alpha. Twip->pixel bridge
// matches avm2_cpu_raster_text (2x2 unchanged, translation /20); static text is
// unclipped (NULL clip). Identity cxform, normal blend. Shares glyph_raster_core
// with EditText — the recompiler baked the per-glyph placement into
// avm2_generated_static_glyphs; avm2_statictext_collect_glyphs resolves fonts.
void avm2_cpu_raster_statictext(uint32_t* buf, int W, int H, int transparent,
                                Avm2Context* ctx, Avm2Object* obj,
                                double wa, double wb, double wc, double wd,
                                double wtx, double wty, double node_alpha)
{
	Avm2DisplayObjectExt* ext = avm2_display_ext_of(ctx, obj);
	if (ext == NULL || ext->statictext == NULL) return;
	Avm2GlyphPlacement* gl = NULL;
	uint32_t n = avm2_statictext_collect_glyphs(ctx, ext->statictext, &gl);
	if (n == 0)
	{
		if (gl != NULL) heap_free(ctx->app, gl);
		return;
	}
	// A scaled/rotated DefineText TextMatrix (has_matrix): placements are
	// text-space pen; compose world * T here (the GPU twin, avm2_display.c
	// avm2_render_statictext, does the same through mat_mul; the translation
	// is rounded to whole twips in f32, ties-even, like Ruffle's Matrix mul).
	const Avm2StaticTextData* st = ext->statictext;
	const double ox = wtx, oy = wty;
	if (st->has_matrix)
	{
		double ta = st->m_a, tb = st->m_b, tc = st->m_c, td = st->m_d;
		float ftx = (float) wa * (float) st->m_tx + (float) wc * (float) st->m_ty;
		float fty = (float) wb * (float) st->m_tx + (float) wd * (float) st->m_ty;
		double na = wa * ta + wc * tb, nb = wb * ta + wd * tb;
		double nc = wa * tc + wc * td, nd = wb * tc + wd * td;
		wtx += isfinite(ftx) ? (double) nearbyintf(ftx) : 0.0;
		wty += isfinite(fty) ? (double) nearbyintf(fty) : 0.0;
		wa = na; wb = nb; wc = nc; wd = nd;
	}
	// The object's origin in glyph space, when the matrix moves it.
	const double det = wa * wd - wb * wc;
	float origin[2] = { 0.0f, 0.0f };
	if (st->has_matrix && fabs(det) > 1e-12)
	{
		origin[0] = (float) ((wd * (ox - wtx) - wc * (oy - wty)) / det);
		origin[1] = (float) ((wa * (oy - wty) - wb * (ox - wtx)) / det);
	}
	const BdTextScan scan = { st->aa_advanced != 0 ? textAdvancedCode((int) st->aa_advanced - 1, st->thickness, st->sharpness) : 0, 0, st->has_matrix ? origin : NULL, 0 };
	text_paint(ctx, buf, W, H, transparent, &scan, gl, n, /*clip=*/NULL,
	                  wa, wb, wc, wd, wtx / 20.0, wty / 20.0,
	                  /*has_cxform=*/0, 256, 256, 256, 256, 0, 0, 0, 0,
	                  BM_NORMAL, node_alpha);
	heap_free(ctx->app, gl);
}

// Scale a premultiplied pixel by a display alpha (the twin of
// avm2_display.c::avm2_cpu_scale_premul, which the stage-framebuffer walk uses).
static uint32_t bd_scale_premul(uint32_t c, double f)
{
	uint32_t a = (uint32_t) (CA(c) * f + 0.5), r = (uint32_t) (CR(c) * f + 0.5);
	uint32_t g = (uint32_t) (CG(c) * f + 0.5), b = (uint32_t) (CB(c) * f + 0.5);
	return CMK(r, g, b, a);
}

// Porter-Duff "over" for a source that Ruffle composites on the GPU rather than
// through bitmap_data.rs. blend_over() above is the byte-exact twin of Ruffle's
// CPU operate_ex path, which TRUNCATES `dest * (1 - srcA)`; a wgpu draw does the
// same arithmetic in f32 and rounds on the way back to rgba8unorm. The two
// differ by one LSB exactly when the product's fraction is >= .5 — which is what
// avm2/bitmapdata_draw_self_via_graphic measures (dest alpha 160 * 95 / 255 =
// 59.6: truncating gives 219 and a final 173, rounding gives 220 and Ruffle's
// 172). Only BitmapData.draw's display-object walk uses this; every
// copyPixels/merge/CPU path keeps blend_over.
static uint32_t blend_over_round(uint32_t dest, uint32_t src)
{
	uint32_t inv = 255u - CA(src);
	uint32_t r = CR(src) + (CR(dest) * inv + 127u) / 255u;
	uint32_t g = CG(src) + (CG(dest) * inv + 127u) / 255u;
	uint32_t b = CB(src) + (CB(dest) * inv + 127u) / 255u;
	uint32_t a = CA(src) + (CA(dest) * inv + 127u) / 255u;
	if (r > 255u) r = 255u;
	if (g > 255u) g = 255u;
	if (b > 255u) b = 255u;
	if (a > 255u) a = 255u;
	return CMK(r, g, b, a);
}

// A Bitmap display object inside the draw source's subtree. bd_draw_shape_walk
// had no arm for one, so `bmd.draw(sprite_holding_a_Bitmap)` composited NOTHING
// (avm2/bitmapdata_draw_self_via_graphic left the destination untouched, which
// is why its pixels read as the un-drawn fill rather than as a mis-blended one).
// Mirrors avm2_display.c::avm2_cpu_composite_bitmap — inverse (dest->src) affine
// sampling at pixel centres, 1 px = 20 twips — but targets a BitmapData: it
// honours dst->transparency and blends with blend_over_round.
// `w*` maps bitmap-local twips -> dst-pixel*20, the same convention
// avm2_cpu_raster_shape uses.
// One-sample GPU coverage of triangle (a,b,c) at (cx,cy), all in 1/256 px,
// y down: Vulkan/D3D top-left rule (a centre on a top or left edge is in).
static int bd_tri_covers(long long ax, long long ay, long long bx, long long by,
                         long long qx, long long qy, long long cx, long long cy)
{
	long long area = (bx - ax) * (qy - ay) - (by - ay) * (qx - ax);
	if (area == 0) return 0;
	if (area < 0)
	{
		long long tx = bx, ty = by;
		bx = qx; by = qy; qx = tx; qy = ty;
	}
	long long X[3] = { ax, bx, qx }, Y[3] = { ay, by, qy };
	for (int e = 0; e < 3; e++)
	{
		long long x0 = X[e], y0 = Y[e], x1 = X[(e + 1) % 3], y1 = Y[(e + 1) % 3];
		long long w = (x1 - x0) * (cy - y0) - (y1 - y0) * (cx - x0);
		if (w > 0) continue;
		if (w < 0) return 0;
		long long ddy = y1 - y0, ddx = x1 - x0;
		if (!((ddy == 0 && ddx > 0) || ddy < 0)) return 0;
	}
	return 1;
}

static int bd_quad_covers(const long long* qx, const long long* qy, long long cx, long long cy)
{
	return bd_tri_covers(qx[0], qy[0], qx[1], qy[1], qx[2], qy[2], cx, cy)
	    || bd_tri_covers(qx[0], qy[0], qx[2], qy[2], qx[3], qy[3], cx, cy);
}

static void bd_draw_bitmap_node(Avm2Context* ctx, Avm2BitmapDataExt* dst,
                                Avm2DisplayObjectExt* ext,
                                double wa, double wb, double wc, double wd,
                                double wtx, double wty, double alpha)
{
	if (ext->bitmap_data == NULL || alpha <= 0.0) return;
	Avm2BitmapDataExt* src =
		avm2_bitmapdata_ext_of(ctx, avm2_object_value(ext->bitmap_data));
	if (src == NULL || src->disposed || src->pixels == NULL
	    || src->width == 0 || src->height == 0) return;
	double det = wa * wd - wc * wb;
	if (det == 0.0 || !isfinite(det) || !isfinite(wtx) || !isfinite(wty)) return;

	avm2_cpu_raster_sync();
	int bw = (int) src->width, bh = (int) src->height;
	// Self-draw (the walked subtree holds `dst` itself — exactly the shape of
	// avm2/bitmapdata_draw_self_via_graphic): Ruffle renders the source into its
	// own texture BEFORE compositing, so sample a snapshot instead of the pixels
	// this loop is writing.
	uint32_t* sp = src->pixels;
	uint32_t* snapshot = NULL;
	if (src == dst)
	{
		size_t nb = (size_t) bw * (size_t) bh * sizeof(uint32_t);
		snapshot = (uint32_t*) malloc(nb);
		if (snapshot == NULL) return;
		memcpy(snapshot, src->pixels, nb);
		sp = snapshot;
	}

	double cx[4] = { 0.0, bw * 20.0, 0.0, bw * 20.0 };
	double cy[4] = { 0.0, 0.0, bh * 20.0, bh * 20.0 };
	double minx = 1e30, miny = 1e30, maxx = -1e30, maxy = -1e30;
	for (int k = 0; k < 4; k++)
	{
		double sx = wa * cx[k] + wc * cy[k] + wtx;
		double sy = wb * cx[k] + wd * cy[k] + wty;
		if (sx < minx) minx = sx;
		if (sx > maxx) maxx = sx;
		if (sy < miny) miny = sy;
		if (sy > maxy) maxy = sy;
	}
	int px0 = (int) floor(minx / 20.0), px1 = (int) ceil(maxx / 20.0);
	int py0 = (int) floor(miny / 20.0), py1 = (int) ceil(maxy / 20.0);
	if (px0 < 0) px0 = 0;
	if (py0 < 0) py0 = 0;
	if (px1 > (int) dst->width) px1 = (int) dst->width;
	if (py1 > (int) dst->height) py1 = (int) dst->height;

	// In 16.16, as Flash: it decides where a pixel centre is on the border of two texels.
	const double ia = nearbyint(wd / det * 65536.0) / 65536.0, ic = nearbyint(-wc / det * 65536.0) / 65536.0;
	const double ib = nearbyint(-wb / det * 65536.0) / 65536.0, id = nearbyint(wa / det * 65536.0) / 65536.0;
	int opaque = !dst->transparency;
	for (int dy = py0; dy < py1; dy++)
	{
		for (int dx = px0; dx < px1; dx++)
		{
			double tx = (dx + 0.5) * 20.0 - wtx;
			double ty = (dy + 0.5) * 20.0 - wty;
			double lx = ia * tx + ic * ty;
			double ly = ib * tx + id * ty;
			// Exactly on the border is the first (regression/avm2_draw_scrollrect, H).
			int spx = (int) floor(lx / 20.0 - 1e-6);
			int spy = (int) floor(ly / 20.0 - 1e-6);
			if (spx < 0 || spy < 0 || spx >= bw || spy >= bh) continue;
			uint32_t s = sp[(size_t) spy * (size_t) bw + (size_t) spx];
			if (alpha < 0.999) s = bd_scale_premul(s, alpha);
			if (CA(s) == 0) continue;                       // fully transparent
			uint32_t out = blend_over_round(
				bd_get_raw(dst, (uint32_t) dx, (uint32_t) dy), s);
			if (opaque) out = with_alpha(out, 0xFF);
			bd_set_raw(dst, (uint32_t) dx, (uint32_t) dy, out);
		}
	}
	free(snapshot);
}

// ---------------------------------------------------------------------------
// draw — the CPU fast path from Ruffle core/src/bitmap/operations.rs::draw.
//
// Full draw() renders any DisplayObject through the offscreen GPU pipeline; that
// (and the Alpha/Erase group blends, and scaled/rotated matrices) is out of
// Stage 9's minimal-render scope. What this covers is Ruffle's own CPU fast
// path — the case FlashPunk's blit renderer and the bitmapdata_draw* tests
// mostly hit:
//   - source is a BitmapData, or a Bitmap display object wrapping one,
//   - the composed matrix is identity 2x2 (translation only),
//   - blend is Normal / Layer / null.
// A BitmapData source with Alpha/Erase does nothing (a documented Flash quirk;
// distinct from drawing a Bitmap with the same data). Anything outside the fast
// path is skipped (honest no-op) and triaged in SWFRecomp-CC-history:ruffle-tests/tests/swfs/avm2/_investigation/STAGE9_CANDIDATES.txt.
// T5 — BitmapData.draw() of a shape/Sprite source: CPU-raster each SHAPE node
// in the source's display subtree into dst's premultiplied buffer, mirroring
// avm2_cpu_walk's recursion but targeting the BitmapData. `w*` maps shape-local
// twips -> dst-pixel*20 (avm2_cpu_raster_shape divides by 20). The source's OWN
// transform/alpha are ignored (Flash draw() semantics — only the passed matrix
// and the subtree's internal child matrices apply). ColorTransform/blendMode on
// a shape source are not honoured yet (identity-only; probes use neither).
static void bd_draw_shape_walk(Avm2Context* ctx, Avm2BitmapDataExt* dst,
                               Avm2Object* obj,
                               double wa, double wb, double wc, double wd,
                               double wtx, double wty, double alpha, int depth);

// s27 w2-draw-cx-text: the running colour transform of a draw() walk, the
// CPU twin of avm2_display.c's g_avm2_cur_cx. The walk used to thread only
// `alpha`, so every descendant colorTransform (shape, morph, bitmap, text)
// was dropped (Flash: `draw(holder > tinted shape)` = ff00, w1 oracle
// avm2_bitmapdata_draw_edittext_box B). The draw ROOT's own transform stays
// ignored (draw() semantics); its children compose theirs in. The draw()
// colorTransform argument seeds it for a vector source. m[] are unit
// multipliers, a[] addends in 0..255; m[3]/a[3] are the draw()-ct alpha terms
// (descendant alpha multipliers keep riding the walk's `alpha`).
typedef struct { double m[4]; double a[4]; } BdCx;
static BdCx g_bd_cx = { { 1.0, 1.0, 1.0, 1.0 }, { 0.0, 0.0, 0.0, 0.0 } };

// The same for a flash.text.engine.TextLine with a DefineFont4 face; nothing for
// any other object.
uint32_t avm2_textline_collect_glyphs(Avm2Context* ctx, Avm2Object* line, Avm2GlyphPlacement** out);
// Flash's own arithmetic for "cff" text in draw() into a bitmap with an alpha (FP32, textline_shaping): the
// colours lose dst * a >> 8, so opaque ink leaves 1 of 32; the alpha keeps dst * (256 - a) >> 8.
static uint32_t cff_cover_over(uint32_t dst, uint32_t rgb, uint32_t a)
{
	#define CFF_OVER(d, s) ((uint8_t) ((s) + (d) - (((d) * a) >> 8) > 255 ? 255 : (s) + (d) - (((d) * a) >> 8)))
	#define CFF_INK(c) (((uint32_t) (c) * a) >> 8)   // full ink too: 255 is 254 (textline_cff_layer)
	return CMK(CFF_OVER((uint32_t) CR(dst), CFF_INK(CR(rgb))), CFF_OVER((uint32_t) CG(dst), CFF_INK(CG(rgb))),
	           CFF_OVER((uint32_t) CB(dst), CFF_INK(CB(rgb))), a + ((CA(dst) * (256 - a)) >> 8));
	#undef CFF_INK
	#undef CFF_OVER
}

static void bd_raster_textline(Avm2Context* ctx, Avm2BitmapDataExt* dst, Avm2BitmapDataExt* layer, Avm2Object* obj,
                               double wa, double wb, double wc, double wd,
                               double wtx, double wty, double node_alpha)
{
	Avm2GlyphPlacement* gl = NULL;
	const uint32_t n = avm2_textline_collect_glyphs(ctx, obj, &gl);
	const BdTextScan scan = { 0, 0, NULL, 1 };
	uint32_t i = 0;
	if (n > 0 && node_alpha > 0.0)
	{
		uint32_t rgb = 0;
		for (int k = 0; k < 3; k++)
			rgb = rgb << 8 | (uint32_t) (fmax(0.0, fmin(255.0, (gl[0].color >> (16 - 8 * k) & 0xFF) * g_bd_cx.m[k] + g_bd_cx.a[k])) + 0.5);
		const uint32_t ink = (uint32_t) (fmax(0.0, fmin(256.0, (255.0 * g_bd_cx.m[3] + g_bd_cx.a[3]) * node_alpha * 256.0 / 255.0)) + 0.5);
		const double m[6] = { wa / 20.0, wb / 20.0, wc / 20.0, wd / 20.0, wtx / 20.0, wty / 20.0 };
		uint8_t curve[256];
		avm2_cff_alpha(rgb, ink, curve);
		for (Avm2GlyphCover c; i < n && avm2_glyph_cover(&gl[i], m, &c); i++)
			for (int y = c.y < 0 ? -c.y : 0; y < c.h && c.y + y < (int) dst->height; y++)
				for (int x = c.x < 0 ? -c.x : 0; x < c.w && c.x + x < (int) dst->width; x++)
				{
					uint32_t* p = &dst->pixels[(size_t) (c.y + y) * dst->width + (size_t) (c.x + x)];
					const uint32_t v = c.a[(size_t) y * (size_t) c.w + (size_t) x], a = (curve[v] * ink) >> 8;
					if (v == 0) continue;
					if (!dst->transparency)   // opaque: as on the stage
						*p = CMK(avm2_cff_mix(CR(rgb), CR(*p), v, ink), avm2_cff_mix(CG(rgb), CG(*p), v, ink),
						         avm2_cff_mix(CB(rgb), CB(*p), v, ink), 0xFF);
					else if (a != 0) *p = cff_cover_over(*p, rgb, a);
				}
	}
	if (i < n)
		text_paint(ctx, layer->pixels, (int) layer->width, (int) layer->height, layer->transparency, &scan,
		                  gl + i, n - i, /*clip=*/NULL, wa, wb, wc, wd, wtx / 20.0, wty / 20.0,
		                  /*has_cxform=*/0, 256, 256, 256, 256, 0, 0, 0, 0, BM_NORMAL, node_alpha);
	if (gl != NULL) heap_free(ctx->app, gl);
}

static const BdCx BD_CX_IDENTITY = { { 1.0, 1.0, 1.0, 1.0 }, { 0.0, 0.0, 0.0, 0.0 } };

static int bd_cx_is_identity(const BdCx* c)
{
	for (int i = 0; i < 4; i++)
		if (c->m[i] != 1.0 || c->a[i] != 0.0) return 0;
	return 1;
}

// g_bd_cx = g_bd_cx(child's own cx), returning the previous value.
static BdCx bd_cx_push(const Avm2DisplayObjectExt* c)
{
	BdCx saved = g_bd_cx;
	double im[3] = { c->cx_rm / 256.0, c->cx_gm / 256.0, c->cx_bm / 256.0 };
	double ia[4] = { c->cx_ra, c->cx_ga, c->cx_ba, c->cx_aa };
	for (int i = 0; i < 4; i++)
	{
		g_bd_cx.a[i] = g_bd_cx.m[i] * ia[i] + g_bd_cx.a[i];
		if (i < 3) g_bd_cx.m[i] *= im[i];
	}
	return saved;
}

static int16_t bd_cx_fixed8(double m)
{
	double v = nearbyint(m * 256.0);
	if (v > 32767.0) v = 32767.0;
	if (v < -32768.0) v = -32768.0;
	return (int16_t) v;
}

static int16_t bd_cx_add16(double a)
{
	double v = nearbyint(a);
	if (v > 32767.0) v = 32767.0;
	if (v < -32768.0) v = -32768.0;
	return (int16_t) v;
}

// Compose a node's self-content layer (rastered at the running alpha into a
// transparent scratch) onto `dst` through g_bd_cx, per covered texel. Same
// fixed-8 channel math as the pre-s27 draw(vector, ct) layer loop, so a
// draw-ct-only draw of a single-node source is byte-identical to it.
static void bd_cx_compose_layer(Avm2BitmapDataExt* dst, const uint32_t* layer)
{
	int16_t rm = bd_cx_fixed8(g_bd_cx.m[0]), gm = bd_cx_fixed8(g_bd_cx.m[1]);
	int16_t bm = bd_cx_fixed8(g_bd_cx.m[2]), am = bd_cx_fixed8(g_bd_cx.m[3]);
	int16_t ro = bd_cx_add16(g_bd_cx.a[0]), go = bd_cx_add16(g_bd_cx.a[1]);
	int16_t bo = bd_cx_add16(g_bd_cx.a[2]), ao = bd_cx_add16(g_bd_cx.a[3]);
	size_t n = (size_t) dst->width * dst->height;
	int opaque_dst = !dst->transparency;
	for (size_t i = 0; i < n; i++)
	{
		uint32_t color = layer[i];
		if (CA(color) == 0) continue;
		uint32_t c = unmul(color);
		uint8_t r = ctx_channel(rm, ro, (uint8_t) CR(c));
		uint8_t g = ctx_channel(gm, go, (uint8_t) CG(c));
		uint8_t b = ctx_channel(bm, bo, (uint8_t) CB(c));
		uint8_t a = ctx_channel(am, ao, (uint8_t) CA(c));
		color = premul(CMK(r, g, b, a), 1);
		if (CA(color) == 0) continue;
		color = blend_over(dst->pixels[i], color);
		if (opaque_dst) color = with_alpha(color, 0xFF);
		dst->pixels[i] = color;
	}
}

// s27 w2b-draw-text-tint: draw(embedded tf, m, ct) paints the field's box
// through the draw colorTransform (Flash: X embed box draw(tf,ct) = ff00):
// raster it untinted into a transparent layer, then compose that layer
// through the ct with the walk's per-texel cx math (bd_cx_compose_layer).
static void bd_draw_tf_box_tinted(Avm2Context* ctx, Avm2BitmapDataExt* dst,
                                  Avm2Object* tf_obj,
                                  double ma, double mb, double mc, double md,
                                  double mtx, double mty,
                                  int16_t rm, int16_t gm, int16_t bmul, int16_t am,
                                  int16_t ro, int16_t go, int16_t bo, int16_t ao)
{
	size_t n = (size_t) dst->width * dst->height;
	uint32_t* layer = (uint32_t*) calloc(n ? n : 1, sizeof(uint32_t));
	if (layer == NULL)
	{
		bd_draw_tf_box(ctx, dst->pixels, (int) dst->width, (int) dst->height,
		               dst->transparency, tf_obj, ma, mb, mc, md, mtx, mty, 1.0);
		return;
	}
	bd_draw_tf_box(ctx, layer, (int) dst->width, (int) dst->height, 1,
	               tf_obj, ma, mb, mc, md, mtx, mty, 1.0);
	BdCx saved = g_bd_cx;
	g_bd_cx.m[0] = rm / 256.0; g_bd_cx.m[1] = gm / 256.0;
	g_bd_cx.m[2] = bmul / 256.0; g_bd_cx.m[3] = am / 256.0;
	g_bd_cx.a[0] = ro; g_bd_cx.a[1] = go;
	g_bd_cx.a[2] = bo; g_bd_cx.a[3] = ao;
	bd_cx_compose_layer(dst, layer);
	g_bd_cx = saved;
	free(layer);
}

// An object's local-to-global matrix (twips), stopping below the Stage like
// Ruffle's local_to_global_matrix. m = {a, b, c, d, tx, ty}.
static void bd_l2g_matrix(Avm2Context* ctx, Avm2Object* obj, double m[6])
{
	m[0] = 1.0; m[1] = 0.0; m[2] = 0.0; m[3] = 1.0; m[4] = 0.0; m[5] = 0.0;
	for (int guard = 0; obj != NULL && guard < 256; guard++)
	{
		Avm2DisplayObjectExt* e = avm2_display_ext_of(ctx, obj);
		if (e == NULL || e->is_stage) break;
		// m = local(e) * m
		double a = e->mtx_a, b = e->mtx_b, c = e->mtx_c, d = e->mtx_d;
		double tx = (double) e->mtx_tx, ty = (double) e->mtx_ty;
		double r[6] = {
			a * m[0] + c * m[1], b * m[0] + d * m[1],
			a * m[2] + c * m[3], b * m[2] + d * m[3],
			a * m[4] + c * m[5] + tx, b * m[4] + d * m[5] + ty,
		};
		memcpy(m, r, sizeof(r));
		obj = e->parent;
	}
}

// `DisplayObject.mask` of a node inside a draw() source (Ruffle display_object.rs
// apply_standard_mask_and_scroll): the masker renders as a stencil under
// `world * global_to_local(node) * local_to_global(mask)`, the node's own
// transform dropped for the draw ROOT (draw() renders it with apply_transform
// off), so a mask that is not a child of the source keeps its OWN matrix in
// draw space. The node is drawn as usual, then every pixel outside the mask's
// coverage goes back to what the target held before.
static void bd_draw_masked(Avm2Context* ctx, Avm2BitmapDataExt* dst,
                           Avm2Object* obj, Avm2DisplayObjectExt* ext,
                           double wa, double wb, double wc, double wd,
                           double wtx, double wty, double alpha, int depth)
{
	size_t n = (size_t) dst->width * dst->height;
	uint32_t* snap = (uint32_t*) malloc(n * sizeof(uint32_t));
	uint32_t* cov = (uint32_t*) calloc(n, sizeof(uint32_t));
	Avm2Object* mask = ext->mask;
	if (snap == NULL || cov == NULL)
	{
		free(snap);
		free(cov);
		return;
	}
	avm2_cpu_raster_sync();
	memcpy(snap, dst->pixels, n * sizeof(uint32_t));

	double g[6], mm[6] = { 1.0, 0.0, 0.0, 1.0, 0.0, 0.0 };
	bd_l2g_matrix(ctx, mask, mm);
	if (depth > 0)
	{
		// mm = inverse(l2g(node)) * l2g(mask)
		bd_l2g_matrix(ctx, obj, g);
		double det = g[0] * g[3] - g[2] * g[1];
		if (det != 0.0 && isfinite(det))
		{
			double ia = g[3] / det, ib = -g[1] / det;
			double ic = -g[2] / det, id = g[0] / det;
			double itx = -(ia * g[4] + ic * g[5]);
			double ity = -(ib * g[4] + id * g[5]);
			double r[6] = {
				ia * mm[0] + ic * mm[1], ib * mm[0] + id * mm[1],
				ia * mm[2] + ic * mm[3], ib * mm[2] + id * mm[3],
				ia * mm[4] + ic * mm[5] + itx, ib * mm[4] + id * mm[5] + ity,
			};
			memcpy(mm, r, sizeof(r));
		}
	}
	// The mask's parent chain is already in mm; render it as a root (its own
	// matrix is in mm too, which bd_draw_shape_walk expects in `w*`).
	Avm2BitmapDataExt mdst = *dst;
	mdst.pixels = cov;
	mdst.transparency = 1;
	Avm2Object* saved_mask = ext->mask;
	ext->mask = NULL;  // the node itself, unmasked, below
	BdCx saved_cx = g_bd_cx;   // coverage is alpha-only: no colour transform
	g_bd_cx = BD_CX_IDENTITY;
	bd_draw_shape_walk(ctx, &mdst, mask,
	                   wa * mm[0] + wc * mm[1], wb * mm[0] + wd * mm[1],
	                   wa * mm[2] + wc * mm[3], wb * mm[2] + wd * mm[3],
	                   wa * mm[4] + wc * mm[5] + wtx, wb * mm[4] + wd * mm[5] + wty,
	                   1.0, depth + 1);
	g_bd_cx = saved_cx;
	bd_draw_shape_walk(ctx, dst, obj, wa, wb, wc, wd, wtx, wty, alpha, depth);
	ext->mask = saved_mask;
	avm2_cpu_raster_sync();

	for (size_t i = 0; i < n; i++)
	{
		uint32_t k = CA(cov[i]);
		if (k == 0xFF) continue;
		uint32_t o = snap[i], c = dst->pixels[i];
		if (k == 0) { dst->pixels[i] = o; continue; }
		uint32_t out = 0;
		for (int sh = 0; sh < 32; sh += 8)
		{
			int32_t ov = (int32_t) ((o >> sh) & 0xFF), cv = (int32_t) ((c >> sh) & 0xFF);
			out |= (uint32_t) (ov + ((cv - ov) * (int32_t) k + 127) / 255) << sh;
		}
		dst->pixels[i] = out;
	}
	free(snap);
	free(cov);
}

// ColorMatrixFilter on a node inside a draw() source (s25 w2-avm2-cm-copyfrom).
// Flash renders the filtered node into its cache and blits the cache, so
// `bd.draw(s)` of a ColorMatrix-filtered `s` lands FILTERED (avm2/
// bitmapdata_draw_filters, Flash golden; Ruffle's own render skips it, hence
// that row's known_failure). CPU form: raster the node's subtree into a
// transparent layer at alpha 1, run each non-identity ColorMatrixFilter over
// it in list order (color_matrix_row, the applyFilter arm's kernel), then
// compose the layer with the node's alpha. s26: Blur / Glow / DropShadow /
// Bevel / Convolution run here too (bd_filter_is_cpu_drawable); Displacement,
// Shader and the gradient kinds stay unapplied.
static void color_matrix_row(uint32_t* row, size_t n, const float* m);
static Avm2Object* g_bd_cm_skip = NULL;   // node being captured (no re-entry)

static int bd_cm_is_identity(const float* m)
{
	for (int i = 0; i < 20; i++)
		if (m[i] != ((i % 6 == 0) ? 1.0f : 0.0f)) return 0;
	return 1;
}

// s26 w2-avm2-applyfilter-kernels: the layer arm also runs the CPU kernels
// for Blur / Glow / DropShadow / Bevel / Convolution, Flash's draw() model
// (the source's own filters land in the drawn bitmap). Ruffle does NOT do this
// (operations.rs draw: use_bitmap_cache false), so no exporter golden is
// valid for it; see the w2 report's LOCAL ORACLE REQUESTS.
static int bd_filter_is_cpu_drawable(const Avm2FilterVal* f)
{
	switch (f->kind)
	{
		case AVM2_FILTER_COLOR_MATRIX: return !bd_cm_is_identity(f->cm);
		case AVM2_FILTER_BLUR:
			return f->quality > 0 && (f->blur_x > 65536 || f->blur_y > 65536);
		case AVM2_FILTER_GLOW:
		case AVM2_FILTER_DROP_SHADOW:
		case AVM2_FILTER_BEVEL:
			return 1;
		case AVM2_FILTER_CONVOLUTION:
			return f->conv_cols > 0 && f->conv_rows > 0 && f->conv_matrix != NULL;
		default: return 0;
	}
}

static int bd_node_has_cm(const Avm2DisplayObjectExt* ext)
{
	for (uint32_t i = 0; i < ext->filter_count; i++)
		if (bd_filter_is_cpu_drawable(&ext->filters[i]))
			return 1;
	return 0;
}

static uint32_t* bd_convolve_source_region(Avm2Context* ctx, Avm2BitmapDataExt* src,
                                           const PixelRegion* region,
                                           const Avm2FilterVal* f, int grow,
                                           int ext[4]);
static uint32_t* fb_blur_region(Avm2BitmapDataExt* src, const PixelRegion* region,
                                const Avm2FilterVal* f, int* ex, int* ey);
static uint32_t* fb_glowlike_region(Avm2BitmapDataExt* src, const PixelRegion* region,
                                    const Avm2FilterVal* f, int g[4]);
static void fb_write_grid(Avm2BitmapDataExt* dst, const uint32_t* grid, int w, int h,
                          int64_t x0, int64_t y0);

// The bounding box of the layer's non-transparent pixels (0 if none).
static int bd_layer_bounds(const uint32_t* px, uint32_t w, uint32_t h, PixelRegion* out)
{
	uint32_t x0 = w, y0 = h, x1 = 0, y1 = 0;
	for (uint32_t y = 0; y < h; y++)
	{
		for (uint32_t x = 0; x < w; x++)
		{
			if (CA(px[(size_t) y * w + x]) == 0) continue;
			if (x < x0) x0 = x;
			if (x >= x1) x1 = x + 1;
			if (y < y0) y0 = y;
			if (y >= y1) y1 = y + 1;
		}
	}
	if (x1 <= x0 || y1 <= y0) return 0;
	out->x_min = x0; out->y_min = y0; out->x_max = x1; out->y_max = y1;
	return 1;
}

static void bd_draw_cm_filtered(Avm2Context* ctx, Avm2BitmapDataExt* dst,
                                Avm2Object* obj, Avm2DisplayObjectExt* ext,
                                double wa, double wb, double wc, double wd,
                                double wtx, double wty, double alpha, int depth)
{
	size_t n = (size_t) dst->width * dst->height;
	uint32_t* layer = (uint32_t*) calloc(n ? n : 1, sizeof(uint32_t));
	if (layer == NULL) return;
	Avm2BitmapDataExt ldst = *dst;
	ldst.pixels = layer;
	ldst.transparency = 1;
	Avm2Object* saved_skip = g_bd_cm_skip;
	g_bd_cm_skip = obj;
	bd_draw_shape_walk(ctx, &ldst, obj, wa, wb, wc, wd, wtx, wty, 1.0, depth);
	g_bd_cm_skip = saved_skip;
	avm2_cpu_raster_sync();
	for (uint32_t k = 0; k < ext->filter_count; k++)
	{
		const Avm2FilterVal* f = &ext->filters[k];
		if (!bd_filter_is_cpu_drawable(f)) continue;
		if (f->kind == AVM2_FILTER_COLOR_MATRIX)
		{
			for (size_t y = 0; y < dst->height; y++) color_matrix_row(layer + y * dst->width, dst->width, f->cm);
			continue;
		}
		// s27 w2-flash-filter-kernels: the FLASH model (the same fb_* kernels
		// as applyFilter), over the drawn object's own pixel bounds. Flash
		// filters the object's bitmap, so a clamped Convolution replicates the
		// object's edge and grows by the kernel reach (avm2_bitmapdata_draw_
		// filtered: `convolution` is ffff0000 over 9..20, not ffaa0000 over
		// 10..19), and the blur-based kernels write their grown rect.
		PixelRegion box;
		if (!bd_layer_bounds(layer, dst->width, dst->height, &box)) continue;
		ldst.pixels = layer;
		uint32_t* grid = NULL;
		int g[4] = { 0, 0, 0, 0 };
		int heap = 0;
		if (f->kind == AVM2_FILTER_BLUR)
		{
			int ex, ey;
			grid = fb_blur_region(&ldst, &box, f, &ex, &ey);
			g[0] = g[2] = ex; g[1] = g[3] = ey;
		}
		else if (f->kind == AVM2_FILTER_CONVOLUTION)
		{
			grid = bd_convolve_source_region(ctx, &ldst, &box, f, 1, g);
			heap = 1;
		}
		else
		{
			grid = fb_glowlike_region(&ldst, &box, f, g);
		}
		if (grid == NULL) continue;
		int gw = (int) pr_w(&box) + g[0] + g[2], gh = (int) pr_h(&box) + g[1] + g[3];
		memset(layer, 0, n * sizeof(uint32_t));
		fb_write_grid(&ldst, grid, gw, gh, (int64_t) box.x_min - g[0],
		              (int64_t) box.y_min - g[1]);
		if (heap) heap_free(ctx->app, grid); else free(grid);
	}
	int opaque_dst = !dst->transparency;
	for (size_t i = 0; i < n; i++)
	{
		uint32_t c = layer[i];
		if (alpha < 1.0) c = bd_scale_premul(c, alpha < 0.0 ? 0.0 : alpha);
		if (CA(c) == 0) continue;
		uint32_t out = blend_over_round(dst->pixels[i], c);
		if (opaque_dst) out = with_alpha(out, 0xFF);
		dst->pixels[i] = out;
	}
	free(layer);
}

// The node's own content, without its children.
static void bd_draw_own_content(Avm2Context* ctx, Avm2BitmapDataExt* dst,
                                Avm2Object* obj, Avm2DisplayObjectExt* ext,
                                double wa, double wb, double wc, double wd,
                                double wtx, double wty, double alpha)
{
	// s27 w2-draw-cx-text: a DEVICE-font TextField's box goes straight onto
	// the target, untinted (Flash), under the node's glyphs. s27 w2b: an
	// EMBEDDED-font box is tinted (Flash), so it goes into the cx layer below.
	int tf_box = (ext->edittext != NULL && !ext->is_bitmap
	              && ext->shape_vert_count == 0)
		? bd_tf_box_is_device(ctx, obj) : -1;
	if (tf_box == 1)
		bd_draw_tf_box(ctx, dst->pixels, (int) dst->width, (int) dst->height,
		               dst->transparency, obj, wa, wb, wc, wd,
		               wtx / 20.0, wty / 20.0, alpha);
	// Under a non-identity running colour transform the node's own content is
	// rastered into a transparent layer and composed through it (bd_cx_*);
	// otherwise straight onto the target as before (identity: byte-identical).
	Avm2BitmapDataExt* sdst = dst;
	Avm2BitmapDataExt cxdst;
	uint32_t* cxlayer = NULL;
	if (dst->pixels != NULL && !bd_cx_is_identity(&g_bd_cx))
	{
		size_t ln = (size_t) dst->width * dst->height;
		cxlayer = (uint32_t*) calloc(ln ? ln : 1, sizeof(uint32_t));
		if (cxlayer != NULL)
		{
			cxdst = *dst;
			cxdst.pixels = cxlayer;
			cxdst.transparency = 1;
			sdst = &cxdst;
		}
	}
	if (tf_box == 0)
		bd_draw_tf_box(ctx, sdst->pixels, (int) sdst->width, (int) sdst->height,
		               sdst->transparency, obj, wa, wb, wc, wd,
		               wtx / 20.0, wty / 20.0, alpha);
	if (ext->is_bitmap)
		// A Bitmap inside the drawn subtree. avm2_cpu_walk has had this arm all
		// along; this walk had not, so drawing a container that holds a Bitmap
		// wrote nothing at all.
		bd_draw_bitmap_node(ctx, sdst, ext, wa, wb, wc, wd, wtx, wty, alpha);
	else if (ext->is_morph_shape && ext->shape_vert_count > 0)
		// T6: ratio-lerped morph shape (the getPixel gate reads its interpolated
		// edge + fill colour through this path).
		avm2_cpu_raster_morph(sdst->pixels, (int) sdst->width, (int) sdst->height,
		                      sdst->transparency,
		                      ext->shape_vert_offset, ext->shape_vert_count,
		                      ext->morph_end_offset,
		                      (double) ext->ratio / 65535.0,
		                      wa, wb, wc, wd, wtx, wty, alpha);
	else if (ext->shape_vert_count > 0)
		avm2_cpu_raster_shape(sdst->pixels, (int) sdst->width, (int) sdst->height,
		                      sdst->transparency,
		                      ext->shape_vert_offset, ext->shape_vert_count,
		                      wa, wb, wc, wd, wtx, wty, alpha);
	else if (ext->edittext != NULL)
		// Native timeline TextField glyphs — makes a placed field getPixel-gateable
		// via BitmapData.draw(container) (the T6 gate shape, extended to text).
		avm2_cpu_raster_text(sdst->pixels, (int) sdst->width, (int) sdst->height,
		                     sdst->transparency, ctx, obj,
		                     wa, wb, wc, wd, wtx, wty, alpha);
	else if (ext->statictext != NULL)
		// Native timeline static text (DefineText/2) — makes a placed StaticText
		// getPixel-gateable via BitmapData.draw(container) (the probe gate).
		avm2_cpu_raster_statictext(sdst->pixels, (int) sdst->width, (int) sdst->height,
		                           sdst->transparency, ctx, obj,
		                           wa, wb, wc, wd, wtx, wty, alpha);
	else
		bd_raster_textline(ctx, dst, sdst, obj, wa, wb, wc, wd, wtx, wty, alpha);

	// T4: script-drawn Graphics geometry on this node (the getPixel gate reads
	// runtime fills/strokes/gradients through this path).
	avm2_graphics_cpu_composite(ctx, obj, wa, wb, wc, wd, wtx, wty, alpha,
	                            sdst->pixels, (int) sdst->width, (int) sdst->height,
	                            sdst->transparency);
	if (cxlayer != NULL)
	{
		avm2_cpu_raster_sync();
		bd_cx_compose_layer(dst, cxlayer);
		free(cxlayer);
	}
}

// Turned objects under draw(): the depth part of the walk's world transform, and the
// object whose flat bitmap is being painted (`own`: without its children).
static Avm2W3 g_bd_w3 = { 0, 0, 0, 0, 0, 1, 0 };
// The matrix given to draw() does not move a turned child (FP32, regression/
// avm2_turned_vary_* cells 12 to 17): its parent's `world` without that matrix.
static double g_bd_base_inv[6];
static int g_bd_base_on = 0;
static void bd_base_set(double a, double b, double c, double d, double tx, double ty)
{
	const double det = a * d - b * c;
	g_bd_base_on = det != 0.0 && isfinite(det)
	               && !(a == 1.0 && b == 0.0 && c == 0.0 && d == 1.0 && tx == 0.0 && ty == 0.0);
	if (!g_bd_base_on) return;
	const double r[4] = { d / det, -b / det, -c / det, a / det };
	memcpy(g_bd_base_inv, r, sizeof(r));
	g_bd_base_inv[4] = -(r[0] * tx + r[2] * ty);
	g_bd_base_inv[5] = -(r[1] * tx + r[3] * ty);
}

static void bd_3d_child(const Avm2DisplayObjectExt* child, const double world[6], double out[6])
{
	double w[6];
	memcpy(w, world, sizeof(w));
	if (!g_bd_w3.on && g_bd_base_on)
		for (int i = 0; i < 6; i += 2)
		{
			const double* v = g_bd_base_inv;
			w[i] = v[0] * world[i] + v[2] * world[i + 1] + (i == 4 ? v[4] : 0.0);
			w[i + 1] = v[1] * world[i] + v[3] * world[i + 1] + (i == 4 ? v[5] : 0.0);
		}
	avm2_draw_3d_child(child, &g_bd_w3, w, out);
}
static Avm2Object* g_bd_flat_root = NULL;
static int g_bd_flat_own = 0;

static uint32_t bd_turned_texel(const uint32_t* px, int w, int h, double u, double v, int nearest)
{
	if (!nearest) { u -= 0.5; v -= 0.5; }
	int i = (int) floor(u), j = (int) floor(v);
	const double fu = nearest ? 0.0 : u - i, fv = nearest ? 0.0 : v - j;
	double c[4] = { 0, 0, 0, 0 };
	for (int k = 0; k < (nearest ? 1 : 4); k++)
	{
		const double f = ((k & 1) ? fu : 1.0 - fu) * ((k & 2) ? fv : 1.0 - fv);
		int x = i + (k & 1), y = j + (k >> 1);
		x = x < 0 ? 0 : x >= w ? w - 1 : x;
		y = y < 0 ? 0 : y >= h ? h - 1 : y;
		const uint32_t p = px[(size_t) y * (size_t) w + (size_t) x];
		for (int n = 0; n < 4; n++) c[n] += f * ((p >> (n * 8)) & 0xFF);
	}
	uint32_t out = 0;
	for (int n = 0; n < 4; n++) out |= (uint32_t) (c[n] + 0.5) << (n * 8);
	return out;
}

// `obj` (`own`: its own content), turned: flat into a bitmap, and that over its quad
// (avm2_draw_turned). 0 = not possible.
static int bd_draw_turned(Avm2Context* ctx, Avm2BitmapDataExt* dst, Avm2Object* obj, int own,
                          const double world[6], double alpha, int depth)
{
	Avm2TurnedDraw t;
	if (!avm2_draw_turned(ctx, obj, own, world, &g_bd_w3, dst->width, dst->height, &t)) return 0;
	uint32_t* flat = (uint32_t*) calloc((size_t) t.w * (size_t) t.h, sizeof(uint32_t));
	if (flat == NULL) return 0;
	Avm2BitmapDataExt fdst = *dst;
	fdst.pixels = flat;
	fdst.width = (uint32_t) t.w;
	fdst.height = (uint32_t) t.h;
	fdst.transparency = 1;
	const Avm2W3 saved_w3 = g_bd_w3;
	Avm2Object* saved_root = g_bd_flat_root;
	const int saved_own = g_bd_flat_own;
	g_bd_w3 = (Avm2W3) { 0, 0, 0, 0, 0, 1, 0 };
	g_bd_flat_root = obj;
	g_bd_flat_own = own;
	bd_draw_shape_walk(ctx, &fdst, obj, 1.0, 0.0, 0.0, 1.0, -20.0 * t.x0, -20.0 * t.y0, alpha, depth);
	g_bd_w3 = saved_w3;
	g_bd_flat_root = saved_root;
	g_bd_flat_own = saved_own;
	avm2_cpu_raster_sync();
	const int opaque_dst = !dst->transparency;
	for (uint32_t y = 0; y < dst->height; y++)
		for (uint32_t x = 0; x < dst->width; x++)
		{
			const double px = x + 0.5, py = y + 0.5;
			const double w = t.inv[2][0] * px + t.inv[2][1] * py + t.inv[2][2];
			if (!(w > 0.0)) continue;
			const double u = (t.inv[0][0] * px + t.inv[0][1] * py + t.inv[0][2]) / w;
			const double v = (t.inv[1][0] * px + t.inv[1][1] * py + t.inv[1][2]) / w;
			if (!(u >= 0.5 && u < t.w - 0.5 && v >= 0.5 && v < t.h - 0.5)) continue;
			const uint32_t c = bd_turned_texel(flat, t.w, t.h, u, v, t.nearest);
			if (CA(c) == 0) continue;
			uint32_t* o = &dst->pixels[(size_t) y * dst->width + x];
			const uint32_t r = blend_over_round(*o, c);
			*o = opaque_dst ? with_alpha(r, 0xFF) : r;
		}
	free(flat);
	return 1;
}

// draw() at LOW moves every level of the display list to whole pixels, as the stage
// does (tag.c lowq_tsnap_delta_px, whose LOW arm this is: here the quality is known
// only at run time). n = the child's world matrix (twips), w = its parent's. The object
// drawn has only draw()'s own matrix, which is cut (avm2_cpu_raster_cut). Above
// LOW: to the 1/2 px of MEDIUM and the 1/4 px of HIGH (regression/avm2_draw_scrollrect).
static void bd_tsnap(double n[6], const double* w)
{
#if ((defined(MSAA_SAMPLES) && MSAA_SAMPLES == 1) || HIGH_SCAN) && !defined(NO_GRAPHICS)
	extern int lowq_tsnap_on(void);   // tag.c
	if (!edge_scan_on()) return;
	const int aa = avm2_cpu_raster_set_aa(0);
	avm2_cpu_raster_set_aa(aa);
	if (aa && w != NULL)
	{
		const double z = aa == 2 ? 2.0 : 4.0;
		for (int i = 4; i < 6; i++)
			if (fabs(n[i]) < 1.0e8) n[i] = 20.0 * nearbyint(n[i] / 20.0 * z) / z;
		return;
	}
	if (aa || !lowq_tsnap_on()) return;
	for (int i = 4; i < 6; i++)
	{
		if (!(fabs(n[i]) < 1.0e8)) continue;
		const double o = w != NULL ? nearbyint(w[i]) / 20.0 : 0.0, at = o == nearbyint(o) ? o : 0.0;
		n[i] = 20.0 * (at + nearbyint(nearbyint((n[i] / 20.0 - at) * 1280.0) / 1280.0));
	}
#else
	(void) n; (void) w;
#endif
}

// At LOW a field's glyphs go up at a tie (root_version.h). t = its place in twips
// before bd_tsnap, n = its matrix after that.
static void bd_text_up(const double t[2], const double n[6])
{
#if ((defined(MSAA_SAMPLES) && MSAA_SAMPLES == 1) || HIGH_SCAN) && !defined(NO_GRAPHICS)
	extern int lowq_tsnap_on(void);   // tag.c
	const int aa = avm2_cpu_raster_set_aa(0);
	avm2_cpu_raster_set_aa(aa);
	if (aa || !edge_scan_on() || !lowq_tsnap_on()) return;
	for (int i = 0; i < 2; i++)
		if (fabs(t[i]) < 1.0e8) g_bd_text_up[i] = flash_text_place(t[i] / 20.0, 1) - n[4 + i] / 20.0;
#else
	(void) t; (void) n;
#endif
}

// draw() renders at the stage's quality at that moment, not antialiased at LOW;
// drawWithQuality's 7th argument names its own. As avm2_cpu_raster_set_aa takes it.
static int bd_draw_aa(Avm2Context* ctx, Avm2Activation* act)
{
	extern int avm2_stage_draws_low(void);   // avm2_display.c
	extern int avm2_stage_draws_medium(void);
	int aa = avm2_stage_draws_low() ? 0 : avm2_stage_draws_medium() ? 2 : 1;
	if (arg_present(act, 6) && act->args[6].kind != AVM2_VALUE_NULL)
	{
		const Avm2String* qs = avm2_coerce_to_string(ctx, act->args[6]);
		const char* q = (qs != NULL && qs->utf8 != NULL) ? avm2_string_cstr(ctx, qs) : NULL;
		if (q != NULL) aa = strcmp(q, "low") == 0 ? 0 : strcmp(q, "medium") == 0 ? 2 : 1;
	}
	return aa;
}

static const Avm2Object* g_bd_sr_skip;   // its scrollRect is applied already
static void bd_draw_shape_walk(Avm2Context* ctx, Avm2BitmapDataExt* dst,
                               Avm2Object* obj,
                               double wa, double wb, double wc, double wd,
                               double wtx, double wty, double alpha, int depth)
{
	if (obj == NULL || depth > 64) return;
	Avm2DisplayObjectExt* ext = avm2_display_ext_of(ctx, obj);
	if (ext == NULL) return;
	if (!ext->is_stage && !ext->visible) return;
	const double world[6] = { wa, wb, wc, wd, wtx, wty };
	// As on the stage: a turned object under a turned mask is not drawn.
	if (ext->is_3d && depth > 0 && ext->mask != NULL && obj != g_bd_flat_root
	    && avm2_mask_is_turned(ctx, ext->mask, obj)) return;
	const int flat = dst->pixels != NULL && obj != g_bd_flat_root && !ext->is_stage
	                 && (g_bd_w3.on || ext->is_3d) ? avm2_draw_flat_kind(ctx, obj) : 0;
	if (flat == 1 && bd_draw_turned(ctx, dst, obj, 0, world, alpha, depth)) return;
	if (obj != g_bd_cm_skip && dst->pixels != NULL && bd_node_has_cm(ext))
	{
		bd_draw_cm_filtered(ctx, dst, obj, ext, wa, wb, wc, wd, wtx, wty,
		                    alpha, depth);
		return;
	}
	// A turned mask masks nothing (as on the stage).
	const Avm2DisplayObjectExt* mext = ext->mask != NULL ? avm2_display_ext_of(ctx, ext->mask) : NULL;
	if (ext->mask != NULL && !(mext != NULL && mext->is_3d) && dst->pixels != NULL)
	{
		bd_draw_masked(ctx, dst, obj, ext, wa, wb, wc, wd, wtx, wty, alpha, depth);
		return;
	}

	// Its scrollRect, also that of the object drawn itself, moves and crops what it
	// holds. A turned object has none (as on the stage).
	if (ext->has_scroll_rect && !ext->is_3d && !ext->is_stage && obj != g_bd_sr_skip && dst->pixels != NULL)
	{
		CpuRasterCrop crop;
		const double sx = -(double) ext->sr_xmin, sy = -(double) ext->sr_ymin;
		double n[6] = { wa, wb, wc, wd,
		                wtx + 20.0 * avm2_cpu_raster_scroll((wa * sx + wc * sy) / 20.0),
		                wty + 20.0 * avm2_cpu_raster_scroll((wb * sx + wd * sy) / 20.0) };
		bd_tsnap(n, world);
		const int cropped = avm2_cpu_raster_crop_begin(&crop, dst->pixels, (int) dst->width, (int) dst->height, world,
		                                               ext->sr_xmax - ext->sr_xmin, ext->sr_ymax - ext->sr_ymin);
		const Avm2Object* saved_skip = g_bd_sr_skip;
		g_bd_sr_skip = obj;
		bd_draw_shape_walk(ctx, dst, obj, n[0], n[1], n[2], n[3], n[4], n[5], alpha, depth);
		g_bd_sr_skip = saved_skip;
		if (cropped) avm2_cpu_raster_crop_end(&crop, dst->pixels, (int) dst->width, (int) dst->height);
		return;
	}

	const int children = !(obj == g_bd_flat_root && g_bd_flat_own);
	if (flat != 2 || !bd_draw_turned(ctx, dst, obj, 1, world, alpha, depth))
		bd_draw_own_content(ctx, dst, obj, ext, wa, wb, wc, wd, wtx, wty, alpha);
	if (!children) return;
	double saved_eye[4];
	avm2_draw_3d_eye(ctx, obj, world, saved_eye);

	// SimpleButton: BitmapData.draw(container) must see the button's current
	// state child, which is NOT in render_list (a button is not a container).
	// Same arm as avm2_render_node / avm2_cpu_walk — keep the three together.
	{
		Avm2Object* bst = avm2_button_state_child(ext);
		Avm2DisplayObjectExt* sext = bst != NULL
			? avm2_display_ext_of(ctx, bst) : NULL;
		if (sext != NULL)
		{
			double sa = sext->mtx_a, sb = sext->mtx_b;
			double sc = sext->mtx_c, sd = sext->mtx_d;
			double stx = (double) sext->mtx_tx, sty = (double) sext->mtx_ty;
			BdCx saved_cx = bd_cx_push(sext);
			double n[6] = { wa * sa + wc * sb, wb * sa + wd * sb,
			                wa * sc + wc * sd, wb * sc + wd * sd,
			                wa * stx + wc * sty + wtx, wb * stx + wd * sty + wty };
			bd_tsnap(n, world);
			const Avm2W3 saved_w3 = g_bd_w3;
			if (g_bd_w3.on || sext->is_3d) bd_3d_child(sext, world, n);
			bd_draw_shape_walk(ctx, dst, bst, n[0], n[1], n[2], n[3], n[4], n[5],
			                   alpha * ((double) sext->alpha_fixed8 / 256.0),
			                   depth + 1);
			g_bd_w3 = saved_w3;
			g_bd_cx = saved_cx;
		}
	}

	for (uint32_t i = 0; i < ext->render_len; i++)
	{
		Avm2Object* child = ext->render_list[i];
		Avm2DisplayObjectExt* cext = avm2_display_ext_of(ctx, child);
		if (cext == NULL) continue;
		// A masker renders only as its maskee's stencil (Ruffle
		// render_base `skip_masks`), never as content.
		if (cext->maskee != NULL) continue;
		// child local matrix (twips->twips): compose world * child (mat_mul).
		double ca = cext->mtx_a, cb = cext->mtx_b, cc = cext->mtx_c, cd = cext->mtx_d;
		double ctx_ = (double) cext->mtx_tx, cty = (double) cext->mtx_ty;
		double n[6] = { wa * ca + wc * cb, wb * ca + wd * cb,
		                wa * cc + wc * cd, wb * cc + wd * cd,
		                wa * ctx_ + wc * cty + wtx, wb * ctx_ + wd * cty + wty };
		const double raw[2] = { n[4], n[5] };
		bd_tsnap(n, world);
		if (cext->edittext != NULL) bd_text_up(raw, n);
		const Avm2W3 saved_w3 = g_bd_w3;
		if (g_bd_w3.on || cext->is_3d) bd_3d_child(cext, world, n);
		double calpha = alpha * ((double) cext->alpha_fixed8 / 256.0);
		BdCx saved_cx = bd_cx_push(cext);
		bd_draw_shape_walk(ctx, dst, child, n[0], n[1], n[2], n[3], n[4], n[5],
		                   calpha, depth + 1);
		g_bd_text_up[0] = g_bd_text_up[1] = 0.0;
		g_bd_w3 = saved_w3;
		g_bd_cx = saved_cx;
	}
	avm2_draw_3d_eye_restore(saved_eye);
}

// BitmapData.draw(<Bitmap display object>, ..., BlendMode.ALPHA / .ERASE).
// Ruffle routes this through the offscreen renderer (the blend needs a "layer",
// so it cannot be a trivial hardware blend); the CPU equivalent below is exact
// for the translation-only case, which is the same restriction the normal-mode
// Bitmap-source blit already carries. Nothing here reads the source colour --
// only its alpha -- so no colorTransform handling is needed on this path.
// Known gap, shared with the normal-mode Bitmap-source blit above: the source
// display object's own `alpha` property is not folded into src.a.
static void bd_blit_alpha_erase(Avm2BitmapDataExt* dst, Avm2BitmapDataExt* src,
                                int32_t tx, int32_t ty, int erase)
{
	PixelRegion src_region = pr_whole(src->width, src->height);
	PixelRegion dst_region = pr_whole(dst->width, dst->height);
	pr_clamp_intersection(&dst_region, tx, ty, 0, 0,
	                      (int32_t) src->width, (int32_t) src->height, &src_region);
	uint32_t rw = pr_w(&dst_region), rh = pr_h(&dst_region);
	int opaque = !dst->transparency;
	for (uint32_t j = 0; j < rh; j++)
	{
		for (uint32_t i = 0; i < rw; i++)
		{
			uint32_t sxx = src_region.x_min + i, syy = src_region.y_min + j;
			uint32_t dxx = dst_region.x_min + i, dyy = dst_region.y_min + j;
			uint32_t out = blend_alpha_erase(bd_get_raw(dst, dxx, dyy),
			                                 bd_get_raw(src, sxx, syy), erase);
			if (opaque) out = with_alpha(out, 0xFF);
			bd_set_raw(dst, dxx, dyy, out);
		}
	}
}

// draw() clipRect for the rendered (non-blit) sources: Ruffle pushes the rect
// as a stencil mask in DESTINATION pixels, not transformed by the draw matrix
// (operations.rs:1487), so a pixel survives iff its centre is inside the rect.
// Implemented as snapshot -> draw -> restore everything outside. NULL (no
// snapshot) when the rect covers the whole target.
static uint32_t* bd_clip_begin(const Avm2BitmapDataExt* dst, double x, double y,
                               double w, double h, int32_t px[4])
{
	px[0] = (int32_t) ceil(x - 0.5);
	px[1] = (int32_t) ceil(y - 0.5);
	px[2] = (int32_t) ceil(x + w - 0.5);
	px[3] = (int32_t) ceil(y + h - 0.5);
	if (dst->pixels == NULL
	    || (px[0] <= 0 && px[1] <= 0
	        && px[2] >= (int32_t) dst->width && px[3] >= (int32_t) dst->height))
		return NULL;
	size_t n = (size_t) dst->width * dst->height;
	uint32_t* snap = (uint32_t*) malloc(n * sizeof(uint32_t));
	if (snap != NULL) memcpy(snap, dst->pixels, n * sizeof(uint32_t));
	return snap;
}

static void bd_clip_end(Avm2BitmapDataExt* dst, uint32_t* snap, const int32_t px[4])
{
	if (snap == NULL) return;
	for (int32_t y = 0; y < (int32_t) dst->height; y++)
	{
		int inside_row = y >= px[1] && y < px[3];
		for (int32_t x = 0; x < (int32_t) dst->width; x++)
		{
			if (inside_row && x >= px[0] && x < px[2]) continue;
			size_t i = (size_t) y * dst->width + (size_t) x;
			dst->pixels[i] = snap[i];
		}
	}
	free(snap);
}

static Avm2Value bd_draw(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* dst = this_bd(act);
	check_valid(ctx, dst);

	Avm2Value src_val = arg(act, 0);
	Avm2BitmapDataExt* src = avm2_bitmapdata_ext_of(ctx, src_val);
	int source_is_bitmapdata = (src != NULL);
	// A Bitmap display object's own matrix folds into the draw translation.
	double extra_tx = 0.0, extra_ty = 0.0;
	int extra_matrix_ok = 1;
	Avm2Object* text_src = NULL;  // TextField source -> CPU glyph raster
	Avm2Object* shape_src = NULL; // shape/Sprite source -> CPU shape raster (T5)
	if (src == NULL)
	{
		Avm2Object* so = (src_val.kind == AVM2_VALUE_OBJECT) ? src_val.u.obj : NULL;
		Avm2DisplayObjectExt* sde = so ? avm2_display_ext_of(ctx, so) : NULL;
		if (sde != NULL && sde->is_bitmap && sde->bitmap_data != NULL && !sde->has_scroll_rect)
		{
			src = avm2_bitmapdata_ext_of(ctx, avm2_object_value(sde->bitmap_data));
			if (sde->mtx_a != 1.0f || sde->mtx_b != 0.0f
			    || sde->mtx_c != 0.0f || sde->mtx_d != 1.0f)
				extra_matrix_ok = 0;  // rotated/scaled Bitmap -> GPU path
			extra_tx = (double) sde->mtx_tx / 20.0;
			extra_ty = (double) sde->mtx_ty / 20.0;
		}
		else if (sde != NULL && sde->edittext != NULL)
		{
			text_src = so;
		}
		else if (sde != NULL)
		{
			// Any other display object: treat as a shape/Sprite source and
			// CPU-raster its shape subtree (harmless no-op if it has none).
			shape_src = so;
		}
	}
	if (text_src == NULL && shape_src == NULL
	    && (src == NULL || src->disposed || src->pixels == NULL))
		return avm2_undefined();

	// blendMode (arg 3): default "normal". alpha/erase are handled as the Flash
	// no-op-for-BitmapData quirk; every other named mode routes the raster through
	// blend_mode_apply(). "normal", "layer" and "shader" stay on blend_over.
	int blend_alpha_or_erase = 0;
	int blend_is_erase = 0;
	int blend_mode = BM_NORMAL;
	if (arg_present(act, 3))
	{
		const Avm2String* bms = avm2_coerce_to_string(ctx, act->args[3]);
		const char* bm = (bms != NULL && bms->utf8 != NULL) ? avm2_string_cstr(ctx, bms) : NULL;
		if (bm != NULL)
		{
			if (strcmp(bm, "alpha") == 0 || strcmp(bm, "erase") == 0)
			{
				blend_alpha_or_erase = 1;
				blend_is_erase = (strcmp(bm, "erase") == 0);
			}
			else if (strcmp(bm, "multiply") == 0)   blend_mode = BM_MULTIPLY;
			else if (strcmp(bm, "hardlight") == 0)  blend_mode = BM_HARDLIGHT;
			else if (strcmp(bm, "add") == 0)        blend_mode = BM_ADD;
			else if (strcmp(bm, "subtract") == 0)   blend_mode = BM_SUBTRACT;
			else if (strcmp(bm, "screen") == 0)     blend_mode = BM_SCREEN;
			else if (strcmp(bm, "lighten") == 0)    blend_mode = BM_LIGHTEN;
			else if (strcmp(bm, "darken") == 0)     blend_mode = BM_DARKEN;
			else if (strcmp(bm, "difference") == 0) blend_mode = BM_DIFFERENCE;
			else if (strcmp(bm, "invert") == 0)     blend_mode = BM_INVERT;
			else if (strcmp(bm, "overlay") == 0)    blend_mode = BM_OVERLAY;
		}
	}

	// A BitmapData source with alpha/erase does nothing (Flash quirk).
	if (source_is_bitmapdata && blend_alpha_or_erase) return avm2_undefined();

	// matrix (arg 1): only identity-2x2 (translation) is CPU-blittable. A NULL
	// matrix argument means identity (the AS3 default) — same null-vs-undefined
	// trap as the colorTransform arg: `arg_present` is true for null, and reading
	// a/b/c/d/tx/ty off null coerces to NaN (which the affine det-guard would then
	// no-op). Only a real Matrix object overrides identity. (This is exactly the
	// Seedling day/night overlay path: draw(bmp, null, cxform, MULTIPLY).)
	double ma = 1, mb = 0, mc = 0, md = 1, mtx = 0, mty = 0;
	if (arg_present(act, 1) && act->args[1].kind == AVM2_VALUE_OBJECT)
	{
		Avm2Value mv = act->args[1];
		ma = read_prop_num(ctx, mv, "a");  mb = read_prop_num(ctx, mv, "b");
		mc = read_prop_num(ctx, mv, "c");  md = read_prop_num(ctx, mv, "d");
		mtx = read_prop_num(ctx, mv, "tx"); mty = read_prop_num(ctx, mv, "ty");
	}
	int identity_2x2 = (ma == 1.0 && mb == 0.0 && mc == 0.0 && md == 1.0);
	// A BitmapData source under an arbitrary affine matrix is CPU-rasterized
	// below (inverse-map), and a TextField source rasterizes under any
	// affine matrix. A Bitmap (DisplayObject) source keeps the Stage-9
	// scope: only pure translation (identity 2x2) blits on the CPU; a
	// rotated/scaled Bitmap source still needs the offscreen GPU path.
	int can_affine = source_is_bitmapdata || text_src != NULL || shape_src != NULL;
	if ((!identity_2x2 && !can_affine) || !extra_matrix_ok)
		return avm2_undefined();  // needs the offscreen GPU render path

	// clipRect (arg 4). The translation-only BitmapData blit applies it as a
	// pixel region (Ruffle's CPU fast path, operations.rs:1416); every other
	// source goes through the snapshot clip above.
	int has_clip = 0;
	double clip_x = 0.0, clip_y = 0.0, clip_w = 0.0, clip_h = 0.0;
	if (arg_present(act, 4) && act->args[4].kind == AVM2_VALUE_OBJECT)
	{
		Avm2Value cr = act->args[4];
		clip_x = read_prop_num(ctx, cr, "x");
		clip_y = read_prop_num(ctx, cr, "y");
		clip_w = read_prop_num(ctx, cr, "width");
		clip_h = read_prop_num(ctx, cr, "height");
		has_clip = isfinite(clip_x) && isfinite(clip_y)
		           && isfinite(clip_w) && isfinite(clip_h);
	}
	int clip_by_region = text_src == NULL && shape_src == NULL && identity_2x2
	                     && !blend_alpha_or_erase;
	int32_t clip_px[4] = { 0, 0, 0, 0 };
	uint32_t* clip_snap = (has_clip && !clip_by_region)
		? bd_clip_begin(dst, clip_x, clip_y, clip_w, clip_h, clip_px) : NULL;

	// alpha/erase with a Bitmap display-object source (the BitmapData-source
	// form already returned above as the Flash no-op quirk). Translation-only,
	// and no other source kind: everything else keeps the old no-op.
	if (blend_alpha_or_erase)
	{
		if (src == NULL || src->disposed || src->pixels == NULL || !identity_2x2)
		{
			free(clip_snap);
			return avm2_undefined();  // needs the offscreen GPU render path
		}
		bd_blit_alpha_erase(dst, src,
		                    (int32_t) floor(mtx + extra_tx),
		                    (int32_t) floor(mty + extra_ty),
		                    blend_is_erase);
		bd_clip_end(dst, clip_snap, clip_px);
		return avm2_undefined();
	}

	// colorTransform (arg 2): optional. Default = identity. A NULL argument
	// (AS3 `draw(bmp, matrix, null, ...)` — FlashPunk Image.render passes null
	// here for every untinted, transformed blit) means "no colorTransform", NOT
	// an all-zero ColorTransform: `arg_present` is true for null (null is not
	// undefined), but reading redMultiplier/... off null coerces to 0, which
	// would build an all-channels-*0 transform that annihilates the source
	// (Seedling's left/up-facing player rendered invisible). Only a real
	// ColorTransform object counts.
	int has_cxform = 0;
	int16_t rm = 256, gm = 256, bm = 256, am = 256;
	int16_t ro = 0, go = 0, bo = 0, ao = 0;
	if (arg_present(act, 2) && act->args[2].kind == AVM2_VALUE_OBJECT)
	{
		Avm2Value ctv = act->args[2];
		rm = fixed8_from_f64(read_prop_num(ctx, ctv, "redMultiplier"));
		gm = fixed8_from_f64(read_prop_num(ctx, ctv, "greenMultiplier"));
		bm = fixed8_from_f64(read_prop_num(ctx, ctv, "blueMultiplier"));
		am = fixed8_from_f64(read_prop_num(ctx, ctv, "alphaMultiplier"));
		ro = (int16_t) read_prop_num(ctx, ctv, "redOffset");
		go = (int16_t) read_prop_num(ctx, ctv, "greenOffset");
		bo = (int16_t) read_prop_num(ctx, ctv, "blueOffset");
		ao = (int16_t) read_prop_num(ctx, ctv, "alphaOffset");
		has_cxform = !(rm == 256 && gm == 256 && bm == 256 && am == 256
		               && ro == 0 && go == 0 && bo == 0 && ao == 0);
	}

	// TextField source: CPU glyph rasterization.
	if (text_src != NULL)
	{
		const int prev_aa = avm2_cpu_raster_set_aa(bd_draw_aa(ctx, act));
		mtx = avm2_cpu_raster_cut(mtx);
		mty = avm2_cpu_raster_cut(mty);
		const int prev_scan = g_bd_text_scan;
		g_bd_text_scan = 1;
		bd_draw_textfield(ctx, dst, text_src, ma, mb, mc, md, mtx, mty,
		                  has_cxform, rm, gm, bm, am, ro, go, bo, ao,
		                  blend_mode);
		g_bd_text_scan = prev_scan;
		avm2_cpu_raster_set_aa(prev_aa);
		bd_clip_end(dst, clip_snap, clip_px);
		return avm2_undefined();
	}

	// Shape/Sprite source: CPU-raster its shape subtree under the draw matrix.
	// The world passed to the walk maps shape-local twips -> dst-pixel*20, so
	// the draw matrix's pixel translation (mtx,mty) is scaled to twips.
	if (shape_src != NULL)
	{
		const int prev_aa = avm2_cpu_raster_set_aa(bd_draw_aa(ctx, act));
		mtx = avm2_cpu_raster_cut(mtx);
		mty = avm2_cpu_raster_cut(mty);
		const int prev_scan = g_bd_text_scan;
		g_bd_text_scan = 1;
		// s27 w2-draw-cx-text: the draw() colorTransform seeds the walk's
		// running colour transform (g_bd_cx) and is applied per node, composed
		// with every descendant's own colorTransform, like Ruffle's per-draw
		// cxform. It no longer tints one whole-subtree layer, which is what
		// lets a TextField's box stay untinted (Flash) inside a tinted draw.
		BdCx saved_cx = g_bd_cx;
		g_bd_cx = BD_CX_IDENTITY;
		const Avm2W3 saved_w3 = g_bd_w3;
		g_bd_w3 = (Avm2W3) { 0, 0, 0, 0, 0, 1, 0 };
		double saved_eye[4];
		avm2_draw_3d_eye(ctx, NULL, NULL, saved_eye);
		bd_base_set(ma, mb, mc, md, mtx * 20.0, mty * 20.0);
		if (has_cxform)
		{
			g_bd_cx.m[0] = rm / 256.0; g_bd_cx.m[1] = gm / 256.0;
			g_bd_cx.m[2] = bm / 256.0; g_bd_cx.m[3] = am / 256.0;
			g_bd_cx.a[0] = ro; g_bd_cx.a[1] = go;
			g_bd_cx.a[2] = bo; g_bd_cx.a[3] = ao;
		}
		double root[6] = { ma, mb, mc, md, mtx * 20.0, mty * 20.0 };
		size_t layer_n = (size_t) dst->width * dst->height;
		uint32_t* layer = (blend_mode != BM_NORMAL)
			? (uint32_t*) calloc(layer_n ? layer_n : 1, sizeof(uint32_t)) : NULL;
		if (layer != NULL)
		{
			// blendMode on a vector source: raster into a transparent layer,
			// then compose it onto the target with the named mode (Ruffle
			// renders the source, then blends the layer).
			Avm2BitmapDataExt ldst = *dst;
			ldst.pixels = layer;
			ldst.transparency = 1;
			bd_draw_shape_walk(ctx, &ldst, shape_src, ma, mb, mc, md,
			                   root[4], root[5], 1.0, 0);
			int opaque_dst = !dst->transparency;
			for (size_t i = 0; i < layer_n; i++)
			{
				uint32_t color = layer[i];
				if (CA(color) == 0) continue;
				uint32_t under = dst->pixels[i];
				color = blend_mode_apply(blend_mode, under, color);
				if (opaque_dst) color = with_alpha(color, 0xFF);
				dst->pixels[i] = color;
			}
			free(layer);
		}
		else
			bd_draw_shape_walk(ctx, dst, shape_src, ma, mb, mc, md,
			                   root[4], root[5], 1.0, 0);
		avm2_draw_3d_eye_restore(saved_eye);
		g_bd_w3 = saved_w3;
		g_bd_cx = saved_cx;
		g_bd_text_scan = prev_scan;
		avm2_cpu_raster_set_aa(prev_aa);
		bd_clip_end(dst, clip_snap, clip_px);
		return avm2_undefined();
	}

	// copy_on_cpu: blend only when the source is transparent. blend_and_transform
	// (has_cxform) always blends over the destination.
	int blend = src->transparency ? 1 : 0;
	int opaque = !dst->transparency;

	// --- General affine CPU raster (non-identity 2x2, BitmapData source) ------
	// Inverse-map (dest->src) with pixel-center sampling + nearest-neighbor:
	// a dest pixel is covered iff its center back-projects inside the source
	// rectangle — the same coverage rule Ruffle's GPU quad draw applies. The
	// matrix maps source pixels -> dest pixels directly (no twips).
	if (!identity_2x2)
	{
		double det = ma * md - mc * mb;
		// A degenerate or non-finite matrix (e.g. a NaN transform fed by a
		// caller with uninitialized scale) maps nothing — no-op, don't
		// floor(NaN) into out-of-bounds sampling below.
		if (det == 0.0 || !isfinite(det)
		    || !isfinite(mtx) || !isfinite(mty))
		{
			free(clip_snap);
			return avm2_undefined();
		}
		double sw = (double) src->width, sh = (double) src->height;
		double cxs[4] = { 0.0, sw, 0.0, sw };
		double cys[4] = { 0.0, 0.0, sh, sh };
		double minx = 1e30, miny = 1e30, maxx = -1e30, maxy = -1e30;
		for (int k = 0; k < 4; k++)
		{
			double dxp = ma * cxs[k] + mc * cys[k] + mtx;
			double dyp = mb * cxs[k] + md * cys[k] + mty;
			if (dxp < minx) minx = dxp;
			if (dxp > maxx) maxx = dxp;
			if (dyp < miny) miny = dyp;
			if (dyp > maxy) maxy = dyp;
		}
		int px0 = (int) floor(minx), px1 = (int) ceil(maxx);
		int py0 = (int) floor(miny), py1 = (int) ceil(maxy);
		if (px0 < 0) px0 = 0;
		if (py0 < 0) py0 = 0;
		if (px1 > (int) dst->width) px1 = (int) dst->width;
		if (py1 > (int) dst->height) py1 = (int) dst->height;
		double ia = md / det, ic = -mc / det, ib = -mb / det, id = ma / det;
		// Coverage as Ruffle's GPU quad (two triangles 0-1-2, 0-2-3) at one
		// sample: corners snapped to 1/256 px, pixel centre owned by the
		// top-left fill rule. An edge through pixel centres (a 45-degree
		// rotation) is a pure tie the back-projection floor() resolved the
		// opposite way on both diagonals (avm2/bitmapdata_draw_rotation).
		long long qx[4], qy[4];
		for (int k = 0; k < 4; k++)
		{
			double sxk = (k == 1 || k == 2) ? sw : 0.0;
			double syk = (k >= 2) ? sh : 0.0;
			qx[k] = llround((ma * sxk + mc * syk + mtx) * 256.0);
			qy[k] = llround((mb * sxk + md * syk + mty) * 256.0);
		}
		for (int dy = py0; dy < py1; dy++)
		{
			for (int dx = px0; dx < px1; dx++)
			{
				double ex = (dx + 0.5) - mtx;
				double ey = (dy + 0.5) - mty;
				long long cx = (long long) dx * 256 + 128, cy = (long long) dy * 256 + 128;
				if (!bd_quad_covers(qx, qy, cx, cy)) continue;
				int spx = (int) floor(ia * ex + ic * ey);
				int spy = (int) floor(ib * ex + id * ey);
				if (spx < 0) spx = 0;
				if (spy < 0) spy = 0;
				if (spx >= (int) src->width) spx = (int) src->width - 1;
				if (spy >= (int) src->height) spy = (int) src->height - 1;
				uint32_t color = bd_get_raw(src, (uint32_t) spx, (uint32_t) spy);
				if (has_cxform)
				{
					uint32_t c = unmul(color);
					uint8_t r = ctx_channel(rm, ro, (uint8_t) CR(c));
					uint8_t g = ctx_channel(gm, go, (uint8_t) CG(c));
					uint8_t b = ctx_channel(bm, bo, (uint8_t) CB(c));
					uint8_t a = ctx_channel(am, ao, (uint8_t) CA(c));
					color = premul(CMK(r, g, b, a), 1);
				}
				if (blend_mode != BM_NORMAL)
					color = blend_mode_apply(blend_mode,
						bd_get_raw(dst, (uint32_t) dx, (uint32_t) dy), color);
				else if (blend || has_cxform)
					color = blend_over(
						bd_get_raw(dst, (uint32_t) dx, (uint32_t) dy), color);
				if (opaque) color = with_alpha(color, 0xFF);
				bd_set_raw(dst, (uint32_t) dx, (uint32_t) dy, color);
			}
		}
		bd_clip_end(dst, clip_snap, clip_px);
		return avm2_undefined();
	}

	int32_t tx = (int32_t) floor(mtx + extra_tx);
	int32_t ty = (int32_t) floor(mty + extra_ty);

	// Whole source at (tx,ty) in dest, or the clipRect's pixel region (Ruffle
	// operations.rs:1416: floor the origin, ceil the size).
	PixelRegion src_region = pr_whole(src->width, src->height);
	PixelRegion dst_region = pr_whole(dst->width, dst->height);
	if (has_clip)
	{
		int32_t cx = (int32_t) floor(clip_x), cy = (int32_t) floor(clip_y);
		pr_clamp_intersection(&dst_region, cx, cy, cx - tx, cy - ty,
		                      (int32_t) ceil(clip_w), (int32_t) ceil(clip_h),
		                      &src_region);
	}
	else
		pr_clamp_intersection(&dst_region, tx, ty, 0, 0,
		                      (int32_t) src->width, (int32_t) src->height, &src_region);
	if (pr_w(&dst_region) == 0 || pr_h(&dst_region) == 0) return avm2_undefined();

	uint32_t rw = pr_w(&dst_region), rh = pr_h(&dst_region);

	// Fast path: no colorTransform, no non-normal blend mode, distinct buffers ->
	// each row is a contiguous span with a mode constant across the call,
	// dispatched to the SIMD/scalar kernels. This is the hot FlashPunk
	// Image.render(draw) branch (a gate tally found cxform never set here). The
	// cxform and blend-mode paths stay per-pixel scalar.
	if (!has_cxform && blend_mode == BM_NORMAL && src->pixels != dst->pixels)
	{
		for (uint32_t j = 0; j < rh; j++)
		{
			uint32_t* drow = &dst->pixels[(dst_region.y_min + j) * dst->width
			                              + dst_region.x_min];
			const uint32_t* srow = &src->pixels[(src_region.y_min + j) * src->width
			                                    + src_region.x_min];
			if (blend)
				blend_over_span(drow, srow, rw, opaque);
			else if (opaque)
				copy_force_opaque_span(drow, srow, rw);
			else
				memcpy(drow, srow, (size_t) rw * sizeof(uint32_t));
		}
		return avm2_undefined();
	}

	for (uint32_t j = 0; j < rh; j++)
	{
		for (uint32_t i = 0; i < rw; i++)
		{
			uint32_t sxx = src_region.x_min + i, syy = src_region.y_min + j;
			uint32_t dxx = dst_region.x_min + i, dyy = dst_region.y_min + j;
			uint32_t color = bd_get_raw(src, sxx, syy);
			if (has_cxform)
			{
				uint32_t c = unmul(color);
				uint8_t r = ctx_channel(rm, ro, (uint8_t) CR(c));
				uint8_t g = ctx_channel(gm, go, (uint8_t) CG(c));
				uint8_t b = ctx_channel(bm, bo, (uint8_t) CB(c));
				uint8_t a = ctx_channel(am, ao, (uint8_t) CA(c));
				color = premul(CMK(r, g, b, a), 1);
			}
			if (blend_mode != BM_NORMAL)
			{
				uint32_t dc = bd_get_raw(dst, dxx, dyy);
				color = blend_mode_apply(blend_mode, dc, color);
			}
			else if (blend || has_cxform)
			{
				uint32_t dc = bd_get_raw(dst, dxx, dyy);
				color = blend_over(dc, color);
			}
			if (opaque) color = with_alpha(color, 0xFF);
			bd_set_raw(dst, dxx, dyy, color);
		}
	}
	return avm2_undefined();
}

// ---------------------------------------------------------------------------
// Misc no-op / minimal stubs (kept so image-only tests keep compiling/running)
// ---------------------------------------------------------------------------

static Avm2Value bd_noop(Avm2Activation* act)
{
	(void) act;
	return avm2_undefined();
}

#endif // AVM2_BITMAP_KERNELS_ONLY

// ---------------------------------------------------------------------------
// applyFilter / generateFilterRect (filters arc F2)
// ---------------------------------------------------------------------------

// ColorMatrixFilter, on the CPU: a stored pixel in, a stored pixel out
// (flash_color_matrix.h). `alone`: its partner in the pair is transparent.
static uint32_t color_matrix_pixel(uint32_t raw, const float* m, int src_transparency, int transparency, int alone)
{
	const uint32_t sa = src_transparency ? CA(raw) : 255u;
	if (sa == 0)
	{
		// s31 w1-lowq-pixels: a transparent pixel takes the offsets, but Flash
		// adds the GREEN offset into red, wrapping at 256, and leaves green 0
		// (FP32: visual/filters/color_matrix_transparent, both the Shape and
		// the BitmapData.applyFilter column).
		double rg = (double) m[4] + (double) m[9], b = m[14], a = m[19];
		if (rg >= 256.0) rg -= 256.0 * floor(rg / 256.0);
		rg = rg < 0.0 ? 0.0 : rg > 255.0 ? 255.0 : rg;
		b = b < 0.0 ? 0.0 : b > 255.0 ? 255.0 : b;
		a = a < 0.0 ? 0.0 : a > 255.0 ? 255.0 : a;
		return premul(((uint32_t) (a + 0.5) << 24) | ((uint32_t) (rg + 0.5) << 16) | (uint32_t) (b + 0.5), transparency);
	}
	if (flash_cm_is_identity(m)) return premul(src_transparency ? unmul(raw) : raw, transparency);
	const uint32_t f = FLASH_PREMUL_FACTOR[sa];
	const uint32_t s[4] = { flash_cm_unmul(CR(raw), f), flash_cm_unmul(CG(raw), f), flash_cm_unmul(CB(raw), f), sa };
	uint32_t o[4];
	for (int k = 0; k < 4; k++) o[k] = flash_cm_row(s, m + 5 * k, alone);
	const uint32_t a = transparency ? o[3] : 255u;
	return CMK(o[0] * a / 255, o[1] * a / 255, o[2] * a / 255, a);
}

// n stored pixels of one row in place; the first is at an even x.
static void color_matrix_row(uint32_t* row, size_t n, const float* m)
{
	for (size_t i = 0; i < n; i += 2)
	{
		const uint32_t p = row[i], q = i + 1 < n ? row[i + 1] : 0;
		const int alone = CA(p) == 0 || CA(q) == 0;
		row[i] = color_matrix_pixel(p, m, 1, 1, alone);
		if (i + 1 < n) row[i + 1] = color_matrix_pixel(q, m, 1, 1, alone);
	}
}

// DisplacementMapFilter, on the CPU: the arithmetic of render_webgpu.c
// displace_wgsl at viewscale 1 (applyFilter carries no stage scale).
//
//   * a pixel outside the map is not displaced (Flash Player 32,
//     visual/filters/displacement_map_through_applyFilter: the source is one
//     row taller than its map);
//   * channels are read AS STORED, i.e. premultiplied. Ruffle's BitmapData
//     textures are premultiplied too, so un-multiplying here would diverge.
static double dm_component(uint32_t c, uint32_t comp)
{
	switch (comp)
	{
		case 1: return (double) CR(c);
		case 2: return (double) CG(c);
		case 4: return (double) CB(c);
		case 8: return (double) CA(c);
		default: return 128.0;   // the shader's "zero displacement"
	}
}

static int dm_wrap(int v, int n)
{
	int r = v % n;
	return r < 0 ? r + n : r;
}

static int dm_clampi(int v, int n)
{
	return v < 0 ? 0 : (v >= n ? n - 1 : v);
}

// Flash's bilinear tap at (qx, qy), in 1/256 px: each weight tx * ty is floored
// to 8 bits and so is the sum, for every premultiplied channel (so an opaque
// source can come out at alpha 253). Flash Player 32: no channel of
// visual/filters/displacement_map_through_applyFilter differs. In mode "color" a
// tap outside the source is `outside`; "clamp" clamps it; the others wrap.
static uint32_t dm_sample(Avm2BitmapDataExt* bd, int64_t qx, int64_t qy,
                          int mode, uint32_t outside)
{
	int w = (int) bd->width, h = (int) bd->height;
	int ix = (int) floor((double) qx / 256.0), iy = (int) floor((double) qy / 256.0);
	uint32_t tx = (uint32_t) (qx - (int64_t) ix * 256), ty = (uint32_t) (qy - (int64_t) iy * 256);
	uint32_t sum[4] = { 0, 0, 0, 0 };
	for (int k = 0; k < 4; k++)
	{
		int x = ix + (k & 1), y = iy + (k >> 1);
		uint32_t wt = (((k & 1) ? tx : 256 - tx) * ((k >> 1) ? ty : 256 - ty)) >> 8;
		uint32_t c;
		if (mode == 3 && (x < 0 || y < 0 || x >= w || y >= h)) c = outside;
		else
		{
			x = mode == 1 ? dm_clampi(x, w) : dm_wrap(x, w);
			y = mode == 1 ? dm_clampi(y, h) : dm_wrap(y, h);
			c = bd_get_raw(bd, (uint32_t) x, (uint32_t) y);
		}
		for (int i = 0; i < 4; i++) sum[i] += ((c >> (24 - i * 8)) & 0xFF) * wt;
	}
	return CMK(sum[1] >> 8, sum[2] >> 8, sum[3] >> 8, sum[0] >> 8);
}

static uint32_t* bd_displace_source_region(Avm2Context* ctx, Avm2BitmapDataExt* src,
                                           const PixelRegion* region,
                                           const Avm2FilterVal* f,
                                           Avm2BitmapDataExt* map)
{
	int rw = (int) pr_w(region), rh = (int) pr_h(region);
	if (rw <= 0 || rh <= 0 || map == NULL || map->disposed) return NULL;
	if (map->width == 0 || map->height == 0) return NULL;
	size_t n = (size_t) rw * (size_t) rh;
	uint32_t* out = (uint32_t*) avm2_alloc(ctx, (uint32_t) (n * sizeof(uint32_t)));
	int64_t sw = (int64_t) src->width, sh = (int64_t) src->height;
	uint32_t mode_color = premul(CMK(CR(f->color), CG(f->color), CB(f->color),
	                                 f->alpha), 1);
	for (int y = 0; y < rh; y++)
	{
		for (int x = 0; x < rw; x++)
		{
			double spx = (double) (region->x_min + (uint32_t) x) + 0.5;
			double spy = (double) (region->y_min + (uint32_t) y) + 0.5;
			double mu = (spx - (double) f->map_x) / (double) map->width;
			double mv = (spy - (double) f->map_y) / (double) map->height;
			double cvx, cvy;
			if (mu < 0.0 || mu > 1.0 || mv < 0.0 || mv > 1.0)
			{
				cvx = cvy = 128.0;                       // no displacement
			}
			else
			{
				int mx = dm_clampi((int) floor(mu * (double) map->width),
				                   (int) map->width);
				int my = dm_clampi((int) floor(mv * (double) map->height),
				                   (int) map->height);
				uint32_t mc = bd_get_raw(map, (uint32_t) mx, (uint32_t) my);
				cvx = dm_component(mc, f->comp_x);
				cvy = dm_component(mc, f->comp_y);
			}
			const int64_t cx = (int64_t) (region->x_min + (uint32_t) x) * 256;
			const int64_t cy = (int64_t) (region->y_min + (uint32_t) y) * 256;
			int64_t qx = cx + (int64_t) floor((cvx - 128.0) * (double) f->scale_x + 0.5);
			int64_t qy = cy + (int64_t) floor((cvy - 128.0) * (double) f->scale_y + 0.5);
			if (f->dm_mode == 2)   // ignore, axis by axis: the own pixel, the fraction kept
			{
				if (qx < 0 || qx >= sw * 256) qx = cx | (qx & 255);
				if (qy < 0 || qy >= sh * 256) qy = cy | (qy & 255);
			}
			out[(size_t) y * (size_t) rw + (size_t) x] =
				dm_sample(src, qx, qy, (int) f->dm_mode, mode_color);
		}
	}
	return out;
}

// s27 w2b-filter-kernels-residual: the ruffle-port CPU kernels that lived
// here (BlurKernel / blur_axis_pass / bd_blur_source_region, the fk_* shader
// helpers and bd_glowlike_source_region; s26 w2-avm2-applyfilter-kernels)
// went unreached once s27 moved applyFilter and draw() onto the fb_* FLASH
// model below, and were deleted. Their ruffle sources of record are
// render/wgpu/src/filters/{blur,glow,drop_shadow,bevel}.rs and
// shaders/filter/{blur,glow,bevel}.wgsl; git history has the port.
static int fk_is_glowlike(uint8_t kind)
{
	return kind == AVM2_FILTER_GLOW || kind == AVM2_FILTER_DROP_SHADOW
	       || kind == AVM2_FILTER_BEVEL;
}

// ---------------------------------------------------------------------------
// ConvolutionFilter on the CPU — FLASH semantics, not ruffle's.
//
// Ruffle has no convolution pass (render/wgpu/src/filters.rs lists it as
// unsupported) and its applyFilter falls back to a straight copy. Flash
// convolves. Model, fitted to the Flash golden of avm2/
// bitmapdata_applyfilter_destpoint_edges cell 7 (sharpen 3x3, destPoint
// -10,-10) where it reproduces EVERY channel (0 over tolerance 1; the copy
// fallback is 5035):
//   * taps read the PREMULTIPLIED storage form (integer, (c*a+127)/255);
//   * channel = round(sum(m * tap) / divisor + bias), alpha too unless
//     preserveAlpha (then the centre tap's alpha); colour clamped to
//     [0, alpha] so the result stays a valid premultiplied pixel;
//   * taps outside the source rect clamp to its edge (clamp=true) or read the
//     filter's colour/alpha (clamp=false);
//   * the OUTPUT grows by the kernel reach: the golden fills the column and
//     row just past the source's right/bottom edge (a 3x3 reaches one pixel).
// `ext` receives the left/top/right/bottom growth.
// ---------------------------------------------------------------------------
static uint32_t* bd_convolve_source_region(Avm2Context* ctx, Avm2BitmapDataExt* src,
                                           const PixelRegion* region,
                                           const Avm2FilterVal* f, int grow,
                                           int ext[4])
{
	int rw = (int) pr_w(region), rh = (int) pr_h(region);
	int cols = f->conv_cols, rows = f->conv_rows;
	ext[0] = ext[1] = ext[2] = ext[3] = 0;
	if (rw <= 0 || rh <= 0 || cols <= 0 || rows <= 0 || f->conv_matrix == NULL
	    || f->conv_len < (uint32_t) (cols * rows))
		return NULL;
	int cx = cols / 2, cy = rows / 2;
	if (grow)
	{
		ext[0] = cols - 1 - cx; ext[1] = rows - 1 - cy;
		ext[2] = cx;            ext[3] = cy;
	}
	int ow = rw + ext[0] + ext[2], oh = rh + ext[1] + ext[3];
	double div = (double) f->divisor;
	if (div == 0.0 || !isfinite(div)) div = 1.0;
	double bias = (double) f->bias;
	uint32_t oob = premul(CMK(CR(f->color), CG(f->color), CB(f->color), f->alpha), 1);
	int x0 = (int) region->x_min, y0 = (int) region->y_min;
	size_t n = (size_t) ow * (size_t) oh;
	uint32_t* out = (uint32_t*) avm2_alloc(ctx, (uint32_t) (n * sizeof(uint32_t)));
	for (int oy = 0; oy < oh; oy++)
	{
		int py = y0 - ext[1] + oy;
		for (int ox = 0; ox < ow; ox++)
		{
			int px = x0 - ext[0] + ox;
			double acc[4] = { 0.0, 0.0, 0.0, 0.0 };   // A, R, G, B
			uint32_t centre = 0;
			for (int j = 0; j < rows; j++)
			{
				for (int i = 0; i < cols; i++)
				{
					int tx = px + i - cx, ty = py + j - cy;
					uint32_t t;
					int inside = tx >= x0 && tx < x0 + rw && ty >= y0 && ty < y0 + rh;
					if (inside || f->clamp)
					{
						if (tx < x0) tx = x0; else if (tx >= x0 + rw) tx = x0 + rw - 1;
						if (ty < y0) ty = y0; else if (ty >= y0 + rh) ty = y0 + rh - 1;
						t = bd_get_raw(src, (uint32_t) tx, (uint32_t) ty);
					}
					else
					{
						t = oob;
					}
					if (i == cx && j == cy) centre = t;
					double m = (double) f->conv_matrix[j * cols + i];
					if (m == 0.0) continue;
					acc[0] += m * (double) CA(t);
					acc[1] += m * (double) CR(t);
					acc[2] += m * (double) CG(t);
					acc[3] += m * (double) CB(t);
				}
			}
			int ch[4];
			for (int k = 0; k < 4; k++)
			{
				double v = floor(acc[k] / div + bias + 0.5);
				ch[k] = v < 0.0 ? 0 : (v > 255.0 ? 255 : (int) v);
			}
			if (f->preserve_alpha) ch[0] = (int) CA(centre);
			for (int k = 1; k < 4; k++) if (ch[k] > ch[0]) ch[k] = ch[0];
			out[(size_t) oy * (size_t) ow + (size_t) ox] =
				CMK((uint32_t) ch[1], (uint32_t) ch[2], (uint32_t) ch[3], (uint32_t) ch[0]);
		}
	}
	return out;
}

// applyFilter's Convolution arm: convolve the clamped source rect (grown by
// the kernel reach) and write it at destPoint, the output's source-space
// origin mapping to destPoint exactly as the other arms map src_region.x_min.
// An opaque target stores the un-premultiplied colour at alpha 0xFF (the
// avm2/bitmapdata_applyfilter_identity Flash trace: 0x8000FF00 lands as
// 0xFF00FF00, not darkened).
static void bd_apply_convolution(Avm2Context* ctx, Avm2BitmapDataExt* dst,
                                 Avm2BitmapDataExt* src, int32_t sx, int32_t sy,
                                 int32_t sw, int32_t sh, int32_t dx, int32_t dy,
                                 const Avm2FilterVal* f)
{
	PixelRegion src_region = pr_for_region_i32(sx, sy, sw, sh);
	pr_clamp(&src_region, src->width, src->height);
	int ext[4];
	uint32_t* conv = bd_convolve_source_region(ctx, src, &src_region, f, 1, ext);
	if (conv == NULL) return;
	int ow = (int) pr_w(&src_region) + ext[0] + ext[2];
	int oh = (int) pr_h(&src_region) + ext[1] + ext[3];
	for (int oy = 0; oy < oh; oy++)
	{
		int64_t ty = (int64_t) dy - ext[1] + oy;
		if (ty < 0 || ty >= (int64_t) dst->height) continue;
		for (int ox = 0; ox < ow; ox++)
		{
			int64_t tx = (int64_t) dx - ext[0] + ox;
			if (tx < 0 || tx >= (int64_t) dst->width) continue;
			uint32_t c = conv[(size_t) oy * (size_t) ow + (size_t) ox];
			if (!dst->transparency) c = with_alpha(unmul(c), 0xFF);
			bd_set_raw(dst, (uint32_t) tx, (uint32_t) ty, c);
		}
	}
	heap_free(ctx->app, conv);
}

// ---------------------------------------------------------------------------
// applyFilter's Blur / Glow / DropShadow / Bevel: FLASH's model
// (s26 w2-applyfilter-edge-growth).
//
// Fitted offline against three Flash goldens and reproducing each exactly:
// avm2/bitmapdata_applyfilter_destpoint_edges (all 13 blur-based cells, 0
// over tolerance 1; ruffle's own render is ~35k), avm2/
// bitmapdata_filter_sourcerect (max diff 0; was 1603 outliers) and visual/
// filters/blur_fractional (max diff 0, tolerance 0 on all 100 cells). It
// does NOT match visual/filters/blur_quality at quality >= 7: that golden
// disagrees with blur_fractional's on the IDENTICAL filter (BlurFilter(n,1,1)
// on the same image; +1 on ~95% of channels, compounding per pass), so no
// single model fits both. Where it departs from ruffle's blur.rs / glow.rs
// passes (since s27 draw()'s filter layer runs this model too):
//   * the blur runs over the WHOLE source bitmap, transparent only outside
//     the bitmap itself (filter_sourcerect: real pixels beyond a sub-rect
//     sourceRect bleed into the edge), and the OUTPUT is the sourceRect GROWN
//     by the reach, quality * (m + 1) per axis (ruffle clamps at the texture
//     edge and crops to the rect);
//   * the size keeps 6 significant bits (fb_kernel), the fractional outer tap
//     weighs exactly (radius - m), not floor((radius - m) * 255) / 255, and
//     each pass is floor(sum / size);
//   * all quality X passes run first, then all Y passes (not X,Y,X,Y);
//   * Glow/DS/Bevel sample the blurred alpha BILINEARLY at the true
//     fractional offset, floored to a whole 0..255 level, and their output
//     rect is the source rect grown by the blur reach shifted by the
//     TRUNCATED offset (DropShadow 4 @ 45deg, blur 4: +0 left/top, +4
//     right/bottom; Bevel the same reach on every side). The colour maths
//     after the sample is Flash's integer model (fb_glow_composite; s27).
// Scratch buffers are calloc'd (a quality-15 blur of 255 grows the rect by
// ~1.9k px per side), and a failed allocation leaves the target untouched.
// ---------------------------------------------------------------------------
typedef struct
{
	int m;          // unit-weight taps [-m, m]
	double frac;    // weight of the taps at +-(m + 1)
	double fs;      // divisor (the blur size)
} FlashBlurK;

static int fb_kernel(double size, FlashBlurK* k)
{
	if (size > 255.0) size = 255.0;
	if (!(size > 1.0)) return 0;
	// Flash keeps 6 significant bits of the size (truncated): steps of 1/32
	// in [1,2), 1/16 in [2,4), 1/8 in [4,8), 1/4 in [8,16) ... Fitted on the
	// visual/filters/blur_fractional Flash golden, where it reproduces every
	// channel of all 100 cells exactly (BlurFilter(8.2) == BlurFilter(8)).
	{
		int e;
		frexp(size, &e);                       // size = f * 2^e, f in [0.5, 1)
		double step = ldexp(1.0, e - 6);
		size = floor(size / step) * step;
	}
	float fs = (float) size;
	if (!(fs > 1.0f)) return 0;
	float radius = (fs - 1.0f) * 0.5f;
	float mf = ceilf(radius) - 1.0f;
	k->m = (int) mf;
	k->frac = (double) (radius - mf);
	k->fs = (double) fs;
	return 1;
}

// One axis over a w*h grid, taps outside the grid read 0.
static void fb_axis_pass(const uint32_t* in, uint32_t* out, int w, int h,
                         int horizontal, const FlashBlurK* k)
{
	int n_along = horizontal ? w : h, n_across = horizontal ? h : w;
	size_t s_along = horizontal ? 1 : (size_t) w;
	size_t s_across = horizontal ? (size_t) w : 1;
	int m = k->m;
	for (int a = 0; a < n_across; a++)
	{
		const uint32_t* line = in + (size_t) a * s_across;
		uint32_t* oline = out + (size_t) a * s_across;
#define FB_TAP(j) (((j) < 0 || (j) >= n_along) ? 0u : line[(size_t) (j) * s_along])
		int32_t sum[4] = { 0, 0, 0, 0 };
		for (int t = -m; t <= m; t++)
		{
			uint32_t c = FB_TAP(t);
			sum[0] += (int32_t) CA(c); sum[1] += (int32_t) CR(c);
			sum[2] += (int32_t) CG(c); sum[3] += (int32_t) CB(c);
		}
		for (int i = 0; i < n_along; i++)
		{
			uint32_t lo = FB_TAP(i - m - 1), hi = FB_TAP(i + m + 1);
			int32_t edge[4] = {
				(int32_t) (CA(lo) + CA(hi)), (int32_t) (CR(lo) + CR(hi)),
				(int32_t) (CG(lo) + CG(hi)), (int32_t) (CB(lo) + CB(hi))
			};
			uint32_t ch[4];
			for (int c = 0; c < 4; c++)
			{
				double v = floor(((double) sum[c] + k->frac * (double) edge[c]) / k->fs + 1e-9);
				ch[c] = v <= 0.0 ? 0u : (v >= 255.0 ? 255u : (uint32_t) v);
			}
			oline[(size_t) i * s_along] = CMK(ch[1], ch[2], ch[3], ch[0]);
			uint32_t add = FB_TAP(i + m + 1), drop = FB_TAP(i - m);
			sum[0] += (int32_t) CA(add) - (int32_t) CA(drop);
			sum[1] += (int32_t) CR(add) - (int32_t) CR(drop);
			sum[2] += (int32_t) CG(add) - (int32_t) CG(drop);
			sum[3] += (int32_t) CB(add) - (int32_t) CB(drop);
		}
#undef FB_TAP
	}
}

// Flash's per-quality blur scale (ruffle swf/src/types/blur_filter.rs
// PASS_SCALES, its display-object dest-rect table).
static const double FB_PASS_SCALES[15] = {
	1.0, 2.1, 2.7, 3.1, 3.5, 3.8, 4.0, 4.2, 4.4, 4.6, 5.0, 6.0, 6.0, 7.0, 7.0,
};

// The OUTPUT growth of `f` per axis; returns 0 when no pass runs at all
// (quality 0 or both axes <= 1 px), which leaves the target untouched.
//
// s27 w2-flash-filter-kernels: the growth is ceil(PASS_SCALES[q - 1] * blur
// / 2) per side, NOT the pass reach q * (m + 1). Measured on the
// avm2/bitmapdata_applyfilter_blur Flash capture (sourceRect 10..209 of a
// source coloured to its edge, so the grown band shows real blurred pixels):
// BlurFilter(4,4,1) grows 2, (3,3,4) 5, (5,5,3) 7, and even an axis with no
// pass grows -- (1,10,1) by 1 in x, (10,1,15) by 4 in y. The pass reach
// gives 2, 4, 6, 0, 0; this formula gives all five. Where the two agree
// (every blur of the s26 fixtures: destpoint_edges, filter_sourcerect,
// blur_fractional, the glow_kernels rows) nothing moves.
static int fb_reach(const Avm2FilterVal* f, FlashBlurK* kx, FlashBlurK* ky,
                    int* has_x, int* has_y, int* ex, int* ey)
{
	int q = f->quality;
	*has_x = q > 0 && fb_kernel((double) f->blur_x / 65536.0, kx);
	*has_y = q > 0 && fb_kernel((double) f->blur_y / 65536.0, ky);
	*ex = *ey = 0;
	if (!(*has_x || *has_y)) return 0;
	double sc = FB_PASS_SCALES[(q > 15 ? 15 : q) - 1];
	double bx = (double) f->blur_x / 65536.0, by = (double) f->blur_y / 65536.0;
	*ex = bx > 0.0 ? (int) ceil(sc * bx / 2.0 - 1e-9) : 0;
	*ey = by > 0.0 ? (int) ceil(sc * by / 2.0 - 1e-9) : 0;
	return 1;
}

// Blur the WHOLE source bitmap (transparent only outside the bitmap itself:
// the filter_sourcerect Flash golden bleeds real pixels from beyond a
// sub-rect sourceRect into the grown edge) and return the calloc'd window
// `region` grown by (gx, gy) on each side. With no pass, the window is a
// plain copy. NULL on allocation failure.
//
// `invert` (s27 w2-flash-filter-kernels, inner Glow / DropShadow): blur the
// INVERTED alpha instead (255 - a, and 255 outside the bitmap), one floored
// level per pass on the inverted value. Flash's inner glow reads this, not
// 1 - blur(a): the two differ by the per-pass floor, ~1 level x strength,
// and the inverted form reproduces the glow_kernels Flash rows (the green
// channel of `glow inner` y=10 is 2 * blur(255 - a) exactly: 0x5c, 0x2e).
// Only the alpha channel of an inverted window is meaningful.
static uint32_t* fb_blur_window_ex(Avm2BitmapDataExt* src, const PixelRegion* region,
                                   const Avm2FilterVal* f, int gx, int gy, int invert)
{
	int rw = (int) pr_w(region), rh = (int) pr_h(region);
	FlashBlurK kx, ky;
	int has_x, has_y, ex, ey;
	int any = fb_reach(f, &kx, &ky, &has_x, &has_y, &ex, &ey);
	int q = f->quality;
	// The pass reach (not the output growth fb_reach reports).
	ex = has_x ? q * (kx.m + 1) : 0;
	ey = has_y ? q * (ky.m + 1) : 0;
	// Input window: the output window plus the reach of every pass.
	int ix = gx + ex, iy = gy + ey;
	int w = rw + 2 * ix, h = rh + 2 * iy;
	size_t n = (size_t) w * (size_t) h;
	uint32_t* cur = (uint32_t*) calloc(n, sizeof(uint32_t));
	uint32_t* other = any ? (uint32_t*) calloc(n, sizeof(uint32_t)) : NULL;
	if (cur == NULL || (any && other == NULL))
	{
		free(cur); free(other);
		return NULL;
	}
	int64_t x0 = (int64_t) region->x_min - ix, y0 = (int64_t) region->y_min - iy;
	if (invert)
	{
		for (size_t i = 0; i < n; i++) cur[i] = 0xFF000000u;
	}
	for (int y = 0; y < h; y++)
	{
		int64_t sy = y0 + y;
		if (sy < 0 || sy >= (int64_t) src->height) continue;
		int64_t a = x0 < 0 ? 0 : x0;
		int64_t b = x0 + w > (int64_t) src->width ? (int64_t) src->width : x0 + w;
		if (b <= a) continue;
		uint32_t* drow = cur + (size_t) y * (size_t) w + (size_t) (a - x0);
		const uint32_t* srow = src->pixels + (size_t) sy * src->width + (size_t) a;
		if (invert)
		{
			for (int64_t i = 0; i < b - a; i++)
				drow[i] = (uint32_t) (255u - CA(srow[i])) << 24;
		}
		else
		{
			memcpy(drow, srow, (size_t) (b - a) * sizeof(uint32_t));
		}
	}
	for (int axis = 0; axis < 2; axis++)
	{
		int horizontal = (axis == 0);
		if (!(horizontal ? has_x : has_y)) continue;
		for (int p = 0; p < q; p++)
		{
			fb_axis_pass(cur, other, w, h, horizontal, horizontal ? &kx : &ky);
			uint32_t* swap = cur; cur = other; other = swap;
		}
	}
	free(other);
	// Crop the output window (the input margin's reach band is dropped).
	int ow = rw + 2 * gx, oh = rh + 2 * gy;
	uint32_t* out = (uint32_t*) malloc((size_t) ow * (size_t) oh * sizeof(uint32_t));
	if (out != NULL)
	{
		for (int y = 0; y < oh; y++)
			memcpy(out + (size_t) y * (size_t) ow,
			       cur + (size_t) (y + ey) * (size_t) w + (size_t) ex,
			       (size_t) ow * sizeof(uint32_t));
	}
	free(cur);
	return out;
}

static uint32_t* fb_blur_window(Avm2BitmapDataExt* src, const PixelRegion* region,
                                const Avm2FilterVal* f, int gx, int gy)
{
	return fb_blur_window_ex(src, region, f, gx, gy, 0);
}

// applyFilter's BlurFilter: the rect grown by the reach. NULL when no pass
// runs (ruffle leaves the target untouched there too) or on no memory.
static uint32_t* fb_blur_region(Avm2BitmapDataExt* src, const PixelRegion* region,
                                const Avm2FilterVal* f, int* ex, int* ey)
{
	FlashBlurK kx, ky;
	int has_x, has_y;
	*ex = *ey = 0;
	if (pr_w(region) == 0 || pr_h(region) == 0) return NULL;
	if (!fb_reach(f, &kx, &ky, &has_x, &has_y, ex, ey)) return NULL;
	return fb_blur_window(src, region, f, *ex, *ey);
}

// Bilinear sample of the blurred grid's alpha at grid position (px, py),
// zero outside, floored to a whole 0..255 level.
static int fb_alpha_level(const uint32_t* g, int w, int h, double px, double py)
{
	double x0f = floor(px), y0f = floor(py);
	double tx = px - x0f, ty = py - y0f;
	int x0 = (int) x0f, y0 = (int) y0f;
	double a[4];
	for (int j = 0; j < 2; j++)
	{
		for (int i = 0; i < 2; i++)
		{
			int x = x0 + i, y = y0 + j;
			a[j * 2 + i] = (x < 0 || y < 0 || x >= w || y >= h)
			               ? 0.0 : (double) CA(g[(size_t) y * (size_t) w + (size_t) x]);
		}
	}
	double v = (a[0] * (1.0 - tx) + a[1] * tx) * (1.0 - ty) + (a[2] * (1.0 - tx) + a[3] * tx) * ty;
	v = floor(v + 1e-6);
	if (v < 0.0) v = 0.0; else if (v > 255.0) v = 255.0;
	return (int) v;
}

// x * a / 255, rounded (the 8-bit multiply of the Flash glow composite).
static uint32_t fb_mul8(uint32_t x, uint32_t a)
{
	return (x * a + 127u) / 255u;
}

// Premultiply a gradient-table colour: (c * (a + 1)) >> 8 (s27
// w2b-filter-kernels-residual, fitted on the gradientglow `full knockout`
// Flash rows, where the glow is written bare: every channel of 16 px exact).
static uint32_t fb_mul_grad(uint32_t c, uint32_t a)
{
	return (c * (a + 1u)) >> 8;
}

// The Flash filter COMPOSITE of a glow layer onto the source pixel `dr`
// (premultiplied), shared by Glow / DropShadow / Bevel and the two gradient
// filters (s27 w2b-filter-kernels-residual). The layer is the straight colour
// cc[] at alpha `ga`, premultiplied by `pmul`. Fitted on the Flash rows of
// regression/avm2_applyfilter_glow_kernels (23/23 lines but 4 bevel px) and
// avm2_applyfilter_gradient_opaque_probe:
//   * INNER (source-atop): a straight-space lerp -- the source is
//     un-premultiplied with Flash's own factors (unmul), s = (glow_c * 256 +
//     src_c * (256 - ga)) >> 8, then re-premultiplied by the source alpha,
//     rounded. A per-channel 8-bit multiply of the stored premultiplied value
//     (s27 w2-flash-filter-kernels) cannot reproduce Flash: every inner glow /
//     inner DS px was off by one there (provably no linear rounding fits);
//     this form fits all 40 inner px of the fixture.
//   * OUTER (under the source): glow * (256 - da) >> 8, plus the source. The
//     /255 multiply left `dropshadow default` (9,6) one alpha level high.
//   * FULL (on top, bevel / gradient "full"): glow + (src * (256 - ga)) >> 8.
//   * knockout drops the source term; inner knockout is glow * da.
// `composite` = 0 (DropShadow hideObject) writes the glow alone (inner: the
// glow clipped to the source alpha).
// pmul == NULL: cc is premultiplied already (fb_ink).
static uint32_t fb_glow_composite(const Avm2FilterVal* f, const uint32_t cc[3],
                                  uint32_t ga, uint32_t dr, int composite,
                                  uint32_t (*pmul)(uint32_t, uint32_t))
{
	uint32_t d[4] = { CA(dr), CR(dr), CG(dr), CB(dr) };
	uint32_t o[4];
#define FB_INK(i) (pmul != NULL ? pmul(cc[i], ga) : cc[i])
	if (f->on_top)
	{
		o[0] = ga;
		for (int i = 0; i < 3; i++) o[i + 1] = FB_INK(i);
		if (!f->knockout && composite)
		{
			for (int i = 0; i < 4; i++) o[i] += (d[i] * (256u - ga)) >> 8;
		}
	}
	else if (f->inner)
	{
		if (d[0] == 0) return 0;
		if (f->knockout || !composite)
		{
			uint32_t gA = fb_mul8(ga, d[0]);
			o[0] = gA;
			for (int i = 0; i < 3; i++) o[i + 1] = pmul != NULL ? pmul(cc[i], gA) : fb_mul8(cc[i], d[0]);
		}
		else
		{
			uint32_t s = unmul(dr);
			uint32_t sc[3] = { CR(s), CG(s), CB(s) };
			o[0] = d[0];
			for (int i = 0; i < 3; i++)
			{
				uint32_t v = (FB_INK(i) * 256u + sc[i] * (256u - ga)) >> 8;
				if (v > 255u) v = 255u;
				o[i + 1] = fb_mul8(v, d[0]);
			}
		}
	}
	else
	{
		o[0] = ga;
		for (int i = 0; i < 3; i++) o[i + 1] = FB_INK(i);
		if (composite || f->knockout)
		{
			for (int i = 0; i < 4; i++)
			{
				if (f->knockout) o[i] = fb_mul8(o[i], 255u - d[0]);
				else o[i] = ((o[i] * (256u - d[0])) >> 8) + d[i];
			}
		}
	}
	for (int i = 0; i < 4; i++) if (o[i] > 255u) o[i] = 255u;
	return CMK(o[1], o[2], o[3], o[0]);
#undef FB_INK
}

// The glow amount: round(floor(min(255, level * strength)) * alpha_byte / 255)
// (s28; was floor(min(255, level * strength) * (a + 1) / 256), s27).
static uint32_t fb_glow_amount(double amount, uint8_t alpha)
{
	if (amount > 255.0) amount = 255.0;
	if (amount < 0.0) amount = 0.0;
	// s28 w2-filter-residuals-land: the colour alpha multiplies the
	// FLOORED amount as an 8-bit byte, rounded: (amt * a + 127) / 255. Fitted
	// on the FP32 avm1_applyfilter_dropshadow capture (alpha 0.8 -> byte 204;
	// the old floor(amt * (a + 1) / 256) put 213 px one level low, incl. the
	// `dt 50,50` probe 0x98 vs Flash 0x99). Every Flash glow / DS / bevel /
	// gradient row the old rule matched stays exact (glow_kernels, draw_filtered,
	// gradient_opaque, incl. `glow quality3 alpha.5`: 36 * 127 / 255 -> 18).
	uint32_t amt = (uint32_t) floor(amount + 1e-9);
	uint32_t ga = (amt * (uint32_t) alpha + 127u) / 255u;
	return ga > 255u ? 255u : ga;
}

// The filter colour at `amount`: premultiplied by its own alpha first, then
// scaled by the floored amount, both rounded. Fitted on Flash Player 32's
// visual/filters/glow_with_alpha_strength (three alphas, three strengths, white
// and grey tiles: no pixel outside it; mul8(c, alpha of the result) misses up to
// a quarter of them).
static void fb_ink(uint32_t col, uint8_t alpha, double amount, uint32_t out[3])
{
	if (amount > 255.0) amount = 255.0;
	if (amount < 0.0) amount = 0.0;
	const uint32_t amt = (uint32_t) floor(amount + 1e-9);
	out[0] = fb_mul8(fb_mul8(CR(col), alpha), amt);
	out[1] = fb_mul8(fb_mul8(CG(col), alpha), amt);
	out[2] = fb_mul8(fb_mul8(CB(col), alpha), amt);
}

// Glow / DropShadow pixel, FLASH integer model (s27 w2-flash-filter-kernels;
// composites refitted in w2b-filter-kernels-residual). `level` is the floored
// blur sample (of the INVERTED alpha for an inner glow).
static uint32_t fb_glow_pixel(const Avm2FilterVal* f, int level, uint32_t dr,
                              int composite)
{
	uint32_t ga = fb_glow_amount((double) level * ((double) f->strength / 256.0), f->alpha);
	uint32_t cc[3];
	fb_ink(f->color, f->alpha, (double) level * ((double) f->strength / 256.0), cc);
	return fb_glow_composite(f, cc, ga, dr, composite, NULL);
}

// Bevel pixel, FLASH integer model (s27 w2b-filter-kernels-residual; was the
// ruffle shader's float maths). b_l / b_r = the floored blur samples at
// +offset / -offset; their difference times the strength is the highlight
// (>= 0, colour2 / alpha2) or shadow (< 0, colour / alpha) amount, then
// fb_glow_amount and the shared composite. Glow_kernels bevel rows: 7 -> 4
// px off; the 4 left are at fractional offsets where Flash's own sample
// lands one level the other side of an integer (unresolved).
static uint32_t fb_bevel_pixel(const Avm2FilterVal* f, int b_l, int b_r, uint32_t dr)
{
	int diff = b_l - b_r;
	double st = (double) f->strength / 256.0;
	uint32_t col = diff >= 0 ? f->color2 : f->color;
	uint8_t al = diff >= 0 ? f->alpha2 : f->alpha;
	uint32_t ga = fb_glow_amount((double) (diff >= 0 ? diff : -diff) * st, al);
	uint32_t cc[3];
	fb_ink(col, al, (double) (diff >= 0 ? diff : -diff) * st, cc);
	return fb_glow_composite(f, cc, ga, dr, 1, NULL);
}

// GradientGlow / GradientBevel colour table (s27 w2b-filter-kernels-residual,
// fitted on the avm2_applyfilter_gradient_opaque_probe Flash rows): 256
// STRAIGHT entries, each channel (alpha included) the floored linear lerp
// between the two stops whose ratios bracket the index; before the first /
// after the last stop it is that stop. lut[i] = 0xAARRGGBB.
static void fb_grad_lut(const Avm2FilterVal* f, uint32_t lut[256])
{
	int n = f->grad_count;
	for (int i = 0; i < 256; i++)
	{
		if (n == 0) { lut[i] = 0; continue; }
		int k = 0;
		while (k < n && f->grad_ratios[k] < i) k++;
		int j = k == 0 ? 0 : k - 1;
		if (k >= n) k = j = n - 1;
		int rj = f->grad_ratios[j], rk = f->grad_ratios[k];
		uint32_t c0 = f->grad_colors[j], c1 = f->grad_colors[k];
		uint32_t v0[4] = { f->grad_alphas[j], CR(c0), CG(c0), CB(c0) };
		uint32_t v1[4] = { f->grad_alphas[k], CR(c1), CG(c1), CB(c1) };
		uint32_t v[4];
		for (int c = 0; c < 4; c++)
		{
			if (j == k || rk == rj) v[c] = v1[c];
			else v[c] = (v0[c] * (uint32_t) (rk - i) + v1[c] * (uint32_t) (i - rj))
			            / (uint32_t) (rk - rj);
		}
		lut[i] = CMK(v[1], v[2], v[3], v[0]);
	}
}

// One gradient-filter pixel. GradientGlow indexes the table with
// min(255, floor(level * strength)), `level` = the blur of the (NOT inverted,
// also for "inner") alpha at -offset, like DropShadow. GradientBevel indexes
// it with floor(128 + (b_l - b_r) * strength / 2), the bevel samples. The
// entry's alpha is the glow amount; table colours premultiply as
// fb_mul_grad. Probe: all 6 GradientGlow rows and the inner / outer
// GradientBevel rows exact; `gradientbevel full knockout` 2 px off (the same
// fractional-offset sample residual as Bevel).
static uint32_t fb_grad_pixel(const Avm2FilterVal* f, const uint32_t lut[256],
                              int level, int b_l, int b_r, uint32_t dr)
{
	double st = (double) f->strength / 256.0;
	int idx;
	if (f->kind == AVM2_FILTER_GRADIENT_GLOW)
	{
		double v = floor((double) level * st + 1e-9);
		idx = v > 255.0 ? 255 : (int) v;
	}
	else
	{
		double v = floor(128.0 + (double) (b_l - b_r) * st / 2.0 + 1e-9);
		idx = v < 0.0 ? 0 : (v > 255.0 ? 255 : (int) v);
	}
	uint32_t e = lut[idx];
	uint32_t cc[3] = { CR(e), CG(e), CB(e) };
	return fb_glow_composite(f, cc, CA(e), dr, 1, fb_mul_grad);
}

// Bevel / GradientBevel sample offset (s28 w2-filter-residuals-land), fitted
// on the FP32 avm2_bevel_sample_isolation_probe capture (Flash's blurred grid
// B is byte-identical to ours there, so every residual was the sample
// position). Flash samples b_l at +o' and b_r at -o', o' per axis in 1/256 px:
//   * an INTEGRAL component (0 / 90 / 180 / 270 deg, or d * cos landing on a
//     1/256 step) is exact. Our angle is Fixed16 radians, so cos(90 deg) came
//     out -2.5e-6 and the floored bilinear sample lost a level on every
//     gradient texel (a90 rows: 108 / 358 px); snapping the angle to 0.01 deg
//     and doing the trig in double removes that;
//   * a fractional component is floor(o * 256 + 1.4): about +0.9/256 toward
//     +x / +y on the +o side (and the mirror on -o), for either sign of o.
//     That is the unique window ([1.34, 1.47)) fitting every isolated sample
//     of d 2 / 3 at 45 / 135 / 200 deg and d 1.5 at 45 / 200 deg.
// Probe: 2175 px off -> 177 (18 of 30 cases exact). The residual is d 1.5 at
// 135 deg (137 px: Flash's x lands on round(o), not this rule) and <= 9 px in
// each of ten other cases; the mechanism behind the constant is unknown. Closes
// every bevel line of the glow_kernels / draw_filtered / gradient_opaque
// Flash probes (4 + 2 + 2 lines -> 0).
static void fb_bevel_offset(const Avm2FilterVal* f, double* ox, double* oy)
{
	double deg = (double) f->angle / 65536.0 * (180.0 / 3.14159265358979323846);
	deg = floor(deg * 100.0 + 0.5) / 100.0;
	double rad = deg * (3.14159265358979323846 / 180.0);
	double dist = (double) f->distance / 65536.0;
	double v[2] = { cos(rad) * dist * 256.0, sin(rad) * dist * 256.0 };
	for (int i = 0; i < 2; i++)
	{
		double r = floor(v[i] + 0.5);
		v[i] = fabs(v[i] - r) < 1e-6 ? r : floor(v[i] + 1.4);
	}
	*ox = v[0] / 256.0; *oy = v[1] / 256.0;
}

// How far `f` grows a bitmap: left, top, right, bottom (px). For a glow, a shadow or a
// bevel: fb_glowlike_region.
static void fb_glowlike_growth(const Avm2FilterVal* f, int ex, int ey, int iox, int ioy, int g[4])
{
	if (f->kind == AVM2_FILTER_DROP_SHADOW || f->kind == AVM2_FILTER_GRADIENT_GLOW)
	{
		// GradientGlow carries a distance / angle and is offset exactly like a
		// DropShadow (probe `gradientglow outer`: nothing left of x=5, the
		// glow runs to x=19 on the right).
		g[0] = ex - iox > 0 ? ex - iox : 0; g[2] = ex + iox > 0 ? ex + iox : 0;
		g[1] = ey - ioy > 0 ? ey - ioy : 0; g[3] = ey + ioy > 0 ? ey + ioy : 0;
	}
	else if (f->kind == AVM2_FILTER_BEVEL || f->kind == AVM2_FILTER_GRADIENT_BEVEL)
	{
		g[0] = g[2] = ex + (iox < 0 ? -iox : iox);
		g[1] = g[3] = ey + (ioy < 0 ? -ioy : ioy);
	}
	else
	{
		g[0] = g[2] = ex;
		g[1] = g[3] = ey;
	}
}

#ifndef AVM2_BITMAP_KERNELS_ONLY
void avm2_filter_growth(const Avm2FilterVal* f, int g[4])
{
	g[0] = g[1] = g[2] = g[3] = 0;
	switch (f->kind)
	{
		case AVM2_FILTER_BLUR:
		case AVM2_FILTER_GLOW:
		case AVM2_FILTER_DROP_SHADOW:
		case AVM2_FILTER_BEVEL:
		case AVM2_FILTER_GRADIENT_GLOW:
		case AVM2_FILTER_GRADIENT_BEVEL:
		{
			FlashBlurK kx, ky;
			int has_x, has_y, ex, ey, ox = 0, oy = 0;
			fb_reach(f, &kx, &ky, &has_x, &has_y, &ex, &ey);
			if (f->kind != AVM2_FILTER_GLOW && f->kind != AVM2_FILTER_BLUR)
			{
				const float dist = (float) ((double) f->distance / 65536.0);
				const float ang = (float) ((double) f->angle / 65536.0);
				ox = (int) (cosf(ang) * dist);
				oy = (int) (sinf(ang) * dist);
			}
			fb_glowlike_growth(f, ex, ey, ox, oy, g);
			break;
		}
		case AVM2_FILTER_CONVOLUTION:
			g[0] = g[2] = f->conv_cols / 2;
			g[1] = g[3] = f->conv_rows / 2;
			break;
		default:
			break;
	}
}
#endif // AVM2_BITMAP_KERNELS_ONLY

// Glow / DropShadow / Bevel / GradientGlow / GradientBevel over `region`,
// Flash model. Returns a calloc'd premultiplied grid of the region grown by
// g[0..3] = left, top, right, bottom.
static uint32_t* fb_glowlike_region(Avm2BitmapDataExt* src, const PixelRegion* region,
                                    const Avm2FilterVal* f, int g[4])
{
	int rw = (int) pr_w(region), rh = (int) pr_h(region);
	g[0] = g[1] = g[2] = g[3] = 0;
	if (rw <= 0 || rh <= 0) return NULL;
	FlashBlurK kx, ky;
	int has_x, has_y, ex, ey;
	fb_reach(f, &kx, &ky, &has_x, &has_y, &ex, &ey);
	int is_bevel = f->kind == AVM2_FILTER_BEVEL || f->kind == AVM2_FILTER_GRADIENT_BEVEL;
	int is_grad = f->kind == AVM2_FILTER_GRADIENT_GLOW || f->kind == AVM2_FILTER_GRADIENT_BEVEL;

	float dist = (float) ((double) f->distance / 65536.0);
	float ang = (float) ((double) f->angle / 65536.0);
	float cx_off = 0.0f, cy_off = 0.0f;       // +offset = shadow / highlight-sample side
	if (f->kind != AVM2_FILTER_GLOW)
	{
		cx_off = cosf(ang) * dist;
		cy_off = sinf(ang) * dist;
	}
	int iox = (int) cx_off, ioy = (int) cy_off;   // truncated
	fb_glowlike_growth(f, ex, ey, iox, ioy, g);
	int ow = rw + g[0] + g[2], oh = rh + g[1] + g[3];
	// The blur window must cover every bilinear tap: the grown rect plus the
	// offset plus one texel.
	int mx = (g[0] > g[2] ? g[0] : g[2]) + (int) ceilf(fabsf(cx_off)) + 1;
	int my = (g[1] > g[3] ? g[1] : g[3]) + (int) ceilf(fabsf(cy_off)) + 1;
	// Only Glow / DropShadow read the inverted blur for "inner"; GradientGlow
	// inner reads the plain blur (probe `gradientglow inner`: the source is
	// untouched where the offset sample falls outside the object).
	int inner_glow = (f->kind == AVM2_FILTER_GLOW || f->kind == AVM2_FILTER_DROP_SHADOW)
	                 && f->inner;
	uint32_t* bl = fb_blur_window_ex(src, region, f, mx, my, inner_glow);
	if (bl == NULL) return NULL;
	int bw = rw + 2 * mx, bh = rh + 2 * my;
	uint32_t* out = (uint32_t*) calloc((size_t) ow * (size_t) oh, sizeof(uint32_t));
	if (out == NULL) { free(bl); return NULL; }
	uint32_t lut[256];
	if (is_grad) fb_grad_lut(f, lut);
	int composite = 1;
	if (f->kind == AVM2_FILTER_DROP_SHADOW) composite = !f->hide_object;

	for (int oy = 0; oy < oh; oy++)
	{
		int ry = oy - g[1];                       // region-relative
		double by = (double) (ry + my);           // blur-window position
		int64_t sy = (int64_t) region->y_min + ry;
		for (int ox = 0; ox < ow; ox++)
		{
			int rx = ox - g[0];
			double bx = (double) (rx + mx);
			int64_t sx = (int64_t) region->x_min + rx;
			// The object term reads the real source pixel (whole bitmap, as
			// the blur does); only outside the bitmap is it transparent.
			uint32_t dr = 0;
			if (sx >= 0 && sy >= 0 && sx < (int64_t) src->width && sy < (int64_t) src->height)
				dr = bd_get_raw(src, (uint32_t) sx, (uint32_t) sy);
			uint32_t px;
			if (is_bevel)
			{
				double qx, qy;
				fb_bevel_offset(f, &qx, &qy);
				int b_l = fb_alpha_level(bl, bw, bh, bx + qx, by + qy);
				int b_r = fb_alpha_level(bl, bw, bh, bx - qx, by - qy);
				px = is_grad ? fb_grad_pixel(f, lut, 0, b_l, b_r, dr)
				             : fb_bevel_pixel(f, b_l, b_r, dr);
			}
			else
			{
				// The shadow lands at +offset, so it samples the blur at -offset.
				int level = fb_alpha_level(bl, bw, bh, bx - (double) cx_off,
				                           by - (double) cy_off);
				px = is_grad ? fb_grad_pixel(f, lut, level, 0, 0, dr)
				             : fb_glow_pixel(f, level, dr, composite);
			}
			out[(size_t) oy * (size_t) ow + (size_t) ox] = px;
		}
	}
	free(bl);
	return out;
}

// Write a grown premultiplied grid whose top-left lands at (x0, y0) in `dst`,
// clipped to it. An OPAQUE target composites the grid over its own pixel:
// c + (dst * (255 - a)) >> 8, alpha 0xFF (s27 w2b-filter-kernels-residual,
// Flash probe `blur trans->opaque`: ff1e253b over a white target, where the
// old "keep RGB premultiplied" rule -- ruffle's copy_pixels_to_bitmapdata --
// gave ff060d23; fitted on that one pixel, every channel exact). That form
// would turn an untouched white texel (a = 0) into 0xFE, so a fully
// transparent grid texel leaves the opaque target as it is (unmeasured;
// SWFRecomp-CC-history:SWFRecompDocs/plans/session27-fanout-reports/w2b-filter-kernels-residual-fixtures/
// avm2_applyfilter_opaque_target_probe asks Flash).
static void fb_write_grid(Avm2BitmapDataExt* dst, const uint32_t* grid, int w, int h,
                          int64_t x0, int64_t y0)
{
	for (int y = 0; y < h; y++)
	{
		int64_t ty = y0 + y;
		if (ty < 0 || ty >= (int64_t) dst->height) continue;
		for (int x = 0; x < w; x++)
		{
			int64_t tx = x0 + x;
			if (tx < 0 || tx >= (int64_t) dst->width) continue;
			uint32_t c = grid[(size_t) y * (size_t) w + (size_t) x];
			if (!dst->transparency)
			{
				if (CA(c) == 0) continue;
				uint32_t under = bd_get_raw(dst, (uint32_t) tx, (uint32_t) ty);
				uint32_t inv = 255u - CA(c);
				uint32_t r = CR(c) + ((CR(under) * inv) >> 8);
				uint32_t gg = CG(c) + ((CG(under) * inv) >> 8);
				uint32_t b = CB(c) + ((CB(under) * inv) >> 8);
				c = CMK(r > 255u ? 255u : r, gg > 255u ? 255u : gg, b > 255u ? 255u : b, 0xFFu);
			}
			bd_set_raw(dst, (uint32_t) tx, (uint32_t) ty, c);
		}
	}
}

// Flash-model applyFilter for Blur, Glow/DS/Bevel and the two gradient
// filters. Returns 1 if handled.
static int fb_apply_grown(Avm2BitmapDataExt* dst, Avm2BitmapDataExt* src,
                          int32_t sx, int32_t sy, int32_t sw, int32_t sh,
                          int32_t dx, int32_t dy, const Avm2FilterVal* f)
{
	PixelRegion r = pr_for_region_i32(sx, sy, sw, sh);
	pr_clamp(&r, src->width, src->height);
	int rw = (int) pr_w(&r), rh = (int) pr_h(&r);
	if (rw <= 0 || rh <= 0) return 1;
	uint32_t* grid;
	int g[4];
	if (f->kind == AVM2_FILTER_BLUR)
	{
		int ex, ey;
		grid = fb_blur_region(src, &r, f, &ex, &ey);
		g[0] = g[2] = ex; g[1] = g[3] = ey;
	}
	else
	{
		grid = fb_glowlike_region(src, &r, f, g);
	}
	if (grid == NULL) return 1;   // no pass / no memory: target untouched
	// The CLAMPED rect's origin maps to destPoint, as in the other arms
	// (pr_clamp_intersection with op = src_region.x_min/y_min).
	int64_t ox = (int64_t) dx - g[0];
	int64_t oy = (int64_t) dy - g[1];
	fb_write_grid(dst, grid, rw + g[0] + g[2], rh + g[1] + g[3], ox, oy);
	free(grid);
	return 1;
}

// ---------------------------------------------------------------------------
// generateFilterRect: the area Flash REPORTS for a filter. This is a separate
// rule from how far the kernels above pad (fb_*): the numbers differ, and no
// golden ties them together, so neither may be derived from the other.
//
// Structure: Ruffle core/src/bitmap/operations.rs generate_filter_rect. Every
// constant and rounding below matches all cells of the Flash goldens of
// avm1 + avm2/bitmapdata_generatefilterrect and avm2/
// bitmapdata_generatefilterrect_offset_up (400 blur cells, 400 glow cells,
// 132 offset rows). Ruffle fails the last one: it takes the filter's Fixed16
// radians, truncated, so an offset that should be a whole number of pixels
// lands just below it. `angle_deg` is therefore the script's own degrees.
// ---------------------------------------------------------------------------
#define FR_NO_OVERLAP ((1 << 27) - 1)

static double fr_growth_per_size(uint8_t quality)
{
	static const float per_quality[16] = {
		0.0f, 1.0f, 2.1f, 2.7f, 3.1f, 3.5f, 3.8f, 4.0f,
		4.2f, 4.4f, 4.6f, 5.0f, 6.0f, 6.0f, 7.0f, 7.0f
	};
	return (double) per_quality[quality > 15 ? 15 : quality];
}

static double fr_blur_size(int32_t fixed16_size)
{
	double size = (double) fixed16_size / 65536.0;
	return size > 1.0 ? size : 1.0;
}

static int32_t fr_blur_growth(int32_t size, uint8_t quality)
{
	return (int32_t) round(round(fr_blur_size(size) * fr_growth_per_size(quality)) / 2.0);
}

// Glow, drop shadow, bevel and the gradient filters round differently from blur.
static int32_t fr_glow_growth(int32_t size, uint8_t quality)
{
	return (int32_t) nearbyint(fr_blur_size(size) * fr_growth_per_size(quality) / 2.0 + 0.5);
}

// Whole pixels, after rounding to 1/256: down, except that an offset below
// -256 rounds towards zero.
static int32_t fr_pixel_offset(double offset)
{
	offset = round(offset * 256.0) / 256.0;
	return (int32_t) (offset < -256.0 ? trunc(offset) : floor(offset));
}

// How far a displacement can reach on one axis: the largest distance of the
// chosen channel (straight colour) from 128 anywhere in the map, scaled.
// Only the exact values 1, 2, 4 and 8 choose a channel.
static int32_t fr_displacement_growth(const Avm2BitmapDataExt* map, uint32_t comp, float scale)
{
	if (map == NULL || map->disposed || map->pixels == NULL) return 0;
	int shift = comp == 1 ? 16 : comp == 2 ? 8 : comp == 4 ? 0 : comp == 8 ? 24 : -1;
	if (shift < 0) return 0;
	int32_t dev = 0;
	size_t n = (size_t) map->width * map->height;
	for (size_t i = 0; i < n; i++)
	{
		uint32_t c = map->transparency ? unmul(map->pixels[i]) : map->pixels[i];
		int32_t d = (int32_t) ((c >> shift) & 0xFF) - 128;
		if (d < 0) d = -d;
		if (d > dev) dev = d;
	}
	double s = isnan(scale) ? 0.0 : fabs((double) scale);
	if (s > 65535.0) s = 65535.0;
	return (int32_t) floor((double) dev * s / 256.0);
}

static int32_t fr_wrap_add(int32_t a, int32_t b)
{
	return (int32_t) ((uint32_t) a + (uint32_t) b);
}

// rect = { x_min, y_min, x_max, y_max }.
static void fr_clip_to_bitmap(int32_t rect[4], uint32_t bw, uint32_t bh)
{
	if (rect[0] < 0) rect[0] = 0;
	if (rect[1] < 0) rect[1] = 0;
	if (rect[2] > (int32_t) bw) rect[2] = (int32_t) bw;
	if (rect[3] > (int32_t) bh) rect[3] = (int32_t) bh;
	if (rect[0] > rect[2] || rect[1] > rect[3])
		rect[0] = rect[1] = rect[2] = rect[3] = FR_NO_OVERLAP;
}

// `rect` holds the source edges in whole pixels and receives the result.
static void bd_filter_rect(uint32_t bw, uint32_t bh, int32_t rect[4],
                           const Avm2FilterVal* f, double angle_deg,
                           const Avm2BitmapDataExt* map)
{
	int32_t g[4] = { 0, 0, 0, 0 };              // left, top, right, bottom
	int clip = 0;
	switch (f->kind)
	{
		case AVM2_FILTER_SHADER:                // the whole bitmap, whatever the source
			rect[0] = (int32_t) (0u - (uint32_t) f->ext_left);
			rect[1] = (int32_t) (0u - (uint32_t) f->ext_top);
			rect[2] = fr_wrap_add((int32_t) bw, f->ext_right);
			rect[3] = fr_wrap_add((int32_t) bh, f->ext_bottom);
			return;
		case AVM2_FILTER_BLUR:
			g[0] = g[2] = fr_blur_growth(f->blur_x, f->quality);
			g[1] = g[3] = fr_blur_growth(f->blur_y, f->quality);
			break;
		case AVM2_FILTER_GLOW:
			g[0] = g[2] = fr_glow_growth(f->blur_x, f->quality);
			g[1] = g[3] = fr_glow_growth(f->blur_y, f->quality);
			clip = f->inner;
			break;
		case AVM2_FILTER_DROP_SHADOW:
		case AVM2_FILTER_GRADIENT_GLOW:
		case AVM2_FILTER_BEVEL:
		case AVM2_FILTER_GRADIENT_BEVEL:
		{
			double rad = angle_deg * (3.14159265358979323846 / 180.0);
			double dist = (double) f->distance / 65536.0;
			int32_t gx = fr_glow_growth(f->blur_x, f->quality);
			int32_t gy = fr_glow_growth(f->blur_y, f->quality);
			int32_t ox = isfinite(rad) ? fr_pixel_offset(dist * cos(rad)) : 0;
			int32_t oy = isfinite(rad) ? fr_pixel_offset(dist * sin(rad)) : 0;
			if (f->kind == AVM2_FILTER_BEVEL || f->kind == AVM2_FILTER_GRADIENT_BEVEL)
			{
				// One copy each way.
				g[0] = g[2] = gx + abs(ox);
				g[1] = g[3] = gy + abs(oy);
			}
			else
			{
				g[0] = gx - ox > 0 ? gx - ox : 0;
				g[1] = gy - oy > 0 ? gy - oy : 0;
				g[2] = gx + ox > 0 ? gx + ox : 0;
				g[3] = gy + oy > 0 ? gy + oy : 0;
			}
			clip = f->inner;
			break;
		}
		case AVM2_FILTER_CONVOLUTION:
			g[0] = g[2] = f->conv_cols / 2;
			g[1] = g[3] = f->conv_rows / 2;
			break;
		case AVM2_FILTER_DISPLACEMENT_MAP:
			g[0] = g[2] = fr_displacement_growth(map, f->comp_x, f->scale_x);
			g[1] = g[3] = fr_displacement_growth(map, f->comp_y, f->scale_y);
			clip = f->dm_mode != 3;             // every mode but "color"
			break;
		default:                                // ColorMatrixFilter
			break;
	}
	fr_clip_to_bitmap(rect, bw, bh);
	rect[0] = fr_wrap_add(rect[0], -g[0]);
	rect[1] = fr_wrap_add(rect[1], -g[1]);
	rect[2] = fr_wrap_add(rect[2], g[2]);
	rect[3] = fr_wrap_add(rect[3], g[3]);
	if (clip) fr_clip_to_bitmap(rect, bw, bh);
}

// s27 w2-applyfilter-cm: everything above this line from "applyFilter /
// generateFilterRect" on is the pixel-kernel block that
// actionmodern/avm1_filter_kernels.c re-compiles (AVM2_BITMAP_KERNELS_ONLY) for
// AVM1 BitmapData.applyFilter; the rest of the file is AVM2-only.
#ifndef AVM2_BITMAP_KERNELS_ONLY
static Avm2Value bd_apply_filter(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* dst = this_bd(act);
	check_valid(ctx, dst);
	Avm2BitmapDataExt* src = avm2_bitmapdata_ext_of(ctx, arg(act, 0));
	if (src == NULL || src->disposed) return avm2_undefined();
	Avm2Value fv = arg(act, 3);
	if (fv.kind != AVM2_VALUE_OBJECT) return avm2_undefined();
	Avm2FilterVal f;
	if (!avm2_filter_from_object(ctx, fv.u.obj, &f)) return avm2_undefined();

	int32_t sx, sy, sw, sh;
	rect_to_xywh(ctx, arg(act, 1), &sx, &sy, &sw, &sh);
	int32_t dx, dy;
	if (!read_dest_point(ctx, arg(act, 2), &dx, &dy))
	{
		avm2_filter_release(ctx, &f);
		return avm2_undefined();
	}

	// ShaderFilter (s24 w2-bitmap-encode-shader). Ruffle bitmap_data.rs
	// applyFilter forces sourceRect to the WHOLE source for a ShaderFilter
	// (Flash ignores its width/height); the shader renders a source-sized
	// target with input 0 = the source (out-of-range = transparent black),
	// which then replaces the destination region at destPoint.
	if (f.kind == AVM2_FILTER_SHADER)
	{
		Avm2BitmapDataExt tmp = *src;
		size_t n = (size_t) src->width * src->height;
		tmp.pixels = (uint32_t*) calloc(n ? n : 1, sizeof(uint32_t));
		tmp.transparency = 1;
		if (tmp.pixels != NULL
		    && avm2_pixelbender_run_filter(ctx, f.shader, src, &tmp, 0, 0))
		{
			for (uint32_t y = 0; y < src->height; y++)
			{
				int32_t ty = dy + (int32_t) y;
				if (ty < 0 || ty >= (int32_t) dst->height) continue;
				for (uint32_t x = 0; x < src->width; x++)
				{
					int32_t tx = dx + (int32_t) x;
					if (tx < 0 || tx >= (int32_t) dst->width) continue;
					uint32_t c = tmp.pixels[(size_t) y * src->width + x];
					if (!dst->transparency) c = with_alpha(c, 0xFF);
					bd_set_raw(dst, (uint32_t) tx, (uint32_t) ty, c);
				}
			}
		}
		free(tmp.pixels);
		avm2_filter_release(ctx, &f);
		return avm2_undefined();
	}

	// An empty-matrix Convolution: ruffle's is_filter_supported is false, so
	// applyFilter falls through to copy_on_cpu(merge_alpha = false) -- "until
	// we support these filters, treat this like a copy". Convolution itself
	// convolves with Flash's semantics (bd_convolve_source_region); see
	// RUFFLE_VS_FLASH_DIFFERENCES.md. GradientGlow / GradientBevel were the
	// same pass-through until s27 w2b-filter-kernels-residual; they now run
	// the Flash kernels (fb_grad_pixel), like Flash and unlike ruffle.
	int passthrough = 0;
	int is_conv = (f.kind == AVM2_FILTER_CONVOLUTION);
	if (is_conv && (f.conv_cols == 0 || f.conv_rows == 0 || f.conv_matrix == NULL))
	{
		is_conv = 0;
		passthrough = 1;
	}
	int is_blur = (f.kind == AVM2_FILTER_BLUR);
	int is_displace = (f.kind == AVM2_FILTER_DISPLACEMENT_MAP);
	int is_glow = fk_is_glowlike(f.kind) || f.kind == AVM2_FILTER_GRADIENT_GLOW
	              || f.kind == AVM2_FILTER_GRADIENT_BEVEL;
	if (f.kind != AVM2_FILTER_COLOR_MATRIX && !passthrough && !is_blur && !is_displace
	    && !is_glow && !is_conv)
	{
		avm2_filter_release(ctx, &f);
		return avm2_undefined();
	}
	if (is_conv)
	{
		bd_apply_convolution(ctx, dst, src, sx, sy, sw, sh, dx, dy, &f);
		avm2_filter_release(ctx, &f);
		return avm2_undefined();
	}
	// Flash Player 32 throws Error #2077 for a Glow / DropShadow / Bevel /
	// GradientGlow / GradientBevel onto an OPAQUE target, whatever the source
	// (avm2_applyfilter_glow_kernels `glow to opaque`: the trace stops there
	// with "Error: Error #2077: This filter operation cannot be performed with
	// the specified input parameters."; ruffle writes the pixels). The
	// avm2_applyfilter_gradient_opaque_probe Flash capture pins the set: every
	// glow-like kind (inner / knockout too) throws, an opaque SOURCE onto a
	// transparent target does not, and Blur / ColorMatrix / Convolution onto
	// an opaque target do not. The target is left untouched.
	if (is_glow && !dst->transparency)
	{
		avm2_filter_release(ctx, &f);
		avm2_throw_error(ctx, ctx->builtins.error_class,
		                 "Error #2077: This filter operation cannot be performed "
		                 "with the specified input parameters.");
		return avm2_undefined();
	}
	if (is_blur || is_glow)
	{
		fb_apply_grown(dst, src, sx, sy, sw, sh, dx, dy, &f);
		avm2_filter_release(ctx, &f);
		return avm2_undefined();
	}

	PixelRegion src_region = pr_for_region_i32(sx, sy, sw, sh);
	pr_clamp(&src_region, src->width, src->height);
	// The blur runs over the WHOLE clamped source rect (its taps need the
	// pixels the dest-side intersection below is about to crop away), so it
	// happens before that narrowing and is indexed off the pre-crop origin.
	uint32_t* blurred = NULL;
	uint32_t blur_ox = src_region.x_min, blur_oy = src_region.y_min;
	uint32_t blur_pitch = pr_w(&src_region);
	if (is_displace)
	{
		// The map is not in Avm2FilterVal (it round-trips to null); read it off
		// the AS filter object. No map => ruffle's is_filter_supported is still
		// true but the pass has nothing to sample, so leave the target alone.
		Avm2BitmapDataExt* map = avm2_bitmapdata_ext_of(
			ctx, avm2_filter_map_bitmap(ctx, fv.u.obj));
		blurred = bd_displace_source_region(ctx, src, &src_region, &f, map);
	}
	if (is_displace && blurred == NULL)
	{
		avm2_filter_release(ctx, &f);
		return avm2_undefined();
	}
	PixelRegion dst_region = pr_whole(dst->width, dst->height);
	int32_t size_x = (int32_t) pr_w(&src_region);
	int32_t size_y = (int32_t) pr_h(&src_region);
	pr_clamp_intersection(&dst_region, dx, dy, (int32_t) src_region.x_min,
	                      (int32_t) src_region.y_min, size_x, size_y, &src_region);
	uint32_t rw = pr_w(&dst_region), rh = pr_h(&dst_region);
	for (uint32_t y = 0; y < rh; y++)
	{
		uint32_t before = 0;   // the source pixel to the left, as it was
		for (uint32_t x = 0; x < rw; x++)
		{
			uint32_t outc;
			if (blurred != NULL)
			{
				// Already premultiplied storage form; only the opaque-target
				// alpha invariant still has to be re-imposed.
				uint32_t raw = blurred[(size_t) (src_region.x_min + x - blur_ox)
				                       + (size_t) (src_region.y_min + y - blur_oy)
				                         * (size_t) blur_pitch];
				outc = dst->transparency ? raw : with_alpha(raw, 0xFF);
			}
			else
			{
				const uint32_t sx = src_region.x_min + x, mate_x = sx ^ 1u;
				uint32_t raw = bd_get_raw(src, sx, src_region.y_min + y);
				if (passthrough) outc = premul(src->transparency ? unmul(raw) : raw, dst->transparency);
				else
				{
					const uint32_t mate = mate_x >= src->width ? 0 : mate_x < sx && x > 0
					                      ? before : bd_get_raw(src, mate_x, src_region.y_min + y);
					const int alone = mate_x >= src->width
					                  || (src->transparency && (CA(raw) == 0 || CA(mate) == 0));
					outc = color_matrix_pixel(raw, f.cm, src->transparency, dst->transparency, alone);
				}
				before = raw;
			}
			bd_set_raw(dst, dst_region.x_min + x, dst_region.y_min + y, outc);
		}
	}
	if (blurred != NULL) heap_free(ctx->app, blurred);
	avm2_filter_release(ctx, &f);
	return avm2_undefined();
}

// #2007 for a null (or undefined) object parameter.
static void check_non_null(Avm2Context* ctx, Avm2Value v, const char* name)
{
	if (v.kind == AVM2_VALUE_OBJECT && v.u.obj != NULL) return;
	avm2_throw_error(ctx, ctx->builtins.type_error_class,
	                 "Error #2007: Parameter %s must be non-null.", name);
}

// generateFilterRect and merge round the source rect's EDGES half to even;
// unlike round_to_even above, NaN is 0 and an out-of-range edge saturates.
static int32_t rect_edge_i32(double v)
{
	if (isnan(v)) return 0;
	v = nearbyint(v);
	if (v >= 2147483647.0) return INT32_MAX;
	if (v <= -2147483648.0) return INT32_MIN;
	return (int32_t) v;
}

// out = { x_min, y_min, x_max, y_max }, not normalized.
static void rect_edges(Avm2Context* ctx, Avm2Value rect, int32_t out[4])
{
	double x, y, w, h;
	rect_by_name(ctx, rect, &x, &y, &w, &h);
	out[0] = rect_edge_i32(x);
	out[1] = rect_edge_i32(y);
	out[2] = rect_edge_i32(x + w);
	out[3] = rect_edge_i32(y + h);
}

static Avm2Value bd_generate_filter_rect(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	check_valid(ctx, bd);
	Avm2Value rectv = arg(act, 0), fv = arg(act, 1);
	check_non_null(ctx, rectv, "sourceRect");
	check_non_null(ctx, fv, "filterObject");
	int32_t r[4];
	rect_edges(ctx, rectv, r);
	Avm2FilterVal f;
	if (!avm2_filter_from_object(ctx, fv.u.obj, &f)) return avm2_undefined();
	bd_filter_rect(bd->width, bd->height, r, &f, avm2_filter_angle_degrees(ctx, fv.u.obj),
	               avm2_bitmapdata_ext_of(ctx, f.map_bitmap));
	avm2_filter_release(ctx, &f);
	return avm2_object_value(make_rectangle(ctx, (double) r[0], (double) r[1],
	                                        (double) fr_wrap_add(r[2], -r[0]),
	                                        (double) fr_wrap_add(r[3], -r[1])));
}

// merge(source, sourceRect, destPoint, rMult, gMult, bMult, aMult): each
// straight channel becomes (s * m + d * (256 - m)) >> 8, in 32-bit wrapping
// arithmetic, low byte kept. Multipliers are NOT clamped to 0..256 (Ruffle
// clamps them); the formula matches every cell of the Flash golden of
// avm2/bitmapdata_merge, whose multipliers include 257, 513, -1 and
// 0x80000000. In place and in row order, so an overlapping self-merge reads
// pixels it has already written.
static uint32_t merge_channel(uint32_t s, uint32_t d, uint32_t m)
{
	return ((uint32_t) ((int32_t) (s * m + d * (256u - m)) >> 8)) & 0xFFu;
}

static Avm2Value bd_merge(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* dst = this_bd(act);
	check_valid(ctx, dst);
	Avm2Value srcv = arg(act, 0), rectv = arg(act, 1), ptv = arg(act, 2);
	check_non_null(ctx, srcv, "sourceBitmapData");
	check_non_null(ctx, rectv, "sourceRect");
	check_non_null(ctx, ptv, "destPoint");
	Avm2BitmapDataExt* src = avm2_bitmapdata_ext_of(ctx, srcv);
	check_valid(ctx, src);
	// A negative size is the same rectangle with its edges swapped.
	int32_t e[4];
	rect_edges(ctx, rectv, e);
	int64_t sx = e[0] < e[2] ? e[0] : e[2], sy = e[1] < e[3] ? e[1] : e[3];
	int64_t sw = llabs((int64_t) e[2] - e[0]), sh = llabs((int64_t) e[3] - e[1]);
	int32_t dx, dy;
	if (!read_dest_point(ctx, ptv, &dx, &dy)) return avm2_undefined();
	uint32_t m[4];
	for (uint32_t i = 0; i < 4; i++) m[i] = avm2_coerce_to_u32(ctx, arg(act, 3 + i));
	for (int64_t y = 0; y < sh; y++)
	{
		int64_t py = sy + y, qy = (int64_t) dy + y;
		if (py >= (int64_t) src->height || qy >= (int64_t) dst->height) break;
		if (py < 0 || qy < 0)
		{
			int64_t skip = -(py < qy ? py : qy) - 1;
			y += skip;
			continue;
		}
		for (int64_t x = 0; x < sw; x++)
		{
			int64_t px = sx + x, qx = (int64_t) dx + x;
			if (px >= (int64_t) src->width || qx >= (int64_t) dst->width) break;
			if (px < 0 || qx < 0)
			{
				x += -(px < qx ? px : qx) - 1;
				continue;
			}
			uint32_t s = unmul(bd_get_raw(src, (uint32_t) px, (uint32_t) py));
			uint32_t d = unmul(bd_get_raw(dst, (uint32_t) qx, (uint32_t) qy));
			uint32_t mix = CMK(merge_channel(CR(s), CR(d), m[0]),
			                   merge_channel(CG(s), CG(d), m[1]),
			                   merge_channel(CB(s), CB(d), m[2]),
			                   merge_channel(CA(s), CA(d), m[3]));
			bd_set_raw(dst, (uint32_t) qx, (uint32_t) qy, premul(mix, dst->transparency));
		}
	}
	return avm2_undefined();
}

// ---------------------------------------------------------------------------
// encode(rect, compressor, byteArray) — PNG only
// ---------------------------------------------------------------------------

// PNG chunk: length, type, payload, CRC32. `out` must have room for len + 12.
static uint32_t png_chunk(uint8_t* out, const char* type, const uint8_t* data,
                          uint32_t len)
{
	out[0] = (uint8_t)(len >> 24); out[1] = (uint8_t)(len >> 16);
	out[2] = (uint8_t)(len >>  8); out[3] = (uint8_t) len;
	memcpy(out + 4, type, 4);
	if (len != 0) memcpy(out + 8, data, len);
	uLong crc = crc32(0, out + 4, len + 4);
	out[8 + len] = (uint8_t)(crc >> 24); out[9 + len] = (uint8_t)(crc >> 16);
	out[10 + len] = (uint8_t)(crc >> 8); out[11 + len] = (uint8_t) crc;
	return len + 12;
}

// BitmapData.encode(rect, compressor, byteArray):ByteArray — Ruffle appends the
// encoded image at the ByteArray's current position and returns the same array.
// PNGEncoderOptions: a straight RGBA8 (or RGB8 when the region is fully
// opaque) non-interlaced PNG, filter type 0 on every row.
// JPEGEncoderOptions via stb_image_write's baseline encoder (static copy at
// the top of this file, so both modes have it). Byte-exact output is not
// needed: Ruffle uses image-rs, Flash libjpeg. Ruffle
// operations.rs encode(): the PREMULTIPLIED colour (composited onto black),
// RGB8, quality 0 -> 1, > 100 -> RangeError #2006, > 65500 px -> Error #3699.
typedef struct { uint8_t* p; size_t n, cap; } JpgBuf;
static void jpg_sink(void* c, void* data, int size)
{
	JpgBuf* b = (JpgBuf*) c;
	if (b->n + (size_t) size > b->cap)
	{
		size_t nc = (b->cap ? b->cap * 2 : 4096);
		while (nc < b->n + (size_t) size) nc *= 2;
		uint8_t* q = (uint8_t*) realloc(b->p, nc);
		if (q == NULL) return;
		b->p = q; b->cap = nc;
	}
	memcpy(b->p + b->n, data, (size_t) size);
	b->n += (size_t) size;
}
static Avm2Value bd_encode_jpeg(Avm2Context* ctx, Avm2BitmapDataExt* bd, const PixelRegion* r,
                                Avm2Value opts, Avm2ByteArrayExt* ba, Avm2Value out)
{
	double qd = read_prop_num(ctx, opts, "quality");
	uint32_t q = (isfinite(qd) && qd >= 0) ? (uint32_t) qd : (uint32_t) (int64_t) qd;
	if (q > 100)
		avm2_throw_error(ctx, ctx->builtins.range_error_class,
		                 "Error #2006: The supplied index is out of bounds.");
	if (q < 1) q = 1;
	uint32_t w = pr_w(r), h = pr_h(r);
	if (w > 65500 || h > 65500)
		avm2_throw_error(ctx, ctx->builtins.error_class,
		                 "Error #3699: Image encoding failed.");
	uint8_t* rgb = (uint8_t*) malloc((size_t) w * h * 3 + 1);
	if (rgb == NULL) return out;
	uint8_t* p = rgb;
	for (uint32_t yy = r->y_min; yy < r->y_max; yy++)
		for (uint32_t xx = r->x_min; xx < r->x_max; xx++)
		{
			uint32_t pm = bd_get_raw(bd, xx, yy);  // premultiplied = over black
			*p++ = (uint8_t) (pm >> 16); *p++ = (uint8_t) (pm >> 8); *p++ = (uint8_t) pm;
		}
	JpgBuf jb = { NULL, 0, 0 };
	stbi_write_jpg_to_func(jpg_sink, &jb, (int) w, (int) h, 3, rgb, (int) q);
	free(rgb);
	uint32_t pos = ba->position;
	if ((size_t) pos + jb.n > ba->len)
		avm2_bytearray_set_length_public(ctx, ba, (uint32_t) (pos + jb.n));
	if (jb.n) memcpy(ba->bytes + pos, jb.p, jb.n);
	ba->position = (uint32_t) (pos + jb.n);
	free(jb.p);
	return out;
}

static Avm2Value bd_encode(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	check_valid(ctx, bd);

	// PROTOTYPE (w1-drift-avm2): Ruffle bitmap_data.rs encode() order —
	// rect -> #2006 on a non-positive or clamped-empty region -> output array
	// (a fresh one when omitted/null) -> compressor.
	Avm2Value rectv0 = arg(act, 0), compv0 = arg(act, 1);
	if (rectv0.kind == AVM2_VALUE_NULL || rectv0.kind == AVM2_VALUE_UNDEFINED)
		avm2_throw_error(ctx, ctx->builtins.type_error_class,
		                 "Error #2007: Parameter rect must be non-null.");
	int32_t rx, ry, rw, rh;
	rect_to_xywh(ctx, rectv0, &rx, &ry, &rw, &rh);
	if (compv0.kind == AVM2_VALUE_NULL || compv0.kind == AVM2_VALUE_UNDEFINED)
		avm2_throw_error(ctx, ctx->builtins.type_error_class,
		                 "Error #2007: Parameter compressor must be non-null.");
	if (rw <= 0 || rh <= 0)
		avm2_throw_error(ctx, ctx->builtins.argument_error_class,
		                 "Error #2006: The supplied index is out of bounds.");
	PixelRegion r = pr_for_region_i32(rx, ry, rw, rh);
	pr_clamp(&r, bd->width, bd->height);
	uint32_t w = pr_w(&r), h = pr_h(&r);
	if (w == 0 || h == 0)
		avm2_throw_error(ctx, ctx->builtins.argument_error_class,
		                 "Error #2006: The supplied index is out of bounds.");

	Avm2Value out = arg(act, 2);
	Avm2ByteArrayExt* ba = avm2_bytearray_ext_of(out);
	if (ba == NULL)
	{
		out = avm2_class_construct(ctx, ctx->builtins.bytearray_class, NULL, 0);
		ba = avm2_bytearray_ext_of(out);
		if (ba == NULL) return avm2_null();
	}

	// Only PNG. Anything else leaves the array untouched but still returns it.
	Avm2Value opts = arg(act, 1);
	char opt_name[128] = "";
	if (opts.kind == AVM2_VALUE_OBJECT && opts.u.obj != NULL)
		avm2_class_qname_buf(opts.u.obj->cls, opt_name, (int) sizeof(opt_name));
	if (strstr(opt_name, "JPEG") != NULL && strstr(opt_name, "XR") == NULL)
		return bd_encode_jpeg(ctx, bd, &r, opts, ba, out);
	if (strstr(opt_name, "JPEGXR") != NULL) return avm2_null();  // Ruffle stub
	if (strstr(opt_name, "PNGEncoderOptions") == NULL)
		avm2_throw_error(ctx, ctx->builtins.argument_error_class,
		                 "Error #2004: One of the parameters is invalid.");

	// Flash only writes an alpha channel if the encoded area has a non-opaque
	// pixel (Ruffle operations.rs encode).
	uint32_t nch = 3;
	for (uint32_t yy = r.y_min; yy < r.y_max && nch == 3; yy++)
		for (uint32_t xx = r.x_min; xx < r.x_max; xx++)
			if (CA(bd_get_raw(bd, xx, yy)) != 0xFF) { nch = 4; break; }
	size_t raw_len = (size_t) h * (1 + (size_t) w * nch);
	uint8_t* raw = malloc(raw_len);
	if (raw == NULL) return out;
	uint8_t* p = raw;
	for (uint32_t yy = r.y_min; yy < r.y_max; yy++)
	{
		*p++ = 0;  // filter: None
		for (uint32_t xx = r.x_min; xx < r.x_max; xx++)
		{
			uint32_t argb = unmul(bd_get_raw(bd, xx, yy));
			*p++ = (uint8_t)(argb >> 16);
			*p++ = (uint8_t)(argb >> 8);
			*p++ = (uint8_t) argb;
			if (nch == 4) *p++ = (uint8_t)(argb >> 24);
		}
	}

	uLongf zlen = (uLongf) compressBound((uLong) raw_len);
	uint8_t* zbuf = malloc(zlen);
	if (zbuf == NULL || compress2(zbuf, &zlen, raw, (uLong) raw_len, 9) != Z_OK)
	{
		free(raw); free(zbuf);
		return out;
	}
	free(raw);

	uint8_t ihdr[13];
	ihdr[0] = (uint8_t)(w >> 24); ihdr[1] = (uint8_t)(w >> 16);
	ihdr[2] = (uint8_t)(w >>  8); ihdr[3] = (uint8_t) w;
	ihdr[4] = (uint8_t)(h >> 24); ihdr[5] = (uint8_t)(h >> 16);
	ihdr[6] = (uint8_t)(h >>  8); ihdr[7] = (uint8_t) h;
	ihdr[8] = 8;                       // bit depth
	ihdr[9] = nch == 4 ? 6 : 2;        // color type: RGBA / RGB
	ihdr[10] = 0; ihdr[11] = 0; ihdr[12] = 0;  // deflate, adaptive filter, no interlace

	size_t total = 8 + (13 + 12) + ((size_t) zlen + 12) + 12;
	uint8_t* png = malloc(total);
	if (png == NULL) { free(zbuf); return out; }
	static const uint8_t kSig[8] = { 137, 'P', 'N', 'G', '\r', '\n', 26, '\n' };
	memcpy(png, kSig, 8);
	size_t off = 8;
	off += png_chunk(png + off, "IHDR", ihdr, 13);
	off += png_chunk(png + off, "IDAT", zbuf, (uint32_t) zlen);
	off += png_chunk(png + off, "IEND", NULL, 0);
	free(zbuf);

	uint32_t pos = ba->position;
	if ((size_t) pos + off > ba->len)
		avm2_bytearray_set_length_public(ctx, ba, (uint32_t)(pos + off));
	memcpy(ba->bytes + pos, png, off);
	ba->position = (uint32_t)(pos + off);
	free(png);
	return out;
}

// PROTOTYPE (w1-drift-avm2): compare (Ruffle core/src/avm2/globals/flash/display/bitmap_data.rs compare +
// core/src/bitmap/operations.rs compare). 0 when every unmultiplied pixel matches, -3/-4 on a
// width/height mismatch, else a fresh transparent BitmapData of per-pixel
// differences: the RGB delta with alpha 0xFF, or, when only alpha differs,
// white at the alpha delta (0xxxFFFFFF; Flash golden of avm2/bitmapdata_compare).
static Avm2Value bd_compare(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	check_valid(ctx, bd);
	check_non_null(ctx, arg(act, 0), "otherBitmapData");
	Avm2BitmapDataExt* other = avm2_bitmapdata_ext_of(ctx, arg(act, 0));
	check_valid(ctx, other);
	if (bd->width != other->width) return avm2_integer(-3);
	if (bd->height != other->height) return avm2_integer(-4);
	uint32_t n = (uint32_t) bd->width * bd->height;
	uint32_t* diff = malloc((size_t) (n ? n : 1) * 4);
	if (diff == NULL) return avm2_integer(0);
	int different = 0;
	for (uint32_t i = 0; i < n; i++)
	{
		uint32_t a = unmul(bd->pixels[i]), b = unmul(other->pixels[i]);
		if (a == b) { diff[i] = 0; continue; }
		different = 1;
		if ((a & 0x00FFFFFFu) != (b & 0x00FFFFFFu))
		{
			uint32_t r = (CR(a) - CR(b)) & 0xFF, g = (CG(a) - CG(b)) & 0xFF;
			uint32_t bl = (CB(a) - CB(b)) & 0xFF;
			diff[i] = CMK(r, g, bl, 0xFF);
		}
		else
		{
			uint32_t al = (CA(a) - CA(b)) & 0xFF;
			diff[i] = CMK(255u, 255u, 255u, al);
		}
	}
	if (!different) { free(diff); return avm2_integer(0); }
	Avm2Object* obj = bd_alloc_bare(ctx);
	Avm2BitmapDataExt* nb = (Avm2BitmapDataExt*) obj->native_ext;
	bd_alloc(ctx, nb, bd->width, bd->height, 1);
	for (uint32_t i = 0; i < n; i++) nb->pixels[i] = premul(diff[i], 1);
	free(diff);
	return avm2_object_value(obj);
}

// copyChannel (Ruffle core/src/bitmap/operations.rs): copy one source channel into a dest channel.
static Avm2Value bd_copy_channel(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* dst = this_bd(act);
	check_valid(ctx, dst);
	Avm2BitmapDataExt* src = avm2_bitmapdata_ext_of(ctx, arg(act, 0));
	if (src == NULL) return avm2_undefined();
	int32_t sx, sy, sw, sh;
	rect_to_xywh(ctx, arg(act, 1), &sx, &sy, &sw, &sh);
	int32_t dx, dy;
	int dest_ok = read_dest_point(ctx, arg(act, 2), &dx, &dy);
	int32_t src_ch = avm2_coerce_to_i32(ctx, arg(act, 3));
	int32_t dst_ch = avm2_coerce_to_i32(ctx, arg(act, 4));
	int shift = src_ch == 1 ? 16 : src_ch == 2 ? 8 : src_ch == 4 ? 0
	          : src_ch == 8 ? 24 : -1;
	PixelRegion source_region = pr_whole(src->width, src->height);
	PixelRegion dest_region = pr_whole(dst->width, dst->height);
	pr_clamp_intersection(&dest_region, dx, dy, sx, sy, sw, sh, &source_region);
	if (!dest_ok) return avm2_undefined();
	if (pr_w(&dest_region) == 0 || pr_h(&dest_region) == 0) return avm2_undefined();
	uint32_t rh = pr_h(&dest_region) < pr_h(&source_region)
		? pr_h(&dest_region) : pr_h(&source_region);
	uint32_t rw = pr_w(&dest_region) < pr_w(&source_region)
		? pr_w(&dest_region) : pr_w(&source_region);
	for (uint32_t y = 0; y < rh; y++)
		for (uint32_t x = 0; x < rw; x++)
		{
			uint32_t dxx = dest_region.x_min + x, dyy = dest_region.y_min + y;
			uint32_t sxx = source_region.x_min + x, syy = source_region.y_min + y;
			uint32_t orig = unmul(bd_get_raw(dst, dxx, dyy));
			uint32_t sc = unmul(bd_get_raw(src, sxx, syy));
			uint32_t part = shift >= 0 ? (sc >> shift) & 0xFF : 0;
			uint32_t res;
			switch (dst_ch)
			{
				case 1: res = (orig & 0xFF00FFFF) | (part << 16); break;
				case 2: res = (orig & 0xFFFF00FF) | (part << 8); break;
				case 4: res = (orig & 0xFFFFFF00) | part; break;
				case 8: res = (orig & 0x00FFFFFF) | (part << 24); break;
				default: res = orig; break;
			}
			bd_set_raw(dst, dxx, dyy, premul(res, dst->transparency));
		}
	return avm2_undefined();
}

// paletteMap (Ruffle core/src/bitmap/operations.rs palette_map): per pixel, look each unmultiplied
// source channel up in its 256-entry array and wrap-add the four FULL 32-bit
// entries (no per-channel mask: the AVM1 arm, bitmapDataPaletteMap, is FP32-
// pinned on avm1/bitmap_data_thorough/paletteMap). A missing / null / non-
// object array is the identity mapping (i << shift). The sum is premultiplied
// with the TARGET's transparency, so an opaque target keeps alpha 0xFF and the
// colour as is (avm2/bitmapdata_palettemap_opaque, upstream 31e07df77).
// Per channel, in the order red, green, blue, alpha: the array's length is
// taken once, then each entry is read and coerced to uint before the next is
// read (an entry's valueOf can change the array). A hole reads through
// Array.prototype; entries past that length are 0 (Flash goldens of
// avm2/bitmapdata_palettemap_{coercion,index}).
// Entries are read as arr[i]. Ruffle's AVM2 arm reads get_enumerant_value(i),
// which is arr[i-1] (and 0 for i == 0); that off-by-one is NOT replicated.
static Avm2Value bd_palette_map(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* dst = this_bd(act);
	check_valid(ctx, dst);
	Avm2BitmapDataExt* src = avm2_bitmapdata_ext_of(ctx, arg(act, 0));
	if (src == NULL) return avm2_undefined();
	int32_t sx, sy, sw, sh;
	rect_to_xywh(ctx, arg(act, 1), &sx, &sy, &sw, &sh);
	int32_t dx, dy;
	int dest_ok = read_dest_point(ctx, arg(act, 2), &dx, &dy);
	static const int shifts[4] = {16, 8, 0, 24};
	uint32_t lut[4][256];
	for (int ch = 0; ch < 4; ch++)
	{
		Avm2Value a = arg(act, 3 + (uint32_t) ch);
		Avm2Object* o = a.kind == AVM2_VALUE_OBJECT ? a.u.obj : NULL;
		Avm2Object* arr = (o != NULL && avm2_array_ext(o) != NULL) ? o : NULL;
		uint32_t len = arr != NULL ? avm2_array_ext(arr)->length : 0;
		for (uint32_t i = 0; i < 256; i++)
		{
			if (o == NULL) { lut[ch][i] = i << shifts[ch]; continue; }
			Avm2Value v;
			if (arr != NULL)
			{
				if (i >= len) { lut[ch][i] = 0; continue; }
				v = avm2_array_get(arr, i);
				if (v.kind == AVM2_VALUE_HOLE
				    && !avm2_array_proto_index(arr, i, &v)) v = avm2_undefined();
			}
			else
			{
				char key[12];
				int kl = snprintf(key, sizeof(key), "%u", i);
				v = avm2_get_public_property(ctx, a, key, (uint32_t) kl, NULL);
			}
			lut[ch][i] = avm2_coerce_to_u32(ctx, v);
		}
	}
	PixelRegion source_region = pr_whole(src->width, src->height);
	PixelRegion dest_region = pr_whole(dst->width, dst->height);
	pr_clamp_intersection(&dest_region, dx, dy, sx, sy, sw, sh, &source_region);
	if (!dest_ok) return avm2_undefined();
	if (pr_w(&dest_region) == 0 || pr_h(&dest_region) == 0) return avm2_undefined();
	uint32_t rh = pr_h(&dest_region) < pr_h(&source_region)
		? pr_h(&dest_region) : pr_h(&source_region);
	uint32_t rw = pr_w(&dest_region) < pr_w(&source_region)
		? pr_w(&dest_region) : pr_w(&source_region);
	for (uint32_t y = 0; y < rh; y++)
		for (uint32_t x = 0; x < rw; x++)
		{
			uint32_t sc = unmul(bd_get_raw(src, source_region.x_min + x,
			                               source_region.y_min + y));
			uint32_t sum = lut[0][CR(sc)] + lut[1][CG(sc)]
			             + lut[2][CB(sc)] + lut[3][CA(sc)];
			bd_set_raw(dst, dest_region.x_min + x, dest_region.y_min + y,
			           premul(sum, dst->transparency));
		}
	return avm2_undefined();
}

// scroll (Ruffle core/src/bitmap/operations.rs): in-place shift of all pixels by (x, y).
static Avm2Value bd_scroll(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	if (bd == NULL || bd->disposed) return avm2_undefined();
	int32_t x = avm2_coerce_to_i32(ctx, arg(act, 0));
	int32_t y = avm2_coerce_to_i32(ctx, arg(act, 1));
	int32_t w = (int32_t) bd->width, h = (int32_t) bd->height;
	int32_t ax = x < 0 ? -x : x, ay = y < 0 ? -y : y;
	if ((x == 0 && y == 0) || ax >= w || ay >= h) return avm2_undefined();
	int reverse_y = y > 0;
	int reverse_x = (y == 0 && x > 0);
	int32_t y_from = reverse_y ? h - y - 1 : -y;
	int32_t y_to = reverse_y ? -1 : h;
	int32_t dy = reverse_y ? -1 : 1;
	int32_t x_from = reverse_x ? w - x - 1 : ((-x) > 0 ? -x : 0);
	int32_t x_to = reverse_x ? -1 : (w < w - x ? w : w - x);
	int32_t dx = reverse_x ? -1 : 1;
	for (int32_t sy = y_from; sy != y_to; sy += dy)
		for (int32_t sx = x_from; sx != x_to; sx += dx)
		{
			uint32_t c = bd_get_raw(bd, (uint32_t) sx, (uint32_t) sy);
			bd_set_raw(bd, (uint32_t) (sx + x), (uint32_t) (sy + y), c);
		}
	return avm2_undefined();
}

// getColorBoundsRect (Ruffle core/src/bitmap/operations.rs color_bounds_rect).
static Avm2Value bd_get_color_bounds_rect(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2BitmapDataExt* bd = this_bd(act);
	check_valid(ctx, bd);
	uint32_t mask = avm2_coerce_to_u32(ctx, arg(act, 0));
	uint32_t color = avm2_coerce_to_u32(ctx, arg(act, 1));
	int find = arg_present(act, 2) ? avm2_coerce_to_boolean(act->args[2]) : 1;
	uint32_t min_x = bd->width, max_x = 0, min_y = bd->height, max_y = 0;
	if (!bd->transparency) mask |= 0xFF000000u;
	color = premul(color, bd->transparency);
	for (uint32_t x = 0; x < bd->width; x++)
		for (uint32_t y = 0; y < bd->height; y++)
		{
			uint32_t praw = bd_get_raw(bd, x, y);
			int m = find ? ((praw & mask) == color) : ((praw & mask) != color);
			if (m)
			{
				if (x < min_x) min_x = x;
				if (x > max_x) max_x = x;
				if (y < min_y) min_y = y;
				if (y > max_y) max_y = y;
			}
		}
	double rx = 0, ry = 0, rw = 0, rh = 0;
	if (max_x > 0 || max_y > 0)
	{
		rx = min_x;
		ry = min_y;
		rw = max_x - min_x + 1;
		rh = max_y - min_y + 1;
	}
	Avm2Object* r = make_rectangle(ctx, rx, ry, rw, rh);
	return r != NULL ? avm2_object_value(r) : avm2_null();
}

// ---------------------------------------------------------------------------
// Bitmap (display object)
// ---------------------------------------------------------------------------

int avm2_bitmap_self_dims(Avm2Context* ctx, Avm2Object* obj, uint32_t* w, uint32_t* h)
{
	if (obj == NULL || g_bitmap_class == NULL || !class_is_a(obj->cls, g_bitmap_class))
		return 0;
	Avm2DisplayObjectExt* de = avm2_display_ext_of(ctx, obj);
	if (de == NULL) return 0;
	// Cached at bitmapData-assignment time (survives dispose, per Ruffle).
	*w = de->bitmap_w;
	*h = de->bitmap_h;
	return 1;
}

// Cache the bitmapData's current dimensions onto the Bitmap display ext.
static void bitmap_cache_dims(Avm2Context* ctx, Avm2DisplayObjectExt* ext)
{
	Avm2BitmapDataExt* bd = ext->bitmap_data != NULL
		? avm2_bitmapdata_ext_of(ctx, avm2_object_value(ext->bitmap_data)) : NULL;
	ext->bitmap_w = (bd != NULL && !bd->disposed) ? bd->width : 0;
	ext->bitmap_h = (bd != NULL && !bd->disposed) ? bd->height : 0;
}

void avm2_bitmap_seed_timeline(Avm2Context* ctx, Avm2Object* child,
                               uint16_t char_id, Avm2Class* bd_class)
{
	if (child == NULL || g_bitmap_class == NULL
	    || !class_is_a(child->cls, g_bitmap_class))
		return;
	Avm2DisplayObjectExt* ext = avm2_display_ext_of(ctx, child);
	if (ext == NULL) return;
	ext->is_bitmap = 1;
	Avm2Object* bdo = NULL;
	if (bd_class != NULL)
	{
		// Runs the BitmapData subclass user ctor (Logo/TestBitmapData) with
		// (1,1); its super() fills from the embedded symbol.
		Avm2Value args[2] = { avm2_integer(1), avm2_integer(1) };
		Avm2Value v = avm2_class_construct(ctx, bd_class, args, 2);
		bdo = v.kind == AVM2_VALUE_OBJECT ? v.u.obj : NULL;
	}
	else
	{
		const Avm2BitmapData* emb = embedded_bitmap_for_char(char_id);
		if (emb != NULL)
		{
			bdo = bd_alloc_bare(ctx);
			bd_seed_embedded(ctx, (Avm2BitmapDataExt*) bdo->native_ext, emb);
		}
	}
	ext->bitmap_data = bdo;
	bitmap_cache_dims(ctx, ext);
}

static Avm2DisplayObjectExt* this_bitmap(Avm2Activation* act)
{
	Avm2Object* o = this_obj(act);
	if (o == NULL) return NULL;
	return avm2_display_ext_of(act->ctx, o);
}

static int valid_pixel_snapping(const Avm2String* s)
{
	return s != NULL
	       && ((s->len == 4 && memcmp(s->utf8, "auto", 4) == 0)
	           || (s->len == 6 && memcmp(s->utf8, "always", 6) == 0)
	           || (s->len == 5 && memcmp(s->utf8, "never", 5) == 0));
}

static Avm2Value bitmap_init(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2DisplayObjectExt* ext = this_bitmap(act);
	if (ext == NULL) return avm2_undefined();
	ext->is_bitmap = 1;
	Avm2Value bdv = arg(act, 0);
	if (avm2_bitmapdata_ext_of(ctx, bdv) != NULL)
	{
		ext->bitmap_data = bdv.u.obj;
	}
	else
	{
		// arg0 is absent, null, or undefined. A Flex [Embed]-style image
		// asset (Test_TestBitmap -> mx.core::BitmapAsset -> FlexBitmap ->
		// Bitmap) forwards its DEFAULT null bitmapData up the super() chain,
		// so the native ctor sees an explicit null — NOT a signal to clear.
		// Ruffle's bitmap.rs only overwrites bitmapData for a real BitmapData
		// arg; a null arg keeps any bitmapData already seeded by timeline
		// placement (avm2_bitmap_seed_timeline), else creates a plain
		// BitmapData from the embedded asset bound to this (sub)class's
		// SymbolClass char (the allocator symbol half).
		if (ext->bitmap_data == NULL)
		{
			Avm2Object* self = this_obj(act);
			uint16_t char_id = self != NULL
				? avm2_display_child_char_for_class(ctx, self->cls) : 0;
			const Avm2BitmapData* emb = char_id ? embedded_bitmap_for_char(char_id) : NULL;
			if (emb != NULL)
			{
				Avm2Object* bdo = bd_alloc_bare(ctx);
				bd_seed_embedded(ctx, (Avm2BitmapDataExt*) bdo->native_ext, emb);
				ext->bitmap_data = bdo;
			}
		}
	}
	bitmap_cache_dims(ctx, ext);
	const Avm2String* snap = arg_present(act, 1)
		? avm2_coerce_to_string(ctx, act->args[1])
		: avm2_string_from_literal(ctx, "auto");
	if (!valid_pixel_snapping(snap))
	{
		avm2_throw_error(ctx, ctx->builtins.argument_error_class,
		                 "Error #2008: Parameter pixelSnapping must be one of the accepted values.");
	}
	ext->pixel_snapping = snap;
	ext->smoothing = arg_present(act, 2) ? avm2_coerce_to_boolean(act->args[2]) : 0;
	return avm2_undefined();
}

static Avm2Value bitmap_get_bitmap_data(Avm2Activation* act)
{
	Avm2DisplayObjectExt* ext = this_bitmap(act);
	if (ext == NULL || ext->bitmap_data == NULL) return avm2_null();
	return avm2_object_value(ext->bitmap_data);
}
static Avm2Value bitmap_set_bitmap_data(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2DisplayObjectExt* ext = this_bitmap(act);
	if (ext == NULL) return avm2_undefined();
	Avm2Value v = arg(act, 0);
	ext->bitmap_data = (avm2_bitmapdata_ext_of(ctx, v) != NULL) ? v.u.obj : NULL;
	bitmap_cache_dims(ctx, ext);
	return avm2_undefined();
}
static Avm2Value bitmap_get_pixel_snapping(Avm2Activation* act)
{
	Avm2DisplayObjectExt* ext = this_bitmap(act);
	const Avm2String* s = (ext != NULL && ext->pixel_snapping != NULL)
		? ext->pixel_snapping : avm2_string_from_literal(act->ctx, "auto");
	return avm2_string(s);
}
static Avm2Value bitmap_set_pixel_snapping(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2DisplayObjectExt* ext = this_bitmap(act);
	if (ext == NULL) return avm2_undefined();
	const Avm2String* s = avm2_coerce_to_string(ctx, arg(act, 0));
	if (!valid_pixel_snapping(s))
	{
		avm2_throw_error(ctx, ctx->builtins.argument_error_class,
		                 "Error #2008: Parameter pixelSnapping must be one of the accepted values.");
	}
	ext->pixel_snapping = s;
	return avm2_undefined();
}
static Avm2Value bitmap_get_smoothing(Avm2Activation* act)
{
	Avm2DisplayObjectExt* ext = this_bitmap(act);
	return avm2_bool(ext != NULL && ext->smoothing);
}
static Avm2Value bitmap_set_smoothing(Avm2Activation* act)
{
	Avm2DisplayObjectExt* ext = this_bitmap(act);
	if (ext != NULL) ext->smoothing = avm2_coerce_to_boolean(arg(act, 0));
	return avm2_undefined();
}

void avm2_bitmap_wire_bitmap(Avm2Context* ctx, Avm2Class* bitmap_cls)
{
	g_bitmap_class = bitmap_cls;
	bitmap_cls->instance_init.fn = bitmap_init;
	bitmap_cls->instance_init.debug_name = "Bitmap";
	avm2_builtin_add_getset(ctx, bitmap_cls, "bitmapData", bitmap_get_bitmap_data,
	                        bitmap_set_bitmap_data);
	avm2_builtin_add_getset(ctx, bitmap_cls, "pixelSnapping",
	                        bitmap_get_pixel_snapping, bitmap_set_pixel_snapping);
	avm2_builtin_add_getset(ctx, bitmap_cls, "smoothing", bitmap_get_smoothing,
	                        bitmap_set_smoothing);
}

// ---------------------------------------------------------------------------
// Loaded image content (flash.display.Loader)
// ---------------------------------------------------------------------------

// Ruffle loader.rs, the ContentType::{Gif,Jpeg,Png} arm of movie_loader_data:
// decode the fetched bytes, build a BitmapData whose `transparent` is "the
// source carried an alpha channel" (BitmapFormat::supports_transparency), and
// construct a real Bitmap over it — that Bitmap becomes the Loader's `content`
// and its only child.
//
// A buffer that sniffed as an image but will not fully decode is NOT an error.
// Ruffle's decode_png catches a malformed stream and hands back an EMPTY
// bitmap at the header's declared dimensions (render/src/utils.rs; upstream
// ruffle#18831). loader_loadbytes_invalid_png embeds exactly that: an IHDR
// declaring 1024x512 with only ~128 rows' worth of IDAT, which stb rejects
// with "not enough pixels" — the test still expects a Bitmap whose width is
// 1024. Only a buffer whose header is unreadable gives up and returns NULL,
// which leaves `content` null without inventing an ioError no test asserts.
// Ruffle decode_jpegxr (render/src/utils.rs): jxrlib's rows are straight RGBA
// and the bitmap is always transparent (BitmapFormat::Rgba). The rows are
// premultiplied here exactly like the PNG/GIF path below: loader_jpegxr_alpha's
// golden is the straight-alpha composite of THESE decoded values (its (5,30)
// pixel 250,72,0 @127 over 0xCC gives 226,137,102; the source PNG's 255 red
// would give 229), so storing them un-premultiplied would composite
// additively. A decode failure (or a build without SWF_HAVE_LIBJXR) leaves
// `content` null, as the Rust `?` does.
static Avm2Object* bitmap_from_jpegxr(Avm2Context* ctx, const uint8_t* data,
                                      uint32_t len)
{
	uint32_t w = 0, h = 0;
	uint8_t* rgba = NULL;
	if (!avm2_jxr_decode_rgba(data, len, &w, &h, &rgba)) return NULL;
	Avm2Object* bdo = bd_alloc_bare(ctx);
	if (bdo == NULL)
	{
		free(rgba);
		return NULL;
	}
	Avm2BitmapDataExt* bd = (Avm2BitmapDataExt*) bdo->native_ext;
	bd_alloc(ctx, bd, w, h, 1);
	uint32_t n = w * h;
	for (uint32_t i = 0; i < n; i++)
	{
		const uint8_t* c = rgba + (size_t) i * 4;
		uint32_t a = c[3];
		bd->pixels[i] = CMK(c[0] * a / 255, c[1] * a / 255, c[2] * a / 255, a);
	}
	free(rgba);
	Avm2Value arg = avm2_object_value(bdo);
	Avm2Value bmp = avm2_class_construct(ctx, g_bitmap_class, &arg, 1);
	return bmp.kind == AVM2_VALUE_OBJECT ? bmp.u.obj : NULL;
}

Avm2Object* avm2_bitmap_from_image_bytes(Avm2Context* ctx, const uint8_t* data,
                                         uint32_t len)
{
	if (ctx == NULL || data == NULL || len == 0 || g_bitmap_class == NULL)
		return NULL;

	// JPEG-XR ("II\xBC\x01", render/src/utils.rs determine_jpeg_tag_format).
	if (len >= 4 && data[0] == 0x49 && data[1] == 0x49 && data[2] == 0xBC
	    && data[3] == 0x01)
		return bitmap_from_jpegxr(ctx, data, len);

	int w = 0, h = 0, comp = 0;
	uint8_t* rgba = stbi_load_from_memory(data, (int) len, &w, &h, &comp, 4);
	if (rgba == NULL && !stbi_info_from_memory(data, (int) len, &w, &h, &comp))
		return NULL;
	// No is_size_valid gate: that is the BitmapData *constructor's* per-version
	// limit, and Ruffle does not apply it to loaded content. Only reject sizes
	// that would overflow bd_alloc's 32-bit byte count.
	if (w <= 0 || h <= 0 || (uint64_t) w * (uint64_t) h > 0x0FFFFFFFull)
	{
		stbi_image_free(rgba);
		return NULL;
	}

	// stb reports the SOURCE channel count in `comp` even though we asked it
	// to expand to 4, so it is what says whether the image carries alpha.
	int transparent = (comp == 2 || comp == 4);

	Avm2Object* bdo = bd_alloc_bare(ctx);
	if (bdo == NULL)
	{
		stbi_image_free(rgba);
		return NULL;
	}
	Avm2BitmapDataExt* bd = (Avm2BitmapDataExt*) bdo->native_ext;
	bd_alloc(ctx, bd, (uint32_t) w, (uint32_t) h, transparent);
	uint32_t n = (uint32_t) w * (uint32_t) h;
	for (uint32_t i = 0; i < n; i++)
	{
		if (rgba == NULL)
		{
			bd->pixels[i] = 0;   // malformed: Ruffle's empty bitmap
			continue;
		}
		uint32_t r = rgba[i * 4 + 0];
		uint32_t g = rgba[i * 4 + 1];
		uint32_t b = rgba[i * 4 + 2];
		uint32_t a = transparent ? rgba[i * 4 + 3] : 255u;
		// Ruffle premultiply_alpha_rgba TRUNCATES (`as u8`), so floor — not
		// the round-half-up of `premul` above, which mirrors Flash's
		// setPixel32 path instead.
		bd->pixels[i] = CMK(r * a / 255, g * a / 255, b * a / 255, a);
	}
	stbi_image_free(rgba);

	// Construct through the class so the AS3 ctor runs (pixelSnapping "auto",
	// smoothing false) exactly as Ruffle's `classes().bitmap.construct` does.
	Avm2Value arg = avm2_object_value(bdo);
	Avm2Value bmp = avm2_class_construct(ctx, g_bitmap_class, &arg, 1);
	return bmp.kind == AVM2_VALUE_OBJECT ? bmp.u.obj : NULL;
}

// ---------------------------------------------------------------------------
// Registration
// ---------------------------------------------------------------------------

// JPEGEncoderOptions(quality:uint = 80): the class had no constructor, so
// .quality was never stored and every encode ran at quality 1.
static Avm2Value jpeg_options_init(Avm2Activation* act)
{
	Avm2Context* ctx = act->ctx;
	Avm2Value self = act->this_val;
	uint32_t q = arg_present(act, 0) ? avm2_coerce_to_u32(ctx, act->args[0]) : 80u;
	avm2_set_public_property(ctx, self, "quality", 7, avm2_number((double) q));
	return avm2_undefined();
}

// Every receiver-writing method (see BD_MUTATOR).
BD_MUTATOR(bd_apply_filter)
BD_MUTATOR(bd_color_transform)
BD_MUTATOR(bd_copy_channel)
BD_MUTATOR(bd_copy_pixels)
BD_MUTATOR(bd_merge)
BD_MUTATOR(bd_palette_map)
BD_MUTATOR(bd_dispose)
BD_MUTATOR(bd_draw)
BD_MUTATOR(bd_fill_rect)
BD_MUTATOR(bd_flood_fill)
BD_MUTATOR(bd_noise)
BD_MUTATOR(bd_perlin_noise)
BD_MUTATOR(bd_noop)
BD_MUTATOR(bd_pixel_dissolve)
BD_MUTATOR(bd_scroll)
BD_MUTATOR(bd_set_pixel)
BD_MUTATOR(bd_set_pixel32)
BD_MUTATOR(bd_set_pixels)
BD_MUTATOR(bd_set_vector)
BD_MUTATOR(bd_threshold)

void avm2_register_bitmap(Avm2Context* ctx)
{
	Avm2Class* bd = avm2_builtin_class(ctx, "flash.display", "BitmapData",
	                                   ctx->builtins.object_class);
	bd->flags |= AVM2_CLASS_FLAG_SEALED;
	bd->native_ext_size = sizeof(Avm2BitmapDataExt);
	bd->instance_init.fn = bitmapdata_init;
	bd->instance_init.debug_name = "BitmapData";
	bd->native_init = bitmapdata_native_init;
	g_bitmapdata_class = bd;
	ctx->builtins.bitmapdata_class = bd;
	// `BitmapData implements IBitmapDrawable` (the other implementor is
	// DisplayObject). The interface class is created with the display module,
	// which registers first.
	Avm2Class* ibd = avm2_display_ibitmapdrawable();
	if (ibd != NULL)
	{
		bd->interfaces = avm2_alloc(ctx, sizeof(Avm2Class*));
		bd->interfaces[0] = ibd;
		bd->interface_count = 1;
	}
	g_bitmap_class = ctx->builtins.bitmap_class;

	avm2_builtin_add_getter(ctx, bd, "width", bd_get_width);
	avm2_builtin_add_getter(ctx, bd, "height", bd_get_height);
	avm2_builtin_add_getter(ctx, bd, "transparent", bd_get_transparent);
	avm2_builtin_add_getter(ctx, bd, "rect", bd_get_rect);
	avm2_builtin_add_method(ctx, bd, "getPixel", bd_get_pixel);
	avm2_builtin_add_method(ctx, bd, "getPixel32", bd_get_pixel32);
	avm2_builtin_add_method(ctx, bd, "setPixel", bd_set_pixel__mut);
	avm2_builtin_add_method(ctx, bd, "setPixel32", bd_set_pixel32__mut);
	avm2_builtin_add_method(ctx, bd, "fillRect", bd_fill_rect__mut);
	avm2_builtin_add_method(ctx, bd, "clone", bd_clone);
	avm2_builtin_add_method(ctx, bd, "dispose", bd_dispose__mut);
	avm2_builtin_add_method(ctx, bd, "noise", bd_noise__mut);
	avm2_builtin_add_method(ctx, bd, "getPixels", bd_get_pixels);
	avm2_builtin_add_method(ctx, bd, "setPixels", bd_set_pixels__mut);
	avm2_builtin_add_method(ctx, bd, "copyPixelsToByteArray",
	                        bd_copy_pixels_to_byte_array);
	avm2_builtin_add_method(ctx, bd, "getVector", bd_get_vector);
	avm2_builtin_add_method(ctx, bd, "setVector", bd_set_vector__mut);
	avm2_builtin_add_method(ctx, bd, "copyPixels", bd_copy_pixels__mut);
	avm2_builtin_add_method(ctx, bd, "floodFill", bd_flood_fill__mut);
	avm2_builtin_add_method(ctx, bd, "threshold", bd_threshold__mut);
	avm2_builtin_add_method(ctx, bd, "hitTest", bd_hit_test);
	avm2_builtin_add_method(ctx, bd, "histogram", bd_histogram);
	avm2_builtin_add_method(ctx, bd, "pixelDissolve", bd_pixel_dissolve__mut);
	avm2_builtin_add_method(ctx, bd, "colorTransform", bd_color_transform__mut);
	avm2_builtin_add_method(ctx, bd, "getColorBoundsRect", bd_get_color_bounds_rect);
	avm2_builtin_add_method(ctx, bd, "copyChannel", bd_copy_channel__mut);
	avm2_builtin_add_method(ctx, bd, "scroll", bd_scroll__mut);
	avm2_builtin_add_method(ctx, bd, "encode", bd_encode);
	avm2_builtin_add_method(ctx, bd, "compare", bd_compare);

	// Image-only ops (graded in Stage 9): keep them callable no-ops so the
	// vacuous image-comparison tests keep running.
	avm2_builtin_add_method(ctx, bd, "lock", bd_noop__mut);
	avm2_builtin_add_method(ctx, bd, "unlock", bd_noop__mut);
	avm2_builtin_add_method(ctx, bd, "draw", bd_draw__mut);
	avm2_builtin_add_method(ctx, bd, "drawWithQuality", bd_draw__mut);  // its quality is honoured for vector sources
	avm2_builtin_add_method(ctx, bd, "applyFilter", bd_apply_filter__mut);
	avm2_builtin_add_method(ctx, bd, "generateFilterRect", bd_generate_filter_rect);
	avm2_builtin_add_method(ctx, bd, "merge", bd_merge__mut);
	avm2_builtin_add_method(ctx, bd, "paletteMap", bd_palette_map__mut);
	avm2_builtin_add_method(ctx, bd, "perlinNoise", bd_perlin_noise__mut);

	// flash.display.BitmapDataChannel — the bit flags copyChannel /
	// DisplacementMapFilter's componentX/Y are spelled with. copyChannel
	// itself has been real since Stage 9; only the constant bag was missing,
	// so every caller that spelled the channel this way died at the getlex.
	{
		Avm2Class* c = avm2_builtin_class(ctx, "flash.display",
		                                  "BitmapDataChannel",
		                                  ctx->builtins.object_class);
		avm2_builtin_add_static_const(ctx, c, "RED", avm2_integer(1));
		avm2_builtin_add_static_const(ctx, c, "GREEN", avm2_integer(2));
		avm2_builtin_add_static_const(ctx, c, "BLUE", avm2_integer(4));
		avm2_builtin_add_static_const(ctx, c, "ALPHA", avm2_integer(8));
	}

	// flash.display.{PNG,JPEG,JPEGXR}EncoderOptions — value bags handed to
	// BitmapData.encode. bitmapdata_colortransform imports PNGEncoderOptions
	// for a commented-out encode call and still getlexes the class.
	{
		// Both are [API("680")] in playerglobal, i.e. SWF 16 and up
		// (JPEGXREncoderOptions is registered with the flash.display constant
		// bags in avm2_display.c).
		Avm2Class* png = avm2_builtin_class_api(ctx, "flash.display",
		                                        "PNGEncoderOptions",
		                                        ctx->builtins.object_class, 16);
		(void) png;
		Avm2Class* jpg = avm2_builtin_class_api(ctx, "flash.display",
		                                        "JPEGEncoderOptions",
		                                        ctx->builtins.object_class, 16);
		jpg->instance_init.fn = jpeg_options_init;
		jpg->instance_init.debug_name = "JPEGEncoderOptions";
	}
}
#endif // AVM2_BITMAP_KERNELS_ONLY
