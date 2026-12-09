// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Specialization of `spp::detail::DiagnosticFormatter` for `Strict`.


#pragma once


#include "strictpp/Common/builtin_traits.hpp"
#include "strictpp/Common/diagnostics.hpp"

#include "strict_traits.hpp"

#include <ostream>


namespace spp::detail {


template <Builtin T>
struct DiagnosticFormatter<Strict<T>> {
   static void write(std::ostream& stream, Strict<T> x) {
      DiagnosticFormatter<T>::write(stream, x.val());
   }
};


} // namespace spp::detail
