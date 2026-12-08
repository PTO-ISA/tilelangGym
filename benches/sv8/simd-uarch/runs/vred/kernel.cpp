import tilelang.contrib.ptodsl as tl
from ptodsl import pto

@pto.jit(name="main_red_kernel", kernel_kind="vector", target="a5", mode="explicit")
def main_red_kernel(Out: pto.ptr(pto.f32, "gm"), X: pto.ptr(pto.f32, "gm")):
  pto.init_core()
  bx = pto.cast(pto.get_block_idx(), pto.si32)
  buf_dyn_shmem = pto.castptr(pto.const(0, dtype=pto.i64), pto.ptr(pto.ui8, "ub"))
  pto.mte_gm_ub(pto.castptr(X, pto.ptr(pto.ui8, "gm")), pto.castptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), pto.ptr(pto.ui8, "ub")), 0, 32768, nburst=(1, 32768, 32768))
  pto.set_flag("MTE2", "V", event_id=0)
  pto.wait_flag("MTE2", "V", event_id=0)
  with pto.vecscope():
    reduce_acc = pto.vmi.vreg(64, pto.f32)
    for _tl_range_reduce_chunk in range(0, 64, 1):
      reduce_chunk = pto.cast(_tl_range_reduce_chunk, pto.si32)
      reduce_active = pto.vmi.create_mask((4096 - (reduce_chunk * 64)), size=64)
      reduce_load_0 = pto.vmi.vload(pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), reduce_chunk * 64), 0, size=64)
      reduce_acc = reduce_load_0
      reduce_load_1 = pto.vmi.vload(pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), (reduce_chunk * 64) + 4096), 0, size=64)
      reduce_fold_2 = pto.vmi.vmax(reduce_acc, reduce_load_1, reduce_active)
      reduce_acc = reduce_fold_2
      pto.vmi.vstore(reduce_acc, pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), (reduce_chunk * 64) + 8192), 0, reduce_active)
  pto.set_flag("V", "MTE3", event_id=0)
  pto.wait_flag("V", "MTE3", event_id=0)
  pto.mte_ub_gm(pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), 8192), Out, 16384, nburst=(1, 16384, 16384), l2_cache="naci")

