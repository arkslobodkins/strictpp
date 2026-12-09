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
# Link to strictpp_core to keep test settings independent of the configurable strictpp target.
target_link_libraries(strictpp_tests PRIVATE strictpp_core)
target_compile_definitions(strictpp_tests PRIVATE STRICT_QUAD_PRECISION)

include(GoogleTest)
gtest_discover_tests(strictpp_tests)
