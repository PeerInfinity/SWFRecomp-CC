// AVM1 BitmapData.applyFilter for the non-ColorMatrix kinds (s27
// w2-applyfilter-cm): a bridge onto the AVM2 CPU filter kernels.
//
// AVM1 builds never link the AVM2 tree (verify_output.py: "AVM1 tests never
// compile src/avm2", avm2_cpu_raster.c excepted), and avm2_bitmap.c's kernels
// are file-static. So this TU RE-COMPILES avm2_bitmap.c with
// AVM2_BITMAP_KERNELS_ONLY defined: only the colour helpers, bd_get_raw /
// bd_set_raw, the PixelRegion helpers and the "applyFilter /
// generateFilterRect" kernel block survive (every AVM2 API function is
// #ifndef'd out), each with static linkage, so it links next to the full
// avm2_bitmap.c in a hybrid build without a clash. Whatever the kernels do
// for AVM2 (Flash's blur / glow / drop-shadow / bevel model, Flash
// convolution semantics) AVM1 gets byte-for-byte, with no second copy to
// drift. Ruffle runs one apply_filter for both VMs too
// (core/src/bitmap/operations.rs, reached from avm1 bitmap_data.rs).
//
// Pixel form: AVM1 BitmapDataNative.pixels are premultiplied 0xAARRGGBB
// (setPixel32 stores premultiplyAlpha(colour), getPixel32 unpremultiplies),
// the same storage as Avm2BitmapDataExt, so the buffers are wrapped as-is.
//
// The kernels allocate through avm2_alloc(ctx, n) / heap_free(ctx->app, p);
// avm2_alloc is renamed for this TU (it lives in avm2_main.c, which an AVM1
// build lacks) and a private context carries only `app`.

#include <actionmodern/avm1_filter_kernels.h>

#define AVM2_BITMAP_KERNELS_ONLY 1
#define avm2_alloc avm1_fk_alloc

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif

// Flat build directories (verify_output.py, build_test.sh) carry a copy of
// avm2_bitmap.c under a non-.c name so their *.c glob does not compile the
// whole AVM2 TU into an AVM1 build; the source tree (CMake, the wasm scripts)
// reaches it by its relative path.
#if defined(__has_include)
#  if __has_include("avm2_bitmap_kernels.inc")
#    include "avm2_bitmap_kernels.inc"
#  else
#    include "../avm2/avm2_bitmap.c"
#  endif
#else
#  include "../avm2/avm2_bitmap.c"
#endif

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif


void* avm1_fk_alloc(Avm2Context* ctx, uint32_t size)
{
	return heap_alloc(ctx->app, size > 0 ? size : 1);
}

uint32_t avm1_draw_blend(int mode, uint32_t dst, uint32_t src)
{
	static const uint8_t bm[15] = {
		[3] = BM_MULTIPLY, [4] = BM_SCREEN, [5] = BM_LIGHTEN, [6] = BM_DARKEN,
		[7] = BM_DIFFERENCE, [8] = BM_ADD, [9] = BM_SUBTRACT, [10] = BM_INVERT,
		[13] = BM_OVERLAY, [14] = BM_HARDLIGHT,
	};
	if (mode == 11 || mode == 12) return blend_alpha_erase(dst, src, mode == 12);
	int m = mode >= 0 && mode < 15 ? bm[mode] : BM_NORMAL;
	return m == BM_NORMAL ? blend_over(dst, src) : blend_mode_apply(m, dst, src);
}

