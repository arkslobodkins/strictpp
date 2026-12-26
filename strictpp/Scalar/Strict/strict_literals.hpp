// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief User-defined literals for constructing `Strict` values with range checks.
/// @details Provides additional safety compared to C++ numeric literals.
/// In particular, integer, standard floating-point, and 16-bit floating-point literals reject
/// out-of-range values at compile time. The `_sf`, `_sd`, `_sf16`, and `_sbf16` literals also
/// detect underflow to zero during conversion from `long double` at compile time. The `_sq`
/// literal converts directly to `float128` at runtime and rejects overflow to infinity and
/// underflow to zero while accepting representable subnormal values.


#pragma once


#include "strictpp/Common/builtin_traits.hpp"
#include "strictpp/Common/error.hpp"

#include "strict_constants.hpp"
#include "strict_traits.hpp"
#include "strict_val.hpp"

#ifdef STRICT_FLOAT128
#include <algorithm>
#include <array>
#include <cfenv>
#include <charconv>
#include <cmath>
#include <string_view>
#include <system_error>
#endif


namespace spp::detail {


template <Integer T>
constexpr inline unsigned long long literal_max =
   static_cast<unsigned long long>(constants::highest<T>.val());


template <Floating T>
consteval Strict<T> to_lower_precision_literal(long double x) {
   ASSERT_STRICT_ALWAYS_MSG(constants::lowest<T>.val() <= x && x <= constants::highest<T>.val(),
                            "Literal is out of range.");
   const auto converted = static_cast<T>(x);
   ASSERT_STRICT_ALWAYS_MSG(!(converted == T{0} && x != 0.0L), "Literal underflowed to zero.");
   return Strict{converted};
}


#ifdef STRICT_FLOAT128
class FloatingEnvironmentGuard final {
public:
   FloatingEnvironmentGuard() {
      ASSERT_STRICT_ALWAYS_MSG(std::fegetenv(&saved_) == 0,
                               "Could not save the floating-point environment.");
   }

   FloatingEnvironmentGuard(const FloatingEnvironmentGuard&) = delete;
   FloatingEnvironmentGuard& operator=(const FloatingEnvironmentGuard&) = delete;

   ~FloatingEnvironmentGuard() noexcept {
      ASSERT_STRICT_ABORT_ALWAYS_MSG(std::fesetenv(&saved_) == 0,
                                     "Could not restore the floating-point environment.");
   }

private:
   std::fenv_t saved_{};
};


inline Strict128 parse_nonzero_float128_literal(const std::string_view token, std::chars_format fmt,
                                                const std::string_view literal) {
   // Save the environment separately in case feholdexcept fails after changing it.
   const FloatingEnvironmentGuard guard;
   std::fenv_t held{};
   ASSERT_STRICT_ALWAYS_MSG(std::feholdexcept(&held) == 0,
                            "Could not suppress floating-point traps.");
   // std::fesetround is not used since std::from_chars rounds to nearest independently of the
   // current rounding mode.
   float128 x{};
   const auto end = token.data() + token.size();
   const auto [ptr, ec] = std::from_chars(token.data(), end, x, fmt);
   ASSERT_STRICT_ALWAYS_MSG(
      ec != std::errc::invalid_argument && ptr == end, "Invalid float128 literal.", literal);
   ASSERT_STRICT_ALWAYS_MSG(ec == std::errc{} && std::isfinite(x) && x != 0,
                            "float128 literal overflowed to infinity or underflowed to zero.",
                            literal);
   return Strict128{x};
}
#endif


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
/// @pre `x` is within the finite range of the target type and conversion does not underflow to
/// zero.
/// @note The compiler first rounds the literal to `long double`. Underflow to zero during
/// that initial conversion cannot be detected here.
consteval Strict<float> operator""_sf(long double x) {
   return detail::to_lower_precision_literal<float>(x);
}


/// @brief Converts a floating-point literal to `Strict<double>`.
/// @copydetails operator""_sf(long double)
consteval Strict<double> operator""_sd(long double x) {
   return detail::to_lower_precision_literal<double>(x);
}


/// @brief Converts a floating-point literal to `Strict<long double>`.
/// @pre `x` is finite.
consteval Strict<long double> operator""_sld(long double x) {
   ASSERT_STRICT_ALWAYS_MSG(constants::lowest<long double>.val() <= x
                               && x <= constants::highest<long double>.val(),
                            "long double literal must be finite.");
   return Strict{x};
}


#ifdef STRICT_FLOAT16
/// @brief Converts a floating-point literal to `Strict<float16>`.
/// @copydetails operator""_sf(long double)
consteval Strict<float16> operator""_sf16(long double x) {
   return detail::to_lower_precision_literal<float16>(x);
}


/// @brief Converts a floating-point literal to `Strict<bfloat16>`.
/// @copydetails operator""_sf(long double)
consteval Strict<bfloat16> operator""_sbf16(long double x) {
   return detail::to_lower_precision_literal<bfloat16>(x);
}
#endif


#ifdef STRICT_FLOAT128
/// @brief Converts a floating-point literal to `Strict<float128>` at runtime.
/// @pre The literal is within the finite range of `float128` and conversion does not
/// underflow to zero.
template <char... chars>
Strict128 operator""_sq() {
   static constexpr char text[] = {chars..., '\0'};
   static constexpr std::string_view literal{text};
   constexpr bool hex = literal.starts_with("0x") || literal.starts_with("0X");
   static_assert(literal.find_first_of(hex ? "pP" : ".eE") != std::string_view::npos,
                 "A float128 literal requires floating-point syntax.");

   // from_chars accepts neither digit separators nor a hexadecimal prefix.
   static constexpr auto filtered = [] {
      std::array<char, sizeof...(chars) + 1> result{};
      std::ranges::remove_copy(literal.substr(hex ? 2 : 0), result.begin(), '\'');
      return result;
   }();
   constexpr std::string_view token{filtered.data()};
   // Only the significand determines whether a zero result is legitimate.
   constexpr auto significand = token.substr(0, token.find_first_of(hex ? "pP" : "eE"));
   if constexpr(significand.find_first_not_of("0.") == std::string_view::npos) {
      return Strict128{};
   }
   constexpr auto fmt = hex ? std::chars_format::hex : std::chars_format::general;
   return detail::parse_nonzero_float128_literal(token, fmt, literal);
}
#endif


} // namespace spp::inline literals
