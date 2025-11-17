# Static Build Guide

## ✅ All Builds Are Now Static!

The Makefiles have been updated to create **fully static executables** that don't require any external library files (.dll or .so files).

---

## Building Static Executables

### Windows (MSYS2)

```bash
# Clean and rebuild
make clean
make

# Verify it's static (should show 2-3 MB file size)
ls -lh build/bin/show-time-calculator.exe
```

**What you get:**
- Executable: `build/bin/show-time-calculator.exe`
- Size: ~2-3 MB
- Dependencies: Only Windows system DLLs (kernel32.dll, etc.)
- **Portable**: Copy to any Windows 10/11 machine and run!

---

### Linux

```bash
# Clean and rebuild
make clean
make

# Verify it's static
ldd build/bin/show-time-calculator
# Should say: "not a dynamic executable"
```

**What you get:**
- Executable: `build/bin/show-time-calculator`
- Size: ~3 MB
- Dependencies: None (fully static)
- **Portable**: Copy to any Linux x64 machine and run!

---

### Cross-Compile Windows from Linux

```bash
# Install cross-compiler (one time)
sudo apt-get install mingw-w64 g++-mingw-w64-x86-64

# Build
make -f Makefile.windows

# Output
ls -lh build-windows/bin/show-time-calculator.exe
```

---

## How to Verify Static Build

### Method 1: File Size
- **Static build**: 2-3 MB
- **Dynamic build**: <1 MB

### Method 2: Check Dependencies

**Linux:**
```bash
ldd build/bin/show-time-calculator
# Static: "not a dynamic executable"
# Dynamic: will list .so files
```

**Windows (in MSYS2):**
```bash
objdump -p build/bin/show-time-calculator.exe | grep "DLL Name"
# Static: Only system DLLs (KERNEL32.dll, msvcrt.dll, etc.)
# Dynamic: Will show libstdc++-6.dll, libgcc_s_seh-1.dll, etc.
```

### Method 3: Just Try It!
Copy the executable to a clean machine without development tools:
- If it runs without errors = static ✓
- If it complains about missing DLLs = dynamic ✗

---

## Static Linking Flags Used

The Makefiles now include:

```makefile
LDFLAGS = -static -static-libgcc -static-libstdc++ -lstdc++fs -lpthread
```

**For Windows:**
```makefile
LDFLAGS = -static -static-libgcc -static-libstdc++ -lstdc++fs -lwinpthread
```

These flags ensure:
- `-static` - Link everything statically
- `-static-libgcc` - Include GCC runtime statically
- `-static-libstdc++` - Include C++ standard library statically
- `-lpthread` / `-lwinpthread` - Threading support (required by filesystem)

---

## Why Static Builds?

### Advantages ✅
- **Portable**: No need to install libraries on target machine
- **Simple**: Just copy the .exe file and run
- **No DLL Hell**: Always uses the correct library versions
- **Works everywhere**: Windows 10/11 or any Linux x64

### Disadvantages ⚠️
- **Larger file size**: 2-3 MB vs <1 MB
- **Updates**: Must rebuild to get library updates

For a standalone tool like this, static builds are the best choice!

---

## Distribution

You can now distribute just the executable file:

**Windows:**
```
show-time-calculator.exe  (2-3 MB, no DLLs needed)
```

**Linux:**
```
show-time-calculator  (3 MB, fully static)
```

No installation required - just copy and run!

---

## Testing Your Build

After building, test on the target machine:

```bash
# Windows
show-time-calculator.exe --help
show-time-calculator.exe .\abc-files

# Linux
./show-time-calculator --help
./show-time-calculator ./abc-files
```

If it runs without complaints about missing files, you're good! ✅
