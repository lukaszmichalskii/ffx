if (NOT FFX_ACC_GPU_CUDA_ENABLED)
  message(STATUS "FFX_ACC_GPU_CUDA_ENABLED is disabled, skipping CUDA tests.")
  return()
endif ()

if (NOT CMAKE_CUDA_COMPILER AND EXISTS "/usr/local/cuda/bin/nvcc")
  set(CMAKE_CUDA_COMPILER "/usr/local/cuda/bin/nvcc")
endif ()

set(CMAKE_CUDA_HOST_COMPILER ${CMAKE_CXX_COMPILER})

check_language(CUDA)
if (CMAKE_CUDA_COMPILER)
  message(STATUS "FFX_ACC_GPU_CUDA_ENABLED is enabled, using CUDA compiler: ${CMAKE_CUDA_COMPILER}")
else ()
  message(
    WARNING
      "FFX_ACC_GPU_CUDA_ENABLED is enabled, but no CUDA compiler was found. Disabling CUDA backend."
  )
  return()
endif ()

enable_language(CUDA)

if (NOT DEFINED CMAKE_CUDA_STANDARD)
  set(CMAKE_CUDA_STANDARD 23)
  set(CMAKE_CUDA_STANDARD_REQUIRED ON)
  set(CMAKE_CUDA_EXTENSIONS OFF)
endif ()

foreach (test ${TESTS})
  get_filename_component(file_name ${test} NAME_WE)
  set(TARGET_NAME "${file_name}_cuda")

  add_executable(${TARGET_NAME} ${test})
  target_link_libraries(${TARGET_NAME} PRIVATE ffx::ffx GTest::gtest GTest::gtest_main)

  set_source_files_properties(${test} PROPERTIES LANGUAGE CUDA)
  target_compile_definitions(${TARGET_NAME} PRIVATE ALPAKA_ACC_GPU_CUDA_ENABLED)
  target_compile_options(${TARGET_NAME} PRIVATE --expt-relaxed-constexpr --expt-extended-lambda)
  set_target_properties(${TARGET_NAME} PROPERTIES CUDA_SEPARABLE_COMPILATION ON)
  set_target_properties(${TARGET_NAME} PROPERTIES CUDA_ARCHITECTURES 120)

  set_target_properties(${TARGET_NAME} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
  set_target_properties(${TARGET_NAME} PROPERTIES OUTPUT_NAME ${TARGET_NAME})

  gtest_discover_tests(
    ${TARGET_NAME}
    TEST_PREFIX "cuda."
    PROPERTIES LABELS
               "cuda"
               DISCOVERY_MODE
               PRE_TEST
               RESOURCE_LOCK
               gpu)
endforeach ()
