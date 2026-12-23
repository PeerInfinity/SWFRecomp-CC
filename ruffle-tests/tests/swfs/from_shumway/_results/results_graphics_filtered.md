# Ruffle Test Results (Filtered)

**Date**: 2026-12-23 21:13 UTC

**Git SHA**: `48f6ca5978`

**Run Duration**: 54m 48s

**Filtered**: 6 tests ignored out of 229 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 223 |
| Passing | **217** (97.3%) |
| Ruffle-matched | 6 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **223** (100.0%) |
| Failing | 0 |
| Total expected lines | 2409 |
| Matching lines | 2368 (98.3%) |
| Mismatched lines | 41 |

## Passing Tests

**217 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `3_joystick` | 4 | 35.9s |  |
| 2 | `MaskTest` | 0 | 33.7s |  |
| 3 | `MaskTest-2` | 0 | 34.6s |  |
| 4 | `ZeroClipboardTest` | 3 | 33.9s |  |
| 5 | `acid/acid` | 1 | 43.1s |  |
| 6 | `acid/acid-big` | 0 | 56.7s |  |
| 7 | `acid/acid-bitmap-draw_quality_high` | 0 | 36.3s |  |
| 8 | `acid/acid-bitmap-draw_quality_low` | 0 | 27.6s |  |
| 9 | `acid/acid-bitmap-fill` | 0 | 21.8s |  |
| 10 | `acid/acid-bitmap-fill-2` | 0 | 3.0s |  |
| 11 | `acid/acid-bitmapData-copyPixels` | 0 | 25.9s |  |
| 12 | `acid/acid-bitmapData-draw` | 0 | 7.4s |  |
| 13 | `acid/acid-bitmaps` | 0 | 26.1s |  |
| 14 | `acid/acid-blend` | 0 | 35.6s |  |
| 15 | `acid/acid-blend-2` | 0 | 37.5s |  |
| 16 | `acid/acid-chars` | 0 | 1.8s |  |
| 17 | `acid/acid-child` | 0 | 20.0s |  |
| 18 | `acid/acid-clip` | 0 | 1.8s |  |
| 19 | `acid/acid-clip-2` | 0 | 1.8s |  |
| 20 | `acid/acid-clip-3` | 0 | 7.7s |  |
| 21 | `acid/acid-color` | 0 | 28.0s |  |
| 22 | `acid/acid-color-0` | 0 | 21.6s |  |
| 23 | `acid/acid-color-2` | 0 | 1.7s |  |
| 24 | `acid/acid-filter` | 2 | 11.6s |  |
| 25 | `acid/acid-filter-2` | 0 | 2.7s |  |
| 26 | `acid/acid-gc` | 0 | 2.5s |  |
| 27 | `acid/acid-gradient` | 0 | 2.4s |  |
| 28 | `acid/acid-gradient-0` | 0 | 22.1s |  |
| 29 | `acid/acid-gradient-1` | 0 | 2.5s |  |
| 30 | `acid/acid-gradient-2` | 0 | 2.5s |  |
| 31 | `acid/acid-image` | 0 | 32.2s |  |
| 32 | `acid/acid-large` | 0 | 98.0s |  |
| 33 | `acid/acid-mask` | 0 | 13.6s |  |
| 34 | `acid/acid-morph` | 6 | 36.6s |  |
| 35 | `acid/acid-scale` | 0 | 3.2s |  |
| 36 | `acid/acid-shapes` | 120 | 37.0s |  |
| 37 | `acid/acid-small` | 0 | 3.5s |  |
| 38 | `acid/acid-stroke-0` | 0 | 35.8s |  |
| 39 | `acid/acid-text` | 0 | 1.8s |  |
| 40 | `acid/acid-text-2` | 1 | 2.6s |  |
| 41 | `acid/acid-text-3` | 0 | 1.7s |  |
| 42 | `acid/acid-text-4` | 0 | 25.8s |  |
| 43 | `acid/acid-text-5` | 0 | 27.6s |  |
| 44 | `acid/acid-text-6` | 0 | 21.2s |  |
| 45 | `acid/acid-text-escape` | 0 | 1.8s |  |
| 46 | `acid/acid-textfield-scroll` | 5 | 9.9s |  |
| 47 | `acid/acid-video` | 0 | 30.0s |  |
| 48 | `add` | 11 | 2.2s |  |
| 49 | `as3-interfaces` | 6 | 33.9s |  |
| 50 | `as3-loader/LoaderLoadBytesTest` | 4 | 10.3s |  |
| 51 | `as3-loader/LoaderLoadBytesTest2` | 3 | 10.1s |  |
| 52 | `as3-loader/LoaderTest2` | 7 | 35.7s |  |
| 53 | `as3-loader/bug1093712/loader` | 1 | 10.8s |  |
| 54 | `as3-loader/bug1157243/empty` | 1 | 10.6s |  |
| 55 | `as3-loader/bug1157243/invalid` | 1 | 10.5s |  |
| 56 | `as3-loader/loaderinfo/Preloader` | 1 | 10.8s |  |
| 57 | `as3-loader/loaderinfo/loaded-content-properties` | 48 | 10.9s |  |
| 58 | `avm1/array` | 7 | 2.8s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 59 | `avm1/bitmapdata/getPixel` | 2 | 1.6s |  |
| 60 | `avm1/bitmapdata/loadBitmap` | 3 | 1.6s |  |
| 61 | `avm1/callee` | 2 | 1.6s |  |
| 62 | `avm1/depth` | 6 | 1.7s |  |
| 63 | `avm1/doactionorder/doactionorder` | 7 | 1.9s | [1](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/ACTION_QUEUE_PLAN.md) |
| 64 | `avm1/doactionorder/symbolclass` | 4 | 1.8s |  |
| 65 | `avm1/duplicateMovieClip/dontremove` | 6 | 1.8s |  |
| 66 | `avm1/duplicateMovieClip/duplicateMovieClip` | 4 | 1.8s |  |
| 67 | `avm1/duplicateMovieClip/name-coercion` | 3 | 1.8s |  |
| 68 | `avm1/duplicateMovieClip/samedepth` | 6 | 17.9s |  |
| 69 | `avm1/externalinterface` | 4 | 1.7s |  |
| 70 | `avm1/filters` | 149 | 2.2s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 71 | `avm1/haxe/flocons1` | 2 | 1.8s |  |
| 72 | `avm1/haxe/flocons2` | 3 | 1.7s |  |
| 73 | `avm1/hitarea` | 4 | 17.6s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 74 | `avm1/label` | 4 | 2.0s |  |
| 75 | `avm1/levels` | 9 | 2.7s |  |
| 76 | `avm1/loadevent` | 9 | 3.0s |  |
| 77 | `avm1/loadvariables/loadvariables` | 7 | 2.7s |  |
| 78 | `avm1/loadvariables/loadvars` | 2 | 1.1s |  |
| 79 | `avm1/lookup` | 3 | 1.1s |  |
| 80 | `avm1/mouse-transparency` | 1 | 2.8s |  |
| 81 | `avm1/moviecliploader` | 7 | 2.9s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) [3](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_SUBTREES_PLAN.md) |
| 82 | `avm1/nativeinheritance` | 6 | 2.7s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 83 | `avm1/nested-button` | 1 | 2.5s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 84 | `avm1/operations` | 13 | 2.5s |  |
| 85 | `avm1/property-paths/property-paths-6` | 6 | 2.5s |  |
| 86 | `avm1/property-paths/property-paths-7` | 7 | 2.2s |  |
| 87 | `avm1/propertycase/propertycase` | 7 | 2.4s |  |
| 88 | `avm1/propertycase/propertycase-preserving-6` | 2 | 2.4s |  |
| 89 | `avm1/propertycase/propertycase-preserving-7` | 5 | 2.2s |  |
| 90 | `avm1/rollover` | 4 | 2.6s |  |
| 91 | `avm1/scope` | 14 | 1.9s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 92 | `avm1/setinterval` | 20 | 1.9s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 93 | `avm1/settimeout` | 17 | 1.9s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 94 | `avm1/super` | 11 | 1.9s |  |
| 95 | `avm1/target` | 18 | 1.9s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 96 | `avm1/text-bind` | 0 | 23.2s |  |
| 97 | `avm1/textfield/textfield-html` | 4 | 2.0s |  |
| 98 | `avm1/textfield/textfield-text-setters` | 8 | 2.4s |  |
| 99 | `avm1/undefined/undefined-swf6` | 39 | 2.3s |  |
| 100 | `avm1/undefined/undefined-swf7` | 39 | 2.0s |  |
| 101 | `avm1/watch` | 2 | 2.3s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) |
| 102 | `avm1/xml/xmlbuild` | 1 | 2.3s |  |
| 103 | `avm1/xml/xmlload` | 4 | 2.5s |  |
| 104 | `avm1/xml/xmlstring` | 9 | 2.3s |  |
| 105 | `avm1timeline1` | 3 | 2.4s |  |
| 106 | `avm1timeline2` | 6 | 1.6s |  |
| 107 | `avm2/event-dispatching` | 5 | 7.2s |  |
| 108 | `avm2/flash/display/bitmapdata/bitmapdata-clone` | 0 | 7.5s |  |
| 109 | `avm2/flash/geom/matrix3d/Matrix3DClass` | 56 | 26.1s |  |
| 110 | `avm2/flash/geom/matrix3d/TransformBasics` | 13 | 7.3s |  |
| 111 | `avm2/flash/geom/perspectiveprojection/PerspectiveProjectionClass` | 20 | 7.2s |  |
| 112 | `avm2/flash/geom/transform/pixelBounds` | 3 | 7.1s |  |
| 113 | `bitmapbuttons` | 0 | 27.3s |  |
| 114 | `bitmapdata/draw-and-read` | 1 | 13.4s |  |
| 115 | `bitmapdata/getpixel-from-embedded` | 2 | 10.2s |  |
| 116 | `blendmode/blendmode_1` | 2 | 33.4s |  |
| 117 | `blendmode/blendmode_2` | 4 | 10.2s |  |
| 118 | `blendmode/blendmode_3` | 2 | 10.1s |  |
| 119 | `button1` | 1 | 10.9s |  |
| 120 | `button2` | 1 | 10.9s |  |
| 121 | `button3` | 1 | 26.6s |  |
| 122 | `captions` | 8 | 21.4s |  |
| 123 | `clipping` | 0 | 1.8s |  |
| 124 | `doubleAndRegister` | 2 | 16.9s |  |
| 125 | `encoding1` | 31 | 6.7s |  |
| 126 | `flash_events_Event` | 3 | 22.0s |  |
| 127 | `flash_geom_ColorTransform` | 0 | 21.4s |  |
| 128 | `flash_net_URLLoader` | 7 | 26.7s |  |
| 129 | `flash_net_URLRequest` | 6 | 7.4s |  |
| 130 | `flash_net_classes` | 22 | 7.5s |  |
| 131 | `flash_utils_Timer` | 2 | 7.3s |  |
| 132 | `fscommand1` | 1 | 1.6s |  |
| 133 | `fuzz/07580c34e05cda7bd4c976c459f0a667ca3c2602110e34186bca676f311e84da` | 6 | 20.9s |  |
| 134 | `fuzz/0cde3acaa5116dac19bf73b0b76556223ad9328a367e04ec9cab733bc6765d82` | 48 | 28.1s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 135 | `fuzz/0db0a01a92ae6ad0d2805dcfbac2ddf9a9689e77cd007924adfac57b543b1ed2` | 0 | 25.5s |  |
| 136 | `fuzz/1276557624e197ee764676c0aa9cb8ee52156dc7269956ee9b3e131a6f7b6dd0` | 3 | 2.8s |  |
| 137 | `fuzz/2f4f46bf21d6cd33a751b090ad97552e8cdd8f7a606e7f0796deba04abb2e229` | 1 | 26.0s |  |
| 138 | `fuzz/33c31f96f8d026037b9024c497870471636f0c31dccb624be67775662b37b096` | 70 | 26.5s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 139 | `fuzz/356bf4ddf127739c3a1e3ea06b5cee9261dfc55a5ea4755013927647455e7c77` | 57 | 26.7s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 140 | `fuzz/42f71d860e22e456a9bd61c2d9e8c8da9536152b879a131dd7a400ff61a4a3e3` | 71 | 27.7s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 141 | `fuzz/438789f3e93da74855898cceed80e21291c6ab14cf36314a856c6f2716606a49` | 16 | 26.3s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 142 | `fuzz/4935e4aed5e63f07d9e6cc76e97d080f042b029a838630fb2b276b5da0affd26` | 7 | 20.0s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 143 | `fuzz/4949de464f5408bc3eaaa543d2e2346e01961965a6aa057dba9a6903fcf1c822` | 23 | 19.2s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 144 | `fuzz/5d828b99311b51073db245c0c3468e9f12d9cc8226ecbf00916cb725c02528cd` | 50 | 20.1s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 145 | `fuzz/65f0c0a49528b4350e0521d10c632e475a5670010f817d406246b9771a1c2121` | 67 | 19.2s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 146 | `fuzz/6f3b6cbd618b5b816edbf27e14f631aef42da1a4bcc467fb1aa2951d6c85ee48` | 0 | 19.4s |  |
| 147 | `fuzz/7318344161196391b369e91217937687ebc437e42fdcc10c4c456bde55e0db61` | 26 | 18.8s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 148 | `fuzz/81004241e3a9278ee3c26c5d7d04a3677e7a28618dd0dd2ad041a98374a280f0` | 3 | 18.2s |  |
| 149 | `fuzz/887c02ab98dbdd3ae22b2363b212dba005565738a572a2156e703dd3bf9b40af` | 31 | 21.3s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 150 | `fuzz/9cad44804736a4fbd806d349c97b81d33c3f09ed4d9278acc4ef5cfbab147f3c` | 0 | 20.4s |  |
| 151 | `fuzz/a86fee6d68f77c63cd83f33d136be2c48f0ab7ab0414a93a0b711ec2a19c6883` | 3 | 20.4s |  |
| 152 | `fuzz/ac649dcf28572cc8250759cc0f8571a4111361fb6923db34ff02901095cdc580` | 25 | 20.2s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 153 | `fuzz/ac93c8c9a3efe3e9a0421d6163158827696b5e4d0ac4fa1262f32e8c5bb7f732` | 8 | 20.2s |  |
| 154 | `fuzz/b29624af5fa348d05b0772ca3b4552c45c90f4515a1ab901e3c754688e35be1b` | 29 | 20.5s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 155 | `fuzz/b480790b84c3a62fe6fa3486d26fd23988a5acd038261c04349ad4368107e6ca` | 5 | 19.2s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 156 | `fuzz/c24e6e559fd66b092283a3bdcd925792e8dd7ca55ce1c7729d44d5b315ad8f75` | 35 | 22.7s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 157 | `fuzz/c8b8069c2ba2a93e50b8d8410ed73191c3bb39b75ba0749309f9e580e0525d69` | 6 | 22.4s |  |
| 158 | `fuzz/cf67270dbe5367af59f1bf029f413b8b7b0fb7000cbd0ee534d369087d20601b` | 37 | 23.4s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 159 | `fuzz/e152812e2cfc0971237321dfadc37e3484631c355cb2e4b86344ff90bb89c75e` | 43 | 22.8s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 160 | `fuzz/e5b0ab65b5f16ff7117db5cb636de47c5132352253497256c2abcdec7e785897` | 22 | 2.4s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 161 | `fuzz/f40458686ee60b6b4bd4fe59188ccadc6aeb4094f38536977c11e02430143052` | 19 | 22.6s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 162 | `fuzz/f5398dd73a3a38472dda7422831414d087af37bee1bb3119071526a55da8d09b` | 24 | 22.8s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) |
| 163 | `gradient` | 0 | 22.2s |  |
| 164 | `gradientTransform` | 0 | 21.9s |  |
| 165 | `hardwrap` | 1 | 8.9s |  |
| 166 | `hitTestStyleChange` | 1 | 28.0s |  |
| 167 | `hittesting/hittesting` | 18 | 8.6s |  |
| 168 | `hittesting/mask-hit-test` | 1 | 3.9s |  |
| 169 | `image-loading` | 4 | 8.4s |  |
| 170 | `invalidClipDepth` | 0 | 21.1s |  |
| 171 | `local2global` | 1 | 8.2s |  |
| 172 | `localconnection` | 12 | 9.3s |  |
| 173 | `lzma` | 5 | 8.2s |  |
| 174 | `lzma_bytes` | 2 | 27.1s |  |
| 175 | `mouse/mouse_coords` | 2 | 8.6s |  |
| 176 | `mouse/start_drag` | 3 | 26.1s |  |
| 177 | `mouse/start_drag_lock` | 3 | 7.3s |  |
| 178 | `movieclip` | 9 | 7.3s |  |
| 179 | `movieinfo1` | 3 | 1.7s |  |
| 180 | `slider_component` | 4 | 13.0s |  |
| 181 | `stream1` | 9 | 7.4s |  |
| 182 | `stroke1` | 1 | 7.3s |  |
| 183 | `stylesheet` | 3 | 27.5s |  |
| 184 | `targetPath1` | 8 | 1.8s |  |
| 185 | `timeline/Timeline3` | 5 | 28.4s |  |
| 186 | `timeline/Timeline4` | 5 | 27.6s |  |
| 187 | `timeline/Timeline8` | 5 | 7.7s |  |
| 188 | `timeline/Timeline9` | 11 | 7.6s |  |
| 189 | `timeline/events/timeline_events_fp10` | 67 | 8.0s |  |
| 190 | `timeline/events/timeline_events_fp9` | 48 | 25.5s |  |
| 191 | `timeline/nav/blendMode` | 8 | 7.2s |  |
| 192 | `timeline/nav/cacheAsBitmap` | 8 | 7.1s |  |
| 193 | `timeline/nav/clipDepth` | 8 | 7.2s |  |
| 194 | `timeline/nav/colorTransform` | 8 | 7.2s |  |
| 195 | `timeline/nav/filters` | 8 | 7.2s |  |
| 196 | `timeline/nav/matrix` | 8 | 7.2s |  |
| 197 | `timeline/nav/morphShape` | 4 | 22.8s |  |
| 198 | `timeline/nav/name` | 8 | 22.6s |  |
| 199 | `timeline/nav/ratio` | 4 | 7.0s |  |
| 200 | `timeline/nav/ratio2` | 4 | 6.9s |  |
| 201 | `timeline/nav/ratio3` | 4 | 1.1s |  |
| 202 | `timeline/nav/shape` | 4 | 6.9s |  |
| 203 | `timeline/scene/EncodedU32` | 1 | 22.7s |  |
| 204 | `timeline/scene/Scene_1_MainTimeline` | 70 | 26.8s |  |
| 205 | `timeline/scene/Scene_2_MovieClipTimeline` | 70 | 7.8s |  |
| 206 | `timeline/scene/Scene_3_GotoAndStop_LabelScene` | 15 | 7.7s |  |
| 207 | `timeline/scene/Scene_4_GotoAndStop_FrameScene` | 15 | 7.6s |  |
| 208 | `timeline/scene/Scene_5_GotoAndPlay_LabelScene` | 15 | 7.3s |  |
| 209 | `timeline/scene/Scene_6_GotoAndPlay_FrameScene` | 40 | 7.6s |  |
| 210 | `timeline/scene/Scene_7_NextPrevScene` | 7 | 25.4s |  |
| 211 | `timeline/timeline_as2_1` | 3 | 23.0s | [1](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/ACTION_QUEUE_PLAN.md) |
| 212 | `timeline/timeline_as2_2` | 3 | 2.3s |  |
| 213 | `timeline/timeline_as2_3` | 3 | 23.3s |  |
| 214 | `timeline/timeline_as2_4` | 2 | 23.6s |  |
| 215 | `timeline/timeline_as2_5` | 4 | 6.9s | [1](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/ACTION_QUEUE_PLAN.md) |
| 216 | `timeline/timeline_loop` | 7 | 32.8s |  |
| 217 | `timeline/timeline_name_0` | 13 | 30.3s |  |

