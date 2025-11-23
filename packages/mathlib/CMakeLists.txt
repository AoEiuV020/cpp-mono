cmake_minimum_required(VERSION 3.15)
project(mathlib)

# Source files
set(MATHLIB_SOURCES
    calculator.cpp
    c_api.cpp
)

set(MATHLIB_HEADERS
    calculator.h
    c_api.h
)

# Create library
add_library(mathlib ${MATHLIB_SOURCES} ${MATHLIB_HEADERS})

# Include directories
target_include_directories(mathlib PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/..>
    $<INSTALL_INTERFACE:include>
)

# Link dependencies - Always link to common library
if(BUILD_SHARED_LIBS)
    # For shared libraries, explicitly link to the shared common library
    target_link_libraries(mathlib PUBLIC common)
else()
    # For static libraries, link normally
    target_link_libraries(mathlib PUBLIC common)
endif()

# Set properties for shared library
if(BUILD_SHARED_LIBS)
    set_target_properties(mathlib PROPERTIES
        CXX_VISIBILITY_PRESET default
        VISIBILITY_INLINES_HIDDEN OFF
        POSITION_INDEPENDENT_CODE ON
    )
    target_compile_definitions(mathlib PRIVATE MATHLIB_EXPORTS)
endif()

# macOS specific settings
if(APPLE)
    set_target_properties(mathlib PROPERTIES
        INSTALL_NAME_DIR "@rpath"
        BUILD_WITH_INSTALL_RPATH TRUE
        INSTALL_RPATH "@loader_path"
    )
endif()
