// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Seeded, `constexpr` pseudorandom generator for `Strict` scalars.


#pragma once


#include "strictpp/Common/builtin_traits.hpp"
#include "strictpp/Common/error.hpp"
#include "strictpp/Scalar/Strict/strict_constants.hpp"
#include "strictpp/Scalar/Strict/strict_diagnostics.hpp"
#include "strictpp/Scalar/Strict/strict_literals.hpp"
#include "strictpp/Scalar/Strict/strict_math.hpp"
#include "strictpp/Scalar/Strict/strict_traits.hpp"
#include "strictpp/Scalar/Strict/strict_val.hpp"

#include <cmath>
#include <type_traits>


namespace spp::detail {


/// @brief Seeded, `constexpr` pseudorandom generator for `Strict` scalar types.
/// @details Uses a full-period 64-bit linear congruential generator (LCG) and maps
/// its output to the closed interval [low, high]. Supports finite floating-point bounds even when
/// `high - low` overflows.
/// Integer range mapping may introduce modulo bias. Compared with `RandomGenerator`,
/// offers smaller engine state, `constexpr` generation, and wider interval support for
/// floating-point types, but with weaker distribution guarantees.
/// In quad precision, it can resolve narrower intervals than `RandomGenerator`,
/// but rounding may still collapse very narrow intervals outside [-1, 1] to a single value.
template <Builtin T>
class ConstexprRandomGenerator {
public:
   /// @pre `low <= high`.
   /// @pre For floating-point types, `low` and `high` are finite.
   constexpr ConstexprRandomGenerator(StrictULong seed, Strict<T> low = Zero<T>,
                                      Strict<T> high = One<T>)
      : previous_{seed},
        low_{low},
        high_{high} {
      ASSERT_STRICT_DEBUG(low_ <= high_, STRICT_VALUE_DIAG_STR(low, high));
      if constexpr(Floating<T>) {
         // Use lowest and highest instead of isfinites to preserve constexpr in C++20.
         ASSERT_STRICT_DEBUG_MSG(low_ >= constants::lowest<T>,
                                 "Random generator requires finite interval bounds.");
         ASSERT_STRICT_DEBUG_MSG(high_ <= constants::highest<T>,
                                 "Random generator requires finite interval bounds.");
      }
   }

   constexpr Strict<T> random() {
      if constexpr(Floating<T>) {
         return compute_floating_number();
      } else if constexpr(Integer<T>) {
         return compute_integer_number();
      } else {
         return compute_boolean_number();
      }
   }

private:
   // Full-period LCG modulo 2^64: multiplier is 1 modulo 4 and increment is odd.
   static constexpr auto multiplier = 6'364'136'223'846'793'005_sul;
   static constexpr auto increment = 1'442'695'040'888'963'407_sul;
   static constexpr Strict<long double> modulus{0x1p64L};
   StrictULong previous_;
   const Strict<T> low_;
   const Strict<T> high_;

   // Generates values across the full 64-bit unsigned range, with period 2^64.
   // Mapping to an integer interval [low_, high_] does not imply a period of high_ - low_ + 1.
   constexpr StrictULong generate() {
      previous_ = multiplier * previous_ + increment;
      // Mix upper bits into lower bits so small integer ranges avoid the alternating lowest bit.
      return previous_ ^ (previous_ >> 32_sul);
   }

   constexpr Strict<T> compute_floating_number() {
      if constexpr(Floating16<T>) {
         const Strict32 t = generate().sf() / modulus.sf();
         return strict_cast<T>(std::lerp(low_.sf().val(), high_.sf().val(), t.val()));
      } else {
         const Strict<T> t = strict_cast<T>(generate()) / strict_cast<T>(modulus);
         if constexpr(StandardFloating<T>) {
            // Use std::lerp to avoid overflow for wide intervals.
            return Strict<T>{std::lerp(low_.val(), high_.val(), t.val())};
         } else {
            // std::lerp has no overload for quad precision.
            // For low_ and high_ in [-1, 1], use high_ - low_ subtraction instead of halving to
            // avoid underflow to zero for subnormal numbers.
            if(low_ >= -One<T> && high_ <= One<T>) {
               return clamps(low_ + t * (high_ - low_), low_, high_);
            }
            // Otherwise, halve the endpoints to avoid overflow in high_ - low_.
            const Strict<T> half = One<T> / strict_cast<T>(2);
            const Strict<T> half_width = (high_ * half) - (low_ * half);
            const Strict<T> value = low_ + t * half_width + t * half_width;
            return clamps(value, low_, high_);
         }
      }
   }

   constexpr StrictBool compute_boolean_number() {
      const StrictULong random_number = generate();
      if(low_ == high_) {
         return low_;
      }
      return is_even(random_number);
   }

   constexpr Strict<T> compute_integer_number() {
      // Use unsigned type U to avoid integer overflow.
      using U = std::make_unsigned_t<T>;
      const Strict<U> random_number = strict_cast<U>(generate());
      const Strict<U> range = strict_cast<U>(high_) - strict_cast<U>(low_) + One<U>;
      // A full-width interval wraps its unsigned size to zero.
      const Strict<U> offset = range == Zero<U> ? random_number : random_number % range;
      const Strict<U> half_offset = offset / strict_cast<U>(2);
      const Strict<U> remainder = offset % strict_cast<U>(2);
      return low_ + strict_cast<T>(half_offset) + strict_cast<T>(half_offset)
           + strict_cast<T>(remainder);
   }
};


} // namespace spp::detail
