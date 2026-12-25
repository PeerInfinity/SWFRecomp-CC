#!/usr/bin/env python3
"""usage: python3 create_test_swf.py   (writes test.swf; the scene is in ../_lib/root_edges.py)"""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '_lib'))
import root_edges  # noqa: E402

(HERE / 'test.swf').write_bytes(root_edges.movie(15, 'avm2'))
