#include <tl_templates/ascend/common.h>
#include <tl_templates/ascend/debug.h>
__simt_vf__ __launch_bounds__(512) inline void main_kernel_simt_vf_0(__ubuf__ uint8_t* buf_dyn_shmem, int32_t piece_i) {
  float m = float(0x0p+0f/*0.000000e+00*/);
  float m_1 = float(0x0p+0f/*0.000000e+00*/);
  ((__ubuf__ float*)buf_dyn_shmem)[((piece_i * 1024) + ((int32_t)threadIdx.x))] = max(((float)((__ubuf__ half*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 16384)]), (((float)((__ubuf__ half*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 16384)]) * float(-0x1p+0f/*-1.000000e+00*/)));
  asc_syncthreads();
  ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 512)] = max(((float)((__ubuf__ half*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 16896)]), (((float)((__ubuf__ half*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 16896)]) * float(-0x1p+0f/*-1.000000e+00*/)));
  asc_syncthreads();
  asc_syncthreads();
  if ((((int32_t)threadIdx.x) % 16) == 0) {
    m = float(0x0p+0f/*0.000000e+00*/);
    m = max(m, ((__ubuf__ float*)buf_dyn_shmem)[((piece_i * 1024) + ((int32_t)threadIdx.x))]);
    m = max(m, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 1)]);
    m = max(m, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 2)]);
    m = max(m, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 3)]);
    m = max(m, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 4)]);
    m = max(m, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 5)]);
    m = max(m, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 6)]);
    m = max(m, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 7)]);
    m = max(m, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 8)]);
    m = max(m, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 9)]);
    m = max(m, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 10)]);
    m = max(m, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 11)]);
    m = max(m, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 12)]);
    m = max(m, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 13)]);
    m = max(m, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 14)]);
    m = max(m, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 15)]);
    ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 64) + (((int32_t)threadIdx.x) >> 4)) + 16384)] = m;
    m_1 = float(0x0p+0f/*0.000000e+00*/);
    m_1 = max(m_1, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 512)]);
    m_1 = max(m_1, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 513)]);
    m_1 = max(m_1, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 514)]);
    m_1 = max(m_1, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 515)]);
    m_1 = max(m_1, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 516)]);
    m_1 = max(m_1, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 517)]);
    m_1 = max(m_1, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 518)]);
    m_1 = max(m_1, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 519)]);
    m_1 = max(m_1, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 520)]);
    m_1 = max(m_1, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 521)]);
    m_1 = max(m_1, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 522)]);
    m_1 = max(m_1, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 523)]);
    m_1 = max(m_1, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 524)]);
    m_1 = max(m_1, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 525)]);
    m_1 = max(m_1, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 526)]);
    m_1 = max(m_1, ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 527)]);
    ((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 64) + (((int32_t)threadIdx.x) >> 4)) + 16416)] = m_1;
  }
  asc_syncthreads();
  ((__ubuf__ half*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 24576)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 16384)]) * (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 64) + (((int32_t)threadIdx.x) >> 4)) + 16384)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
  asc_syncthreads();
  ((__ubuf__ half*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 25088)] = ((half)(((float)((__ubuf__ half*)buf_dyn_shmem)[(((piece_i * 1024) + ((int32_t)threadIdx.x)) + 16896)]) * (float(0x1p+0f/*1.000000e+00*/) / max(((__ubuf__ float*)buf_dyn_shmem)[(((piece_i * 64) + (((int32_t)threadIdx.x) >> 4)) + 16416)], float(0x1.0c6f7a0b5ed8dp-20f/*1.000000e-06*/)))));
}

extern "C" __global__ __vector__ void main_kernel(__gm__ half* Out, __gm__ half* X) {
  asc_init();
  __ubuf__ uint8_t *buf_dyn_shmem = (__ubuf__ uint8_t *)0;
  asc_copy_gm2ub_align((__ubuf__ uint8_t*)((&(((__ubuf__ half*)buf_dyn_shmem)[16384]))), (__gm__ uint8_t*)((&(X[0]))), 1, 16384, 0, 0, 0, static_cast<asc_load_l2_cache_mode>(0), 16384, 16384);
  asc_sync_notify(PIPE_MTE2, PIPE_V, static_cast<event_t>(0));
  for (int32_t piece_i = 0; piece_i < 8; ++piece_i) {
    if (piece_i == 0) {
      asc_sync_wait(PIPE_MTE2, PIPE_V, static_cast<event_t>(0));
    }
    asc_vf_call<main_kernel_simt_vf_0>(cce::dim3(512), buf_dyn_shmem, piece_i);
    if (piece_i == 7) {
      asc_sync_notify(PIPE_V, PIPE_MTE3, static_cast<event_t>(0));
    }
  }
  asc_sync_wait(PIPE_V, PIPE_MTE3, static_cast<event_t>(0));
  asc_copy_ub2gm_align((__gm__ uint8_t*)((&(Out[0]))), (__ubuf__ uint8_t*)((&(((__ubuf__ half*)buf_dyn_shmem)[24576]))), 1, 16384, static_cast<asc_store_l2_cache_mode>(4), 16384, 16384);
}

