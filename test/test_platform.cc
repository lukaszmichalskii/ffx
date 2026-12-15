// Copyright 2026 Lukasz Michalski

#include <gtest/gtest.h>

#include "ffx/ffx.h"

namespace ffx_runtime {

  TEST(test_platform, returns_same_instance) {
    auto const& first = ffx::platform<Platform>();
    auto const& second = ffx::platform<Platform>();
    ASSERT_EQ(&first, &second);
  }

  TEST(test_platform, host_platform_matches_platform_host) {
    auto const& host_platform = ffx::host_platform();
    auto const& platform_host = ffx::platform<ffx::PlatformHost>();
    ASSERT_EQ(&host_platform, &platform_host);
  }

}  // namespace ffx_runtime
