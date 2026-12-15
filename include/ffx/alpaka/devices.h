// Copyright 2026 Lukasz Michalski

#pragma once

#include <alpaka/alpaka.hpp>

#include "ffx/alpaka/platform.h"

namespace ffx {

  template <alpaka::concepts::Platform TPlatform>
  std::vector<alpaka::Dev<TPlatform>> const& devices() {
    // NOLINT(bugprone-dynamic-static-initializers)
    static const auto devices = alpaka::getDevs(platform<TPlatform>());
    return devices;
  }

}  // namespace ffx