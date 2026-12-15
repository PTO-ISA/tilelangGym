#!/bin/bash
# Numeric gate: launch + verify SIMT (ascend) and SIMD (pto) twins, one arm.
# Usage: verify_gate.sh E K T ARM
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

RUN="$CASE/runs/verify-simt-e${E}-k${K}-t${T}-${ARM}"
mkdir -p "$RUN/npusim"
(
  cd "$RUN/npusim"
  setup_env "$RUN" "$PY_ASC"
  "$PY_ASC" "$CASE/verify_twins.py" simt "$E" "$K" "$T" "$ARM"
) >"$RUN/run.log" 2>&1 &
P1=$!

RUN="$CASE/runs/verify-simd-e${E}-k${K}-t64-${ARM}"
mkdir -p "$RUN/npusim"
(
  cd "$RUN/npusim"
  setup_env "$RUN" "$PY_PTO"
  "$PY_PTO" "$CASE/verify_twins.py" simd "$E" "$K" "64" "$ARM"
) >"$RUN/run.log" 2>&1 &
P2=$!

RC1=0; RC2=0
wait $P1 || RC1=$?
wait $P2 || RC2=$?

echo "### SIMT verify rc=$RC1"; grep -E "PASS|FAIL|Error" "$CASE/runs/verify-simt-e${E}-k${K}-t${T}-${ARM}/run.log" | tail -3
echo "### SIMD verify rc=$RC2"; grep -E "PASS|FAIL|Error" "$CASE/runs/verify-simd-e${E}-k${K}-t64-${ARM}/run.log" | tail -3
