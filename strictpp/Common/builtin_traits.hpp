// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Concepts, aliases, and size requirements for supported built-in types.


#pragma once


#include "common_traits.hpp"
#include "feature_support.hpp"

#include <climits>
#include <limits>


namespace spp {


static_assert(sizeof(float) * CHAR_BIT == 32, "strict++ requires 32-bit float.");
static_assert(sizeof(double) * CHAR_BIT == 64, "strict++ requires 64-bit double.");
using float32 = float;
using float64 = double;

#ifdef STRICT_QUAD_PRECISION
static_assert(sizeof(__float128) * CHAR_BIT == 128, "strict++ requires 128-bit __float128.");
using float128 = __float128;
#endif


// Use std::numeric_limits instead of sizeof and CHAR_BIT because some algorithms may rely on the
// exact range of the integer types.
static_assert(std::numeric_limits<int>::digits == 31, "strict++ requires 32-bit int.");
static_assert(std::numeric_limits<unsigned>::digits == 32,
              "strict++ requires 32-bit unsigned int.");
static_assert(std::numeric_limits<long>::digits == 63, "strict++ requires 64-bit long int.");
static_assert(std::numeric_limits<unsigned long>::digits == 64,
              "strict++ requires 64-bit unsigned long int.");


/// @brief Identifies `int` or `long int`.
/// @details Const-qualified, volatile-qualified, and reference types are rejected.
template <typename T> concept SignedInteger = SameAs<T, int> || SameAs<T, long int>;


/// @brief Identifies `unsigned int` or `unsigned long int`.
/// @details Const-qualified, volatile-qualified, and reference types are rejected.
template <typename T> concept UnsignedInteger =
   SameAs<T, unsigned int> || SameAs<T, unsigned long int>;


/// @brief Identifies types satisfying `SignedInteger` or `UnsignedInteger`.
template <typename T> concept Integer = SignedInteger<T> || UnsignedInteger<T>;


/// @brief Identifies `float`, `double`, or `long double`.
/// @details Const-qualified, volatile-qualified, and reference types are rejected.
template <typename T> concept StandardFloating =
   SameAs<T, float> || SameAs<T, double> || SameAs<T, long double>;


/// @brief Identifies `float128` when `STRICT_QUAD_PRECISION` is enabled.
/// @details Remains defined as `false` when `STRICT_QUAD_PRECISION` is disabled,
/// so generic code can use `Quadruple<T>` without preprocessor guards.
/// Const-qualified, volatile-qualified, and reference types are rejected.
#ifdef STRICT_QUAD_PRECISION
template <typename T> concept Quadruple = SameAs<T, float128>;
#else
template <typename T> concept Quadruple = false;
#endif


/// @brief Identifies supported floating-point types.
/// @details Accepts `StandardFloating` types and, when `STRICT_QUAD_PRECISION` is enabled,
/// `float128`.
template <typename T> concept Floating = StandardFloating<T> || Quadruple<T>;


/// @brief Identifies types satisfying `Floating` or `Integer`; `bool` is excluded.
template <typename T> concept Real = Floating<T> || Integer<T>;


/// @brief Identifies `bool`.
/// @details Const-qualified, volatile-qualified, and reference types are rejected.
template <typename T> concept Boolean = SameAs<T, bool>;


/// @brief Identifies built-in types supported by strict++.
/// @details Accepts `Boolean`, `Integer`, or `Floating` types. Other built-in types,
/// const-qualified types, volatile-qualified types, and reference types are rejected.
template <typename T> concept Builtin = Boolean<T> || Real<T>;


/// @brief Identifies supported built-in types other than `float128`.
/// @details Accepts `Boolean`, `Integer`, or `StandardFloating` types.
template <typename T> concept NotQuadruple = Boolean<T> || Integer<T> || StandardFloating<T>;


} // namespace spp
