// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Printing utilities for `Builtin` and `Scalar` values.


#pragma once


#include "strictpp/Common/builtin_traits.hpp"
#include "strictpp/Common/diagnostics.hpp"
#include "strictpp/Common/preprocessor.hpp"
#include "strictpp/Scalar/Complex/complex_IO.hpp"
#include "strictpp/Scalar/Complex/complex_diagnostics.hpp"
#include "strictpp/Scalar/Strict/strict_IO.hpp"
#include "strictpp/Scalar/Strict/strict_diagnostics.hpp"
#include "strictpp/Scalar/Strict/strict_val.hpp"

#include "scalar_traits.hpp"

#include <iostream>
#include <string>


namespace spp {


/// @brief Prints a `Builtin` or `Scalar` value to `std::cout`, followed by `'\n'`.
/// Prepends `msg` followed by `": "` when `msg` is nonempty.
/// @details `Builtin` values use the same formatting as their `Strict` counterparts.
/// Uses the locale and formatting settings of `std::cout`, except those overridden by
/// `format`. Overridden formatting settings are restored, including when output throws.
template <typename T>
   requires(Builtin<T> || Scalar<T>)
void print_msg(const T& x, const std::string& msg) {
   if constexpr(Builtin<T>) {
      print_msg(Strict<T>{x}, msg);
   } else {
      if(!msg.empty()) {
         std::cout << msg << ": ";
      }
      std::cout << x << '\n';
   }
}


/// @brief Prints `Builtin` and `Scalar` values to `std::cout`. Each value is followed by `'\n'`.
/// @copydetails print_msg
template <typename... T>
   requires((Builtin<T> || Scalar<T>) && ...)
void print(const T&... x) {
   static_assert(sizeof...(x) > 0, "print() requires at least one argument");
   (..., print_msg(x, ""));
}


/// @brief Prints a `Builtin` or `Scalar` value to `std::cout`, followed by two `'\n'`
/// characters: one to end the current line and one for additional newline.
/// Prepends `msg` followed by `": "` when `msg` is nonempty.
/// @copydetails print_msg
template <typename T>
   requires(Builtin<T> || Scalar<T>)
void printn_msg(const T& x, const std::string& msg) {
   print_msg(x, msg);
   std::cout << '\n';
}


/// @brief Prints `Builtin` and `Scalar` values to `std::cout`.
/// Each value is followed by `'\n'`.
/// Last value is followed by an extra `'\n'` for additional newline.
/// @copydetails print_msg
template <typename... T>
   requires((Builtin<T> || Scalar<T>) && ...)
void printn(const T&... x) {
   static_assert(sizeof...(x) > 0, "printn() requires at least one argument");
   (..., print_msg(x, ""));
   std::cout << '\n';
}


namespace detail {


template <typename T>
   requires(Builtin<T> || Scalar<T>)
void print_msg_t(const T& x, const std::string& msg) {
   print_msg(x, msg + " [" + DiagnosticFormatter<T>::type_string() + "]");
}


} // namespace detail


} // namespace spp


#define STRICT_DETAIL_PRINT_ONE(x) ::spp::print_msg((x), #x);


/// @brief Prints `Builtin` and `Scalar` expressions to `std::cout`, prefixed by a string
/// that represents the expression in the source code. Each expression is followed by `'\n'`.
/// @copydetails spp::print_msg
/// @note Enclose expressions containing template or initializer commas in parentheses.
#define PRINT_SCALAR_MSG(...)                                            \
   do {                                                                  \
      static_assert(false __VA_OPT__(|| true),                           \
                    "PRINT_SCALAR_MSG requires at least one argument."); \
      STRICT_DETAIL_FOR_EACH(STRICT_DETAIL_PRINT_ONE, __VA_ARGS__)       \
   } while(false)


/// @brief Prints `Builtin` and `Scalar` expressions to `std::cout`, prefixed by a string
/// that represents the expression in the source code. Each expression is followed by `'\n'`.
/// Last expression is followed by an extra `'\n'` for additional newline.
/// @copydetails PRINT_SCALAR_MSG
#define PRINTN_SCALAR_MSG(...)       \
   do {                              \
      PRINT_SCALAR_MSG(__VA_ARGS__); \
      ::std::cout << '\n';           \
   } while(false)


#define STRICT_DETAIL_PRINT_ONE_T(x) ::spp::detail::print_msg_t((x), #x);


#define PRINT_SCALAR_MSG_T(...)                                            \
   do {                                                                    \
      static_assert(false __VA_OPT__(|| true),                             \
                    "PRINT_SCALAR_MSG_T requires at least one argument."); \
      STRICT_DETAIL_FOR_EACH(STRICT_DETAIL_PRINT_ONE_T, __VA_ARGS__)       \
   } while(false)


#define PRINTN_SCALAR_MSG_T(...)       \
   do {                                \
      PRINT_SCALAR_MSG_T(__VA_ARGS__); \
      ::std::cout << '\n';             \
   } while(false)
