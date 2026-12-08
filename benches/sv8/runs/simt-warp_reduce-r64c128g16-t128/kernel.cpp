#include <tl_templates/ascend/common.h>
#include <tl_templates/ascend/debug.h>
__simt_vf__ __launch_bounds__(128) inline void main_kernel_simt_vf_0(__ubuf__ uint8_t* buf_dyn_shmem) {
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
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 64)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_1 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8256)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_1, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 128)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_2 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8320)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_2, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 192)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_3 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8384)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_3, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 256)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_4 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8448)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_4, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 320)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_5 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8512)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_5, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 384)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_6 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8576)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_6, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 448)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_7 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8640)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_7, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 512)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_8 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8704)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_8, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 576)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_9 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8768)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_9, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 640)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_10 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8832)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_10, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 704)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_11 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8896)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_11, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 768)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_12 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8960)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_12, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 832)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_13 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9024)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_13, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 896)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_14 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9088)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_14, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 960)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_15 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9152)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_15, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1024)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_16 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9216)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_16, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1088)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_17 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9280)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_17, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1152)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_18 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9344)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_18, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1216)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_19 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9408)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_19, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1280)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_20 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9472)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_20, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1344)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_21 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9536)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_21, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1408)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_22 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9600)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_22, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1472)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_23 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9664)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_23, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1536)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_24 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9728)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_24, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1600)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_25 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9792)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_25, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1664)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_26 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9856)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_26, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1728)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_27 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9920)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_27, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1792)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_28 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 9984)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_28, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1856)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_29 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10048)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_29, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1920)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_30 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10112)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_30, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 1984)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_31 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10176)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_31, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2048)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_32 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10240)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_32, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2112)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_33 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10304)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_33, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2176)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_34 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10368)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_34, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2240)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_35 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10432)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_35, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2304)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_36 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10496)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_36, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2368)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_37 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10560)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_37, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2432)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_38 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10624)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_38, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2496)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_39 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10688)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_39, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2560)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_40 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10752)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_40, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2624)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_41 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10816)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_41, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2688)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_42 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10880)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_42, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2752)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_43 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 10944)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_43, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2816)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_44 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11008)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_44, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2880)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_45 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11072)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_45, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 2944)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_46 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11136)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_46, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3008)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_47 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11200)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_47, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3072)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_48 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11264)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_48, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3136)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_49 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11328)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_49, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3200)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_50 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11392)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_50, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3264)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_51 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11456)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_51, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3328)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_52 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11520)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_52, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3392)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_53 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11584)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_53, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3456)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_54 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11648)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_54, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3520)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_55 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11712)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_55, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3584)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_56 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11776)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_56, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3648)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_57 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11840)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_57, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3712)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_58 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11904)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_58, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3776)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_59 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 11968)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_59, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3840)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_60 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12032)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_60, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3904)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_61 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12096)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_61, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 3968)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_62 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12160)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_62, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4032)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_63 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12224)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_63, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4096)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_64 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12288)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_64, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4160)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_65 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12352)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_65, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4224)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_66 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12416)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_66, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4288)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_67 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12480)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_67, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4352)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_68 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12544)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_68, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4416)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_69 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12608)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_69, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4480)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_70 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12672)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_70, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4544)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_71 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12736)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_71, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4608)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_72 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12800)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_72, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4672)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_73 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12864)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_73, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4736)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_74 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12928)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_74, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4800)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_75 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 12992)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_75, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4864)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_76 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13056)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_76, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4928)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_77 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13120)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_77, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 4992)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_78 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13184)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_78, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5056)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_79 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13248)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_79, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5120)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_80 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13312)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_80, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5184)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_81 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13376)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_81, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5248)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_82 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13440)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_82, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5312)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_83 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13504)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_83, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5376)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_84 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13568)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_84, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5440)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_85 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13632)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_85, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5504)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_86 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13696)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_86, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5568)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_87 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13760)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_87, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5632)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_88 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13824)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_88, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5696)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_89 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13888)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_89, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5760)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_90 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 13952)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_90, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5824)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_91 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14016)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_91, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5888)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_92 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14080)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_92, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 5952)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_93 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14144)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_93, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6016)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_94 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14208)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_94, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6080)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_95 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14272)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_95, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6144)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_96 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14336)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_96, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6208)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_97 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14400)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_97, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6272)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_98 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14464)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_98, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6336)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_99 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14528)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_99, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6400)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_100 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14592)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_100, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6464)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_101 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14656)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_101, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6528)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_102 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14720)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_102, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6592)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_103 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14784)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_103, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6656)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_104 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14848)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_104, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6720)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_105 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14912)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_105, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6784)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_106 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 14976)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_106, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6848)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_107 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15040)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_107, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6912)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_108 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15104)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_108, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 6976)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_109 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15168)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_109, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7040)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_110 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15232)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_110, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7104)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_111 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15296)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_111, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7168)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_112 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15360)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_112, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7232)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_113 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15424)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_113, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7296)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_114 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15488)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_114, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7360)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_115 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15552)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_115, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7424)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_116 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15616)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_116, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7488)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_117 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15680)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_117, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7552)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_118 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15744)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_118, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7616)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_119 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15808)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_119, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7680)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_120 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15872)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_120, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7744)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_121 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 15936)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_121, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7808)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_122 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 16000)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_122, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7872)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_123 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 16064)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_123, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 7936)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_124 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 16128)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_124, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8000)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_125 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 16192)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_125, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8064)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_126 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 16256)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_126, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
  a = float(0x0p+0f/*0.000000e+00*/);
  v = float(0x0p+0f/*0.000000e+00*/);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    v = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 8128)]);
    a = max(v, (v * float(-0x1p+0f/*-1.000000e+00*/)));
  }
  float m_127 = asc_reduce_max(a);
  if ((((int32_t)threadIdx.x) & 31) < 16) {
    ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 16) + (((int32_t)threadIdx.x) & 31)) + 16320)] = ((half)(v * (float(0x1p+0f/*1.000000e+00*/) / max(m_127, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  }
}

extern "C" __global__ __vector__ void main_kernel(__gm__ half* Out, __gm__ half* X) {
  asc_init();
  __ubuf__ uint8_t *buf_dyn_shmem = (__ubuf__ uint8_t *)0;
  asc_copy_gm2ub_align((__ubuf__ uint8_t*)((&(((__ubuf__ half*)buf_dyn_shmem)[0]))), (__gm__ uint8_t*)((&(X[0]))), 1, 16384, 0, 0, 0, static_cast<asc_load_l2_cache_mode>(0), 16384, 16384);
  asc_sync_notify(PIPE_MTE2, PIPE_V, static_cast<event_t>(0));
  asc_sync_wait(PIPE_MTE2, PIPE_V, static_cast<event_t>(0));
  asc_vf_call<main_kernel_simt_vf_0>(cce::dim3(128), buf_dyn_shmem);
  asc_sync_notify(PIPE_V, PIPE_MTE3, static_cast<event_t>(0));
  asc_sync_wait(PIPE_V, PIPE_MTE3, static_cast<event_t>(0));
  asc_copy_ub2gm_align((__gm__ uint8_t*)((&(Out[0]))), (__ubuf__ uint8_t*)((&(((__ubuf__ half*)buf_dyn_shmem)[8192]))), 1, 16384, static_cast<asc_store_l2_cache_mode>(4), 16384, 16384);
}

