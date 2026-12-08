#include <tl_templates/ascend/common.h>
#include <tl_templates/ascend/debug.h>
__simt_vf__ __launch_bounds__(512) inline void main_kernel_simt_vf_0(__ubuf__ uint8_t* buf_dyn_shmem) {
  float4 v4s[4];
  float m = float(0x0p+0f/*0.000000e+00*/);
  float2 _;
    uint1 v_ = *(__ubuf__ uint1*)(((__ubuf__ half*)buf_dyn_shmem) + ((((int32_t)threadIdx.x) * 2) + 16384));
    ((float2*)(&_))[0] = __half22float2(((half2*)(&v_))[0]);
  float2 pair = _;
  ((__ubuf__ float*)buf_dyn_shmem)[(((int32_t)threadIdx.x) * 2)] = max(pair.x, (pair.x * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 1)] = max(pair.y, (pair.y * float(-0x1p+0f/*-1.000000e+00*/)));
  float2 __1;
    uint1 v__1 = *(__ubuf__ uint1*)(((__ubuf__ half*)buf_dyn_shmem) + ((((int32_t)threadIdx.x) * 2) + 17408));
    ((float2*)(&__1))[0] = __half22float2(((half2*)(&v__1))[0]);
  float2 pair_1 = __1;
  ((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 1024)] = max(pair_1.x, (pair_1.x * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 1025)] = max(pair_1.y, (pair_1.y * float(-0x1p+0f/*-1.000000e+00*/)));
  float2 __2;
    uint1 v__2 = *(__ubuf__ uint1*)(((__ubuf__ half*)buf_dyn_shmem) + ((((int32_t)threadIdx.x) * 2) + 18432));
    ((float2*)(&__2))[0] = __half22float2(((half2*)(&v__2))[0]);
  float2 pair_2 = __2;
  ((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 2048)] = max(pair_2.x, (pair_2.x * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 2049)] = max(pair_2.y, (pair_2.y * float(-0x1p+0f/*-1.000000e+00*/)));
  float2 __3;
    uint1 v__3 = *(__ubuf__ uint1*)(((__ubuf__ half*)buf_dyn_shmem) + ((((int32_t)threadIdx.x) * 2) + 19456));
    ((float2*)(&__3))[0] = __half22float2(((half2*)(&v__3))[0]);
  float2 pair_3 = __3;
  ((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 3072)] = max(pair_3.x, (pair_3.x * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 3073)] = max(pair_3.y, (pair_3.y * float(-0x1p+0f/*-1.000000e+00*/)));
  float2 __4;
    uint1 v__4 = *(__ubuf__ uint1*)(((__ubuf__ half*)buf_dyn_shmem) + ((((int32_t)threadIdx.x) * 2) + 20480));
    ((float2*)(&__4))[0] = __half22float2(((half2*)(&v__4))[0]);
  float2 pair_4 = __4;
  ((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 4096)] = max(pair_4.x, (pair_4.x * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 4097)] = max(pair_4.y, (pair_4.y * float(-0x1p+0f/*-1.000000e+00*/)));
  float2 __5;
    uint1 v__5 = *(__ubuf__ uint1*)(((__ubuf__ half*)buf_dyn_shmem) + ((((int32_t)threadIdx.x) * 2) + 21504));
    ((float2*)(&__5))[0] = __half22float2(((half2*)(&v__5))[0]);
  float2 pair_5 = __5;
  ((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 5120)] = max(pair_5.x, (pair_5.x * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 5121)] = max(pair_5.y, (pair_5.y * float(-0x1p+0f/*-1.000000e+00*/)));
  float2 __6;
    uint1 v__6 = *(__ubuf__ uint1*)(((__ubuf__ half*)buf_dyn_shmem) + ((((int32_t)threadIdx.x) * 2) + 22528));
    ((float2*)(&__6))[0] = __half22float2(((half2*)(&v__6))[0]);
  float2 pair_6 = __6;
  ((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 6144)] = max(pair_6.x, (pair_6.x * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 6145)] = max(pair_6.y, (pair_6.y * float(-0x1p+0f/*-1.000000e+00*/)));
  float2 __7;
    uint1 v__7 = *(__ubuf__ uint1*)(((__ubuf__ half*)buf_dyn_shmem) + ((((int32_t)threadIdx.x) * 2) + 23552));
    ((float2*)(&__7))[0] = __half22float2(((half2*)(&v__7))[0]);
  float2 pair_7 = __7;
  ((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 7168)] = max(pair_7.x, (pair_7.x * float(-0x1p+0f/*-1.000000e+00*/)));
  ((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 7169)] = max(pair_7.y, (pair_7.y * float(-0x1p+0f/*-1.000000e+00*/)));
  asc_syncthreads();
  #pragma unroll
  for (int32_t t4 = 0; t4 < 4; ++t4) {
    v4s[t4] = *(__ubuf__ float4*)(((__ubuf__ float*)buf_dyn_shmem) + ((((int32_t)threadIdx.x) * 16) + (t4 * 4)));
  }
  m = float(0x0p+0f/*0.000000e+00*/);
  for (int32_t t4_1 = 0; t4_1 < 4; ++t4_1) {
      float4 v__8 = v4s[t4_1];
    m = max(m, v__8.x);
      float4 v__9 = v4s[t4_1];
    m = max(m, v__9.y);
      float4 v__10 = v4s[t4_1];
    m = max(m, v__10.z);
      float4 v__11 = v4s[t4_1];
    m = max(m, v__11.w);
  }
  ((__ubuf__ float*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 16384)] = m;
  asc_syncthreads();
  float inv0 = (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 3) + 16384)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)));
  float inv1 = (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 3) + 16384)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 24576)] = ((half)(pair.x * inv0));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 24577)] = ((half)(pair.y * inv1));
  float inv0_1 = (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 3) + 16448)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)));
  float inv1_1 = (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 3) + 16448)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 25600)] = ((half)(pair_1.x * inv0_1));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 25601)] = ((half)(pair_1.y * inv1_1));
  float inv0_2 = (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 3) + 16512)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)));
  float inv1_2 = (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 3) + 16512)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 26624)] = ((half)(pair_2.x * inv0_2));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 26625)] = ((half)(pair_2.y * inv1_2));
  float inv0_3 = (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 3) + 16576)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)));
  float inv1_3 = (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 3) + 16576)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 27648)] = ((half)(pair_3.x * inv0_3));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 27649)] = ((half)(pair_3.y * inv1_3));
  float inv0_4 = (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 3) + 16640)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)));
  float inv1_4 = (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 3) + 16640)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 28672)] = ((half)(pair_4.x * inv0_4));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 28673)] = ((half)(pair_4.y * inv1_4));
  float inv0_5 = (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 3) + 16704)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)));
  float inv1_5 = (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 3) + 16704)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 29696)] = ((half)(pair_5.x * inv0_5));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 29697)] = ((half)(pair_5.y * inv1_5));
  float inv0_6 = (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 3) + 16768)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)));
  float inv1_6 = (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 3) + 16768)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 30720)] = ((half)(pair_6.x * inv0_6));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 30721)] = ((half)(pair_6.y * inv1_6));
  float inv0_7 = (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 3) + 16832)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)));
  float inv1_7 = (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[((((int32_t)threadIdx.x) >> 3) + 16832)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 31744)] = ((half)(pair_7.x * inv0_7));
  ((__ubuf__ half*)buf_dyn_shmem)[((((int32_t)threadIdx.x) * 2) + 31745)] = ((half)(pair_7.y * inv1_7));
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

