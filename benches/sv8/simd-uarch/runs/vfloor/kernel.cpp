import tilelang.contrib.ptodsl as tl
from ptodsl import pto

@pto.jit(name="main_one_kernel", kernel_kind="vector", target="a5", mode="explicit")
def main_one_kernel(Out: pto.ptr(pto.f32, "gm"), X: pto.ptr(pto.f32, "gm")):
  pto.init_core()
  bx = pto.cast(pto.get_block_idx(), pto.si32)
  buf_dyn_shmem = pto.castptr(pto.const(0, dtype=pto.i64), pto.ptr(pto.ui8, "ub"))
  pto.mte_gm_ub(pto.castptr(X, pto.ptr(pto.ui8, "gm")), pto.castptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), pto.ptr(pto.ui8, "ub")), 0, 16384, nburst=(1, 16384, 16384))
  pto.set_flag("MTE2", "V", event_id=0)
  pto.wait_flag("MTE2", "V", event_id=0)
  with pto.vecscope():
    full_mask_64 = pto.vmi.create_mask(64, size=64)
    for _tl_range_q in range(0, 64, 1):
      q = pto.cast(_tl_range_q, pto.si32)
      vload_0 = pto.vmi.vload(pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), q * 64), 0, size=64)
      vcmps_1 = pto.vmi.vcmps(vload_0, float.fromhex('0x1.0c6f7a0b5ed8dp-20'), full_mask_64, "gt")
      vload_2 = pto.vmi.vload(pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), q * 64), 0, size=64)
      broadcast_3 = pto.vmi.vbrc(pto.f32(float.fromhex('0x1.0c6f7a0b5ed8dp-20')), size=64)
      vsel_4 = pto.vmi.vsel(vcmps_1, vload_2, broadcast_3)
      pto.vmi.vstore(vsel_4, pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), (q * 64) + 4096), 0, full_mask_64)
  pto.set_flag("V", "MTE3", event_id=0)
  pto.wait_flag("V", "MTE3", event_id=0)
  pto.mte_ub_gm(pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), 4096), Out, 16384, nburst=(1, 16384, 16384), l2_cache="naci")

