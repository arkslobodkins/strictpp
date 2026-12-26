// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Fundamental mathematical operations for `Complex` scalars.
/// @details Standard library implementations are used where appropriate.


#pragma once


#include "strictpp/Common/common_traits.hpp"
#include "strictpp/Common/error.hpp"
#include "strictpp/Common/feature_support.hpp"
#include "strictpp/Scalar/Strict/strict_constants.hpp"
#include "strictpp/Scalar/Strict/strict_diagnostics.hpp"
#include "strictpp/Scalar/Strict/strict_math.hpp"
#include "strictpp/Scalar/Strict/strict_traits.hpp"
#include "strictpp/Scalar/Strict/strict_val.hpp"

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
CONSTEXPR_COMPLEX_MATH_2026 S abss(const Complex<S>& x) noexcept {
   return S{std::abs(x.val())};
}


/// @return Reciprocal of `x`.
template <StrictStandardFloating S>
constexpr Complex<S> invs(const Complex<S>& x) noexcept {
   return One<ValueTypeOf<S>> / x;
}


/// @return Whether at least one component of `x` is infinite.
template <StrictStandardFloating S>
CONSTEXPR_MATH_2023 StrictBool isinfs(const Complex<S>& x) noexcept {
   return isinfs(x.real()) || isinfs(x.imag());
}


/// @return Whether at least one component of `x` is NaN.
template <StrictStandardFloating S>
CONSTEXPR_MATH_2023 StrictBool isnans(const Complex<S>& x) noexcept {
   return isnans(x.real()) || isnans(x.imag());
}


/// @return Whether both components of `x` are finite.
template <StrictStandardFloating S>
CONSTEXPR_MATH_2023 StrictBool isfinites(const Complex<S>& x) noexcept {
   return isfinites(x.real()) && isfinites(x.imag());
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> exps(const Complex<S>& x) noexcept {
   return Complex<S>{std::exp(x.val())};
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> logs(const Complex<S>& x) noexcept {
   return Complex<S>{std::log(x.val())};
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> log2s(const Complex<S>& x) noexcept {
   return logs(x) / constants::ln2<ValueTypeOf<S>>;
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> log10s(const Complex<S>& x) noexcept {
   return Complex<S>{std::log10(x.val())};
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> sqrts(const Complex<S>& x) noexcept {
   return Complex<S>{std::sqrt(x.val())};
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> sins(const Complex<S>& x) noexcept {
   return Complex<S>{std::sin(x.val())};
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> coss(const Complex<S>& x) noexcept {
   return Complex<S>{std::cos(x.val())};
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> tans(const Complex<S>& x) noexcept {
   return Complex<S>{std::tan(x.val())};
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> pows(const Complex<S>& x, const Complex<S>& p) noexcept {
   return Complex<S>{std::pow(x.val(), p.val())};
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> pows(const Complex<S>& x, S p) noexcept {
   return Complex<S>{std::pow(x.val(), p.val())};
}


template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> pows(S x, const Complex<S>& p) noexcept {
   return Complex<S>{std::pow(x.val(), p.val())};
}


/// @brief The phase angle of `x` in radians.
template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 S args(const Complex<S>& x) noexcept {
   return S{std::arg(x.val())};
}


/// @brief The squared magnitude of `x`.
template <StrictStandardFloating S>
constexpr S norms(const Complex<S>& x) noexcept {
   return S{std::norm(x.val())};
}


/// @brief The complex conjugate of `x`.
template <StrictStandardFloating S>
constexpr Complex<S> conjs(const Complex<S>& x) noexcept {
   return Complex<S>{std::conj(x.val())};
}


/// @brief The projection of `x` onto the Riemann sphere.
template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> projs(const Complex<S>& x) noexcept {
   return Complex<S>{std::proj(x.val())};
}


/// @brief The complex value with magnitude `rho` and phase `theta` in radians.
/// @pre `rho` is nonnegative and not NaN; `theta` is not infinite.
template <StrictStandardFloating S>
CONSTEXPR_COMPLEX_MATH_2026 Complex<S> polars(S rho, S theta = {}) {
   ASSERT_STRICT_DEBUG_MSG(rho >= S{},
                           "Polar magnitude must be nonnegative and not NaN.",
                           STRICT_VALUE_DIAG_STR(rho, theta));
   ASSERT_STRICT_DEBUG_MSG(!std::isinf(theta.val()), "Polar angle must not be infinite.");
   return Complex<S>{std::polar(rho.val(), theta.val())};
}


} // namespace spp
