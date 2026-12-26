// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Random engine and value generators for `Strict` scalars.


#pragma once


#include "strictpp/Common/builtin_traits.hpp"
#include "strictpp/Common/error.hpp"
#include "strictpp/Scalar/Strict/strict_diagnostics.hpp"
#include "strictpp/Scalar/Strict/strict_math.hpp"
#include "strictpp/Scalar/Strict/strict_traits.hpp"
#include "strictpp/Scalar/Strict/strict_val.hpp"

#include <random>
#include <type_traits>


namespace spp::detail {


// Returns the shared random engine for the calling thread.
[[nodiscard]] inline std::mt19937& random_engine() {
   static thread_local std::mt19937 engine{std::random_device{}()};
   return engine;
}


template <Integer T>
auto construct_distribution(Strict<T> low, Strict<T> high) {
   ASSERT_STRICT_DEBUG(low <= high, STRICT_VALUE_DIAG_STR(low, high));
   return std::uniform_int_distribution<T>{low.val(), high.val()};
}


template <StandardFloating T>
auto construct_distribution(Strict<T> low, Strict<T> high) {
   // Standard library real distribution requires that low ≤ high and high - low ≤
   // std::numeric_limits<T>::max().
   ASSERT_STRICT_DEBUG(low <= high, STRICT_VALUE_DIAG_STR(low, high));
   ASSERT_STRICT_DEBUG_MSG(isfinites(high - low),
                           "Uniform real distribution requires a finite interval width.",
                           STRICT_VALUE_DIAG_STR(low, high));
   return std::uniform_real_distribution<T>{low.val(), high.val()};
}


#ifdef STRICT_FLOAT128
inline auto construct_quad_distribution(Strict128 low, Strict128 high) {
   // Standard library real distribution requires that low ≤ high and high - low ≤
   // std::numeric_limits<long double>::max(). low <= high is checked in quadruple precision because
   // condition may be evaluated to true after converting to long double even if it was false
   // originally.
   ASSERT_STRICT_DEBUG(low <= high, STRICT_VALUE_DIAG_STR(low, high));
   ASSERT_STRICT_DEBUG_MSG(isfinites(high.sld() - low.sld()),
                           "Bounds converted to long double must have a finite interval width.",
                           STRICT_VALUE_DIAG_STR(low, high));
   return std::uniform_real_distribution<long double>{real_cast<long double>(low),
                                                      real_cast<long double>(high)};
}
#endif


/// @brief Random number generator for `Strict` scalars.
/// @details Integer and Boolean generators use the closed interval [low, high]. Standard
/// floating-point generators use the half-open interval [low, high) when `low < high`, but some
/// standard library implementations may incorrectly include `high`. Equal bounds return `low`.
/// @note For `float16` and `bfloat16`, the generator samples in `float` and converts the sample
/// to `T`. A sample below `high` can round to `high` during conversion.
/// @note Quadruple-precision generation uses a `long double` distribution and clamps converted
/// values to [low, high]. Distinct nearby bounds may round to the same `long double` value,
/// causing the generator to return a single value.
template <Builtin T>
class RandomGenerator {
public:
   /// @pre `low <= high`.
   /// @pre For standard floating-point types, `low`, `high`, and `high - low` are finite.
   RandomGenerator(Strict<T> low, Strict<T> high) : dst_{construct_distribution(low, high)} {
   }

   Strict<T> random() const {
      return Strict{dst_(random_engine())};
   }

private:
   using distribution_type = std::conditional_t<Integer<T>, std::uniform_int_distribution<T>,
                                                std::uniform_real_distribution<T>>;
   mutable distribution_type dst_;
};


/// @brief Random number generator for `StrictBool`.
/// @details Samples the closed interval [low, high] using a uniform integer distribution and
/// converts the result to `bool`.
template <Boolean T>
class RandomGenerator<T> {
public:
   /// @pre `low <= high`.
   RandomGenerator(Strict<T> low, Strict<T> high)
      : dst_{construct_distribution(low.si(), high.si())} {
   }

   StrictBool random() const {
      return StrictBool{dst_(random_engine()) != 0};
   }

private:
   mutable std::uniform_int_distribution<int> dst_;
};


#ifdef STRICT_FLOAT16
/// @copydoc spp::detail::RandomGenerator
template <Floating16 T>
class RandomGenerator<T> {
public:
   /// @pre `low <= high`.
   /// @pre The bounds converted to `float` and their difference are finite.
   RandomGenerator(Strict<T> low, Strict<T> high)
      : dst_{construct_distribution(low.sf(), high.sf())} {
   }

   Strict<T> random() const {
      // Clamping is not needed since the 16-bit low and high constructor parameters are exactly
      // representable in float. Thus, generated values are guaranteed to lie inside the interval.
      return strict_cast<T>(dst_(random_engine()));
   }

private:
   mutable std::uniform_real_distribution<float> dst_;
};
#endif


#ifdef STRICT_FLOAT128
/// @copydoc spp::detail::RandomGenerator
template <Floating128 T>
class RandomGenerator<T> {
public:
   /// @pre `low <= high`.
   /// @pre The bounds converted to `long double` and their difference are finite.
   RandomGenerator(Strict<T> low, Strict<T> high)
      : dst_{construct_quad_distribution(low, high)},
        low_{low},
        high_{high} {
   }

   Strict128 random() const {
      const auto converted_sample = Strict{dst_(random_engine())}.sq();
      return clamps(converted_sample, low_, high_);
   }

private:
   mutable std::uniform_real_distribution<long double> dst_;
   Strict128 low_, high_;
};
#endif


} // namespace spp::detail
