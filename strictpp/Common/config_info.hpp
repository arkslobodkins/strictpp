// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Reports build configuration and standard library feature support used across the library.


#pragma once


#include "feature_support.hpp"

#include <iostream>
#include <version>


namespace spp {


inline void print_config_info() {
#ifndef STRICT_DEBUG_OFF
   std::cout << "debug checks: ON" << '\n';
#else
   std::cout << "debug checks: OFF" << '\n';
#endif

#ifndef STRICT_ERROR_EXCEPTIONS
   std::cout << "error handling: ASSERTIONS" << '\n';
#else
   std::cout << "error handling: EXCEPTIONS" << '\n';
#endif

#ifndef STRICT_STACKTRACE
   std::cout << "C++23 stacktrace: OFF" << '\n';
#else
   std::cout << "C++23 stacktrace: ON" << '\n';
#endif

#ifdef STRICT_STDFLOAT_2023
   std::cout << "C++23 stdfloat: ON" << '\n';

#ifdef STRICT_FLOAT16
   std::cout << "16-bit floating point: AVAILABLE" << '\n';
#else
   std::cout << "16-bit floating point: UNAVAILABLE" << '\n';
#endif
#ifdef STRICT_QUAD_PRECISION
   std::cout << "quadruple precision: AVAILABLE" << '\n';
#else
   std::cout << "quadruple precision: UNAVAILABLE" << '\n';
#endif

#else
   std::cout << "C++23 stdfloat: OFF" << '\n';
#endif

#if defined(__cpp_lib_constexpr_cmath) && __cpp_lib_constexpr_cmath >= 202'202L
   std::cout << "constexpr math (C++23): AVAILABLE" << '\n';
#else
   std::cout << "constexpr math (C++23): UNAVAILABLE" << '\n';
#endif

#if defined(__cpp_lib_constexpr_cmath) && __cpp_lib_constexpr_cmath >= 202'306L
   std::cout << "constexpr math (C++26): AVAILABLE" << '\n';
#else
   std::cout << "constexpr math (C++26): UNAVAILABLE" << '\n';
#endif

#if defined(__cpp_lib_constexpr_complex) && __cpp_lib_constexpr_complex >= 202'306L
   std::cout << "constexpr complex math (C++26): AVAILABLE" << '\n';
#else
   std::cout << "constexpr complex math (C++26): UNAVAILABLE" << '\n';
#endif
}


} // namespace spp
