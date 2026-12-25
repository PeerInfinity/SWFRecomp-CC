class Test {
	static function main(root:MovieClip) {
		var a:MovieClip = root.createEmptyMovieClip("a_long_clip_name", 1);
		var b:MovieClip = a.createEmptyMovieClip("another_long_clip_name", 1);
		var c:MovieClip = root;
		for (var i = 0; i < 8; i++) c = c.createEmptyMovieClip("level_" + i + "_with_a_name_of_thirty", 100);
		var list:Array = [root, a, b, c];
		var out:Array = [];
		for (var j = 0; j < list.length; j++) out[j] = targetPath(list[j]);
		for (var k = 0; k < out.length; k++) trace(out[k].length + " " + out[k]);
		trace(targetPath(a) + "|" + targetPath(b));
		trace(targetPath("a"));
		trace(c._target.length + " " + (eval(targetPath(b)) == b) + " " + (eval(targetPath(c)) == c));
	}
}
