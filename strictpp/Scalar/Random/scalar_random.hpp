// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Random value generation for `Builtin`, `Strict`, and `Complex` values.
/// @details All overloads share a thread-local `std::mt19937` engine initialized from
/// `std::random_device`.
/// @see `spp::detail::RandomGenerator` for endpoint behavior and precision limitations.


#pragma once


#include "strictpp/Common/common.hpp"
#include "strictpp/Scalar/Complex/complex.hpp"
#include "strictpp/Scalar/Strict/strict.hpp"
#include "strictpp/Scalar/scalar_traits.hpp"

#include "random_generator.hpp"
#include "strict_random_traits.hpp"

#include <utility>


namespace spp {


namespace detail {


template <Builtin T>
Strict<T> rands(Strict<T> low, Strict<T> high) {
   const RandomGenerator<T> g{low, high};
   return g.random();
}


template <Real T>
Strict<T> rands_not0(Strict<T> low, Strict<T> high) {
   ASSERT_STRICT_DEBUG_MSG(!(is_zero(low) && is_zero(high)),
                           "Cannot generate a nonzero value from [0, 0].");
   if constexpr(Floating128<T>) {
      ASSERT_STRICT_DEBUG_MSG(
         !(low <= Zero<T> && high >= Zero<T> && is_zero(low.sld()) && is_zero(high.sld())),
         "Cannot generate a nonzero value: both bounds round to zero in long double.",
         STRICT_VALUE_DIAG_STR(low, high));
   }

   const RandomGenerator<T> g{low, high};
   while(true) {
      if(const Strict<T> r = g.random(); !is_zero(r)) {
         return r;
      }
   }
}


template <StandardFloating T>
StrictComplex<T> complex_rands(const StrictComplex<T>& low, const StrictComplex<T>& high) {
   const RandomGenerator<T> real_generator{low.real(), high.real()};
   const RandomGenerator<T> imag_generator{low.imag(), high.imag()};
   return StrictComplex<T>{real_generator.random(), imag_generator.random()};
}


template <StandardFloating T>
StrictComplex<T> complex_rands_not0(const StrictComplex<T>& low, const StrictComplex<T>& high) {
   ASSERT_STRICT_DEBUG_MSG(!(is_zero(low) && is_zero(high)),
                           "Cannot generate a nonzero complex value from the zero rectangle.");
   const RandomGenerator<T> real_generator{low.real(), high.real()};
   const RandomGenerator<T> imag_generator{low.imag(), high.imag()};
   while(true) {
      const StrictComplex<T> value{real_generator.random(), imag_generator.random()};
      if(!is_zero(value)) {
         return value;
      }
   }
}


} // namespace detail


/// @brief Generates a random value on the interval [low, high].
/// @pre `low <= high`.
/// @pre For standard floating-point types, `low`, `high`, and `high - low` are finite.
/// @pre For `float16` and `bfloat16`, the bounds and their difference must be finite in `float`.
/// @pre For quadruple precision, the bounds converted to `long double` and their difference are
/// finite.
template <Real T>
Strict<T> rands(Strict<T> low, Strict<T> high) {
   return detail::rands(low, high);
}


/// @copydoc rands(Strict<T>, Strict<T>)
template <Real T>
Strict<T> rands(Low<T> low, High<T> high) {
   return detail::rands(low.get(), high.get());
}


/// @brief Generates a random value on the interval [0, 1] (or [false, true] if `T` is `bool`).
template <Builtin T>
Strict<T> rands() {
   return detail::rands(Zero<T>, One<T>);
}


/// @brief Generates a nonzero random value on the interval [low, high].
/// @pre Bounds meet the preconditions of
/// @ref rands(Strict<T>,Strict<T>) "the bounded generator".
/// @pre `low` and `high` are not both zero.
/// @pre For quadruple precision, an interval containing zero must not have both bounds round to
/// zero when converted to `long double`.
template <Real T>
Strict<T> rands_not0(Strict<T> low, Strict<T> high) {
   return detail::rands_not0(low, high);
}


/// @copydoc rands_not0(Strict<T>, Strict<T>)
template <Real T>
Strict<T> rands_not0(Low<T> low, High<T> high) {
   return detail::rands_not0(low.get(), high.get());
}


/// @brief Generates a nonzero random value on the interval [0, 1].
template <Floating T>
Strict<T> rands_not0() {
   return detail::rands_not0(Zero<T>, One<T>);
}


/// @brief Generates random values on the interval [low, high].
/// @details All outputs must be writable lvalues of the same type, either `T` or `Strict<T>`,
/// where `T` is a `Real` type.
/// The final two arguments must be `Low<T>` and `High<T>`. Outputs are assigned from left to
/// right; repeated outputs retain their last generated value.
/// @pre Bounds meet the preconditions of
/// @ref rands(Strict<T>,Strict<T>) "the bounded generator".
template <typename S, typename... Args>
   requires(detail::ValidRandomArguments<S, Args...>)
void random(S& value, Args&&... values_and_bounds) {
   using T = detail::RandomBuiltinTypeOf<S>;
   const Low<T> low = detail::second_last_value_of(values_and_bounds...);
   const High<T> high = detail::last_value_of(values_and_bounds...);
   value = S{rands(low, high)};

   if constexpr(sizeof...(Args) >= 3) {
      random(std::forward<Args>(values_and_bounds)...);
   }
}


/// @brief Generates a random `StrictComplex` value in a rectangle.
/// @details The real and imaginary components are generated independently between
/// `low.real()` and `high.real()`, and between `low.imag()` and `high.imag()`, respectively.
/// @pre `low.real() <= high.real()` and `low.imag() <= high.imag()`.
/// @pre All component bounds and both component interval widths are finite.
template <StandardFloating T>
StrictComplex<T> complex_rands(const StrictComplex<T>& low, const StrictComplex<T>& high) {
   return detail::complex_rands(low, high);
}


/// @copydoc complex_rands(const StrictComplex<T>&, const StrictComplex<T>&)
template <StandardFloating T>
StrictComplex<T> complex_rands(const ComplexLow<T>& low, const ComplexHigh<T>& high) {
   return detail::complex_rands(low.get(), high.get());
}


/// @brief Generates a random `StrictComplex` value with each component in [0, 1].
template <StandardFloating T>
StrictComplex<T> complex_rands() {
   return detail::complex_rands(StrictComplex<T>{}, StrictComplex<T>{One<T>, One<T>});
}


/// @brief Generates a nonzero `StrictComplex` value in a rectangle.
/// @pre Bounds meet the preconditions of
/// @ref complex_rands(const StrictComplex<T>&,const StrictComplex<T>&) "the bounded generator".
/// @pre `low` and `high` are not both complex zero.
/// @return A value with at least one nonzero component.
template <StandardFloating T>
StrictComplex<T> complex_rands_not0(const StrictComplex<T>& low, const StrictComplex<T>& high) {
   return detail::complex_rands_not0(low, high);
}


/// @copydoc complex_rands_not0(const StrictComplex<T>&, const StrictComplex<T>&)
template <StandardFloating T>
StrictComplex<T> complex_rands_not0(const ComplexLow<T>& low, const ComplexHigh<T>& high) {
   return detail::complex_rands_not0(low.get(), high.get());
}


/// @brief Generates a nonzero `StrictComplex` value with each component in [0, 1].
template <StandardFloating T>
StrictComplex<T> complex_rands_not0() {
   return detail::complex_rands_not0(StrictComplex<T>{}, StrictComplex<T>{One<T>, One<T>});
}


/// @brief Generates random `StrictComplex` values in a rectangle.
/// @details All outputs must be writable `StrictComplex<T>` lvalues of the same type. The final
/// two arguments must be `ComplexLow<T>` and `ComplexHigh<T>`, shared by every output.
/// Outputs are assigned from left to right; repeated outputs retain their last generated value.
/// @pre Bounds meet the preconditions of
/// @ref complex_rands(const StrictComplex<T>&,const StrictComplex<T>&) "the bounded generator".
template <StandardFloating T, typename... Args>
   requires(detail::ValidComplexRandomArguments<T, Args...>)
void random(StrictComplex<T>& value, Args&&... values_and_bounds) {
   const ComplexLow<T> low = detail::second_last_value_of(values_and_bounds...);
   const ComplexHigh<T> high = detail::last_value_of(values_and_bounds...);
   value = complex_rands(low, high);

   if constexpr(sizeof...(Args) >= 3) {
      random(std::forward<Args>(values_and_bounds)...);
   }
}


namespace detail {


template <Builtin T>
void random_scalar(T& x) {
   x = T{spp::rands<T>()};
}


template <Builtin T>
void random_scalar(Strict<T>& x) {
   x = spp::rands<T>();
}


template <StandardFloating T>
void random_scalar(StrictComplex<T>& x) {
   x = spp::complex_rands<T>();
}


} // namespace detail


/// @brief Generates one or more random scalars, with real values and complex components
/// in [0, 1] and Boolean values in [false, true].
/// @details Outputs may mix writable `Builtin`, `Strict` and `StrictComplex` lvalues of different
/// types. Outputs are assigned from left to right; repeated outputs retain their last generated
/// value.
template <typename... T>
   requires(((Builtin<T> || Scalar<T>) && ...) && sizeof...(T) > 0 && ((!IsConst<T>) && ...))
void random(T&... args) {
   (..., detail::random_scalar(args));
}


} // namespace spp
