// Copyright 2026 Lukasz Michalski

#pragma once

#include <alpaka/alpaka.hpp>

#include "ffx/alpaka/config.h"

namespace ffx::detail {

  template <alpaka::concepts::Device TDevice, typename T>
  struct view_type {
    using type = alpaka::ViewPlainPtr<TDevice, T, Dim0D, Idx>;
  };

  template <alpaka::concepts::Device TDevice, typename T>
  struct view_type<TDevice, T[]> {
    using type = alpaka::ViewPlainPtr<TDevice, T, Dim1D, Idx>;
  };

  template <alpaka::concepts::Device TDevice, typename T, std::size_t N>
  struct view_type<TDevice, T[N]> {
    using type = alpaka::ViewPlainPtr<TDevice, T, Dim1D, Idx>;
  };

}  // namespace ffx::detail