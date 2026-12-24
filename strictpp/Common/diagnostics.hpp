// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Implements `STRICT_VALUE_DIAG_STR` for internal diagnostic string formatting and
/// provides a `DiagnosticFormatter` specializations for supported built-in types and `std::string`.
/// @details Other types require a specialization of `spp::detail::DiagnosticFormatter`.


#pragma once


#include "builtin_IO.hpp"
#include "builtin_traits.hpp"
#include "preprocessor.hpp"

#include <ostream>
#include <sstream>
#include <string>
#include <string_view>
#include <type_traits>


namespace spp::detail {


template <typename T>
struct DiagnosticFormatter;


template <Builtin T>
struct DiagnosticFormatter<T> {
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
   static void write(std::ostream& stream, const std::string& x) {
      stream << x;
   }
};


template <typename T>
void write_diagnostic(std::ostream& stream, const T& x, const std::string_view label) {
   stream << label << ": ";
   DiagnosticFormatter<std::remove_cvref_t<T>>::write(stream, x);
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


// Constructs labeled diagnostics with default formatting.
// Returns an empty string on stream failure or when an exception is caught.
// Enclose expressions containing template or initializer commas in parentheses.
#define STRICT_VALUE_DIAG_STR(...)                                                                 \
   ::spp::detail::value_diag_str([&]([[maybe_unused]] ::std::ostream& strict_detail_diag_stream) { \
      STRICT_DETAIL_FOR_EACH(STRICT_DETAIL_DIAG_ONE, __VA_ARGS__)                                  \
   })
