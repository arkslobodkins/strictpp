// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Assertion macros and exception support.


#pragma once


#include "diagnostics.hpp"
#include "feature_support.hpp"

#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>


#ifdef STRICT_ERROR_EXCEPTIONS
#include <new>
#endif

#ifdef STRICT_STACKTRACE
#include <stacktrace>
#endif


namespace spp {


/// @brief Exception thrown by strictpp checks when `STRICT_ERROR_EXCEPTIONS` is enabled.
/// @details Inherits from `std::runtime_error` to guarantee nonthrowing copy construction and copy
/// assignment.
class [[nodiscard]] StrictException : public std::runtime_error {
public:
   using std::runtime_error::runtime_error;
};


namespace detail {


#ifdef STRICT_ERROR_EXCEPTIONS
// Copying the preconstructed exception is nonthrowing.
inline const StrictException fallback_assertion_exception{
   "strictpp assertion failed. Details unavailable."};
#endif


#ifdef STRICT_STACKTRACE
inline void print_stacktrace() {
   const auto trace = std::stacktrace::current();
   std::cerr << "Stacktrace:\n";
   for(const auto& frame : trace) {
      std::cerr << frame << '\n';
   }
}

inline std::string stacktrace_msg() {
   const auto trace = std::stacktrace::current();
   std::string msg = "Stacktrace:\n";
   for(const auto& frame : trace) {
      msg += std::to_string(frame);
      msg += '\n';
   }
   return msg;
}

#else
constexpr void print_stacktrace() {
}

constexpr std::string stacktrace_msg() noexcept {
   return {};
}
#endif


// Used to construct error messages for StrictException.
// Building the std::string may allocate memory and throw.
[[nodiscard]] inline std::string assertion_message(const std::string_view condition,
                                                   const std::string_view msg, const char* file,
                                                   const char* func, int line,
                                                   const std::string_view diagnostics = {}) {
   auto message = std::string{"File: "} + file + ", function: " + func
                + ", line: " + std::to_string(line) + ":\n";
   message += condition;
   message += " failed.\n";
   if(!msg.empty()) {
      message += "Message: ";
      message += msg;
      message += '\n';
   }
   if(!diagnostics.empty()) {
      message += "Diagnostics:\n";
      message += diagnostics;
      if(diagnostics.back() != '\n') {
         message += '\n';
      }
   }
#if defined(__cpp_exceptions) || defined(_CPPUNWIND)
   try {
      message += stacktrace_msg();
   } catch(...) {
   }
#endif
   return message;
}


// Used when printing error messages inside assertion_failed. Avoids building a std::string
// so diagnostics are less likely to fail under memory pressure.
inline void print_assertion_message(const std::string_view condition, const std::string_view msg,
                                    const char* file, const char* func, int line,
                                    const std::string_view diagnostics = {}) {
   std::cerr << "File: " << file << ", function: " << func << ", line: " << std::dec << line
             << ":\n"
             << condition << " failed.\n";
   if(!msg.empty()) {
      std::cerr << "Message: " << msg << '\n';
   }
   if(!diagnostics.empty()) {
      std::cerr << "Diagnostics:\n" << diagnostics;
      if(diagnostics.back() != '\n') {
         std::cerr << '\n';
      }
   }
}


[[noreturn]] inline void assertion_failed(const std::string_view condition,
                                          const std::string_view msg, const char* file,
                                          const char* func, int line,
                                          const std::string_view diagnostics = {}) noexcept {
#if defined(__cpp_exceptions) || defined(_CPPUNWIND)
   // Compiler exceptions are enabled; catch each step independently so later diagnostics and
   // flushing are still attempted if an earlier step throws.
   try {
      print_assertion_message(condition, msg, file, func, line, diagnostics);
   } catch(...) {
   }

   try {
      print_stacktrace();
   } catch(...) {
   }

   try {
      std::cerr.flush();
   } catch(...) {
   }

#else
   // Compiler exceptions are disabled; attempt diagnostics without try/catch.
   print_assertion_message(condition, msg, file, func, line, diagnostics);
   print_stacktrace();
   std::cerr.flush();
#endif

   std::abort();
}


} // namespace detail


} // namespace spp


/// @def ASSERT_STRICT_ABORT_ALWAYS_MSG(condition, msg, ...)
/// @brief Check that is always enabled regardless of `STRICT_DEBUG_OFF`.
/// @details Aborts on failure even when `STRICT_ERROR_EXCEPTIONS` is defined.
/// An optional third argument supplies diagnostic text. Evaluates `condition` once and evaluates
/// `msg` and the diagnostic text only on failure. When compiler exceptions are enabled, exceptions
/// from diagnostic construction are caught and the diagnostic text is supplied as an empty string.
#define ASSERT_STRICT_ABORT_ALWAYS_MSG(condition, msg, ...)                       \
   do {                                                                           \
      if(!(condition)) {                                                          \
         ::spp::detail::assertion_failed(                                         \
            #condition,                                                           \
            (msg),                                                                \
            __FILE__,                                                             \
            __func__,                                                             \
            __LINE__ __VA_OPT__(, STRICT_DETAIL_DIAGNOSTIC_STRING(__VA_ARGS__))); \
      }                                                                           \
   } while(false)

