// node run.js [--show] <web root> [movie...]      the pages of build.sh in headless Chrome
// What the mouse, the wheel, the cursor and a finger do in a browser build. Prints one line per check
// and ends with 1 if one failed. The four movies, and the places used here: make_movies.py.
const { chromium } = require('playwright'), http = require('http'), fs = require('fs'), path = require('path');
const av = process.argv.slice(2), show = av[0] === '--show' && !!av.shift(), root = av.shift();
const movies = av.length ? av : ['avm1_input', 'avm1_wheel', 'avm2_input', 'avm2_wheel'];
const TYPES = { '.html': 'text/html', '.js': 'text/javascript', '.wasm': 'application/wasm' };
const srv = http.createServer((q, r) => {
  r.setHeader('Cross-Origin-Opener-Policy', 'same-origin');   // shared memory, for a page of docs/recompiler
  r.setHeader('Cross-Origin-Embedder-Policy', 'require-corp');
  const name = q.url.split('?')[0], f = path.join(root, name);
  if (name === '/two.html') {
    const m = new URLSearchParams(q.url.split('?')[1]).get('movie');
    r.writeHead(200, { 'content-type': 'text/html' });
    return r.end(['a', 'b'].map((n, i) => `<iframe name=${n} src="/${m}/index.html" style="position:absolute;border:0;top:0;left:${i * 420}px;width:400px;height:300px"></iframe>`).join(''));
  }
  if (!fs.existsSync(f)) { r.writeHead(404); return r.end(); }
  r.writeHead(200, { 'content-type': TYPES[path.extname(f)] || 'application/octet-stream' }); fs.createReadStream(f).pipe(r);
});
let bad = 0;
const KNOB = [40, 40], OFF = [100, 40], NOHAND = [160, 40], HAND = [220, 40], LINES = [60, 115], LABEL = [160, 115], PLAIN = [230, 115], EMPTY = [150, 180];
const AT = [50, 60];   // the canvas on the page

// The canvas alone at AT, on a page that is 3000 px high
async function place(frame) {
  await frame.waitForFunction(() => document.getElementById('btn-run') && !document.getElementById('btn-run').disabled);
  await frame.evaluate(at => {
    const c = document.getElementById('canvas');
    document.body.appendChild(c);
    document.body.style.cssText = 'margin:0;padding:0;max-width:none;height:3000px;position:relative';
    for (const e of document.body.children) if (e !== c) e.style.display = 'none';
    c.style.cssText = `position:absolute;left:${at[0]}px;top:${at[1]}px;margin:0`;
    document.getElementById('btn-run').click();
  }, AT);
}
const until = async (f, ms = 3000) => { for (const t = Date.now(); Date.now() - t < ms;) { if (await f()) return true; await new Promise(r => setTimeout(r, 30)); } return false; };

async function open(b, movie, opt = {}, twice = false) {
  const ctx = await b.newContext({ viewport: { width: 900, height: 700 }, ...opt }), pg = await ctx.newPage(), log = [], at = AT.slice();
  await ctx.addInitScript(() => {
    if (window.name) { const l = console.log; console.log = (...x) => l(window.name + ': ' + x.join(' ')); }   // two.html
    window.addEventListener('mouseup', e => { if (window.lose) e.stopImmediatePropagation(); }, true);
  });
  pg.on('console', m => log.push(...m.text().split('\n').filter(l => /^(?:[ab]: )?(ready|press|release|down|up|knob|wheel|scroll)/.test(l))));
  pg.on('pageerror', e => log.push('PAGEERROR ' + e.message));
  await pg.goto(`http://127.0.0.1:${srv.address().port}${twice ? `/two.html?movie=${movie}` : `/${movie}/index.html`}`);
  for (const f of twice ? pg.frames().slice(1) : [pg.mainFrame()]) await place(f);
  if (!await until(() => log.filter(l => l.endsWith('ready')).length > (twice ? 1 : 0), 60000)) throw new Error(movie + ' did not start');
  await pg.waitForTimeout(2000);   // the first frames are slow: shaders are built
  for (let i = 0; i < 2 && !twice; i++) {   // and so is the first press
    log.length = 0;
    await pg.mouse.move(at[0] + EMPTY[0], at[1] + EMPTY[1]);
    await pg.mouse.down(); await pg.mouse.up();
    await until(() => log.some(l => l.startsWith('up')));
    await pg.waitForTimeout(300);
  }
  log.length = 0;
  const s = {
    pg, log, ctx, at,
    to: (p, steps = 1) => pg.mouse.move(at[0] + p[0], at[1] + p[1], { steps }),
    tick: () => pg.waitForTimeout(twice ? 500 : 150),
    take: async () => { await s.tick(); return log.splice(0); },
    async is(what, got, want) {
      const ok = JSON.stringify(got) === JSON.stringify(want);
      if (!ok) bad++;
      console.log(`${ok ? 'ok  ' : 'FAIL'} ${movie}: ${what}${ok && !show ? '' : `\n       got  ${JSON.stringify(got)}\n       want ${JSON.stringify(want)}`}`);
    },
    // Lines from what `act` causes, waited for until there are as many as wanted, and a little longer
    async lines(what, act, want) {
      await s.tick(); log.length = 0;
      await act();
      await until(() => log.length >= want.length);
      const got = await s.take();   // the avm2 movie tells the knob's place at every release
      await s.is(what, want.some(l => l.includes('knob')) ? got : got.filter(l => !l.includes('knob')), want);
    },
  };
  return s;
}

