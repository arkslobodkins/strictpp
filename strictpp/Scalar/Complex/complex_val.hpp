// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief `Complex` class, related operators, and conversion utilities.


#pragma once


#include "strictpp/Common/builtin_traits.hpp"
#include "strictpp/Common/common_traits.hpp"
#include "strictpp/Scalar/Strict/strict_traits.hpp"
#include "strictpp/Scalar/Strict/strict_val.hpp"

#include "complex_traits.hpp"

#include <complex>


namespace spp {


/// @brief Type-safe complex number with components of type `S`.
/// @details Stores its components as two `S` members and uses `std::complex<ValueTypeOf<S>>` for
/// arithmetic. Construction from `S` or the matching standard complex type is explicit, as is
/// conversion back to that standard complex type. The `sf()`, `sd()`, and `sld()` members convert
/// both components to the requested floating-point type. Use `complex_cast` for conversions with a
/// templated target type. Arithmetic and equality comparisons accept matching `Complex<S>` and `S`
/// operands. Assignment, component setters, and compound assignment operators require lvalues.
template <StrictStandardFloating S>
   requires(!IsConst<S>)
class [[nodiscard]] Complex final {
public:
   using value_type = std::complex<ValueTypeOf<S>>;
   using component_type = S;

   /// @brief Zero-initializes components.
   constexpr Complex() = default;

   /// @brief Leaves both components uninitialized.
   constexpr explicit Complex(Uninitialized /*unused*/) noexcept
      : real_{Uninitialized{}},
        imag_{Uninitialized{}} {
   }

   constexpr Complex(const Complex&) = default;

   constexpr explicit Complex(S real, S imag = {}) noexcept : real_{real}, imag_{imag} {
   }

   constexpr explicit Complex(value_type x) noexcept : real_{x.real()}, imag_{x.imag()} {
   }
   constexpr Complex(auto) = delete;
   constexpr Complex(auto, auto) = delete;

   constexpr Complex& operator=(const Complex&) & = default;
   constexpr Complex& operator=(auto) & = delete;

   /// @brief Returns the real component.
   constexpr S real() const noexcept {
      return real_;
   }

   /// @brief Sets the real component.
   constexpr void real(S x) & noexcept {
      real_ = x;
   }

   /// @brief Returns the imaginary component.
   constexpr S imag() const noexcept {
      return imag_;
   }

   /// @brief Sets the imaginary component.
   constexpr void imag(S x) & noexcept {
      imag_ = x;
   }

   /// @brief Returns a `std::complex<ValueTypeOf<S>>` constructed from the stored components.
   [[nodiscard]] constexpr value_type val() const noexcept {
      return value_type{real_.val(), imag_.val()};
   }

   /// @copydoc val()
   [[nodiscard]] constexpr explicit operator value_type() const noexcept {
      return val();
   }

   constexpr Complex operator+() const noexcept {
      return *this;
   }

   constexpr Complex operator-() const noexcept {
      return Complex{-val()};
   }

   constexpr Complex& operator+=(const Complex& x) & noexcept {
      return update_from_complex(val() += x.val());
   }

   constexpr Complex& operator-=(const Complex& x) & noexcept {
      return update_from_complex(val() -= x.val());
   }

   constexpr Complex& operator*=(const Complex& x) & noexcept {
      return update_from_complex(val() *= x.val());
   }

   constexpr Complex& operator/=(const Complex& x) & noexcept {
      return update_from_complex(val() /= x.val());
   }

   constexpr Complex& operator+=(S x) & noexcept {
      return update_from_complex(val() += x.val());
   }

   constexpr Complex& operator-=(S x) & noexcept {
      return update_from_complex(val() -= x.val());
   }

   constexpr Complex& operator*=(S x) & noexcept {
      return update_from_complex(val() *= x.val());
   }

   constexpr Complex& operator/=(S x) & noexcept {
      return update_from_complex(val() /= x.val());
   }

   constexpr StrictComplex<float> sf() const noexcept;
   constexpr StrictComplex<double> sd() const noexcept;
   constexpr StrictComplex<long double> sld() const noexcept;

private:
   S real_, imag_;

