// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Wrappers for `Strict` values designed to provide additional type safety
/// when used as function arguments.


#pragma once


#include "strictpp/Common/builtin_traits.hpp"
#include "strictpp/Common/common_traits.hpp"
#include "strictpp/Common/error.hpp"

#include "strict_diagnostics.hpp"
#include "strict_traits.hpp"
#include "strict_val.hpp"


namespace spp {


namespace detail {


template <Builtin T, int type_id, typename = WrapperADLTag>
class [[nodiscard]] ScalarWrapper final {
public:
   constexpr explicit ScalarWrapper() = default;

   constexpr explicit ScalarWrapper(T x) noexcept : x_{x} {
   }

   constexpr explicit ScalarWrapper(Strict<T> x) noexcept : x_{x} {
   }

   constexpr ScalarWrapper(auto x) = delete;

   constexpr ScalarWrapper& operator=(auto) = delete;

   constexpr Strict<T> get() const noexcept {
      return x_;
   }

private:
   Strict<T> x_;
};


} // namespace detail


/// @brief Stores a `Strict<T>` value. Constructed explicitly either from `Strict<T>` or `T`.
/// Supports class template argument deduction (CTAD) when the compiler implements C++20 deduction
/// for alias templates.
template <Builtin T>
using Low = detail::ScalarWrapper<T, 0>;

/// @copydoc Low
template <Builtin T>
using High = detail::ScalarWrapper<T, 1>;

/// @copydoc Low
template <Builtin T>
using Value = detail::ScalarWrapper<T, 2>;


namespace detail {


template <bool is_explicit, bool non_negative, int type_id, typename = WrapperADLTag>
class [[nodiscard]] SignedIntegerWrapper final {
public:
   constexpr explicit(is_explicit) SignedIntegerWrapper() = default;

   template <SignedInteger T>
   constexpr explicit(is_explicit) SignedIntegerWrapper(T x) noexcept(!non_negative)
      : SignedIntegerWrapper(Strict<T>{x}) {
   }

   template <SignedInteger T>
   constexpr explicit(is_explicit) SignedIntegerWrapper(Strict<T> x) noexcept(!non_negative)
      : x_{to_index_t(x)} {
      if constexpr(non_negative) {
         ASSERT_STRICT_DEBUG(x_.val() >= 0, STRICT_VALUE_DIAG_STR(x));
      }
   }

   constexpr index_t get() const noexcept {
      return x_;
   }

private:
   index_t x_;
};


template <bool is_explicit, int type_id, typename = WrapperADLTag>
class [[nodiscard]] UnsignedIntegerWrapper final {
public:
   constexpr explicit(is_explicit) UnsignedIntegerWrapper() = default;

   template <UnsignedInteger T>
   constexpr explicit(is_explicit) UnsignedIntegerWrapper(T x) noexcept
      : UnsignedIntegerWrapper(Strict<T>{x}) {
   }

   template <UnsignedInteger T>
   constexpr explicit(is_explicit) UnsignedIntegerWrapper(Strict<T> x) noexcept
      : x_{strict_cast<unsigned long int>(x)} {
   }

   constexpr UnsignedIntegerWrapper& operator=(auto) = delete;

   constexpr StrictULong get() const noexcept {
      return x_;
   }

private:
   StrictULong x_;
};


template <int type_id, typename = WrapperADLTag>
class [[nodiscard]] StructuralSignedIntegerWrapper final {
public:
   constexpr StructuralSignedIntegerWrapper() = default;

   template <SignedInteger T>
   constexpr StructuralSignedIntegerWrapper(T x) noexcept : x{x} {
   }

   template <SignedInteger T>
   constexpr StructuralSignedIntegerWrapper(Strict<T> x) noexcept : x{builtin_cast<long int>(x)} {
   }

   constexpr index_t get() const noexcept {
      return index_t{x};
   }

   // Public built-in storage makes this a structural type usable as a non-type template
   // parameter. index_t has non-public members and is not a structural type.
   long int x{};
};


template <int type_id, typename = WrapperADLTag>
class [[nodiscard]] BooleanWrapper final {
public:
   constexpr BooleanWrapper() = default;

   template <Boolean T>
   constexpr BooleanWrapper(T x) noexcept : x_{x} {
   }

   template <Boolean T>
   constexpr BooleanWrapper(Strict<T> x) noexcept : x_{x} {
   }

   constexpr StrictBool get() const noexcept {
      return x_;
   }

private:
   StrictBool x_;
};


} // namespace detail


/// @brief Stores `StrictLong`. Implicitly constructible from `int`, `long int`, `StrictInt`, and
/// `StrictLong`.
using ImplicitInt = detail::SignedIntegerWrapper<false, false, 0>;

/// @copybrief ImplicitInt
/// @pre Constructor argument is non-negative.
using ImplicitNonNegativeInt = detail::SignedIntegerWrapper<false, true, 1>;

/// @brief Stores a public `long int` member, making the type structural and usable as a
/// non-type template parameter.
using ImplicitStructuralInt = detail::StructuralSignedIntegerWrapper<0>;

/// @brief Stores a `StrictULong` value. Constructed explicitly from `unsigned int`,
/// `unsigned long int`, `StrictUInt`, or `StrictULong`.
using Seed = detail::UnsignedIntegerWrapper<true, 0>;

/// @brief Stores `StrictBool`. Implicitly constructible from `bool` and `StrictBool`.
using ImplicitBool = detail::BooleanWrapper<0>;


} // namespace spp
