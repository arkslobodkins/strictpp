// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Fundamental mathematical operations for `Strict` scalars.
/// @details Standard library or quadmath library implementations are used where appropriate.


#pragma once


#include "strictpp/Common/builtin_traits.hpp"
#include "strictpp/Common/common_traits.hpp"
#include "strictpp/Common/error.hpp"
#include "strictpp/Common/feature_support.hpp"

#include "auxiliary_types.hpp"
#include "strict_constants.hpp"
#include "strict_diagnostics.hpp"
#include "strict_traits.hpp"
#include "strict_val.hpp"

#include <algorithm>
#include <cmath>
#include <numeric>

#ifdef STRICT_QUAD_PRECISION
#include <quadmath.h>
#endif


namespace spp {


template <Integer T>
constexpr StrictBool is_even(Strict<T> x) noexcept {
   return (x & One<T>) == Zero<T>;
}


template <Integer T>
constexpr StrictBool is_odd(Strict<T> x) noexcept {
   return (x & One<T>) != Zero<T>;
}


template <Integer T, SameAs<Strict<T>>... Rest>
constexpr StrictBool all_even(Strict<T> x, Rest... xs) noexcept {
   return (is_even(x) && ... && is_even(xs));
}


template <Integer T, SameAs<Strict<T>>... Rest>
constexpr StrictBool all_odd(Strict<T> x, Rest... xs) noexcept {
   return (is_odd(x) && ... && is_odd(xs));
}


/// @return Whether `x` is exactly zero. Both signs of floating-point zero compare equal.
template <Real T>
constexpr StrictBool is_zero(Strict<T> x) noexcept {
   return x == Zero<T>;
}


template <Floating T>
CONSTEXPR_MATH_2023 StrictBool is_pos_zero(Strict<T> x) noexcept {
#ifdef STRICT_QUAD_PRECISION
   if constexpr(StandardFloating<T>) {
#endif
      return x == Zero<T> && StrictBool{!std::signbit(T{x})};
#ifdef STRICT_QUAD_PRECISION
   } else {
      return x == Zero<T> && !strict_cast<bool>(__builtin_signbit(T{x}));
   }
#endif
}


template <Floating T>
CONSTEXPR_MATH_2023 StrictBool is_neg_zero(Strict<T> x) noexcept {
#ifdef STRICT_QUAD_PRECISION
   if constexpr(StandardFloating<T>) {
#endif
      return x == Zero<T> && StrictBool{std::signbit(T{x})};
#ifdef STRICT_QUAD_PRECISION
   } else {
      return x == Zero<T> && strict_cast<bool>(__builtin_signbit(T{x}));
   }
#endif
}


/// @return `One<T>` for positive values, `-One<T>` for negative values, and `Zero<T>` for
/// zero values and NaN.
template <Real T>
   requires(!UnsignedInteger<T>)
constexpr Strict<T> signs(Strict<T> x) noexcept {
   return x < Zero<T> ? -One<T> : x > Zero<T> ? One<T> : Zero<T>;
}


/// @return Whether `x` and `y` have opposite signs. Returns `false` if either argument is
/// zero (of either sign) or NaN.
template <Real T>
constexpr StrictBool opposite_sign(Strict<T> x, Strict<T> y) noexcept {
   return (x < Zero<T> && y > Zero<T>) || (x > Zero<T> && y < Zero<T>);
}


/// @pre For signed integers, `x` is not `constants::lowest<T>`.
/// @return The absolute value of `x`, or NaN if `x` is NaN. Both zero signs return positive zero.
template <Real T>
constexpr Strict<T> abss(Strict<T> x) noexcept(!SignedInteger<T>) {
   if constexpr(UnsignedInteger<T>) {
      return x;
   } else {
      if constexpr(Floating<T>) {
         if(x == Zero<T>) {
            return Zero<T>;
         }
      }
      return x > Zero<T> ? x : -x;
   }
}


/// @return min(x, y); equal arguments return `y`.
template <Integer T>
constexpr Strict<T> mins(Strict<T> x, Strict<T> y) noexcept {
   return x < y ? x : y;
}


/// @return min(x, y); equal arguments return `y`, except that opposite signed zeros return
/// negative zero. Returns a NaN argument if present, preferring `x` when both are NaN.
template <Floating T>
CONSTEXPR_MATH_2023 Strict<T> mins(Strict<T> x, Strict<T> y) noexcept {
   if(isnans(x)) {
      return x;
   }
   if(isnans(y)) {
      return y;
   }
   if(x == Zero<T> && y == Zero<T>) {
      return is_neg_zero(x) ? x : y;
   }
   return x < y ? x : y;
}


/// @return max(x, y); equal arguments return `y`.
template <Integer T>
constexpr Strict<T> maxs(Strict<T> x, Strict<T> y) noexcept {
   return x > y ? x : y;
}


/// @return max(x, y); equal arguments return `y`, except that opposite signed zeros return
/// positive zero. Returns a NaN argument if present, preferring `x` when both are NaN.
template <Floating T>
CONSTEXPR_MATH_2023 Strict<T> maxs(Strict<T> x, Strict<T> y) noexcept {
   if(isnans(x)) {
      return x;
   }
   if(isnans(y)) {
      return y;
   }
   if(x == Zero<T> && y == Zero<T>) {
      return is_pos_zero(x) ? x : y;
   }
   return x > y ? x : y;
}


/// @return Reciprocal of `x`.
/// @note Useful in generic code, where the `Floating` constraint rejects integer arguments.
template <Floating T>
constexpr Strict<T> invs(Strict<T> x) noexcept {
   return One<T> / x;
}


/// @pre `low <= high`. For floating-point types, infinite bounds are allowed.
/// @return Whether `x` is in the open interval (low, high). Returns `false` when `x` is NaN.
template <Real T>
constexpr StrictBool in_open(Strict<T> x, Strict<T> low, Strict<T> high) {
   ASSERT_STRICT_DEBUG(low <= high, STRICT_VALUE_DIAG_STR(low, high));
   return x > low && x < high;
}


/// @copydoc in_open(Strict<T>, Strict<T>, Strict<T>)
template <Real T>
constexpr StrictBool in_open(Value<T> x, Low<T> low, High<T> high) {
   return in_open(x.get(), low.get(), high.get());
}


/// @pre `low <= high`. For floating-point types, infinite bounds are allowed.
/// @return Whether `x` is in the closed interval [low, high]. Returns `false` when `x` is NaN.
template <Real T>
constexpr StrictBool in_closed(Strict<T> x, Strict<T> low, Strict<T> high) {
   ASSERT_STRICT_DEBUG(low <= high, STRICT_VALUE_DIAG_STR(low, high));
   return x >= low && x <= high;
}


/// @copydoc in_closed(Strict<T>, Strict<T>, Strict<T>)
template <Real T>
constexpr StrictBool in_closed(Value<T> x, Low<T> low, High<T> high) {
   return in_closed(x.get(), low.get(), high.get());
}


/// @pre `low <= high`. For floating-point types, `x`, `low`, and `high` may be infinite,
/// but must not be NaN.
/// @return `x` clamped to [low, high].
template <Real T>
constexpr Strict<T> clamps(Strict<T> x, Strict<T> low, Strict<T> high) {
   if constexpr(Floating<T>) {
      // Use self-comparison instead of isnans to guarantee constexpr in C++20.
      ASSERT_STRICT_DEBUG_MSG(x == x, "Clamp value must not be NaN.");
      ASSERT_STRICT_DEBUG_MSG(low == low, "Clamp lower bound must not be NaN.");
      ASSERT_STRICT_DEBUG_MSG(high == high, "Clamp upper bound must not be NaN.");
   }
   ASSERT_STRICT_DEBUG_MSG(low <= high,
                           "Clamp lower bound must not exceed the upper bound.",
                           STRICT_VALUE_DIAG_STR(low, high));
   return Strict{std::clamp(x.val(), low.val(), high.val())};
}


/// @pre For signed integers, neither `x` nor `y` is `constants::lowest<T>`.
/// @return The greatest common divisor of |x| and |y|; returns 0 if both are zero.
template <Integer T>
constexpr Strict<T> gcds(Strict<T> x, Strict<T> y) noexcept(!SignedInteger<T>) {
   if constexpr(SignedInteger<T>) {
      ASSERT_STRICT_DEBUG_MSG(x != constants::lowest<T>,
                              "First GCD argument has an unrepresentable absolute value.");
      ASSERT_STRICT_DEBUG_MSG(y != constants::lowest<T>,
                              "Second GCD argument has an unrepresentable absolute value.");
   }
   return Strict<T>{std::gcd(x.val(), y.val())};
}


template <Floating T>
CONSTEXPR_MATH_2023 StrictBool isinfs(Strict<T> x) noexcept {
#ifdef STRICT_QUAD_PRECISION
   if constexpr(StandardFloating<T>) {
#endif
      return StrictBool{std::isinf(T{x})};
#ifdef STRICT_QUAD_PRECISION
   } else {
      // Convert to bool first because int is returned.
      return StrictBool{static_cast<bool>(isinfq(T{x}))};
   }
#endif
}


template <Floating T>
CONSTEXPR_MATH_2023 StrictBool isnans(Strict<T> x) noexcept {
#ifdef STRICT_QUAD_PRECISION
   if constexpr(StandardFloating<T>) {
#endif
      return StrictBool{std::isnan(T{x})};
#ifdef STRICT_QUAD_PRECISION
   } else {
      // Convert to bool first because int is returned.
      return StrictBool{static_cast<bool>(isnanq(T{x}))};
   }
#endif
}


template <Floating T>
CONSTEXPR_MATH_2023 StrictBool isfinites(Strict<T> x) noexcept {
#ifdef STRICT_QUAD_PRECISION
   if constexpr(StandardFloating<T>) {
#endif
      return StrictBool{std::isfinite(T{x})};
#ifdef STRICT_QUAD_PRECISION
   } else {
      // Convert to bool first because int is returned.
      return StrictBool{static_cast<bool>(finiteq(T{x}))};
   }
#endif
}


template <Floating T>
CONSTEXPR_MATH_2026 Strict<T> exps(Strict<T> x) noexcept {
#ifdef STRICT_QUAD_PRECISION
   if constexpr(StandardFloating<T>) {
#endif
      return Strict<T>{std::exp(T{x})};
#ifdef STRICT_QUAD_PRECISION
   } else {
      return Strict<T>{expq(T{x})};
   }
#endif
}


template <Floating T>
CONSTEXPR_MATH_2026 Strict<T> logs(Strict<T> x) noexcept {
#ifdef STRICT_QUAD_PRECISION
   if constexpr(StandardFloating<T>) {
#endif
      return Strict<T>{std::log(T{x})};
#ifdef STRICT_QUAD_PRECISION
   } else {
      return Strict<T>{logq(T{x})};
   }
#endif
}


template <Floating T>
CONSTEXPR_MATH_2026 Strict<T> log2s(Strict<T> x) noexcept {
#ifdef STRICT_QUAD_PRECISION
   if constexpr(StandardFloating<T>) {
#endif
      return Strict<T>{std::log2(T{x})};
#ifdef STRICT_QUAD_PRECISION
   } else {
      return Strict<T>{log2q(T{x})};
   }
#endif
}


template <Floating T>
CONSTEXPR_MATH_2026 Strict<T> log10s(Strict<T> x) noexcept {
#ifdef STRICT_QUAD_PRECISION
   if constexpr(StandardFloating<T>) {
#endif
      return Strict<T>{std::log10(T{x})};
#ifdef STRICT_QUAD_PRECISION
   } else {
      return Strict<T>{log10q(T{x})};
   }
#endif
}


template <Floating T>
CONSTEXPR_MATH_2026 Strict<T> sqrts(Strict<T> x) noexcept {
#ifdef STRICT_QUAD_PRECISION
   if constexpr(StandardFloating<T>) {
#endif
      return Strict<T>{std::sqrt(T{x})};
#ifdef STRICT_QUAD_PRECISION
   } else {
      return Strict<T>{sqrtq(T{x})};
   }
#endif
}


template <Floating T>
CONSTEXPR_MATH_2026 Strict<T> cbrts(Strict<T> x) noexcept {
#ifdef STRICT_QUAD_PRECISION
   if constexpr(StandardFloating<T>) {
#endif
      return Strict<T>{std::cbrt(T{x})};
#ifdef STRICT_QUAD_PRECISION
   } else {
      return Strict<T>{cbrtq(T{x})};
   }
#endif
}


template <Floating T>
CONSTEXPR_MATH_2026 Strict<T> sins(Strict<T> x) noexcept {
#ifdef STRICT_QUAD_PRECISION
   if constexpr(StandardFloating<T>) {
#endif
      return Strict<T>{std::sin(T{x})};
#ifdef STRICT_QUAD_PRECISION
   } else {
      return Strict<T>{sinq(T{x})};
   }
#endif
}


template <Floating T>
CONSTEXPR_MATH_2026 Strict<T> coss(Strict<T> x) noexcept {
#ifdef STRICT_QUAD_PRECISION
   if constexpr(StandardFloating<T>) {
#endif
      return Strict<T>{std::cos(T{x})};
#ifdef STRICT_QUAD_PRECISION
   } else {
      return Strict<T>{cosq(T{x})};
   }
#endif
}


template <Floating T>
CONSTEXPR_MATH_2026 Strict<T> tans(Strict<T> x) noexcept {
#ifdef STRICT_QUAD_PRECISION
   if constexpr(StandardFloating<T>) {
#endif
      return Strict<T>{std::tan(T{x})};
#ifdef STRICT_QUAD_PRECISION
   } else {
      return Strict<T>{tanq(T{x})};
   }
#endif
}


template <Floating T>
CONSTEXPR_MATH_2023 Strict<T> floors(Strict<T> x) noexcept {
#ifdef STRICT_QUAD_PRECISION
   if constexpr(StandardFloating<T>) {
#endif
      return Strict<T>{std::floor(T{x})};
#ifdef STRICT_QUAD_PRECISION
   } else {
      return Strict<T>{floorq(T{x})};
   }
#endif
}


template <Floating T>
CONSTEXPR_MATH_2023 Strict<T> ceils(Strict<T> x) noexcept {
#ifdef STRICT_QUAD_PRECISION
   if constexpr(StandardFloating<T>) {
#endif
      return Strict<T>{std::ceil(T{x})};
#ifdef STRICT_QUAD_PRECISION
   } else {
      return Strict<T>{ceilq(T{x})};
   }
#endif
}


/// @pre For signed integers, `p >= Zero<T>` and x^p is representable in `T`.
/// @return x^p; returns `One<T>` for a zero exponent, including 0^0.
/// @details Uses exponentiation by squaring with O(log(p + 1)) multiplications.
/// Unsigned overflow wraps modulo 2^N, where N is the number of value bits in `T`.
/// @note Supports constant evaluation in C++20, whereas `std::pow` becomes `constexpr` in C++26.
/// Uses integer arithmetic and returns `Strict<T>`, preserving exact representable integer results.
/// `std::pow` returns a floating-point result even for integer arguments and may lose precision.
template <Integer T>
constexpr Strict<T> pows(Strict<T> x, Strict<T> p) {
   if constexpr(SignedInteger<T>) {
      ASSERT_STRICT_DEBUG(p >= Zero<T>, STRICT_VALUE_DIAG_STR(p));
   }
   Strict<T> result = One<T>;
   for(;;) {
      if(is_odd(p)) {
         result *= x;
      }
      p >>= One<T>;
      if(p == Zero<T>) {
         break;
      }
      x *= x;
   }
   return result;
}


template <Floating T>
CONSTEXPR_MATH_2026 Strict<T> pows(Strict<T> x, Strict<T> p) noexcept {
#ifdef STRICT_QUAD_PRECISION
   if constexpr(StandardFloating<T>) {
#endif
      return Strict<T>{std::pow(T{x}, T{p})};
#ifdef STRICT_QUAD_PRECISION
   } else {
      return Strict<T>{powq(T{x}, T{p})};
   }
#endif
}


template <Floating T>
CONSTEXPR_MATH_2023 Strict<T> fmas(Strict<T> x, Strict<T> y, Strict<T> z) noexcept {
#ifdef STRICT_QUAD_PRECISION
   if constexpr(StandardFloating<T>) {
#endif
      return Strict<T>{std::fma(T{x}, T{y}, T{z})};
#ifdef STRICT_QUAD_PRECISION
   } else {
      return Strict<T>{fmaq(T{x}, T{y}, T{z})};
   }
#endif
}


} // namespace spp