// The params as an Avm2FilterVal, and the displacement map (if any) as a
// borrowed bitmap in `map`.
static void fk_from_params(const Avm1FilterKernelParams* p, Avm2FilterVal* out,
                           Avm2BitmapDataExt* map)
{
	memset(out, 0, sizeof(*out));
	memset(map, 0, sizeof(*map));
	out->kind = p->kind;
	out->blur_x = p->blur_x; out->blur_y = p->blur_y;
	out->angle = p->angle; out->distance = p->distance;
	out->strength = p->strength; out->quality = p->quality;
	out->inner = p->inner; out->knockout = p->knockout;
	out->on_top = p->on_top; out->hide_object = p->hide_object;
	out->color = p->color & 0xFFFFFF; out->alpha = p->alpha;
	out->color2 = p->color2 & 0xFFFFFF; out->alpha2 = p->alpha2;
	out->conv_cols = p->conv_cols; out->conv_rows = p->conv_rows;
	out->conv_matrix = (float*) p->conv_matrix; out->conv_len = p->conv_len;
	out->divisor = p->divisor; out->bias = p->bias;
	out->preserve_alpha = p->preserve_alpha; out->clamp = p->clamp;
	out->grad_count = p->grad_count > AVM2_FILTER_MAX_GRAD ? AVM2_FILTER_MAX_GRAD : p->grad_count;
	for (int i = 0; i < out->grad_count; i++)
	{
		out->grad_colors[i] = p->grad_colors[i];
		out->grad_alphas[i] = p->grad_alphas[i];
		out->grad_ratios[i] = p->grad_ratios[i];
	}
	out->map_x = p->map_x; out->map_y = p->map_y;
	out->comp_x = p->comp_x; out->comp_y = p->comp_y;
	out->scale_x = p->scale_x; out->scale_y = p->scale_y;
	out->dm_mode = p->dm_mode;
	map->pixels = p->map_px;
	map->width = p->map_width; map->height = p->map_height;
	map->transparency = p->map_transparent ? 1 : 0;
	map->disposed = p->map_px == NULL;
}

void avm1_filter_kernels_rect(uint32_t bmp_w, uint32_t bmp_h, int32_t rect[4],
                              const Avm1FilterKernelParams* p)
{
	Avm2FilterVal fv;
	Avm2BitmapDataExt map;
	fk_from_params(p, &fv, &map);
	bd_filter_rect(bmp_w, bmp_h, rect, &fv, p->angle_deg, &map);
}

static void fk_copy_region(Avm2BitmapDataExt* dst, Avm2BitmapDataExt* src,
                           int32_t sx, int32_t sy, int32_t sw, int32_t sh,
                           int32_t dx, int32_t dy)
{
	// bd_apply_filter's pass-through (Ruffle is_filter_supported false:
	// "treat this like a copy"): the clipped source rect, unpremultiplied
	// and re-premultiplied for the target's transparency.
	PixelRegion src_region = pr_for_region_i32(sx, sy, sw, sh);
	pr_clamp(&src_region, src->width, src->height);
	PixelRegion dst_region = pr_whole(dst->width, dst->height);
	pr_clamp_intersection(&dst_region, dx, dy, (int32_t) src_region.x_min,
	                      (int32_t) src_region.y_min, (int32_t) pr_w(&src_region),
	                      (int32_t) pr_h(&src_region), &src_region);
	uint32_t rw = pr_w(&dst_region), rh = pr_h(&dst_region);
	for (uint32_t y = 0; y < rh; y++)
		for (uint32_t x = 0; x < rw; x++)
		{
			uint32_t raw = bd_get_raw(src, src_region.x_min + x, src_region.y_min + y);
			uint32_t straight = src->transparency ? unmul(raw) : raw;
			bd_set_raw(dst, dst_region.x_min + x, dst_region.y_min + y,
			           premul(straight, dst->transparency));
		}
}

