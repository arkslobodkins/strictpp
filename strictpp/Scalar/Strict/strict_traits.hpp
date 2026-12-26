// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Concepts and aliases for `Strict` types.


#pragma once


#include "strictpp/Common/builtin_traits.hpp"
#include "strictpp/Common/common_traits.hpp"

#include <type_traits>


namespace spp {


template <Builtin T>
struct Strict;


namespace detail {


template <typename T>
constexpr inline bool is_strict_builtin_v = false;


template <Builtin U>
constexpr inline bool is_strict_builtin_v<Strict<U>> = true;


} // namespace detail


/// @brief Identifies `Strict` value types, including const-qualified types.
/// @details Rejects references, volatile-qualified types, and derived classes.
/// @note Works with forward-declared `Strict` types.
template <typename T> concept StrictBuiltin = detail::is_strict_builtin_v<std::remove_const_t<T>>;


template <typename T> concept StrictFloating = StrictBuiltin<T> && Floating<ValueTypeOf<T>>;


template <typename T> concept StrictStandardFloating =
   StrictFloating<T> && StandardFloating<ValueTypeOf<T>>;


template <typename T> concept StrictInteger = StrictBuiltin<T> && Integer<ValueTypeOf<T>>;


/// @brief Identifies whether every type in `Args` satisfies `StrictBuiltin`.
/// @details An empty pack satisfies this concept.
template <typename... Args> concept AllStrict = (... && StrictBuiltin<Args>);


/// @brief Preferred type for container sizes, indices, and loop counters.
/// @details Uses `long int`, the widest signed integer type supported by strict++.
using index_t = Strict<long int>;


using StrictBool = Strict<bool>;
using StrictInt = Strict<int>;
using StrictLong = Strict<long int>;
using StrictUInt = Strict<unsigned int>;
using StrictULong = Strict<unsigned long int>;
using Strict32 = Strict<float32>;
using Strict64 = Strict<float64>;
using StrictLDouble = Strict<long double>;
#ifdef STRICT_FLOAT16
using Strict16 = Strict<float16>;
using StrictB16 = Strict<bfloat16>;
#endif
#ifdef STRICT_FLOAT128
using Strict128 = Strict<float128>;
#endif


} // namespace spp
