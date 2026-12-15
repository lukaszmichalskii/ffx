// Copyright 2026 Lukasz Michalski

#pragma once

#include <alpaka/alpaka.hpp>

#include "ffx/detail/concepts.h"
#include "ffx/mem/buf/buffer_type.h"

namespace ffx {

  template <alpaka::concepts::Device TDevice, typename T>
  using device_buffer = detail::buffer_type<TDevice, T>::type;

  template <alpaka::concepts::Device TDevice, typename T>
  using const_device_buffer = alpaka::ViewConst<device_buffer<TDevice, T>>;

  template <concepts::scalar T, alpaka::concepts::Device TDevice>
  device_buffer<TDevice, T> make_device_buffer(TDevice const& device) {
    return alpaka::allocBuf<T, Idx>(device, Scalar{});
  }

  template <concepts::unbounded_array T, alpaka::concepts::Device TDevice>
  device_buffer<TDevice, T> make_device_buffer(TDevice const& device, Extent extent) {
    return alpaka::allocBuf<std::remove_extent_t<T>, Idx>(device, Vec1D{extent});
  }

  template <concepts::bounded_array T, alpaka::concepts::Device TDevice>
  device_buffer<TDevice, T> make_device_buffer(TDevice const& device) {
    return alpaka::allocBuf<std::remove_extent_t<T>, Idx>(device, Vec1D{std::extent_v<T>});
  }

  template <concepts::scalar T, alpaka::concepts::Queue TQueue>
  device_buffer<alpaka::Dev<TQueue>, T> make_device_buffer(TQueue const& queue) {
    return alpaka::allocAsyncBuf<T, Idx>(queue, Scalar{});
  }

  template <concepts::unbounded_array T, alpaka::concepts::Queue TQueue>
  device_buffer<alpaka::Dev<TQueue>, T> make_device_buffer(TQueue const& queue, Extent extent) {
    return alpaka::allocAsyncBuf<std::remove_extent_t<T>, Idx>(queue, Vec1D{extent});
  }

  template <concepts::bounded_array T, alpaka::concepts::Queue TQueue>
  device_buffer<alpaka::Dev<TQueue>, T> make_device_buffer(TQueue const& queue) {
    return alpaka::allocAsyncBuf<std::remove_extent_t<T>, Idx>(queue, Vec1D{std::extent_v<T>});
  }

}  // namespace ffx