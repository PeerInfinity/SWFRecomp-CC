# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-24 13:43 UTC

**Git SHA**: `4ac92a1551`

**Run Duration**: 57m 59s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 229 |
| Passing | **221** (96.5%) |
| Ruffle-matched | 7 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **228** (99.6%) |
| Failing | 1 |
| Total expected lines | 2484 |
| Matching lines | 2437 (98.1%) |
| Mismatched lines | 47 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 1 | 100.0% |

## Passing Tests

**221 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `3_joystick` | 4 | 30.5s |  |
| 2 | `MaskTest` | 0 | 28.5s |  |
| 3 | `MaskTest-2` | 0 | 28.5s |  |
| 4 | `MaskTest-3` | 4 | 28.5s |  |
| 5 | `ZeroClipboardTest` | 3 | 28.4s |  |
| 6 | `acid/acid` | 1 | 33.5s |  |
| 7 | `acid/acid-big` | 0 | 44.7s |  |
| 8 | `acid/acid-bitmap-draw_quality_high` | 0 | 29.9s |  |
| 9 | `acid/acid-bitmap-draw_quality_low` | 0 | 29.6s |  |
| 10 | `acid/acid-bitmap-fill` | 0 | 23.6s |  |
| 11 | `acid/acid-bitmap-fill-2` | 0 | 3.3s |  |
| 12 | `acid/acid-bitmapData-copyPixels` | 0 | 28.4s |  |
| 13 | `acid/acid-bitmapData-draw` | 0 | 8.4s |  |
| 14 | `acid/acid-bitmaps` | 0 | 28.8s |  |
| 15 | `acid/acid-blend` | 0 | 38.4s |  |
| 16 | `acid/acid-blend-2` | 0 | 40.1s |  |
| 17 | `acid/acid-chars` | 0 | 1.9s |  |
| 18 | `acid/acid-child` | 0 | 21.9s |  |
| 19 | `acid/acid-clip` | 0 | 2.1s |  |
| 20 | `acid/acid-clip-2` | 0 | 2.0s |  |
| 21 | `acid/acid-clip-3` | 0 | 8.8s |  |
| 22 | `acid/acid-color` | 0 | 29.5s |  |
| 23 | `acid/acid-color-0` | 0 | 22.9s |  |
| 24 | `acid/acid-color-2` | 0 | 2.0s |  |
| 25 | `acid/acid-filter` | 2 | 12.3s |  |
| 26 | `acid/acid-filter-2` | 0 | 2.8s |  |
| 27 | `acid/acid-gc` | 0 | 2.6s |  |
| 28 | `acid/acid-gradient` | 0 | 2.5s |  |
| 29 | `acid/acid-gradient-0` | 0 | 23.1s |  |
| 30 | `acid/acid-gradient-1` | 0 | 2.4s |  |
| 31 | `acid/acid-gradient-2` | 0 | 2.4s |  |
| 32 | `acid/acid-image` | 0 | 33.0s |  |
| 33 | `acid/acid-large` | 0 | 87.4s |  |
| 34 | `acid/acid-mask` | 0 | 12.9s |  |
| 35 | `acid/acid-morph` | 6 | 36.2s |  |
| 36 | `acid/acid-scale` | 0 | 2.8s |  |
| 37 | `acid/acid-shapes` | 120 | 37.0s |  |
| 38 | `acid/acid-shapes-testing` | 120 | 37.1s |  |
| 39 | `acid/acid-small` | 0 | 3.2s |  |
| 40 | `acid/acid-stroke-0` | 0 | 36.5s |  |
| 41 | `acid/acid-text` | 0 | 3.0s |  |
| 42 | `acid/acid-text-2` | 1 | 4.5s |  |
| 43 | `acid/acid-text-3` | 0 | 2.8s |  |
| 44 | `acid/acid-text-4` | 0 | 36.5s |  |
| 45 | `acid/acid-text-5` | 0 | 39.6s |  |
| 46 | `acid/acid-text-6` | 0 | 30.5s |  |
| 47 | `acid/acid-text-escape` | 0 | 3.0s |  |
| 48 | `acid/acid-textfield` | 15 | 10.3s |  |
| 49 | `acid/acid-textfield-scroll` | 5 | 9.6s |  |
| 50 | `acid/acid-video` | 0 | 26.8s |  |
| 51 | `add` | 11 | 2.3s |  |
| 52 | `as3-interfaces` | 6 | 30.2s |  |
| 53 | `as3-loader/LoaderLoadBytesTest` | 4 | 9.9s |  |
| 54 | `as3-loader/LoaderLoadBytesTest2` | 3 | 9.3s |  |
| 55 | `as3-loader/LoaderTest2` | 7 | 38.5s |  |
| 56 | `as3-loader/bug1093712/loader` | 1 | 11.6s |  |
| 57 | `as3-loader/bug1157243/empty` | 1 | 11.4s |  |
| 58 | `as3-loader/bug1157243/invalid` | 1 | 11.2s |  |
| 59 | `as3-loader/loaderinfo/Preloader` | 1 | 11.4s |  |
| 60 | `as3-loader/loaderinfo/loaded-content-properties` | 48 | 11.6s |  |
| 61 | `avm1/array` | 7 | 2.7s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 62 | `avm1/bitmapdata/getPixel` | 2 | 2.6s |  |
| 63 | `avm1/bitmapdata/loadBitmap` | 3 | 2.7s |  |
| 64 | `avm1/callee` | 2 | 2.6s |  |
| 65 | `avm1/depth` | 6 | 2.8s |  |
| 66 | `avm1/doactionorder/doactionorder` | 7 | 3.0s | [1](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/ACTION_QUEUE_PLAN.md) |
| 67 | `avm1/doactionorder/symbolclass` | 4 | 2.9s |  |
| 68 | `avm1/duplicateMovieClip/dontremove` | 6 | 2.9s |  |
| 69 | `avm1/duplicateMovieClip/duplicateMovieClip` | 4 | 2.8s |  |
| 70 | `avm1/duplicateMovieClip/name-coercion` | 3 | 1.9s |  |
| 71 | `avm1/duplicateMovieClip/samedepth` | 6 | 19.1s |  |
| 72 | `avm1/externalinterface` | 4 | 2.0s |  |
| 73 | `avm1/filters` | 149 | 2.4s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 74 | `avm1/haxe/flocons1` | 2 | 1.9s |  |
| 75 | `avm1/haxe/flocons2` | 3 | 2.2s |  |
| 76 | `avm1/hitarea` | 4 | 18.0s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 77 | `avm1/label` | 4 | 2.1s |  |
| 78 | `avm1/levels` | 9 | 1.9s |  |
| 79 | `avm1/loadevent` | 9 | 2.0s |  |
| 80 | `avm1/loadvariables/loadvariables` | 7 | 1.9s |  |
| 81 | `avm1/loadvariables/loadvars` | 2 | 0.9s |  |
| 82 | `avm1/lookup` | 3 | 0.9s |  |
| 83 | `avm1/mouse-transparency` | 1 | 1.9s |  |
| 84 | `avm1/moviecliploader` | 7 | 2.0s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) [3](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_SUBTREES_PLAN.md) |
| 85 | `avm1/nativeinheritance` | 6 | 1.8s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 86 | `avm1/nested-button` | 1 | 1.9s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 87 | `avm1/operations` | 13 | 1.9s |  |
| 88 | `avm1/property-paths/property-paths-6` | 6 | 1.9s |  |
| 89 | `avm1/property-paths/property-paths-7` | 7 | 1.7s |  |
| 90 | `avm1/propertycase/propertycase` | 7 | 1.8s |  |
| 91 | `avm1/propertycase/propertycase-preserving-6` | 2 | 1.7s |  |
| 92 | `avm1/propertycase/propertycase-preserving-7` | 5 | 1.6s |  |
| 93 | `avm1/rollover` | 4 | 1.9s |  |
| 94 | `avm1/scope` | 14 | 2.3s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 95 | `avm1/setinterval` | 20 | 2.4s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 96 | `avm1/settimeout` | 17 | 2.4s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 97 | `avm1/super` | 11 | 2.4s |  |
| 98 | `avm1/target` | 18 | 2.4s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 99 | `avm1/text-bind` | 0 | 24.4s |  |
| 100 | `avm1/textfield/textfield-html` | 4 | 2.6s |  |
| 101 | `avm1/textfield/textfield-text-setters` | 8 | 2.5s |  |
| 102 | `avm1/undefined/undefined-swf6` | 39 | 2.9s |  |
| 103 | `avm1/undefined/undefined-swf7` | 39 | 2.6s |  |
| 104 | `avm1/watch` | 2 | 2.9s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 105 | `avm1/xml/xmlbuild` | 1 | 2.7s |  |
| 106 | `avm1/xml/xmlload` | 4 | 3.0s |  |
| 107 | `avm1/xml/xmlstring` | 9 | 2.5s |  |
| 108 | `avm1timeline1` | 3 | 3.0s |  |
| 109 | `avm1timeline2` | 6 | 2.6s |  |
| 110 | `avm2/event-dispatching` | 5 | 10.9s |  |
| 111 | `avm2/flash/display/bitmapdata/bitmapdata-clone` | 0 | 12.1s |  |
| 112 | `avm2/flash/geom/matrix3d/Matrix3DClass` | 56 | 38.4s |  |
| 113 | `avm2/flash/geom/matrix3d/TransformBasics` | 13 | 11.1s |  |
| 114 | `avm2/flash/geom/perspectiveprojection/PerspectiveProjectionClass` | 20 | 11.0s |  |
| 115 | `avm2/flash/geom/transform/pixelBounds` | 3 | 10.6s |  |
| 116 | `bitmapbuttons` | 0 | 40.1s |  |
| 117 | `bitmapdata/draw-and-read` | 1 | 10.9s |  |
| 118 | `bitmapdata/getpixel-from-embedded` | 2 | 8.1s |  |
| 119 | `blendmode/blendmode_1` | 2 | 25.1s |  |
| 120 | `blendmode/blendmode_2` | 4 | 8.1s |  |
| 121 | `blendmode/blendmode_3` | 2 | 7.8s |  |
| 122 | `button1` | 1 | 8.4s |  |
| 123 | `button2` | 1 | 8.2s |  |
| 124 | `button3` | 1 | 19.9s |  |
| 125 | `captions` | 8 | 32.0s |  |
| 126 | `clipping` | 0 | 2.5s |  |
| 127 | `doubleAndRegister` | 2 | 24.0s |  |
| 128 | `encoding1` | 31 | 9.7s |  |
| 129 | `flash_events_Event` | 3 | 32.3s |  |
| 130 | `flash_geom_ColorTransform` | 0 | 31.9s |  |
| 131 | `flash_net_URLLoader` | 7 | 28.3s |  |
| 132 | `flash_net_URLRequest` | 6 | 8.5s |  |
| 133 | `flash_net_classes` | 22 | 8.6s |  |
| 134 | `flash_utils_Timer` | 2 | 7.9s |  |
| 135 | `fscommand1` | 1 | 1.9s |  |
| 136 | `fuzz/07580c34e05cda7bd4c976c459f0a667ca3c2602110e34186bca676f311e84da` | 6 | 20.3s |  |
| 137 | `fuzz/0cde3acaa5116dac19bf73b0b76556223ad9328a367e04ec9cab733bc6765d82` | 48 | 19.6s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 138 | `fuzz/0db0a01a92ae6ad0d2805dcfbac2ddf9a9689e77cd007924adfac57b543b1ed2` | 0 | 17.5s |  |
| 139 | `fuzz/1276557624e197ee764676c0aa9cb8ee52156dc7269956ee9b3e131a6f7b6dd0` | 3 | 2.0s |  |
| 140 | `fuzz/2f4f46bf21d6cd33a751b090ad97552e8cdd8f7a606e7f0796deba04abb2e229` | 1 | 17.8s |  |
| 141 | `fuzz/33c31f96f8d026037b9024c497870471636f0c31dccb624be67775662b37b096` | 70 | 18.2s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 142 | `fuzz/356bf4ddf127739c3a1e3ea06b5cee9261dfc55a5ea4755013927647455e7c77` | 57 | 18.9s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 143 | `fuzz/42f71d860e22e456a9bd61c2d9e8c8da9536152b879a131dd7a400ff61a4a3e3` | 71 | 19.9s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 144 | `fuzz/438789f3e93da74855898cceed80e21291c6ab14cf36314a856c6f2716606a49` | 16 | 18.7s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 145 | `fuzz/4935e4aed5e63f07d9e6cc76e97d080f042b029a838630fb2b276b5da0affd26` | 7 | 23.9s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 146 | `fuzz/4949de464f5408bc3eaaa543d2e2346e01961965a6aa057dba9a6903fcf1c822` | 23 | 22.8s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 147 | `fuzz/5d828b99311b51073db245c0c3468e9f12d9cc8226ecbf00916cb725c02528cd` | 50 | 24.2s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 148 | `fuzz/65f0c0a49528b4350e0521d10c632e475a5670010f817d406246b9771a1c2121` | 67 | 23.1s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 149 | `fuzz/6f3b6cbd618b5b816edbf27e14f631aef42da1a4bcc467fb1aa2951d6c85ee48` | 0 | 22.1s |  |
| 150 | `fuzz/7318344161196391b369e91217937687ebc437e42fdcc10c4c456bde55e0db61` | 26 | 22.9s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 151 | `fuzz/81004241e3a9278ee3c26c5d7d04a3677e7a28618dd0dd2ad041a98374a280f0` | 3 | 22.2s |  |
| 152 | `fuzz/887c02ab98dbdd3ae22b2363b212dba005565738a572a2156e703dd3bf9b40af` | 31 | 27.2s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 153 | `fuzz/9cad44804736a4fbd806d349c97b81d33c3f09ed4d9278acc4ef5cfbab147f3c` | 0 | 24.7s |  |
| 154 | `fuzz/a86fee6d68f77c63cd83f33d136be2c48f0ab7ab0414a93a0b711ec2a19c6883` | 3 | 25.4s |  |
| 155 | `fuzz/ac649dcf28572cc8250759cc0f8571a4111361fb6923db34ff02901095cdc580` | 25 | 25.5s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 156 | `fuzz/ac93c8c9a3efe3e9a0421d6163158827696b5e4d0ac4fa1262f32e8c5bb7f732` | 8 | 25.4s |  |
| 157 | `fuzz/b29624af5fa348d05b0772ca3b4552c45c90f4515a1ab901e3c754688e35be1b` | 29 | 25.8s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 158 | `fuzz/b480790b84c3a62fe6fa3486d26fd23988a5acd038261c04349ad4368107e6ca` | 5 | 24.0s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 159 | `fuzz/c24e6e559fd66b092283a3bdcd925792e8dd7ca55ce1c7729d44d5b315ad8f75` | 35 | 21.4s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 160 | `fuzz/c8b8069c2ba2a93e50b8d8410ed73191c3bb39b75ba0749309f9e580e0525d69` | 6 | 21.3s |  |
| 161 | `fuzz/cf67270dbe5367af59f1bf029f413b8b7b0fb7000cbd0ee534d369087d20601b` | 37 | 22.4s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 162 | `fuzz/e152812e2cfc0971237321dfadc37e3484631c355cb2e4b86344ff90bb89c75e` | 43 | 21.9s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 163 | `fuzz/e5b0ab65b5f16ff7117db5cb636de47c5132352253497256c2abcdec7e785897` | 22 | 2.3s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 164 | `fuzz/f40458686ee60b6b4bd4fe59188ccadc6aeb4094f38536977c11e02430143052` | 19 | 21.9s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 165 | `fuzz/f5398dd73a3a38472dda7422831414d087af37bee1bb3119071526a55da8d09b` | 24 | 21.8s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 166 | `getobjectsunderpoint` | 34 | 11.7s |  |
| 167 | `gradient` | 0 | 3.2s |  |
| 168 | `gradientTransform` | 0 | 27.4s |  |
| 169 | `hardwrap` | 1 | 11.1s |  |
| 170 | `hitTestStyleChange` | 1 | 36.0s |  |
| 171 | `hittesting/hittesting` | 18 | 11.0s |  |
| 172 | `hittesting/mask-hit-test` | 1 | 3.8s |  |
| 173 | `image-loading` | 4 | 8.5s |  |
| 174 | `invalidClipDepth` | 0 | 21.0s |  |
| 175 | `local2global` | 1 | 8.0s |  |
| 176 | `localconnection` | 12 | 8.7s |  |
| 177 | `lzma` | 5 | 8.4s |  |
| 178 | `lzma_bytes` | 2 | 9.1s |  |
| 179 | `mouse/mouse_coords` | 2 | 8.9s |  |
| 180 | `mouse/start_drag` | 3 | 9.7s |  |
| 181 | `mouse/start_drag_lock` | 3 | 9.6s |  |
| 182 | `movieclip` | 9 | 9.5s |  |
| 183 | `movieinfo1` | 3 | 2.4s |  |
| 184 | `slider_component` | 4 | 16.0s |  |
| 185 | `stream1` | 9 | 9.7s |  |
| 186 | `stroke1` | 1 | 9.7s |  |
| 187 | `stylesheet` | 3 | 37.0s |  |
| 188 | `targetPath1` | 8 | 2.5s |  |
| 189 | `timeline/Timeline3` | 5 | 36.4s |  |
| 190 | `timeline/Timeline4` | 5 | 36.3s |  |
| 191 | `timeline/Timeline8` | 5 | 10.9s |  |
| 192 | `timeline/Timeline9` | 11 | 10.9s |  |
| 193 | `timeline/events/timeline_events_fp10` | 67 | 11.3s |  |
| 194 | `timeline/events/timeline_events_fp9` | 48 | 27.4s |  |
| 195 | `timeline/nav/blendMode` | 8 | 8.5s |  |
| 196 | `timeline/nav/cacheAsBitmap` | 8 | 8.3s |  |
| 197 | `timeline/nav/clipDepth` | 8 | 8.5s |  |
| 198 | `timeline/nav/colorTransform` | 8 | 8.6s |  |
| 199 | `timeline/nav/filters` | 8 | 8.4s |  |
| 200 | `timeline/nav/matrix` | 8 | 8.2s |  |
| 201 | `timeline/nav/morphShape` | 4 | 30.9s |  |
| 202 | `timeline/nav/name` | 8 | 30.7s |  |
| 203 | `timeline/nav/ratio` | 4 | 9.5s |  |
| 204 | `timeline/nav/ratio2` | 4 | 9.1s |  |
| 205 | `timeline/nav/ratio3` | 4 | 1.5s |  |
| 206 | `timeline/nav/shape` | 4 | 9.3s |  |
| 207 | `timeline/scene/EncodedU32` | 1 | 29.6s |  |
| 208 | `timeline/scene/Scene_1_MainTimeline` | 70 | 30.9s |  |
| 209 | `timeline/scene/Scene_2_MovieClipTimeline` | 70 | 9.7s |  |
| 210 | `timeline/scene/Scene_3_GotoAndStop_LabelScene` | 15 | 9.6s |  |
| 211 | `timeline/scene/Scene_4_GotoAndStop_FrameScene` | 15 | 9.5s |  |
| 212 | `timeline/scene/Scene_5_GotoAndPlay_LabelScene` | 15 | 9.3s |  |
| 213 | `timeline/scene/Scene_6_GotoAndPlay_FrameScene` | 40 | 9.3s |  |
| 214 | `timeline/scene/Scene_7_NextPrevScene` | 7 | 30.9s |  |
| 215 | `timeline/timeline_as2_1` | 3 | 21.7s | [1](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/ACTION_QUEUE_PLAN.md) |
| 216 | `timeline/timeline_as2_2` | 3 | 1.7s |  |
| 217 | `timeline/timeline_as2_3` | 3 | 21.9s |  |
| 218 | `timeline/timeline_as2_4` | 2 | 22.1s |  |
| 219 | `timeline/timeline_as2_5` | 4 | 5.6s | [1](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/ACTION_QUEUE_PLAN.md) |
| 220 | `timeline/timeline_loop` | 7 | 28.9s |  |
| 221 | `timeline/timeline_name_0` | 13 | 27.9s |  |

