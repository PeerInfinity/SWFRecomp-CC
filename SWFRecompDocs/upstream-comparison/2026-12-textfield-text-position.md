# Where does Flash draw the text of an AVM1 text field?

**Date:** 2026-12-29. **Asked by:** LittleCube. **Answered by:** Claude (AI), from measurements in the real Flash Player 32, SWF 6 and SWF 8.

## Short answer

The field's `_x`, `_y` is the top left corner of its **box**, not of the text. The text starts 2 px inside the box, and glyphs hang from a
**baseline**, which is one font *ascent* below that:

```
scale     = size / 1024                     (DefineFont2; size / 20480 for DefineFont3)
pen_x     = 2
baseline  = 2 + ascent * scale              ascent = FontAscent in the DefineFont2 layout block
```

Draw each glyph with its origin at `(pen_x, baseline)` and scale `scale`, then `pen_x += advance * scale`. Glyph outlines have y = 0 on the
baseline and negative y above it, so no other vertical shift is needed. All of this is in pixels, in the field's own space; the field's position
and its parents' transforms apply on top.

**Example:** field at 0,0, size 20, font ascent 768. The baseline is at y = 2 + 768 * 20 / 1024 = **17**, and the first pen position is x = **2**.
In Flash, a glyph 640 units tall then covers y 4.5 to 17, which is what we measured.

## The rest of the layout

| What | Rule |
|---|---|
| Next line | `baseline += (ascent + descent) * scale + TextFormat.leading` |
| The font's own leading (FontLeading) | ignored |
| `leading` on the first line | does not move it |
| Different sizes or fonts on one line | one shared baseline, from the **largest** ascent on the line |
| `leftMargin`, `indent` | added to `pen_x`; `indent` only on the first line of a paragraph |
| `align = "right"` | `pen_x = width - 2 - line_width` |
| `align = "center"` | `pen_x = 2 + (width - 4 - line_width) / 2` |
| Vertical alignment | none: text is always at the top of the box |
| `autoSize` | box becomes `text_width + 4` by `text_height + 4`. `"left"` keeps the left edge, `"right"` the right edge, `"center"` the middle |

`line_width` is the sum of the advances, not the ink. Text height is the sum of `ascent + descent` over the lines, plus any `leading`.

**Fields from a DefineEditText tag:** the box is the tag's Bounds rectangle, whose corner is often not 0,0 (authoring tools commonly write -2,-2). The
text starts 2 px inside *that* corner. `_x` and `_y` report the corner too: placed at (20, 340) with Bounds starting at (-10, -30), the
field has `_x` 10 and `_y` 310. With `createTextField` the corner is 0,0 and x, y are the position.

## What this means for the upstream code

Read at SWFRecomp `c16934b` and SWFModernRuntime `c2486fd`:

- `src/swf.cpp` already reads `font_ascent`, `font_descent` and the advance table of DefineFont2, then drops them. The runtime needs all three per
  font; `tagDefineFont` is the natural place to pass them.
- `createTextField` discards x, y, width and height. Position needs x and y; alignment and wrapping need the width.

## Not covered

- **Fields without `embedFonts`** use a system font. The same layout applies in our implementation, with the ascent and descent of the system font;
  this probe did not measure it.
- Fonts without a layout block, word wrap, scrolling, and the small snapping of glyph edges at each quality level.

## How it was measured

[`make_text_position_probe.py`](2026-12-textfield-position-probes/make_text_position_probe.py) builds one SWF with 13 fields and two fonts whose only glyph is a
filled box, with metrics that fall on whole pixels. Flash Player 32 (Linux) played it as SWF 6 and as SWF 8; `measure.py` found the edges of each box in the
screenshots. All 13 fields agree with the rules above in both versions, to the 0.01 px the measurement prints. Traces and screenshots are in
[`2026-12-textfield-position-probes/`](2026-12-textfield-position-probes/).
