# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-25 00:48 UTC

**Git SHA**: `ac363c83e4`

**Run Duration**: 46m 6s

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
| 1 | `3_joystick` | 4 | 31.9s |  |
| 2 | `MaskTest` | 0 | 30.0s |  |
| 3 | `MaskTest-2` | 0 | 30.4s |  |
| 4 | `MaskTest-3` | 4 | 30.8s |  |
| 5 | `ZeroClipboardTest` | 3 | 30.7s |  |
| 6 | `acid/acid` | 1 | 32.0s |  |
| 7 | `acid/acid-big` | 0 | 48.1s |  |
| 8 | `acid/acid-bitmap-draw_quality_high` | 0 | 31.1s |  |
| 9 | `acid/acid-bitmap-draw_quality_low` | 0 | 26.5s |  |
| 10 | `acid/acid-bitmap-fill` | 0 | 24.8s |  |
| 11 | `acid/acid-bitmap-fill-2` | 0 | 2.9s |  |
| 12 | `acid/acid-bitmapData-copyPixels` | 0 | 24.5s |  |
| 13 | `acid/acid-bitmapData-draw` | 0 | 2.5s |  |
| 14 | `acid/acid-bitmaps` | 0 | 25.2s |  |
| 15 | `acid/acid-blend` | 0 | 41.4s |  |
| 16 | `acid/acid-blend-2` | 0 | 43.2s |  |
| 17 | `acid/acid-chars` | 0 | 1.3s |  |
| 18 | `acid/acid-child` | 0 | 23.1s |  |
| 19 | `acid/acid-clip` | 0 | 1.4s |  |
| 20 | `acid/acid-clip-2` | 0 | 1.3s |  |
| 21 | `acid/acid-clip-3` | 0 | 2.8s |  |
| 22 | `acid/acid-color` | 0 | 27.6s |  |
| 23 | `acid/acid-color-0` | 0 | 24.3s |  |
| 24 | `acid/acid-color-2` | 0 | 1.3s |  |
| 25 | `acid/acid-filter` | 2 | 2.5s |  |
| 26 | `acid/acid-filter-2` | 0 | 1.3s |  |
| 27 | `acid/acid-gc` | 0 | 1.5s |  |
| 28 | `acid/acid-gradient` | 0 | 1.4s |  |
| 29 | `acid/acid-gradient-0` | 0 | 26.8s |  |
| 30 | `acid/acid-gradient-1` | 0 | 1.3s |  |
| 31 | `acid/acid-gradient-2` | 0 | 1.3s |  |
| 32 | `acid/acid-image` | 0 | 32.3s |  |
| 33 | `acid/acid-large` | 0 | 70.0s |  |
| 34 | `acid/acid-mask` | 0 | 2.4s |  |
| 35 | `acid/acid-morph` | 6 | 22.9s |  |
| 36 | `acid/acid-scale` | 0 | 1.0s |  |
| 37 | `acid/acid-shapes` | 120 | 23.4s |  |
| 38 | `acid/acid-shapes-testing` | 120 | 22.9s |  |
| 39 | `acid/acid-small` | 0 | 1.2s |  |
| 40 | `acid/acid-stroke-0` | 0 | 22.6s |  |
| 41 | `acid/acid-text` | 0 | 1.1s |  |
| 42 | `acid/acid-text-2` | 1 | 2.0s |  |
| 43 | `acid/acid-text-3` | 0 | 1.0s |  |
| 44 | `acid/acid-text-4` | 0 | 20.0s |  |
| 45 | `acid/acid-text-5` | 0 | 20.9s |  |
| 46 | `acid/acid-text-6` | 0 | 19.7s |  |
| 47 | `acid/acid-text-escape` | 0 | 1.2s |  |
| 48 | `acid/acid-text-x` | 1 | 2.3s |  |
| 49 | `acid/acid-textfield` | 15 | 2.5s |  |
| 50 | `acid/acid-textfield-scroll` | 5 | 2.1s |  |
| 51 | `acid/acid-video` | 0 | 19.7s |  |
| 52 | `add` | 11 | 1.0s |  |
| 53 | `as3-interfaces` | 6 | 19.2s |  |
| 54 | `as3-loader/LoaderLoadBytesTest` | 4 | 2.6s |  |
| 55 | `as3-loader/LoaderLoadBytesTest2` | 3 | 2.4s |  |
| 56 | `as3-loader/LoaderTest` | 9 | 19.4s |  |
| 57 | `as3-loader/LoaderTest2` | 7 | 29.2s |  |
| 58 | `as3-loader/bug1093712/loader` | 1 | 3.0s |  |
| 59 | `as3-loader/bug1157243/empty` | 1 | 2.9s |  |
| 60 | `as3-loader/bug1157243/invalid` | 1 | 2.8s |  |
| 61 | `as3-loader/events/loader-events` | 36 | 29.2s |  |
| 62 | `as3-loader/loaderinfo/Preloader` | 1 | 2.8s |  |
| 63 | `as3-loader/loaderinfo/loaded-content-properties` | 48 | 3.0s |  |
| 64 | `avm1/array` | 7 | 1.5s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 65 | `avm1/bitmapdata/getPixel` | 2 | 1.2s |  |
| 66 | `avm1/bitmapdata/loadBitmap` | 3 | 1.2s |  |
| 67 | `avm1/callee` | 2 | 1.2s |  |
| 68 | `avm1/depth` | 6 | 1.3s |  |
| 69 | `avm1/doactionorder/doactionorder` | 7 | 1.4s | [1](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/ACTION_QUEUE_PLAN.md) |
| 70 | `avm1/doactionorder/symbolclass` | 4 | 1.4s |  |
| 71 | `avm1/duplicateMovieClip/dontremove` | 6 | 1.3s |  |
| 72 | `avm1/duplicateMovieClip/duplicateMovieClip` | 4 | 1.3s |  |
| 73 | `avm1/duplicateMovieClip/name-coercion` | 3 | 1.3s |  |
| 74 | `avm1/duplicateMovieClip/samedepth` | 6 | 27.4s |  |
| 75 | `avm1/externalinterface` | 4 | 1.3s |  |
| 76 | `avm1/filters` | 149 | 1.7s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 77 | `avm1/haxe/flocons1` | 2 | 1.3s |  |
| 78 | `avm1/haxe/flocons2` | 3 | 1.2s |  |
| 79 | `avm1/hitarea` | 4 | 27.4s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 80 | `avm1/label` | 4 | 1.6s |  |
| 81 | `avm1/levels` | 9 | 0.5s |  |
| 82 | `avm1/loadevent` | 9 | 0.5s |  |
| 83 | `avm1/loadvariables/loadvariables` | 7 | 0.5s |  |
| 84 | `avm1/loadvariables/loadvars` | 2 | 0.2s |  |
| 85 | `avm1/lookup` | 3 | 0.2s |  |
| 86 | `avm1/mouse-transparency` | 1 | 0.5s |  |
| 87 | `avm1/moviecliploader` | 7 | 0.5s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) [3](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_SUBTREES_PLAN.md) |
| 88 | `avm1/nativeinheritance` | 6 | 0.5s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 89 | `avm1/nested-button` | 1 | 1.0s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 90 | `avm1/operations` | 13 | 1.0s |  |
| 91 | `avm1/property-paths/property-paths-6` | 6 | 0.9s |  |
| 92 | `avm1/property-paths/property-paths-7` | 7 | 0.9s |  |
| 93 | `avm1/propertycase/propertycase` | 7 | 0.9s |  |
| 94 | `avm1/propertycase/propertycase-preserving-6` | 2 | 0.9s |  |
| 95 | `avm1/propertycase/propertycase-preserving-7` | 5 | 0.9s |  |
| 96 | `avm1/rollover` | 4 | 1.1s |  |
| 97 | `avm1/scope` | 14 | 1.6s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 98 | `avm1/setinterval` | 20 | 1.7s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 99 | `avm1/settimeout` | 17 | 1.6s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 100 | `avm1/super` | 11 | 1.6s |  |
| 101 | `avm1/target` | 18 | 1.6s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 102 | `avm1/text-bind` | 0 | 31.2s |  |
| 103 | `avm1/textfield/textfield-html` | 4 | 1.7s |  |
| 104 | `avm1/textfield/textfield-text-setters` | 8 | 1.7s |  |
| 105 | `avm1/undefined/undefined-swf6` | 39 | 1.7s |  |
| 106 | `avm1/undefined/undefined-swf7` | 39 | 1.5s |  |
| 107 | `avm1/watch` | 2 | 1.6s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 108 | `avm1/xml/xmlbuild` | 1 | 1.6s |  |
| 109 | `avm1/xml/xmlload` | 4 | 1.8s |  |
| 110 | `avm1/xml/xmlstring` | 9 | 1.4s |  |
| 111 | `avm1timeline1` | 3 | 1.7s |  |
| 112 | `avm1timeline2` | 6 | 1.6s |  |
| 113 | `avm2/event-dispatching` | 5 | 2.8s |  |
| 114 | `avm2/flash/display/bitmapdata/bitmapdata-clone` | 0 | 3.1s |  |
| 115 | `avm2/flash/geom/matrix3d/Matrix3DClass` | 56 | 29.7s |  |
| 116 | `avm2/flash/geom/matrix3d/TransformBasics` | 13 | 3.0s |  |
| 117 | `avm2/flash/geom/perspectiveprojection/PerspectiveProjectionClass` | 20 | 2.9s |  |
| 118 | `avm2/flash/geom/transform/pixelBounds` | 3 | 2.7s |  |
| 119 | `bitmapbuttons` | 0 | 31.4s |  |
| 120 | `bitmapdata/draw-and-read` | 1 | 2.6s |  |
| 121 | `bitmapdata/getpixel-from-embedded` | 2 | 2.7s |  |
| 122 | `blendmode/blendmode_1` | 2 | 29.2s |  |
| 123 | `blendmode/blendmode_2` | 4 | 2.6s |  |
| 124 | `blendmode/blendmode_3` | 2 | 2.5s |  |
| 125 | `button1` | 1 | 2.9s |  |
| 126 | `button2` | 1 | 2.8s |  |
| 127 | `button3` | 1 | 28.2s |  |
| 128 | `captions` | 8 | 22.4s |  |
| 129 | `clipping` | 0 | 0.9s |  |
| 130 | `doubleAndRegister` | 2 | 21.3s |  |
| 131 | `encoding1` | 31 | 1.8s |  |
| 132 | `flash_events_Event` | 3 | 21.8s |  |
| 133 | `flash_geom_ColorTransform` | 0 | 21.9s |  |
| 134 | `flash_net_SharedObject` | 4 | 2.0s |  |
| 135 | `flash_net_URLLoader` | 7 | 20.1s |  |
| 136 | `flash_net_URLRequest` | 6 | 2.1s |  |
| 137 | `flash_net_classes` | 22 | 2.1s |  |
| 138 | `flash_utils_Timer` | 2 | 2.0s |  |
| 139 | `fscommand1` | 1 | 1.1s |  |
| 140 | `fuzz/07580c34e05cda7bd4c976c459f0a667ca3c2602110e34186bca676f311e84da` | 6 | 19.3s |  |
| 141 | `fuzz/0cde3acaa5116dac19bf73b0b76556223ad9328a367e04ec9cab733bc6765d82` | 48 | 30.0s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 142 | `fuzz/0db0a01a92ae6ad0d2805dcfbac2ddf9a9689e77cd007924adfac57b543b1ed2` | 0 | 28.1s |  |
| 143 | `fuzz/1276557624e197ee764676c0aa9cb8ee52156dc7269956ee9b3e131a6f7b6dd0` | 3 | 1.9s |  |
| 144 | `fuzz/2f4f46bf21d6cd33a751b090ad97552e8cdd8f7a606e7f0796deba04abb2e229` | 1 | 28.0s |  |
| 145 | `fuzz/33c31f96f8d026037b9024c497870471636f0c31dccb624be67775662b37b096` | 70 | 29.3s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 146 | `fuzz/356bf4ddf127739c3a1e3ea06b5cee9261dfc55a5ea4755013927647455e7c77` | 57 | 29.5s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 147 | `fuzz/42f71d860e22e456a9bd61c2d9e8c8da9536152b879a131dd7a400ff61a4a3e3` | 71 | 29.6s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 148 | `fuzz/438789f3e93da74855898cceed80e21291c6ab14cf36314a856c6f2716606a49` | 16 | 29.4s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 149 | `fuzz/4935e4aed5e63f07d9e6cc76e97d080f042b029a838630fb2b276b5da0affd26` | 7 | 21.3s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 150 | `fuzz/4949de464f5408bc3eaaa543d2e2346e01961965a6aa057dba9a6903fcf1c822` | 23 | 20.4s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 151 | `fuzz/5d828b99311b51073db245c0c3468e9f12d9cc8226ecbf00916cb725c02528cd` | 50 | 21.1s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 152 | `fuzz/65f0c0a49528b4350e0521d10c632e475a5670010f817d406246b9771a1c2121` | 67 | 20.2s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 153 | `fuzz/6f3b6cbd618b5b816edbf27e14f631aef42da1a4bcc467fb1aa2951d6c85ee48` | 0 | 19.4s |  |
| 154 | `fuzz/7318344161196391b369e91217937687ebc437e42fdcc10c4c456bde55e0db61` | 26 | 20.4s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 155 | `fuzz/81004241e3a9278ee3c26c5d7d04a3677e7a28618dd0dd2ad041a98374a280f0` | 3 | 19.7s |  |
| 156 | `fuzz/887c02ab98dbdd3ae22b2363b212dba005565738a572a2156e703dd3bf9b40af` | 31 | 25.5s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 157 | `fuzz/9cad44804736a4fbd806d349c97b81d33c3f09ed4d9278acc4ef5cfbab147f3c` | 0 | 22.7s |  |
| 158 | `fuzz/a86fee6d68f77c63cd83f33d136be2c48f0ab7ab0414a93a0b711ec2a19c6883` | 3 | 22.9s |  |
| 159 | `fuzz/ac649dcf28572cc8250759cc0f8571a4111361fb6923db34ff02901095cdc580` | 25 | 24.1s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 160 | `fuzz/ac93c8c9a3efe3e9a0421d6163158827696b5e4d0ac4fa1262f32e8c5bb7f732` | 8 | 23.8s |  |
| 161 | `fuzz/b29624af5fa348d05b0772ca3b4552c45c90f4515a1ab901e3c754688e35be1b` | 29 | 24.1s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 162 | `fuzz/b480790b84c3a62fe6fa3486d26fd23988a5acd038261c04349ad4368107e6ca` | 5 | 23.1s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 163 | `fuzz/c24e6e559fd66b092283a3bdcd925792e8dd7ca55ce1c7729d44d5b315ad8f75` | 35 | 21.5s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 164 | `fuzz/c8b8069c2ba2a93e50b8d8410ed73191c3bb39b75ba0749309f9e580e0525d69` | 6 | 21.0s |  |
| 165 | `fuzz/cf67270dbe5367af59f1bf029f413b8b7b0fb7000cbd0ee534d369087d20601b` | 37 | 22.0s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 166 | `fuzz/e152812e2cfc0971237321dfadc37e3484631c355cb2e4b86344ff90bb89c75e` | 43 | 21.9s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 167 | `fuzz/e5b0ab65b5f16ff7117db5cb636de47c5132352253497256c2abcdec7e785897` | 22 | 1.5s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 168 | `fuzz/f40458686ee60b6b4bd4fe59188ccadc6aeb4094f38536977c11e02430143052` | 19 | 22.0s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 169 | `fuzz/f5398dd73a3a38472dda7422831414d087af37bee1bb3119071526a55da8d09b` | 24 | 22.1s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 170 | `getobjectsunderpoint` | 34 | 2.9s |  |
| 171 | `gradient` | 0 | 28.3s |  |
| 172 | `gradientTransform` | 0 | 29.0s |  |
| 173 | `hardwrap` | 1 | 2.9s |  |
| 174 | `hitTestStyleChange` | 1 | 29.3s |  |
| 175 | `hittesting/hittesting` | 18 | 2.8s |  |
| 176 | `hittesting/mask-hit-test` | 1 | 2.7s |  |
| 177 | `image-loading` | 4 | 1.8s |  |
| 178 | `invalidClipDepth` | 0 | 21.0s |  |
| 179 | `local2global` | 1 | 1.8s |  |
| 180 | `localconnection` | 12 | 2.1s |  |
| 181 | `lzma` | 5 | 1.6s |  |
| 182 | `lzma_bytes` | 2 | 21.5s |  |
| 183 | `mouse/mouse_coords` | 2 | 1.8s |  |
| 184 | `mouse/start_drag` | 3 | 3.1s |  |
| 185 | `mouse/start_drag_lock` | 3 | 2.8s |  |
| 186 | `movieclip` | 9 | 2.8s |  |
| 187 | `movieinfo1` | 3 | 1.5s |  |
| 188 | `slider_component` | 4 | 10.5s |  |
| 189 | `stream1` | 9 | 3.0s |  |
| 190 | `stroke1` | 1 | 2.9s |  |
| 191 | `stylesheet` | 3 | 28.2s |  |
| 192 | `targetPath1` | 8 | 1.3s |  |
| 193 | `timeline/Timeline3` | 5 | 28.3s |  |
| 194 | `timeline/Timeline4` | 5 | 28.1s |  |
| 195 | `timeline/Timeline8` | 5 | 2.7s |  |
| 196 | `timeline/Timeline9` | 11 | 2.7s |  |
| 197 | `timeline/events/timeline_events_fp10` | 67 | 3.1s |  |
| 198 | `timeline/events/timeline_events_fp9` | 48 | 30.8s |  |
| 199 | `timeline/nav/blendMode` | 8 | 3.1s |  |
| 200 | `timeline/nav/cacheAsBitmap` | 8 | 2.9s |  |
| 201 | `timeline/nav/clipDepth` | 8 | 3.1s |  |
| 202 | `timeline/nav/colorTransform` | 8 | 3.1s |  |
| 203 | `timeline/nav/filters` | 8 | 2.9s |  |
| 204 | `timeline/nav/matrix` | 8 | 3.1s |  |
| 205 | `timeline/nav/morphShape` | 4 | 17.7s |  |
| 206 | `timeline/nav/name` | 8 | 17.7s |  |
| 207 | `timeline/nav/ratio` | 4 | 1.8s |  |
| 208 | `timeline/nav/ratio2` | 4 | 1.7s |  |
| 209 | `timeline/nav/ratio3` | 4 | 0.4s |  |
| 210 | `timeline/nav/shape` | 4 | 1.8s |  |
| 211 | `timeline/scene/EncodedU32` | 1 | 17.9s |  |
| 212 | `timeline/scene/Scene_1_MainTimeline` | 70 | 22.5s |  |
| 213 | `timeline/scene/Scene_2_MovieClipTimeline` | 70 | 1.9s |  |
| 214 | `timeline/scene/Scene_3_GotoAndStop_LabelScene` | 15 | 1.9s |  |
| 215 | `timeline/scene/Scene_4_GotoAndStop_FrameScene` | 15 | 1.8s |  |
| 216 | `timeline/scene/Scene_5_GotoAndPlay_LabelScene` | 15 | 1.7s |  |
| 217 | `timeline/scene/Scene_6_GotoAndPlay_FrameScene` | 40 | 1.8s |  |
| 218 | `timeline/scene/Scene_7_NextPrevScene` | 7 | 22.2s |  |
| 219 | `timeline/timeline_as2_1` | 3 | 29.0s | [1](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/ACTION_QUEUE_PLAN.md) |
| 220 | `timeline/timeline_as2_2` | 3 | 1.5s |  |
| 221 | `timeline/timeline_as2_3` | 3 | 28.6s |  |
| 222 | `timeline/timeline_as2_4` | 2 | 28.4s |  |
| 223 | `timeline/timeline_as2_5` | 4 | 1.9s | [1](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/ACTION_QUEUE_PLAN.md) |
| 224 | `timeline/timeline_loop` | 7 | 30.6s |  |
| 225 | `timeline/timeline_name_0` | 13 | 30.3s |  |

## Ruffle-Matched Tests

**3 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `avm1movie` | 12 | 12 | 31.6s |  |
| 2 | `flash_text_TextField` | 4 | 8 | 20.1s |  |
| 3 | `flash_text_TextField2` | 9 | 9 | 2.2s |  |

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
