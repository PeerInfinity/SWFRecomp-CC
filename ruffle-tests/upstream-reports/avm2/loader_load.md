# `avm2/loader_load`

- **Upstream test:** [`tests/tests/swfs/avm2/loader_load`](https://github.com/ruffle-rs/ruffle/tree/master/tests/tests/swfs/avm2/loader_load) in `ruffle-rs/ruffle`
- **Kind:** nondeterministic (not reproducible)
- **Marked known_failure by Ruffle:** no
- **Player:** Flash Player 32 debug projector, version 32,0,0,465 (Linux `flashplayerdebugger`; Windows `flashplayer_32_sa_debug.exe` where a Windows run is named)
- **Date:** 2026-11-26 (for-in fixture), re-run 2026-11-28 (Flash Player 32 audit of the policy docs)
- **SWFRecomp-CC handling:** accepted diff (`ruffle-tests/policy/ACCEPTED_DIFFS.md` Category 12); listed in `ruffle-tests/tests/swfs/avm2/ignored_tests.txt`.

## Finding

The golden is **not reproducible in Flash** (affected lines: 2 of 128). Line 81 (`trace(request.data)`) and the matching navigator `Body:` line print `URLVariables.toString()` for a bag built by `vars.aaa = ...; vars.cccc = ...`; the golden has `cccc=true&aaa=bbb`. Separately, the golden's `Navigator::fetch:` blocks are output of Ruffle's test harness navigator; FP32 prints `Error #2044: Unhandled IOErrorEvent:. text=Error #2035: URL Not Found.` in their place, so those blocks cannot be checked against Flash at all.

FP32's `for-in` order over dynamic properties is hash-scattered and changes between runs of the same SWF. An AS3 fixture enumerating Object, URLVariables and decoded URLVariables over 7 key sets, run twice in FP32, reordered 4 of the 7 key sets between the runs (`aaa,cccc` came out `cccc,aaa` in run 1 and `aaa,cccc` in run 2): `forin_order`: [flash.r1.txt](../../policy/captures/reports/forin_order/flash.r1.txt) · [flash.r2.txt](../../policy/captures/reports/forin_order/flash.r2.txt) · [Test.as](../../policy/captures/reports/forin_order/Test.as) · [test.toml](../../policy/captures/reports/forin_order/test.toml) ([original](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session29-fanout-reports/w1-local-oracles/w1-disposition-audit/forin_order/)). So the golden records one order (Ruffle's own `DynamicMap` bucket order, since Ruffle passes this test), and no deterministic player matches FP32 in general. Ruffle's `avm2/url_vars` test already sorts the joined string for this reason; doing the same here would make the test portable.

- **Ruffle's golden:** [`output.txt`](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/avm2/loader_load/output.txt)
- **FP32 capture (one run):** [`avm2_loader_load.txt`](../../policy/captures/b1/avm2_loader_load.txt). Captured without a server at `http://localhost:8000`, so the request lines end in Error #2035.
- **Diff:** +7 / −62 lines (golden 128 lines, FP32 73 lines).

```diff
--- a/output.txt (Ruffle golden)
+++ b/avm2_loader_load.txt (FP32, one run)
@@ -10,18 +10,7 @@
 
 // loader.load(request)
 undefined
-Navigator::fetch:
-  URL: http://localhost:8000
-  Method: POST
-  Headers:
-MyHeader1: MyDuplicateVal
-MyHeader2: MyVal2
-MyHeader3: MyVal3
-MyHeader4: MyVal4
-ANewHeader: MyVal4
-SomeHeader: MyVal4
-  Mime-Type: application/x-www-form-urlencoded
-  Body: foo
+Error #2044: Unhandled IOErrorEvent:. text=Error #2035: URL Not Found.
 
 Test 1
 // request.url
@@ -35,18 +24,7 @@
 
 // loader.load(request)
 undefined
-Navigator::fetch:
-  URL: http://localhost:8000
-  Method: POST
-  Headers:
-MyHeader1: MyDuplicateVal
-MyHeader2: MyVal2
-MyHeader3: MyVal3
-MyHeader4: MyVal4
-ANewHeader: MyVal4
-SomeHeader: MyVal4
-  Mime-Type: application/x-www-form-urlencoded
-  Body: baz
+Error #2044: Unhandled IOErrorEvent:. text=Error #2035: URL Not Found.
 
 Test 2
 // request.url
@@ -60,18 +38,7 @@
 
 // loader.load(request)
 undefined
-Navigator::fetch:
-  URL: http://localhost:8000
-  Method: POST
-  Headers:
-MyHeader1: MyDuplicateVal
-MyHeader2: MyVal2
-MyHeader3: MyVal3
-MyHeader4: MyVal4
-ANewHeader: MyVal4
-SomeHeader: MyVal4
-  Mime-Type: application/x-www-form-urlencoded
-  Body: foo=bar
+Error #2044: Unhandled IOErrorEvent:. text=Error #2035: URL Not Found.
 
 Test 3
 // request.url
@@ -85,18 +52,7 @@
 
 // loader.load(request)
 undefined
-Navigator::fetch:
-  URL: http://localhost:8000
-  Method: POST
-  Headers:
-MyHeader1: MyDuplicateVal
-MyHeader2: MyVal2
-MyHeader3: MyVal3
-MyHeader4: MyVal4
-ANewHeader: MyVal4
-SomeHeader: MyVal4
-  Mime-Type: application/x-www-form-urlencoded
-  Body: cccc=true&aaa=bbb
+Error #2044: Unhandled IOErrorEvent:. text=Error #2035: URL Not Found.
 
 Test 4
 // request.url
@@ -110,19 +66,8 @@
 
 // loader.load(request)
 undefined
-Navigator::fetch:
-  URL: http://localhost:8000
-  Method: POST
-  Headers:
-MyHeader1: MyDuplicateVal
-MyHeader2: MyVal2
-MyHeader3: MyVal3
-MyHeader4: MyVal4
-ANewHeader: MyVal4
-SomeHeader: MyVal4
-  Mime-Type: application/x-www-form-urlencoded
-  Body: a=b
+Error #2044: Unhandled IOErrorEvent:. text=Error #2035: URL Not Found.
 
 Test 5
-TypeError: Error #1034: Type Coercion failed: cannot convert Object@00000000000 to flash.net.URLRequest.
-	at Test/onFrame()
+TypeError: Error #1034: Type Coercion failed: cannot convert Object@11ad6128f341 to flash.net.URLRequest.
+	at Test/onFrame()[Z:\tests\tests\swfs\avm2\loader_load\Test.as:63]
```

## Capture method

`tools/flash-oracle/run_trace.py <test_dir>`: direct mode (the SWF itself is the projector's movie, window pinned to the stage size), `flashlog.txt` taken as written, `mm.cfg` as in Ruffle's `tests/src/flashplayer/` (`TraceOutputFileEnable=1`; `ErrorReportingEnable=1` only for `log_warnings` tests), `LC_ALL=C`.

_Generated by `scripts/generate_upstream_reports.py`. Nothing has been filed at `ruffle-rs/ruffle`._
