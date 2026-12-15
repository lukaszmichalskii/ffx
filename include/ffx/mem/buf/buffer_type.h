// Copyright 2026 Lukasz Michalski

#pragma once

#include <alpaka/alpaka.hpp>

#include "ffx/alpaka/config.h"

namespace ffx::detail {

  template <alpaka::concepts::Device TDevice, typename T>
  struct buffer_type {
    using type = alpaka::Buf<TDevice, T, Dim0D, Idx>;
  };

  template <alpaka::concepts::Device TDevice, typename T>
  struct buffer_type<TDevice, T[]> {
    using type = alpaka::Buf<TDevice, T, Dim1D, Idx>;
  };

  template <alpaka::concepts::Device TDevice, typename T, std::size_t N>
  struct buffer_type<TDevice, T[N]> {
    using type = alpaka::Buf<TDevice, T, Dim1D, Idx>;
  };

}  // namespace ffx::detail