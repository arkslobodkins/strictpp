// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief User-defined literals for constructing `Strict` values with range checks.
/// @details Provides additional safety compared to C++ numeric literals.
/// In particular, integer, standard floating-point, and 16-bit floating-point literals reject
/// out-of-range values at compile time. The `_sf`, `_sd`, `_sf16`, and `_sbf16` literals also
/// detect underflow to zero during conversion from `long double` at compile time.


#pragma once


#include "strictpp/Common/builtin_traits.hpp"
#include "strictpp/Common/error.hpp"

#include "strict_constants.hpp"
#include "strict_traits.hpp"
#include "strict_val.hpp"


namespace spp::detail {


template <Integer T>
constexpr inline unsigned long long literal_max =
   static_cast<unsigned long long>(constants::highest<T>.val());


} // namespace spp::detail


namespace spp::inline literals {


/// @brief Converts an integer literal to `Strict<int>`.
/// @pre `x` is within the range of `int`.
consteval Strict<int> operator""_si(unsigned long long x) {
   ASSERT_STRICT_ALWAYS_MSG(x <= detail::literal_max<int>, "int literal is out of range.");
   return Strict{static_cast<int>(x)};
}


/// @brief Converts an integer literal to `Strict<long int>`.
/// @pre `x` is within the range of `long int`.
consteval Strict<long int> operator""_sl(unsigned long long x) {
   ASSERT_STRICT_ALWAYS_MSG(x <= detail::literal_max<long int>,
                            "long int literal is out of range.");
   return Strict{static_cast<long int>(x)};
}


/// @brief Converts an integer literal to `Strict<unsigned int>`.
/// @pre `x` is within the range of `unsigned int`.
consteval Strict<unsigned int> operator""_sui(unsigned long long x) {
   ASSERT_STRICT_ALWAYS_MSG(x <= detail::literal_max<unsigned int>,
                            "unsigned int literal is out of range.");
   return Strict{static_cast<unsigned int>(x)};
}


/// @brief Converts an integer literal to `Strict<unsigned long int>`.
/// @pre `x` is within the range of `unsigned long int`.
consteval Strict<unsigned long int> operator""_sul(unsigned long long x) {
   ASSERT_STRICT_ALWAYS_MSG(x <= detail::literal_max<unsigned long int>,
                            "unsigned long int literal is out of range.");
   return Strict{static_cast<unsigned long int>(x)};
}


/// @brief Converts a floating-point literal to `Strict<float>`.
/// @pre `x` is within the finite `float` range and conversion does not underflow to zero.
/// @note The compiler first rounds the literal to `long double`;
/// underflow to zero during that initial conversion cannot be detected here.
consteval Strict<float> operator""_sf(long double x) {
   ASSERT_STRICT_ALWAYS_MSG(constants::lowest<float>.val() <= x
                               && x <= constants::highest<float>.val(),
                            "float literal is out of range.");
   const auto converted = static_cast<float>(x);
   ASSERT_STRICT_ALWAYS_MSG(!(converted == 0.0F && x != 0.0L),
                            "float literal underflowed to zero.");
   return Strict{converted};
}


/// @brief Converts a floating-point literal to `Strict<double>`.
/// @pre `x` is within the finite `double` range and conversion does not underflow to zero.
/// @note The compiler first rounds the literal to `long double`;
/// underflow to zero during that initial conversion cannot be detected here.
consteval Strict<double> operator""_sd(long double x) {
   ASSERT_STRICT_ALWAYS_MSG(constants::lowest<double>.val() <= x
                               && x <= constants::highest<double>.val(),
                            "double literal is out of range.");
   const auto converted = static_cast<double>(x);
   ASSERT_STRICT_ALWAYS_MSG(!(converted == 0.0 && x != 0.0L),
                            "double literal underflowed to zero.");
   return Strict{converted};
}


/// @brief Converts a floating-point literal to `Strict<long double>`.
/// @pre `x` is finite.
consteval Strict<long double> operator""_sl(long double x) {
   ASSERT_STRICT_ALWAYS_MSG(constants::lowest<long double>.val() <= x
                               && x <= constants::highest<long double>.val(),
                            "long double literal must be finite.");
   return Strict{x};
}


#ifdef STRICT_FLOAT16
/// @brief Converts a floating-point literal to `Strict<float16>`.
/// @pre `x` is within the finite `float16` range and conversion does not underflow to zero.
/// @note The compiler first rounds the literal to `long double`;
/// underflow to zero during that initial conversion cannot be detected here.
consteval Strict<float16> operator""_sf16(long double x) {
   ASSERT_STRICT_ALWAYS_MSG(constants::lowest<float16>.val() <= x
                               && x <= constants::highest<float16>.val(),
                            "float16 literal is out of range.");
   const auto converted = static_cast<float16>(x);
   ASSERT_STRICT_ALWAYS_MSG(!(converted == 0.0F16 && x != 0.0L),
                            "float16 literal underflowed to zero.");
   return Strict{converted};
}


/// @brief Converts a floating-point literal to `Strict<bfloat16>`.
/// @pre `x` is within the finite `bfloat16` range and conversion does not underflow to zero.
/// @note The compiler first rounds the literal to `long double`;
/// underflow to zero during that initial conversion cannot be detected here.
consteval Strict<bfloat16> operator""_sbf16(long double x) {
   ASSERT_STRICT_ALWAYS_MSG(constants::lowest<bfloat16>.val() <= x
                               && x <= constants::highest<bfloat16>.val(),
                            "bfloat16 literal is out of range.");
   const auto converted = static_cast<bfloat16>(x);
   ASSERT_STRICT_ALWAYS_MSG(!(converted == 0.0BF16 && x != 0.0L),
                            "bfloat16 literal underflowed to zero.");
   return Strict{converted};
}
#endif


} // namespace spp::inline literals
