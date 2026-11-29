// regression/avm1_hittest_drawing_edge_rule (2026-11-29): FP32's Drawing-API hitTest(x, y, true) edge model.
// The point is floored to stage twips and rounded half-to-even (SWF 8) to a whole stage pixel; the fill is
// quantized to 1/4 stage px; a point exactly on an edge counts as in on a top or right edge and out on a bottom
// or left one, in STAGE space (a rotated clip uses its world edges). Covers committed (endFill) and pending fills
// and a curve apex. output.txt is the FP32 32,0,0,465 Linux capture (tools/flash-oracle/run_trace.py).
// Probes and model: SWFRecompDocs/upstream-comparison/2026-11-hittest-shapeflag.md §8.
// Build: mtasc -cp <mtasc std> -main -header 800:300:30 HitTestEdge.as -swf test.swf -version 8
class HitTestEdge {
  static var n = 0;
  static function t(label, c, x, y) {
    trace(label + " (" + x + "," + y + ") " + c.hitTest(x, y, true));
  }
  static function rect(name, d, x0, y0, x1, y1, close) {
    var m = _root.createEmptyMovieClip(name, d);
    m.beginFill(0xFF0000); m.moveTo(x0, y0); m.lineTo(x1, y0); m.lineTo(x1, y1);
    m.lineTo(x0, y1); m.lineTo(x0, y0); if (close) m.endFill();
    return m;
  }
  static function circle(m, cx, cy, r) {
    var k = Math.tan(Math.PI / 8) * r, s = Math.sin(Math.PI / 4) * r;
    m.moveTo(cx + r, cy);
    m.curveTo(cx + r, cy + k, cx + s, cy + s); m.curveTo(cx + k, cy + r, cx, cy + r);
    m.curveTo(cx - k, cy + r, cx - s, cy + s); m.curveTo(cx - r, cy + k, cx - r, cy);
    m.curveTo(cx - r, cy - k, cx - s, cy - s); m.curveTo(cx - k, cy - r, cx, cy - r);
    m.curveTo(cx + k, cy - r, cx + s, cy - s); m.curveTo(cx + r, cy - k, cx + r, cy);
  }
  static function edges(lbl, c, x0, y0, x1, y1) {
    var xm = Math.round((x0 + x1) / 2), ym = Math.round((y0 + y1) / 2);
    trace("-- " + lbl);
    var dx = [-0.5, -0.45, 0, 0.5, 0.54, 0.55];
    for (var i = 0; i < dx.length; i++) {
      HitTestEdge.t("L", c, Math.floor(x0) + dx[i], ym); HitTestEdge.t("R", c, Math.floor(x1) + dx[i], ym);
      HitTestEdge.t("T", c, xm, Math.floor(y0) + dx[i]); HitTestEdge.t("B", c, xm, Math.floor(y1) + dx[i]);
    }
  }
  static function main() {
    var pend = rect("pend", 1, 100, 200, 200, 280, false);
    HitTestEdge.edges("pending x[100,200] y[200,280]", pend, 100, 200, 200, 280);
    rect("a", 2, 100, 20, 200, 120, true);
    rect("b", 3, 230.5, 20.5, 330.5, 120.5, true);
    rect("c", 4, 360.1, 20.1, 460.9, 120.9, true);
    rect("d", 5, 490.15, 20.15, 590.85, 120.85, true);
    var ci = _root.createEmptyMovieClip("ci", 6);
    ci.beginFill(0x0000FF); circle(ci, 0, 0, 50); ci.endFill(); ci._x = 680; ci._y = 70;
    var rs = rect("rs", 7, -50, -50, 50, 50, true); rs._x = 500; rs._y = 220; rs._rotation = 90;
    _root.onEnterFrame = function() {
      HitTestEdge.n++;
      if (HitTestEdge.n == 2) {
        HitTestEdge.edges("a x[100,200] y[20,120]", _root.a, 100, 20, 200, 120);
        HitTestEdge.edges("b x[230.5,330.5] y[20.5,120.5]", _root.b, 230.5, 20.5, 330.5, 120.5);
        HitTestEdge.edges("c x[360.1,460.9] y[20.1,120.9]", _root.c, 360.1, 20.1, 460.9, 120.9);
        HitTestEdge.edges("d x[490.15,590.85] y[20.15,120.85]", _root.d, 490.15, 20.15, 590.85, 120.85);
        trace("-- circle r=50 at (680,70)");
        var cp = [[680, 19.99], [680, 20], [680, 120], [630, 70], [630.5, 70], [630.55, 70], [730, 70], [730.5, 70], [730.55, 70]];
        for (var i = 0; i < cp.length; i++) HitTestEdge.t("c", _root.ci, cp[i][0], cp[i][1]);
        trace("-- rotated 90, world x[450,550] y[170,270]");
        HitTestEdge.t("wL", _root.rs, 450, 220); HitTestEdge.t("wR", _root.rs, 550, 220);
        HitTestEdge.t("wT", _root.rs, 500, 170); HitTestEdge.t("wB", _root.rs, 500, 270);
        delete _root.onEnterFrame;
      }
    };
  }
}
