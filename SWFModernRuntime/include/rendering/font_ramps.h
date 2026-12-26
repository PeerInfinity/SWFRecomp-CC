#pragma once
#include <stddef.h>
#include <string.h>

// The levels of "advanced" (FlashType) text (render_webgpu.c, lqa_glyph). Flash Player 32 gives a pixel at the
// distance d from the glyph's outline (device px, inside > 0) the level floor(255 (d - lo) / (hi - lo)). lo and hi hang on
// - the em's height on the screen, in pt (3/4 of its px), straight between the nodes below and constant outside them;
// - the font: some have a table of their own by name, which must match in every character, case and blanks. Every
//   other font goes by the CSMTableHint of its DefineFontAlignZones (thin is the same as no tag);
// - the text's colour as painted: light text (font_ramp_light) has other tables. The paper does not count.
// Read off Flash's pictures of 3 .. 48 px in 43 names that have a table, all styles, dark and light, and of 1,240 others at one size
// (session 34, w1-font-ramp): 99 % of the edge pixels are exact, the rest 1 off.
typedef struct { double pt, lo, hi; } FontRampNode;
typedef struct { int n; FontRampNode at[6]; } FontRampTable;

enum
{
	FONT_RAMP_HINT,   // not named: by the hint
	FONT_RAMP_THIN, FONT_RAMP_MEDIUM, FONT_RAMP_THICK, FONT_RAMP_TIMES, FONT_RAMP_TIMES_ITALIC, FONT_RAMP_GEORGIA,
	FONT_RAMP_GEORGIA_ITALIC, FONT_RAMP_COMIC, FONT_RAMP_CENTURY_GOTHIC, FONT_RAMP_ARIAL_ITALIC, FONT_RAMP_VERDANA,
	FONT_RAMP_TREBUCHET, FONT_RAMP_HELVETICA, FONT_RAMP_CURLZ, FONT_RAMP_IMPACT, FONT_RAMP_BERNARD, FONT_RAMP_DEFAULT, FONT_RAMP_COUNT
};

