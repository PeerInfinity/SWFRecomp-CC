// The values that differ from movie to movie, and root_movieclip, which holds one of
// them. Included at the end of swf.c and swf_core.c (one of the two is in every
// build) and nowhere else: this is not an ordinary header, it defines things.
//
// A file that reads one of these defines, or the generated constants.h, is compiled
// again for every movie. The large files (action.c, avm2_display.c, avm2_globals.c)
// call the functions below instead, so a second test gets them from ccache. The two
// flags at the end save each of them a second and third copy.
#ifndef LIBSWF_MOVIE_VALUES_H
#define LIBSWF_MOVIE_VALUES_H

// _root MovieClip for simplified implementation
// Note: totalframes is set from SWF_FRAME_COUNT if available, otherwise defaults to 1
MovieClip root_movieclip = {
	.x = 0.0f,
	.y = 0.0f,
	.xscale = 100.0f,
	.yscale = 100.0f,
	.rotation = 0.0f,
	.alpha = 100.0f,
	.width = 0.0f,    // Computed dynamically from content bounds in mcGetEffectiveSize
	.height = 0.0f,
	.visible = 1,
	.currentframe = 1,
#ifdef SWF_FRAME_COUNT
	.totalframes = SWF_FRAME_COUNT,
	.framesloaded = SWF_FRAME_COUNT,  // All frames loaded for embedded SWFs
#else
	.totalframes = 1,
	.framesloaded = 1,
#endif
	.name = "",       // _root._name is empty string in Flash
	.target = "/",    // _root._target is "/" (slash-path format)
	.droptarget = "",  // No drag/drop in NO_GRAPHICS mode
	.url = "file:///test.swf",  // SWF URL (matches Ruffle test expectations)
	.highquality = 1.0f,       // Default: high quality
	.focusrect = 1.0f,         // Default: true (root/stage focusrect defaults to true)
	.soundbuftime = 5.0f,      // Default: 5 seconds
	.quality = "HIGH",         // Default: HIGH quality
	.xmouse = 0.0f,  // No mouse in NO_GRAPHICS mode
	.ymouse = 0.0f,  // No mouse in NO_GRAPHICS mode
	.parent = NULL,  // _root has no parent
	.dynamic_props = NULL,
	.lockroot = 0,
	.blend_mode = 0,
	.is_button_mc = 0,
	.depth = -16384,   // _root is at Flash "level 0" depth
	// NOT gated on NO_GRAPHICS || OFFSCREEN_RENDER. These fields exist in every
	// build, and two of them have a non-zero "unset" value, so gating the
	// initializer left browser-WASM (neither macro defined) with C's implicit
	// zeros. `ng_textfield_idx = 0` means "static textfield #0", so
	// MC_IS_TEXTFIELD(root) evaluated TRUE in the browser and _root reported
	// typeof "object" with _currentframe/_totalframes/_framesloaded undefined —
	// the same hazard the _levelN MC constructor already documents against
	// HCALLOC (see findOrCreateLevelMC). The other six are zero either way.
	.display_obj = NULL,
	.last_transform_id = 0,
	.as_set_flags = 0,
	.ng_textfield_idx = -1,
	.draw_has_bounds = 0,
	.mc_mouse_inside = 0,
	.mc_as_pressed = 0,
	.mc_enterframe_eligible = 1,  // Root is always eligible
	.cx_ra = 100.0f, .cx_ga = 100.0f, .cx_ba = 100.0f, .cx_aa = 100.0f,
	.cx_rb = 0.0f,   .cx_gb = 0.0f,   .cx_bb = 0.0f,   .cx_ab = 0.0f,
	.skew = 0.0f,
};

// The main SWF's size on disk (still compressed); 0 when the build doesn't say.
u32 swfOnDiskSize(void)
{
#ifdef SWF_ONDISK_SIZE
	return (u32) SWF_ONDISK_SIZE;
#else
	return 0;
#endif
}

// The movie's stage in pixels. *w and *h keep what they hold when the build does not
// define it.
void swfMovieSize(double* w, double* h)
{
#ifdef FRAME_WIDTH
	*w = (double) FRAME_WIDTH;
#endif
#ifdef FRAME_HEIGHT
	*h = (double) FRAME_HEIGHT;
#endif
}

// The window's size in pixels. Returns 0, and leaves *w and *h alone, when the build
// does not give one.
int swfViewportSize(double* w, double* h)
{
#if defined(VIEWPORT_WIDTH) && defined(VIEWPORT_HEIGHT)
	*w = (double) VIEWPORT_WIDTH;
	*h = (double) VIEWPORT_HEIGHT;
	return 1;
#else
	(void) w; (void) h;
	return 0;
#endif
}

// The display's HiDPI factor; 1 when the build does not give one.
double swfViewportScaleFactor(void)
{
#ifdef VIEWPORT_SCALE_FACTOR
	return (double) (VIEWPORT_SCALE_FACTOR);
#else
	return 1.0;
#endif
}

// When the main SWF is cut short and byte_size is its size from the header: 1, and the
// bytes that are there in *loaded. Otherwise 0.
int swfTruncatedBytesLoaded(u32 byte_size, u32* loaded)
{
#if defined(SWF_BYTES_LOADED) && defined(SWF_FILE_SIZE)
	if (byte_size == SWF_FILE_SIZE)
	{
		*loaded = (u32) SWF_BYTES_LOADED;
		return 1;
	}
#endif
	(void) byte_size; (void) loaded;
	return 0;
}

// 1 when data files are linked in (findDataFile finds nothing otherwise).
int swfHasDataFiles(void)
{
#ifdef HAS_DATA_FILES
	return 1;
#else
	return 0;
#endif
}

// 1 when the movie runs in Flash's local-with-filesystem sandbox (no network).
int swfSandboxLocalWithFile(void)
{
#ifdef SWF_SANDBOX_LOCAL_WITH_FILE
	return 1;
#else
	return 0;
#endif
}

#endif // LIBSWF_MOVIE_VALUES_H
