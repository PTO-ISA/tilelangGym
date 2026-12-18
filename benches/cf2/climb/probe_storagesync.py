#!/usr/bin/env python3
"""Probe: is T.storage_sync spellable inside T.SimtVF? (climb-time check)"""
import sys
from pathlib import Path

WORK = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(WORK))

import common_asc_harness as h  # noqa: E402

h.boot()
import tilelang.ascend.language as T  # noqa: E402

print("storage_sync:", hasattr(T, "storage_sync"))
