#pragma once
// Device text through FreeType (src/rendering/device_freetype.c). The file is in
// the build only for tests that ask for it, so test the function for NULL first.
#include <math.h>
#include <stdint.h>

typedef struct
{
	const char* family;
	int bold, italic;
	uint32_t code;    // Unicode code point
	float size_px;    // em size, device px
	int x, y;         // the pen, whole device px
	uint32_t rgb;     // 0xRRGGBB
} DeviceFtGlyph;

// The device pixel of a pen: whole pixels, up only from 2 twips short of the next
// (232.95 is 233, 231.5 is 231; visual/text/String_path_variable_button and
// from_shumway/captions in FP32). The rule is that of the field's box.
static inline int device_ft_pen(double px) { return (int) floor(px + 0.1); }

// Hinted advance in px, -1 when the face or its glyph is missing.
int device_ft_advance(const char* family, int bold, int italic, uint32_t code, float size_px) __attribute__((weak));
int device_ft_has_face(const char* family, int bold, int italic) __attribute__((weak));
void device_ft_draw(const DeviceFtGlyph* g, uint32_t n, float stage_scale, uint32_t cxid) __attribute__((weak));
