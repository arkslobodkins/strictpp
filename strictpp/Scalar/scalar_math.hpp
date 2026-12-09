// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Fundamental mathematical operations that apply to `Strict` and `Complex` types.


#pragma once


#include "strictpp/Common/common_traits.hpp"
#include "strictpp/Common/feature_support.hpp"
#include "strictpp/Scalar/Complex/complex_math.hpp"
#include "strictpp/Scalar/Strict/strict_math.hpp"
#include "strictpp/Scalar/Strict/strict_traits.hpp"
#include "strictpp/Scalar/Strict/strict_val.hpp"

#include "scalar_traits.hpp"


namespace spp {


template <ScalarArithmetic S>
constexpr S squares(const S& x) noexcept(noexcept(x * x)) {
   return x * x;
}


template <ScalarArithmetic S>
constexpr S cubes(const S& x) noexcept(noexcept(x * x * x)) {
   return x * x * x;
}


/// @details All arguments must have the same scalar type.
/// @return Whether every argument is exactly zero.
template <ScalarArithmetic S, SameAs<S>... Rest>
constexpr StrictBool all_zero(const S& x, const Rest&... xs) noexcept {
   return (is_zero(x) && ... && is_zero(xs));
}


/// @details All arguments must have the same scalar type.
/// @return Whether every argument is finite.
template <ScalarFloating S, SameAs<S>... Rest>
CONSTEXPR_MATH_2023 StrictBool all_finite(const S& x, const Rest&... xs) noexcept {
   return (isfinites(x) && ... && isfinites(xs));
}


/// @details All arguments must have the same scalar type.
/// @return Whether any argument contains NaN.
template <ScalarFloating S, SameAs<S>... Rest>
CONSTEXPR_MATH_2023 StrictBool any_nan(const S& x, const Rest&... xs) noexcept {
   return (isnans(x) || ... || isnans(xs));
}


/// @details All arguments must have the same scalar type.
/// @return Whether any argument contains infinity.
template <ScalarFloating S, SameAs<S>... Rest>
CONSTEXPR_MATH_2023 StrictBool any_inf(const S& x, const Rest&... xs) noexcept {
   return (isinfs(x) || ... || isinfs(xs));
}


} // namespace spp
