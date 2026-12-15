#!/bin/bash
# Record the SV9 kernel bodies (one VF each) with npusim for the roof/charts.
# Lane A: SIMT sv9 at best thread 128 + pinned t32, K=8 and K=1.
# Lane B: SIMD sv9w at E256 K8 and E256 K1 (+ E ladder 512/1024/2048 K8).
# Stop: touch STOP in the case dir.
set -uo pipefail
CASE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ASC=/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2
SIM="$ASC/tools/simulator/Ascend950PR_9599/lib"
PY_ASC=/home/onasismelchiorjeyakumar/workspace/tilelang/.venv/bin/python
PY_PTO=/home/onasismelchiorjeyakumar/workspace/simd_exploration/tilelang/.venv/bin/python

setup_env() { # $1 = RUN dir, $2 = python
  local RUN=$1 PY=$2
  local LD_BASE
  LD_BASE=$(printf '%s\n' "${LD_LIBRARY_PATH:-}" | tr ':' '\n' | grep -v -E '/runtime/lib64$|/Ascend/driver/' | paste -sd: - || true)
  export LD_LIBRARY_PATH="$SIM:$ASC/lib64:$ASC/devlib${LD_BASE:+:$LD_BASE}"
  export LD_PRELOAD="$SIM/libruntime_camodel.so"
  export TL_CAMODEL_LIB="$SIM"
  export ASCEND_HOME_PATH="$ASC" ASCEND_TOOLKIT_HOME="$ASC" ASCEND_OPP_PATH="$ASC/opp" ASCEND_AICPU_PATH="$ASC"
  export TOOLCHAIN_HOME="$ASC/toolkit"
  export TILELANG_PTODSL_PYTHON="$PY"
  export TILELANG_DISABLE_CACHE=1 TILELANG_DISABLE_DATA_RACE_CHECK=1
  export SV_CAMODEL_READY=1
  export PATH="$(dirname "$PY"):$ASC/bin:$ASC/tools/ccec_compiler/bin:$PATH"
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

lane_simt() {
  for spec in "256 8 128" "256 8 32" "256 1 128"; do
    [[ -f "$CASE/STOP" ]] && { echo "[simt] STOP before $spec"; return 0; }
    set -- $spec
    local E=$1 K=$2 T=$3
    local RUN="$CASE/runs/rec-simt-e${E}-k${K}-t${T}-keep"
    mkdir -p "$RUN/npusim"
    echo "[rec-simt] E=$E K=$K T=$T start $(date +%H:%M:%S)"
    (
      cd "$RUN/npusim"
      setup_env "$RUN" "$PY_ASC"
      npusim record -s Ascend950 -n 0 -o "$RUN/npusim" \
        "$PY_ASC $CASE/verify_twins.py simt $E $K $T keep"
    ) >"$RUN/record.log" 2>&1
    grep -q "PASS " "$RUN/record.log" && echo "[rec-simt] E=$E K=$K T=$T PASS" || { echo "[rec-simt] E=$E K=$K T=$T FAIL"; tail -5 "$RUN/record.log"; }
    keep_logs "$RUN"
  done
}

lane_simd() {
  for spec in "256 8" "256 1" "512 8" "1024 8" "2048 8"; do
    [[ -f "$CASE/STOP" ]] && { echo "[simd] STOP before E=$spec"; return 0; }
    set -- $spec
    local E=$1 K=$2
    local RUN="$CASE/runs/rec-simd-e${E}-k${K}-t64-keep"
    mkdir -p "$RUN/npusim"
    echo "[rec-simd] E=$E K=$K start $(date +%H:%M:%S)"
    (
      cd "$RUN/npusim"
      setup_env "$RUN" "$PY_PTO"
      npusim record -s Ascend950 -n 0 -o "$RUN/npusim" \
        "$PY_PTO $CASE/verify_twins.py simd $E $K 64 keep"
    ) >"$RUN/record.log" 2>&1
    grep -q "PASS " "$RUN/record.log" && echo "[rec-simd] E=$E K=$K PASS" || { echo "[rec-simd] E=$E K=$K FAIL"; tail -5 "$RUN/record.log"; }
    keep_logs "$RUN"
  done
}

lane_simt >"$CASE/rec_simt.log" 2>&1 &
A=$!
lane_simd >"$CASE/rec_simd.log" 2>&1 &
B=$!
wait $A; RC_A=$?
wait $B; RC_B=$?
echo "rec lanes done: simt=$RC_A simd=$RC_B"
