if (NOT FFX_ACC_GPU_HIP_ENABLED)
  message(STATUS "FFX_ACC_GPU_HIP_ENABLED is disabled, skipping HIP tests.")
  return()
endif ()

if (NOT CMAKE_HIP_COMPILER AND EXISTS "/opt/rocm/llvm/bin/clang++")
  set(CMAKE_HIP_COMPILER "/opt/rocm/llvm/bin/clang++")
endif ()

check_language(HIP)
if (CMAKE_HIP_COMPILER)
  message(STATUS "FFX_ACC_GPU_HIP_ENABLED is enabled, using HIP compiler: ${CMAKE_HIP_COMPILER}")
else ()
  message(
    WARNING
      "FFX_ACC_GPU_HIP_ENABLED is enabled, but no HIP compiler was found. Disabling ROCm/HIP backend."
  )
  return()
endif ()

enable_language(HIP)

foreach (test ${TESTS})
  get_filename_component(file_name ${test} NAME_WE)
  set(TARGET_NAME "${file_name}_hip")

  add_executable(${TARGET_NAME} ${test})
  target_link_libraries(${TARGET_NAME} PRIVATE ffx::ffx GTest::gtest GTest::gtest_main)

  set_source_files_properties(${test} PROPERTIES LANGUAGE HIP)
  target_compile_definitions(${TARGET_NAME} PRIVATE ALPAKA_ACC_GPU_HIP_ENABLED)
  set_target_properties(${TARGET_NAME} PROPERTIES HIP_ARCHITECTURES gfx1201)

  set_target_properties(${TARGET_NAME} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
  set_target_properties(${TARGET_NAME} PROPERTIES OUTPUT_NAME ${TARGET_NAME})

  gtest_discover_tests(
    ${TARGET_NAME}
    TEST_PREFIX "hip."
    PROPERTIES LABELS
               "hip"
               DISCOVERY_MODE
               PRE_TEST
               RESOURCE_LOCK
               gpu)
endforeach ()
