// Copyright 2026 Lukasz Michalski

#pragma once

#include <alpaka/alpaka.hpp>

#include "ffx/alpaka/host.h"
#include "ffx/detail/concepts.h"
#include "ffx/mem/buf/buffer_type.h"

namespace ffx {

  template <typename T>
  using host_buffer = detail::buffer_type<DevHost, T>::type;

  template <typename T>
  using const_host_buffer = alpaka::ViewConst<host_buffer<T>>;

  template <concepts::scalar T>
  host_buffer<T> make_host_buffer() {
    return alpaka::allocBuf<T, Idx>(host(), Scalar{});
  }

  template <concepts::unbounded_array T>
  host_buffer<T> make_host_buffer(Extent extent) {
    return alpaka::allocBuf<std::remove_extent_t<T>, Idx>(host(), Vec1D{extent});
  }

  template <concepts::bounded_array T>
  host_buffer<T> make_host_buffer() {
    return alpaka::allocBuf<std::remove_extent_t<T>, Idx>(host(), Vec1D{std::extent_v<T>});
  }

  template <concepts::scalar T, alpaka::concepts::Platform TPlatform>
  host_buffer<T> make_host_buffer() {
    return alpaka::allocMappedBuf<T, Idx>(host(), platform<TPlatform>(), Scalar{});
  }

  template <concepts::unbounded_array T, alpaka::concepts::Platform TPlatform>
  host_buffer<T> make_host_buffer(Extent extent) {
    return alpaka::allocMappedBuf<std::remove_extent_t<T>, Idx>(host(), platform<TPlatform>(), Vec1D{extent});
  }

  template <concepts::bounded_array T, alpaka::concepts::Platform TPlatform>
  host_buffer<T> make_host_buffer() {
    return alpaka::allocMappedBuf<std::remove_extent_t<T>, Idx>(host(), platform<TPlatform>(), Vec1D{std::extent_v<T>});
  }

}  // namespace ffx
