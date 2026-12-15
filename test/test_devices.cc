// Copyright 2026 Lukasz Michalski

#include <gtest/gtest.h>

#include "ffx/ffx.h"

namespace ffx_runtime {

  TEST(test_devices, returns_at_least_one_device) {
    auto const& devices = ffx::devices<Platform>();
    ASSERT_FALSE(devices.empty());
  }

  TEST(test_devices, returns_same_instance) {
    auto const& first = ffx::devices<Platform>();
    auto const& second = ffx::devices<Platform>();
    ASSERT_EQ(&first, &second);
  }

}  // namespace ffx_runtime
