cmake_minimum_required(VERSION 3.10)
project(testapp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Source files ---
set(SOURCE_FILES
    src/TestApplication.cpp
)

# --- Output directory ---
set(OUTPUT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/output)

# --- SDK paths ---
set(SDK_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../platform/rk3588/sdk/include")
set(SDK_LIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../platform/rk3588/sdk/lib")

# --- Build shared library ---
# IMPORTANT: The library name MUST match the app name in config.json
# e.g., "testapp" -> libtestapp.so
add_library(testapp SHARED ${SOURCE_FILES})

# --- Link against AIBASE SDK ---
# Uses SDK lib directory
target_link_libraries(testapp PRIVATE
    pthread
    dl
)

# --- Include SDK headers ---
target_include_directories(testapp PRIVATE
    ${SDK_INCLUDE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# --- Output to output/ directory ---
set_target_properties(testapp PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${OUTPUT_DIR}
    PREFIX "lib"                    # Adds "lib" prefix
    OUTPUT_NAME "testapp"           # Final: libtestapp.so
)

# --- Strip symbols for smaller binary ---
add_custom_command(TARGET testapp POST_BUILD
    COMMAND ${CMAKE_STRIP} ${OUTPUT_DIR}/libtestapp.so
    COMMENT "Stripping debug symbols from libtestapp.so"
)

message(STATUS "============================================")
message(STATUS "  TestApp Build Configuration")
message(STATUS "============================================")
message(STATUS "  SDK Include: $ENV{TARGET_SDK_INCLUDE}")
message(STATUS "  SDK Libs:    $ENV{TARGET_SDK_LIBS}")
message(STATUS "  Output:      ${OUTPUT_DIR}/libtestapp.so")
message(STATUS "============================================")