// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief User-defined literals for constructing pure imaginary `Complex` values.
/// @details Unlike standard library complex literals, only floating-point overloads are provided.
/// They use corresponding `Strict` literals for conversion and compile-time validation.


#pragma once


#include "strictpp/Scalar/Strict/strict_literals.hpp"
#include "strictpp/Scalar/Strict/strict_val.hpp"

#include "complex_traits.hpp"
#include "complex_val.hpp"


namespace spp::inline literals {


/// @brief Constructs a pure imaginary `StrictComplex<float>` value.
/// @copydetails operator""_sf(long double)
consteval StrictComplex<float> operator""_sfi(long double x) {
   return StrictComplex<float>{{}, operator""_sf(x)};
}


/// @brief Constructs a pure imaginary `StrictComplex<double>` value.
/// @copydetails operator""_sd(long double)
consteval StrictComplex<double> operator""_sdi(long double x) {
   return StrictComplex<double>{{}, operator""_sd(x)};
}


/// @brief Constructs a pure imaginary `StrictComplex<long double>` value.
/// @copydetails operator""_sld(long double)
consteval StrictComplex<long double> operator""_sldi(long double x) {
   return StrictComplex<long double>{{}, operator""_sld(x)};
}


} // namespace spp::inline literals
