// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Argument constraints for random generation of `Builtin`, `Strict`, and `Complex` values.


#pragma once


#include "strictpp/Common/builtin_traits.hpp"
#include "strictpp/Common/common_traits.hpp"
#include "strictpp/Scalar/Complex/auxiliary_types.hpp"
#include "strictpp/Scalar/Complex/complex_traits.hpp"
#include "strictpp/Scalar/Strict/auxiliary_types.hpp"
#include "strictpp/Scalar/Strict/strict_traits.hpp"

#include <cstddef>


namespace spp::detail {


template <typename T>
struct RandomBuiltinType {
   using type = T;
};


template <Builtin T>
struct RandomBuiltinType<Strict<T>> {
   using type = T;
};


template <typename T>
using RandomBuiltinTypeOf = RandomBuiltinType<T>::type;


/// @return Whether all arguments before the last two are writable `ScalarType` lvalues.
/// Returns `false` if fewer than two arguments are provided.
template <typename ScalarType, typename... Args>
consteval bool valid_remaining_random_outputs() {
   if constexpr(sizeof...(Args) < 2) {
      return false;
   } else {
      constexpr bool matches[sizeof...(Args)] = {SameAs<Args, ScalarType&>...};
      for(std::size_t i = 0; i < sizeof...(Args) - 2; ++i) {
         if(!matches[i]) {
            return false;
         }
      }
      return true;
   }
}


template <typename S, typename... Args> concept ValidRandomArguments =
   Real<RandomBuiltinTypeOf<S>> && detail::valid_remaining_random_outputs<S, Args...>()
   && SameAs<Low<RandomBuiltinTypeOf<S>>, RemoveCVRef<detail::SecondLastTypeOf<Args...>>>
   && SameAs<High<RandomBuiltinTypeOf<S>>, RemoveCVRef<detail::LastTypeOf<Args...>>>;


template <typename T, typename... Args> concept ValidComplexRandomArguments =
   StandardFloating<T> && detail::valid_remaining_random_outputs<StrictComplex<T>, Args...>()
   && SameAs<ComplexLow<T>, RemoveCVRef<detail::SecondLastTypeOf<Args...>>>
   && SameAs<ComplexHigh<T>, RemoveCVRef<detail::LastTypeOf<Args...>>>;


} // namespace spp::detail