static const FontRampTable font_ramps[FONT_RAMP_COUNT][2] = {   // { dark text, light text }
	[FONT_RAMP_THIN] = { { 4, { { 6, -.53, .25 }, { 9, -.44, .20 }, { 10, -.438, .238 }, { 20, -.60, .40 } } },
	                     { 4, { { 6, -.825, .075 }, { 9, -.825, .025 }, { 12, -.82, .12 }, { 20, -.86, .34 } } } },
	[FONT_RAMP_MEDIUM] = { { 5, { { 6, -.44, .436 }, { 8, -.43, .494 }, { 9, -.42, .56 }, { 13, -.42, .56 }, { 20, -.47, .61 } } },
	                       { 4, { { 6, -.675, .075 }, { 9, -.545, .305 }, { 12, -.50, .44 }, { 20, -.55, .65 } } } },
	[FONT_RAMP_THICK] = { { 2, { { 12, -.42, .56 }, { 20, -.47, .61 } } },
	                      { 4, { { 6, -.575, .175 }, { 9, -.395, .455 }, { 12, -.42, .52 }, { 20, -.55, .65 } } } },
	[FONT_RAMP_TIMES] = { { 3, { { 6, -.485, .336 }, { 12, -.44, .54 }, { 20, -.55, .65 } } },
	                      { 4, { { 6, -.765, .105 }, { 9, -.835, .195 }, { 12, -.76, .32 }, { 20, -.80, .40 } } } },
	[FONT_RAMP_TIMES_ITALIC] = { { 3, { { 6, -.437, .337 }, { 12, -.43, .53 }, { 20, -.55, .65 } } },
	                             { 4, { { 6, -.735, .015 }, { 9, -.785, .065 }, { 12, -.73, .21 }, { 20, -.88, .32 } } } },
	[FONT_RAMP_GEORGIA] = { { 4, { { 8, -.50, .56 }, { 9, -.48, .55 }, { 10, -.475, .575 }, { 20, -.55, .65 } } },
	                        { 4, { { 6, -.725, .025 }, { 9, -.895, .155 }, { 12, -.815, .235 }, { 20, -.79, .41 } } } },
	[FONT_RAMP_GEORGIA_ITALIC] = { { 3, { { 6, -.465, .315 }, { 12, -.43, .53 }, { 20, -.55, .65 } } },
	                               // a step between 5.25 and 6 pt; where is not measured
	                               { 4, { { 5.999, -.725, .025 }, { 6, -.745, .105 }, { 12, -.76, .18 }, { 20, -.79, .41 } } } },
	[FONT_RAMP_COMIC] = { { 3, { { 6, -.415, .365 }, { 12, -.43, .53 }, { 20, -.55, .65 } } },
	                      { 4, { { 6, -.675, .075 }, { 9, -.545, .305 }, { 12, -.50, .44 }, { 20, -.55, .65 } } } },
	[FONT_RAMP_CENTURY_GOTHIC] = { { 3, { { 6, -.45, .33 }, { 12, -.43, .53 }, { 20, -.55, .65 } } },
	                               { 4, { { 6, -.715, .035 }, { 9, -.735, .115 }, { 12, -.65, .29 }, { 20, -.66, .54 } } } },
	[FONT_RAMP_ARIAL_ITALIC] = { { 3, { { 6, -.416, .316 }, { 12, -.416, .516 }, { 20, -.55, .65 } } },
	                             { 4, { { 6, -.685, .065 }, { 9, -.695, .155 }, { 12, -.62, .32 }, { 20, -.65, .55 } } } },
	[FONT_RAMP_VERDANA] = { { 5, { { 6, -.405, .304 }, { 8, -.407, .373 }, { 9, -.42, .56 }, { 13, -.42, .56 }, { 20, -.47, .61 } } },
	                        { 4, { { 6, -.675, .075 }, { 9, -.595, .255 }, { 12, -.54, .40 }, { 20, -.55, .65 } } } },
	[FONT_RAMP_TREBUCHET] = { { 5, { { 6, -.36, .42 }, { 8, -.39, .49 }, { 9, -.42, .56 }, { 13, -.42, .56 }, { 20, -.47, .61 } } },
	                          { 4, { { 6, -.675, .075 }, { 9, -.595, .255 }, { 12, -.50, .44 }, { 20, -.55, .65 } } } },
	[FONT_RAMP_HELVETICA] = { { 5, { { 6, -.407, .373 }, { 8, -.39, .49 }, { 9, -.42, .56 }, { 13, -.42, .56 }, { 20, -.47, .61 } } },
	                          { 4, { { 6, -.675, .075 }, { 9, -.595, .255 }, { 12, -.55, .39 }, { 20, -.55, .65 } } } },
	[FONT_RAMP_CURLZ] = { { 3, { { 6, -.485, .336 }, { 10, -.438, .238 }, { 20, -.60, .40 } } },
	                      { 3, { { 6, -.781, .010 }, { 10, -.824, .059 }, { 20, -.86, .34 } } } },
	[FONT_RAMP_IMPACT] = { { 2, { { 6, -.29, .77 }, { 20, -.29, .77 } } },
	                       { 4, { { 6, -.675, .075 }, { 9, -.405, .45 }, { 12, -.37, .57 }, { 20, -.50, .70 } } } },
	[FONT_RAMP_BERNARD] = { { 3, { { 6, -.29, .77 }, { 12, -.44, .54 }, { 20, -.55, .65 } } },
	                        { 3, { { 6, -.473, .393 }, { 12, -.443, .498 }, { 20, -.637, .695 } } } },
	// a font that is called "default"
	[FONT_RAMP_DEFAULT] = { { 2, { { 16, -.56, .50 }, { 32, -.80, .80 } } }, { 2, { { 16, -.56, .50 }, { 32, -.80, .80 } } } },
};

