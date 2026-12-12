// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief IO settings and stream overloads for `Strict`.


#pragma once


#include "strictpp/Common/builtin_IO.hpp"
#include "strictpp/Common/builtin_traits.hpp"
#include "strictpp/Common/common_traits.hpp"
#include "strictpp/Common/diagnostics.hpp"
#include "strictpp/Common/error.hpp"

#include "auxiliary_types.hpp"
#include "strict_constants.hpp"
#include "strict_traits.hpp"
#include "strict_val.hpp"

#include <cctype>
#include <ios>
#include <istream>
#include <limits>
#include <locale>
#include <ostream>
#include <sstream>
#include <string>

#ifdef STRICT_QUAD_PRECISION
#include <cerrno>
#include <quadmath.h>
#endif


namespace spp {


namespace detail {


class StreamFormatGuard final {
public:
   explicit StreamFormatGuard(std::ios& stream) noexcept
      : stream_{stream},
        flags_{stream.flags()},
        precision_{stream.precision()} {
   }

   StreamFormatGuard(const StreamFormatGuard&) = delete;
   StreamFormatGuard& operator=(const StreamFormatGuard&) = delete;

   ~StreamFormatGuard() noexcept {
      stream_.flags(flags_);
      stream_.precision(precision_);
   }

private:
   std::ios& stream_;
   std::ios::fmtflags flags_;
   std::streamsize precision_;
};


/// @brief Controls IO formatting settings for `Strict` scalars.
/// @details By default, `Strict` floating-point values use scientific notation with sufficient
/// precision to preserve finite values when converted to a string and back. This guarantee does
/// not generally hold in fixed notation. For `StrictBool`, `std::boolalpha` is enabled by default.
/// Uppercase output is enabled by default.
/// @note `Strict` input operators leave the stream's formatting flags and precision unchanged.
/// Output operators restore the stream's formatting flags and precision, including when an
/// exception is thrown. Stream error state is preserved, and width retains its normal
/// one-operation behavior.
class StrictFormat {
public:
   /// @brief Resets all settings to their default values.
   StrictFormat& reset() noexcept {
      boolalpha_ = true_sb;
      scientific_ = true_sb;
      uppercase_ = true_sb;
      precision_[0] = default_precision<float>;
      precision_[1] = default_precision<double>;
      precision_[2] = default_precision<long double>;
      precision_[3] = default_quad_precision;
      return *this;
   }

   StrictBool is_boolalpha() const noexcept {
      return boolalpha_;
   }

   StrictFormat& boolalpha(ImplicitBool b) noexcept {
      boolalpha_ = b.get();
      return *this;
   }

   StrictBool is_scientific() const noexcept {
      return scientific_;
   }

   StrictFormat& scientific(ImplicitBool b) noexcept {
      scientific_ = b.get();
      return *this;
   }

   StrictBool is_uppercase() const noexcept {
      return uppercase_;
   }

   StrictFormat& uppercase(ImplicitBool b) noexcept {
      uppercase_ = b.get();
      return *this;
   }

   /// @return Currently used precision for `Strict<T>`, defined as the number of digits after the
   /// decimal point.
   template <Floating T>
   StrictInt precision() const noexcept {
      if constexpr(SameAs<T, float>) {
         return Strict{precision_[0]};
      } else if constexpr(SameAs<T, double>) {
         return Strict{precision_[1]};
      } else if constexpr(SameAs<T, long double>) {
         return Strict{precision_[2]};
      } else {
         return Strict{precision_[3]};
      }
   }

   /// @brief Sets the same precision for all floating-point types, defined as the number of digits
   /// after the decimal point.
   /// @pre The value of `digits` is representable as `int`.
   StrictFormat& precision(ImplicitNonNegativeInt digits) {
      const int precision = checked_precision(digits);
      precision_[0] = precision;
      precision_[1] = precision;
      precision_[2] = precision;
      precision_[3] = precision;
      return *this;
   }

   /// @brief Sets the precision only for `Strict<float>`, defined as the number of digits after the
   /// decimal point.
   /// @pre The value of `digits` is representable as `int`.
   StrictFormat& precision_float(ImplicitNonNegativeInt digits) {
      precision_[0] = checked_precision(digits);
      return *this;
   }

   /// @brief Sets the precision only for `Strict<double>`, defined as the number of digits after
   /// the decimal point.
   /// @pre The value of `digits` is representable as `int`.
   StrictFormat& precision_double(ImplicitNonNegativeInt digits) {
      precision_[1] = checked_precision(digits);
      return *this;
   }

   /// @brief Sets the precision only for `Strict<long double>`, defined as the number of digits
   /// after the decimal point.
   /// @pre The value of `digits` is representable as `int`.
   StrictFormat& precision_long_double(ImplicitNonNegativeInt digits) {
      precision_[2] = checked_precision(digits);
      return *this;
   }

#ifdef STRICT_QUAD_PRECISION
   /// @brief Sets the precision only for `Strict<float128>`, defined as the number of digits after
   /// the decimal point.
   /// @pre The value of `digits` is representable as `int`.
   StrictFormat& precision_quad(ImplicitNonNegativeInt digits) {
      precision_[3] = checked_precision(digits);
      return *this;
   }
#endif

private:
   StrictBool boolalpha_{true};
   StrictBool scientific_{true};
   StrictBool uppercase_{true};
   int precision_[4]{default_precision<float>,
                     default_precision<double>,
                     default_precision<long double>,
                     default_quad_precision};

