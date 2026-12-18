#!/usr/bin/env python3
"""Probe: what sync-ish callables does the ascend dialect expose?"""
import sys
from pathlib import Path

WORK = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(WORK))

import common_asc_harness as h  # noqa: E402

h.boot()
import tilelang.ascend.language as T  # noqa: E402

names = [n for n in dir(T) if any(k in n.lower() for k in ("sync", "bar", "fence", "wait", "flag", "arrive"))]
print("candidates:", names)
