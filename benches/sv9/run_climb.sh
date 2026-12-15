#!/bin/bash
# SV9 single-opcode climb driver: all cells, two lanes.
# Lane A (SIMT): sel, imnmx, redux, fsetp at 128/256/512/1024
# Lane B (SIMD): vmax, vmin, vsel at NVEC 32 (full VL); plus repeats at 16/64 for the tree cells
# Stop: touch STOP in the case dir.
set -uo pipefail
CASE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
R="$CASE/run_one_op.sh"

lane_simt() {
  for name in sel imnmx redux fsetp; do
    for t in 128 256 512 1024; do
      [[ -f "$CASE/STOP" ]] && { echo "[simt] STOP before $name-t$t"; return 0; }
      # kN = threads*32; src bytes = 2*kN*4 (sel/fsetp) or kN*4 (others) + slack; dst = 256
      case $name in
        sel|fsetp) SRC=$(( 2 * t * 32 * 4 ));;
        *)         SRC=$(( t * 32 * 4 ));;
      esac
      DST=$(( t * 4 ))
      "$R" simt "$name" "$CASE/simt-uarch/cce/$name.asc" "$t" "$SRC" "$DST"
    done
  done
}

lane_simd() {
  # OP0=vmax+vcmax, OP1=vmin+vcmin, OP2=vsel. NVEC 32 primary; 16/64 for trees.
  for spec in "0 32 vmax" "1 32 vmin" "2 32 vsel" "0 16 vmax" "0 64 vmax" "1 16 vmin" "1 64 vmin"; do
    [[ -f "$CASE/STOP" ]] && { echo "[simd] STOP before $spec"; return 0; }
    set -- $spec
    op=$1; nvec=$2; name=$3
    inbytes=$(( (nvec + 1) * 64 * 4 ))
    store=$(( nvec * 64 * 4 ))
    "$R" simd "$name" "$CASE/simd-uarch/pure-burst-sv9.asc" "$nvec" "$inbytes" "$store" &
    P=$!
    # serialize per lane but tag the op via env
    wait $P
  done
}

# The pure-burst .asc takes -DOP at compile time; run_one_op.sh passes -DNVEC only.
# So rebuild per op: the driver below compiles with both defines.
lane_simd_ops() {
  CANN=/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2
  SIM="$CANN/tools/simulator/Ascend950PR_9599/lib"
  PY=/home/onasismelchiorjeyakumar/workspace/tilelang/.venv/bin/python
  BISHENG="$CANN/tools/ccec_compiler/bin/bisheng"
  ROOT=/home/onasismelchiorjeyakumar/workspace/tilelang
  for spec in "0 32 vmax" "1 32 vmin" "2 32 vsel" "0 16 vmax" "0 64 vmax" "1 16 vmin" "1 64 vmin"; do
    [[ -f "$CASE/STOP" ]] && { echo "[simd] STOP before $spec"; return 0; }
    set -- $spec
    op=$1; nvec=$2; name=$3
    RUN="$CASE/simd-uarch/runs/${name}-n${nvec}"
    mkdir -p "$RUN/npusim" "$RUN/logs"
    export ASCEND_HOME_PATH="$CANN" ASCEND_TOOLKIT_HOME="$CANN" ASCEND_OPP_PATH="$CANN/opp" ASCEND_AICPU_PATH="$CANN"
    export TOOLCHAIN_HOME="$CANN/toolkit" TL_CAMODEL_LIB="$SIM"
    export TILELANG_DISABLE_CACHE=1 SV_CAMODEL_READY=1
    LD=$(printf '%s\n' "${LD_LIBRARY_PATH:-}" | tr ':' '\n' | grep -v -E '/runtime/lib64$|/Ascend/driver/' | paste -sd: - || true)
    export LD_LIBRARY_PATH="$SIM:$CANN/lib64:$CANN/devlib${LD:+:$LD}"
    export PATH="$(dirname "$PY"):$CANN/bin:$CANN/tools/ccec_compiler/bin:$PATH"
    export PYTHONPATH="$CANN/python/site-packages${PYTHONPATH:+:$PYTHONPATH}"
    export CAMODEL_LOG_PATH="$RUN/npusim" CORE_LOG_PATH="$RUN/npusim"
    unset CPLUS_INCLUDE_PATH
    "$BISHENG" -O2 -fPIC -std=c++20 -shared --npu-arch=dav-3510 -DOP=$op -DNVEC=$nvec \
      -I "$ROOT/src" -Wl,--no-mmap-output-file "$CASE/simd-uarch/pure-burst-sv9.asc" -o "$RUN/body.so" \
      || { echo "COMPILE_FAIL $name-n$nvec"; continue; }
    inbytes=$(( (nvec + 1) * 64 * 4 ))
    store=$(( nvec * 64 * 4 ))
    (
      cd "$RUN/npusim"
      npusim record -s Ascend950 -n 0 -o "$RUN/npusim" \
        "$PY $CASE/simd-uarch/simd_launch.py $RUN/body.so $inbytes $store"
    ) >"$RUN/record.log" 2>&1
    if ! grep -q "PASS " "$RUN/record.log"; then
      echo "RECORD_FAIL $name-n$nvec"; tail -n 10 "$RUN/record.log" >&2; continue
    fi
    python3 - "$RUN" <<'PY'
import shutil, sys
from pathlib import Path
run = Path(sys.argv[1])
logs = run / "logs"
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
    echo "OK $name-n$nvec"
  done
}

lane_simt >"$CASE/climb_simt.log" 2>&1 &
A=$!
lane_simd_ops >"$CASE/climb_simd.log" 2>&1 &
B=$!
wait $A; RC_A=$?
wait $B; RC_B=$?
echo "climb lanes done: simt=$RC_A simd=$RC_B"
