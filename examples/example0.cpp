// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


// example0 demonstrates how Strict arithmetic types can help prevent errors
// that arise when using built-in arithmetic types.


#include <strictpp/Scalar/scalar.hpp>

#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <limits>
#include <numeric>


using namespace spp;

static void literal_precision() {
   // When long double has greater precision than double, omitting the L suffix loses precision.
   constexpr long double ld_bad{2.2};
   constexpr long double ld_good{2.2L};
   std::cout << std::scientific << std::setprecision(std::numeric_limits<long double>::digits10);
   std::cout << "long double initialized with 2.2:   " << ld_bad << '\n';
   std::cout << "long double initialized with 2.2L:  " << ld_good << "\n\n";

   // strictpp prevents this mistake by requiring the initializer to match the underlying type.
   // Commented code wouldn't compile because initializer is not long double.
   [[maybe_unused]] constexpr Strict<long double> sl{2.2L};
   // Strict<long double> s3{2.2};
}


static void accumulation() {
   // The first std::accumulate call accumulates values of type double in an int, which is likely
   // a bug.
   constexpr double builtin_values[]{0.1, 0.2, 0.3, 0.4, 0.5};
   std::cout << "Result of accumulate when passing 0 (deduces int):       "
             << std::accumulate(std::begin(builtin_values), std::end(builtin_values), 0) << '\n';

   // Correct, 0. has the same type as the elements of builtin_values.
   std::cout << std::scientific << std::setprecision(std::numeric_limits<double>::digits10);
   std::cout << "Result of accumulate when passing 0. (deduces double):   "
             << std::accumulate(std::begin(builtin_values), std::end(builtin_values), 0.) << '\n';

   // Not possible using Strict values; rejected at compile time unless values are accumulated in
   // the same type.
   constexpr Strict64 strict_values[]{0.1_sd, 0.2_sd, 0.3_sd, 0.4_sd, 0.5_sd};
   std::cout << "Result of accumulate when passing 0._sd (Strict64):      "
             << std::accumulate(std::begin(strict_values), std::end(strict_values), 0._sd)
             << "\n\n";
   // std::accumulate(std::begin(strict_values), std::end(strict_values), 0_si);
}


static void integer_narrowing() {
   // Assuming a 32-bit int, this changes the value and may only produce a warning.
   // int builtin_value = 5'000'000'000;

   // StrictInt rejects the conversion from the literal's wider integer type.
   // StrictInt strict_value{5'000'000'000};
}


int main() {
   literal_precision();
   accumulation();
   integer_narrowing();
   return EXIT_SUCCESS;
}
