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
target_link_libraries(strictpp_tests PRIVATE strictpp GTest::gtest_main)

if (CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$" AND NOT MSVC)
    target_compile_options(strictpp_tests PRIVATE
            "$<$<CONFIG:Debug>:-Wall;-Wextra;-fno-omit-frame-pointer;-fsanitize=address>")
    target_link_options(strictpp_tests PRIVATE "$<$<CONFIG:Debug>:-fsanitize=address>")
endif ()

include(GoogleTest)
gtest_discover_tests(strictpp_tests)
