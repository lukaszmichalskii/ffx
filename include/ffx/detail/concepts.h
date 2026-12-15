// Copyright 2026 Lukasz Michalski

#pragma once

#include <type_traits>

namespace ffx::concepts {

  template <typename T>
  concept bounded_array = std::is_bounded_array_v<T> and not std::is_array_v<std::remove_extent_t<T>>;

  template <typename T>
  concept unbounded_array = std::is_unbounded_array_v<T> and not std::is_array_v<std::remove_extent_t<T>>;

  template <typename T>
  concept scalar = std::is_scalar_v<T>;

}  // namespace ffx::concepts