#!/usr/bin/env python3
"""replay_input.py <web dir> <test dir> <stage width> <stage height>

Play a fixture's input.json with real mouse events on a page of build_child_probe.sh
and compare its trace with output.txt. For AVM1 fixtures that trace each mouse step
("move x y", "down x y", "up x y") and their handlers indented (regression/avm1_mouse_*).

The browser's input path (swf.c, tagShowFrame) is compiled in no graded build, so
only this sees it. Headless Chrome with the software GPU: function only, never speed.
Known differences: a button's rollOut comes after a clip's rollOver, and the first
move can be lost while the page starts.
"""
import difflib, functools, http.server, json, re, sys, threading
from playwright.sync_api import sync_playwright

web, test, sw, sh = sys.argv[1], sys.argv[2], float(sys.argv[3]), float(sys.argv[4])
ARGS = ['--enable-unsafe-webgpu', '--ignore-gpu-blocklist', '--enable-unsafe-swiftshader', '--use-angle=swiftshader',
        '--no-sandbox', '--enable-features=Vulkan', '--use-vulkan=swiftshader']


class Quiet(http.server.SimpleHTTPRequestHandler):
    def log_message(self, *a):
        pass


srv = http.server.ThreadingHTTPServer(('127.0.0.1', 0), functools.partial(Quiet, directory=web))
threading.Thread(target=srv.serve_forever, daemon=True).start()
log = []
with sync_playwright() as p:
    b = p.chromium.launch(headless=True, executable_path='/usr/bin/google-chrome', args=ARGS)
    pg = b.new_page(viewport={'width': 900, 'height': 900})
    pg.on('console', lambda m: log.append(m.text))
    pg.on('pageerror', lambda e: log.append('PAGEERROR ' + str(e)[:300]))
    pg.goto(f'http://127.0.0.1:{srv.server_address[1]}/index.html', wait_until='load')
    pg.wait_for_timeout(1500)
    pg.evaluate("()=>{const e=document.getElementById('btn-run'); if(e) e.click(); else window.runSwf()}")
    pg.wait_for_timeout(9000)
    c = pg.locator('#canvas')
    c.scroll_into_view_if_needed()
    x = c.bounding_box()
    for e in json.load(open(test + '/input.json')):
        if 'pos' in e:
            pg.mouse.move(x['x'] + x['width'] * e['pos'][0] / sw + .01, x['y'] + x['height'] * e['pos'][1] / sh + .01)
        if e['type'] == 'MouseDown':
            pg.mouse.down()
        elif e['type'] == 'MouseUp':
            pg.mouse.up()
        elif e['type'] == 'Wait':
            pg.wait_for_timeout(220)
    pg.wait_for_timeout(500)
    b.close()

errors = [l for l in log if 'PAGEERROR' in l or 'abort' in l.lower()]
keep = re.compile(r'(move|down|up|  )').match
got = [l for m in log for l in m.splitlines() if keep(l)]
want = [l for l in open(test + '/output.txt').read().splitlines() if keep(l)]
d = [l for l in difflib.unified_diff(want, got, 'flash', 'browser', lineterm='', n=2)]
print(f'flash {len(want)} lines, browser {len(got)}, errors {errors[:3]}')
print('\n'.join(l[:140] for l in d) if d else 'equal')
sys.exit(1 if d or errors else 0)
