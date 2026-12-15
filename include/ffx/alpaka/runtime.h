// Copyright 2026 Lukasz Michalski

#pragma once

#include <alpaka/alpaka.hpp>

#include "ffx/alpaka/config.h"

#ifdef ALPAKA_ACC_GPU_CUDA_ENABLED

namespace ffx_cuda_async {

  using Platform = alpaka::PlatformCudaRt;
  using Device = alpaka::DevCudaRt;
  using Queue = alpaka::QueueCudaRtNonBlocking;
  using Event = alpaka::EventCudaRt;

  template <typename TDim>
  using Acc = alpaka::AccGpuCudaRt<TDim, ffx::Idx>;
  using Acc1D = Acc<ffx::Dim1D>;
  using Acc2D = Acc<ffx::Dim2D>;
  using Acc3D = Acc<ffx::Dim3D>;

}  // namespace ffx_cuda_async

#endif  // ALPAKA_ACC_GPU_CUDA_ENABLED

#ifdef ALPAKA_ACC_GPU_HIP_ENABLED

namespace ffx_hip_async {

  using Platform = alpaka::PlatformHipRt;
  using Device = alpaka::DevHipRt;
  using Queue = alpaka::QueueHipRtNonBlocking;
  using Event = alpaka::EventHipRt;

  template <typename TDim>
  using Acc = alpaka::AccGpuHipRt<TDim, ffx::Idx>;
  using Acc1D = Acc<ffx::Dim1D>;
  using Acc2D = Acc<ffx::Dim2D>;
  using Acc3D = Acc<ffx::Dim3D>;

}  // namespace ffx_hip_async

#endif  // ALPAKA_ACC_GPU_HIP_ENABLED

#ifdef ALPAKA_ACC_CPU_B_TBB_T_SEQ_ENABLED

namespace ffx_tbb_async {

  using Platform = alpaka::PlatformCpu;
  using Device = alpaka::DevCpu;
  using Queue = alpaka::QueueCpuNonBlocking;
  using Event = alpaka::EventCpu;

  template <typename TDim>
  using Acc = alpaka::AccCpuTbbBlocks<TDim, ffx::Idx>;
  using Acc1D = Acc<ffx::Dim1D>;
  using Acc2D = Acc<ffx::Dim2D>;
  using Acc3D = Acc<ffx::Dim3D>;

}  // namespace ffx_tbb_async

#endif  // ALPAKA_ACC_CPU_B_TBB_T_SEQ_ENABLED

#ifdef ALPAKA_ACC_CPU_B_OMP2_T_SEQ_ENABLED

namespace ffx_omp2_async {

  using Platform = alpaka::PlatformCpu;
  using Device = alpaka::DevCpu;
  using Queue = alpaka::QueueCpuBlocking;
  using Event = alpaka::EventCpu;

  template <typename TDim>
  using Acc = alpaka::AccCpuOmp2Blocks<TDim, ffx::Idx>;
  using Acc1D = Acc<ffx::Dim1D>;
  using Acc2D = Acc<ffx::Dim2D>;
  using Acc3D = Acc<ffx::Dim3D>;

}  // namespace ffx_omp2_async

#endif  // ALPAKA_ACC_CPU_B_OMP2_T_SEQ_ENABLED

#ifdef ALPAKA_ACC_CPU_B_SEQ_T_SEQ_ENABLED

namespace ffx_serial_sync {

  using Platform = alpaka::PlatformCpu;
  using Device = alpaka::DevCpu;
  using Queue = alpaka::QueueCpuBlocking;
  using Event = alpaka::EventCpu;

  template <typename TDim>
  using Acc = alpaka::AccCpuSerial<TDim, ffx::Idx>;
  using Acc1D = Acc<ffx::Dim1D>;
  using Acc2D = Acc<ffx::Dim2D>;
  using Acc3D = Acc<ffx::Dim3D>;

}  // namespace ffx_serial_sync

#endif  // ALPAKA_ACC_CPU_B_SEQ_T_SEQ_ENABLED

// Set ffx to the highest-priority enabled backend exactly once.
// Alpaka always enables ALPAKA_ACC_CPU_B_SEQ_T_SEQ_ENABLED alongside every
// other CPU backend, so using a single elif chain avoids redefinition warnings.
#ifdef ALPAKA_ACC_GPU_CUDA_ENABLED
#define ffx_runtime ffx_cuda_async
#elif defined(ALPAKA_ACC_GPU_HIP_ENABLED)
#define ffx_runtime ffx_hip_async
#elif defined(ALPAKA_ACC_CPU_B_TBB_T_SEQ_ENABLED)
#define ffx_runtime ffx_tbb_async
#elif defined(ALPAKA_ACC_CPU_B_OMP2_T_SEQ_ENABLED)
#define ffx_runtime ffx_omp2_async
#elif defined(ALPAKA_ACC_CPU_B_SEQ_T_SEQ_ENABLED)
#define ffx_runtime ffx_serial_sync
#endif
