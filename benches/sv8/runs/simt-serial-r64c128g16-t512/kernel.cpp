#include <tl_templates/ascend/common.h>
#include <tl_templates/ascend/debug.h>
__simt_vf__ __launch_bounds__(512) inline void main_kernel_simt_vf_0(__ubuf__ uint8_t* buf_dyn_shmem) {
  float m = float(0x0p+0f/*0.000000e+00*/);
  m = float(0x0p+0f/*0.000000e+00*/);
  float vv = ((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) * 16)]);
  m = max(m, max(vv, (vv * float(-0x1p+0f/*-1.000000e+00*/))));
  float vv_1 = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 1)]);
  m = max(m, max(vv_1, (vv_1 * float(-0x1p+0f/*-1.000000e+00*/))));
  float vv_2 = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 2)]);
  m = max(m, max(vv_2, (vv_2 * float(-0x1p+0f/*-1.000000e+00*/))));
  float vv_3 = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 3)]);
  m = max(m, max(vv_3, (vv_3 * float(-0x1p+0f/*-1.000000e+00*/))));
  float vv_4 = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 4)]);
  m = max(m, max(vv_4, (vv_4 * float(-0x1p+0f/*-1.000000e+00*/))));
  float vv_5 = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 5)]);
  m = max(m, max(vv_5, (vv_5 * float(-0x1p+0f/*-1.000000e+00*/))));
  float vv_6 = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 6)]);
  m = max(m, max(vv_6, (vv_6 * float(-0x1p+0f/*-1.000000e+00*/))));
  float vv_7 = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 7)]);
  m = max(m, max(vv_7, (vv_7 * float(-0x1p+0f/*-1.000000e+00*/))));
  float vv_8 = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 8)]);
  m = max(m, max(vv_8, (vv_8 * float(-0x1p+0f/*-1.000000e+00*/))));
  float vv_9 = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 9)]);
  m = max(m, max(vv_9, (vv_9 * float(-0x1p+0f/*-1.000000e+00*/))));
  float vv_10 = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 10)]);
  m = max(m, max(vv_10, (vv_10 * float(-0x1p+0f/*-1.000000e+00*/))));
  float vv_11 = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 11)]);
  m = max(m, max(vv_11, (vv_11 * float(-0x1p+0f/*-1.000000e+00*/))));
  float vv_12 = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 12)]);
  m = max(m, max(vv_12, (vv_12 * float(-0x1p+0f/*-1.000000e+00*/))));
  float vv_13 = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 13)]);
  m = max(m, max(vv_13, (vv_13 * float(-0x1p+0f/*-1.000000e+00*/))));
  float vv_14 = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 14)]);
  m = max(m, max(vv_14, (vv_14 * float(-0x1p+0f/*-1.000000e+00*/))));
  float vv_15 = ((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 15)]);
  m = max(m, max(vv_15, (vv_15 * float(-0x1p+0f/*-1.000000e+00*/))));
  float inv = (float(0x1p+0f/*1.000000e+00*/) / max(m, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 8192)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) * 16)]) * inv));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 8193)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 1)]) * inv));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 8194)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 2)]) * inv));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 8195)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 3)]) * inv));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 8196)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 4)]) * inv));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 8197)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 5)]) * inv));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 8198)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 6)]) * inv));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 8199)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 7)]) * inv));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 8200)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 8)]) * inv));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 8201)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 9)]) * inv));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 8202)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 10)]) * inv));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 8203)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 11)]) * inv));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 8204)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 12)]) * inv));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 8205)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 13)]) * inv));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 8206)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 14)]) * inv));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 8207)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 16) + 15)]) * inv));
}

extern "C" __global__ __vector__ void main_kernel(__gm__ half* Out, __gm__ half* X) {
  asc_init();
  __ubuf__ uint8_t *buf_dyn_shmem = (__ubuf__ uint8_t *)0;
  asc_copy_gm2ub_align((__ubuf__ uint8_t*)((&(((__ubuf__ half*)buf_dyn_shmem)[0]))), (__gm__ uint8_t*)((&(X[0]))), 1, 16384, 0, 0, 0, static_cast<asc_load_l2_cache_mode>(0), 16384, 16384);
  asc_sync_notify(PIPE_MTE2, PIPE_V, static_cast<event_t>(0));
  asc_sync_wait(PIPE_MTE2, PIPE_V, static_cast<event_t>(0));
  asc_vf_call<main_kernel_simt_vf_0>(cce::dim3(512), buf_dyn_shmem);
  asc_sync_notify(PIPE_V, PIPE_MTE3, static_cast<event_t>(0));
  asc_sync_wait(PIPE_V, PIPE_MTE3, static_cast<event_t>(0));
  asc_copy_ub2gm_align((__gm__ uint8_t*)((&(Out[0]))), (__ubuf__ uint8_t*)((&(((__ubuf__ half*)buf_dyn_shmem)[8192]))), 1, 16384, static_cast<asc_store_l2_cache_mode>(4), 16384, 16384);
}

