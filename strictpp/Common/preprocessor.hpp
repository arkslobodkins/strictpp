// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Utilities for applying a macro to each variadic argument.


#pragma once


#define STRICT_DETAIL_PARENS ()


// Repeated rescanning allows deferred calls to expand.
#define STRICT_DETAIL_EXPAND1(...) __VA_ARGS__

#define STRICT_DETAIL_EXPAND2(...) \
   STRICT_DETAIL_EXPAND1(          \
      STRICT_DETAIL_EXPAND1(STRICT_DETAIL_EXPAND1(STRICT_DETAIL_EXPAND1(__VA_ARGS__))))

#define STRICT_DETAIL_EXPAND3(...) \
   STRICT_DETAIL_EXPAND2(          \
      STRICT_DETAIL_EXPAND2(STRICT_DETAIL_EXPAND2(STRICT_DETAIL_EXPAND2(__VA_ARGS__))))

#define STRICT_DETAIL_EXPAND(...) \
   STRICT_DETAIL_EXPAND3(         \
      STRICT_DETAIL_EXPAND3(STRICT_DETAIL_EXPAND3(STRICT_DETAIL_EXPAND3(__VA_ARGS__))))


#define STRICT_DETAIL_FOR_EACH_STEP(action, x, ...) \
   action(x) __VA_OPT__(STRICT_DETAIL_FOR_EACH_AGAIN STRICT_DETAIL_PARENS(action, __VA_ARGS__))

#define STRICT_DETAIL_FOR_EACH_AGAIN() STRICT_DETAIL_FOR_EACH_STEP

#define STRICT_DETAIL_FOR_EACH(action, ...) \
   __VA_OPT__(STRICT_DETAIL_EXPAND(STRICT_DETAIL_FOR_EACH_STEP(action, __VA_ARGS__)))
