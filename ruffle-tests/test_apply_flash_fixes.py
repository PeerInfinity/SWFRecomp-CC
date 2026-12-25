#!/usr/bin/env python3
"""Tests of apply_flash_fixes.py's "input" kind (a corrected input.json). Run: python3 ruffle-tests/test_apply_flash_fixes.py

Everything happens in a temporary directory; the stored fixes and the downloaded tests are not touched.
"""
import contextlib, hashlib, io, json, os, sys, tempfile, unittest
from unittest import mock

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import apply_flash_fixes as aff

WAIT = {"type": "Wait"}
CLICK = {"type": "MouseDown", "pos": [1, 2], "btn": "Left"}
TEST = "from_gnash/misc-ming.all/T"


class InputKind(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.fixes, self.swfs = os.path.join(tmp.name, "fixes"), os.path.join(tmp.name, "swfs")
        for name, value in (("FIXES", self.fixes), ("SWFS", self.swfs)):
            p = mock.patch.object(aff, name, value)
            p.start()
            self.addCleanup(p.stop)
        self.upstream = self.write(self.swfs, "input.json", json.dumps([CLICK]))
        self.dest = os.path.join(self.swfs, TEST, "input.json")

    def write(self, root, name, text):
        os.makedirs(os.path.join(root, TEST), exist_ok=True)
        with open(os.path.join(root, TEST, name), "w") as f:
            f.write(text)
        return text

    def run_tool(self, fix, kind="input", file="input.json"):
        self.write(self.fixes, file, fix)
        entry = {"test": TEST, "file": file, "fix": f"{TEST}/{file}", "kind": kind,
                 "upstream_sha256": hashlib.sha256(self.upstream.encode()).hexdigest()}
        with open(os.path.join(self.fixes, "fixes.json"), "w") as f:
            json.dump([entry], f)
        out = io.StringIO()
        with mock.patch.object(sys, "argv", ["apply_flash_fixes.py"]), contextlib.redirect_stdout(out):
            code = aff.main()
        return code, out.getvalue()

    def on_disk(self):
        with open(self.dest) as f:
            return f.read()

    def test_replaces_the_file_and_keeps_the_original(self):
        fix = json.dumps([WAIT, CLICK])
        code, out = self.run_tool(fix)
        self.assertEqual((code, self.on_disk()), (0, fix))
        self.assertIn("APPLIED", out)
        with open(self.dest + ".upstream") as f:
            self.assertEqual(f.read(), self.upstream)
        self.assertIn("ALREADY", self.run_tool(fix)[1])

    def test_a_changed_upstream_file_is_left_alone(self):
        changed = self.write(self.swfs, "input.json", json.dumps([CLICK, CLICK]))
        code, out = self.run_tool(json.dumps([WAIT, CLICK]))
        self.assertEqual((code, self.on_disk()), (0, changed))
        self.assertIn("STALE", out)

    def test_bad_input_is_refused(self):
        for fix in ("[", "{}", "[]", '[{"type": "Wiat"}]', '["Wait"]', '[{"type": "MouseDown", "pos": [1, 2]}]'):
            with self.subTest(fix=fix):
                code, out = self.run_tool(fix)
                self.assertEqual((code, self.on_disk()), (1, self.upstream))
                self.assertIn("INVALID", out)

    def test_kind_and_file_must_agree(self):
        self.assertIn("INVALID", self.run_tool(json.dumps([WAIT]), kind="trace")[1])
        self.assertIn("INVALID", self.run_tool("text", file="output.txt")[1])

    def test_every_downloaded_input_file_is_valid(self):
        root = os.path.join(aff.HERE, "tests", "swfs")
        for dp, _dn, fns in os.walk(root):
            if "input.json" in fns:
                self.assertIsNone(aff.input_problem(os.path.join(dp, "input.json")), dp)


if __name__ == "__main__":
    unittest.main()
