# Avoid inheriting flags specified by the user with CMAKE_CXX_FLAGS.
set(CMAKE_CXX_FLAGS "")
set(CMAKE_CXX_STANDARD 23)

file(GLOB_RECURSE CPPFILES CONFIGURE_DEPENDS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" "*.cpp")

# Link to strictpp_core to keep example settings independent of the configurable strictpp target.
# Disable strictpp debug checks for faster execution.
foreach (CPPFILE IN LISTS CPPFILES)
    get_filename_component(CPPNAME "${CPPFILE}" NAME_WE)
    add_executable(${CPPNAME} "${CPPFILE}")
    set_target_properties(${CPPNAME} PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/strictpp/examples")
    target_link_libraries(${CPPNAME} PRIVATE strictpp_core)
    target_compile_definitions(${CPPNAME} PRIVATE STRICT_DEBUG_OFF STRICT_STDFLOAT)
endforeach ()
