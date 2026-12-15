#!/bin/bash
# SV9 quick gate: run all three twins once (default arm keep) in parallel.
# Usage: run_gate.sh [E K T ARM]
#   SIMT   -> Ascend TileLang venv, target ascend
#   SIMD   -> PTO TileLang venv,    target pto
#   PTO-DSL-> PTO venv ptodsl,      launch + verify
set -uo pipefail

CASE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ASC=/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2
SIM="$ASC/tools/simulator/Ascend950PR_9599/lib"
PY_ASC=/home/onasismelchiorjeyakumar/workspace/tilelang/.venv/bin/python
PY_PTO=/home/onasismelchiorjeyakumar/workspace/simd_exploration/tilelang/.venv/bin/python

E=${1:-256}; K=${2:-8}; T=${3:-32}; ARM=${4:-keep}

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

mkdir -p "$CASE/runs"

# --- SIMT: Ascend backend ---
RUN="$CASE/runs/gate-simt-e${E}-k${K}-t${T}-${ARM}"
mkdir -p "$RUN/npusim"
(
  cd "$RUN/npusim" && setup_env "$RUN" "$PY_ASC" && ST_SIMTVF_OUT="$RUN" \
    "$PY_ASC" "$CASE/sv9_topk_e2e.py" "$E" "$K" "$T" "$ARM"
) >"$RUN/run.log" 2>&1 &
P1=$!

# --- SIMD/VMI: PTO backend ---
RUN="$CASE/runs/gate-simd-e${E}-k${K}-t64-${ARM}"
mkdir -p "$RUN/npusim"
(
  cd "$RUN/npusim" && setup_env "$RUN" "$PY_PTO" && ST_SIMTVF_OUT="$RUN" \
    "$PY_PTO" "$CASE/sv9v_topk_e2e.py" "$E" "$K" "64" "$ARM"
) >"$RUN/run.log" 2>&1 &
P2=$!

# --- PTO-DSL: launch + verify ---
RUN="$CASE/runs/gate-dsl-e${E}-k${K}-t${T}-${ARM}"
mkdir -p "$RUN/npusim"
(
  cd "$RUN/npusim"
  setup_env "$RUN" "$PY_PTO"
  "$PY_PTO" "$CASE/sv9d_topk_e2e.py" "$E" "$K" "$T" "$ARM"
) >"$RUN/run.log" 2>&1 &
P3=$!

RC1=0; RC2=0; RC3=0
wait $P1 || RC1=$?
wait $P2 || RC2=$?
wait $P3 || RC3=$?

for m in simt simd dsl; do
  R="$CASE/runs/gate-${m}-e${E}-k${K}-"*"-${ARM}"
  echo "=== $m (rc pending) ==="
done

echo "### SIMT rc=$RC1";   tail -n 15 "$CASE/runs/gate-simt-e${E}-k${K}-t${T}-${ARM}/run.log"
echo "### SIMD rc=$RC2";   tail -n 15 "$CASE/runs/gate-simd-e${E}-k${K}-t64-${ARM}/run.log"
echo "### DSL rc=$RC3";    tail -n 15 "$CASE/runs/gate-dsl-e${E}-k${K}-t${T}-${ARM}/run.log"
echo "### exit codes: simt=$RC1 simd=$RC2 dsl=$RC3"
