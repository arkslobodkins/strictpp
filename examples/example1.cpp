// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


// example1 demonstrates basic usage of Scalar types.


#include <strictpp/Scalar/scalar.hpp>

#include <cstdlib>

using namespace spp;


consteval StrictBool verify_complex_values(Seed seed) {
   // To leave values uninitialized, we need to use Uninitialized{} constructor.
   StrictComplex<float32> c1{Uninitialized{}}, c2{Uninitialized{}};
   constexpr_random(seed, c1, c2);

   const Strict32 vals[4]{c1.real(), c2.real(), c1.imag(), c2.imag()};
   for(const Strict32 v : vals) {
      if(!in_closed(v, 0._sf, 1._sf)) {
         return false_sb;
      }
   }
   return true_sb;
}


int main() {
   Strict32 x, y, z;
   random(x, y, z, Low{-1.F}, High{1.F});
   printn(x, y, z, all_finite(x, y, z));

   constexpr Strict64 w = constexpr_rands(Seed{}, -1._sd, 1._sd);
   const Strict32 sum = x + y + z + w.sf();
   printn_msg(opposite_sign(sum, x), "Is sum opposite sign of x");

   PRINT_SCALAR_MSG(verify_complex_values(Seed{10U}));

   return EXIT_SUCCESS;
}
