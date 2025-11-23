cmake_minimum_required(VERSION 3.15)
project(static-app)

# Source files
add_executable(static-app main.cpp)

# Link libraries (static)
target_link_libraries(static-app PRIVATE
    common
    mathlib
    stringlib
)

# Include directories
target_include_directories(static-app PRIVATE
    ${CMAKE_SOURCE_DIR}/packages
)
