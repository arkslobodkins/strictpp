// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Tolerance checks and error measures for `Strict` scalars.


#pragma once


#include "strictpp/Common/builtin_traits.hpp"
#include "strictpp/Common/error.hpp"
#include "strictpp/Common/feature_support.hpp"

#include "strict_constants.hpp"
#include "strict_diagnostics.hpp"
#include "strict_math.hpp"
#include "strict_traits.hpp"
#include "strict_val.hpp"

#include <optional>


namespace spp {


/// @brief Default absolute and relative tolerance.
template <Floating T>
struct [[nodiscard]] DefaultTol {
   static constexpr Strict<T> value = strict_cast<T>(100) * constants::epsilon<T>;
};


/// @brief Default tolerance specialization for 16-bit floating-point types.
/// The default tolerance of 100 * epsilon would be too large for 16-bit floating-point types.
template <typename T>
   requires Floating16<T>
struct [[nodiscard]] DefaultTol<T> {
   static constexpr Strict<T> value = strict_cast<T>(8) * constants::epsilon<T>;
};


/// @brief Tests whether `x` and `y` are within the absolute tolerance `tol`.
/// Avoids overflow for inputs of opposite signs and takes additional care when
/// `abss(x - y)` is near `tol`.
/// @pre `tol` is nonnegative and not NaN. Positive infinity is allowed.
/// @return `false` if either input is NaN. Otherwise, returns `true` if `tol` is
/// infinite or if `x == y`, including matching infinities. Otherwise, returns
/// whether the absolute difference is at most `tol`.
/// @note Prefer this function for tolerance decisions. Use `abs_error` when the numerical
/// error value itself is needed, for example for reporting or further calculations.
template <Floating T>
CONSTEXPR_MATH_2023 StrictBool within_tol_abs(Strict<T> x, Strict<T> y,
                                              Strict<T> tol = DefaultTol<T>::value) {
   ASSERT_STRICT_DEBUG(tol >= Zero<T> && !isnans(tol), STRICT_VALUE_DIAG_STR(tol));

   // An infinite tol accepts any pair without NaNs, including infinities of the same sign.
   if(!isnans(x) && !isnans(y) && isinfs(tol)) {
      return true_sb;
   }
   // Even with finite thresholds, always return true if x and y are equal, including when they are
   // both infinite.
   if(x == y) {
      return true_sb;
   }

   if(opposite_sign(x, y)) {
      const Strict<T> abs1 = abss(x);
      const Strict<T> abs2 = abss(y);
      const Strict<T> max_abs = maxs(abs1, abs2);
      if(max_abs > tol) {
         return false_sb;
      }
      // Subtract the larger magnitude to preserve symmetry at rounding boundaries.
      return mins(abs1, abs2) <= tol - max_abs;
   }
   return abss(x - y) <= tol;
}


/// @brief Tests whether `x` and `y` are within the relative tolerance `tol` or both have
/// magnitude at most `near_zero`.
/// @details For inputs of opposite signs, divides each magnitude by the larger magnitude
/// before adding to avoid overflow.
/// @pre `tol` and `near_zero` are nonnegative and not NaN. Positive infinity is allowed.
/// @return `false` if either input is NaN. Otherwise, returns `true` if either threshold is
/// infinite or if `x == y`, including matching infinities. For the remaining inputs, returns `true`
/// if both magnitudes are at most `near_zero`. Otherwise, returns whether the absolute difference
/// divided by the larger magnitude is at most `tol`.
/// @note Prefer this function for tolerance decisions. Use `rel_error` when the numerical
/// error value itself is needed, for example for reporting or further calculations.
template <Floating T>
CONSTEXPR_MATH_2023 StrictBool within_tol_rel(Strict<T> x, Strict<T> y,
                                              Strict<T> tol = DefaultTol<T>::value,
                                              Strict<T> near_zero = Zero<T>) {
   ASSERT_STRICT_DEBUG(tol >= Zero<T> && !isnans(tol), STRICT_VALUE_DIAG_STR(tol));
   ASSERT_STRICT_DEBUG(near_zero >= Zero<T> && !isnans(near_zero),
                       STRICT_VALUE_DIAG_STR(near_zero));

   if(isnans(x) || isnans(y)) {
      return false_sb;
   }
   // An infinite tol or near_zero accepts any pair without NaNs.
   if(isinfs<T>(tol) || isinfs<T>(near_zero)) {
      return true_sb;
   }

   // Even with finite thresholds, always return true if x and y are equal, including when they are
   // both infinite.
   if(x == y) {
      return true_sb;
   }
   // With finite thresholds, reject infinite operands before computing the relative error.
   if(isinfs(x) || isinfs(y)) {
      return false_sb;
   }

   const Strict<T> abs1 = abss(x);
   const Strict<T> abs2 = abss(y);
   const Strict<T> max_abs = maxs(abs1, abs2);
   if(max_abs <= near_zero) {
      return true_sb;
   }
   if(opposite_sign(x, y)) {
      // Normalize opposite-sign magnitudes before adding to avoid overflowing the difference.
      return abs1 / max_abs + abs2 / max_abs <= tol;
   }
   return abss(x - y) / max_abs <= tol;
}


/// @note Use this function when the numerical error value itself is needed. For tolerance
/// decisions, prefer `within_tol_abs`, which avoids subtraction overflow and can improve
/// decisions near the tolerance boundary for opposite-sign inputs.
template <Floating T>
constexpr Strict<T> abs_error(Strict<T> approx, Strict<T> exact) noexcept {
   return abss(approx - exact);
}


/// @return |approx - exact| / |exact| for finite inputs with nonzero `exact`.
/// Returns zero if both inputs are zero. Returns `std::nullopt` if either input is nonfinite
/// or if `exact` is zero and `approx` is nonzero.
/// @note Use this function when the numerical error value itself is needed. For tolerance
/// decisions, prefer `within_tol_rel`, which scales the difference by the larger input magnitude.
template <Floating T>
[[nodiscard]] CONSTEXPR_MATH_2023 std::optional<Strict<T>> rel_error(Strict<T> approx,
                                                                     Strict<T> exact) noexcept {
   if(!(isfinites(approx) && isfinites(exact))) {
      return {std::nullopt};
   }

   if(exact == Zero<T>) {
      if(approx == Zero<T>) {
         return {Zero<T>};
      }
      return {std::nullopt};
   }

   if(opposite_sign(approx, exact)) {
      // For opposite signs, divide before adding to avoid overflow.
      return {abss(approx / exact) + One<T>};
   }
   return {abss((approx - exact) / exact)};
}


} // namespace spp
