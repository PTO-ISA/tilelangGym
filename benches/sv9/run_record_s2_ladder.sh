#!/bin/bash
# Record the SIMD S2 (store-hoist, straight-line) spelling across the E ladder
# E in {512, 1024, 2048} at K=8, t64, keep arm, using npusim record.
# Complements rec-simd-e*/ (S1 looped) so ANALYSIS.md §7 has both schedules.
# Stop: touch STOP in the case dir.
set -uo pipefail
CASE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ASC=/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2
SIM="$ASC/tools/simulator/Ascend950PR_9599/lib"
PY_PTO=/home/onasismelchiorjeyakumar/workspace/simd_exploration/tilelang/.venv/bin/python

setup_env() { # $1 = RUN dir
  local RUN=$1
  local LD_BASE
  LD_BASE=$(printf '%s\n' "${LD_LIBRARY_PATH:-}" | tr ':' '\n' | grep -v -E '/runtime/lib64$|/Ascend/driver/' | paste -sd: - || true)
  export LD_LIBRARY_PATH="$SIM:$ASC/lib64:$ASC/devlib${LD_BASE:+:$LD_BASE}"
  export LD_PRELOAD="$SIM/libruntime_camodel.so"
  export TL_CAMODEL_LIB="$SIM"
  export ASCEND_HOME_PATH="$ASC" ASCEND_TOOLKIT_HOME="$ASC" ASCEND_OPP_PATH="$ASC/opp" ASCEND_AICPU_PATH="$ASC"
  export TOOLCHAIN_HOME="$ASC/toolkit"
  export TILELANG_DISABLE_CACHE=1 TILELANG_DISABLE_DATA_RACE_CHECK=1
  export SV_CAMODEL_READY=1
  export PATH="$(dirname "$PY_PTO"):$ASC/bin:$ASC/tools/ccec_compiler/bin:$PATH"
  export PYTHONPATH="$ASC/python/site-packages${PYTHONPATH:+:$PYTHONPATH}"
  export CAMODEL_LOG_PATH="$RUN/npusim" CORE_LOG_PATH="$RUN/npusim"
}

keep_logs() { # $1 = RUN dir
  python3 - "$1" <<'PY'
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
}

for spec in "512 8" "1024 8" "2048 8"; do
  [[ -f "$CASE/STOP" ]] && { echo "[simd-s2] STOP before $spec"; break; }
  set -- $spec
  local_E=$1; local_K=$2
  RUN="$CASE/runs/rec-simd-s2-e${local_E}-k${local_K}-t64-keep"
  mkdir -p "$RUN/npusim"
  echo "[simd-s2] E=$local_E K=$local_K start $(date +%H:%M:%S)"
  (
    cd "$RUN/npusim"
    setup_env "$RUN"
    npusim record -s Ascend950 -n 0 -o "$RUN/npusim" \
      "$PY_PTO $CASE/sv9w_s2_e.py $local_E $local_K"
  ) >"$RUN/record.log" 2>&1
  grep -q "PASS " "$RUN/record.log" && echo "[simd-s2] E=$local_E K=$local_K PASS" \
    || { echo "[simd-s2] E=$local_E K=$local_K FAIL"; tail -5 "$RUN/record.log"; }
  keep_logs "$RUN"
done
echo "simd-s2 ladder done"
