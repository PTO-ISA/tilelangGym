#include <tl_templates/ascend/common.h>
#include <tl_templates/ascend/debug.h>
__simt_vf__ __launch_bounds__(256) inline void main_kernel_simt_vf_0(__ubuf__ uint8_t* buf_dyn_shmem) {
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
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8192)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 128)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_1 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8320)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_1, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 256)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_2 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8448)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_2, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 384)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_3 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8576)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_3, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 512)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_4 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8704)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_4, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 640)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_5 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8832)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_5, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 768)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_6 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8960)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_6, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 896)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_7 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9088)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_7, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1024)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_8 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9216)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_8, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1152)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_9 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9344)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_9, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1280)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_10 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9472)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_10, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1408)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_11 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9600)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_11, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1536)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_12 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9728)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_12, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1664)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_13 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9856)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_13, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1792)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_14 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9984)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_14, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1920)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_15 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10112)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_15, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2048)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_16 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10240)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_16, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2176)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_17 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10368)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_17, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2304)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_18 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10496)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_18, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2432)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_19 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10624)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_19, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2560)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_20 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10752)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_20, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2688)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_21 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10880)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_21, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2816)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_22 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11008)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_22, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2944)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_23 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11136)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_23, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3072)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_24 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11264)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_24, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3200)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_25 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11392)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_25, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3328)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_26 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11520)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_26, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3456)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_27 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11648)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_27, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3584)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_28 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11776)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_28, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3712)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_29 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11904)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_29, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3840)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_30 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12032)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_30, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3968)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_31 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12160)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_31, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4096)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_32 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12288)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_32, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4224)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_33 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12416)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_33, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4352)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_34 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12544)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_34, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4480)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_35 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12672)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_35, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4608)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_36 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12800)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_36, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4736)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_37 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12928)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_37, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4864)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_38 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13056)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_38, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4992)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_39 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13184)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_39, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5120)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_40 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13312)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_40, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5248)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_41 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13440)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_41, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5376)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_42 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13568)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_42, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5504)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_43 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13696)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_43, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5632)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_44 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13824)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_44, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5760)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_45 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13952)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_45, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5888)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_46 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14080)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_46, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6016)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_47 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14208)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_47, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6144)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_48 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14336)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_48, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6272)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_49 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14464)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_49, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6400)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_50 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14592)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_50, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6528)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_51 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14720)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_51, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6656)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_52 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14848)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_52, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6784)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_53 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14976)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_53, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6912)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_54 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15104)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_54, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7040)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_55 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15232)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_55, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7168)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_56 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15360)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_56, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7296)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_57 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15488)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_57, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7424)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_58 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15616)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_58, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7552)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_59 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15744)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_59, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7680)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_60 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15872)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_60, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7808)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_61 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 16000)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_61, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7936)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_62 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 16128)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_62, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8064)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_63 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 16256)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_63, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
}

extern "C" __global__ __vector__ void main_kernel(__gm__ half* Out, __gm__ half* X) {
  asc_init();
  __ubuf__ uint8_t *buf_dyn_shmem = (__ubuf__ uint8_t *)0;
  asc_copy_gm2ub_align((__ubuf__ uint8_t*)((&(((__ubuf__ half*)buf_dyn_shmem)[0]))), (__gm__ uint8_t*)((&(X[0]))), 1, 16384, 0, 0, 0, static_cast<asc_load_l2_cache_mode>(0), 16384, 16384);
  asc_sync_notify(PIPE_MTE2, PIPE_V, static_cast<event_t>(0));
  asc_sync_wait(PIPE_MTE2, PIPE_V, static_cast<event_t>(0));
  asc_vf_call<main_kernel_simt_vf_0>(cce::dim3(256), buf_dyn_shmem);
  asc_sync_notify(PIPE_V, PIPE_MTE3, static_cast<event_t>(0));
  asc_sync_wait(PIPE_V, PIPE_MTE3, static_cast<event_t>(0));
  asc_copy_ub2gm_align((__gm__ uint8_t*)((&(Out[0]))), (__ubuf__ uint8_t*)((&(((__ubuf__ half*)buf_dyn_shmem)[8192]))), 1, 16384, static_cast<asc_store_l2_cache_mode>(4), 16384, 16384);
}