async function run(b, movie) {
  const two = movie.startsWith('avm2'), wheel = movie.endsWith('wheel'), s = await open(b, movie), { pg } = s;
  const at = p => two ? `${p[0] - 30} ${p[1] + 20}` : p.join(',');   // the avm2 frame starts at -30,20
  const press = async p => { await s.to(p); await s.tick(); await pg.mouse.down(); await s.tick(); };
  const move = async p => { await s.to(p, 3); await s.tick(); }, up = () => pg.mouse.up();
  const downs = (p, name) => two ? [`press ${name || at(p)}`, `down ${at(p)}`] : [`down ${at(p)}`, `press ${name || at(p)}`];
  const outside = p => [`up ${at(p)}`, 'releaseOutside hand'];
  const knob = p => two ? [`knob at ${p[0] - 50}`] : [`release ${at(p)}`, `knob at ${p[0] - 20}`];

  if (!wheel) {
    // The knob, dragged. The mouse holds it by its middle: it is let go with the mouse on it.
    let from = KNOB;
    const drag = async (what, p, letGo = up, also = []) => {
      await s.lines(what, async () => { await press(from); await move(p); await letGo(); }, [...downs(from), `up ${at(p)}`, ...knob(p), ...also]);
      await s.lines(what + ': it stays', async () => { await move(EMPTY); await press(p); await up(); }, [...downs(p), `up ${at(p)}`, ...knob(p)]);
      from = p;
    };
    // A button that is held, let go beside it
    const beside = (what, p, letGo = up) =>
      s.lines(what, async () => { await press(HAND); await move(p); await letGo(); }, [...downs(HAND, 'hand'), ...outside(p)]);
    await drag('drag', [60, 60]);
    await beside('let go beside the button', EMPTY);
    await beside('let go beside the canvas', [400, 150]);
    await beside('let go outside the browser window', [150, -100]);
    await beside('blur lets go', EMPTY, async () => { await pg.evaluate(() => window.dispatchEvent(new FocusEvent('blur'))); await s.tick(); await up(); });
    await beside('a lost mouseup: the next move lets go', EMPTY, async () => {
      await pg.evaluate(() => { window.lose = true; }); await up();
      await pg.evaluate(() => { window.lose = false; }); await move([EMPTY[0] + 1, EMPTY[1]]); await move(EMPTY);
    });
    await s.lines('pressed beside the canvas, let go on it', async () => { await s.to([400, 40]); await pg.mouse.down(); await move(HAND); }, []);
    await up();
    await pg.evaluate(() => window.scrollTo(0, 40)); s.at[1] -= 40;
    await beside('scrolled page: let go beside the canvas', [400, 150]);
    await pg.evaluate(() => window.scrollTo(0, 0)); s.at[1] += 40;

    for (const [what, p, want] of [['button', HAND, 'pointer'], ['button switched off', OFF, 'default'], ['useHandCursor = false', NOHAND, 'default'],
      ['selectable field', PLAIN, 'text'], ['field with selectable = false', LABEL, 'default'], ['nothing', EMPTY, 'default']]) {
      await s.to(p); await s.tick();
      await s.is('cursor: ' + what, await pg.evaluate(() => getComputedStyle(document.getElementById('canvas')).cursor), want);
    }
  }

  // The wheel: what the movie hears, and if the page scrolls
  const turn = async (what, p, dy, times, want, scrolls, opt = {}) => {
    await s.to(p); await s.tick(); s.log.length = 0;
    if (opt.key) await pg.keyboard.down(opt.key);
    for (let i = 0; i < times; i++) await pg.mouse.wheel(0, dy);
    if (opt.key) await pg.keyboard.up(opt.key);
    await until(() => s.log.length >= want.length);
    await pg.waitForTimeout(400);
    await s.is('wheel: ' + what, [s.log.splice(0), await pg.evaluate(() => window.scrollY > 0)], [want, scrolls]);
    await pg.evaluate(() => window.scrollTo({ top: 0, behavior: 'instant' })); await s.tick();
  };
  if (wheel) {
    await turn('a notch down', EMPTY, 100, 1, ['wheel -3'], false);
    await turn('a notch up', EMPTY, -100, 1, ['wheel 3'], false);
    await turn('a touchpad, 10 x 10 pixels', EMPTY, 10, 10, ['wheel -1', 'wheel -1', 'wheel -1'], false);
    await turn('a notch over a field with more lines', LINES, 100, 1, ['wheel -3', 'scroll 4'], false);
    // (its zoom; headless Chrome scrolls instead)
    await turn('Ctrl is the browser\'s', EMPTY, 100, 1, [], true, { key: 'Control' });
  } else {
    await turn('no listener: the page scrolls', EMPTY, 100, 1, [], true);
    await turn('a field that shows all its lines: the page scrolls', PLAIN, 100, 1, [], true);
    await turn('a field with more lines', LINES, 100, 1, ['scroll 4'], false);
  }
  await s.ctx.close();
  if (wheel) return;

  // The same movie twice on one page
  const t = await open(b, movie, {}, true);
  await t.lines('two movies: held in one, let go in the other', async () => {
    await t.to(HAND); await t.tick(); await t.pg.mouse.down(); await t.tick(); await t.to([HAND[0] + 420, HAND[1]], 5); await t.tick(); await t.pg.mouse.up();
  }, [...downs(HAND, 'hand'), ...outside([HAND[0] + 420, HAND[1]])].map(l => 'a: ' + l));
  await t.lines('two movies: then the other is pressed', async () => { await t.pg.mouse.down(); await t.tick(); await t.pg.mouse.up(); },
    [...downs(HAND, 'hand'), `up ${at(HAND)}`].map(l => 'b: ' + l));
  await t.ctx.close();

  // A finger
  const f = await open(b, movie, { hasTouch: true }), cdp = await f.ctx.newCDPSession(f.pg);
  const finger = (type, p) => cdp.send('Input.dispatchTouchEvent', { type, touchPoints: p ? [{ x: f.at[0] + p[0], y: f.at[1] + p[1] }] : [] });
  const tap = p => f.pg.touchscreen.tap(f.at[0] + p[0], f.at[1] + p[1]);
  const swipe = async (p, q) => {
    await finger('touchStart', p); await f.tick();
    for (let i = 1; i <= 8; i++) { await finger('touchMove', p.map((v, k) => v + (q[k] - v) * i / 8)); await f.pg.waitForTimeout(30); }
    await f.tick(); await finger('touchEnd');
  };
  const scrolled = () => f.pg.evaluate(() => window.scrollY > 0);
  // (`auto`, as on a page that holds a movie among other things)
  await f.pg.evaluate(() => { document.getElementById('canvas').style.touchAction = 'auto'; });
  await f.lines('touch: a tap is a click', () => tap(HAND), [...downs(HAND, 'hand'), `up ${at(HAND)}`]);
  await f.lines('touch: a drag is the page\'s', () => swipe([40, 190], [40, 30]), []);
  await f.is('touch: and scrolls it', await scrolled(), true);
  await f.pg.evaluate(() => { window.scrollTo(0, 0); document.getElementById('canvas').style.touchAction = ''; });   // the game page's own rule: none
  await f.lines('touch-action: none, a tap is a click', () => tap(HAND), [...downs(HAND, 'hand'), `up ${at(HAND)}`]);
  await f.lines('touch-action: none, a drag is the movie\'s', () => swipe(KNOB, [40, 120]), [...downs(KNOB), `up ${at([40, 120])}`, ...knob([40, 120])]);
  await f.is('touch-action: none, the page stays', await scrolled(), false);
  await f.lines('touch-action: none, a drag out of the canvas', () => swipe(HAND, [400, 150]), [...downs(HAND, 'hand'), ...outside([400, 150])]);
  await f.ctx.close();
}

srv.listen(0, '127.0.0.1', async () => {
  const b = await chromium.launch({ args: ['--enable-unsafe-webgpu', '--ignore-gpu-blocklist', '--enable-unsafe-swiftshader', '--use-angle=swiftshader', '--enable-features=Vulkan', '--use-vulkan=swiftshader'] });
  for (const m of movies) {
    try { await run(b, m); } catch (e) { bad++; console.log(`FAIL ${m}: ${e.message.split('\n')[0]}`); }
  }
  await b.close();
  console.log(bad ? `${bad} FAILED` : 'all ok');
  process.exit(bad ? 1 : 0);
});
