if (NOT FFX_ACC_CPU_B_SEQ_T_SEQ_ENABLED)
  message(STATUS "FFX_ACC_CPU_B_SEQ_T_SEQ_ENABLED is disabled, skipping serial tests.")
  return()
else ()
  message(STATUS "FFX_ACC_CPU_B_SEQ_T_SEQ_ENABLED is enabled, enabling serial tests.")
endif ()

foreach (test ${TESTS})
  get_filename_component(file_name ${test} NAME_WE)
  set(TARGET_NAME "${file_name}_serial")

  add_executable(${TARGET_NAME} ${test})
  target_link_libraries(${TARGET_NAME} PRIVATE ffx::ffx GTest::gtest GTest::gtest_main)

  target_compile_definitions(${TARGET_NAME} PRIVATE ALPAKA_HOST_ONLY
                                                    ALPAKA_ACC_CPU_B_SEQ_T_SEQ_ENABLED)

  set_target_properties(${TARGET_NAME} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
  set_target_properties(${TARGET_NAME} PROPERTIES OUTPUT_NAME ${TARGET_NAME})

  gtest_discover_tests(
    ${TARGET_NAME}
    TEST_PREFIX "serial."
    PROPERTIES LABELS
               "serial"
               DISCOVERY_MODE
               PRE_TEST)
endforeach ()
