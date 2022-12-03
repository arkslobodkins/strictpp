// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Traits and aliases for `Complex` types.


#pragma once


#include "strictpp/Common/builtin_traits.hpp"
#include "strictpp/Common/common_traits.hpp"
#include "strictpp/Scalar/Strict/strict_traits.hpp"
#include "strictpp/Scalar/Strict/strict_val.hpp"


namespace spp {


template <StrictStandardFloating S>
   requires(!IsConst<S>)
class Complex;


template <StandardFloating T>
using StrictComplex = Complex<Strict<T>>;


namespace detail {


template <typename T>
constexpr inline bool is_strict_complex_v = false;


template <StrictStandardFloating S>
   requires(!IsConst<S>)
constexpr inline bool is_strict_complex_v<Complex<S>> = true;


} // namespace detail


} // namespace spp
