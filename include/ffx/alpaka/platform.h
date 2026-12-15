// Copyright 2026 Lukasz Michalski

#pragma once

#include <alpaka/alpaka.hpp>

#include "ffx/alpaka/config.h"

namespace ffx {

  template <alpaka::concepts::Platform TPlatform>
  TPlatform const& platform() {
    // NOLINT(bugprone-dynamic-static-initializers)
    static const auto platform = TPlatform{};
    return platform;
  }

  inline PlatformHost const& host_platform() { return platform<PlatformHost>(); }

}  // namespace ffx