   [[nodiscard]] static constexpr int checked_precision(ImplicitNonNegativeInt digits) {
      ASSERT_STRICT_ALWAYS_MSG(digits.get().val() <= std::numeric_limits<int>::max(),
                               "Precision exceeds the maximum representable int.");
      return real_cast<int>(digits.get());
   }
};


[[nodiscard]] inline std::string read_as_string(std::istream& is) {
   std::string str;
   is.width(0);
   is >> str;
   ASSERT_STRICT_ALWAYS(is);
   return str;
}


[[nodiscard]] inline std::string to_lowercase(const std::string& str) {
   std::string lower(str);
   for(char& c : lower) {
      c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
   }
   return lower;
}


} // namespace detail


/// @brief Global instance of `StrictFormat` for controlling IO formatting settings for `Strict`
/// scalars.
inline detail::StrictFormat format;


/// @brief Input stream operator for `StrictBool` scalars.
/// @details Reads a complete Boolean token that must be terminated by whitespace or EOF, using the
/// locale of `is`. Uses the `boolalpha` setting of `format` to select textual or numeric input.
/// Assigns the parsed value to `x` only on success. Otherwise, leaves `x` unchanged and triggers
/// error handling.
template <Boolean T>
std::istream& operator>>(std::istream& is, Strict<T>& x) {
   const auto str = detail::read_as_string(is);

   std::istringstream input{str};
   input.imbue(is.getloc());
   input.flags(is.flags());
   input >> (format.is_boolalpha() ? std::boolalpha : std::noboolalpha);
   T v;
   input >> v;

   // peek() is used because matching a Boolean name does not necessarily set eofbit.
   if(!input || (!input.eof() && input.peek() != std::char_traits<char>::eof())) {
      is.setstate(std::ios::failbit);
   }
   ASSERT_STRICT_ALWAYS_MSG(is, "", STRICT_VALUE_DIAG_STR(str));
   x = Strict{v};
   return is;
}


/// @brief Input stream operator for `Strict` integer scalars.
/// @details Reads a complete integer token that must be terminated by whitespace or EOF, using the
/// locale and integer base settings of `is`. The base can be set with `std::dec`, `std::oct`, or
/// `std::hex`. Assigns the parsed value to `x` only if conversion succeeds without overflow.
/// Otherwise, leaves `x` unchanged and triggers error handling.
template <Integer T>
std::istream& operator>>(std::istream& is, Strict<T>& x) {
   const auto str = detail::read_as_string(is);

   std::istringstream input{str};
   input.imbue(is.getloc());
   input.flags(is.flags());
   T v;
   input >> v;

   // Reject overflow; !input is true on overflow.
   // Reject trailing characters, !input.eof() is true if non-whitespace characters follow.
   if(!input || !input.eof()) {
      is.setstate(std::ios::failbit);
   }
   ASSERT_STRICT_ALWAYS_MSG(is, "", STRICT_VALUE_DIAG_STR(str));
   x = Strict{v};
   return is;
}


/// @brief Input stream operator for `Strict` standard floating-point scalars.
/// @details Reads a complete floating-point token that must be terminated by whitespace or EOF,
/// using the locale of `is`. Supports decimal and scientific notation, but does not support
/// hexadecimal floating-point notation. Rejects overflow and underflow to zero; nonzero subnormal
/// results are accepted. Accepts case-insensitive `inf`, `infinity`, and `nan`, each optionally
/// preceded by `+` or `-`. Assigns the parsed value to `x` only on success. Otherwise, leaves `x`
/// unchanged and triggers error handling.
template <StandardFloating T>
std::istream& operator>>(std::istream& is, Strict<T>& x) {
   static_assert(std::numeric_limits<T>::has_infinity,
                 "Floating-point input requires infinity support.");
   static_assert(std::numeric_limits<T>::has_quiet_NaN,
                 "Floating-point input requires quiet NaN support.");

   const auto str = detail::read_as_string(is);

   std::string special = detail::to_lowercase(str);
   const bool negative = special.front() == '-';
   if(special.front() == '+' || negative) {
      special.erase(0, 1);
   }

   T v;
   if(special == "inf" || special == "infinity") {
      // Read infinity.
      const T infinity = std::numeric_limits<T>::infinity();
      v = negative ? -infinity : infinity;
   } else if(special == "nan") {
      // Read NaN.
      const T nan = std::numeric_limits<T>::quiet_NaN();
      v = negative ? -nan : nan;
   } else {
      std::istringstream input{str};
      input.imbue(is.getloc());
      input.flags(is.flags());
      input >> v;

      // Reject overflow; !input is true on overflow.
      // Reject trailing characters, !input.eof() is true if non-whitespace characters follow.
      if(!input || !input.eof()) {
         is.setstate(std::ios::failbit);
      } else if(v == T{0}) {
         // Reject underflow to zero.
         const auto exponent = str.find_first_of("eE");
         const auto nonzero = str.find_first_of("123456789");
         if(nonzero != std::string::npos && nonzero < exponent) {
            is.setstate(std::ios::failbit);
         }
      }
   }
   ASSERT_STRICT_ALWAYS_MSG(is, "", STRICT_VALUE_DIAG_STR(str));
   x = Strict{v};
   return is;
}


/// @brief Output stream operator for `StrictBool`.
/// @details Uses the `boolalpha` setting of `format` to select textual or numeric output.
template <Boolean T>
std::ostream& operator<<(std::ostream& os, Strict<T> x) {
   const detail::StreamFormatGuard guard{os};
   return detail::write_value(os, T{x}, format.is_boolalpha().val());
}


/// @brief Output stream operator for `Strict` integer scalars.
/// @details In decimal notation, signed integers always include a sign;
/// unsigned integers do not.
/// Uses the `uppercase` setting of `format` for hexadecimal output.
template <Integer T>
std::ostream& operator<<(std::ostream& os, Strict<T> x) {
   const detail::StreamFormatGuard guard{os};
   return detail::write_value(os, T{x}, format.is_uppercase().val());
}


/// @brief Output stream operator for `Strict` standard floating-point scalars.
/// @details Uses the `scientific` setting of `format` to select scientific or fixed notation.
/// Uses the precision configured for `T` in `format`, expressed as digits after the decimal point.
/// Uses the `uppercase` setting of `format` for exponents and special values.
template <StandardFloating T>
std::ostream& operator<<(std::ostream& os, Strict<T> x) {
   const detail::StreamFormatGuard guard{os};
   return detail::write_value(os,
                              T{x},
                              format.is_scientific().val(),
                              format.precision<T>().val(),
                              format.is_uppercase().val());
}


#ifdef STRICT_QUAD_PRECISION
/// @brief Input stream operator for raw `float128` values.
/// @copydetails operator>>(std::istream&, Strict<Q>&)
/// @note Since `float128` is a built-in type, argument-dependent lookup does not find this
/// overload in `spp`. Bring it into scope with `using spp::operator>>;` for raw `float128` input.
template <Quadruple T>
std::istream& operator>>(std::istream& is, T& x) {
   std::string str;
   is >> str;
   ASSERT_STRICT_ALWAYS(is);

   const char* const s = str.c_str();
   char* p_end = nullptr;
   const int saved_errno = errno;
   errno = 0;
   const T value = strtoflt128(s, &p_end);
   const bool range_error = errno == ERANGE;
   errno = saved_errno;

   // ERANGE also reports nonzero subnormal results, which are accepted.
   const bool valid_range =
      !range_error || (value >= -FLT128_MIN && value <= FLT128_MIN && value != 0);
   if(p_end == s || p_end != s + str.size() || !valid_range) {
      is.setstate(std::ios::failbit);
   }
   ASSERT_STRICT_ALWAYS_MSG(is, "", STRICT_VALUE_DIAG_STR(str));
   x = value;

   return is;
}


/// @brief Input stream operator for `Strict128` scalars.
/// @details Reads a complete floating-point token that must be terminated by whitespace or EOF.
/// Numeric conversion uses the current C numeric locale. Supports decimal, scientific, and
/// hexadecimal notation. Rejects overflow and underflow to zero. Accepts case-insensitive `inf`,
/// `infinity`, and `nan`, each optionally preceded by `+` or `-`, and NaN payload forms (such as
/// nan(123)) recognized by `strtoflt128`. Assigns the parsed value to `x` only on success.
/// Otherwise, leaves `x` unchanged and triggers error handling.
template <Quadruple Q>
std::istream& operator>>(std::istream& is, Strict<Q>& x) {
   Q v;
   is >> v;
   ASSERT_STRICT_ALWAYS(is);
   x = Strict{v};
   return is;
}


/// @brief Output stream operator for raw `float128` values.
/// @copydetails operator<<(std::ostream&, Strict<Q>)
/// @note Since `float128` is a built-in type, argument-dependent lookup does not find this
/// overload in `spp`. Bring it into scope with `using spp::operator<<;` for raw `float128` output.
template <Quadruple T>
std::ostream& operator<<(std::ostream& os, T x) {
   const detail::StreamFormatGuard guard{os};
   return detail::write_value(os,
                              x,
                              format.is_scientific().val(),
                              format.precision<T>().val(),
                              format.is_uppercase().val());
}


/// @brief Output stream operator for `Strict128` scalars.
/// @details Uses the `scientific` setting of `format` to select scientific or fixed notation.
/// Uses the precision configured for `float128` in `format`, expressed as digits after the
/// decimal point. Numeric formatting uses the current C numeric locale.
/// Uses the `uppercase` setting of `format` for exponents and special values.
template <Quadruple Q>
std::ostream& operator<<(std::ostream& os, Strict<Q> x) {
   return spp::operator<<(os, Q{x});
}
#endif


} // namespace spp
