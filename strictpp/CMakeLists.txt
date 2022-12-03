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


function(strictpp_fetch_eigen)
    include(FetchContent)
    set(BUILD_TESTING OFF)
    set(EIGEN_BUILD_DOC OFF)
    # Make Eigen's older CMake project honor these scoped option values.
    set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)

    FetchContent_Declare(Eigen3 GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git
            GIT_TAG 3.4.0 GIT_SHALLOW TRUE GIT_PROGRESS TRUE)
    FetchContent_MakeAvailable(Eigen3)
endfunction()


add_library(strictpp INTERFACE)
add_library(strictpp::strictpp ALIAS strictpp)
add_library(strictpp_core INTERFACE)
add_library(strictpp::strictpp_core ALIAS strictpp_core)


# Settings for strictpp_core.
find_library(MATH_LIBRARY NAMES m)
# Link the math library only when available to keep the build portable.
if (MATH_LIBRARY)
    target_link_libraries(strictpp_core INTERFACE m)
endif ()

target_include_directories(
        strictpp_core INTERFACE $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_compile_features(strictpp_core INTERFACE cxx_std_20)
# End of settings for strictpp_core.


# Settings for strictpp.
target_link_libraries(strictpp INTERFACE strictpp_core)

# 1.
string(CONCAT STRICT_DEBUG_DESCRIPTION
        "Available options are ON, OFF, or SMART_DEFAULT, which defaults to "
        "false in release build and defaults to true in all other builds. "
        "ON or OFF overrides these defaults.")
set(STRICT_DEBUG "SMART_DEFAULT" CACHE STRING "${STRICT_DEBUG_DESCRIPTION}")
# Set the possible values for cmake-gui.
set_property(CACHE STRICT_DEBUG PROPERTY STRINGS "ON" "OFF" "SMART_DEFAULT")

if (STRICT_DEBUG STREQUAL "SMART_DEFAULT")
    target_compile_definitions(strictpp INTERFACE "$<$<CONFIG:Release>:STRICT_DEBUG_OFF>")
elseif (STRICT_DEBUG STREQUAL "ON")
    # Nothing to be done.
elseif (STRICT_DEBUG STREQUAL "OFF")
    target_compile_definitions(strictpp INTERFACE STRICT_DEBUG_OFF)
else ()
    message(
            FATAL_ERROR
            "Invalid debug configuration. Available options are ON, OFF, or SMART_DEFAULT.")
endif ()

# 2.
option(STRICT_ERROR_EXCEPTIONS "Enable use of exceptions rather than assertions for
      error handling throughout strictpp." OFF)
if (STRICT_ERROR_EXCEPTIONS)
    target_compile_definitions(strictpp INTERFACE STRICT_ERROR_EXCEPTIONS)
endif ()

# 3.
option(STRICT_STACKTRACE "Enable strictpp stacktrace support." OFF)
if (STRICT_STACKTRACE)
    set(STACKTRACE_SOURCE
            [=[
      #include <strictpp/Common/common.hpp>
      int main() {
         spp::detail::print_stacktrace();
         return 0;
      }
   ]=])
    strictpp_check_feature("${STACKTRACE_SOURCE}" 23 STRICT_STACKTRACE "" STACKTRACE_SUPPORTED)
    set(STRICT_STACKTRACE_LIBRARY "")
    if (NOT STACKTRACE_SUPPORTED)
        foreach (LIBRARY IN ITEMS stdc++exp stdc++_libbacktrace)
            string(REPLACE "++" "XX" LIBRARY_ID "${LIBRARY}")
            string(TOUPPER "STRICT_STACKTRACE_SUPPORTED_WITH_${LIBRARY_ID}" RESULT)
            strictpp_check_feature("${STACKTRACE_SOURCE}" 23 STRICT_STACKTRACE ${LIBRARY} ${RESULT})
            if (${RESULT})
                set(STACKTRACE_SUPPORTED TRUE)
                set(STRICT_STACKTRACE_LIBRARY ${LIBRARY})
                break()
            endif ()
        endforeach ()
    endif ()
    if (NOT STACKTRACE_SUPPORTED)
        message(FATAL_ERROR "STRICT_STACKTRACE requires working C++23 stacktrace support, "
                "including any required standard library support library.")
    endif ()

    target_compile_features(strictpp INTERFACE cxx_std_23)
    target_compile_definitions(strictpp INTERFACE STRICT_STACKTRACE)

    # Link the support library only if required by the stacktrace check.
    if (STRICT_STACKTRACE_LIBRARY)
        target_link_libraries(strictpp INTERFACE ${STRICT_STACKTRACE_LIBRARY})
    endif ()
endif ()

# 4.
option(STRICT_QUAD_PRECISION "Enable quadruple precision extension provided by the
      compiler." OFF)
if (STRICT_QUAD_PRECISION)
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
    strictpp_check_feature("${QUADMATH_SOURCE}" 20 STRICT_QUAD_PRECISION quadmath
            QUAD_PRECISION_SUPPORTED)
    if (NOT QUAD_PRECISION_SUPPORTED)
        message(FATAL_ERROR "STRICT_QUAD_PRECISION requires 128-bit __float128 support "
                "and a working quadmath library.")
    endif ()

    target_compile_definitions(strictpp INTERFACE STRICT_QUAD_PRECISION)
    target_link_libraries(strictpp INTERFACE quadmath)
endif ()

# 5.
option(STRICT_LINEAR_ALGEBRA "Enable linear algebra functionality." OFF)
if (STRICT_LINEAR_ALGEBRA)
    if (NOT TARGET Eigen3::Eigen)
        find_package(Eigen3 3.4 CONFIG QUIET)
    endif ()

    if (NOT TARGET Eigen3::Eigen)
        strictpp_fetch_eigen()
    endif ()

    target_link_libraries(strictpp INTERFACE Eigen3::Eigen)
    target_compile_definitions(strictpp INTERFACE STRICT_ENABLE_EIGEN)
endif ()
# End of settings for strictpp.
