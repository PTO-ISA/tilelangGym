#include <tl_templates/ascend/common.h>
#include <tl_templates/ascend/debug.h>
__simt_vf__ __launch_bounds__(512) inline void main_kernel_simt_vf_0(__ubuf__ uint8_t* buf_dyn_shmem) {
  float v_cur = float(0x0p+0f/*0.000000e+00*/);
  float v_nxt = float(0x0p+0f/*0.000000e+00*/);
  v_cur = float(0x0p+0f/*0.000000e+00*/);
  v_nxt = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_cur = ((float)((__ubuf__ half*)buf_dyn_shmem)[(((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31))]);
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 256)]);
  }
  float a = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 16384)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 512)]);
  }
  float a_1 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_1 = asc_reduce_max(a_1);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 16640)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_1, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 768)]);
  }
  float a_2 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_2 = asc_reduce_max(a_2);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 16896)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_2, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1024)]);
  }
  float a_3 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_3 = asc_reduce_max(a_3);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 17152)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_3, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1280)]);
  }
  float a_4 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_4 = asc_reduce_max(a_4);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 17408)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_4, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1536)]);
  }
  float a_5 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_5 = asc_reduce_max(a_5);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 17664)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_5, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1792)]);
  }
  float a_6 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_6 = asc_reduce_max(a_6);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 17920)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_6, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2048)]);
  }
  float a_7 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_7 = asc_reduce_max(a_7);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 18176)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_7, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2304)]);
  }
  float a_8 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_8 = asc_reduce_max(a_8);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 18432)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_8, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2560)]);
  }
  float a_9 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_9 = asc_reduce_max(a_9);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 18688)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_9, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2816)]);
  }
  float a_10 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_10 = asc_reduce_max(a_10);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 18944)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_10, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3072)]);
  }
  float a_11 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_11 = asc_reduce_max(a_11);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 19200)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_11, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3328)]);
  }
  float a_12 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_12 = asc_reduce_max(a_12);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 19456)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_12, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3584)]);
  }
  float a_13 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_13 = asc_reduce_max(a_13);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 19712)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_13, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3840)]);
  }
  float a_14 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_14 = asc_reduce_max(a_14);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 19968)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_14, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4096)]);
  }
  float a_15 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_15 = asc_reduce_max(a_15);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 20224)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_15, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4352)]);
  }
  float a_16 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_16 = asc_reduce_max(a_16);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 20480)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_16, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4608)]);
  }
  float a_17 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_17 = asc_reduce_max(a_17);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 20736)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_17, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4864)]);
  }
  float a_18 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_18 = asc_reduce_max(a_18);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 20992)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_18, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5120)]);
  }
  float a_19 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_19 = asc_reduce_max(a_19);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 21248)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_19, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5376)]);
  }
  float a_20 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_20 = asc_reduce_max(a_20);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 21504)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_20, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5632)]);
  }
  float a_21 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_21 = asc_reduce_max(a_21);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 21760)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_21, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5888)]);
  }
  float a_22 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_22 = asc_reduce_max(a_22);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 22016)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_22, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6144)]);
  }
  float a_23 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_23 = asc_reduce_max(a_23);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 22272)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_23, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6400)]);
  }
  float a_24 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_24 = asc_reduce_max(a_24);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 22528)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_24, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6656)]);
  }
  float a_25 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_25 = asc_reduce_max(a_25);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 22784)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_25, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6912)]);
  }
  float a_26 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_26 = asc_reduce_max(a_26);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 23040)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_26, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7168)]);
  }
  float a_27 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_27 = asc_reduce_max(a_27);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 23296)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_27, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7424)]);
  }
  float a_28 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_28 = asc_reduce_max(a_28);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 23552)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_28, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7680)]);
  }
  float a_29 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_29 = asc_reduce_max(a_29);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 23808)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_29, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7936)]);
  }
  float a_30 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_30 = asc_reduce_max(a_30);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 24064)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_30, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8192)]);
  }
  float a_31 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_31 = asc_reduce_max(a_31);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 24320)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_31, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8448)]);
  }
  float a_32 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_32 = asc_reduce_max(a_32);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 24576)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_32, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8704)]);
  }
  float a_33 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_33 = asc_reduce_max(a_33);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 24832)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_33, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8960)]);
  }
  float a_34 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_34 = asc_reduce_max(a_34);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 25088)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_34, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9216)]);
  }
  float a_35 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_35 = asc_reduce_max(a_35);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 25344)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_35, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9472)]);
  }
  float a_36 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_36 = asc_reduce_max(a_36);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 25600)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_36, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9728)]);
  }
  float a_37 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_37 = asc_reduce_max(a_37);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 25856)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_37, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9984)]);
  }
  float a_38 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_38 = asc_reduce_max(a_38);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 26112)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_38, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10240)]);
  }
  float a_39 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_39 = asc_reduce_max(a_39);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 26368)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_39, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10496)]);
  }
  float a_40 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_40 = asc_reduce_max(a_40);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 26624)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_40, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10752)]);
  }
  float a_41 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_41 = asc_reduce_max(a_41);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 26880)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_41, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11008)]);
  }
  float a_42 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_42 = asc_reduce_max(a_42);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 27136)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_42, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11264)]);
  }
  float a_43 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_43 = asc_reduce_max(a_43);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 27392)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_43, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11520)]);
  }
  float a_44 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_44 = asc_reduce_max(a_44);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 27648)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_44, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11776)]);
  }
  float a_45 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_45 = asc_reduce_max(a_45);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 27904)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_45, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12032)]);
  }
  float a_46 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_46 = asc_reduce_max(a_46);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 28160)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_46, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12288)]);
  }
  float a_47 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_47 = asc_reduce_max(a_47);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 28416)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_47, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12544)]);
  }
  float a_48 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_48 = asc_reduce_max(a_48);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 28672)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_48, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12800)]);
  }
  float a_49 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_49 = asc_reduce_max(a_49);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 28928)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_49, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13056)]);
  }
  float a_50 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_50 = asc_reduce_max(a_50);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 29184)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_50, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13312)]);
  }
  float a_51 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_51 = asc_reduce_max(a_51);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 29440)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_51, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13568)]);
  }
  float a_52 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_52 = asc_reduce_max(a_52);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 29696)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_52, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13824)]);
  }
  float a_53 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_53 = asc_reduce_max(a_53);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 29952)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_53, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14080)]);
  }
  float a_54 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_54 = asc_reduce_max(a_54);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 30208)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_54, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14336)]);
  }
  float a_55 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_55 = asc_reduce_max(a_55);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 30464)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_55, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14592)]);
  }
  float a_56 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_56 = asc_reduce_max(a_56);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 30720)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_56, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14848)]);
  }
  float a_57 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_57 = asc_reduce_max(a_57);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 30976)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_57, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15104)]);
  }
  float a_58 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_58 = asc_reduce_max(a_58);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 31232)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_58, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15360)]);
  }
  float a_59 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_59 = asc_reduce_max(a_59);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 31488)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_59, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15616)]);
  }
  float a_60 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_60 = asc_reduce_max(a_60);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 31744)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_60, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15872)]);
  }
  float a_61 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_61 = asc_reduce_max(a_61);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 32000)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_61, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 16128)]);
  }
  float a_62 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_62 = asc_reduce_max(a_62);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 32256)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_62, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
  float a_63 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_63 = asc_reduce_max(a_63);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 32512)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_63, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  v_cur = v_nxt;
}

