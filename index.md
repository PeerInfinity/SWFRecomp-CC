# Ruffle image-comparison failures

Generated: 2026-12-26T13:30:09.807555+00:00  
Run: https://github.com/PeerInfinity/SWFRecomp-CC/actions/runs/51947942400  
Commit: `a5ba2aa05e77`

Only FAILING comparisons are published here. Passing renders are not saved. Each run force-pushes a single commit — this branch has no history by design.

**40 failing** of 995 comparisons (955 pass, 0 skip, 0 produced no render).

## Magnitude bands

| band | failures |
|---|---:|
| a_epsilon (<=100 channels over) | 13 |
| b_tiny (<0.1% of channels) | 2 |
| c_small (0.1-1%) | 18 |
| d_moderate (1-10%) | 7 |

## Failures

| suite | test | cmp | outliers / budget | excess | max_diff | band | files |
|---|---|---|---:|---:|---:|---|---|
| from_shumway | acid/acid-text-5 | output | 346209 / 6 | 346203 | 255 | d_moderate (1-10%) | [actual](images/from_shumway/acid/acid-text-5/output.actual.png) [difference](images/from_shumway/acid/acid-text-5/output.difference.png) |
| avm2 | stage3d_fractal | output | 46438 / 100 | 46338 | 178 | d_moderate (1-10%) | [actual](images/avm2/stage3d_fractal/output.actual.png) [difference](images/avm2/stage3d_fractal/output.difference.png) |
| visual | drawing_api/fills_and_lines | output | 36105 / 0 | 36105 | 255 | d_moderate (1-10%) | [actual](images/visual/drawing_api/fills_and_lines/output.actual.png) [difference](images/visual/drawing_api/fills_and_lines/output.difference.png) |
| avm2 | bitmapdata_applyfilter_blur | output | 26365 / 0 | 26365 | 246 | d_moderate (1-10%) | [actual](images/avm2/bitmapdata_applyfilter_blur/output.actual.png) [difference](images/avm2/bitmapdata_applyfilter_blur/output.difference.png) |
| from_shumway | acid/acid-color-0 | output | 25911 / 3 | 25908 | 255 | c_small (0.1-1%) | [actual](images/from_shumway/acid/acid-color-0/output.actual.png) [difference](images/from_shumway/acid/acid-color-0/output.difference.png) |
| fonts | embed_matching/fallback_preferences | output | 25647 / 6 | 25641 | 255 | d_moderate (1-10%) | [actual](images/fonts/embed_matching/fallback_preferences/output.actual.png) [difference](images/fonts/embed_matching/fallback_preferences/output.difference.png) |
| visual | filters/glow_with_alpha_strength | output | 10973 / 18 | 10955 | 254 | c_small (0.1-1%) | [actual](images/visual/filters/glow_with_alpha_strength/output.actual.png) [difference](images/visual/filters/glow_with_alpha_strength/output.difference.png) |
| visual | filters/bevel_outer | output | 10964 / 18 | 10946 | 254 | c_small (0.1-1%) | [actual](images/visual/filters/bevel_outer/output.actual.png) [difference](images/visual/filters/bevel_outer/output.difference.png) |
| visual | filters/bevel_inner | output | 10956 / 18 | 10938 | 254 | c_small (0.1-1%) | [actual](images/visual/filters/bevel_inner/output.actual.png) [difference](images/visual/filters/bevel_inner/output.difference.png) |
| visual | filters/bevel_full | output | 10941 / 18 | 10923 | 254 | c_small (0.1-1%) | [actual](images/visual/filters/bevel_full/output.actual.png) [difference](images/visual/filters/bevel_full/output.difference.png) |
| from_gnash/misc-ming.all | shape_test | output | 7722 / 0 | 7722 | 255 | c_small (0.1-1%) | [actual](images/from_gnash/misc-ming.all/shape_test/output.actual.png) [difference](images/from_gnash/misc-ming.all/shape_test/output.difference.png) |
| visual | filters/bevel | output | 4638 / 6 | 4632 | 254 | c_small (0.1-1%) | [actual](images/visual/filters/bevel/output.actual.png) [difference](images/visual/filters/bevel/output.difference.png) |
| fonts | embed_matching/match_style | output | 4179 / 0 | 4179 | 255 | c_small (0.1-1%) | [actual](images/fonts/embed_matching/match_style/output.actual.png) [difference](images/fonts/embed_matching/match_style/output.difference.png) |
| avm2 | stage3d_texture | output | 4040 / 117 | 3923 | 255 | c_small (0.1-1%) | [actual](images/avm2/stage3d_texture/output.actual.png) [difference](images/avm2/stage3d_texture/output.difference.png) |
| from_shumway | acid/acid-textfield | output | 3907 / 0 | 3907 | 254 | c_small (0.1-1%) | [actual](images/from_shumway/acid/acid-textfield/output.actual.png) [difference](images/from_shumway/acid/acid-textfield/output.difference.png) |
| avm1 | mouse_events_visible_enabled | output | 3610 / 0 | 3610 | 204 | c_small (0.1-1%) | [actual](images/avm1/mouse_events_visible_enabled/output.actual.png) [difference](images/avm1/mouse_events_visible_enabled/output.difference.png) |
| avm2 | away3d_advanced_shallow_water_demo | output | 3682 / 400 | 3282 | 251 | c_small (0.1-1%) | [actual](images/avm2/away3d_advanced_shallow_water_demo/output.actual.png) [difference](images/avm2/away3d_advanced_shallow_water_demo/output.difference.png) |
| visual | filters/drop_shadow | output | 2805 / 0 | 2805 | 255 | c_small (0.1-1%) | [actual](images/visual/filters/drop_shadow/output.actual.png) [difference](images/visual/filters/drop_shadow/output.difference.png) |
| visual | filters/glow_without_composite_source | output | 2296 / 0 | 2296 | 255 | c_small (0.1-1%) | [actual](images/visual/filters/glow_without_composite_source/output.actual.png) [difference](images/visual/filters/glow_without_composite_source/output.difference.png) |
| visual | filters/glow | output | 2259 / 0 | 2259 | 255 | c_small (0.1-1%) | [actual](images/visual/filters/glow/output.actual.png) [difference](images/visual/filters/glow/output.difference.png) |
| avm2 | sprite_with_frames | output | 2069 / 0 | 2069 | 212 | c_small (0.1-1%) | [actual](images/avm2/sprite_with_frames/output.actual.png) [difference](images/avm2/sprite_with_frames/output.difference.png) |
| avm2 | stage3d_bitmap | output | 1320 / 24 | 1296 | 255 | c_small (0.1-1%) | [actual](images/avm2/stage3d_bitmap/output.actual.png) [difference](images/avm2/stage3d_bitmap/output.difference.png) |
| from_shumway | acid/acid-text-x | output | 894 / 0 | 894 | 65 | c_small (0.1-1%) | [actual](images/from_shumway/acid/acid-text-x/output.actual.png) [difference](images/from_shumway/acid/acid-text-x/output.difference.png) |
| visual | filters/drop_shadow_angles | output | 717 / 0 | 717 | 255 | b_tiny (<0.1% of channels) | [actual](images/visual/filters/drop_shadow_angles/output.actual.png) [difference](images/visual/filters/drop_shadow_angles/output.difference.png) |
| from_shumway | acid/acid-text-6 | frame5 | 360 / 0 | 360 | 254 | b_tiny (<0.1% of channels) | [actual](images/from_shumway/acid/acid-text-6/frame5.actual.png) [difference](images/from_shumway/acid/acid-text-6/frame5.difference.png) |
| visual | cache_as_bitmap/edittext_scroll | output.02 | 289 / 5 | 284 | 255 | d_moderate (1-10%) | [actual](images/visual/cache_as_bitmap/edittext_scroll/output.02.actual.png) [difference](images/visual/cache_as_bitmap/edittext_scroll/output.02.difference.png) |
| visual | cache_as_bitmap/edittext_scroll | output.01 | 287 / 5 | 282 | 255 | d_moderate (1-10%) | [actual](images/visual/cache_as_bitmap/edittext_scroll/output.01.actual.png) [difference](images/visual/cache_as_bitmap/edittext_scroll/output.01.difference.png) |
| visual | fonts/duplicate_font | output | 84 / 0 | 84 | 80 | a_epsilon (<=100 channels over) | [actual](images/visual/fonts/duplicate_font/output.actual.png) [difference](images/visual/fonts/duplicate_font/output.difference.png) |
| visual | text/String_path_variable_button | output | 78 / 12 | 66 | 153 | a_epsilon (<=100 channels over) | [actual](images/visual/text/String_path_variable_button/output.actual.png) [difference](images/visual/text/String_path_variable_button/output.difference.png) |
| from_shumway | acid/acid-text-4 | output | 63 / 0 | 63 | 1 | a_epsilon (<=100 channels over) | [actual](images/from_shumway/acid/acid-text-4/output.actual.png) [difference](images/from_shumway/acid/acid-text-4/output.difference.png) |
| from_gnash/misc-ming.all | Video-EmbedSquareTest | output | 30 / 0 | 30 | 63 | a_epsilon (<=100 channels over) | [actual](images/from_gnash/misc-ming.all/Video-EmbedSquareTest/output.actual.png) [difference](images/from_gnash/misc-ming.all/Video-EmbedSquareTest/output.difference.png) |
| visual | filters/blur_size_grows | output | 27 / 0 | 27 | 230 | a_epsilon (<=100 channels over) | [actual](images/visual/filters/blur_size_grows/output.actual.png) [difference](images/visual/filters/blur_size_grows/output.difference.png) |
| visual | definefont4 | output | 21 / 0 | 21 | 255 | a_epsilon (<=100 channels over) | [actual](images/visual/definefont4/output.actual.png) [difference](images/visual/definefont4/output.difference.png) |
| from_shumway | acid/acid-text-6 | output | 18 / 0 | 18 | 1 | a_epsilon (<=100 channels over) | [actual](images/from_shumway/acid/acid-text-6/output.actual.png) [difference](images/from_shumway/acid/acid-text-6/output.difference.png) |
| from_shumway | acid/acid-mask | output.05 | 32 / 20 | 12 | 53 | a_epsilon (<=100 channels over) | [actual](images/from_shumway/acid/acid-mask/output.05.actual.png) [difference](images/from_shumway/acid/acid-mask/output.05.difference.png) |
| from_shumway | acid/acid-text-escape | output | 8 / 0 | 8 | 1 | a_epsilon (<=100 channels over) | [actual](images/from_shumway/acid/acid-text-escape/output.actual.png) [difference](images/from_shumway/acid/acid-text-escape/output.difference.png) |
| from_shumway | acid/acid-chars | output | 3 / 0 | 3 | 1 | a_epsilon (<=100 channels over) | [actual](images/from_shumway/acid/acid-chars/output.actual.png) [difference](images/from_shumway/acid/acid-chars/output.difference.png) |
| from_shumway | acid/acid-gradient | output | 3 / 0 | 3 | 5 | a_epsilon (<=100 channels over) | [actual](images/from_shumway/acid/acid-gradient/output.actual.png) [difference](images/from_shumway/acid/acid-gradient/output.difference.png) |
| visual | video/colorconversion/h263 | output | 3 / 0 | 3 | 1 | a_epsilon (<=100 channels over) | [actual](images/visual/video/colorconversion/h263/output.actual.png) [difference](images/visual/video/colorconversion/h263/output.difference.png) |
| from_shumway | acid/acid-gradient-0 | output | 2 / 0 | 2 | 2 | a_epsilon (<=100 channels over) | [actual](images/from_shumway/acid/acid-gradient-0/output.actual.png) [difference](images/from_shumway/acid/acid-gradient-0/output.difference.png) |

