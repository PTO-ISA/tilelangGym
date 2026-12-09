#include <tl_templates/ascend/common.h>
#include <tl_templates/ascend/debug.h>
__simt_vf__ __launch_bounds__(512) inline void main_kernel_simt_vf_0(__ubuf__ uint8_t* buf_dyn_shmem) {
  float4 v4s[4];
  float m = float(0x0p+0f/*0.000000e+00*/);
  ((__ubuf__ float*)buf_dyn_shmem)[((int32_t)threadIdx.x)] = max(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 16384)]), (((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 16384)]) * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 512)] = max(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 16896)]), (((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 16896)]) * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 1024)] = max(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 17408)]), (((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 17408)]) * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 1536)] = max(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 17920)]), (((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 17920)]) * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 2048)] = max(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 18432)]), (((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 18432)]) * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 2560)] = max(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 18944)]), (((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 18944)]) * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 3072)] = max(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 19456)]), (((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 19456)]) * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 3584)] = max(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 19968)]), (((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 19968)]) * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 4096)] = max(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 20480)]), (((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 20480)]) * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 4608)] = max(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 20992)]), (((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 20992)]) * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 5120)] = max(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 21504)]), (((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 21504)]) * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 5632)] = max(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 22016)]), (((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 22016)]) * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 6144)] = max(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 22528)]), (((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 22528)]) * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 6656)] = max(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 23040)]), (((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 23040)]) * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 7168)] = max(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 23552)]), (((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 23552)]) * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 7680)] = max(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 24064)]), (((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 24064)]) * float(-0x1p+0f/*-1.000000e+00*/)));
  asc_syncthreads();
  #pragma unroll
  for (int32_t t4 = 0; t4 < 4; ++t4) {
    v4s[t4] = *(__ubuf__ float4*)(((__ubuf__ float*)buf_dyn_shmem) + ((((int32_t)threadIdx.x) * 16) + (t4 * 4)));
  }
  m = float(0x0p+0f/*0.000000e+00*/);
  for (int32_t t4_1 = 0; t4_1 < 4; ++t4_1) {
      float4 v_ = v4s[t4_1];
    m = max(m, v_.x);
      float4 v__1 = v4s[t4_1];
    m = max(m, v__1.y);
      float4 v__2 = v4s[t4_1];
    m = max(m, v__2.z);
      float4 v__3 = v4s[t4_1];
    m = max(m, v__3.w);
  }
  ((__ubuf__ float*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 16384)] = m;
  asc_syncthreads();
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 24576)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 16384)]) * (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 4) + 16384)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 25088)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 16896)]) * (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 4) + 16416)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 25600)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 17408)]) * (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 4) + 16448)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 26112)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 17920)]) * (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 4) + 16480)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 26624)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 18432)]) * (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 4) + 16512)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 27136)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 18944)]) * (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 4) + 16544)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 27648)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 19456)]) * (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 4) + 16576)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 28160)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 19968)]) * (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 4) + 16608)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 28672)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 20480)]) * (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 4) + 16640)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 29184)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 20992)]) * (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 4) + 16672)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 29696)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 21504)]) * (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 4) + 16704)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 30208)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 22016)]) * (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 4) + 16736)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 30720)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 22528)]) * (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 4) + 16768)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 31232)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 23040)]) * (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 4) + 16800)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 31744)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 23552)]) * (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 4) + 16832)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 32256)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 24064)]) * (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 4) + 16864)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
}

extern "C" __global__ __vector__ void main_kernel(__gm__ half* Out, __gm__ half* X) {
  asc_init();
  __ubuf__ uint8_t *buf_dyn_shmem = (__ubuf__ uint8_t *)0;
  asc_copy_gm2ub_align((__ubuf__ uint8_t*)((&(((__ubuf__ half*)buf_dyn_shmem)[16384]))), (__gm__ uint8_t*)((&(X[0]))), 1, 16384, 0, 0, 0, static_cast<asc_load_l2_cache_mode>(0), 16384, 16384);
  asc_sync_notify(PIPE_MTE2, PIPE_V, static_cast<event_t>(0));
  asc_sync_wait(PIPE_MTE2, PIPE_V, static_cast<event_t>(0));
  asc_vf_call<main_kernel_simt_vf_0>(cce::dim3(512), buf_dyn_shmem);
  asc_sync_notify(PIPE_V, PIPE_MTE3, static_cast<event_t>(0));
  asc_sync_wait(PIPE_V, PIPE_MTE3, static_cast<event_t>(0));
  asc_copy_ub2gm_align((__gm__ uint8_t*)((&(Out[0]))), (__ubuf__ uint8_t*)((&(((__ubuf__ half*)buf_dyn_shmem)[24576]))), 1, 16384, static_cast<asc_store_l2_cache_mode>(4), 16384, 16384);
}

