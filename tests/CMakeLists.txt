if (NOT TARGET GTest::gtest_main)
    find_package(GTest CONFIG REQUIRED)
    if (NOT TARGET GTest::gtest_main)
        message(FATAL_ERROR "The GTest package must provide the GTest::gtest_main target.")
    endif ()
endif ()

# Avoid inheriting flags specified by the user with CMAKE_CXX_FLAGS.
set(CMAKE_CXX_FLAGS "")

file(GLOB_RECURSE CPPFILES CONFIGURE_DEPENDS "*.cpp")
add_executable(strictpp_tests ${CPPFILES})
# Link to strictpp_core to keep test settings independent of the configurable strictpp target.
target_link_libraries(strictpp_tests PRIVATE strictpp_core GTest::gtest_main)

strictpp_check_stdfloat_2023(STRICTPP_TEST_STDFLOAT_2023_SUPPORTED)
if (STRICTPP_TEST_STDFLOAT_2023_SUPPORTED)
    message(STATUS "strictpp tests: C++23 <stdfloat> types enabled.")
    target_compile_features(strictpp_tests PRIVATE cxx_std_23)
    target_compile_definitions(strictpp_tests PRIVATE STRICT_STDFLOAT_2023)
elseif (STRICT_STDFLOAT_2023)
    message(FATAL_ERROR "STRICT_STDFLOAT_2023 is enabled, but the <stdfloat> check failed for tests.")
else ()
    message(STATUS "strictpp tests: C++23 <stdfloat> types unavailable.")
endif ()

if (CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$" AND NOT MSVC)
    target_compile_options(strictpp_tests PRIVATE
            "$<$<CONFIG:Debug>:-Wall;-Wextra;-fno-omit-frame-pointer;-fsanitize=address>")
    target_link_options(strictpp_tests PRIVATE "$<$<CONFIG:Debug>:-fsanitize=address>")
endif ()

include(GoogleTest)
gtest_discover_tests(strictpp_tests)
