// Copyright 2026 Lukasz Michalski

#pragma once

#include <alpaka/alpaka.hpp>

#include "ffx/alpaka/config.h"

namespace ffx {

  inline DevHost const& host() {
    // NOLINT(bugprone-dynamic-static-initializers)
    static const auto host = alpaka::getDevByIdx(alpaka::PlatformCpu{}, 0u);
    return host;
  }

}  // namespace ffx