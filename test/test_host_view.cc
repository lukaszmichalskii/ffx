// Copyright 2026 Lukasz Michalski

#include <gtest/gtest.h>

#include "ffx/ffx.h"

namespace ffx_runtime {

  TEST(test_host_view, scalar_overload_wraps_existing_value) {
    auto h_value = ffx::make_host_buffer<int>();
    auto view = ffx::make_host_view<int>(*h_value.data());

    ASSERT_EQ(view.data(), h_value.data());
  }

  TEST(test_host_view, pointer_overload_wraps_existing_buffer) {
    auto h_buf = ffx::make_host_buffer<int[]>(8);
    auto view = ffx::make_host_view(h_buf.data(), h_buf.size());

    ASSERT_EQ(view.size(), h_buf.size());
    ASSERT_EQ(view.data(), h_buf.data());
  }

  TEST(test_host_view, bounded_array_overload_has_matching_extent) {
    int data[4] = {};
    auto view = ffx::make_host_view(data);

    ASSERT_EQ(view.size(), 4u);
  }

  TEST(test_host_view, span_overload_matches_pointer_overload) {
    auto h_buf = ffx::make_host_buffer<int[]>(8);
    std::span<int> span(h_buf.data(), h_buf.size());
    auto view = ffx::make_host_view(span);

    ASSERT_EQ(view.size(), span.size());
    ASSERT_EQ(view.data(), span.data());
  }

  TEST(test_host_view, span_with_extent_accepts_extent_within_bounds) {
    auto h_buf = ffx::make_host_buffer<int[]>(8);
    std::span<int> span(h_buf.data(), h_buf.size());
    auto view = ffx::make_host_view(span, 4);

    ASSERT_EQ(view.size(), 4u);
  }

  TEST(test_host_view, span_with_extent_throws_when_extent_exceeds_span_size) {
    auto h_buf = ffx::make_host_buffer<int[]>(4);
    std::span<int> span(h_buf.data(), h_buf.size());

    ASSERT_THROW(ffx::make_host_view(span, 8), std::runtime_error);
  }

}  // namespace ffx_runtime