// A Blur whose rim has no room in the target runs inside the target instead: Flash
// places the source there, reads the outermost pixels again beyond the target's
// edges, and blurs by no more than half of the target's width and height. When the
// whole rim fits on any one side, the outside is empty and the sizes are kept
// (fb_apply_grown). FP32: regression/avm1_blur_edges_q1 and _q2, nine placements
// each (at quality 2 the rim is 5: room 4 is too little, room 5 is enough). Those
// captures have source and target both transparent, avm1_blur_no_pass_and_edges
// also both opaque, avm1_applyfilter_kernels an opaque source and a transparent target.
// Returns 1 when it did the blur.
static int fk_blur_in_target(Avm2BitmapDataExt* dst, const Avm2BitmapDataExt* src,
                             const PixelRegion* r, int32_t dx, int32_t dy,
                             const Avm2FilterVal* f)
{
	FlashBlurK kx, ky;
	int has_x, has_y, rim_x, rim_y;
	if (!fb_reach(f, &kx, &ky, &has_x, &has_y, &rim_x, &rim_y)) return 0;
	int tw = (int) dst->width, th = (int) dst->height;
	int64_t room_x = (int64_t) tw - dx - pr_w(r), room_y = (int64_t) th - dy - pr_h(r);
	if (room_x < dx) room_x = dx;
	if (room_y < dy) room_y = dy;
	if ((rim_x > 0 && room_x >= rim_x) || (rim_y > 0 && room_y >= rim_y)) return 0;

	int32_t cap_x = f->blur_x > tw * 32768LL ? (int32_t) (tw * 32768LL) : f->blur_x;
	int32_t cap_y = f->blur_y > th * 32768LL ? (int32_t) (th * 32768LL) : f->blur_y;
	int passes_x = fb_kernel(cap_x / 65536.0, &kx) ? f->quality : 0;
	int passes_y = fb_kernel(cap_y / 65536.0, &ky) ? f->quality : 0;
	int passes = passes_x + passes_y;
	if (passes == 0) return 0;

	// First every pass along x, then every pass along y (fb_blur_window). Each reads
	// the outermost pixels of the one before it again, so each runs alone, over the
	// target's area with a margin of repeated pixels.
	int mx = tw / 4 + 2, my = th / 4 + 2;
	if (mx > rim_x + 2) mx = rim_x + 2;
	if (my > rim_y + 2) my = rim_y + 2;
	size_t pw = (size_t) tw + 2 * (size_t) mx, ph = (size_t) th + 2 * (size_t) my;
	Avm2BitmapDataExt in = *src, area = *src, out = *dst;
	uint32_t* px = (uint32_t*) malloc(pw * ph * sizeof(uint32_t));
	uint32_t* mid = (uint32_t*) malloc((size_t) tw * th * sizeof(uint32_t));
	if (px == NULL || mid == NULL) { free(px); free(mid); return 0; }
	area.pixels = px;
	area.width = (uint32_t) pw; area.height = (uint32_t) ph;
	int64_t ox = (int64_t) r->x_min - dx, oy = (int64_t) r->y_min - dy;
	for (int pass = 0; pass < passes; pass++)
	{
		for (size_t y = 0; y < ph; y++)
		{
			int64_t ty = (int64_t) y - my;
			int64_t sy = (ty < 0 ? 0 : (ty >= th ? th - 1 : ty)) + oy;
			for (size_t x = 0; x < pw; x++)
			{
				int64_t tx = (int64_t) x - mx;
				int64_t sx = (tx < 0 ? 0 : (tx >= tw ? tw - 1 : tx)) + ox;
				px[y * pw + x] = sx < 0 || sy < 0 || sx >= in.width || sy >= in.height
				                 ? 0 : in.pixels[(size_t) sy * in.width + (size_t) sx];
			}
		}
		out.pixels = pass + 1 == passes ? dst->pixels : mid;
		Avm2FilterVal g = *f;
		g.quality = 1;
		g.blur_x = pass < passes_x ? cap_x : 0;
		g.blur_y = pass < passes_x ? 0 : cap_y;
		fb_apply_grown(&out, &area, mx, my, tw, th, 0, 0, &g);
		in.pixels = mid;
		in.width = (uint32_t) tw; in.height = (uint32_t) th;
		ox = oy = 0;
	}
	free(px);
	free(mid);
	return 1;
}

