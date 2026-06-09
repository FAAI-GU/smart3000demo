#!/bin/bash

echo "========================================="
echo "Building Test App for Smart3000"
echo "========================================="

# Get script directory
SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
cd $SCRIPT_DIR

# Set up build directory
BUILD_DIR="build"
if [ -d "$BUILD_DIR" ]; then
    echo "Cleaning previous build..."
    rm -rf $BUILD_DIR
fi

mkdir -p $BUILD_DIR
cd $BUILD_DIR

# Configure with CMake
echo "Configuring with CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build
echo "Building..."
make -j$(nproc)

# Check if build succeeded
if [ $? -eq 0 ]; then
    echo "Build successful!"
    
    # Create output directory if it doesn't exist
    cd $SCRIPT_DIR
    mkdir -p output
    
    # Copy the library to output directory
    cp $BUILD_DIR/libtestapp.so output/
    
    echo ""
    echo "========================================="
    echo "Build Complete!"
    echo "Output: output/libtestapp.so"
    echo "========================================="
    
    # Show file info
    ls -la output/libtestapp.so
else
    echo "Build failed!"
    exit 1
fi