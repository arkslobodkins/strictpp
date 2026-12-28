// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Implements `STRICT_VALUE_DIAG_STR` for internal diagnostic string formatting and
/// provides `DiagnosticFormatter` specializations for supported built-in types and `std::string`.
/// @details Each `spp::detail::DiagnosticFormatter` specialization provides `type_string()` for
/// the type label and `write()` for the value.


#pragma once


#include "builtin_IO.hpp"
#include "builtin_traits.hpp"
#include "common_traits.hpp"
#include "preprocessor.hpp"

#include <ostream>
#include <sstream>
#include <string>
#include <string_view>
#include <type_traits>


namespace spp::detail {


template <Builtin T>
[[nodiscard]] constexpr const char* builtin_type_string() noexcept {
   if constexpr(SameAs<T, bool>) {
      return "bool";
   } else if constexpr(SameAs<T, int>) {
      return "int";
   } else if constexpr(SameAs<T, unsigned int>) {
      return "unsigned int";
   } else if constexpr(SameAs<T, long int>) {
      return "long int";
   } else if constexpr(SameAs<T, unsigned long int>) {
      return "unsigned long int";
   } else if constexpr(SameAs<T, float>) {
      return "float";
   } else if constexpr(SameAs<T, double>) {
      return "double";
   } else if constexpr(SameAs<T, long double>) {
      return "long double";
#ifdef STRICT_FLOAT16
   } else if constexpr(SameAs<T, float16>) {
      return "float16";
   } else if constexpr(SameAs<T, bfloat16>) {
      return "bfloat16";
#endif
   } else {
      static_assert(Floating128<T>);
      return "float128";
   }
}


template <typename T>
struct DiagnosticFormatter;


template <Builtin T>
struct DiagnosticFormatter<T> {
   [[nodiscard]] static constexpr const char* type_string() noexcept {
      return builtin_type_string<T>();
   }

   static void write(std::ostream& stream, T x) {
      if constexpr(Boolean<T>) {
         write_value(stream, x, true);
      } else if constexpr(Integer<T>) {
         write_value(stream, x, true);
      } else {
         write_value(stream, x, true, default_precision<T>, true);
      }
   }
};


template <>
struct DiagnosticFormatter<std::string> {
   [[nodiscard]] static constexpr const char* type_string() noexcept {
      return "std::string";
   }

   static void write(std::ostream& stream, const std::string& x) {
      stream << x;
   }
};


template <typename T>
void write_diagnostic(std::ostream& stream, const T& x, const std::string_view label) {
   using Formatter = DiagnosticFormatter<std::remove_cvref_t<T>>;
   stream << label << " [" << Formatter::type_string() << "]: ";
   Formatter::write(stream, x);
   stream << '\n';
}


template <typename Factory>
[[nodiscard]] std::string diagnostic_string(const Factory& factory) noexcept {
#if defined(__cpp_exceptions) || defined(_CPPUNWIND)
   try {
#endif
      return std::string{factory()};
#if defined(__cpp_exceptions) || defined(_CPPUNWIND)
   } catch(...) {
      return {};
   }
#endif
}


template <typename Writer>
[[nodiscard]] std::string value_diag_str(const Writer& writer) noexcept {
   return diagnostic_string([&] {
      std::ostringstream stream;
      writer(stream);
      return stream ? stream.str() : std::string{};
   });
}


} // namespace spp::detail


#define STRICT_DETAIL_DIAG_ONE(x) \
   ::spp::detail::write_diagnostic(strict_detail_diag_stream, (x), #x);


#define STRICT_DETAIL_DIAGNOSTIC_STRING(...) \
   ::spp::detail::diagnostic_string([&] { return ::std::string{(__VA_ARGS__)}; })


// Prints each expression, its type, and its value with default formatting.
// Returns an empty string on stream failure or when an exception is caught.
// Enclose expressions containing template or initializer commas in parentheses.
#define STRICT_VALUE_DIAG_STR(...)                                                                 \
   ::spp::detail::value_diag_str([&]([[maybe_unused]] ::std::ostream& strict_detail_diag_stream) { \
      STRICT_DETAIL_FOR_EACH(STRICT_DETAIL_DIAG_ONE, __VA_ARGS__)                                  \
   })
