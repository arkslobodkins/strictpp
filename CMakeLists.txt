cmake_minimum_required(VERSION 3.21)

option(STRICT_LINEAR_ALGEBRA "Enable linear algebra functionality." OFF)
option(STRICT_BUILD_TESTS "Enable the compilation of tests." OFF)

# vcpkg reads manifest features when project() loads its toolchain.
if (CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR
        AND (NOT DEFINED VCPKG_MANIFEST_DIR OR VCPKG_MANIFEST_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR))
    if (STRICT_LINEAR_ALGEBRA)
        list(APPEND VCPKG_MANIFEST_FEATURES linear-algebra)
    endif ()
    if (STRICT_BUILD_TESTS)
        list(APPEND VCPKG_MANIFEST_FEATURES tests)
    endif ()
    list(REMOVE_DUPLICATES VCPKG_MANIFEST_FEATURES)
endif ()

project(strictpp VERSION 1.0 LANGUAGES CXX)


if (PROJECT_IS_TOP_LEVEL AND NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(DEFAULT_BUILD_TYPE "Debug")
    message(STATUS "Setting build type to '${DEFAULT_BUILD_TYPE}' as none was specified.")
    set(CMAKE_BUILD_TYPE "${DEFAULT_BUILD_TYPE}" CACHE STRING "Choose the type of build." FORCE)
    # Set the possible values of build type for cmake-gui.
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "Debug" "Release" "MinSizeRel"
            "RelWithDebInfo")
endif ()


include(GNUInstallDirs)
include(cmake/strictppCheckFeatures.cmake)

set_property(DIRECTORY APPEND PROPERTY ADDITIONAL_CLEAN_FILES
        "${CMAKE_CURRENT_SOURCE_DIR}/build-doxygen")

add_subdirectory(strictpp)

option(STRICT_BUILD_EXAMPLES "Enable the compilation of the example files." OFF)
if (STRICT_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif ()

if (STRICT_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif ()


set(STRICTPP_INSTALL_CONFIGDIR "${CMAKE_INSTALL_LIBDIR}/cmake/strictpp-${PROJECT_VERSION}")

# Install strictpp interface libraries.
install(TARGETS strictpp_core strictpp EXPORT strictppTargets COMPONENT headers)

install(EXPORT strictppTargets FILE strictppTargets.cmake
        DESTINATION "${STRICTPP_INSTALL_CONFIGDIR}" NAMESPACE strictpp:: COMPONENT headers)

# Install headers and license.
install(DIRECTORY "${PROJECT_SOURCE_DIR}/strictpp" DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
        COMPONENT headers PATTERN "CMakeLists.txt" EXCLUDE)
install(FILES "${PROJECT_SOURCE_DIR}/LICENSE" DESTINATION "${CMAKE_INSTALL_DATADIR}/licenses/strictpp"
        COMPONENT headers)


include(CMakePackageConfigHelpers)

configure_package_config_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/${PROJECT_NAME}Config.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
        INSTALL_DESTINATION "${STRICTPP_INSTALL_CONFIGDIR}")

write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
        VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
        DESTINATION "${STRICTPP_INSTALL_CONFIGDIR}" COMPONENT headers)
