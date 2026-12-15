include(CheckLanguage)

find_package(GTest REQUIRED)

file(
  GLOB
  TESTS
  CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/*.cc")

add_subdirectory(serial)
add_subdirectory(tbb)
add_subdirectory(omp2)
add_subdirectory(cuda)
add_subdirectory(hip)
