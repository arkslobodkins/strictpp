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


function(strictpp_check_stacktrace RESULT LIBRARY)
    set(STACKTRACE_SOURCE
            [=[
      #include <strictpp/Common/common.hpp>
      int main() {
         spp::detail::print_stacktrace();
      }
   ]=])
    foreach (CANDIDATE IN ITEMS "" stdc++exp stdc++_libbacktrace)
        # Cache each link attempt separately.
        if (CANDIDATE)
            string(REPLACE "++" "XX" LIBRARY_ID "${CANDIDATE}")
            string(TOUPPER "${RESULT}_WITH_${LIBRARY_ID}" CHECK_RESULT)
        else ()
            set(CHECK_RESULT "${RESULT}_WITHOUT_LIBRARY")
        endif ()
        strictpp_check_feature("${STACKTRACE_SOURCE}" 23 STRICT_STACKTRACE
                "${CANDIDATE}" ${CHECK_RESULT})
        if (${CHECK_RESULT})
            set(${RESULT} TRUE PARENT_SCOPE)
            set(${LIBRARY} "${CANDIDATE}" PARENT_SCOPE)
            return()
        endif ()
    endforeach ()
    set(${RESULT} FALSE PARENT_SCOPE)
    set(${LIBRARY} "" PARENT_SCOPE)
endfunction()


function(strictpp_check_quad_precision RESULT)
    set(QUADMATH_SOURCE
            [=[
      #include <strictpp/Scalar/scalar.hpp>
      int main() {
         using namespace spp;
         print(sqrts(4._sq));
      }
   ]=])
    strictpp_check_feature("${QUADMATH_SOURCE}" 20 STRICT_QUAD_PRECISION quadmath ${RESULT})
endfunction()


function(strictpp_check_float16 RESULT)
    set(FLOAT16_SOURCE
            [=[
      #include <strictpp/Scalar/scalar.hpp>
      int main() {
         using namespace spp;
         print(sqrts(4._sf16), sqrts(4._sbf16));
      }
   ]=])
    strictpp_check_feature("${FLOAT16_SOURCE}" 23 STRICT_FLOAT16 "" ${RESULT})
endfunction()
