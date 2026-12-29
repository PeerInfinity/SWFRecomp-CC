# Upstream review, December 2026: text fields, fonts, and what the new code does wrong

**Date:** 2026-12-29. **Point-in-time**: not maintained after this date.
**Reviewed:** the diffs since the July merges, on the org masters:

| Repo | From | To | Commits |
|---|---|---|---|
| `SWFRecomp/SWFRecomp` | `4e7c773` | `c16934b` (2026-12-28) | 17 |
| `SWFRecomp/SWFModernRuntime` | `b17653d` | `c2486fd` (2026-12-28) | 15 |
| `SWFRecomp/AS2Runtime` | `a02f1e0` | `592d3d5` (2026-12-27) | 5 |

All commits are by LittleCube. An AI agent (Claude) did this review; §4 says what was run and what was only read.

## 1. What upstream did

1. **Merged the engine half of the `mavlink` branch and left the drone half out** (`e65172d`, PR #5; `3db4645`, PR #4; both
   from a `patch-1` branch). Masters gained the `Duplicate` opcode, reused scope objects, a free thread that sleeps when idle,
   `atan2` / `sqrt`, array slots that start as undefined, and string-literal escaping. The MAVLink sockets and natives stay on `mavlink`.
2. **Finished DefineFont2 and added DefineText2** (`d6347b4`, `e75c73b`, `86b9cc2`): glyph shapes, code tables, and the layout
   block, whose metrics are read past but not kept. Kerning is a TODO.
3. **Fills glyphs with libtess2, non-zero winding** (`cb308aa`). `2d25a72`, "revert to previous hole detection", changes one line
   of the *shape* path; fonts stayed on libtess2. We also use libtess2 with non-zero winding for glyphs.
4. **Started text fields** (`0d98118` to `c2486fd`): `createTextField`, `TextField` as an extension of `MovieClip`'s native data,
   `TextFormat`, `setNewTextFormat`, a font character type, and a first drawing loop in `tagShowFrame`.
5. **Put `_root` in the scope chain** (`0d98118`, `96986aa`): `[_global, _root, timeline scope, function scopes...]`.
6. **Interns every computed string** (`0c09e4c`), which removes the per-variable `owns_memory` flag.
7. **Moved the character dictionary into the app context and widened character ids to 32 bits** (`5b02f8b`, `5e824cf`).

The text field drawing loop is plainly unfinished (fixed transform ids `36` and `1 + i`, colour always red). Those
placeholders are not listed as defects below.

## 2. Defects in the current code

Ordered by how soon a game would meet them. Runtime lines are at `c2486fd`, recompiler lines at `c16934b`.

### 2.1 A frame longer than 7 ms sleeps for 49.7 days (`5b02f8b`)

`swfSleepToNextFrame` (`src/libswf/swf.c:47`) computes `s32 delay = 7 - diff` and passes it to `recomp_sleep(u32 ms)`. The old
loop left at once when `delay` was negative; the new single call converts -2 to 4,294,967,294 ms. *Read, with the conversion checked
in a small C program; the full player was not run.* Fix: return when `delay <= 0`.

Also, the Windows `recomp_sleep` (`src/utils.c:101`) uses `delay`, but its parameter is `ms`, and no other `delay` is in scope.
*Read; not compiled on Windows.*

### 2.2 `var x;` followed by `x = 5` writes to the timeline (`0d98118`)

`actionGetVariable` and `actionSetVariable` now test the *value* for undefined (`src/actionmodern/action.c:2054`, `:2123`) where
they used to test whether the property exists. A declared but unset local counts as missing, so:

- `function f() { var x; x = 5; }` leaks `x` to the timeline and leaves the local undefined;
- reading a declared local finds an outer variable with the same name.

*Run:* the harness prints "after return, timeline sees xx = 5". Flash Player 32 (SWF 6, 7 and 8) prints `undefined` for the
timeline variable, and `undefined` for an unset local that shadows a set timeline variable. This affects functions whose locals are
named rather than in registers. Fix: go back to testing for the property.

### 2.3 Timeline variables are not members of `_root`

An undeclared assignment goes to `scope_chain[2]` (`action.c:2165`), a plain object, not to the `_root` clip in slot 1. So `yy = 7;
trace(_root.yy)` prints `undefined`. *Run.* Flash Player 32 prints `7`. In Flash the timeline's variables **are** the clip's
members; slot 2 should not exist for timeline code.

### 2.4 The string table keeps pointers into the AVM stack (`0c09e4c`)

`getStringId` copies a new string into `all_strings`, then gives `hashmap_set` the caller's pointer (`src/actionmodern/variables.c:56`).
The pinned c-hashmap does not copy keys (`map.h:35` says so), and for a computed string that pointer is a stack slot which the next push
overwrites. The same text then gets a second id, and since properties are found by id, the property is lost:

```
o["k" + 1] = 5;
trace(o["k" + 1]);        // 5, same stack depth
trace(3 + o["k" + 1]);    // the operand reads back as undefined, one level deeper
```

