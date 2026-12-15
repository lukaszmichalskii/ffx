// Copyright 2026 Lukasz Michalski

#include <gtest/gtest.h>

#include "ffx/ffx.h"

namespace ffx_runtime {

  TEST(test_device_buffer, device_scalar_buffer_round_trips_through_host) {
    auto const& devices = ffx::devices<Platform>();
    ASSERT_FALSE(devices.empty());
    auto const& device = devices.at(0);
    Queue queue{device};

    auto d_value = ffx::make_device_buffer<int>(device);
    auto h_value = ffx::make_host_buffer<int>();
    h_value.data()[0] = 7;

    alpaka::memcpy(queue, d_value, h_value);
    alpaka::memset(queue, h_value, 0x0);
    alpaka::memcpy(queue, h_value, d_value);
    alpaka::wait(queue);

    ASSERT_EQ(h_value.data()[0], 7);
  }

  TEST(test_device_buffer, device_unbounded_array_buffer_has_requested_extent) {
    auto const& devices = ffx::devices<Platform>();
    auto const& device = devices.at(0);

    constexpr ffx::Extent extent = 32;
    auto d_buf = ffx::make_device_buffer<int[]>(device, extent);
    ASSERT_EQ(d_buf.size(), extent);
  }

  TEST(test_device_buffer, device_bounded_array_buffer_has_matching_extent) {
    auto const& devices = ffx::devices<Platform>();
    auto const& device = devices.at(0);

    auto d_buf = ffx::make_device_buffer<int[4]>(device);
    ASSERT_EQ(d_buf.size(), 4u);
  }

  TEST(test_device_buffer, queue_scalar_buffer_round_trips_through_host) {
    auto const& devices = ffx::devices<Platform>();
    Queue queue{devices.at(0)};

    auto d_value = ffx::make_device_buffer<int>(queue);
    auto h_value = ffx::make_host_buffer<int>();
    h_value.data()[0] = 7;

    alpaka::memcpy(queue, d_value, h_value);
    alpaka::memset(queue, h_value, 0x0);
    alpaka::memcpy(queue, h_value, d_value);
    alpaka::wait(queue);

    ASSERT_EQ(h_value.data()[0], 7);
  }

  TEST(test_device_buffer, queue_unbounded_array_buffer_has_requested_extent) {
    auto const& devices = ffx::devices<Platform>();
    Queue queue{devices.at(0)};

    constexpr ffx::Extent extent = 32;
    auto d_buf = ffx::make_device_buffer<int[]>(queue, extent);
    ASSERT_EQ(d_buf.size(), extent);
  }

  TEST(test_device_buffer, queue_bounded_array_buffer_has_matching_extent) {
    auto const& devices = ffx::devices<Platform>();
    Queue queue{devices.at(0)};

    auto d_buf = ffx::make_device_buffer<int[4]>(queue);
    ASSERT_EQ(d_buf.size(), 4u);
  }

}  // namespace ffx_runtime
