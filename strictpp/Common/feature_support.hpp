// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Feature detection, configuration checks, and compiler portability macros.


#pragma once


#include <version>


// Make sure exceptions are available if STRICT_ERROR_EXCEPTIONS is enabled.
// Check the standard feature-test macro __cpp_exceptions or _CPPUNWIND for MSVC.
#if defined(STRICT_ERROR_EXCEPTIONS) && !defined(__cpp_exceptions) && !defined(_CPPUNWIND)
#error STRICT_ERROR_EXCEPTIONS requires compiler exception support.
#endif


// Make sure stacktrace is available if STRICT_STACKTRACE is enabled.
#if defined(STRICT_STACKTRACE) && !defined(__cpp_lib_stacktrace)
#error STACKTRACE IS NOT AVAILABLE. Compile without STRICT_STACKTRACE or compile with C++23 stacktrace support.
#endif


// Make sure either 16-bit or 128-bit features are available from C++23 floating-point types if
// STRICT_STDFLOAT_2023 is enabled.
#if defined(STRICT_STDFLOAT_2023)

#if defined(__STDCPP_FLOAT16_T__) && defined(__STDCPP_BFLOAT16_T__)
#define STRICT_FLOAT16
#endif

#if defined(__STDCPP_FLOAT128_T__)
#define STRICT_QUAD_PRECISION
#endif

#if !defined(STRICT_FLOAT16) && !defined(STRICT_QUAD_PRECISION)
#error STRICT_STDFLOAT_2023 requires support for either std::float16_t and std::bfloat16_t or std::float128_t.
#endif

#endif


// C++23 constexpr <cmath> functions.
#if defined(__cpp_lib_constexpr_cmath) && __cpp_lib_constexpr_cmath >= 202'202L
#define CONSTEXPR_MATH_2023 constexpr
#else
#define CONSTEXPR_MATH_2023
#endif


// C++26 constexpr <cmath> functions.
#if defined(__cpp_lib_constexpr_cmath) && __cpp_lib_constexpr_cmath >= 202'306L
#define CONSTEXPR_MATH_2026 constexpr
#else
#define CONSTEXPR_MATH_2026
#endif


// C++26 constexpr complex math.
#if defined(__cpp_lib_constexpr_complex) && __cpp_lib_constexpr_complex >= 202'306L
#define CONSTEXPR_COMPLEX_MATH_2026 constexpr
#else
#define CONSTEXPR_COMPLEX_MATH_2026
#endif


// __clang__ is also defined for Intel LLVM compiler.
#if defined(__GNUC__) || defined(__clang__) || defined(__INTEL_COMPILER)
#define STRICT_RESTRICT __restrict
#else
#define STRICT_RESTRICT
#endif
