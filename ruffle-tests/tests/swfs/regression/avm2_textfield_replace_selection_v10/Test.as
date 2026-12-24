// Sections `sel` and `paragraph` of the probe FP32 ran at SWF 10 and 38: SWFRecomp-CC-history,
// session31-fanout-reports/w2-avm2-text-probe.as, traces w2-local-oracles/w2-avm2-text/t10.lnx.txt and t38.lnx.txt.
// The other sections are cut, so this file itself was not run in Flash.
package {
import flash.display.*;
import flash.filters.BlurFilter;
import flash.geom.*;
import flash.text.*;
import flash.text.engine.*;

public class Test extends Sprite {
    public function Test() {
        // 1. Is a selection replaced? Version x stage x range.
        for each (var on:Boolean in [false, true])
            for each (var r:Array in [[0, 1], [0, 2], [1, 2], [1, 3], [2, 4], [0, 4]])
                sel(on, r[0], r[1]);
        // 2. Which properties does defaultTextFormat take from the text?
        paragraph();
        trace("// Done");
    }

    private function sel(on:Boolean, a:int, b:int):void {
        var t:TextField = new TextField();
        if (on) addChild(t);
        t.text = "abcd";
        t.setTextFormat(new TextFormat(null, 20), 0, 1);
        t.setTextFormat(new TextFormat(null, 30), 1, 2);
        t.setTextFormat(new TextFormat(null, 40), 2, 4);
        t.setSelection(a, b);
        t.replaceSelectedText("X");
        var s:String = "";
        for (var i:int = 0; i < t.length; i++) s += t.getTextFormat(i, i + 1).size + ",";
        trace("sel", on, a, b, t.text, s, t.defaultTextFormat.size, t.selectionBeginIndex, t.selectionEndIndex);
        if (on) removeChild(t);
    }

    private function paragraph():void {
        var t:TextField = new TextField();
        t.text = "ab";
        var f:TextFormat = new TextFormat("Arial", 20, 0xff0000, true, true, true, "u", "w", "right", 3, 4, 5, 6);
        f.blockIndent = 7; f.bullet = true; f.kerning = true; f.letterSpacing = 2; f.tabStops = [10, 20];
        t.setTextFormat(f);
        t.appendText("");
        var d:TextFormat = t.defaultTextFormat;
        trace("paragraph", d.font, d.size, d.color, d.bold, d.italic, d.underline, d.url, d.target, d.align,
            d.leftMargin, d.rightMargin, d.indent, d.leading, d.blockIndent, d.bullet, d.kerning, d.letterSpacing, d.tabStops);
    }

}
}
