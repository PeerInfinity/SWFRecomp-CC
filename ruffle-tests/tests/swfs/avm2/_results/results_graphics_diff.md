# Ruffle Test Results Diff

**Previous:** `5922d822eb55` (2026-12-24T18:15:22.564881+00:00)
**Current:** `6d130077c6ca` (2026-12-24T21:56:56.892129+00:00)
**⚠️ Incomplete run: 28/30 shards produced results (2 missing).** Tests absent from results are likely from failed shards, not intentional removals.

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 1373 | 1283 | -90 |
| Total | 1391 | 1297 | -94 |
| Pass rate | 98.7% | 98.9% | +0.2% |
| Mismatched lines | 246 | 156 | -90 |
|   Decreased | | | -44 |

## Newly Passing (3)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `error_1034_debug_string` | ruffle_matched | 11/30 | 30/30 |
| `soundchannel_soundcomplete` | ruffle_matched | 6/16 | 16/16 |
| `uncaught_errors_stringified` | ruffle_matched | 3/18 | 18/18 |

## Missing Tests — Shard Failure (94)

These tests were in the previous run but absent from this run due to missing shards. This is **not** a regression — the tests were not executed.

- 93 were previously passing
- 1 were previously failing

<details><summary>Show all missing tests</summary>

| Test | Previous Status | Lines |
|------|----------------|-------|
| `array_sparse_ops` | pass | 41/41 |
| `array_splice` | pass | 133/133 |
| `array_splice2` | pass | 428/428 |
| `array_splice_types` | pass | 48/48 |
| `array_storage` | pass | 8/8 |
| `array_tolocalestring` | pass | 9/9 |
| `array_tostring` | pass | 12/12 |
| `array_unshift` | pass | 24/24 |
| `array_valueof` | pass | 9/9 |
| `array_vector_null_callback` | pass | 10/10 |
| `astype` | pass | 28/28 |
| `astypelate` | pass | 24/24 |
| `astypelate_propagates` | pass | 1/1 |
| `asymmetric_key_events` | pass | 11/11 |
| `audio_computespectrum` | pass | 118/118 |
| `automation_classes` | pass | 122/122 |
| `av_classes` | pass | 340/340 |
| `avm1_root` | output_mismatch | 12/58 |
| `avm1movie_addcallback_call` | pass | 14/14 |
| `avm2_catchup_dobj` | pass | 158/158 |
| `away3d_advanced_shallow_water_demo` | pass | 0/0 |
| `bevel_filter` | pass | 187/187 |
| `bitand` | pass | 1058/1058 |
| `bitmap_constr` | pass | 17/17 |
| `bitmap_data` | pass | 1000/1000 |
| `bitmap_filter_abstract` | pass | 6/6 |
| `bitmap_pixelsnapping` | pass | 2/2 |
| `bitmap_properties` | pass | 23/23 |
| `bitmap_subclass` | pass | 7/7 |
| `bitmap_subclass_properties` | pass | 9/9 |
| `bitmap_timeline` | pass | 9/9 |
| `bitmapdata_accuracy` | pass | 1/1 |
| `bitmapdata_applyfilter_blur` | pass | 0/0 |
| `bitmapdata_applyfilter_colormatrix` | pass | 0/0 |
| `bitmapdata_applyfilter_destpoint` | pass | 0/0 |
| `bitmapdata_applyfilter_destpoint_edges` | pass | 0/0 |
| `bitmapdata_applyfilter_identity` | pass | 4/4 |
| `bitmapdata_clone` | pass | 13/13 |
| `bitmapdata_colortransform` | pass | 0/0 |
| `bitmapdata_colortransform_oob` | pass | 2/2 |
| `bitmapdata_compare` | pass | 212/212 |
| `bitmapdata_constr` | pass | 22/22 |
| `bitmapdata_constructor_from_timeline` | pass | 1/1 |
| `bitmapdata_copychannel` | pass | 0/0 |
| `bitmapdata_copypixels` | pass | 23/23 |
| `bitmapdata_copypixels_alpha_combine` | pass | 13/13 |
| `bitmapdata_copypixels_alpha_merge` | pass | 9/9 |
| `bitmapdata_copypixels_blend` | pass | 1029/1029 |
| `bitmapdata_copypixels_blend_over` | pass | 1/1 |
| `bitmapdata_copypixels_self` | pass | 612/612 |
| `bitmapdata_copypixelstobytearray` | pass | 39/39 |
| `bitmapdata_dispose` | pass | 7/7 |
| `bitmapdata_draw` | pass | 0/0 |
| `bitmapdata_draw_alpha_erase` | pass | 8/8 |
| `bitmapdata_draw_cab_quality` | pass | 0/0 |
| `bitmapdata_draw_colortransform` | pass | 0/0 |
| `bitmapdata_draw_cpu_overwrite_gpu` | pass | 0/0 |
| `bitmapdata_draw_filters` | pass | 0/0 |
| `bitmapdata_draw_masks` | pass | 0/0 |
| `bitmapdata_draw_rotation` | pass | 0/0 |
| `bitmapdata_draw_self_via_graphic` | pass | 0/0 |
| `bitmapdata_draw_stage` | pass | 0/0 |
| `bitmapdata_drawwithquality` | pass | 0/0 |
| `bitmapdata_embedded` | pass | 9/9 |
| `bitmapdata_encode` | pass | 147/147 |
| `bitmapdata_encode_jpeg_visual` | pass | 0/0 |
| `bitmapdata_encode_png_roundtrip` | pass | 33/33 |
| `bitmapdata_encode_png_visual` | pass | 0/0 |
| `bitmapdata_fillrect` | pass | 0/0 |
| `bitmapdata_filter_sourcerect` | pass | 0/0 |
| `bitmapdata_floodfill` | pass | 35/35 |
| `bitmapdata_generatefilterrect` | pass | 275/275 |
| `bitmapdata_generatefilterrect_offset_up` | pass | 11/11 |
| `bitmapdata_getpixels` | pass | 39/39 |
| `bitmapdata_getvector` | pass | 27/27 |
| `bitmapdata_histogram` | pass | 59/59 |
| `bitmapdata_hittest` | pass | 112/112 |
| `bitmapdata_hittest_threshold` | pass | 18/18 |
| `bitmapdata_merge` | pass | 1235/1235 |
| `bitmapdata_opaque` | pass | 0/0 |
| `bitmapdata_palettemap_coercion` | pass | 58/58 |
| `bitmapdata_palettemap_index` | pass | 4/4 |
| `bitmapdata_palettemap_opaque` | pass | 9/9 |
| `bitmapdata_pixeldissolve` | pass | 1037/1037 |
| `bitmapdata_pixeldissolve_image` | pass | 0/0 |
| `bitmapdata_rectangle_rounding` | pass | 16/16 |
| `bitmapdata_setpixels` | pass | 286/286 |
| `bitmapdata_setvector` | pass | 26/26 |
| `bitmapdata_sync` | pass | 0/0 |
| `bitmapdata_threshold` | pass | 176/176 |
| `bitmapdata_zero_size` | pass | 8/8 |
| `bitnot` | pass | 46/46 |
| `bitor` | pass | 1058/1058 |
| `bitxor` | pass | 1058/1058 |

</details>
