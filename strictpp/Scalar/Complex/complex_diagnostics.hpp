// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Specialization of `spp::detail::DiagnosticFormatter` for `Complex`.


#pragma once


#include "strictpp/Common/diagnostics.hpp"
#include "strictpp/Scalar/Strict/strict_diagnostics.hpp"
#include "strictpp/Scalar/Strict/strict_traits.hpp"

#include "complex_traits.hpp"

#include <ostream>


namespace spp::detail {


template <StrictStandardFloating S>
struct DiagnosticFormatter<Complex<S>> {
   static void write(std::ostream& stream, const Complex<S>& x) {
      stream << '(';
      DiagnosticFormatter<S>::write(stream, x.real());
      stream << ',';
      DiagnosticFormatter<S>::write(stream, x.imag());
      stream << ')';
   }
};


} // namespace spp::detail
