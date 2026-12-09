// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Wrappers for `Complex` values designed to provide additional type safety when used as
/// function arguments.


#pragma once


#include "strictpp/Common/builtin_traits.hpp"
#include "strictpp/Common/common_traits.hpp"
#include "strictpp/Scalar/Strict/strict_traits.hpp"
#include "strictpp/Scalar/Strict/strict_val.hpp"

#include "complex_traits.hpp"
#include "complex_val.hpp"


namespace spp {


namespace detail {


template <StandardFloating T, int type_id, typename = WrapperADLTag>
class [[nodiscard]] ComplexWrapper final {
public:
   constexpr explicit ComplexWrapper() = default;

   constexpr explicit ComplexWrapper(T real, T imag) noexcept
      : ComplexWrapper(Strict<T>{real}, Strict<T>{imag}) {
   }

   constexpr explicit ComplexWrapper(Strict<T> real, Strict<T> imag) noexcept : x_{real, imag} {
   }

   constexpr ComplexWrapper(auto x) = delete;
   constexpr ComplexWrapper(auto real, auto imag) = delete;

   constexpr ComplexWrapper& operator=(auto) = delete;

   [[nodiscard]] constexpr const StrictComplex<T>& get() const& noexcept {
      return x_;
   }

   constexpr StrictComplex<T> get() const&& noexcept = delete;

private:
   StrictComplex<T> x_;
};


} // namespace detail


/// @brief Lower bounds for the real and imaginary components.
/// Explicitly constructible from two `Strict<T>` values or two `T` values.
template <StandardFloating T>
using ComplexLow = detail::ComplexWrapper<T, 0>;

/// @brief Upper bounds for the real and imaginary components.
/// Explicitly constructible from two `Strict<T>` values or two `T` values.
template <StandardFloating T>
using ComplexHigh = detail::ComplexWrapper<T, 1>;


} // namespace spp
