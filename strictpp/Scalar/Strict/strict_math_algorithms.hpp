// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Additional numerical algorithms for `Strict` values.


#pragma once


#include "strictpp/Common/builtin_traits.hpp"
#include "strictpp/Common/common_traits.hpp"
#include "strictpp/Common/error.hpp"
#include "strictpp/Common/feature_support.hpp"
#include "strictpp/Common/use.hpp"

#include "auxiliary_types.hpp"
#include "strict_constants.hpp"
#include "strict_diagnostics.hpp"
#include "strict_literals.hpp"
#include "strict_math.hpp"
#include "strict_traits.hpp"
#include "strict_val.hpp"

#include <memory>
#include <type_traits>


namespace spp {


namespace detail {


/// @return The absolute value of `x` as `StrictULong`.
/// @details Uses unsigned arithmetic to handle the minimum `long int` without signed overflow.
constexpr StrictULong unsigned_magnitude(StrictLong x) noexcept {
   const auto magnitude = x.sul();
   return x < 0_sl ? negate(magnitude) : magnitude;
}


} // namespace detail


/// @brief Computes n!.
/// @pre `n >= 0` and n! fits in `long int` (0 <= n <= 20 for 64-bit `long int`).
constexpr StrictLong factorial(ImplicitInt n) {
   const StrictLong N = n.get();
   ASSERT_STRICT_DEBUG(N >= 0_sl, STRICT_VALUE_DIAG_STR(N));
   auto product = 1_sl;
   for(auto factor = 2_sl; factor <= N; ++factor) {
      product *= factor;
   }
   return product;
}


/// @brief Computes C(n, k) in O(min(k, n - k)) iterations.
/// @pre 0 <= k <= n and the result fits in `long int`.
/// @details Cancels denominator factors before multiplication to avoid intermediate overflow.
constexpr StrictLong binom_coeff(ImplicitInt n, ImplicitInt k) {
   const StrictLong N = n.get();
   const StrictLong K = k.get();
   ASSERT_STRICT_DEBUG(K >= 0_sl, STRICT_VALUE_DIAG_STR(K));
   ASSERT_STRICT_DEBUG(N >= K, STRICT_VALUE_DIAG_STR(N, K));
   const StrictLong count = mins(K, N - K);
   const StrictLong offset = N - count;

   auto product = 1_sl;
   for(auto i = 1_sl; i <= count; ++i) {
      const StrictLong numerator = offset + i;
      const StrictLong divisor = gcds(numerator, i);
      const StrictLong factor = numerator / divisor;
      // The next binomial coefficient, product * factor / (i / divisor), is an integer.
      // Since i / divisor is coprime to factor, it must divide product exactly.
      product /= i / divisor;
      product *= factor;
   }
   return product;
}


/// @brief Computes base^p by squaring in the precision of `base`.
/// @details Uses O(log(|p| + 1)) multiplications without converting `p` to floating point,
/// which preserves parity of `p` and hence the sign of the result for all `p`, unlike `pows_int`.
/// For negative exponents, inverts the base first to avoid overflow/underflow
/// from computing the positive power before taking its reciprocal.
/// @note Results may be less accurate than `pows_int` but in most cases are expected to have better
/// performance.
template <Floating T>
constexpr Strict<T> fast_pows_int(Strict<T> base, ImplicitInt p) noexcept {
   Strict<T> result = One<T>;
   StrictULong remaining_exponent = detail::unsigned_magnitude(p.get());
   if(p.get() < 0_sl) {
      // For p < 0, evaluate (1 / base)^|p| directly, avoiding the
      // intermediate base^|p| and its potential overflow or underflow.
      // The final result may still overflow or underflow.
      base = invs(base);
   }
   for(;;) {
      if(is_odd(remaining_exponent)) {
         result *= base;
      }
      remaining_exponent >>= 1_sul;
      if(remaining_exponent == 0_sul) {
         break;
      }
      base *= base;
   }
   return result;
}


/// @brief Computes base^p using the math library.
/// @details Computes in `double` precision for floating-point bases of 32 bits or fewer
/// and in the precision of `base` for other types. The integer exponent is converted to that
/// floating-point type and may round if not exactly representable. For example, if `T` is `double`
/// using IEEE 754 binary64, every integer in [-2^53, 2^53] is exactly representable. Outside that
/// range, exponent conversion can lose parity and change the sign for negative bases.
/// @note Use `fast_pows_int` when the full integer exponent must be preserved for large exponents.
template <Floating T>
CONSTEXPR_MATH_2026 Strict<T> pows_int(Strict<T> base, ImplicitInt p) noexcept {
   if constexpr(SameAs<T, float> || Floating16<T>) {
      return strict_cast<T>(pows(base.sd(), p.get().sd()));
   } else {
      return pows(base, strict_cast<T>(p.get()));
   }
}


/// @brief Computes e^p in precision `T`.
template <Floating T>
CONSTEXPR_MATH_2026 Strict<T> exps_int(ImplicitInt p) noexcept {
   return exps(strict_cast<T>(p.get()));
}


/// @brief Computes a rounded sum and its rounding residual using the TwoSum algorithm.
/// @return A pair `{r, s}`, where `r` is the rounded value of `x + y` and `s` is the residual.
/// @details With finite inputs, round-to-nearest arithmetic, gradual underflow, and no
/// intermediate overflow, r + s equals the exact sum in real arithmetic.
template <Floating T>
[[nodiscard]] use::Pair<Strict<T>> two_sums(Strict<T> x, Strict<T> y) noexcept {
   const volatile T r = T{x} + T{y};
   const volatile T y_approx = r - T{x};
   const volatile T x_approx = r - y_approx;
   const volatile T y_error = T{y} - y_approx;
   const volatile T x_error = T{x} - x_approx;
   const T s = x_error + y_error;
   return use::Pair<Strict<T>>{r, s};
}


/// @brief Computes a rounded product and its rounding residual using fused multiply-add.
/// @return A pair `{r, s}`, where `r` is the rounded value of `x * y` and `s = fmas(x, y, -r)`.
/// @details The exact residual is e = x * y - r, evaluated in real arithmetic.
/// With finite inputs, round-to-nearest arithmetic, gradual underflow, and no product
/// overflow, `s` is e rounded to `T`. If e is exactly representable in `T`, then s = e
/// and r + s equals the exact product in real arithmetic.
/// Underflow can prevent exact recovery of e.
template <Floating T>
[[nodiscard]] CONSTEXPR_MATH_2023 use::Pair<Strict<T>> two_prods(Strict<T> x,
                                                                 Strict<T> y) noexcept {
   const Strict<T> r = x * y;
   const Strict<T> s = fmas(x, y, -r);
   return use::Pair<Strict<T>>{r, s};
}


/// @brief Computes x^p with a first-order correction for rounding error.
/// @pre `p >= 0`.
/// @return A pair `{r, s}`, where `r` is the computed power and `s` approximates x^p - r.
/// Returns `{1, 0}` for `p == 0`.
/// @details Propagates multiplication residuals from `two_prods`, omitting second-order
/// error terms. The correction `s` is generally not an exact residual.
///
/// For fixed `p`, the expected error |(r + s) - x^p| in real arithmetic is O(u^2 * |x|^p),
/// where u is the unit roundoff of `T` and the error constant depends on `p`. This estimate
/// assumes the exactness conditions of `two_prods` and no overflow or underflow in the
/// correction arithmetic. It gives no relative-error guarantee for `s` itself.
///
/// @note Accumulate `r` and `s` separately using compensated summation, for example in
/// polynomial evaluation. Adding them in precision `T` can round away the correction.
///
/// @par Complexity
/// O(p) time and O(p) temporary storage for `p >= 6`; no allocation for smaller `p`.
template <Floating T>
[[nodiscard]] CONSTEXPR_MATH_2023 use::Pair<Strict<T>> pow_prods(Strict<T> x, ImplicitInt p) {
   using Pair = use::Pair<Strict<T>>;

   ASSERT_STRICT_DEBUG(p.get() >= 0_sl, STRICT_VALUE_DIAG_STR(p.get()));
   const long int exponent = p.get().val();

   if(exponent == 0) {
      return Pair{One<T>, Zero<T>};

   } else if(exponent == 1) {
      return Pair{x, Zero<T>};
   }

   const auto [sq, sq_res] = two_prods(x, x);
   if(exponent == 2) {
      return Pair{sq, sq_res};

   } else if(exponent == 3) {
      const auto [power, final_res] = two_prods(sq, x);
      return Pair{power, x * sq_res + final_res};

   } else if(exponent == 4) {
      const auto [fourth_power, fourth_res] = two_prods(sq, sq);
      return Pair{fourth_power, strict_cast<T>(2) * sq * sq_res + fourth_res};

   } else if(exponent == 5) {
      const auto [fourth_power, fourth_res] = two_prods(sq, sq);
      const auto [power, final_res] = two_prods(fourth_power, x);
      return Pair{power, strict_cast<T>(2) * x * sq * sq_res + x * fourth_res + final_res};

   } else {
      const long int half_exponent = exponent / 2;
      const long int residual_count = half_exponent - 1;

      // Allocate both temporary arrays in one buffer.
      const auto workspace = std::make_unique<Strict<T>[]>(to_size_t(2 * residual_count));
      // powers[i] approximates sq^i.
      Strict<T>* const powers = workspace.get();
      // residuals[j] is the local residual from multiplying the computed approximation
      // of sq^(j + 1) by sq to obtain that of sq^(j + 2); it excludes earlier errors.
      Strict<T>* const residuals = workspace.get() + residual_count;
      powers[0] = One<T>;
      powers[1] = sq;
      for(auto i = 2L; i < residual_count; ++i) {
         const auto [next_power, step_res] = two_prods(powers[i - 1], sq);
         powers[i] = next_power;
         residuals[i - 2] = step_res;
      }
      const auto [previous_power, previous_res] = two_prods(powers[residual_count - 1], sq);
      residuals[residual_count - 2] = previous_res;
      const auto [even_power, even_res] = two_prods(previous_power, sq);
      residuals[residual_count - 1] = even_res;

      // Weight each residual by the remaining power of sq: the residual at index
      // residual_count - 1 - i has i multiplications by sq remaining.
      // For lower precision types, accumulate in double precision to reduce the risk of overflow.
      using R = std::conditional_t<Floating16<T> || SameAs<T, float32>, float64, T>;
      Strict<R> correction_sum{};
      for(auto i = 0L; i < residual_count; ++i) {
         correction_sum +=
            strict_cast<R>(powers[i]) * strict_cast<R>(residuals[residual_count - 1 - i]);
      }
      // Multiply by sq_res first to reduce the risk of overflow.
      const Strict<R> correction =
         strict_cast<R>(half_exponent) * strict_cast<R>(sq_res) * strict_cast<R>(previous_power)
         + correction_sum;

      if(exponent % 2 == 0) {
         return Pair{even_power, strict_cast<T>(correction)};
      } else {
         const auto [odd_power, final_res] = two_prods(even_power, x);
         return Pair{odd_power,
                     strict_cast<T>(strict_cast<R>(x) * correction + strict_cast<R>(final_res))};
      }
   }
}


} // namespace spp