   constexpr Complex& update_from_complex(const value_type& c) noexcept {
      real_ = S{c.real()};
      imag_ = S{c.imag()};
      return *this;
   }
};


// Conversion utilities for Complex types.

template <StandardFloating T, StandardFloating U>
constexpr StrictComplex<T> complex_cast(const std::complex<U>& x) noexcept {
   return StrictComplex<T>{strict_cast<T>(x.real()), strict_cast<T>(x.imag())};
}


template <StandardFloating T, StrictStandardFloating S>
constexpr StrictComplex<T> complex_cast(const Complex<S>& x) noexcept {
   return complex_cast<T>(x.val());
}


// Conversion members.

template <StrictStandardFloating S>
   requires(!IsConst<S>)
constexpr StrictComplex<float> Complex<S>::sf() const noexcept {
   return complex_cast<float>(*this);
}


template <StrictStandardFloating S>
   requires(!IsConst<S>)
constexpr StrictComplex<double> Complex<S>::sd() const noexcept {
   return complex_cast<double>(*this);
}


template <StrictStandardFloating S>
   requires(!IsConst<S>)
constexpr StrictComplex<long double> Complex<S>::sld() const noexcept {
   return complex_cast<long double>(*this);
}


// Arithmetic operators.

template <StrictStandardFloating S>
constexpr Complex<S> operator+(const Complex<S>& x, const Complex<S>& y) noexcept {
   return Complex<S>{x.val() + y.val()};
}


template <StrictStandardFloating S>
constexpr Complex<S> operator+(const Complex<S>& x, S y) noexcept {
   return Complex<S>{x.val() + y.val()};
}


template <StrictStandardFloating S>
constexpr Complex<S> operator+(S x, const Complex<S>& y) noexcept {
   return Complex<S>{x.val() + y.val()};
}


template <StrictStandardFloating S>
constexpr Complex<S> operator-(const Complex<S>& x, const Complex<S>& y) noexcept {
   return Complex<S>{x.val() - y.val()};
}


template <StrictStandardFloating S>
constexpr Complex<S> operator-(const Complex<S>& x, S y) noexcept {
   return Complex<S>{x.val() - y.val()};
}


template <StrictStandardFloating S>
constexpr Complex<S> operator-(S x, const Complex<S>& y) noexcept {
   return Complex<S>{x.val() - y.val()};
}


template <StrictStandardFloating S>
constexpr Complex<S> operator*(const Complex<S>& x, const Complex<S>& y) noexcept {
   return Complex<S>{x.val() * y.val()};
}


template <StrictStandardFloating S>
constexpr Complex<S> operator*(const Complex<S>& x, S y) noexcept {
   return Complex<S>{x.val() * y.val()};
}


template <StrictStandardFloating S>
constexpr Complex<S> operator*(S x, const Complex<S>& y) noexcept {
   return Complex<S>{x.val() * y.val()};
}


template <StrictStandardFloating S>
constexpr Complex<S> operator/(const Complex<S>& x, const Complex<S>& y) noexcept {
   return Complex<S>{x.val() / y.val()};
}


template <StrictStandardFloating S>
constexpr Complex<S> operator/(const Complex<S>& x, S y) noexcept {
   return Complex<S>{x.val() / y.val()};
}


template <StrictStandardFloating S>
constexpr Complex<S> operator/(S x, const Complex<S>& y) noexcept {
   return Complex<S>{x.val() / y.val()};
}


// Comparison operators.
// C++20 cannot synthesize != from an == overload because it returns StrictBool instead of bool.


template <StrictStandardFloating S>
constexpr StrictBool operator==(const Complex<S>& x, const Complex<S>& y) noexcept {
   return StrictBool{x.val() == y.val()};
}


template <StrictStandardFloating S>
constexpr StrictBool operator==(const Complex<S>& x, S y) noexcept {
   return StrictBool{x.val() == y.val()};
}


template <StrictStandardFloating S>
constexpr StrictBool operator==(S x, const Complex<S>& y) noexcept {
   return y == x;
}


template <StrictStandardFloating S>
constexpr StrictBool operator!=(const Complex<S>& x, const Complex<S>& y) noexcept {
   return !(x == y);
}


template <StrictStandardFloating S>
constexpr StrictBool operator!=(const Complex<S>& x, S y) noexcept {
   return !(x == y);
}


template <StrictStandardFloating S>
constexpr StrictBool operator!=(S x, const Complex<S>& y) noexcept {
   return !(x == y);
}


} // namespace spp
