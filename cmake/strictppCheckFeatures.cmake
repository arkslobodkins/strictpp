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


function(strictpp_check_stdfloat_2023 RESULT)
    set(FLOAT_2023_SOURCE
            [=[
      #include <strictpp/Scalar/scalar.hpp>
      int main() {
      using namespace spp;
      #ifdef STRICT_FLOAT16
        print(sqrts(1._sf16), sqrts(1._sbf16));
      #endif
      #ifdef STRICT_FLOAT128
        print(sqrts(Strict{1.f128}));
      #endif
      }
   ]=])
    strictpp_check_feature("${FLOAT_2023_SOURCE}" 23 STRICT_STDFLOAT_2023 "" ${RESULT})
endfunction()
