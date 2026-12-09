#include <tl_templates/ascend/common.h>
#include <tl_templates/ascend/debug.h>
__simt_vf__ __launch_bounds__(512) inline void main_kernel_simt_vf_0(__ubuf__ uint8_t* buf_dyn_shmem) {
  float v = float(0x0p+0f/*0.000000e+00*/);
  float a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  a = float(0x0p+0f/*0.000000e+00*/);
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[(((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31))]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 16384)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 256)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_1 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 16640)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_1, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 512)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_2 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 16896)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_2, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 768)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_3 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 17152)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_3, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1024)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_4 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 17408)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_4, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1280)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_5 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 17664)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_5, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1536)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_6 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 17920)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_6, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1792)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_7 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 18176)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_7, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2048)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_8 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 18432)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_8, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2304)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_9 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 18688)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_9, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2560)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_10 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 18944)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_10, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2816)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_11 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 19200)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_11, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3072)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_12 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 19456)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_12, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3328)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_13 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 19712)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_13, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3584)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_14 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 19968)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_14, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3840)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_15 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 20224)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_15, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4096)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_16 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 20480)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_16, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4352)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_17 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 20736)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_17, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4608)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_18 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 20992)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_18, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4864)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_19 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 21248)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_19, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5120)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_20 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 21504)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_20, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5376)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_21 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 21760)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_21, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5632)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_22 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 22016)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_22, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5888)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_23 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 22272)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_23, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6144)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_24 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 22528)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_24, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6400)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_25 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 22784)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_25, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6656)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_26 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 23040)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_26, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6912)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_27 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 23296)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_27, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7168)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_28 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 23552)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_28, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7424)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_29 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 23808)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_29, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7680)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_30 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 24064)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_30, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7936)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_31 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 24320)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_31, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8192)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_32 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 24576)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_32, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8448)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_33 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 24832)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_33, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8704)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_34 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 25088)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_34, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8960)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_35 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 25344)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_35, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9216)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_36 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 25600)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_36, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9472)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_37 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 25856)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_37, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9728)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_38 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 26112)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_38, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9984)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_39 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 26368)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_39, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10240)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_40 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 26624)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_40, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10496)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_41 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 26880)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_41, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10752)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_42 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 27136)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_42, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11008)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_43 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 27392)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_43, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11264)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_44 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 27648)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_44, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11520)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_45 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 27904)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_45, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11776)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_46 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 28160)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_46, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12032)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_47 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 28416)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_47, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12288)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_48 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 28672)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_48, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12544)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_49 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 28928)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_49, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12800)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_50 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 29184)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_50, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13056)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_51 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 29440)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_51, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13312)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_52 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 29696)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_52, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13568)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_53 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 29952)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_53, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13824)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_54 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 30208)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_54, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14080)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_55 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 30464)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_55, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14336)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_56 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 30720)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_56, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14592)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_57 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 30976)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_57, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14848)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_58 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 31232)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_58, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15104)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_59 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 31488)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_59, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15360)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_60 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 31744)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_60, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15616)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_61 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 32000)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_61, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15872)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_62 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 32256)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_62, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 16128)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_63 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 32512)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_63, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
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

