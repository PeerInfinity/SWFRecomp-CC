#!/usr/bin/env python3
"""usage: python3 create_test_swf.py   (writes test.swf; the scene is in ../_lib/curve_steps.py)"""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '_lib'))
import curve_steps  # noqa: E402

(HERE / 'test.swf').write_bytes(curve_steps.movie('circles', 8))