int avm1_filter_kernels_apply(SWFAppContext* app,
                              uint32_t* dst_px, uint32_t dst_w, uint32_t dst_h, int dst_transparent,
                              uint32_t* src_px, uint32_t src_w, uint32_t src_h, int src_transparent,
                              int32_t sx, int32_t sy, int32_t sw, int32_t sh,
                              int32_t dx, int32_t dy, const Avm1FilterKernelParams* p)
{
	if (dst_px == NULL || src_px == NULL || p == NULL) return 0;
	Avm2FilterVal fv;
	Avm2BitmapDataExt map;
	fk_from_params(p, &fv, &map);
	const Avm2FilterVal* f = &fv;
	static Avm2Context kctx;   // the kernels read only ctx->app
	kctx.app = app;

	Avm2BitmapDataExt dst = { 0 }, src = { 0 };
	dst.width = dst_w; dst.height = dst_h; dst.transparency = dst_transparent ? 1 : 0;
	// s27 w2b-avm1-applyfilter-flash: Flash's AVM1 Blur into an OPAQUE target
	// stores the blurred PREMULTIPLIED word with its alpha (FP32 capture of
	// avm1_applyfilter_blur: getPixel32 reads 0x6B640005 where the transparent
	// twin reads 0x6BEE000C, and 0 on the empty grown rim), and the display
	// ignores that alpha (the rim draws black). AVM1 getPixel32 already
	// returns an opaque bitmap's raw word, so write the kernel's premultiplied
	// result unforced (the AVM2 path keeps with_alpha(c, 0xFF)).
	if (!dst_transparent && p->kind == AVM2_FILTER_BLUR) dst.transparency = 1;
	dst.pixels = dst_px;
	src.width = src_w; src.height = src_h; src.transparency = src_transparent ? 1 : 0;
	// applyFilter(bmp, ...) onto itself: every kernel reads the whole source
	// before writing, except the pass-through copy below; snapshot it so an
	// overlapping destPoint reads the ORIGINAL pixels (Ruffle copies too).
	uint32_t* snap = NULL;
	if (src_px == dst_px)
	{
		size_t n = (size_t) src_w * src_h;
		snap = (uint32_t*) malloc((n ? n : 1) * sizeof(uint32_t));
		if (snap == NULL) return 0;
		memcpy(snap, src_px, n * sizeof(uint32_t));
		src.pixels = snap;
	}
	else
		src.pixels = src_px;

	int handled = 1;
	int is_conv = (f->kind == AVM2_FILTER_CONVOLUTION
	               && f->conv_cols != 0 && f->conv_rows != 0 && f->conv_matrix != NULL);
	if (f->kind == AVM2_FILTER_BLUR && f->quality > 0
	    && f->blur_x <= 65536 && f->blur_y <= 65536)
	{
		// No pass to run: the source is copied (FP32: BlurFilter(0, 0) and (1, 1)).
		fk_copy_region(&dst, &src, sx, sy, sw, sh, dx, dy);
	}
	else if (f->kind == AVM2_FILTER_BLUR)
	{
		PixelRegion r = pr_for_region_i32(sx, sy, sw, sh);
		pr_clamp(&r, src.width, src.height);
		if (pr_w(&r) > 0 && pr_h(&r) > 0)
		{
			if (!fk_blur_in_target(&dst, &src, &r, dx, dy, f))
				fb_apply_grown(&dst, &src, sx, sy, sw, sh, dx, dy, f);
		}
	}
	else if (fk_is_glowlike(f->kind))
	{
		fb_apply_grown(&dst, &src, sx, sy, sw, sh, dx, dy, f);
	}
	else if (is_conv)
	{
		bd_apply_convolution(&kctx, &dst, &src, sx, sy, sw, sh, dx, dy, f);
	}
	else if (f->kind == AVM2_FILTER_DISPLACEMENT_MAP)
	{
		// bd_apply_filter's displacement arm. No usable map (undefined, or
		// disposed): FP32 copies the source (regression/avm1_flash_misc_capture).
		PixelRegion src_region = pr_for_region_i32(sx, sy, sw, sh);
		pr_clamp(&src_region, src.width, src.height);
		uint32_t ox = src_region.x_min, oy = src_region.y_min, pitch = pr_w(&src_region);
		uint32_t* moved = bd_displace_source_region(&kctx, &src, &src_region, f, &map);
		if (moved != NULL)
		{
			PixelRegion dst_region = pr_whole(dst.width, dst.height);
			pr_clamp_intersection(&dst_region, dx, dy, (int32_t) ox, (int32_t) oy,
			                      (int32_t) pr_w(&src_region), (int32_t) pr_h(&src_region),
			                      &src_region);
			uint32_t rw = pr_w(&dst_region), rh = pr_h(&dst_region);
			for (uint32_t y = 0; y < rh; y++)
				for (uint32_t x = 0; x < rw; x++)
				{
					uint32_t c = moved[(size_t) (src_region.y_min + y - oy) * pitch
					                   + (src_region.x_min + x - ox)];
					bd_set_raw(&dst, dst_region.x_min + x, dst_region.y_min + y,
					           dst.transparency ? c : with_alpha(c, 0xFF));
				}
			heap_free(app, moved);
		}
		else
			fk_copy_region(&dst, &src, sx, sy, sw, sh, dx, dy);
	}
	else if (f->kind == AVM2_FILTER_GRADIENT_GLOW || f->kind == AVM2_FILTER_GRADIENT_BEVEL
	         || f->kind == AVM2_FILTER_CONVOLUTION)
	{
		fk_copy_region(&dst, &src, sx, sy, sw, sh, dx, dy);
	}
	else
		handled = 0;
	free(snap);
	return handled;
}
