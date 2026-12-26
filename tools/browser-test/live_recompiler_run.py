#!/usr/bin/env python3
"""live_recompiler_run.py — drive the in-browser recompiler page (default: the
LIVE Pages deploy) end to end: upload a SWF, wait for recompile, click
"Build & run in browser (WebGPU)", and print the run's trace lines.
  DISPLAY=:0 python3 tools/browser-test/live_recompiler_run.py SWF [PREFIX] [URL] [WAIT_S]
PREFIX filters "[host] ..." console lines (default: all host lines).
Used to verify browser-only runtime fixes after a Pages deploy (2026-11-22,
N 'play game': SWF = ruffle-tests/tests/swfs/regression/avm1_closure_base_clip_root_frame/test.swf, PREFIX "BC:").
WSL Chrome is SwiftShader: functional checks only, never perf.

Release-smoke guard (2026-12-02): --expect=FILE (e.g. the fixture's output.txt)
keeps collecting for --settle=S seconds (default 3) after the first "done"
line, then requires the PREFIX-filtered trace to equal FILE's PREFIX lines
EXACTLY, and exits 1 otherwise. A block printed twice (a handler that keeps
firing, a script run twice, a doubled sink) fails here: the old loop stopped at
the first "done" and so could show a repeating handler as a "doubled" block.

--after=MARKER (2026-12-02, R6): only host lines AFTER the first line containing
MARKER count. For a fixture whose trace has no common prefix and no "done" line
(regression/avm2_contextmenu_stub): PREFIX "", WAIT 90,
--after="[HEAP] Initialized" (the last AVM2 host banner) drops the banners.
"""
import asyncio, os, sys, time
from playwright.async_api import async_playwright

_opts = {a.split("=", 1)[0]: a.split("=", 1)[1] for a in sys.argv[1:] if a.startswith("--") and "=" in a}
_pos = [a for a in sys.argv[1:] if not a.startswith("--")]
SWF = os.path.abspath(_pos[0])
PREFIX = _pos[1] if len(_pos) > 1 else ""
URL = _pos[2] if len(_pos) > 2 else "https://peerinfinity.github.io/SWFRecomp-CC/recompiler/"
WAIT = float(_pos[3]) if len(_pos) > 3 else 600
EXPECT = _opts.get("--expect")
SETTLE = float(_opts.get("--settle", "3"))
AFTER = _opts.get("--after")
CHROME = os.environ.get("CHROME", "/usr/bin/google-chrome")
ARGS = ["--enable-unsafe-webgpu", "--ignore-gpu-blocklist", "--no-sandbox",
        "--enable-features=Vulkan,WebAssemblyJSPromiseIntegration", "--use-vulkan=swiftshader"]


async def main():
    host, errs, started = [], [], [False]
    async with async_playwright() as p:
        br = await p.chromium.launch(executable_path=CHROME, headless=False, args=ARGS)
        pg = await br.new_page()
        t0 = time.time()
        def on_console(m):
            if m.text.startswith("[host] WebGPU: "):
                return  # the renderer's notice on a slow (software) GPU, not trace
            if m.text.startswith("[host] "):
                if AFTER and not started[0]:
                    started[0] = AFTER in m.text
                    return
                host.append(m.text[7:])
            elif m.type == "error":
                errs.append(m.text[:200])
        pg.on("console", on_console)
        pg.on("pageerror", lambda e: errs.append("PAGEERROR " + str(e)[:200]))
        await pg.goto(URL, wait_until="load", timeout=60000)
        await pg.set_input_files("#fileInput", SWF)
        await pg.wait_for_selector("#runBtn:not([disabled])", state="visible", timeout=120000)
        print(f"[{time.time()-t0:6.1f}s] recompiled; clicking Build & run", flush=True)
        await pg.click("#runBtn")
        deadline = time.time() + WAIT
        while time.time() < deadline:
            await asyncio.sleep(2)
            hits = [l for l in host if PREFIX in l] if PREFIX else host
            if PREFIX and any("done" in l for l in hits):
                if EXPECT:
                    await asyncio.sleep(SETTLE)
                break
        print(f"[{time.time()-t0:6.1f}s] runStatus: " + (await pg.evaluate("document.getElementById('runStatus').innerText"))[:200])
        await br.close()
    print("=== trace ===")
    for l in ([l for l in host if PREFIX in l] if PREFIX else host):
        print(l)
    if errs:
        print("=== errors ===")
        for e in errs[:10]:
            print(e)
    if EXPECT:
        want = [l for l in open(EXPECT).read().splitlines() if PREFIX in l]
        got = [l for l in host if PREFIX in l] if PREFIX else list(host)
        if got != want:
            print(f"=== EXPECT FAIL: {len(got)} trace lines, expected {len(want)} ({EXPECT}) ===")
            sys.exit(1)
        print(f"=== EXPECT OK: {len(got)} lines match {EXPECT} ===")

asyncio.run(main())
