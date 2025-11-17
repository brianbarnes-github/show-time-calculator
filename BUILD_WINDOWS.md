# Building for Windows

## Quick Start (Easiest Method)

### Step 1: Install MSYS2
1. Download MSYS2 from https://www.msys2.org/
2. Run the installer (msys2-x86_64-*.exe)
3. Follow the installation wizard

### Step 2: Install Build Tools
Open **MSYS2 MinGW 64-bit** terminal and run:
```bash
pacman -Syu
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-make
```

### Step 3: Build the Project
In the MSYS2 terminal, navigate to the project directory:
```bash
cd /c/path/to/show-time-calculator
./build-windows.bat
```

**Or use the Makefile:**
```bash
make
./build/bin/show-time-calculator.exe ./abc-files
```

The executable will be in `build/bin/show-time-calculator.exe` and will run on any Windows 10/11 machine.

---

# Building for Windows

## Option 1: Native Windows Build with MinGW-w64/MSYS2

### Prerequisites
1. Install MSYS2 from https://www.msys2.org/
2. Open MSYS2 MinGW 64-bit terminal
3. Install build tools:
```bash
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake make
```

### Build Steps
```bash
# Using Make
make
./build/bin/show-time-calculator.exe

# Or using CMake
mkdir build && cd build
cmake .. -G "MinGW Makefiles"
cmake --build .
./show-time-calculator.exe
```

## Option 2: Cross-Compile from Linux (WSL/Ubuntu)

### Prerequisites
```bash
sudo apt update
sudo apt install mingw-w64 g++-mingw-w64-x86-64
```

### Build Steps
```bash
# Use the provided cross-compile Makefile
make -f Makefile.windows

# Output will be in build/bin/show-time-calculator.exe
```

The Windows executable will be statically linked and portable.

## Option 3: Visual Studio

### Prerequisites
1. Install Visual Studio 2019 or later with C++ Desktop Development
2. Install CMake (or use Visual Studio's built-in CMake)

### Build Steps

**Using Visual Studio IDE:**
1. Open Visual Studio
2. File → Open → CMake... → Select CMakeLists.txt
3. Build → Build All
4. Executable will be in `out/build/x64-Release/`

**Using Command Line:**
```cmd
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019" -A x64
cmake --build . --config Release
```

Output: `build/Release/show-time-calculator.exe`

## Option 4: Docker Cross-Compilation

Create a Docker container to cross-compile:

```bash
# Build in Docker
docker run --rm -v $(pwd):/src -w /src trzeci/emscripten bash -c "
  apt-get update && apt-get install -y mingw-w64
  make -f Makefile.windows
"
```

## Testing the Windows Executable

Once built, the `.exe` file should run on Windows 10/11 without additional dependencies (statically linked).

```cmd
show-time-calculator.exe .\abc-files
show-time-calculator.exe .\abc-files --pad 5 --intro 10 --verbose
```

## Troubleshooting

### Missing DLLs
If you get DLL errors, ensure you're using MinGW with static linking:
```bash
# Add these flags when compiling
-static-libgcc -static-libstdc++
```

### Filesystem Issues
For older MinGW versions, you may need to link stdc++fs explicitly (already in Makefile.windows).
