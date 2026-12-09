// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Internal output formatting for supported `Builtin` types.


#pragma once


#include "builtin_traits.hpp"

#include <iomanip>
#include <ios>
#include <limits>
#include <ostream>

#ifdef STRICT_QUAD_PRECISION
#include <cstddef>
#include <quadmath.h>
#include <string>
#endif


namespace spp::detail {


// Scientific notation prints one digit before the decimal point.
template <Floating T>
constexpr inline int default_precision = std::numeric_limits<T>::max_digits10 - 1;

constexpr inline int default_quad_precision = 35;

#ifdef STRICT_QUAD_PRECISION
template <>
constexpr inline int default_precision<float128> = default_quad_precision;
#endif


template <Boolean T>
std::ostream& write_value(std::ostream& os, T x, bool boolalpha) {
   return os << (boolalpha ? std::boolalpha : std::noboolalpha) << x;
}


template <Integer T>
std::ostream& write_value(std::ostream& os, T x, bool uppercase) {
   // Unsigned integers omit the sign so they can be distinguished from signed integers.
   return os << (uppercase ? std::uppercase : std::nouppercase) << std::showpos << x;
}


template <StandardFloating T>
std::ostream& write_value(std::ostream& os, T x, bool scientific, int precision, bool uppercase) {
   os << (uppercase ? std::uppercase : std::nouppercase) << std::showpos << std::showpoint
      << std::setprecision(precision);
   return os << (scientific ? std::scientific : std::fixed) << x;
}


#ifdef STRICT_QUAD_PRECISION
template <Quadruple T>
std::ostream& write_value(std::ostream& os, T x, bool scientific, int precision, bool uppercase) {
   const std::string frmt = "%+#." + std::to_string(precision)
                          + (scientific ? (uppercase ? "QE" : "Qe") : (uppercase ? "QF" : "Qf"));
   const int size = quadmath_snprintf(nullptr, 0, frmt.c_str(), x);
   if(size <= 0) {
      os.setstate(std::ios::badbit);
      return os;
   }

   std::string buffer(static_cast<std::size_t>(size) + 1, '\0');
   const int written = quadmath_snprintf(buffer.data(), buffer.size(), frmt.c_str(), x);
   if(written != size) {
      os.setstate(std::ios::badbit);
      return os;
   }
   buffer.resize(static_cast<std::size_t>(size));
   return os << buffer;
}
#endif


class StrictFormatBuiltin {
public:
   template <Builtin T>
   std::ostream& write(std::ostream& os, T x) const {
      if constexpr(Boolean<T>) {
         return write_value(os, x, true);
      } else if constexpr(Integer<T>) {
         return write_value(os, x, true);
      } else {
         return write_value(os, x, true, default_precision<T>, true);
      }
   }
};


constexpr inline StrictFormatBuiltin format_diagnostics;


} // namespace spp::detail
