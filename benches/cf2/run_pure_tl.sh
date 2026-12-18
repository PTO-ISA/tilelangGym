#!/bin/bash
# Record one CF2 SIMD TileLang burst arm (pure_tl.py) with npusim.
# Usage: run_pure_tl.sh <arm> <nvec>
# Stop: touch STOP in the case dir -> exits before the next cell.
set -uo pipefail
CASE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ARM=${1:?arm}
NVEC=${2:?nvec}

[[ -f "$CASE/STOP" ]] && { echo "STOP seen before $ARM-n$NVEC"; exit 0; }

CANN=/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2
SIM="$CANN/tools/simulator/Ascend950PR_9599/lib"
PY_PTO=/home/onasismelchiorjeyakumar/workspace/simd_exploration/tilelang/.venv/bin/python
RUN="$CASE/simd-uarch/runs/${ARM}-n${NVEC}"
mkdir -p "$RUN/npusim" "$RUN/logs"

LD=$(printf '%s\n' "${LD_LIBRARY_PATH:-}" | tr ':' '\n' | grep -v -E '/runtime/lib64$|/Ascend/driver/' | paste -sd: - || true)
export LD_LIBRARY_PATH="$SIM:$CANN/lib64:$CANN/devlib${LD:+:$LD}"
export TL_CAMODEL_LIB="$SIM"
export ASCEND_HOME_PATH="$CANN" ASCEND_TOOLKIT_HOME="$CANN" ASCEND_OPP_PATH="$CANN/opp" ASCEND_AICPU_PATH="$CANN"
export TOOLCHAIN_HOME="$CANN/toolkit"
export TILELANG_PTODSL_PYTHON="$PY_PTO"
export TILELANG_DISABLE_CACHE=1 TILELANG_DISABLE_DATA_RACE_CHECK=1
export SV_CAMODEL_READY=1
export PATH="$(dirname "$PY_PTO"):$CANN/bin:$CANN/tools/ccec_compiler/bin:$PATH"
export PYTHONPATH="$CANN/python/site-packages${PYTHONPATH:+:$PYTHONPATH}"
export CAMODEL_LOG_PATH="$RUN/npusim" CORE_LOG_PATH="$RUN/npusim"

set +e
(
  cd "$RUN/npusim"
  npusim record -s Ascend950 -n 0 -o "$RUN/npusim" \
    "$PY_PTO $CASE/simd-uarch/pure_tl.py $ARM $NVEC $RUN"
) >"$RUN/record.log" 2>&1
set -e
if ! grep -q "PASS " "$RUN/record.log"; then
  echo "RECORD_FAIL $ARM-n$NVEC"
  tail -n 15 "$RUN/record.log" >&2
  exit 1
fi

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

import sys as _sys
_sys.path.insert(0, "/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2/python/site-packages")
from cannsim.core.public.instr_decoder import decode_instr_logs_from_file

bin_path = logs / "instr.bin"
if bin_path.exists():
    sub = [e for e in decode_instr_logs_from_file(bin_path) if e.core == 0 and e.sub == 1]
    sub.sort(key=lambda e: (e.is_popped, e.time))
    for is_popped, name in ((1, "core0.veccore0.instr_popped_log.dump"), (0, "core0.veccore0.instr_log.dump")):
        (logs / name).write_text("".join(str(e) + "\n" for e in sub if e.is_popped == is_popped))
print("logs", " ".join(sorted(found)) if found else "(none)")
PY
echo "OK $ARM-n$NVEC"
