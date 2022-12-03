// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Fundamental mathematical operations for `Complex` scalars.
/// @details Standard library implementations are used where appropriate.


#pragma once


#include "strictpp/Common/builtin_traits.hpp"
#include "strictpp/Common/common_traits.hpp"
#include "strictpp/Common/error.hpp"
#include "strictpp/Common/feature_support.hpp"
#include "strictpp/Scalar/Strict/strict_constants.hpp"
#include "strictpp/Scalar/Strict/strict_diagnostics.hpp"
#include "strictpp/Scalar/Strict/strict_math.hpp"
#include "strictpp/Scalar/Strict/strict_traits.hpp"
#include "strictpp/Scalar/Strict/strict_val.hpp"

#include "complex_traits.hpp"
#include "complex_val.hpp"

#include <cmath>
#include <complex>


namespace spp {


/// @return Whether both components of `x` are exactly zero. Both signs of zero compare equal.
template <StrictStandardFloating S>
constexpr StrictBool is_zero(const Complex<S>& x) noexcept {
   return is_zero(x.real()) && is_zero(x.imag());
}


/// @return Absolute value of `x`, which is the magnitude of `x`.
template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 S abs(const Complex<S>& x) noexcept {
   return S{std::abs(x.val())};
}


/// @return Reciprocal of `x`.
template <StrictStandardFloating S>
constexpr Complex<S> inv(const Complex<S>& x) noexcept {
   return One<ValueTypeOf<S>> / x;
}


/// @return Whether at least one component of `x` is infinite.
template <StrictStandardFloating S>
CONSTEXPR_MATH_2023 StrictBool isinf(const Complex<S>& x) noexcept {
   return isinf(x.real()) || isinf(x.imag());
}


/// @return Whether at least one component of `x` is NaN.
template <StrictStandardFloating S>
CONSTEXPR_MATH_2023 StrictBool isnan(const Complex<S>& x) noexcept {
   return isnan(x.real()) || isnan(x.imag());
}


/// @return Whether both components of `x` are finite.
template <StrictStandardFloating S>
CONSTEXPR_MATH_2023 StrictBool isfinite(const Complex<S>& x) noexcept {
   return isfinite(x.real()) && isfinite(x.imag());
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> exp(const Complex<S>& x) noexcept {
   return Complex<S>{std::exp(x.val())};
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> log(const Complex<S>& x) noexcept {
   return Complex<S>{std::log(x.val())};
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> log2(const Complex<S>& x) noexcept {
   return log(x) / constants::ln2<ValueTypeOf<S>>;
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> log10(const Complex<S>& x) noexcept {
   return Complex<S>{std::log10(x.val())};
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> sqrt(const Complex<S>& x) noexcept {
   return Complex<S>{std::sqrt(x.val())};
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> sin(const Complex<S>& x) noexcept {
   return Complex<S>{std::sin(x.val())};
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> cos(const Complex<S>& x) noexcept {
   return Complex<S>{std::cos(x.val())};
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> tan(const Complex<S>& x) noexcept {
   return Complex<S>{std::tan(x.val())};
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> pow(const Complex<S>& x, const Complex<S>& p) noexcept {
   return Complex<S>{std::pow(x.val(), p.val())};
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> pow(const Complex<S>& x, S p) noexcept {
   return Complex<S>{std::pow(x.val(), p.val())};
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> pow(S x, const Complex<S>& p) noexcept {
   return Complex<S>{std::pow(x.val(), p.val())};
}


/// @brief The phase angle of `x` in radians.
template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 S arg(const Complex<S>& x) noexcept {
   return S{std::arg(x.val())};
}


/// @brief The squared magnitude of `x`.
template <StrictStandardFloating S>
constexpr S norm(const Complex<S>& x) noexcept {
   return S{std::norm(x.val())};
}


/// @brief The complex conjugate of `x`.
template <StrictStandardFloating S>
constexpr Complex<S> conj(const Complex<S>& x) noexcept {
   return Complex<S>{std::conj(x.val())};
}


/// @brief The projection of `x` onto the Riemann sphere.
template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> proj(const Complex<S>& x) noexcept {
   return Complex<S>{std::proj(x.val())};
}


/// @brief The complex value with magnitude `rho` and phase `theta` in radians.
/// @pre `rho` is nonnegative and not NaN; `theta` is not infinite.
template <StandardFloating T>
CONSTEXPR_COMPLEX_MATH_2026 StrictComplex<T> polar(Strict<T> rho, Strict<T> theta = {}) {
   ASSERT_STRICT_DEBUG_MSG(rho >= Strict<T>{},
                           "Polar magnitude must be nonnegative and not NaN.",
                           STRICT_VALUE_DIAG_STR(rho, theta));
   ASSERT_STRICT_DEBUG_MSG(!std::isinf(theta.val()), "Polar angle must not be infinite.");
   return StrictComplex<T>{std::polar(rho.val(), theta.val())};
}


} // namespace spp
