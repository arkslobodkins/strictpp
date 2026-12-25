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

#include <array>
#include <cctype>
#include <ios>
#include <istream>
#include <limits>
#include <locale>
#include <ostream>
#include <sstream>
#include <string>

#ifdef STRICT_QUAD_PRECISION
#include <charconv>
#include <cmath>
#include <string_view>
#include <system_error>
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
      precision_ = default_precisions;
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
      return Strict{precision_[precision_index<T>()]};
   }

   /// @brief Sets the same precision for all floating-point types, defined as the number of digits
   /// after the decimal point.
   /// @pre The value of `digits` is representable as `int`.
   StrictFormat& precision(ImplicitNonNegativeInt digits) {
      precision_.fill(checked_precision(digits));
      return *this;
   }

   /// @brief Sets the precision only for `Strict<T>`, defined as the number of digits after the
   /// decimal point.
   /// @pre The value of `digits` is representable as `int`.
   template <Floating T>
   StrictFormat& precision(ImplicitNonNegativeInt digits) {
      precision_[precision_index<T>()] = checked_precision(digits);
      return *this;
   }

private:
   StrictBool boolalpha_{true};
   StrictBool scientific_{true};
   StrictBool uppercase_{true};
   std::array<int, 6> precision_ = default_precisions;

   static constexpr std::array<int, 6> default_precisions{default_precision<float>,
                                                          default_precision<double>,
                                                          default_precision<long double>,
#ifdef STRICT_FLOAT16
                                                          default_precision<float16>,
                                                          default_precision<bfloat16>,
#else
                                                          0,
                                                          0,
#endif
#ifdef STRICT_QUAD_PRECISION
                                                          default_precision<float128>
#else
                                                          0
#endif
   };

   template <Floating T>
   [[nodiscard]] static consteval int precision_index() {
      if constexpr(SameAs<T, float>) {
         return 0;
      } else if constexpr(SameAs<T, double>) {
         return 1;
      } else if constexpr(SameAs<T, long double>) {
         return 2;
#ifdef STRICT_FLOAT16
      } else if constexpr(SameAs<T, float16>) {
         return 3;
      } else if constexpr(SameAs<T, bfloat16>) {
         return 4;
#endif
      } else if constexpr(Quadruple<T>) {
         return 5;
      }
   }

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


/// @brief Input stream operator for `Strict` standard and 16-bit floating-point scalars.
/// @details Reads a complete floating-point token that must be terminated by whitespace or EOF,
/// using the locale of `is`. Supports decimal and scientific notation, but does not support
/// hexadecimal floating-point notation. Rejects overflow and underflow to zero; nonzero subnormal
/// results are accepted. Accepts case-insensitive `inf`, `infinity`, and `nan`, each optionally
/// preceded by `+` or `-`. Assigns the parsed value to `x` only on success. Otherwise, leaves `x`
/// unchanged and triggers error handling.
template <typename T>
   requires StandardFloating<T> || Floating16<T>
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


/// @brief Output stream operator for `Strict` standard and 16-bit floating-point scalars.
/// @details Uses the `scientific` setting of `format` to select scientific or fixed notation.
/// Uses the precision configured for `T` in `format`, expressed as digits after the decimal point.
/// Uses the `uppercase` setting of `format` for exponents and special values.
template <typename T>
   requires StandardFloating<T> || Floating16<T>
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
   const auto str = detail::read_as_string(is);
   std::string_view token{str};

   // Handle the sign separately because from_chars does not accept a leading plus sign.
   const bool negative = token.starts_with('-');
   if(negative || token.starts_with('+')) {
      token.remove_prefix(1);
   }

   // Hexadecimal conversion expects no prefix.
   const bool hex = token.starts_with("0x") || token.starts_with("0X");
   if(hex) {
      token.remove_prefix(2);
   }

   const auto fmt = hex ? std::chars_format::hex : std::chars_format::general;
   const auto end = token.data() + token.size();
   T value{};
   const auto [ptr, ec] = std::from_chars(token.data(), end, value, fmt);

   // Reject an extra minus sign and hexadecimal prefixes on infinities and NaNs.
   if(ec != std::errc{} || ptr != end || token.starts_with('-') || (hex && !std::isfinite(value))) {
      is.setstate(std::ios::failbit);
   }
   ASSERT_STRICT_ALWAYS_MSG(is, "", STRICT_VALUE_DIAG_STR(str));
   x = negative ? -value : value;
   return is;
}


/// @brief Input stream operator for `Strict128` scalars.
/// @details Reads a complete floating-point token that must be terminated by whitespace or EOF.
/// Numeric conversion is locale-independent. Supports decimal, scientific, and hexadecimal
/// notation. Rejects overflow and underflow to zero. Accepts nonzero subnormal results,
/// case-insensitive `inf`, `infinity`, and `nan`, and NaN payload forms such as `nan(123)`
/// recognized by `std::from_chars`. An optional `+` or `-` may precede any value.
/// Assigns the parsed value to `x` only on success. Otherwise, leaves `x` unchanged and
/// triggers error handling.
template <Quadruple Q>
std::istream& operator>>(std::istream& is, Strict<Q>& x) {
   Q v;
   spp::operator>>(is, v);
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
/// decimal point. Numeric formatting is locale-independent.
/// Uses the `uppercase` setting of `format` for exponents and special values.
template <Quadruple Q>
std::ostream& operator<<(std::ostream& os, Strict<Q> x) {
   return spp::operator<<(os, Q{x});
}
#endif


} // namespace spp
