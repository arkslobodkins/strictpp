// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


#include <strictpp/Scalar/Strict/strict_literals.hpp>

#include <gtest/gtest.h>

#ifdef STRICT_FLOAT128
#include <cfenv>
#include <limits>
#endif


using namespace spp;

#define VALUE_OF(x) x.val()


TEST(StrictLiterals, Verify) {
   static_assert(VALUE_OF(1_si) == 1);
   static_assert(VALUE_OF(1_sl) == 1L);
   static_assert(VALUE_OF(1_sui) == 1U);
   static_assert(VALUE_OF(1_sul) == 1UL);
   static_assert(VALUE_OF(1._sf) == 1.F);
   static_assert(VALUE_OF(1._sd) == 1.);
   static_assert(VALUE_OF(1._sld) == 1.L);
#ifdef STRICT_FLOAT128
   EXPECT_EQ(VALUE_OF(1._sq), 1.F128);
#endif
#ifdef STRICT_FLOAT16
   static_assert(VALUE_OF(1._sf16) == 1.F16);
   static_assert(VALUE_OF(1._sbf16) == 1.BF16);
#endif
}


#ifdef STRICT_FLOAT128


TEST(StrictLiterals, Float128Precision) {
   EXPECT_EQ(VALUE_OF(1.000000000000000000000000000001_sq), 1.000000000000000000000000000001F128);

   // Test digit separators for decimal and hexadecimal values.
   EXPECT_EQ(VALUE_OF(1'234.5'6E-1'0_sq), 1234.56e-10F128);
   EXPECT_EQ(VALUE_OF(0X1.e'fP+4_sq), 0x1.efp+4F128);

   // Test that a zero significand produces zero regardless of the exponent.
   EXPECT_EQ(VALUE_OF(0.0e-20000_sq), 0.F128);
   EXPECT_EQ(VALUE_OF(0x0p+20000_sq), 0.F128);

   // Test the smallest positive number.
   EXPECT_EQ(VALUE_OF(0x1p-16494_sq), std::numeric_limits<float128>::denorm_min());
   EXPECT_EQ(VALUE_OF(6e-4966_sq), std::numeric_limits<float128>::denorm_min());

   // Test the largest finite number.
   EXPECT_EQ(VALUE_OF(0x1.ffffffffffffffffffffffffffffp+16383_sq),
             std::numeric_limits<float128>::max());
}


// For each base b (10 and 2), test the smallest positive integer n
// for which b^n overflows and the smallest for which b^(-n) underflows to zero.
TEST(StrictLiterals, Float128RangeErrors) {
#ifdef STRICT_ERROR_EXCEPTIONS
   EXPECT_THROW(static_cast<void>(1e4933_sq), StrictException);
   EXPECT_THROW(static_cast<void>(1e-4966_sq), StrictException);
   EXPECT_THROW(static_cast<void>(0x1p+16384_sq), StrictException);
   EXPECT_THROW(static_cast<void>(0x1p-16495_sq), StrictException);
#else
   EXPECT_DEATH_IF_SUPPORTED(static_cast<void>(1e4933_sq), "overflowed to infinity");
   EXPECT_DEATH_IF_SUPPORTED(static_cast<void>(1e-4966_sq), "underflowed to zero");
   EXPECT_DEATH_IF_SUPPORTED(static_cast<void>(0x1p+16384_sq), "overflowed to infinity");
   EXPECT_DEATH_IF_SUPPORTED(static_cast<void>(0x1p-16495_sq), "underflowed to zero");
#endif
}


// Test that quad-precision literal works correctly in a non-default floating-point environment
// and does not modify it.
#if defined(FE_DOWNWARD) && defined(FE_INVALID)
TEST(StrictLiterals, Float128Environment) {
   // Save the original environment, clear exception flags, and disable traps.
   std::fenv_t saved{};
   ASSERT_EQ(std::feholdexcept(&saved), 0);

   // Set a non-default rounding mode and raise an exception flag.
   EXPECT_EQ(std::fesetround(FE_DOWNWARD), 0);
   EXPECT_EQ(std::feraiseexcept(FE_INVALID), 0);
   EXPECT_EQ(VALUE_OF(0.1_sq), 0.1F128);
#ifdef STRICT_ERROR_EXCEPTIONS
   EXPECT_THROW(static_cast<void>(1e4933_sq), StrictException);
#endif
   // Check that literal conversions preserved the rounding mode and exception flags.
   EXPECT_EQ(std::fegetround(), FE_DOWNWARD);
   EXPECT_EQ(std::fetestexcept(FE_ALL_EXCEPT), FE_INVALID);

   // Restore the original floating-point environment.
   EXPECT_EQ(std::fesetenv(&saved), 0);
}
#endif
#endif
