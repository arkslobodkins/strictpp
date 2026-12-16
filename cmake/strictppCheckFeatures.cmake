include(CheckCXXSourceCompiles)
include(CMakePushCheckState)


function(strictpp_check_feature SOURCE STANDARD DEFINITION LIBRARIES RESULT)
    cmake_reset_check_state()
    set(CMAKE_CXX_STANDARD ${STANDARD})
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_TRY_COMPILE_TARGET_TYPE EXECUTABLE)
    set(CMAKE_REQUIRED_INCLUDES "${PROJECT_SOURCE_DIR}")
    if (DEFINITION)
        set(CMAKE_REQUIRED_DEFINITIONS -D${DEFINITION})
    endif ()
    set(CMAKE_REQUIRED_LIBRARIES "${LIBRARIES}")
    check_cxx_source_compiles("${SOURCE}" ${RESULT})
endfunction()


function(strictpp_check_quad_precision RESULT)
    set(QUADMATH_SOURCE
            [=[
      #include <strictpp/Scalar/scalar.hpp>
      int main() {
         using namespace spp::literals;
         const auto x = 4.0_sq;
         const spp::Strict128 y = spp::sqrts(x);
         return y.val() != 2;
      }
   ]=])
    strictpp_check_feature("${QUADMATH_SOURCE}" 20 STRICT_QUAD_PRECISION quadmath ${RESULT})
endfunction()
