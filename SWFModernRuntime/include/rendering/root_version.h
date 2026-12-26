#pragma once
#include <math.h>
#include <stdlib.h>

// The SWF version of the movie Flash Player runs as its ROOT. Its rasteriser depends on it, and
// on nothing else: not on the VM, not on who set the quality, not on the version of a movie
// loaded into the root. Flash Player 32, one scene in 20 movies (session 33, w5-version-edges):
//   up to 7:  edges in 16.16 fixed point, a tie goes up; LOW places an object at x.5 px up as well
//   8 to 12:  edges in 16.16, a tie goes up; an object at x.5 px goes to the EVEN px
//   13 on:    edges in float, a tie goes to even; objects as in 8
// Seen at every version from 5 to 15.
//
// SWF_ROOT_VERSION=n: draw as under a root of version n. run_image.py takes a picture through an
// AS3 movie of version 13 that loads the test, so Flash drew it as in 13
// (ruffle-tests/wrapper_goldens.txt).
static inline int flash_own_version(void)   // of the movie itself, whatever root it is drawn under
{
#ifdef SWF_AVM2
#ifdef DYNAMIC_HOST   // docs/recompiler: the loader sets it (avm2_abc.h)
	extern unsigned char avm2_generated_swf_version;
#else
	extern const unsigned char avm2_generated_swf_version;
#endif
	return avm2_generated_swf_version;
#else
	extern int g_swf_version;
	return g_swf_version;
#endif
}
static inline int flash_root_version(void)
{
	static int over = -1;
	if (over < 0)
	{
		const char* e = getenv("SWF_ROOT_VERSION");
		over = e != NULL ? atoi(e) : 0;
	}
	return over > 0 ? over : flash_own_version();
}
// Where a text object at v px stands, whole px: a tie goes to even, but up for a text FIELD of a movie
// of version 10 or more. That is the version of the movie itself, under any root. Flash Player 32,
// twip by twip, on the stage, nested and in draw(): regression/{avm1_twip_places_v8,avm1_twip_places_v13,
// avm2_twip_places}_low (LOW); fields at versions 8 to 13 at HIGH: session 34, ties_*.
static inline double flash_text_place(double v, int field)
{
	v = floor(v * 1024.0 + 0.5) / 1024.0;   // a float's noise is no tie
	return field && flash_own_version() >= 10 ? floor(v + 0.5) : nearbyint(v);
}
static inline int flash_scan_fixed(void) { return flash_root_version() < 13; }
static inline int flash_place_up(void) { return flash_root_version() < 8; }
