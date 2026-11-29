// p5 (2026-11-29): Drawing-API hitTest(x, y, true) near and on edges: sub-twip offsets,
// diagonal edges, a curve apex, and a pending (no endFill) fill.
// Build: mtasc -cp <mtasc std> -main -header 800:300:30 Test.as -swf test.swf -version 8
class Test {
  static var n = 0;
  static function t(label, c, x, y) {
    trace(label + " (" + x + "," + y + ") shape=" + c.hitTest(x, y, true));
  }
  static function circle(m, cx, cy, r) {
    var k = Math.tan(Math.PI / 8) * r, s = Math.sin(Math.PI / 4) * r;
    m.moveTo(cx + r, cy);
    m.curveTo(cx + r, cy + k, cx + s, cy + s); m.curveTo(cx + k, cy + r, cx, cy + r);
    m.curveTo(cx - k, cy + r, cx - s, cy + s); m.curveTo(cx - r, cy + k, cx - r, cy);
    m.curveTo(cx - r, cy - k, cx - s, cy - s); m.curveTo(cx - k, cy - r, cx, cy - r);
    m.curveTo(cx + k, cy - r, cx + s, cy - s); m.curveTo(cx + r, cy - k, cx + r, cy);
  }
  static function sqTests(lbl, q, y0, y1) {
    var ym = (y0 + y1) / 2;
    trace("-- " + lbl + " x[100,200] y[" + y0 + "," + y1 + "]");
    var xs = [99.99, 100, 100.01, 100.02, 100.025, 100.03, 100.04, 100.05,
              199.95, 199.96, 199.97, 199.975, 199.98, 199.99, 200, 200.01, 200.02, 200.025, 200.03, 200.04];
    for (var i = 0; i < xs.length; i++) Test.t("x", q, xs[i], ym);
    var ys = [y0 - 0.03, y0 - 0.025, y0 - 0.02, y0 - 0.01, y0, y0 + 0.01, y0 + 0.02, y0 + 0.025,
              y1 - 0.025, y1 - 0.02, y1 - 0.01, y1, y1 + 0.01, y1 + 0.02, y1 + 0.025, y1 + 0.03];
    for (var j = 0; j < ys.length; j++) Test.t("y", q, 150, ys[j]);
  }
  static function main() {
    // pending fills (no endFill), tested in the frame they are drawn
    var pq = _root.createEmptyMovieClip("pq", 10);
    pq.beginFill(0x00FF00); pq.moveTo(100, 140); pq.lineTo(200, 140); pq.lineTo(200, 190);
    pq.lineTo(100, 190); pq.lineTo(100, 140);
    var pt = _root.createEmptyMovieClip("pt", 11);
    pt.beginFill(0x00FF00); pt.moveTo(300, 140); pt.lineTo(350, 190); pt.lineTo(300, 190);
    pt.lineTo(300, 140);
    trace("-- pending");
    sqTests("pending square", pq, 140, 190);
    Test.t("pend diag on", pt, 325, 165); Test.t("pend diag +", pt, 325.05, 165);
    Test.t("pend diag -", pt, 324.95, 165);
    Test.t("pend tl vertex", pt, 300, 140); Test.t("pend br vertex", pt, 350, 190);

    var sq = _root.createEmptyMovieClip("sq", 1);
    sq.beginFill(0xFF0000); sq.moveTo(100, 20); sq.lineTo(200, 20); sq.lineTo(200, 120);
    sq.lineTo(100, 120); sq.lineTo(100, 20); sq.endFill();
    // diagonal edge on the RIGHT: (300,20)-(400,120), filled to its left
    var tr = _root.createEmptyMovieClip("tr", 2);
    tr.beginFill(0xFF00FF); tr.moveTo(300, 20); tr.lineTo(400, 120); tr.lineTo(300, 120);
    tr.lineTo(300, 20); tr.endFill();
    // diagonal edge on the LEFT: (550,20)-(450,120), filled to its right
    var tl = _root.createEmptyMovieClip("tl", 3);
    tl.beginFill(0xFFFF00); tl.moveTo(550, 20); tl.lineTo(550, 120); tl.lineTo(450, 120);
    tl.lineTo(550, 20); tl.endFill();
    var ci = _root.createEmptyMovieClip("ci", 4);
    ci.beginFill(0x0000FF); circle(ci, 0, 0, 50); ci.endFill();
    ci._x = 680; ci._y = 70;
    // rotated square (45 deg), same local square as sq
    var rs = _root.createEmptyMovieClip("rs", 5);
    rs.beginFill(0x00FFFF); rs.moveTo(-50, -50); rs.lineTo(50, -50); rs.lineTo(50, 50);
    rs.lineTo(-50, 50); rs.lineTo(-50, -50); rs.endFill();
    rs._x = 500; rs._y = 230; rs._rotation = 90;
    _root.onEnterFrame = function() {
      Test.n++;
      if (Test.n == 2) {
        var q = _root.sq, a = _root.tr, b = _root.tl, k = _root.ci, r = _root.rs;
        Test.sqTests("square", q, 20, 120);
        trace("-- right diagonal x = y + 280");
        Test.t("on", a, 350, 70); Test.t("on", a, 320, 40); Test.t("+0.01", a, 350.01, 70);
        Test.t("-0.01", a, 349.99, 70); Test.t("+0.025", a, 350.025, 70); Test.t("-0.025", a, 349.975, 70);
        Test.t("apex", a, 300, 20); Test.t("br", a, 400, 120);
        trace("-- left diagonal x = 570 - y");
        Test.t("on", b, 500, 70); Test.t("on", b, 530, 40); Test.t("+0.01", b, 500.01, 70);
        Test.t("-0.01", b, 499.99, 70); Test.t("+0.025", b, 500.025, 70); Test.t("-0.025", b, 499.975, 70);
        Test.t("apex", b, 550, 20); Test.t("bl", b, 450, 120);
        trace("-- circle r=50 at (680,70)");
        var cp = [[680, 19.99], [680, 20], [680, 20.01], [680, 20.025], [680, 20.05],
                  [680, 119.95], [680, 119.99], [680, 120],
                  [629.99, 70], [630, 70], [630.01, 70], [630.025, 70], [630.05, 70],
                  [729.95, 70], [729.975, 70], [729.99, 70], [730, 70], [730.01, 70]];
        for (var i = 0; i < cp.length; i++) Test.t("c", k, cp[i][0], cp[i][1]);
        trace("-- rotated 90: local x[-50,50] -> world y; centre (500,230)");
        Test.t("w left", r, 450, 230); Test.t("w right", r, 550, 230);
        Test.t("w top", r, 500, 180); Test.t("w bottom", r, 500, 280);
        delete _root.onEnterFrame;
      }
    };
  }
}
