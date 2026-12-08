#include <tl_templates/ascend/common.h>
#include <tl_templates/ascend/debug.h>
__simt_vf__ __launch_bounds__(1024) inline void main_kernel_simt_vf_0(__ubuf__ uint8_t* buf_dyn_shmem) {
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
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 512)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_1 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 16896)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_1, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1024)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_2 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 17408)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_2, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1536)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_3 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 17920)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_3, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2048)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_4 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 18432)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_4, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2560)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_5 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 18944)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_5, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3072)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_6 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 19456)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_6, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3584)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_7 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 19968)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_7, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4096)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_8 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 20480)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_8, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4608)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_9 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 20992)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_9, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5120)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_10 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 21504)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_10, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5632)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_11 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 22016)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_11, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6144)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_12 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 22528)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_12, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6656)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_13 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 23040)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_13, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7168)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_14 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 23552)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_14, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7680)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_15 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 24064)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_15, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8192)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_16 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 24576)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_16, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8704)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_17 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 25088)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_17, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9216)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_18 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 25600)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_18, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9728)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_19 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 26112)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_19, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10240)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_20 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 26624)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_20, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10752)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_21 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 27136)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_21, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11264)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_22 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 27648)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_22, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11776)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_23 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 28160)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_23, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12288)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_24 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 28672)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_24, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12800)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_25 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 29184)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_25, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13312)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_26 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 29696)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_26, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13824)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_27 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 30208)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_27, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14336)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_28 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 30720)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_28, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14848)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_29 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 31232)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_29, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15360)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_30 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 31744)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_30, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15872)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_31 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 32256)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_31, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
}

extern "C" __global__ __vector__ void main_kernel(__gm__ half* Out, __gm__ half* X) {
  asc_init();
  __ubuf__ uint8_t *buf_dyn_shmem = (__ubuf__ uint8_t *)0;
  asc_copy_gm2ub_align((__ubuf__ uint8_t*)((&(((__ubuf__ half*)buf_dyn_shmem)[0]))), (__gm__ uint8_t*)((&(X[0]))), 1, 32768, 0, 0, 0, static_cast<asc_load_l2_cache_mode>(0), 32768, 32768);
  asc_sync_notify(PIPE_MTE2, PIPE_V, static_cast<event_t>(0));
  asc_sync_wait(PIPE_MTE2, PIPE_V, static_cast<event_t>(0));
  asc_vf_call<main_kernel_simt_vf_0>(cce::dim3(1024), buf_dyn_shmem);
  asc_sync_notify(PIPE_V, PIPE_MTE3, static_cast<event_t>(0));
  asc_sync_wait(PIPE_V, PIPE_MTE3, static_cast<event_t>(0));
  asc_copy_ub2gm_align((__gm__ uint8_t*)((&(Out[0]))), (__ubuf__ uint8_t*)((&(((__ubuf__ half*)buf_dyn_shmem)[16384]))), 1, 32768, static_cast<asc_store_l2_cache_mode>(4), 32768, 32768);
}

