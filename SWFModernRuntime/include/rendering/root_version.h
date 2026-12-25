#pragma once
#include <stdlib.h>

// The SWF version of the movie Flash Player runs as its ROOT. Its rasteriser depends on it, and
// on nothing else: not on the VM, not on who set the quality, not on the version of a movie
// loaded into the root. Flash Player 32, one scene in 14 movies (session 33, w5-version-edges):
//   up to 7:  edges in 16.16 fixed point, a tie goes up; LOW places an object at x.5 px up as well
//   8 to 11:  edges in 16.16, a tie goes up; an object at x.5 px goes to the EVEN px
//   12 on:    edges in float, a tie goes to even; objects as in 8
// Seen at 5, 6, 8, 9, 11, 13 and 15; where exactly the borders lie (7? 10? 12?) is open.
//
// SWF_ROOT_VERSION=n: draw as under a root of version n. run_image.py takes a picture through an
// AS3 movie of version 13 that loads the test, so Flash drew it as in 13
// (ruffle-tests/wrapper_goldens.txt).
static inline int flash_root_version(void)
{
	static int over = -1;
	if (over < 0)
	{
		const char* e = getenv("SWF_ROOT_VERSION");
		over = e != NULL ? atoi(e) : 0;
	}
	if (over > 0) return over;
#ifdef SWF_AVM2
	extern const unsigned char avm2_generated_swf_version;
	return avm2_generated_swf_version;
#else
	extern int g_swf_version;
	return g_swf_version;
#endif
}
static inline int flash_scan_fixed(void) { return flash_root_version() < 12; }
static inline int flash_place_up(void) { return flash_root_version() < 8; }
