#!/bin/bash
# Check build status and test executable

echo "=========================================="
echo "Build Status Check"
echo "=========================================="
echo ""

# Check for Linux build
if [ -f "build/bin/show-time-calculator" ]; then
    echo "✓ Linux executable found"
    ls -lh build/bin/show-time-calculator
    echo ""
fi

# Check for Windows build (native)
if [ -f "build/bin/show-time-calculator.exe" ]; then
    echo "✓ Windows executable found (native build)"
    ls -lh build/bin/show-time-calculator.exe
    echo ""
fi

# Check for Windows build (cross-compile)
if [ -f "build-windows/bin/show-time-calculator.exe" ]; then
    echo "✓ Windows executable found (cross-compiled)"
    ls -lh build-windows/bin/show-time-calculator.exe
    echo ""
fi

# Test the executable
if [ -f "build/bin/show-time-calculator" ]; then
    echo "Testing Linux executable..."
    ./build/bin/show-time-calculator --help | head -3
    echo ""
elif [ -f "build/bin/show-time-calculator.exe" ]; then
    echo "Testing Windows executable..."
    ./build/bin/show-time-calculator.exe --help | head -3
    echo ""
fi

echo "=========================================="
echo "To rebuild from scratch:"
echo "  make clean && make"
echo ""
echo "To run on your abc-files:"
echo "  ./build/bin/show-time-calculator ./abc-files"
echo "=========================================="