/// @copybrief ASSERT_STRICT_ABORT_ALWAYS_MSG
/// @details Equivalent to `ASSERT_STRICT_ABORT_ALWAYS_MSG(condition, "")`.
#define ASSERT_STRICT_ABORT_ALWAYS(condition) ASSERT_STRICT_ABORT_ALWAYS_MSG(condition, "")


/// @def ASSERT_STRICT_ABORT_DEBUG_MSG(condition, msg, ...)
/// @brief Debug check that aborts on failure.
/// @details When `STRICT_DEBUG_OFF` is not defined, equivalent to `ASSERT_STRICT_ABORT_ALWAYS_MSG`.
/// When `STRICT_DEBUG_OFF` is defined, it is a no-op.
/// @note This check is independent of `NDEBUG`.
#ifndef STRICT_DEBUG_OFF
#define ASSERT_STRICT_ABORT_DEBUG_MSG(condition, msg, ...) \
   ASSERT_STRICT_ABORT_ALWAYS_MSG(condition, msg __VA_OPT__(, __VA_ARGS__))
#else
#define ASSERT_STRICT_ABORT_DEBUG_MSG(condition, msg, ...) ((void)0)
#endif

/// @copybrief ASSERT_STRICT_ABORT_DEBUG_MSG
/// @details Equivalent to `ASSERT_STRICT_ABORT_DEBUG_MSG(condition, "")`.
#define ASSERT_STRICT_ABORT_DEBUG(condition) ASSERT_STRICT_ABORT_DEBUG_MSG(condition, "")


/// @def ASSERT_STRICT_ALWAYS_MSG(condition, msg, ...)
/// @brief Check that is always enabled regardless of `STRICT_DEBUG_OFF`.
/// @details Throws `spp::StrictException` on failure when `STRICT_ERROR_EXCEPTIONS` is defined.
/// Otherwise, aborts. If building the detailed exception throws `std::bad_alloc`, throws a
/// preconstructed `spp::StrictException` with a generic message.
/// When `STRICT_STACKTRACE` is enabled, the detailed exception includes a stack trace when
/// available. An optional third argument supplies diagnostic text. Evaluates `condition` once and
/// evaluates `msg` and the diagnostic text only on failure. When compiler exceptions are enabled,
/// exceptions from diagnostic construction are caught and the diagnostic text is supplied as an
/// empty string.
#ifndef STRICT_ERROR_EXCEPTIONS
#define ASSERT_STRICT_ALWAYS_MSG(condition, msg, ...) \
   ASSERT_STRICT_ABORT_ALWAYS_MSG(condition, msg __VA_OPT__(, __VA_ARGS__))
#else
#define ASSERT_STRICT_ALWAYS_MSG(condition, msg, ...)                                 \
   do {                                                                               \
      if(!(condition)) {                                                              \
         try {                                                                        \
            throw ::spp::StrictException{::spp::detail::assertion_message(            \
               #condition,                                                            \
               (msg),                                                                 \
               __FILE__,                                                              \
               __func__,                                                              \
               __LINE__ __VA_OPT__(, STRICT_DETAIL_DIAGNOSTIC_STRING(__VA_ARGS__)))}; \
         } catch(const ::std::bad_alloc&) {                                           \
            throw ::spp::detail::fallback_assertion_exception;                        \
         }                                                                            \
      }                                                                               \
   } while(false)
#endif

/// @copybrief ASSERT_STRICT_ALWAYS_MSG
/// @details Equivalent to `ASSERT_STRICT_ALWAYS_MSG(condition, "")`.
#define ASSERT_STRICT_ALWAYS(condition) ASSERT_STRICT_ALWAYS_MSG(condition, "")


/// @def ASSERT_STRICT_DEBUG_MSG(condition, msg, ...)
/// @brief Debug check that either throws or aborts on failure.
/// @details When `STRICT_DEBUG_OFF` is not defined, equivalent to `ASSERT_STRICT_ALWAYS_MSG`.
/// When `STRICT_DEBUG_OFF` is defined, it is a no-op.
/// @note This check is independent of `NDEBUG`.
#ifndef STRICT_DEBUG_OFF
#define ASSERT_STRICT_DEBUG_MSG(condition, msg, ...) \
   ASSERT_STRICT_ALWAYS_MSG(condition, msg __VA_OPT__(, __VA_ARGS__))
#else
#define ASSERT_STRICT_DEBUG_MSG(condition, msg, ...) ((void)0)
#endif

/// @copybrief ASSERT_STRICT_DEBUG_MSG
/// @details Equivalent to `ASSERT_STRICT_DEBUG_MSG` with an empty message.
/// An optional second argument supplies diagnostic text.
#define ASSERT_STRICT_DEBUG(condition, ...) \
   ASSERT_STRICT_DEBUG_MSG(condition, "" __VA_OPT__(, __VA_ARGS__))
