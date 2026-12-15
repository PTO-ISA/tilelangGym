import tilelang.contrib.ptodsl as tl
from ptodsl import pto

@pto.jit(name="sv9w_s2_main_kernel", kernel_kind="vector", target="a5", mode="explicit")
def sv9w_s2_main_kernel(A: pto.ptr(pto.f32, "gm"), IdxOut: pto.ptr(pto.si32, "gm")):
  pto.init_core()
  bx = pto.cast(pto.get_block_idx(), pto.si32)
  buf_dyn_shmem = pto.castptr(pto.const(0, dtype=pto.i64), pto.ptr(pto.ui8, "ub"))
  pto.mte_gm_ub(pto.castptr(A, pto.ptr(pto.ui8, "gm")), pto.castptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), pto.ptr(pto.ui8, "ub")), 0, 1024, nburst=(1, 1024, 1024))
  pto.set_flag("MTE2", "V", event_id=0)
  pto.wait_flag("MTE2", "V", event_id=0)
  sv_tl_slot_0 = None
  sv_tl_slot_1 = None
  sv_tl_slot_2 = None
  sv_tl_slot_3 = None
  iv_tl_slot_0 = None
  iv_tl_slot_1 = None
  iv_tl_slot_2 = None
  iv_tl_slot_3 = None
  wout_tl_slot_0 = None
  acc = pto.vmi.vreg(64, pto.f32)
  gmin = pto.vmi.vreg(64, pto.si32)
  with pto.vecscope():
    arange = pto.vci(pto.const(0, dtype=pto.si32), order="ASC")
    sv_tl_slot_0 = pto.vlds(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), pto.const(0), pto.vreg_type(64, pto.f32))
    iv_tl_slot_0 = pto.vadd(pto.vdup(pto.const(0, dtype=pto.si32), pto.pset_b32("PAT_ALL")), arange, pto.pset_b32("PAT_ALL"))
    sv_tl_slot_1 = pto.vlds(pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), 64), pto.const(0), pto.vreg_type(64, pto.f32))
    iv_tl_slot_1 = pto.vadd(pto.vdup(pto.const(64, dtype=pto.si32), pto.pset_b32("PAT_ALL")), arange, pto.pset_b32("PAT_ALL"))
    sv_tl_slot_2 = pto.vlds(pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), 128), pto.const(0), pto.vreg_type(64, pto.f32))
    iv_tl_slot_2 = pto.vadd(pto.vdup(pto.const(128, dtype=pto.si32), pto.pset_b32("PAT_ALL")), arange, pto.pset_b32("PAT_ALL"))
    sv_tl_slot_3 = pto.vlds(pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.f32, "ub")), 192), pto.const(0), pto.vreg_type(64, pto.f32))
    iv_tl_slot_3 = pto.vadd(pto.vdup(pto.const(192, dtype=pto.si32), pto.pset_b32("PAT_ALL")), arange, pto.pset_b32("PAT_ALL"))
    acc = pto.vcmax(sv_tl_slot_0, pto.pbitcast(pto.pset_b32("PAT_ALL"), pto.mask_type("b32")))
    acc = pto.vmax(acc, pto.vcmax(sv_tl_slot_1, pto.pbitcast(pto.pset_b32("PAT_ALL"), pto.mask_type("b32"))), pto.pset_b32("PAT_ALL"))
    acc = pto.vmax(acc, pto.vcmax(sv_tl_slot_2, pto.pbitcast(pto.pset_b32("PAT_ALL"), pto.mask_type("b32"))), pto.pset_b32("PAT_ALL"))
    acc = pto.vmax(acc, pto.vcmax(sv_tl_slot_3, pto.pbitcast(pto.pset_b32("PAT_ALL"), pto.mask_type("b32"))), pto.pset_b32("PAT_ALL"))
    top_b = pto.vdup(acc, pto.pset_b32("PAT_ALL"), position="LOWEST")
    gmin = pto.vdup(pto.const(2147483647, dtype=pto.si32), pto.pset_b32("PAT_ALL"))
    eq0 = pto.vcmp(sv_tl_slot_0, top_b, pto.pset_b32("PAT_ALL"), "eq")
    cand0 = pto.vsel(iv_tl_slot_0, pto.vdup(pto.const(2147483647, dtype=pto.si32), pto.pset_b32("PAT_ALL")), eq0)
    gmin = pto.vmin(gmin, pto.vcmin(cand0, pto.pbitcast(pto.pset_b32("PAT_ALL"), pto.mask_type("b32"))), pto.pset_b32("PAT_ALL"))
    eq1 = pto.vcmp(sv_tl_slot_1, top_b, pto.pset_b32("PAT_ALL"), "eq")
    cand1 = pto.vsel(iv_tl_slot_1, pto.vdup(pto.const(2147483647, dtype=pto.si32), pto.pset_b32("PAT_ALL")), eq1)
    gmin = pto.vmin(gmin, pto.vcmin(cand1, pto.pbitcast(pto.pset_b32("PAT_ALL"), pto.mask_type("b32"))), pto.pset_b32("PAT_ALL"))
    eq2 = pto.vcmp(sv_tl_slot_2, top_b, pto.pset_b32("PAT_ALL"), "eq")
    cand2 = pto.vsel(iv_tl_slot_2, pto.vdup(pto.const(2147483647, dtype=pto.si32), pto.pset_b32("PAT_ALL")), eq2)
    gmin = pto.vmin(gmin, pto.vcmin(cand2, pto.pbitcast(pto.pset_b32("PAT_ALL"), pto.mask_type("b32"))), pto.pset_b32("PAT_ALL"))
    eq3 = pto.vcmp(sv_tl_slot_3, top_b, pto.pset_b32("PAT_ALL"), "eq")
    cand3 = pto.vsel(iv_tl_slot_3, pto.vdup(pto.const(2147483647, dtype=pto.si32), pto.pset_b32("PAT_ALL")), eq3)
    gmin = pto.vmin(gmin, pto.vcmin(cand3, pto.pbitcast(pto.pset_b32("PAT_ALL"), pto.mask_type("b32"))), pto.pset_b32("PAT_ALL"))
    wout_tl_slot_0 = pto.vdup(gmin, pto.pset_b32("PAT_ALL"), position="LOWEST")
    eqw0 = pto.vcmp(iv_tl_slot_0, wout_tl_slot_0, pto.pset_b32("PAT_ALL"), "eq")
    sv_tl_slot_0 = pto.vsel(pto.vdup(pto.const(float.fromhex('-0x1.fffffap+127'), dtype=pto.f32), pto.pset_b32("PAT_ALL")), sv_tl_slot_0, eqw0)
    eqw1 = pto.vcmp(iv_tl_slot_1, wout_tl_slot_0, pto.pset_b32("PAT_ALL"), "eq")
    sv_tl_slot_1 = pto.vsel(pto.vdup(pto.const(float.fromhex('-0x1.fffffap+127'), dtype=pto.f32), pto.pset_b32("PAT_ALL")), sv_tl_slot_1, eqw1)
    eqw2 = pto.vcmp(iv_tl_slot_2, wout_tl_slot_0, pto.pset_b32("PAT_ALL"), "eq")
    sv_tl_slot_2 = pto.vsel(pto.vdup(pto.const(float.fromhex('-0x1.fffffap+127'), dtype=pto.f32), pto.pset_b32("PAT_ALL")), sv_tl_slot_2, eqw2)
    eqw3 = pto.vcmp(iv_tl_slot_3, wout_tl_slot_0, pto.pset_b32("PAT_ALL"), "eq")
    sv_tl_slot_3 = pto.vsel(pto.vdup(pto.const(float.fromhex('-0x1.fffffap+127'), dtype=pto.f32), pto.pset_b32("PAT_ALL")), sv_tl_slot_3, eqw3)
    pto.vsts(wout_tl_slot_0, pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.si32, "ub")), 256), pto.const(0), pto.pset_b32("PAT_VL1"), dist="NORM_B32")
  pto.set_flag("V", "MTE3", event_id=0)
  pto.wait_flag("V", "MTE3", event_id=0)
  pto.mte_ub_gm(pto.addptr(pto.castptr(buf_dyn_shmem, pto.ptr(pto.si32, "ub")), 256), IdxOut, 4, nburst=(1, 4, 4), l2_cache="naci")

