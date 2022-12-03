// Arkadijs Slobodkins, 2023


/// @file
/// @brief Umbrella header for the entire strictpp library.


#pragma once


// Check C++20 support to prevent compiler issuing numerous error messages if compiled in earlier
// standards.
#if __cplusplus < 202'002L
#error requires c++20 or higher
#else


#include "strictpp/Common/common.hpp"
#include "strictpp/Scalar/scalar.hpp"


#endif
