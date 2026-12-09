// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief IO settings for `Complex`.


#pragma once


#include "strictpp/Common/error.hpp"
#include "strictpp/Scalar/Strict/strict_IO.hpp"
#include "strictpp/Scalar/Strict/strict_traits.hpp"

#include "complex_val.hpp"

#include <complex>
#include <istream>
#include <ostream>


namespace spp {


/// @brief Input stream operator for `Complex`, using `std::complex` extraction.
/// @details Leaves `x` unchanged and triggers error handling if extraction fails.
template <StrictStandardFloating S>
std::istream& operator>>(std::istream& is, Complex<S>& x) {
   typename Complex<S>::value_type value{};
   is >> value;
   ASSERT_STRICT_ALWAYS(is);
   x = Complex<S>{value};
   return is;
}


/// @brief Output stream operator for `Complex`, using `Strict` formatting for each component.
/// @details Writes the real and imaginary components in parentheses, separated by a comma.
template <StrictStandardFloating S>
std::ostream& operator<<(std::ostream& os, const Complex<S>& x) {
   return os << '(' << x.real() << ',' << x.imag() << ')';
}


} // namespace spp
