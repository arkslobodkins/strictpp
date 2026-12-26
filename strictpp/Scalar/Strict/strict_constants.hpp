// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Predefined `Strict` values, mathematical constants, and numeric limits.
/// @details Provides variable templates for commonly used integer values, Boolean constants,
/// and values from `std::numbers` and `std::numeric_limits`. Numeric limits and mathematical
/// constants are grouped in `spp::constants`.


#pragma once


#include "strictpp/Common/builtin_traits.hpp"

#include "strict_traits.hpp"
#include "strict_val.hpp"

#include <limits>
#include <numbers>


namespace spp {


/// @note `Zero<bool>` is equivalent to `StrictBool{false}`.
template <Builtin T>
constexpr inline Strict<T> Zero = strict_cast<T>(0);


/// @note `One<bool>` is equivalent to `StrictBool{true}`.
template <Builtin T>
constexpr inline Strict<T> One = strict_cast<T>(1);


template <Real T>
constexpr inline Strict<T> Thousand = strict_cast<T>(1'000);


/// @note `Million` is exactly representable by all supported floating-point types except 16-bit
/// floats.
template <Real T>
   requires(!Floating16<T>)
constexpr inline Strict<T> Million = strict_cast<T>(1'000'000);


/// @note `Billion` is exactly representable by all supported floating-point types except 16-bit
/// floats.
template <Real T>
   requires(!Floating16<T>)
constexpr inline Strict<T> Billion = strict_cast<T>(1'000'000'000);


constexpr inline StrictBool true_sb{true};


constexpr inline StrictBool false_sb{false};


namespace constants {


template <Floating T>
constexpr inline Strict<T> infinity{std::numeric_limits<T>::infinity()};


/// @brief Difference between 1 and the next larger representable value of `T`.
/// @note For binary round-to-nearest arithmetic, unit roundoff is `epsilon<T> / 2`.
template <Floating T>
constexpr inline Strict<T> epsilon{std::numeric_limits<T>::epsilon()};

/// @copydoc epsilon
constexpr inline auto epsilon_sf = epsilon<float>;
/// @copydoc epsilon
constexpr inline auto epsilon_sd = epsilon<double>;
/// @copydoc epsilon
constexpr inline auto epsilon_sld = epsilon<long double>;
#ifdef STRICT_FLOAT128
/// @copydoc epsilon
constexpr inline auto epsilon_sq = epsilon<float128>;
#endif


/// @brief Lowest finite representable value of `T`.
/// @details Zero for unsigned integers; the most negative value for signed integers;
/// `-highest<T>` for floating-point types.
template <Real T>
constexpr inline Strict<T> lowest{std::numeric_limits<T>::lowest()};


/// @brief Highest finite representable value of `T`.
template <Real T>
constexpr inline Strict<T> highest{std::numeric_limits<T>::max()};


template <Floating T>
constexpr inline Strict<T> pi{std::numbers::pi_v<T>};

constexpr inline auto pi_sf = pi<float>;
constexpr inline auto pi_sd = pi<double>;
constexpr inline auto pi_sld = pi<long double>;
#ifdef STRICT_FLOAT128
constexpr inline auto pi_sq = pi<float128>;
#endif


template <Floating T>
constexpr inline Strict<T> e{std::numbers::e_v<T>};

constexpr inline auto e_sf = e<float>;
constexpr inline auto e_sd = e<double>;
constexpr inline auto e_sld = e<long double>;
#ifdef STRICT_FLOAT128
constexpr inline auto e_sq = e<float128>;
#endif


template <Floating T>
constexpr inline Strict<T> ln2{std::numbers::ln2_v<T>};

constexpr inline auto ln2_sf = ln2<float>;
constexpr inline auto ln2_sd = ln2<double>;
constexpr inline auto ln2_sld = ln2<long double>;
#ifdef STRICT_FLOAT128
constexpr inline auto ln2_sq = ln2<float128>;
#endif


template <Floating T>
constexpr inline Strict<T> sqrt2{std::numbers::sqrt2_v<T>};

constexpr inline auto sqrt2_sf = sqrt2<float>;
constexpr inline auto sqrt2_sd = sqrt2<double>;
constexpr inline auto sqrt2_sld = sqrt2<long double>;
#ifdef STRICT_FLOAT128
constexpr inline auto sqrt2_sq = sqrt2<float128>;
#endif


} // namespace constants


} // namespace spp
