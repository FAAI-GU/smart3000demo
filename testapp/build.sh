#!/bin/bash

# ============================================================
# Build script for TestApp on Smart3000 AIBASE SDK
# Without CMake - Direct compilation
# ============================================================

set -e

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"

echo "============================================"
echo "  TestApp Builder for Smart3000"
echo "  (Direct compilation - No CMake)"
echo "============================================"

# --- Step 1: Set up cross-compilation environment ---
echo ""
echo "[1/4] Setting up RK3588 cross-compilation environment..."

SDK_ENV="$SCRIPT_DIR/../platform/rk3588/env.sh"
if [ ! -f "$SDK_ENV" ]; then
    echo "WARNING: SDK environment script not found at: $SDK_ENV"
    echo "Using default system compiler..."
    SDK_ENV=""
else
    # Source the environment (note the dot-space syntax)
    . "$SDK_ENV"
    echo "  SDK environment loaded from: $SDK_ENV"
fi

# Set compiler
if [ -n "$CROSS_COMPILE" ]; then
    CXX="${CROSS_COMPILE}g++"
    echo "  Cross compiler: $CXX"
else
    CXX="g++"
    echo "  Using system compiler: $CXX"
fi

# Set SDK paths (if not set by env.sh)
if [ -z "$TARGET_SDK_INCLUDE" ]; then
    TARGET_SDK_INCLUDE="$SCRIPT_DIR/../platform/rk3588/sdk/include"
    echo "  SDK include: $TARGET_SDK_INCLUDE (default)"
fi

if [ -z "$TARGET_SDK_LIBS" ]; then
    TARGET_SDK_LIBS="$SCRIPT_DIR/../platform/rk3588/sdk/lib"
    echo "  SDK libs: $TARGET_SDK_LIBS (default)"
fi

# Check if SDK paths exist
if [ ! -d "$TARGET_SDK_INCLUDE" ]; then
    echo "  WARNING: SDK include directory not found: $TARGET_SDK_INCLUDE"
    echo "  Will use system paths if available"
fi

# --- Step 2: Clean old build ---
echo ""
echo "[2/4] Cleaning old build..."
rm -rf "$SCRIPT_DIR/output"
mkdir -p "$SCRIPT_DIR/output"

# --- Step 3: Compile ---
echo ""
echo "[3/4] Compiling testapp.cpp..."

# Compiler flags
CXXFLAGS="-fPIC -shared -std=c++11 -O2 -Wall -Wno-unused-parameter"

# Include paths
INCLUDES="-I$SCRIPT_DIR"
if [ -d "$TARGET_SDK_INCLUDE" ]; then
    INCLUDES="$INCLUDES -I$TARGET_SDK_INCLUDE"
fi
if [ -d "/usr/include/aibase" ]; then
    INCLUDES="$INCLUDES -I/usr/include/aibase"
fi

# Library paths
LIBS="-lpthread -ldl"
if [ -d "$TARGET_SDK_LIBS" ]; then
    LIBS="-L$TARGET_SDK_LIBS $LIBS"
fi
if [ -f "/usr/lib/libaibase.so" ]; then
    LIBS="$LIBS -laibase"
fi

# Source files
SOURCES="$SCRIPT_DIR/testapp.cpp"

# Output file
OUTPUT="$SCRIPT_DIR/output/libtestapp.so"

# Build command
echo "  Compiler: $CXX"
echo "  Flags: $CXXFLAGS"
echo "  Includes: $INCLUDES"
echo "  Libs: $LIBS"
echo "  Source: $SOURCES"
echo "  Output: $OUTPUT"
echo ""
echo "  Running compilation..."

$CXX $CXXFLAGS $INCLUDES $SOURCES -o $OUTPUT $LIBS

# Check if compilation succeeded
if [ $? -eq 0 ]; then
    echo ""
    echo "  ✓ Compilation successful!"
else
    echo ""
    echo "  ✗ Compilation failed!"
    exit 1
fi

# --- Step 4: Verify output ---
echo ""
echo "[4/4] Verifying output..."

if [ -f "$OUTPUT" ]; then
    SIZE=$(du -h "$OUTPUT" | cut -f1)
    echo "  ✓ Output file: $OUTPUT"
    echo "  ✓ Size: $SIZE"
    
    # Check if it's a valid shared library
    if command -v file &> /dev/null; then
        FILE_TYPE=$(file "$OUTPUT")
        echo "  ✓ Type: $FILE_TYPE"
    fi
    
    # Check exported symbols
    if command -v nm &> /dev/null; then
        echo ""
        echo "  Exported symbols:"
        nm -D "$OUTPUT" 2>/dev/null | grep -E "create|destroy|version" | sed 's/^/    /' || echo "    (symbols not found - may be stripped)"
    fi
else
    echo "  ✗ Output file not found!"
    exit 1
fi

# --- Done ---
echo ""
echo "============================================"
echo "  Build Complete!"
echo "============================================"
echo ""
echo "  Output: $OUTPUT"
echo "  Size:   $SIZE"
echo ""
echo "Next steps:"
echo "  1. Copy libtestapp.so to device:"
echo "     scp $OUTPUT root@<device-ip>:/tmp/"
echo "     ssh root@<device-ip> 'mv /tmp/libtestapp.so /usr/lib/app/'"
echo ""
echo "  2. Add config entry to config.json:"
echo '     "testapp": {'
echo '       "enable": true,'
echo '       "description": "Test App",'
echo '       "param": {'
echo '         "test_string": "hello",'
echo '         "test_number": 42'
echo '       }'
echo '     }'
echo ""
echo "  3. Restart aiapp:"
echo "     ssh root@<device-ip> 'killall aiapp; sleep 2; /usr/bin/aiapp &'"
echo ""
echo "  4. Check logs:"
echo "     ssh root@<device-ip> 'tail -f /tmp/testapp.log'"
echo ""
echo "  Or use: ./install.sh <device-ip>"
echo ""
echo "============================================"