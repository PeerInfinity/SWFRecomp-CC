# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-24 22:59 UTC

**Git SHA**: `b2dad80831`

**Run Duration**: 48m 23s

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
| 1 | `3_joystick` | 4 | 21.1s |  |
| 2 | `MaskTest` | 0 | 19.1s |  |
| 3 | `MaskTest-2` | 0 | 18.8s |  |
| 4 | `MaskTest-3` | 4 | 18.8s |  |
| 5 | `ZeroClipboardTest` | 3 | 18.6s |  |
| 6 | `acid/acid` | 1 | 23.7s |  |
| 7 | `acid/acid-big` | 0 | 33.6s |  |
| 8 | `acid/acid-bitmap-draw_quality_high` | 0 | 20.5s |  |
| 9 | `acid/acid-bitmap-draw_quality_low` | 0 | 26.5s |  |
| 10 | `acid/acid-bitmap-fill` | 0 | 25.5s |  |
| 11 | `acid/acid-bitmap-fill-2` | 0 | 4.3s |  |
| 12 | `acid/acid-bitmapData-copyPixels` | 0 | 24.5s |  |
| 13 | `acid/acid-bitmapData-draw` | 0 | 4.0s |  |
| 14 | `acid/acid-bitmaps` | 0 | 25.1s |  |
| 15 | `acid/acid-blend` | 0 | 41.8s |  |
| 16 | `acid/acid-blend-2` | 0 | 43.9s |  |
| 17 | `acid/acid-chars` | 0 | 1.9s |  |
| 18 | `acid/acid-child` | 0 | 22.3s |  |
| 19 | `acid/acid-clip` | 0 | 2.4s |  |
| 20 | `acid/acid-clip-2` | 0 | 2.3s |  |
| 21 | `acid/acid-clip-3` | 0 | 3.5s |  |
| 22 | `acid/acid-color` | 0 | 24.8s |  |
| 23 | `acid/acid-color-0` | 0 | 24.3s |  |
| 24 | `acid/acid-color-2` | 0 | 2.4s |  |
| 25 | `acid/acid-filter` | 2 | 7.8s |  |
| 26 | `acid/acid-filter-2` | 0 | 3.8s |  |
| 27 | `acid/acid-gc` | 0 | 3.2s |  |
| 28 | `acid/acid-gradient` | 0 | 2.7s |  |
| 29 | `acid/acid-gradient-0` | 0 | 29.6s |  |
| 30 | `acid/acid-gradient-1` | 0 | 2.6s |  |
| 31 | `acid/acid-gradient-2` | 0 | 2.6s |  |
| 32 | `acid/acid-image` | 0 | 35.2s |  |
| 33 | `acid/acid-large` | 0 | 72.5s |  |
| 34 | `acid/acid-mask` | 0 | 4.6s |  |
| 35 | `acid/acid-morph` | 6 | 23.2s |  |
| 36 | `acid/acid-scale` | 0 | 2.4s |  |
| 37 | `acid/acid-shapes` | 120 | 23.9s |  |
| 38 | `acid/acid-shapes-testing` | 120 | 23.1s |  |
| 39 | `acid/acid-small` | 0 | 2.7s |  |
| 40 | `acid/acid-stroke-0` | 0 | 22.8s |  |
| 41 | `acid/acid-text` | 0 | 2.1s |  |
| 42 | `acid/acid-text-2` | 1 | 3.4s |  |
| 43 | `acid/acid-text-3` | 0 | 2.0s |  |
| 44 | `acid/acid-text-4` | 0 | 20.9s |  |
| 45 | `acid/acid-text-5` | 0 | 23.1s |  |
| 46 | `acid/acid-text-6` | 0 | 21.2s |  |
| 47 | `acid/acid-text-escape` | 0 | 2.1s |  |
| 48 | `acid/acid-text-x` | 1 | 3.4s |  |
| 49 | `acid/acid-textfield` | 15 | 3.8s |  |
| 50 | `acid/acid-textfield-scroll` | 5 | 3.5s |  |
| 51 | `acid/acid-video` | 0 | 22.8s |  |
| 52 | `add` | 11 | 2.2s |  |
| 53 | `as3-interfaces` | 6 | 21.4s |  |
| 54 | `as3-loader/LoaderLoadBytesTest` | 4 | 3.8s |  |
| 55 | `as3-loader/LoaderLoadBytesTest2` | 3 | 3.1s |  |
| 56 | `as3-loader/LoaderTest` | 9 | 20.1s |  |
| 57 | `as3-loader/LoaderTest2` | 7 | 31.5s |  |
| 58 | `as3-loader/bug1093712/loader` | 1 | 4.9s |  |
| 59 | `as3-loader/bug1157243/empty` | 1 | 4.6s |  |
| 60 | `as3-loader/bug1157243/invalid` | 1 | 4.5s |  |
| 61 | `as3-loader/events/loader-events` | 36 | 31.8s |  |
| 62 | `as3-loader/loaderinfo/Preloader` | 1 | 4.7s |  |
| 63 | `as3-loader/loaderinfo/loaded-content-properties` | 48 | 4.9s |  |
| 64 | `avm1/array` | 7 | 3.3s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 65 | `avm1/bitmapdata/getPixel` | 2 | 2.5s |  |
| 66 | `avm1/bitmapdata/loadBitmap` | 3 | 2.8s |  |
| 67 | `avm1/callee` | 2 | 2.8s |  |
| 68 | `avm1/depth` | 6 | 2.6s |  |
| 69 | `avm1/doactionorder/doactionorder` | 7 | 3.1s | [1](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/ACTION_QUEUE_PLAN.md) |
| 70 | `avm1/doactionorder/symbolclass` | 4 | 3.1s |  |
| 71 | `avm1/duplicateMovieClip/dontremove` | 6 | 2.9s |  |
| 72 | `avm1/duplicateMovieClip/duplicateMovieClip` | 4 | 2.7s |  |
| 73 | `avm1/duplicateMovieClip/name-coercion` | 3 | 3.4s |  |
| 74 | `avm1/duplicateMovieClip/samedepth` | 6 | 29.8s |  |
| 75 | `avm1/externalinterface` | 4 | 3.3s |  |
| 76 | `avm1/filters` | 149 | 4.1s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 77 | `avm1/haxe/flocons1` | 2 | 3.4s |  |
| 78 | `avm1/haxe/flocons2` | 3 | 3.3s |  |
| 79 | `avm1/hitarea` | 4 | 29.8s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 80 | `avm1/label` | 4 | 3.4s |  |
| 81 | `avm1/levels` | 9 | 1.9s |  |
| 82 | `avm1/loadevent` | 9 | 2.2s |  |
| 83 | `avm1/loadvariables/loadvariables` | 7 | 2.0s |  |
| 84 | `avm1/loadvariables/loadvars` | 2 | 1.1s |  |
| 85 | `avm1/lookup` | 3 | 1.1s |  |
| 86 | `avm1/mouse-transparency` | 1 | 2.1s |  |
| 87 | `avm1/moviecliploader` | 7 | 2.1s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) [3](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_SUBTREES_PLAN.md) |
| 88 | `avm1/nativeinheritance` | 6 | 2.0s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 89 | `avm1/nested-button` | 1 | 2.1s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 90 | `avm1/operations` | 13 | 2.1s |  |
| 91 | `avm1/property-paths/property-paths-6` | 6 | 2.1s |  |
| 92 | `avm1/property-paths/property-paths-7` | 7 | 2.0s |  |
| 93 | `avm1/propertycase/propertycase` | 7 | 2.1s |  |
| 94 | `avm1/propertycase/propertycase-preserving-6` | 2 | 2.1s |  |
| 95 | `avm1/propertycase/propertycase-preserving-7` | 5 | 2.0s |  |
| 96 | `avm1/rollover` | 4 | 2.2s |  |
| 97 | `avm1/scope` | 14 | 2.2s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 98 | `avm1/setinterval` | 20 | 2.2s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 99 | `avm1/settimeout` | 17 | 2.1s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 100 | `avm1/super` | 11 | 2.1s |  |
| 101 | `avm1/target` | 18 | 2.1s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 102 | `avm1/text-bind` | 0 | 20.2s |  |
| 103 | `avm1/textfield/textfield-html` | 4 | 2.4s |  |
| 104 | `avm1/textfield/textfield-text-setters` | 8 | 2.3s |  |
| 105 | `avm1/undefined/undefined-swf6` | 39 | 2.6s |  |
| 106 | `avm1/undefined/undefined-swf7` | 39 | 2.5s |  |
| 107 | `avm1/watch` | 2 | 2.6s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 108 | `avm1/xml/xmlbuild` | 1 | 2.5s |  |
| 109 | `avm1/xml/xmlload` | 4 | 2.7s |  |
| 110 | `avm1/xml/xmlstring` | 9 | 2.5s |  |
| 111 | `avm1timeline1` | 3 | 3.2s |  |
| 112 | `avm1timeline2` | 6 | 2.4s |  |
| 113 | `avm2/event-dispatching` | 5 | 3.5s |  |
| 114 | `avm2/flash/display/bitmapdata/bitmapdata-clone` | 0 | 4.9s |  |
| 115 | `avm2/flash/geom/matrix3d/Matrix3DClass` | 56 | 22.9s |  |
| 116 | `avm2/flash/geom/matrix3d/TransformBasics` | 13 | 3.5s |  |
| 117 | `avm2/flash/geom/perspectiveprojection/PerspectiveProjectionClass` | 20 | 3.3s |  |
| 118 | `avm2/flash/geom/transform/pixelBounds` | 3 | 3.1s |  |
| 119 | `bitmapbuttons` | 0 | 24.4s |  |
| 120 | `bitmapdata/draw-and-read` | 1 | 6.5s |  |
| 121 | `bitmapdata/getpixel-from-embedded` | 2 | 4.0s |  |
| 122 | `blendmode/blendmode_1` | 2 | 25.5s |  |
| 123 | `blendmode/blendmode_2` | 4 | 4.1s |  |
| 124 | `blendmode/blendmode_3` | 2 | 3.9s |  |
| 125 | `button1` | 1 | 4.2s |  |
| 126 | `button2` | 1 | 4.5s |  |
| 127 | `button3` | 1 | 24.5s |  |
| 128 | `captions` | 8 | 26.0s |  |
| 129 | `clipping` | 0 | 2.5s |  |
| 130 | `doubleAndRegister` | 2 | 24.4s |  |
| 131 | `encoding1` | 31 | 3.4s |  |
| 132 | `flash_events_Event` | 3 | 25.7s |  |
| 133 | `flash_geom_ColorTransform` | 0 | 25.4s |  |
| 134 | `flash_net_SharedObject` | 4 | 3.6s |  |
| 135 | `flash_net_URLLoader` | 7 | 23.5s |  |
| 136 | `flash_net_URLRequest` | 6 | 3.0s |  |
| 137 | `flash_net_classes` | 22 | 3.1s |  |
| 138 | `flash_utils_Timer` | 2 | 2.9s |  |
| 139 | `fscommand1` | 1 | 2.1s |  |
| 140 | `fuzz/07580c34e05cda7bd4c976c459f0a667ca3c2602110e34186bca676f311e84da` | 6 | 22.9s |  |
| 141 | `fuzz/0cde3acaa5116dac19bf73b0b76556223ad9328a367e04ec9cab733bc6765d82` | 48 | 25.6s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 142 | `fuzz/0db0a01a92ae6ad0d2805dcfbac2ddf9a9689e77cd007924adfac57b543b1ed2` | 0 | 24.1s |  |
| 143 | `fuzz/1276557624e197ee764676c0aa9cb8ee52156dc7269956ee9b3e131a6f7b6dd0` | 3 | 3.1s |  |
| 144 | `fuzz/2f4f46bf21d6cd33a751b090ad97552e8cdd8f7a606e7f0796deba04abb2e229` | 1 | 23.7s |  |
| 145 | `fuzz/33c31f96f8d026037b9024c497870471636f0c31dccb624be67775662b37b096` | 70 | 24.5s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 146 | `fuzz/356bf4ddf127739c3a1e3ea06b5cee9261dfc55a5ea4755013927647455e7c77` | 57 | 24.5s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 147 | `fuzz/42f71d860e22e456a9bd61c2d9e8c8da9536152b879a131dd7a400ff61a4a3e3` | 71 | 25.1s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 148 | `fuzz/438789f3e93da74855898cceed80e21291c6ab14cf36314a856c6f2716606a49` | 16 | 23.8s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 149 | `fuzz/4935e4aed5e63f07d9e6cc76e97d080f042b029a838630fb2b276b5da0affd26` | 7 | 23.0s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 150 | `fuzz/4949de464f5408bc3eaaa543d2e2346e01961965a6aa057dba9a6903fcf1c822` | 23 | 22.8s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 151 | `fuzz/5d828b99311b51073db245c0c3468e9f12d9cc8226ecbf00916cb725c02528cd` | 50 | 23.6s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 152 | `fuzz/65f0c0a49528b4350e0521d10c632e475a5670010f817d406246b9771a1c2121` | 67 | 23.0s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 153 | `fuzz/6f3b6cbd618b5b816edbf27e14f631aef42da1a4bcc467fb1aa2951d6c85ee48` | 0 | 22.4s |  |
| 154 | `fuzz/7318344161196391b369e91217937687ebc437e42fdcc10c4c456bde55e0db61` | 26 | 22.8s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 155 | `fuzz/81004241e3a9278ee3c26c5d7d04a3677e7a28618dd0dd2ad041a98374a280f0` | 3 | 22.4s |  |
| 156 | `fuzz/887c02ab98dbdd3ae22b2363b212dba005565738a572a2156e703dd3bf9b40af` | 31 | 19.6s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 157 | `fuzz/9cad44804736a4fbd806d349c97b81d33c3f09ed4d9278acc4ef5cfbab147f3c` | 0 | 18.8s |  |
| 158 | `fuzz/a86fee6d68f77c63cd83f33d136be2c48f0ab7ab0414a93a0b711ec2a19c6883` | 3 | 18.6s |  |
| 159 | `fuzz/ac649dcf28572cc8250759cc0f8571a4111361fb6923db34ff02901095cdc580` | 25 | 18.9s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 160 | `fuzz/ac93c8c9a3efe3e9a0421d6163158827696b5e4d0ac4fa1262f32e8c5bb7f732` | 8 | 19.0s |  |
| 161 | `fuzz/b29624af5fa348d05b0772ca3b4552c45c90f4515a1ab901e3c754688e35be1b` | 29 | 20.2s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 162 | `fuzz/b480790b84c3a62fe6fa3486d26fd23988a5acd038261c04349ad4368107e6ca` | 5 | 18.7s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 163 | `fuzz/c24e6e559fd66b092283a3bdcd925792e8dd7ca55ce1c7729d44d5b315ad8f75` | 35 | 29.5s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 164 | `fuzz/c8b8069c2ba2a93e50b8d8410ed73191c3bb39b75ba0749309f9e580e0525d69` | 6 | 30.9s |  |
| 165 | `fuzz/cf67270dbe5367af59f1bf029f413b8b7b0fb7000cbd0ee534d369087d20601b` | 37 | 32.6s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 166 | `fuzz/e152812e2cfc0971237321dfadc37e3484631c355cb2e4b86344ff90bb89c75e` | 43 | 31.5s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 167 | `fuzz/e5b0ab65b5f16ff7117db5cb636de47c5132352253497256c2abcdec7e785897` | 22 | 4.1s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 168 | `fuzz/f40458686ee60b6b4bd4fe59188ccadc6aeb4094f38536977c11e02430143052` | 19 | 29.8s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 169 | `fuzz/f5398dd73a3a38472dda7422831414d087af37bee1bb3119071526a55da8d09b` | 24 | 29.2s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 170 | `getobjectsunderpoint` | 34 | 5.7s |  |
| 171 | `gradient` | 0 | 23.6s |  |
| 172 | `gradientTransform` | 0 | 23.1s |  |
| 173 | `hardwrap` | 1 | 3.8s |  |
| 174 | `hitTestStyleChange` | 1 | 24.4s |  |
| 175 | `hittesting/hittesting` | 18 | 3.8s |  |
| 176 | `hittesting/mask-hit-test` | 1 | 3.9s |  |
| 177 | `image-loading` | 4 | 3.0s |  |
| 178 | `invalidClipDepth` | 0 | 21.4s |  |
| 179 | `local2global` | 1 | 2.9s |  |
| 180 | `localconnection` | 12 | 3.8s |  |
| 181 | `lzma` | 5 | 2.9s |  |
| 182 | `lzma_bytes` | 2 | 22.4s |  |
| 183 | `mouse/mouse_coords` | 2 | 3.0s |  |
| 184 | `mouse/start_drag` | 3 | 3.1s |  |
| 185 | `mouse/start_drag_lock` | 3 | 2.9s |  |
| 186 | `movieclip` | 9 | 2.9s |  |
| 187 | `movieinfo1` | 3 | 2.1s |  |
| 188 | `slider_component` | 4 | 8.6s |  |
| 189 | `stream1` | 9 | 3.0s |  |
| 190 | `stroke1` | 1 | 3.0s |  |
| 191 | `stylesheet` | 3 | 24.9s |  |
| 192 | `targetPath1` | 8 | 2.6s |  |
| 193 | `timeline/Timeline3` | 5 | 25.1s |  |
| 194 | `timeline/Timeline4` | 5 | 24.9s |  |
| 195 | `timeline/Timeline8` | 5 | 4.0s |  |
| 196 | `timeline/Timeline9` | 11 | 4.1s |  |
| 197 | `timeline/events/timeline_events_fp10` | 67 | 4.3s |  |
| 198 | `timeline/events/timeline_events_fp9` | 48 | 27.0s |  |
| 199 | `timeline/nav/blendMode` | 8 | 4.2s |  |
| 200 | `timeline/nav/cacheAsBitmap` | 8 | 4.1s |  |
| 201 | `timeline/nav/clipDepth` | 8 | 4.2s |  |
| 202 | `timeline/nav/colorTransform` | 8 | 4.2s |  |
| 203 | `timeline/nav/filters` | 8 | 4.0s |  |
| 204 | `timeline/nav/matrix` | 8 | 4.1s |  |
| 205 | `timeline/nav/morphShape` | 4 | 27.2s |  |
| 206 | `timeline/nav/name` | 8 | 26.6s |  |
| 207 | `timeline/nav/ratio` | 4 | 3.6s |  |
| 208 | `timeline/nav/ratio2` | 4 | 3.4s |  |
| 209 | `timeline/nav/ratio3` | 4 | 1.7s |  |
| 210 | `timeline/nav/shape` | 4 | 3.5s |  |
| 211 | `timeline/scene/EncodedU32` | 1 | 26.7s |  |
| 212 | `timeline/scene/Scene_1_MainTimeline` | 70 | 27.0s |  |
| 213 | `timeline/scene/Scene_2_MovieClipTimeline` | 70 | 4.2s |  |
| 214 | `timeline/scene/Scene_3_GotoAndStop_LabelScene` | 15 | 4.1s |  |
| 215 | `timeline/scene/Scene_4_GotoAndStop_FrameScene` | 15 | 4.0s |  |
| 216 | `timeline/scene/Scene_5_GotoAndPlay_LabelScene` | 15 | 3.9s |  |
| 217 | `timeline/scene/Scene_6_GotoAndPlay_FrameScene` | 40 | 4.1s |  |
| 218 | `timeline/scene/Scene_7_NextPrevScene` | 7 | 27.2s |  |
| 219 | `timeline/timeline_as2_1` | 3 | 29.8s | [1](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/ACTION_QUEUE_PLAN.md) |
| 220 | `timeline/timeline_as2_2` | 3 | 3.0s |  |
| 221 | `timeline/timeline_as2_3` | 3 | 29.8s |  |
| 222 | `timeline/timeline_as2_4` | 2 | 29.6s |  |
| 223 | `timeline/timeline_as2_5` | 4 | 8.6s | [1](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/ACTION_QUEUE_PLAN.md) |
| 224 | `timeline/timeline_loop` | 7 | 33.1s |  |
| 225 | `timeline/timeline_name_0` | 13 | 31.5s |  |

## Ruffle-Matched Tests

**3 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `avm1movie` | 12 | 12 | 24.8s |  |
| 2 | `flash_text_TextField` | 4 | 8 | 24.1s |  |
| 3 | `flash_text_TextField2` | 9 | 9 | 6.2s |  |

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
