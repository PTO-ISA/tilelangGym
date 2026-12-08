import tilelang.contrib.ptodsl as tl
from ptodsl import pto

@pto.jit(name="main_kernel", kernel_kind="vector", target="a5", mode="explicit")
def main_kernel(Out: pto.ptr(pto.f16, "gm"), X: pto.ptr(pto.f16, "gm")):
  pto.init_core()
  bx = pto.cast(pto.get_block_idx(), pto.si32)
  buf_dyn_shmem = pto.castptr(pto.const(0, dtype=pto.i64), pto.ptr(pto.ui8, "ub"))
  pto.mte_gm_ub(pto.castptr(X, pto.ptr(pto.ui8, "gm")), pto.castptr(pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f16, "ub")), 65536), pto.ptr(pto.ui8, "ub")), 0, 32768, nburst=(1, 32768, 32768))
  pto.set_flag("MTE2", "S", event_id=0)
  for _tl_range_i in range(0, 64, 1):
    i = pto.cast(_tl_range_i, pto.si32)
    for _tl_range_g in range(0, 16, 1):
      g = pto.cast(_tl_range_g, pto.si32)
      for _tl_range_t in range(0, 16, 1):
        t = pto.cast(_tl_range_t, pto.si32)
        if tl.as_logical_bool(((i == 0) and (g == 0)) and (t == 0)):
          pto.wait_flag("MTE2", "S", event_id=0)
        pto.store(pto.cast(pto.load(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f16, "ub")), (((i * 256) + (g * 16)) + t) + 65536), pto.f32), pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), ((t * 1024) + (i * 16)) + g)
        if tl.as_logical_bool(((i == 63) and (g == 15)) and (t == 15)):
          pto.set_flag("S", "V", event_id=0)
  pto.wait_flag("S", "V", event_id=0)
  with pto.vecscope():
    full_mask_64 = pto.vmi.create_mask(64, size=64)
    reduce_acc = pto.vmi.vreg(64, pto.f32)
    for _tl_range_reduce_chunk in range(0, 16, 1):
      reduce_chunk = pto.cast(_tl_range_reduce_chunk, pto.si32)
      reduce_active = pto.vmi.create_mask((1024 - (reduce_chunk * 64)), size=64)
      reduce_load_0 = pto.vmi.vload(pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), reduce_chunk * 64), 0, size=64)
      reduce_abs_1 = pto.vmi.vabs(reduce_load_0)
      reduce_zero_2 = pto.vmi.vbrc(pto.f32(float.fromhex('0x0p+0')), size=64)
      reduce_seed_3 = pto.vmi.vmax(reduce_zero_2, reduce_abs_1, reduce_active)
      reduce_acc = reduce_seed_3
      for _tl_range_reduce_index in range(1, 16, 1):
        reduce_index = pto.cast(_tl_range_reduce_index, pto.si32)
        reduce_load_4 = pto.vmi.vload(pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), (reduce_index * 1024) + (reduce_chunk * 64)), 0, size=64)
        reduce_abs_5 = pto.vmi.vabs(reduce_load_4)
        reduce_fold_6 = pto.vmi.vmax(reduce_acc, reduce_abs_5, reduce_active)
        reduce_acc = reduce_fold_6
      pto.vmi.vstore(reduce_acc, pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), (reduce_chunk * 64) + 49152), 0, reduce_active)
    for _tl_range_q in range(0, 16, 1):
      q = pto.cast(_tl_range_q, pto.si32)
      vload_0 = pto.vmi.vload(pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), (q * 64) + 49152), 0, size=64)
      vcmps_1 = pto.vmi.vcmps(vload_0, float.fromhex('0x1.0c6f7a0b5ed8dp-20'), full_mask_64, "gt")
      vload_2 = pto.vmi.vload(pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), (q * 64) + 49152), 0, size=64)
      broadcast_3 = pto.vmi.vbrc(pto.f32(float.fromhex('0x1.0c6f7a0b5ed8dp-20')), size=64)
      vsel_4 = pto.vmi.vsel(vcmps_1, vload_2, broadcast_3)
      broadcast_5 = pto.vmi.vbrc(pto.f32(float.fromhex('0x1p+0')), size=64)
      vdiv_6 = pto.vmi.vdiv(broadcast_5, vsel_4, full_mask_64)
      for _tl_range_t_1 in range(0, 16, 1):
        t_1 = pto.cast(_tl_range_t_1, pto.si32)
        vload_7 = pto.vmi.vload(pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), (t_1 * 1024) + (q * 64)), 0, size=64)
        vmul_8 = pto.vmi.vmul(vload_7, vdiv_6, full_mask_64)
        pto.vmi.vstore(vmul_8, pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), ((t_1 * 1024) + (q * 64)) + 16384), 0, full_mask_64)
  pto.set_flag("V", "S", event_id=0)
  for _tl_range_i_1 in range(0, 64, 1):
    i_1 = pto.cast(_tl_range_i_1, pto.si32)
    for _tl_range_g_1 in range(0, 16, 1):
      g_1 = pto.cast(_tl_range_g_1, pto.si32)
      for _tl_range_t_2 in range(0, 16, 1):
        t_2 = pto.cast(_tl_range_t_2, pto.si32)
        if tl.as_logical_bool(((i_1 == 0) and (g_1 == 0)) and (t_2 == 0)):
          pto.wait_flag("V", "S", event_id=0)
        pto.store(pto.cast(pto.load(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), (((t_2 * 1024) + (i_1 * 16)) + g_1) + 16384), pto.f16), pto.castptr(buf_dyn_shmem, pto.ptr(pto.f16, "ub")), (((i_1 * 256) + (g_1 * 16)) + t_2) + 81920)
        if tl.as_logical_bool(((i_1 == 63) and (g_1 == 15)) and (t_2 == 15)):
          pto.set_flag("S", "MTE3", event_id=0)
  pto.wait_flag("S", "MTE3", event_id=0)
  pto.mte_ub_gm(pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f16, "ub")), 81920), Out, 32768, nburst=(1, 32768, 32768), l2_cache="naci")

