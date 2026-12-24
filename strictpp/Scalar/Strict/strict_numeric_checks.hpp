// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Internal debug checks for integer arithmetic, shift counts, and conversions.


#pragma once


#include "strictpp/Common/builtin_traits.hpp"
#include "strictpp/Common/diagnostics.hpp"
#include "strictpp/Common/error.hpp"

#include <concepts>
#include <limits>
#include <type_traits>


namespace spp::detail {


template <SignedInteger T>
constexpr void assert_valid_integer_negation([[maybe_unused]] T x) {
   ASSERT_STRICT_DEBUG_MSG(x != std::numeric_limits<T>::min(), "Integer negation overflow.");
}


template <SignedInteger T>
constexpr void assert_valid_integer_increment([[maybe_unused]] T x) {
   ASSERT_STRICT_DEBUG_MSG(x != std::numeric_limits<T>::max(), "Integer increment overflow.");
}


template <SignedInteger T>
constexpr void assert_valid_integer_decrement([[maybe_unused]] T x) {
   ASSERT_STRICT_DEBUG_MSG(x != std::numeric_limits<T>::min(), "Integer decrement overflow.");
}


template <SignedInteger T>
constexpr void assert_valid_integer_addition([[maybe_unused]] T x, [[maybe_unused]] T y) {
   ASSERT_STRICT_DEBUG_MSG(y >= 0 ? x <= std::numeric_limits<T>::max() - y
                                  : x >= std::numeric_limits<T>::min() - y,
                           "Integer addition overflow.",
                           STRICT_VALUE_DIAG_STR(x, y));
}


template <SignedInteger T>
constexpr void assert_valid_integer_subtraction([[maybe_unused]] T x, [[maybe_unused]] T y) {
   ASSERT_STRICT_DEBUG_MSG(y >= 0 ? x >= std::numeric_limits<T>::min() + y
                                  : x <= std::numeric_limits<T>::max() + y,
                           "Integer subtraction overflow.",
                           STRICT_VALUE_DIAG_STR(x, y));
}


template <SignedInteger T>
constexpr void assert_valid_integer_multiplication([[maybe_unused]] T x, [[maybe_unused]] T y) {
#ifndef STRICT_DEBUG_OFF
   if(x == 0 || y == 0) {
      return;
   }
   constexpr T lowest = std::numeric_limits<T>::min();
   constexpr T highest = std::numeric_limits<T>::max();
   if(x > 0) {
      ASSERT_STRICT_DEBUG_MSG(y > 0 ? x <= highest / y : y >= lowest / x,
                              "Integer multiplication overflow.",
                              STRICT_VALUE_DIAG_STR(x, y));
   } else {
      ASSERT_STRICT_DEBUG_MSG(y > 0 ? x >= lowest / y : x >= highest / y,
                              "Integer multiplication overflow.",
                              STRICT_VALUE_DIAG_STR(x, y));
   }
#endif
}


template <bool remainder = false, Integer T>
constexpr void assert_valid_integer_division([[maybe_unused]] T x, [[maybe_unused]] T y) {
   ASSERT_STRICT_DEBUG_MSG(y != 0,
                           remainder ? "Modulo division by zero." : "Integer division by zero.",
                           STRICT_VALUE_DIAG_STR(x, y));
   if constexpr(SignedInteger<T>) {
      ASSERT_STRICT_DEBUG_MSG(!(x == std::numeric_limits<T>::min() && y == T(-1)),
                              remainder ? "Integer remainder overflow."
                                        : "Integer division overflow.");
   }
}


template <Integer T>
constexpr void assert_valid_shift_count([[maybe_unused]] T count) {
   if constexpr(SignedInteger<T>) {
      ASSERT_STRICT_DEBUG_MSG(
         count >= 0, "Second shift operand has a negative value.", STRICT_VALUE_DIAG_STR(count));
   }
#ifndef STRICT_DEBUG_OFF
   constexpr T upper_limit = static_cast<T>(std::numeric_limits<T>::digits + SignedInteger<T>);
   ASSERT_STRICT_DEBUG_MSG(
      count < upper_limit, "Shift count is too large.", STRICT_VALUE_DIAG_STR(count, upper_limit));
#endif
}


// std::integral instead of Integer is used to portably check conversions to std::size_t.
template <std::integral T, Floating U>
   requires(!Boolean<T>)
constexpr void assert_valid_integer_conversion([[maybe_unused]] U x) {
#ifndef STRICT_DEBUG_OFF
   // Use float32 for 16-bit inputs so the integer bounds remain finite.
   using F = std::conditional_t<Floating16<U>, float32, U>;
   // Compute max + 1 exactly without overflowing the integer type or rounding max prematurely.
   constexpr F upper = static_cast<F>(std::numeric_limits<T>::max() / 2 + 1) * F(2);
   if constexpr(std::is_signed_v<T>) {
      constexpr F lower = -upper;
      // Values in (lower - 1, lower) truncate to lower and are valid.
      // If lower - 1 rounds to lower, use an inclusive lower bound instead.
      constexpr F lower_exclusive = lower - F(1);
      ASSERT_STRICT_DEBUG_MSG(x < upper
                                 && (lower_exclusive == lower ? x >= lower : x > lower_exclusive),
                              "Floating-to-integer conversion is out of range or not finite.",
                              STRICT_VALUE_DIAG_STR(x, lower_exclusive, lower, upper));
   } else {
      // Negative fractions greater than -1 truncate to zero and are valid unsigned inputs.
      ASSERT_STRICT_DEBUG_MSG(x > F(-1) && x < upper,
                              "Floating-to-integer conversion is out of range or not finite.",
                              STRICT_VALUE_DIAG_STR(x, upper));
   }
#endif
}


} // namespace spp::detail
