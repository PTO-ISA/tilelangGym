#!/bin/bash
# Record climb try S2 (store-hoist) under npusim.
set -uo pipefail
CASE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ASC=/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2
SIM="$ASC/tools/simulator/Ascend950PR_9599/lib"
PY_PTO=/home/onasismelchiorjeyakumar/workspace/simd_exploration/tilelang/.venv/bin/python
RUN="$CASE/runs/try-s2-hoist_store-e256-k8-t64-keep"
mkdir -p "$RUN/npusim"
(
  cd "$RUN/npusim"
  export LD_LIBRARY_PATH="$SIM:$ASC/lib64:$ASC/devlib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
  export LD_PRELOAD="$SIM/libruntime_camodel.so"
  export TL_CAMODEL_LIB="$SIM"
  export ASCEND_HOME_PATH="$ASC" ASCEND_TOOLKIT_HOME="$ASC" ASCEND_OPP_PATH="$ASC/opp" ASCEND_AICPU_PATH="$ASC"
  export TOOLCHAIN_HOME="$ASC/toolkit"
  export TILELANG_PTODSL_PYTHON="$PY_PTO"
  export TILELANG_DISABLE_CACHE=1 TILELANG_DISABLE_DATA_RACE_CHECK=1 SV_CAMODEL_READY=1
  export PATH="$(dirname "$PY_PTO"):$ASC/bin:$ASC/tools/ccec_compiler/bin:$PATH"
  export PYTHONPATH="$ASC/python/site-packages${PYTHONPATH:+:$PYTHONPATH}"
  export CAMODEL_LOG_PATH="$RUN/npusim" CORE_LOG_PATH="$RUN/npusim"
  npusim record -s Ascend950 -n 0 -o "$RUN/npusim" \
    "$PY_PTO $CASE/try_s2.py"
) >"$RUN/record.log" 2>&1
grep -q "PASS " "$RUN/record.log" && echo "S2 PASS" || { echo "S2 FAIL"; tail -8 "$RUN/record.log"; }
python3 - "$RUN" <<'PY'
import shutil, sys
from pathlib import Path
run = Path(sys.argv[1])
logs = run / "logs"
logs.mkdir(exist_ok=True)
found = {}
for path in (run / "npusim").rglob("*"):
    if not path.is_file():
        continue
    dest = {
        "core0.veccore0.instr_popped_log.dump": "core0.veccore0.instr_popped_log.dump",
        "core0.veccore0.instr_log.dump": "core0.veccore0.instr_log.dump",
        "instr.bin": "instr.bin",
        "chip0_instr.bin": "instr.bin",
    }.get(path.name)
    if dest is None:
        continue
    prev = found.get(dest)
    if prev is None or path.stat().st_mtime >= prev.stat().st_mtime:
        found[dest] = path
for dest, path in found.items():
    shutil.copy2(path, logs / dest)
print("logs", " ".join(sorted(found)) if found else "(none)")
PY
