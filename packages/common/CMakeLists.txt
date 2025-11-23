cmake_minimum_required(VERSION 3.15)
project(common)

# Source files
set(COMMON_SOURCES
    logger.cpp
    c_api.cpp
)

set(COMMON_HEADERS
    logger.h
    utils.h
    c_api.h
)

# Create library
add_library(common ${COMMON_SOURCES} ${COMMON_HEADERS})

# Include directories
target_include_directories(common PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/..>
    $<INSTALL_INTERFACE:include>
)

# Set properties for shared library
if(BUILD_SHARED_LIBS)
    set_target_properties(common PROPERTIES
        CXX_VISIBILITY_PRESET default
        VISIBILITY_INLINES_HIDDEN OFF
        POSITION_INDEPENDENT_CODE ON
    )
    target_compile_definitions(common PRIVATE COMMON_EXPORTS)
endif()

# macOS specific settings
if(APPLE)
    set_target_properties(common PROPERTIES
        INSTALL_NAME_DIR "@rpath"
        BUILD_WITH_INSTALL_RPATH TRUE
        INSTALL_RPATH "@loader_path"
    )
endif()
