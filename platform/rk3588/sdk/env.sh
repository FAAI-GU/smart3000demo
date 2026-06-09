#!/bin/bash

# ============================================================
# Smart3000 AIBASE SDK - RK3588 Build Environment Setup
# ============================================================

# Get the absolute path of the directory where this script is located
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# 1. Set SDK Paths (Used by CMakeLists.txt)
export TARGET_SDK_INCLUDE="${SCRIPT_DIR}/sdk/include"
export TARGET_SDK_LIBS="${SCRIPT_DIR}/sdk/lib/libaibase.so"

# 2. Set Cross-Compiler paths
CROSSTOOL_BIN="${SCRIPT_DIR}/crosstool/bin"

# Check if the SDK's cross-compiler exists, otherwise fall back to system compiler
if [ -d "$CROSSTOOL_BIN" ]; then
    export CC="${CROSSTOOL_BIN}/aarch64-linux-gnu-gcc"
    export CXX="${CROSSTOOL_BIN}/aarch64-linux-gnu-g++"
    export CROSS_COMPILE="aarch64-linux-gnu-"
    export PATH="${CROSSTOOL_BIN}:${PATH}"
else
    # Fallback: Use system-installed cross-compiler (if you installed via apt)
    echo "[Warning] SDK crosstool not found. Using system cross-compiler."
    export CC="aarch64-linux-gnu-gcc"
    export CXX="aarch64-linux-gnu-g++"
    export CROSS_COMPILE="aarch64-linux-gnu-"
fi

echo "============================================"
echo "  Smart3000 RK3588 Environment Set"
echo "============================================"
echo "  SDK Include: ${TARGET_SDK_INCLUDE}"
echo "  SDK Library: ${TARGET_SDK_LIBS}"
echo "  C Compiler : ${CC}"
echo "  C++ Compiler: ${CXX}"
echo "============================================"