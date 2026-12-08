#include <tl_templates/ascend/common.h>
#include <tl_templates/ascend/debug.h>
__simt_vf__ __launch_bounds__(2048) inline void main_kernel_simt_vf_0(__ubuf__ uint8_t* buf_dyn_shmem) {
  float v0 = float(0x0p+0f/*0.000000e+00*/);
  float v1 = float(0x0p+0f/*0.000000e+00*/);
  float w0 = float(0x0p+0f/*0.000000e+00*/);
  float w1 = float(0x0p+0f/*0.000000e+00*/);
  float a = float(0x0p+0f/*0.000000e+00*/);
  v0 = float(0x0p+0f/*0.000000e+00*/);
  v1 = float(0x0p+0f/*0.000000e+00*/);
  w0 = float(0x0p+0f/*0.000000e+00*/);
  w1 = float(0x0p+0f/*0.000000e+00*/);
  a = float(0x0p+0f/*0.000000e+00*/);
  float2 _;
    uint1 v_ = *(__ubuf__ uint1*)(((__ubuf__ half*)buf_dyn_shmem) + (((((int32_t)threadIdx.x) >> 5) * 128) + ((((int32_t)threadIdx.x) & 31) * 2)));
    ((float2*)(&_))[0] = __half22float2(((half2*)(&v_))[0]);
  float2 pair = _;
  v0 = pair.x;
  v1 = pair.y;
  a = max(max(v0, (v0 * float(-0x1p+0f/*-1.000000e+00*/))), max(v1, (v1 * float(-0x1p+0f/*-1.000000e+00*/))));
  float2 __1;
    uint1 v__1 = *(__ubuf__ uint1*)(((__ubuf__ half*)buf_dyn_shmem) + ((((((int32_t)threadIdx.x) >> 5) * 128) + ((((int32_t)threadIdx.x) & 31) * 2)) + 64));
    ((float2*)(&__1))[0] = __half22float2(((half2*)(&v__1))[0]);
  float2 pair2 = __1;
  w0 = pair2.x;
  w1 = pair2.y;
  a = max(a, max(max(w0, (w0 * float(-0x1p+0f/*-1.000000e+00*/))), max(w1, (w1 * float(-0x1p+0f/*-1.000000e+00*/)))));
  float m = asc_reduce_max(a);
  ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 128) + ((((int32_t)threadIdx.x) & 31) * 2)) + 16384)] = ((half)(v0 * (float(0x1p+0f/*1.000000e+00*/) / max(m, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 128) + ((((int32_t)threadIdx.x) & 31) * 2)) + 16385)] = ((half)(v1 * (float(0x1p+0f/*1.000000e+00*/) / max(m, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 128) + ((((int32_t)threadIdx.x) & 31) * 2)) + 16448)] = ((half)(w0 * (float(0x1p+0f/*1.000000e+00*/) / max(m, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 128) + ((((int32_t)threadIdx.x) & 31) * 2)) + 16449)] = ((half)(w1 * (float(0x1p+0f/*1.000000e+00*/) / max(m, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  float2 __2;
    uint1 v__2 = *(__ubuf__ uint1*)(((__ubuf__ half*)buf_dyn_shmem) + ((((((int32_t)threadIdx.x) >> 5) * 128) + ((((int32_t)threadIdx.x) & 31) * 2)) + 8192));
    ((float2*)(&__2))[0] = __half22float2(((half2*)(&v__2))[0]);
  float2 pair_1 = __2;
  v0 = pair_1.x;
  v1 = pair_1.y;
  a = max(max(v0, (v0 * float(-0x1p+0f/*-1.000000e+00*/))), max(v1, (v1 * float(-0x1p+0f/*-1.000000e+00*/))));
  float2 __3;
    uint1 v__3 = *(__ubuf__ uint1*)(((__ubuf__ half*)buf_dyn_shmem) + ((((((int32_t)threadIdx.x) >> 5) * 128) + ((((int32_t)threadIdx.x) & 31) * 2)) + 8256));
    ((float2*)(&__3))[0] = __half22float2(((half2*)(&v__3))[0]);
  float2 pair2_1 = __3;
  w0 = pair2_1.x;
  w1 = pair2_1.y;
  a = max(a, max(max(w0, (w0 * float(-0x1p+0f/*-1.000000e+00*/))), max(w1, (w1 * float(-0x1p+0f/*-1.000000e+00*/)))));
  float m_1 = asc_reduce_max(a);
  ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 128) + ((((int32_t)threadIdx.x) & 31) * 2)) + 24576)] = ((half)(v0 * (float(0x1p+0f/*1.000000e+00*/) / max(m_1, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 128) + ((((int32_t)threadIdx.x) & 31) * 2)) + 24577)] = ((half)(v1 * (float(0x1p+0f/*1.000000e+00*/) / max(m_1, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 128) + ((((int32_t)threadIdx.x) & 31) * 2)) + 24640)] = ((half)(w0 * (float(0x1p+0f/*1.000000e+00*/) / max(m_1, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  ((__ubuf__ half*)buf_dyn_shmem)[((((((int32_t)threadIdx.x) >> 5) * 128) + ((((int32_t)threadIdx.x) & 31) * 2)) + 24641)] = ((half)(w1 * (float(0x1p+0f/*1.000000e+00*/) / max(m_1, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
}

extern "C" __global__ __vector__ void main_kernel(__gm__ half* Out, __gm__ half* X) {
  asc_init();
  __ubuf__ uint8_t *buf_dyn_shmem = (__ubuf__ uint8_t *)0;
  asc_copy_gm2ub_align((__ubuf__ uint8_t*)((&(((__ubuf__ half*)buf_dyn_shmem)[0]))), (__gm__ uint8_t*)((&(X[0]))), 1, 32768, 0, 0, 0, static_cast<asc_load_l2_cache_mode>(0), 32768, 32768);
  asc_sync_notify(PIPE_MTE2, PIPE_V, static_cast<event_t>(0));
  asc_sync_wait(PIPE_MTE2, PIPE_V, static_cast<event_t>(0));
  asc_vf_call<main_kernel_simt_vf_0>(cce::dim3(2048), buf_dyn_shmem);
  asc_sync_notify(PIPE_V, PIPE_MTE3, static_cast<event_t>(0));
  asc_sync_wait(PIPE_V, PIPE_MTE3, static_cast<event_t>(0));
  asc_copy_ub2gm_align((__gm__ uint8_t*)((&(Out[0]))), (__ubuf__ uint8_t*)((&(((__ubuf__ half*)buf_dyn_shmem)[16384]))), 1, 32768, static_cast<asc_store_l2_cache_mode>(4), 32768, 32768);
}

