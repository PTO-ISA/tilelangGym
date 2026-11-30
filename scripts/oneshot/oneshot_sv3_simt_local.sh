#!/usr/bin/env bash
# SV3 simt-asc gate (writable-OUT local runner, pto-b10) — no happybot lib backup.
# Adapts scripts/oneshot/oneshot_sv3.sh to a writable OUT under $HOME.
set -euo pipefail
SUITE=${SUITE:-/home/ivanmang/tilelangGym}
OUT=${OUT:-/home/ivanmang/st_sv3_run}
DEPS=${DEPS:-/home/happybot/projects/tilelang-pto-vmi-deps-stack}
ASC=${ASC:-/mnt/fluxdata/Ascend/cann_91b3/cann-9.1.0-beta.3}
CAMO=${CAMO:-/mnt/fluxdata/happybot/projects/tilelang-deepseek-pto-vmi-topk/.camodel_deps_vmi018}
PY=${PY:-/home/happybot/projects/tilelang-deepseek/.venv-npu/bin/python}
SIM=${SIM:-/home/happybot/PTOAS-vmi/scripts/sim_dsl.sh}

mkdir -p "$OUT/so" "$OUT/logs" "$OUT/sources" "$OUT/reports"

set +u
source "$ASC/set_env.sh" >/dev/null 2>&1 || true
set -u
export ASCEND_HOME_PATH=$ASC
export PATH="$CAMO/bin:$PATH"
export PYTHONPATH="$SUITE:$CAMO:$DEPS:$DEPS/build:$ASC/python/site-packages:${PYTHONPATH:-}"
export TILELANG_DISABLE_CACHE=1
export TORCH_DEVICE_BACKEND_AUTOLOAD=0
export CPLUS_INCLUDE_PATH="/usr/include/c++/12:/usr/include/aarch64-linux-gnu/c++/12${CPLUS_INCLUDE_PATH:+:$CPLUS_INCLUDE_PATH}"
export TILELANG_DISABLE_DATA_RACE_CHECK=1
export ST_SIMTVF_OUT=$OUT

SUMMARY="$OUT/SUMMARY_sv3_raw.txt"
: > "$SUMMARY"

compile_run() {
  local TAG=$1; shift
  echo "==== COMPILE $TAG ====" | tee -a "$SUMMARY"
  set +e
  "$PY" "$SUITE/benches/sv3/sv3_gemv_partial_keep.py" "$@" 2>&1 | tee "$OUT/logs/compile_${TAG}.log"
  local RC=${PIPESTATUS[0]}
  set -e
  if [[ "$RC" -ne 0 || ! -f "$OUT/so/${TAG}.so" ]]; then
    echo "COMPILE_FAIL $TAG rc=$RC" | tee -a "$SUMMARY"
    grep -E 'Error|Traceback|RuntimeError|Unresolved|COMPILE' "$OUT/logs/compile_${TAG}.log" | tail -30 | tee -a "$SUMMARY" || true
    return 0
  fi
  echo "COMPILE_OK $TAG" | tee -a "$SUMMARY"
  set +e
  "$SIM" --soc-version Ascend950PR_9599 --output "$OUT/opsim_${TAG}" \
    /tmp/run_opsim_generic.py -- "$TAG" "$OUT" 2>&1 | tee "$OUT/opsim_${TAG}.log"
  set -e
  local PASSLINE DUR
  PASSLINE=$(grep -E '^PASS|^FAIL' "$OUT/opsim_${TAG}.log" | tail -1 || true)
  DUR=$(grep -E 'core0\.veccore0' "$OUT/opsim_${TAG}.log" | head -2 | tr '\n' ' ' || true)
  echo "$TAG $PASSLINE duration=$DUR" | tee -a "$SUMMARY"
}

echo "==== PHASE SV3 simt-asc gate $(date -Is) host=$(hostname) ====" | tee -a "$SUMMARY"
compile_run sv3_m24_vl64_k16_t32_keep        24 64 16 32 keep
compile_run sv3_m32_vl64_k16_t32_keep        32 64 16 32 keep
compile_run sv3_m32_vl64_k16_t32_split_cm16  32 64 16 32 split 16

echo "==== SUMMARY ===="
cat "$SUMMARY"
echo DONE_SV3_SIMT