#!/bin/bash
# SV9 baseline sweeps, two lanes.
# Lane A: SIMT thread sweep 128/256/512/1024 on E=256 K=8 keep (compile+verify each).
# Lane B: SIMD K=1 and K=8 verifies (+E ladder compiles for head-to-head).
# Stop: touch STOP in the case dir -> each lane exits before its next case.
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

lane_simt() {
  for T in 128 256 512 1024; do
    [[ -f "$CASE/STOP" ]] && { echo "[simt] STOP seen before t$T"; return 0; }
    local RUN="$CASE/runs/sweep-simt-e256-k8-t$T-keep"
    mkdir -p "$RUN/npusim"
    echo "[simt] t=$T start $(date +%H:%M:%S)"
    (
      cd "$RUN/npusim"
      setup_env "$RUN" "$PY_ASC"
      "$PY_ASC" "$CASE/verify_twins.py" simt 256 8 "$T" keep
    ) >"$RUN/run.log" 2>&1
    local rc=$?
    echo "[simt] t=$T rc=$rc $(grep -oE 'PASS|FAIL' "$RUN/run.log" | head -1) $(date +%H:%M:%S)"
  done
}

lane_simd() {
  # K=1 and K=8 on focus E; then E ladder compiles (K=8) for head-to-head
  for EK in "256 1" "256 8" "512 8" "1024 8" "2048 8"; do
    [[ -f "$CASE/STOP" ]] && { echo "[simd] STOP seen before E=$EK"; return 0; }
    set -- $EK
    local E=$1 K=$2
    local RUN="$CASE/runs/sweep-simd-e${E}-k${K}-t64-keep"
    mkdir -p "$RUN/npusim"
    echo "[simd] E=$E K=$K start $(date +%H:%M:%S)"
    (
      cd "$RUN/npusim"
      setup_env "$RUN" "$PY_PTO"
      "$PY_PTO" "$CASE/verify_twins.py" simd "$E" "$K" 64 keep
    ) >"$RUN/run.log" 2>&1
    local rc=$?
    echo "[simd] E=$E K=$K rc=$rc $(grep -oE 'PASS|FAIL' "$RUN/run.log" | head -1) $(date +%H:%M:%S)"
  done
}

lane_simt >"$CASE/sweep_simt.log" 2>&1 &
A=$!
lane_simd >"$CASE/sweep_simd.log" 2>&1 &
B=$!
wait $A; RC_A=$?
wait $B; RC_B=$?
echo "lanes done: simt=$RC_A simd=$RC_B"
