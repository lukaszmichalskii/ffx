// Copyright 2026 Lukasz Michalski

#include <gtest/gtest.h>

#include "ffx/ffx.h"

namespace ffx_runtime {

  TEST(test_host_buffer, scalar_buffer_is_readable_and_writable) {
    auto buf = ffx::make_host_buffer<int>();
    buf.data()[0] = 42;
    ASSERT_EQ(buf.data()[0], 42);
  }

  TEST(test_host_buffer, unbounded_array_buffer_has_requested_extent) {
    constexpr ffx::Extent extent = 16;
    auto buf = ffx::make_host_buffer<float[]>(extent);
    ASSERT_EQ(buf.size(), extent);

    for (ffx::Extent index = 0; index < extent; ++index) {
      buf.data()[index] = static_cast<float>(index);
    }
    for (ffx::Extent index = 0; index < extent; ++index) {
      ASSERT_EQ(buf.data()[index], static_cast<float>(index));
    }
  }

  TEST(test_host_buffer, bounded_array_buffer_has_matching_extent) {
    auto buf = ffx::make_host_buffer<double[8]>();
    ASSERT_EQ(buf.size(), 8u);
  }

}  // namespace ffx_runtime
