cmake_minimum_required(VERSION 3.15)
project(dynamic-app)

# Source files
add_executable(dynamic-app main.cpp)

# Link libraries (dynamic)
target_link_libraries(dynamic-app PRIVATE
    common
    mathlib
    stringlib
)

# Include directories
target_include_directories(dynamic-app PRIVATE
    ${CMAKE_SOURCE_DIR}/packages
)

# Set rpath for finding shared libraries at runtime
if(APPLE)
    set_target_properties(dynamic-app PROPERTIES
        BUILD_WITH_INSTALL_RPATH TRUE
        INSTALL_RPATH "@executable_path/../lib"
    )
elseif(UNIX)
    set_target_properties(dynamic-app PROPERTIES
        BUILD_WITH_INSTALL_RPATH TRUE
        INSTALL_RPATH "$ORIGIN/../lib"
    )
endif()
