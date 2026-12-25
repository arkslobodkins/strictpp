// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


#include <strictpp/Scalar/Strict/strict_literals.hpp>

#include <gtest/gtest.h>

using namespace spp;

#define VALUE_OF(x) x.val()

TEST(StrictLiterals, Verify) {
   static_assert(VALUE_OF(1_si) == 1);
   static_assert(VALUE_OF(1_sl) == 1L);
   static_assert(VALUE_OF(1_sui) == 1U);
   static_assert(VALUE_OF(1_sul) == 1UL);
   static_assert(VALUE_OF(1._sf) == 1.F);
   static_assert(VALUE_OF(1._sd) == 1.);
   static_assert(VALUE_OF(1._sl) == 1.L);
#ifdef STRICT_FLOAT128
   // TODO: Implement when quad precision literal is supported.
#endif
#ifdef STRICT_FLOAT16
   static_assert(VALUE_OF(1._sf16) == 1.F16);
   static_assert(VALUE_OF(1._sbf16) == 1.BF16);
#endif
}
