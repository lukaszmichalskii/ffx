// Copyright 2026 Lukasz Michalski

#include <gtest/gtest.h>

#include "ffx/ffx.h"

namespace ffx_runtime {

  TEST(test_host, returns_same_instance) {
    auto const& first = ffx::host();
    auto const& second = ffx::host();
    ASSERT_EQ(&first, &second);
  }

  TEST(test_host, has_a_name) { ASSERT_FALSE(alpaka::getName(ffx::host()).empty()); }

}  // namespace ffx_runtime
