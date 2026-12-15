cmake_minimum_required(VERSION 4.5)
project(
  ffx
  VERSION 1.0.0
  LANGUAGES CXX)

if (PROJECT_IS_TOP_LEVEL)
  set(CMAKE_CXX_STANDARD 20)
  set(CMAKE_CXX_STANDARD_REQUIRED ON)
  set(CMAKE_CXX_EXTENSIONS OFF)
  set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
  set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
endif ()

include(CMakeDependentOption)
include(CMakePackageConfigHelpers)
include(GNUInstallDirs)

option(BUILD_TESTING "Build tests" ${PROJECT_IS_TOP_LEVEL})
cmake_dependent_option(
  FFX_INSTALL_ALPAKA
  "Install bundled alpaka alongside ffx"
  ON
  "PROJECT_IS_TOP_LEVEL"
  OFF)

option(FFX_ACC_CPU_B_SEQ_T_SEQ_ENABLED "Enable CPU Serial backend" ON)
option(FFX_ACC_CPU_B_TBB_T_SEQ_ENABLED "Enable CPU Intel TBB backend" ON)
option(FFX_ACC_CPU_B_OMP2_T_SEQ_ENABLED "Enable CPU OpenMP backend" ON)
option(FFX_ACC_GPU_CUDA_ENABLED "Enable GPU NVIDIA CUDA backend" ON)
option(FFX_ACC_GPU_HIP_ENABLED "Enable GPU AMD ROCm/HIP backend" ON)

find_package(Boost 1.71 REQUIRED COMPONENTS atomic)

add_library(ffx INTERFACE)
add_library(ffx::ffx ALIAS ffx)

add_subdirectory(third_party)

target_link_libraries(ffx INTERFACE alpaka::alpaka Boost::atomic)
target_include_directories(ffx INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
                                         $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)

if (BUILD_TESTING AND CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
  enable_testing()
  add_subdirectory(test)
endif ()

set(FFX_INSTALL_CMAKEDIR
    "${CMAKE_INSTALL_LIBDIR}/cmake/ffx"
    CACHE STRING "Installation directory for CMake package config files")

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

install(
  TARGETS ffx
  EXPORT ffxTargets
  INCLUDES
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

install(
  EXPORT ffxTargets
  FILE ffxTargets.cmake
  NAMESPACE ffx::
  DESTINATION ${FFX_INSTALL_CMAKEDIR})

write_basic_package_version_file(
  "${CMAKE_CURRENT_BINARY_DIR}/ffxConfigVersion.cmake"
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion)

configure_package_config_file(
  "${CMAKE_CURRENT_SOURCE_DIR}/cmake/ffxConfig.cmake.in"
  "${CMAKE_CURRENT_BINARY_DIR}/ffxConfig.cmake" INSTALL_DESTINATION ${FFX_INSTALL_CMAKEDIR})

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/ffxConfig.cmake"
              "${CMAKE_CURRENT_BINARY_DIR}/ffxConfigVersion.cmake"
        DESTINATION ${FFX_INSTALL_CMAKEDIR})
