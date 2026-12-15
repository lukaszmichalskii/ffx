// Copyright 2026 Lukasz Michalski

#include <gtest/gtest.h>

#include "ffx/ffx.h"

namespace ffx_runtime {

  TEST(test_device_view, device_scalar_overload_wraps_existing_value) {
    auto const& devices = ffx::devices<Platform>();
    ASSERT_FALSE(devices.empty());
    auto const& device = devices.at(0);

    auto d_value = ffx::make_device_buffer<int>(device);
    auto view = ffx::make_device_view<int>(device, *d_value.data());

    ASSERT_EQ(view.data(), d_value.data());
  }

  TEST(test_device_view, device_pointer_overload_wraps_existing_buffer) {
    auto const& devices = ffx::devices<Platform>();
    auto const& device = devices.at(0);

    auto d_buf = ffx::make_device_buffer<int[]>(device, 8);
    auto view = ffx::make_device_view(device, d_buf.data(), d_buf.size());

    ASSERT_EQ(view.size(), d_buf.size());
    ASSERT_EQ(view.data(), d_buf.data());
  }

  TEST(test_device_view, device_bounded_array_overload_has_matching_extent) {
    auto const& devices = ffx::devices<Platform>();
    auto const& device = devices.at(0);

    int data[4] = {};
    auto view = ffx::make_device_view(device, data);

    ASSERT_EQ(view.size(), 4u);
  }

  TEST(test_device_view, device_span_overload_matches_pointer_overload) {
    auto const& devices = ffx::devices<Platform>();
    auto const& device = devices.at(0);

    auto d_buf = ffx::make_device_buffer<int[]>(device, 8);
    std::span<int> span(d_buf.data(), d_buf.size());
    auto view = ffx::make_device_view(device, span);

    ASSERT_EQ(view.size(), span.size());
    ASSERT_EQ(view.data(), span.data());
  }

  TEST(test_device_view, device_span_with_extent_accepts_extent_within_bounds) {
    auto const& devices = ffx::devices<Platform>();
    auto const& device = devices.at(0);

    auto d_buf = ffx::make_device_buffer<int[]>(device, 8);
    std::span<int> span(d_buf.data(), d_buf.size());
    auto view = ffx::make_device_view(device, span, 4);

    ASSERT_EQ(view.size(), 4u);
  }

  TEST(test_device_view, device_span_with_extent_throws_when_extent_exceeds_span_size) {
    auto const& devices = ffx::devices<Platform>();
    auto const& device = devices.at(0);

    auto d_buf = ffx::make_device_buffer<int[]>(device, 4);
    std::span<int> span(d_buf.data(), d_buf.size());

    ASSERT_THROW(ffx::make_device_view(device, span, 8), std::runtime_error);
  }

  TEST(test_device_view, queue_scalar_overload_wraps_existing_value) {
    auto const& devices = ffx::devices<Platform>();
    Queue queue{devices.at(0)};

    auto d_value = ffx::make_device_buffer<int>(queue);
    auto view = ffx::make_device_view<int>(queue, *d_value.data());

    ASSERT_EQ(view.data(), d_value.data());
  }

  TEST(test_device_view, queue_pointer_overload_wraps_existing_buffer) {
    auto const& devices = ffx::devices<Platform>();
    Queue queue{devices.at(0)};

    auto d_buf = ffx::make_device_buffer<int[]>(queue, 8);
    auto view = ffx::make_device_view(queue, d_buf.data(), d_buf.size());

    ASSERT_EQ(view.size(), d_buf.size());
    ASSERT_EQ(view.data(), d_buf.data());
  }

  TEST(test_device_view, queue_bounded_array_overload_has_matching_extent) {
    auto const& devices = ffx::devices<Platform>();
    Queue queue{devices.at(0)};

    int data[4] = {};
    auto view = ffx::make_device_view(queue, data);

    ASSERT_EQ(view.size(), 4u);
  }

  TEST(test_device_view, queue_span_overload_matches_pointer_overload) {
    auto const& devices = ffx::devices<Platform>();
    Queue queue{devices.at(0)};

    auto d_buf = ffx::make_device_buffer<int[]>(queue, 8);
    std::span<int> span(d_buf.data(), d_buf.size());
    auto view = ffx::make_device_view(queue, span);

    ASSERT_EQ(view.size(), span.size());
    ASSERT_EQ(view.data(), span.data());
  }

  TEST(test_device_view, queue_span_with_extent_accepts_extent_within_bounds) {
    auto const& devices = ffx::devices<Platform>();
    Queue queue{devices.at(0)};

    auto d_buf = ffx::make_device_buffer<int[]>(queue, 8);
    std::span<int> span(d_buf.data(), d_buf.size());
    auto view = ffx::make_device_view(queue, span, 4);

    ASSERT_EQ(view.size(), 4u);
  }

  TEST(test_device_view, queue_span_with_extent_throws_when_extent_exceeds_span_size) {
    auto const& devices = ffx::devices<Platform>();
    Queue queue{devices.at(0)};

    auto d_buf = ffx::make_device_buffer<int[]>(queue, 4);
    std::span<int> span(d_buf.data(), d_buf.size());

    ASSERT_THROW(ffx::make_device_view(queue, span, 8), std::runtime_error);
  }

}  // namespace ffx_runtime
