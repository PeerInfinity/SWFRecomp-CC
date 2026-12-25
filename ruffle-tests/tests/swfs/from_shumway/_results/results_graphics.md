# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-25 00:32 UTC

**Git SHA**: `ac363c83e4`

**Run Duration**: 51m 34s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 229 |
| Passing | **225** (98.3%) |
| Ruffle-matched | 3 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **228** (99.6%) |
| Failing | 1 |
| Total expected lines | 2484 |
| Matching lines | 2461 (99.1%) |
| Mismatched lines | 23 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 1 | 100.0% |

## Passing Tests

**225 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `3_joystick` | 4 | 26.4s |  |
| 2 | `MaskTest` | 0 | 23.5s |  |
| 3 | `MaskTest-2` | 0 | 23.8s |  |
| 4 | `MaskTest-3` | 4 | 23.9s |  |
| 5 | `ZeroClipboardTest` | 3 | 23.9s |  |
| 6 | `acid/acid` | 1 | 29.8s |  |
| 7 | `acid/acid-big` | 0 | 40.5s |  |
| 8 | `acid/acid-bitmap-draw_quality_high` | 0 | 25.2s |  |
| 9 | `acid/acid-bitmap-draw_quality_low` | 0 | 33.5s |  |
| 10 | `acid/acid-bitmap-fill` | 0 | 33.5s |  |
| 11 | `acid/acid-bitmap-fill-2` | 0 | 5.3s |  |
| 12 | `acid/acid-bitmapData-copyPixels` | 0 | 31.2s |  |
| 13 | `acid/acid-bitmapData-draw` | 0 | 4.8s |  |
| 14 | `acid/acid-bitmaps` | 0 | 31.6s |  |
| 15 | `acid/acid-blend` | 0 | 51.0s |  |
| 16 | `acid/acid-blend-2` | 0 | 54.2s |  |
| 17 | `acid/acid-chars` | 0 | 2.1s |  |
| 18 | `acid/acid-child` | 0 | 21.2s |  |
| 19 | `acid/acid-clip` | 0 | 2.5s |  |
| 20 | `acid/acid-clip-2` | 0 | 2.4s |  |
| 21 | `acid/acid-clip-3` | 0 | 3.8s |  |
| 22 | `acid/acid-color` | 0 | 24.6s |  |
| 23 | `acid/acid-color-0` | 0 | 21.8s |  |
| 24 | `acid/acid-color-2` | 0 | 2.4s |  |
| 25 | `acid/acid-filter` | 2 | 8.3s |  |
| 26 | `acid/acid-filter-2` | 0 | 3.8s |  |
| 27 | `acid/acid-gc` | 0 | 3.5s |  |
| 28 | `acid/acid-gradient` | 0 | 3.0s |  |
| 29 | `acid/acid-gradient-0` | 0 | 29.6s |  |
| 30 | `acid/acid-gradient-1` | 0 | 2.9s |  |
| 31 | `acid/acid-gradient-2` | 0 | 2.9s |  |
| 32 | `acid/acid-image` | 0 | 35.1s |  |
| 33 | `acid/acid-large` | 0 | 95.6s |  |
| 34 | `acid/acid-mask` | 0 | 6.3s |  |
| 35 | `acid/acid-morph` | 6 | 33.5s |  |
| 36 | `acid/acid-scale` | 0 | 3.4s |  |
| 37 | `acid/acid-shapes` | 120 | 34.7s |  |
| 38 | `acid/acid-shapes-testing` | 120 | 34.0s |  |
| 39 | `acid/acid-small` | 0 | 3.9s |  |
| 40 | `acid/acid-stroke-0` | 0 | 33.1s |  |
| 41 | `acid/acid-text` | 0 | 1.9s |  |
| 42 | `acid/acid-text-2` | 1 | 3.1s |  |
| 43 | `acid/acid-text-3` | 0 | 1.8s |  |
| 44 | `acid/acid-text-4` | 0 | 23.2s |  |
| 45 | `acid/acid-text-5` | 0 | 25.2s |  |
| 46 | `acid/acid-text-6` | 0 | 23.6s |  |
| 47 | `acid/acid-text-escape` | 0 | 1.9s |  |
| 48 | `acid/acid-text-x` | 1 | 3.0s |  |
| 49 | `acid/acid-textfield` | 15 | 5.6s |  |
| 50 | `acid/acid-textfield-scroll` | 5 | 5.2s |  |
| 51 | `acid/acid-video` | 0 | 34.8s |  |
| 52 | `add` | 11 | 3.1s |  |
| 53 | `as3-interfaces` | 6 | 32.1s |  |
| 54 | `as3-loader/LoaderLoadBytesTest` | 4 | 5.5s |  |
| 55 | `as3-loader/LoaderLoadBytesTest2` | 3 | 4.8s |  |
| 56 | `as3-loader/LoaderTest` | 9 | 32.6s |  |
| 57 | `as3-loader/LoaderTest2` | 7 | 19.3s |  |
| 58 | `as3-loader/bug1093712/loader` | 1 | 3.1s |  |
| 59 | `as3-loader/bug1157243/empty` | 1 | 2.9s |  |
| 60 | `as3-loader/bug1157243/invalid` | 1 | 2.8s |  |
| 61 | `as3-loader/events/loader-events` | 36 | 19.4s |  |
| 62 | `as3-loader/loaderinfo/Preloader` | 1 | 2.9s |  |
| 63 | `as3-loader/loaderinfo/loaded-content-properties` | 48 | 3.0s |  |
| 64 | `avm1/array` | 7 | 2.1s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 65 | `avm1/bitmapdata/getPixel` | 2 | 2.5s |  |
| 66 | `avm1/bitmapdata/loadBitmap` | 3 | 2.5s |  |
| 67 | `avm1/callee` | 2 | 2.5s |  |
| 68 | `avm1/depth` | 6 | 2.5s |  |
| 69 | `avm1/doactionorder/doactionorder` | 7 | 2.7s | [1](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/ACTION_QUEUE_PLAN.md) |
| 70 | `avm1/doactionorder/symbolclass` | 4 | 2.6s |  |
| 71 | `avm1/duplicateMovieClip/dontremove` | 6 | 2.6s |  |
| 72 | `avm1/duplicateMovieClip/duplicateMovieClip` | 4 | 2.6s |  |
| 73 | `avm1/duplicateMovieClip/name-coercion` | 3 | 2.1s |  |
| 74 | `avm1/duplicateMovieClip/samedepth` | 6 | 22.9s |  |
| 75 | `avm1/externalinterface` | 4 | 2.1s |  |
| 76 | `avm1/filters` | 149 | 2.6s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 77 | `avm1/haxe/flocons1` | 2 | 2.2s |  |
| 78 | `avm1/haxe/flocons2` | 3 | 2.1s |  |
| 79 | `avm1/hitarea` | 4 | 22.5s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 80 | `avm1/label` | 4 | 2.2s |  |
| 81 | `avm1/levels` | 9 | 2.8s |  |
| 82 | `avm1/loadevent` | 9 | 3.0s |  |
| 83 | `avm1/loadvariables/loadvariables` | 7 | 2.8s |  |
| 84 | `avm1/loadvariables/loadvars` | 2 | 1.6s |  |
| 85 | `avm1/lookup` | 3 | 1.6s |  |
| 86 | `avm1/mouse-transparency` | 1 | 3.0s |  |
| 87 | `avm1/moviecliploader` | 7 | 3.0s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) [3](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_SUBTREES_PLAN.md) |
| 88 | `avm1/nativeinheritance` | 6 | 2.0s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 89 | `avm1/nested-button` | 1 | 2.2s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 90 | `avm1/operations` | 13 | 3.1s |  |
| 91 | `avm1/property-paths/property-paths-6` | 6 | 3.0s |  |
| 92 | `avm1/property-paths/property-paths-7` | 7 | 2.9s |  |
| 93 | `avm1/propertycase/propertycase` | 7 | 3.0s |  |
| 94 | `avm1/propertycase/propertycase-preserving-6` | 2 | 3.1s |  |
| 95 | `avm1/propertycase/propertycase-preserving-7` | 5 | 3.0s |  |
| 96 | `avm1/rollover` | 4 | 3.3s |  |
| 97 | `avm1/scope` | 14 | 2.2s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 98 | `avm1/setinterval` | 20 | 2.2s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 99 | `avm1/settimeout` | 17 | 2.2s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 100 | `avm1/super` | 11 | 2.1s |  |
| 101 | `avm1/target` | 18 | 2.1s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 102 | `avm1/text-bind` | 0 | 28.1s |  |
| 103 | `avm1/textfield/textfield-html` | 4 | 2.1s |  |
| 104 | `avm1/textfield/textfield-text-setters` | 8 | 2.2s |  |
| 105 | `avm1/undefined/undefined-swf6` | 39 | 2.6s |  |
| 106 | `avm1/undefined/undefined-swf7` | 39 | 2.5s |  |
| 107 | `avm1/watch` | 2 | 2.5s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 108 | `avm1/xml/xmlbuild` | 1 | 2.5s |  |
| 109 | `avm1/xml/xmlload` | 4 | 2.8s |  |
| 110 | `avm1/xml/xmlstring` | 9 | 2.6s |  |
| 111 | `avm1timeline1` | 3 | 3.0s |  |
| 112 | `avm1timeline2` | 6 | 2.2s |  |
| 113 | `avm2/event-dispatching` | 5 | 3.0s |  |
| 114 | `avm2/flash/display/bitmapdata/bitmapdata-clone` | 0 | 4.7s |  |
| 115 | `avm2/flash/geom/matrix3d/Matrix3DClass` | 56 | 24.2s |  |
| 116 | `avm2/flash/geom/matrix3d/TransformBasics` | 13 | 3.1s |  |
| 117 | `avm2/flash/geom/perspectiveprojection/PerspectiveProjectionClass` | 20 | 3.0s |  |
| 118 | `avm2/flash/geom/transform/pixelBounds` | 3 | 2.9s |  |
| 119 | `bitmapbuttons` | 0 | 25.7s |  |
| 120 | `bitmapdata/draw-and-read` | 1 | 5.5s |  |
| 121 | `bitmapdata/getpixel-from-embedded` | 2 | 3.1s |  |
| 122 | `blendmode/blendmode_1` | 2 | 23.7s |  |
| 123 | `blendmode/blendmode_2` | 4 | 3.1s |  |
| 124 | `blendmode/blendmode_3` | 2 | 3.0s |  |
| 125 | `button1` | 1 | 3.1s |  |
| 126 | `button2` | 1 | 3.4s |  |
| 127 | `button3` | 1 | 22.9s |  |
| 128 | `captions` | 8 | 29.1s |  |
| 129 | `clipping` | 0 | 2.8s |  |
| 130 | `doubleAndRegister` | 2 | 27.7s |  |
| 131 | `encoding1` | 31 | 3.8s |  |
| 132 | `flash_events_Event` | 3 | 29.1s |  |
| 133 | `flash_geom_ColorTransform` | 0 | 29.1s |  |
| 134 | `flash_net_SharedObject` | 4 | 4.2s |  |
| 135 | `flash_net_URLLoader` | 7 | 30.6s |  |
| 136 | `flash_net_URLRequest` | 6 | 4.5s |  |
| 137 | `flash_net_classes` | 22 | 4.6s |  |
| 138 | `flash_utils_Timer` | 2 | 4.3s |  |
| 139 | `fscommand1` | 1 | 3.1s |  |
| 140 | `fuzz/07580c34e05cda7bd4c976c459f0a667ca3c2602110e34186bca676f311e84da` | 6 | 29.5s |  |
| 141 | `fuzz/0cde3acaa5116dac19bf73b0b76556223ad9328a367e04ec9cab733bc6765d82` | 48 | 23.9s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 142 | `fuzz/0db0a01a92ae6ad0d2805dcfbac2ddf9a9689e77cd007924adfac57b543b1ed2` | 0 | 22.2s |  |
| 143 | `fuzz/1276557624e197ee764676c0aa9cb8ee52156dc7269956ee9b3e131a6f7b6dd0` | 3 | 2.3s |  |
| 144 | `fuzz/2f4f46bf21d6cd33a751b090ad97552e8cdd8f7a606e7f0796deba04abb2e229` | 1 | 22.4s |  |
| 145 | `fuzz/33c31f96f8d026037b9024c497870471636f0c31dccb624be67775662b37b096` | 70 | 22.8s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 146 | `fuzz/356bf4ddf127739c3a1e3ea06b5cee9261dfc55a5ea4755013927647455e7c77` | 57 | 23.1s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 147 | `fuzz/42f71d860e22e456a9bd61c2d9e8c8da9536152b879a131dd7a400ff61a4a3e3` | 71 | 23.7s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 148 | `fuzz/438789f3e93da74855898cceed80e21291c6ab14cf36314a856c6f2716606a49` | 16 | 23.0s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 149 | `fuzz/4935e4aed5e63f07d9e6cc76e97d080f042b029a838630fb2b276b5da0affd26` | 7 | 23.2s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 150 | `fuzz/4949de464f5408bc3eaaa543d2e2346e01961965a6aa057dba9a6903fcf1c822` | 23 | 23.6s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 151 | `fuzz/5d828b99311b51073db245c0c3468e9f12d9cc8226ecbf00916cb725c02528cd` | 50 | 24.6s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 152 | `fuzz/65f0c0a49528b4350e0521d10c632e475a5670010f817d406246b9771a1c2121` | 67 | 23.9s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 153 | `fuzz/6f3b6cbd618b5b816edbf27e14f631aef42da1a4bcc467fb1aa2951d6c85ee48` | 0 | 23.1s |  |
| 154 | `fuzz/7318344161196391b369e91217937687ebc437e42fdcc10c4c456bde55e0db61` | 26 | 23.7s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 155 | `fuzz/81004241e3a9278ee3c26c5d7d04a3677e7a28618dd0dd2ad041a98374a280f0` | 3 | 22.8s |  |
| 156 | `fuzz/887c02ab98dbdd3ae22b2363b212dba005565738a572a2156e703dd3bf9b40af` | 31 | 23.7s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 157 | `fuzz/9cad44804736a4fbd806d349c97b81d33c3f09ed4d9278acc4ef5cfbab147f3c` | 0 | 22.4s |  |
| 158 | `fuzz/a86fee6d68f77c63cd83f33d136be2c48f0ab7ab0414a93a0b711ec2a19c6883` | 3 | 22.4s |  |
| 159 | `fuzz/ac649dcf28572cc8250759cc0f8571a4111361fb6923db34ff02901095cdc580` | 25 | 22.7s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 160 | `fuzz/ac93c8c9a3efe3e9a0421d6163158827696b5e4d0ac4fa1262f32e8c5bb7f732` | 8 | 22.7s |  |
| 161 | `fuzz/b29624af5fa348d05b0772ca3b4552c45c90f4515a1ab901e3c754688e35be1b` | 29 | 23.2s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 162 | `fuzz/b480790b84c3a62fe6fa3486d26fd23988a5acd038261c04349ad4368107e6ca` | 5 | 22.6s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 163 | `fuzz/c24e6e559fd66b092283a3bdcd925792e8dd7ca55ce1c7729d44d5b315ad8f75` | 35 | 29.2s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 164 | `fuzz/c8b8069c2ba2a93e50b8d8410ed73191c3bb39b75ba0749309f9e580e0525d69` | 6 | 28.6s |  |
| 165 | `fuzz/cf67270dbe5367af59f1bf029f413b8b7b0fb7000cbd0ee534d369087d20601b` | 37 | 29.9s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 166 | `fuzz/e152812e2cfc0971237321dfadc37e3484631c355cb2e4b86344ff90bb89c75e` | 43 | 28.9s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 167 | `fuzz/e5b0ab65b5f16ff7117db5cb636de47c5132352253497256c2abcdec7e785897` | 22 | 3.6s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 168 | `fuzz/f40458686ee60b6b4bd4fe59188ccadc6aeb4094f38536977c11e02430143052` | 19 | 28.7s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 169 | `fuzz/f5398dd73a3a38472dda7422831414d087af37bee1bb3119071526a55da8d09b` | 24 | 28.8s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 170 | `getobjectsunderpoint` | 34 | 6.0s |  |
| 171 | `gradient` | 0 | 29.3s |  |
| 172 | `gradientTransform` | 0 | 28.4s |  |
| 173 | `hardwrap` | 1 | 4.0s |  |
| 174 | `hitTestStyleChange` | 1 | 29.9s |  |
| 175 | `hittesting/hittesting` | 18 | 4.0s |  |
| 176 | `hittesting/mask-hit-test` | 1 | 4.0s |  |
| 177 | `image-loading` | 4 | 4.7s |  |
| 178 | `invalidClipDepth` | 0 | 28.8s |  |
| 179 | `local2global` | 1 | 4.5s |  |
| 180 | `localconnection` | 12 | 5.1s |  |
| 181 | `lzma` | 5 | 4.3s |  |
| 182 | `lzma_bytes` | 2 | 30.0s |  |
| 183 | `mouse/mouse_coords` | 2 | 4.6s |  |
| 184 | `mouse/start_drag` | 3 | 4.9s |  |
| 185 | `mouse/start_drag_lock` | 3 | 4.6s |  |
| 186 | `movieclip` | 9 | 4.6s |  |
| 187 | `movieinfo1` | 3 | 3.2s |  |
| 188 | `slider_component` | 4 | 12.4s |  |
| 189 | `stream1` | 9 | 4.7s |  |
| 190 | `stroke1` | 1 | 4.7s |  |
| 191 | `stylesheet` | 3 | 20.2s |  |
| 192 | `targetPath1` | 8 | 2.0s |  |
| 193 | `timeline/Timeline3` | 5 | 19.3s |  |
| 194 | `timeline/Timeline4` | 5 | 18.8s |  |
| 195 | `timeline/Timeline8` | 5 | 3.1s |  |
| 196 | `timeline/Timeline9` | 11 | 3.1s |  |
| 197 | `timeline/events/timeline_events_fp10` | 67 | 3.3s |  |
| 198 | `timeline/events/timeline_events_fp9` | 48 | 27.4s |  |
| 199 | `timeline/nav/blendMode` | 8 | 4.2s |  |
| 200 | `timeline/nav/cacheAsBitmap` | 8 | 3.8s |  |
| 201 | `timeline/nav/clipDepth` | 8 | 4.2s |  |
| 202 | `timeline/nav/colorTransform` | 8 | 4.0s |  |
| 203 | `timeline/nav/filters` | 8 | 4.2s |  |
| 204 | `timeline/nav/matrix` | 8 | 4.3s |  |
| 205 | `timeline/nav/morphShape` | 4 | 24.4s |  |
| 206 | `timeline/nav/name` | 8 | 24.0s |  |
| 207 | `timeline/nav/ratio` | 4 | 3.1s |  |
| 208 | `timeline/nav/ratio2` | 4 | 3.0s |  |
| 209 | `timeline/nav/ratio3` | 4 | 1.5s |  |
| 210 | `timeline/nav/shape` | 4 | 3.1s |  |
| 211 | `timeline/scene/EncodedU32` | 1 | 24.4s |  |
| 212 | `timeline/scene/Scene_1_MainTimeline` | 70 | 26.2s |  |
| 213 | `timeline/scene/Scene_2_MovieClipTimeline` | 70 | 4.1s |  |
| 214 | `timeline/scene/Scene_3_GotoAndStop_LabelScene` | 15 | 4.2s |  |
| 215 | `timeline/scene/Scene_4_GotoAndStop_FrameScene` | 15 | 4.2s |  |
| 216 | `timeline/scene/Scene_5_GotoAndPlay_LabelScene` | 15 | 3.9s |  |
| 217 | `timeline/scene/Scene_6_GotoAndPlay_FrameScene` | 40 | 4.1s |  |
| 218 | `timeline/scene/Scene_7_NextPrevScene` | 7 | 25.6s |  |
| 219 | `timeline/timeline_as2_1` | 3 | 19.3s | [1](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/ACTION_QUEUE_PLAN.md) |
| 220 | `timeline/timeline_as2_2` | 3 | 2.2s |  |
| 221 | `timeline/timeline_as2_3` | 3 | 20.4s |  |
| 222 | `timeline/timeline_as2_4` | 2 | 19.6s |  |
| 223 | `timeline/timeline_as2_5` | 4 | 5.9s | [1](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/ACTION_QUEUE_PLAN.md) |
| 224 | `timeline/timeline_loop` | 7 | 22.7s |  |
| 225 | `timeline/timeline_name_0` | 13 | 21.7s |  |

## Ruffle-Matched Tests

**3 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `avm1movie` | 12 | 12 | 25.3s |  |
| 2 | `flash_text_TextField` | 4 | 8 | 31.2s |  |
| 3 | `flash_text_TextField2` | 9 | 9 | 8.7s |  |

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
| | *(tests not in any document)* | 195 | 191 | 4 |