## Ruffle-Matched Tests

**6 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `acid/acid-shapes-testing` | 12 | 12 | 37.3s |  |
| 2 | `acid/acid-text-x` | 1 | 1 | 7.4s |  |
| 3 | `acid/acid-textfield` | 6 | 7 | 10.5s |  |
| 4 | `as3-loader/LoaderTest` | 2 | 2 | 33.4s |  |
| 5 | `as3-loader/events/loader-events` | 20 | 28 | 36.2s |  |
| 6 | `flash_text_TextField` | 5 | 8 | 27.0s |  |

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

**0 tests** with output mismatch, sorted by match rate (best first)

No output mismatches.

## Investigation Documents

| # | Document | Tests | Passing | Failing |
|---|----------|-------|---------|---------|
| 1 | [ACTION_QUEUE_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/ACTION_QUEUE_PLAN.md) | 3 | 3 | 0 |
| 2 | [SHUMWAY_AVM1_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_PLAN.md) | 11 | 11 | 0 |
| 3 | [SHUMWAY_AVM1_SUBTREES_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_AVM1_SUBTREES_PLAN.md) | 1 | 1 | 0 |
| 4 | [SHUMWAY_FUZZ_TIMELINE_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/from_shumway/_investigation/complete/SHUMWAY_FUZZ_TIMELINE_PLAN.md) | 20 | 20 | 0 |
| | *(tests not in any document)* | 189 | 183 | 6 |