*Run.* It hides well, because a repeat lookup from the same stack slot compares the key with itself. Passing the copy fixes it:

```c
String* s = (String*) app_context->all_strings.data[id];
hashmap_set(app_context->var_ctx.var_map, s->str, str_size, id);
```

With that change the harness reads 5 at both depths.

### 2.5 Reading back a computed `text` runs off the string table

`setStringFromId` (`variables.c:65`) indexes `str_table`, which holds only the strings known at recompile time. A computed string has a
higher id. `tf.text = "score " + 10; trace(tf.text)` reads out of bounds. *Run:* AddressSanitizer reports a global-buffer-overflow there.
The same function serves `TextFormat.font` and `.align`. `mergeString` indexes `str_table` too. Fix: read from `all_strings`.

### 2.6 `TextField` / `TextFormat` setters take the raw union

`text`, `font` and `align` store `v->string_id`, whatever the type of `v` (`TextField.c:177`). `tf.text = 42` stores the id left over
from an earlier string (*run*). `textColor` stores the low 32 bits without a numeric conversion (*read*). Flash converts: `text` reads
back as the string `"42"`.

### 2.7 `TextFormat` cannot say "not set"

The native struct holds four `u32`s. Only `color` is initialised, and the constructor arguments are ignored (*read*). In Flash every field
starts as `null`, the arguments are stored, and `setNewTextFormat` applies only the fields that are not null. Upstream's
`setNewTextFormat` always copies colour, font and size.

### 2.8 Recompiler: text and fonts

| What | Where (`src/swf.cpp`) | Evidence |
|---|---|---|
| A DefineText with several records (a colour or font change) keeps only the last one: each record emits its own `tagDefineText` for the same id | `:1109` | run: two calls for id 20 |
| Glyph numbers are not offset by the font's first glyph, so text in a second font draws the first font's glyphs. The text field loop has the same gap (`tag.c:289`) | `:1093` | run: `text_data` is `0,0,0,0` for one glyph in each of two fonts |
| A font with no glyphs (a device font name) may have no CodeTableOffset. The next tag's header is then read as the offset, and the tags after it are lost without an error | `:1477` | run: a DoAction after a 12-byte font tag disappears |
| Pen, font, height and colour restart at every record, and the X/Y offsets are read but not used | `:997` | read |
| The text's own matrix scale is overwritten by `height / 1024` | `:1066` | read |

### 2.9 Smaller points

- `tag.c:278`: `glyph_offset` is uninitialised for a character the font lacks. The comparison is per `char`, so UTF-8 text beyond
  ASCII never matches (*read*).
- The renderer's pipeline went from 8 samples to 1 to match its target texture (`flashbang.c:382`), so drawing has no anti-aliasing now (*read*).
- `createTextField` ignores x, y, width and height, and returns the field in every version (`MovieClip.c:332`; *read*).

## 3. The two September issue candidates

- **`cleanString` escapes `'` instead of `"`: wrong, withdraw it.** The function has escaped both since its first commit (`87e651d`).
  *Run:* `say "hi" it's \ ok` comes out as a valid C literal. The September note misread the code.
- **`trace()` leaks its temporary string: changed.** Strings are interned once and kept for the life of the program. Tracing the same text again
  no longer leaks, apart from the duplicates of §2.4. What remains is that every *distinct* computed string stays, so a game that shows
  a running clock or score grows the table slowly. That is a design choice to know about, not worth an issue by itself.

## 4. How this was checked

- **Runtime:** `runtime_harness.c` calls upstream's opcode functions directly. It links upstream's unmodified `src/actionmodern`, heap,
  containers and utils with the pinned c-hashmap, rbtree and o1heap, and has stubs for SDL drawing and sound. Built with `-fsanitize=address`.
- **Recompiler:** built from `c16934b` with its pinned submodules on Linux, and run on small SWFs made for the purpose
  (`make_two_font_text.py`) and on fixtures from our corpus.
- **Flash:** `make_text_probe.py` builds one movie as SWF 6, 7 and 8; `tools/flash-oracle/run_trace.py` played them in Flash Player 32 on
  Linux. Captures: `captures/text_v{6,7,8}.lnx.txt`.
- **Not done:** upstream's full player (SDL3) was not built, so nothing here was seen on a screen. Nothing was compiled on Windows.

Files: [`2026-12-upstream-review-probes/`](2026-12-upstream-review-probes/).

## 5. What it means for this fork

- **Nothing to adopt.** Each feature added here is one we have. The scope-object reuse was already noted in September.
- **The warnings document is timely again.** Upstream is now in text and scope, where we have Flash recordings; its new §13 holds the rules.
- **§2 is worth passing on.** 2.1, 2.2 and 2.4 are small fixes for faults that are hard to trace back from a symptom. The agreed channel is a
  GitHub issue on the org repo; whether to file is the maintainer's decision, and nothing has been sent.
