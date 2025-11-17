#!/bin/bash
# Cross-compile Windows executable from Linux/WSL
# Usage: ./cross-compile-windows.sh

set -e

echo "=========================================="
echo "Windows Cross-Compilation Script"
echo "=========================================="
echo ""

# Check if MinGW is installed
if ! command -v x86_64-w64-mingw32-g++ &> /dev/null; then
    echo "ERROR: MinGW-w64 cross-compiler not found!"
    echo ""
    echo "Install it with:"
    echo "  Ubuntu/Debian: sudo apt-get install mingw-w64 g++-mingw-w64-x86-64"
    echo "  Fedora: sudo dnf install mingw64-gcc-c++"
    echo "  Arch: sudo pacman -S mingw-w64-gcc"
    echo ""
    exit 1
fi

echo "Found MinGW cross-compiler:"
x86_64-w64-mingw32-g++ --version | head -1
echo ""

# Build
echo "Building Windows executable..."
make -f Makefile.windows

if [ $? -eq 0 ]; then
    echo ""
    echo "=========================================="
    echo "BUILD SUCCESSFUL!"
    echo "=========================================="
    echo ""
    echo "Windows executable: build-windows/bin/show-time-calculator.exe"

    # Show file size
    SIZE=$(du -h build-windows/bin/show-time-calculator.exe | cut -f1)
    echo "File size: $SIZE"
    echo ""

    # Test with wine if available
    if command -v wine64 &> /dev/null; then
        echo "Testing with Wine..."
        wine64 build-windows/bin/show-time-calculator.exe --help > /dev/null 2>&1
        if [ $? -eq 0 ]; then
            echo "✓ Executable verified with Wine"
        fi
        echo ""
    fi

    echo "Copy this file to Windows and run:"
    echo "  show-time-calculator.exe .\\abc-files"
    echo ""
else
    echo ""
    echo "=========================================="
    echo "BUILD FAILED!"
    echo "=========================================="
    echo ""
    exit 1
fi
