# input_probe: the mouse, the wheel, the cursor and a finger in a browser build

Four small movies, two in AVM1 and two in AVM2, played in headless Chrome with real input events.

```bash
EM_COMPILER_WRAPPER=ccache tools/browser-test/input_probe/build.sh           # about 90 s a movie, then 20
node tools/browser-test/input_probe/run.js SWFRecomp/build/input_probe/web   # one line per check, exit 1 on a failure
```

Needs `emsdk/` in the repo and Playwright for Node. Both commands take movie names, to do only some:
`avm1_input`, `avm1_wheel`, `avm2_input`, `avm2_wheel`. `run.js --show` prints what each check got.

| checked | how |
|---|---|
| a button let go beside the clip, the canvas, the browser window; on a scrolled page; on `blur`; a `mouseup` that never comes | `releaseOutside` is told once, a dragged clip stays where it was let go |
| the movie twice on one page, in two frames | a release over the second belongs to the first |
| the wheel | the lines the movie hears, and whether the page scrolls |
| the cursor | over a button, one switched off, `useHandCursor = false`, a field that is or is not selectable |
| a finger | a tap clicks; a drag scrolls the page, or is the movie's if the canvas has `touch-action: none`, as the game pages have |
| a frame rectangle that does not start at 0,0 | the two AVM2 movies: every place they tell is counted from -30,20 |

The movies come from `make_movies.py` (nothing of them is in git). `blur` and the lost `mouseup` are made by the page's script, as headless Chrome has no second window to give the focus to.
