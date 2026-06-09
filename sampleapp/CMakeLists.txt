cmake_minimum_required(VERSION 3.10)
project(testapp)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages (adjust paths for Smart3000)
set(SDK_PATH $ENV{TARGET_SDK_ROOT})
set(INCLUDE_PATH ${SDK_PATH}/include)
set(LIB_PATH ${SDK_PATH}/lib)

# Include directories
include_directories(
    ${INCLUDE_PATH}
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Source files
set(SOURCE_FILES
    testapp.cpp
)

# Create shared library
add_library(testapp SHARED ${SOURCE_FILES})

# Link libraries
target_link_libraries(testapp PRIVATE
    ${LIB_PATH}/libaibase.so
    pthread
    stdc++
)

# Set output directory
set_target_properties(testapp PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/output
)

# Post-build message
add_custom_command(TARGET testapp POST_BUILD
    COMMAND echo "Build complete: libtestapp.so created in output/"
)