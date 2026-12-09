// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Seeded, `constexpr` random value generation for `Builtin`, `Strict`, and `Complex`
/// values.
/// @details With the same strict++ version, toolchain, and floating-point environment,
/// identical seeds reproduce the same results with the same types, bounds, and argument order.
/// @see `spp::detail::ConstexprRandomGenerator` for distribution and precision limitations.


#pragma once


#include "strictpp/Common/common.hpp"
#include "strictpp/Scalar/Complex/complex.hpp"
#include "strictpp/Scalar/Strict/strict.hpp"
#include "strictpp/Scalar/scalar_traits.hpp"

#include "constexpr_random_generator.hpp"
#include "strict_random_traits.hpp"

#include <utility>


namespace spp {


namespace detail {


template <Builtin T>
constexpr Strict<T> constexpr_rands(StrictULong seed, Strict<T> low, Strict<T> high) {
   ConstexprRandomGenerator<T> g{seed, low, high};
   return g.random();
}


template <Real T>
constexpr Strict<T> constexpr_rands_not0(StrictULong seed, Strict<T> low, Strict<T> high) {
   ASSERT_STRICT_DEBUG_MSG(!(is_zero(low) && is_zero(high)),
                           "Cannot generate a nonzero value from [0, 0].");

   ConstexprRandomGenerator<T> g{seed, low, high};
   while(true) {
      if(const Strict<T> r = g.random(); !is_zero(r)) {
         return r;
      }
   }
}


template <StandardFloating T>
constexpr StrictComplex<T> constexpr_complex_rands(StrictULong seed, const StrictComplex<T>& low,
                                                   const StrictComplex<T>& high) {
   ConstexprRandomGenerator<T> real_generator{seed, low.real(), high.real()};
   ConstexprRandomGenerator<T> imag_generator{seed, low.imag(), high.imag()};
   // Offset the imaginary stream so components use consecutive generator states.
   (void)imag_generator.random();
   return StrictComplex<T>{real_generator.random(), imag_generator.random()};
}


template <StandardFloating T>
constexpr StrictComplex<T> constexpr_complex_rands_not0(StrictULong seed,
                                                        const StrictComplex<T>& low,
                                                        const StrictComplex<T>& high) {
   ASSERT_STRICT_DEBUG_MSG(!(is_zero(low) && is_zero(high)),
                           "Cannot generate a nonzero complex value from the zero rectangle.");
   ConstexprRandomGenerator<T> real_generator{seed, low.real(), high.real()};
   ConstexprRandomGenerator<T> imag_generator{seed, low.imag(), high.imag()};
   // Offset the imaginary stream so components use consecutive generator states.
   (void)imag_generator.random();
   while(true) {
      const StrictComplex<T> value{real_generator.random(), imag_generator.random()};
      if(!is_zero(value)) {
         return value;
      }

      // Advance both streams so the next attempt uses fresh generator states.
      (void)real_generator.random();
      (void)imag_generator.random();
   }
}


} // namespace detail


/// @brief Generates a random value on the interval [low, high].
/// @pre `low <= high`.
/// @pre For floating-point types, `low` and `high` are finite.
template <Real T>
constexpr Strict<T> constexpr_rands(Seed seed, Strict<T> low, Strict<T> high) {
   return detail::constexpr_rands(seed.get(), low, high);
}


/// @copydoc constexpr_rands(Seed, Strict<T>, Strict<T>)
template <Real T>
constexpr Strict<T> constexpr_rands(Seed seed, Low<T> low, High<T> high) {
   return detail::constexpr_rands(seed.get(), low.get(), high.get());
}


/// @brief Generates a random value on the interval [0, 1] (or [false, true] if `T` is `bool`).
template <Builtin T>
constexpr Strict<T> constexpr_rands(Seed seed) noexcept {
   return detail::constexpr_rands(seed.get(), Zero<T>, One<T>);
}


/// @brief Generates a nonzero random value on the interval [low, high].
/// @pre Bounds meet the preconditions of
/// @ref constexpr_rands(Seed,Strict<T>,Strict<T>) "the bounded generator".
/// @pre `low` and `high` are not both zero.
template <Real T>
constexpr Strict<T> constexpr_rands_not0(Seed seed, Strict<T> low, Strict<T> high) {
   return detail::constexpr_rands_not0(seed.get(), low, high);
}


/// @copydoc constexpr_rands_not0(Seed, Strict<T>, Strict<T>)
template <Real T>
constexpr Strict<T> constexpr_rands_not0(Seed seed, Low<T> low, High<T> high) {
   return detail::constexpr_rands_not0(seed.get(), low.get(), high.get());
}


/// @brief Generates a nonzero random value on the interval [0, 1].
template <Floating T>
constexpr Strict<T> constexpr_rands_not0(Seed seed) noexcept {
   return detail::constexpr_rands_not0(seed.get(), Zero<T>, One<T>);
}


/// @brief Generates random values on the interval [low, high].
/// @details All outputs must be writable lvalues of the same type, either `T` or `Strict<T>`,
/// where `T` is a `Real` type.
/// The final two arguments must be `Low<T>` and `High<T>`. Outputs are assigned from left to
/// right; repeated outputs retain their last generated value. Uses `seed` for the first output
/// and increments it for each subsequent output.
/// @pre Bounds meet the preconditions of
/// @ref constexpr_rands(Seed,Strict<T>,Strict<T>) "the bounded generator".
template <typename S, typename... Args>
   requires(detail::ValidRandomArguments<S, Args...>)
constexpr void constexpr_random(Seed seed, S& value, Args&&... values_and_bounds) {
   using T = detail::RandomBuiltinTypeOf<S>;
   const Low<T> low = detail::second_last_value_of(values_and_bounds...);
   const High<T> high = detail::last_value_of(values_and_bounds...);
   value = S{constexpr_rands(seed, low, high)};

   if constexpr(sizeof...(Args) >= 3) {
      StrictULong current_seed = seed.get();
      constexpr_random(Seed{++current_seed}, std::forward<Args>(values_and_bounds)...);
   }
}


/// @brief Generates a random `StrictComplex` value in a rectangle.
/// @details The real and imaginary components use consecutive generator states and lie between
/// `low.real()` and `high.real()`, and between `low.imag()` and `high.imag()`, respectively.
/// @pre `low.real() <= high.real()` and `low.imag() <= high.imag()`.
/// @pre All component bounds are finite.
template <StandardFloating T>
constexpr StrictComplex<T> constexpr_complex_rands(Seed seed, const StrictComplex<T>& low,
                                                   const StrictComplex<T>& high) {
   return detail::constexpr_complex_rands(seed.get(), low, high);
}


/// @copydoc constexpr_complex_rands(Seed, const StrictComplex<T>&, const StrictComplex<T>&)
template <StandardFloating T>
constexpr StrictComplex<T> constexpr_complex_rands(Seed seed, const ComplexLow<T>& low,
                                                   const ComplexHigh<T>& high) {
   return detail::constexpr_complex_rands(seed.get(), low.get(), high.get());
}


/// @brief Generates a random `StrictComplex` value with each component in [0, 1].
/// @details The components use consecutive states of one seeded generator.
template <StandardFloating T>
constexpr StrictComplex<T> constexpr_complex_rands(Seed seed) noexcept {
   detail::ConstexprRandomGenerator<T> generator{seed.get()};
   return StrictComplex<T>{generator.random(), generator.random()};
}


/// @brief Generates a nonzero `StrictComplex` value in a rectangle.
/// @pre Bounds meet the preconditions of
/// @ref constexpr_complex_rands(Seed,const StrictComplex<T>&,const StrictComplex<T>&) "the bounded
/// generator".
/// @pre `low` and `high` are not both complex zero.
/// @return A value with at least one nonzero component.
template <StandardFloating T>
constexpr StrictComplex<T> constexpr_complex_rands_not0(Seed seed, const StrictComplex<T>& low,
                                                        const StrictComplex<T>& high) {
   return detail::constexpr_complex_rands_not0(seed.get(), low, high);
}


/// @copydoc constexpr_complex_rands_not0(Seed, const StrictComplex<T>&, const StrictComplex<T>&)
template <StandardFloating T>
constexpr StrictComplex<T> constexpr_complex_rands_not0(Seed seed, const ComplexLow<T>& low,
                                                        const ComplexHigh<T>& high) {
   return detail::constexpr_complex_rands_not0(seed.get(), low.get(), high.get());
}


/// @brief Generates a nonzero `StrictComplex` value with each component in [0, 1].
template <StandardFloating T>
constexpr StrictComplex<T> constexpr_complex_rands_not0(Seed seed) noexcept {
   return detail::constexpr_complex_rands_not0(
      seed.get(), StrictComplex<T>{}, StrictComplex<T>{One<T>, One<T>});
}


/// @brief Generates random `StrictComplex` values in a rectangle.
/// @details All outputs must be writable `StrictComplex<T>` lvalues of the same type. The final
/// two arguments must be `ComplexLow<T>` and `ComplexHigh<T>`. Outputs are assigned from left to
/// right; repeated outputs retain their last generated value. Uses `seed` for the first output and
/// increments it for each subsequent output.
/// @pre Bounds meet the preconditions of
/// @ref constexpr_complex_rands(Seed,const StrictComplex<T>&,const StrictComplex<T>&) "the bounded
/// generator".
template <StandardFloating T, typename... Args>
   requires(detail::ValidComplexRandomArguments<T, Args...>)
constexpr void constexpr_random(Seed seed, StrictComplex<T>& value, Args&&... values_and_bounds) {
   const ComplexLow<T> low = detail::second_last_value_of(values_and_bounds...);
   const ComplexHigh<T> high = detail::last_value_of(values_and_bounds...);
   value = constexpr_complex_rands(seed, low, high);

   if constexpr(sizeof...(Args) >= 3) {
      StrictULong current_seed = seed.get();
      constexpr_random(Seed{++current_seed}, std::forward<Args>(values_and_bounds)...);
   }
}


namespace detail {


template <Builtin T>
constexpr void constexpr_random_scalar(Seed seed, T& x) noexcept {
   x = T{spp::constexpr_rands<T>(seed)};
}


template <Builtin T>
constexpr void constexpr_random_scalar(Seed seed, Strict<T>& x) noexcept {
   x = spp::constexpr_rands<T>(seed);
}


template <StandardFloating T>
constexpr void constexpr_random_scalar(Seed seed, StrictComplex<T>& x) noexcept {
   x = spp::constexpr_complex_rands<T>(seed);
}


} // namespace detail


/// @brief Generates one or more random scalars, with real values and complex components
/// in [0, 1] and Boolean values in [false, true].
/// @details Outputs may mix writable `Builtin`, `Strict` and `StrictComplex` lvalues of different
/// types. Outputs are assigned from left to right; repeated outputs retain their last generated
/// value. Uses `seed` for the first output and increments it for each subsequent output. Complex
/// components use consecutive states of one seeded generator.
template <typename... T>
   requires(((Builtin<T> || Scalar<T>) && ...) && sizeof...(T) > 0 && ((!IsConst<T>) && ...))
constexpr void constexpr_random(Seed seed, T&... args) noexcept {
   StrictULong current_seed = seed.get();
   (..., detail::constexpr_random_scalar(Seed{current_seed++}, args));
}


} // namespace spp