// The table of a font by name: FONT_RAMP_HINT if it has none. Bold italic is as upright.
static inline int font_ramp_of(const char* name, int bold, int italic)
{
	static const struct { const char* name; unsigned char ramp, italic; } named[] = {
		{ "Andale Mono IPA", FONT_RAMP_VERDANA, 0 }, { "Arial", FONT_RAMP_MEDIUM, FONT_RAMP_ARIAL_ITALIC },
		{ "Arial Black", FONT_RAMP_THICK, 0 }, { "Arial Italic", FONT_RAMP_MEDIUM, 0 },
		{ "Bell MT", FONT_RAMP_VERDANA, 0 }, { "Bernard MT Condensed", FONT_RAMP_BERNARD, 0 }, { "Bodoni MT", FONT_RAMP_TIMES, 0 },
		{ "Calisto MT", FONT_RAMP_VERDANA, 0 }, { "Castellar", FONT_RAMP_THIN, 0 }, { "Centaur", FONT_RAMP_TIMES, 0 },
		{ "Century Gothic", FONT_RAMP_CENTURY_GOTHIC, 0 }, { "Century Schoolbook", FONT_RAMP_MEDIUM, 0 },
		{ "Comic Sans MS", FONT_RAMP_COMIC, 0 }, { "Courier New", FONT_RAMP_THIN, 0 }, { "Curlz MT", FONT_RAMP_CURLZ, 0 },
		{ "Engravers MT", FONT_RAMP_TIMES, 0 }, { "Felix Titling", FONT_RAMP_TIMES, 0 }, { "Footlight MT Light", FONT_RAMP_TIMES, 0 },
		{ "Forte", FONT_RAMP_THICK, 0 }, { "Garamond", FONT_RAMP_TIMES, 0 }, { "Georgia", FONT_RAMP_GEORGIA, FONT_RAMP_GEORGIA_ITALIC },
		{ "Gill Sans MT", FONT_RAMP_MEDIUM, 0 }, { "Helvetica", FONT_RAMP_HELVETICA, 0 }, { "Impact", FONT_RAMP_IMPACT, 0 },
		{ "Imprint MT Shadow", FONT_RAMP_TIMES, 0 }, { "Lucida Console", FONT_RAMP_MEDIUM, 0 }, { "Lucida Sans Regular", FONT_RAMP_MEDIUM, 0 },
		{ "Matura MT Script Capitals", FONT_RAMP_THICK, 0 }, { "OCR A Extended", FONT_RAMP_MEDIUM, 0 },
		{ "Old English Text MT", FONT_RAMP_MEDIUM, 0 }, { "Onyx", FONT_RAMP_MEDIUM, 0 },
		{ "Palace Script MT", FONT_RAMP_TIMES, 0 },
		{ "Perpetua", FONT_RAMP_TIMES, 0 }, { "Perpetua Titling MT Light", FONT_RAMP_THIN, 0 }, { "Rockwell", FONT_RAMP_MEDIUM, 0 }, { "Script MT Bold", FONT_RAMP_THICK, 0 },
		{ "Tahoma", FONT_RAMP_MEDIUM, 0 }, { "Times New Roman", FONT_RAMP_TIMES, FONT_RAMP_TIMES_ITALIC },
		{ "Trebuchet MS", FONT_RAMP_TREBUCHET, 0 }, { "Tw Cen MT", FONT_RAMP_MEDIUM, 0 }, { "Verdana", FONT_RAMP_VERDANA, 0 }, { "Webdings", FONT_RAMP_THICK, 0 },
		{ "default", FONT_RAMP_DEFAULT, 0 },
	};
	for (size_t i = 0; name != NULL && i < sizeof(named) / sizeof(*named); i++)
		if (strcmp(name, named[i].name) == 0)
			return italic && !bold && named[i].italic != 0 ? named[i].italic : named[i].ramp;
	return FONT_RAMP_HINT;
}

// Whether text painted in this colour (0 .. 255, times its alpha) is light. FP32: 200.0 is dark, 200.55 light.
static inline int font_ramp_light(double r, double g, double b) { return 30.0 * r + 59.0 * g + 11.0 * b > 20000.5; }

// The row in front of an "advanced" glyph has the table in its command: 10 + ramp / 64.
#define FONT_RAMP_ROW(ramp) (10.0f + (float) (ramp) / 64.0f)
#define FONT_RAMP_IS_ROW(c) ((c) >= 10.0f && (c) < 11.0f)
#define FONT_RAMP_OF_ROW(c) ((int) (((c) - 10.0f) * 64.0f))
