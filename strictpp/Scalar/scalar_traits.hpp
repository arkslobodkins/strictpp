// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Concepts for `Strict` and `Complex` scalar types.


#pragma once


#include "strictpp/Scalar/Complex/complex_traits.hpp"
#include "strictpp/Scalar/Strict/strict_traits.hpp"

#include <type_traits>


namespace spp {


template <typename T> concept ScalarComplex = detail::is_strict_complex_v<std::remove_const_t<T>>;


template <typename T> concept ScalarFloating = StrictFloating<T> || ScalarComplex<T>;


/// @brief Scalar types supporting arithmetic, excluding `StrictBool`.
template <typename T> concept ScalarArithmetic = StrictInteger<T> || ScalarFloating<T>;


template <typename T> concept Scalar = StrictBuiltin<T> || ScalarComplex<T>;


} // namespace spp
