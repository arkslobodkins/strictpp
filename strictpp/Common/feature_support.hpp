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


// Make sure __float128 is available if STRICT_QUAD_PRECISION is enabled.
#if defined(STRICT_QUAD_PRECISION) && !defined(__SIZEOF_FLOAT128__)
#error STRICT_QUAD_PRECISION requires compiler and target support for __float128.
#endif


// Make sure std::float16_t and std::bfloat16_t are available if STRICT_FLOAT16 is enabled.
#if defined(STRICT_FLOAT16) && (!defined(__STDCPP_FLOAT16_T__) || !defined(__STDCPP_BFLOAT16_T__))
#error STRICT_FLOAT16 requires compiler and target support for std::float16_t and std::bfloat16_t.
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