## Ruffle-Matched Tests

**7 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `acid/acid-text-x` | 1 | 1 | 12.0s |  |
| 2 | `as3-loader/LoaderTest` | 2 | 2 | 30.2s |  |
| 3 | `as3-loader/events/loader-events` | 20 | 28 | 38.9s |  |
| 4 | `avm1movie` | 12 | 12 | 37.6s |  |
| 5 | `flash_net_SharedObject` | 1 | 1 | 10.2s |  |
| 6 | `flash_text_TextField` | 4 | 8 | 27.2s |  |
| 7 | `flash_text_TextField2` | 9 | 9 | 10.6s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**0 tests** within reach

No tests above 50% match threshold.

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**1 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `esc` | 0.0% | 0/13 | 13 | 2 |  |

## Investigation Documents

| # | Document | Tests | Passing | Failing |
|---|----------|-------|---------|---------|
| 1 | [ACTION_QUEUE_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/ACTION_QUEUE_PLAN.md) | 3 | 3 | 0 |
| 2 | [SHUMWAY_AVM1_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) | 11 | 11 | 0 |
| 3 | [SHUMWAY_AVM1_SUBTREES_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_SUBTREES_PLAN.md) | 1 | 1 | 0 |
| 4 | [SHUMWAY_FUZZ_TIMELINE_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) | 20 | 20 | 0 |
| | *(tests not in any document)* | 195 | 187 | 8 |
