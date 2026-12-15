[![CI](https://github.com/lukaszmichalskii/ffx/actions/workflows/ffx.yml/badge.svg)](https://github.com/lukaszmichalskii/ffx/actions/workflows/ffx.yml)

<h3><b>Foundations for Framework eXtensions (ffx)</b></h3>

**ffx** is a header-only single-source performance-portability abstraction layer. Designed to simplify high-performance heterogeneous parallel computing research and rapid prototyping.

ffx is built on top of [alpaka](https://github.com/alpaka-group/alpaka) and supports the following backends,
each of which can be toggled independently:

| CMake option                       | Backend          |
|------------------------------------|------------------|
| `FFX_ACC_CPU_B_SEQ_T_SEQ_ENABLED`  | CPU serial       |
| `FFX_ACC_CPU_B_TBB_T_SEQ_ENABLED`  | CPU Intel TBB    |
| `FFX_ACC_CPU_B_OMP2_T_SEQ_ENABLED` | CPU OpenMP       |
| `FFX_ACC_GPU_CUDA_ENABLED`         | GPU NVIDIA CUDA  |
| `FFX_ACC_GPU_HIP_ENABLED`          | GPU AMD ROCm/HIP |

> **Note:** Core of this library is distilled from the [cms-sw/cmssw](https://github.com/cms-sw/cmssw) repository (the alpaka-based heterogeneous-computing utilities developed by the CMS Collaboration and contributors).

