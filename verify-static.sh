#!/bin/bash
# Verify that the executable is statically linked

echo "=========================================="
echo "Static Build Verification"
echo "=========================================="
echo ""

# Function to check if file exists and analyze it
check_executable() {
    local exe=$1
    local name=$2

    if [ ! -f "$exe" ]; then
        echo "✗ $name not found at: $exe"
        return 1
    fi

    echo "Checking: $name"
    echo "Location: $exe"

    # Get file size
    local size=$(du -h "$exe" | cut -f1)
    echo "Size: $size"

    # Check file type
    if command -v file &> /dev/null; then
        echo "Type: $(file "$exe" | cut -d: -f2-)"
    fi

    # Check for dynamic dependencies (Linux/macOS)
    if [[ "$exe" != *.exe ]] && command -v ldd &> /dev/null; then
        echo ""
        echo "Dynamic dependencies (should be minimal or none):"
        ldd "$exe" 2>/dev/null || echo "  (statically linked or ldd not applicable)"
    fi

    # Check for dynamic dependencies (Windows with objdump)
    if [[ "$exe" == *.exe ]] && command -v objdump &> /dev/null; then
        echo ""
        echo "DLL dependencies (should be minimal Windows system DLLs only):"
        objdump -p "$exe" 2>/dev/null | grep "DLL Name:" || echo "  (no DLLs or objdump failed)"
    fi

    # Alternative Windows check with x86_64-w64-mingw32-objdump
    if [[ "$exe" == *.exe ]] && command -v x86_64-w64-mingw32-objdump &> /dev/null; then
        echo ""
        echo "DLL dependencies (should be minimal Windows system DLLs only):"
        x86_64-w64-mingw32-objdump -p "$exe" 2>/dev/null | grep "DLL Name:" || echo "  (no DLLs found)"
    fi

    # Check strings for static indicators
    if command -v strings &> /dev/null; then
        if strings "$exe" | grep -q "GCC: (GNU)"; then
            echo "✓ Contains statically linked GCC runtime"
        fi
    fi

    echo ""
    echo "✓ Executable found and analyzed"
    echo ""
    return 0
}

# Check all possible builds
found=0

if [ -f "build/bin/show-time-calculator" ]; then
    check_executable "build/bin/show-time-calculator" "Linux/MSYS2 Build"
    found=1
fi

if [ -f "build/bin/show-time-calculator.exe" ]; then
    check_executable "build/bin/show-time-calculator.exe" "Windows Build (native)"
    found=1
fi

if [ -f "build-windows/bin/show-time-calculator.exe" ]; then
    check_executable "build-windows/bin/show-time-calculator.exe" "Windows Build (cross-compiled)"
    found=1
fi

if [ $found -eq 0 ]; then
    echo "✗ No executables found!"
    echo ""
    echo "Build first with:"
    echo "  make                           (for Linux/MSYS2)"
    echo "  make -f Makefile.windows       (for Windows cross-compile)"
    echo ""
    exit 1
fi

echo "=========================================="
echo "What to look for:"
echo "=========================================="
echo ""
echo "✓ GOOD - Static build:"
echo "  - No external .so or .dll files needed"
echo "  - Only links to system libraries (libc, kernel32.dll, etc.)"
echo "  - Larger file size (1-3 MB)"
echo ""
echo "✗ BAD - Dynamic build:"
echo "  - Links to libstdc++.so, libgcc_s.so"
echo "  - Links to mingw DLLs (libstdc++-6.dll, libgcc_s_seh-1.dll)"
echo "  - Smaller file size (<500 KB)"
echo ""
echo "To rebuild with static linking:"
echo "  make clean && make"
echo ""