extern "C" __global__ __vector__ void main_kernel(__gm__ half* Out, __gm__ half* X) {
  asc_init();
  __ubuf__ uint8_t *buf_dyn_shmem = (__ubuf__ uint8_t *)0;
  asc_copy_gm2ub_align((__ubuf__ uint8_t*)((&(((__ubuf__ half*)buf_dyn_shmem)[0]))), (__gm__ uint8_t*)((&(X[0]))), 1, 32768, 0, 0, 0, static_cast<asc_load_l2_cache_mode>(0), 32768, 32768);
  asc_sync_notify(PIPE_MTE2, PIPE_V, static_cast<event_t>(0));
  asc_sync_wait(PIPE_MTE2, PIPE_V, static_cast<event_t>(0));
  asc_vf_call<main_kernel_simt_vf_0>(cce::dim3(512), buf_dyn_shmem);
  asc_sync_notify(PIPE_V, PIPE_MTE3, static_cast<event_t>(0));
  asc_sync_wait(PIPE_V, PIPE_MTE3, static_cast<event_t>(0));
  asc_copy_ub2gm_align((__gm__ uint8_t*)((&(Out[0]))), (__ubuf__ uint8_t*)((&(((__ubuf__ half*)buf_dyn_shmem)[16384]))), 1, 32768, static_cast<asc_store_l2_cache_mode>(4), 32768, 32768);
}

