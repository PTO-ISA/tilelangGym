#include <tl_templates/ascend/common.h>
#include <tl_templates/ascend/debug.h>
__simt_vf__ __launch_bounds__(1024) inline void main_kernel_simt_vf_0(__ubuf__ uint8_t* buf_dyn_shmem) {
  float v_cur = float(0x0p+0f/*0.000000e+00*/);
  float v_nxt = float(0x0p+0f/*0.000000e+00*/);
  v_cur = float(0x0p+0f/*0.000000e+00*/);
  v_nxt = float(0x0p+0f/*0.000000e+00*/);
  v_cur = ((float)((__ubuf__ half*)buf_dyn_shmem)[((int32_t)threadIdx.x)]);
  v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 1024)]);
  float a = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m = asc_reduce_max(a);
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 8192)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  v_cur = v_nxt;
  v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 2048)]);
  float a_1 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_1 = asc_reduce_max(a_1);
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 9216)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_1, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  v_cur = v_nxt;
  v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 3072)]);
  float a_2 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_2 = asc_reduce_max(a_2);
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 10240)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_2, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  v_cur = v_nxt;
  v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 4096)]);
  float a_3 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_3 = asc_reduce_max(a_3);
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 11264)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_3, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  v_cur = v_nxt;
  v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 5120)]);
  float a_4 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_4 = asc_reduce_max(a_4);
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 12288)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_4, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  v_cur = v_nxt;
  v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 6144)]);
  float a_5 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_5 = asc_reduce_max(a_5);
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 13312)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_5, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  v_cur = v_nxt;
  v_nxt = ((float)((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 7168)]);
  float a_6 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_6 = asc_reduce_max(a_6);
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 14336)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_6, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  v_cur = v_nxt;
  float a_7 = max(v_cur, (v_cur * float(-0x1p+0f/*-1.000000e+00*/)));
  float m_7 = asc_reduce_max(a_7);
  ((__ubuf__ half*)buf_dyn_shmem)[(((int32_t)threadIdx.x) + 15360)] = ((half)(v_cur * (float(0x1p+0f/*1.000000e+00*/) / max(m_7, float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  v_cur = v_nxt;
}

extern "C" __global__ __vector__ void main_kernel(__gm__ half* Out, __gm__ half* X) {
  asc_init();
  __ubuf__ uint8_t *buf_dyn_shmem = (__ubuf__ uint8_t *)0;
  asc_copy_gm2ub_align((__ubuf__ uint8_t*)((&(((__ubuf__ half*)buf_dyn_shmem)[0]))), (__gm__ uint8_t*)((&(X[0]))), 1, 16384, 0, 0, 0, static_cast<asc_load_l2_cache_mode>(0), 16384, 16384);
  asc_sync_notify(PIPE_MTE2, PIPE_V, static_cast<event_t>(0));
  asc_sync_wait(PIPE_MTE2, PIPE_V, static_cast<event_t>(0));
  asc_vf_call<main_kernel_simt_vf_0>(cce::dim3(1024), buf_dyn_shmem);
  asc_sync_notify(PIPE_V, PIPE_MTE3, static_cast<event_t>(0));
  asc_sync_wait(PIPE_V, PIPE_MTE3, static_cast<event_t>(0));
  asc_copy_ub2gm_align((__gm__ uint8_t*)((&(Out[0]))), (__ubuf__ uint8_t*)((&(((__ubuf__ half*)buf_dyn_shmem)[8192]))), 1, 16384, static_cast<asc_store_l2_cache_mode>(4), 16384, 16384);
}

