# Windows Build Summary

## How to Create a Windows Executable

You have **4 options** to build a Windows `.exe` file:

---

## ✅ Option 1: Build on Windows (Recommended - Easiest)

**What you need:**
- Windows 10 or 11
- MSYS2 (free download)

**Steps:**
1. Download and install MSYS2: https://www.msys2.org/
2. Open "MSYS2 MinGW 64-bit" from Start Menu
3. Install compiler:
   ```bash
   pacman -Syu
   pacman -S mingw-w64-x86_64-gcc make
   ```
4. Navigate to project and build:
   ```bash
   cd /c/Users/YourName/show-time-calculator
   make
   ```
5. Your executable is ready: `build/bin/show-time-calculator.exe`

**Alternative - Use the batch script:**
```cmd
build-windows.bat
```

---

## Option 2: Cross-Compile from Linux/WSL

**What you need:**
- Linux or WSL2 on Windows
- MinGW cross-compiler

**Steps:**
1. Install cross-compiler:
   ```bash
   sudo apt-get update
   sudo apt-get install -y mingw-w64 g++-mingw-w64-x86-64
   ```

2. Build Windows executable:
   ```bash
   make -f Makefile.windows
   ```

3. Your executable: `build-windows/bin/show-time-calculator.exe`

**Transfer to Windows:**
- Copy the `.exe` file to Windows
- It will run without any additional dependencies

---

## Option 3: Use Visual Studio

**What you need:**
- Visual Studio 2019 or later
- C++ Desktop Development workload

**Steps:**
1. Open Visual Studio
2. File → Open → CMake...
3. Select `CMakeLists.txt`
4. Build → Build All
5. Executable in: `out/build/x64-Release/show-time-calculator.exe`

---

## Option 4: Automated Build with GitHub Actions

**What you need:**
- GitHub account
- Push your code to GitHub

**Steps:**
1. Push code to GitHub
2. GitHub Actions will automatically build for:
   - Linux
   - Windows
   - macOS
3. Download pre-built executables from Actions → Artifacts

The `.github/workflows/build.yml` file is already configured!

---

## Which Option Should You Choose?

| Option | Best For | Difficulty |
|--------|----------|------------|
| **Option 1** | Windows users, first-time builders | ⭐ Easy |
| **Option 2** | Linux/WSL users, CI/CD pipelines | ⭐⭐ Medium |
| **Option 3** | Visual Studio users, debugging | ⭐⭐ Medium |
| **Option 4** | Automatic builds, distribution | ⭐ Easy |

---

## Testing Your Windows Executable

Once built, test it:

```cmd
# Show help
show-time-calculator.exe --help

# Calculate show time
show-time-calculator.exe .\abc-files

# With options
show-time-calculator.exe .\abc-files --pad 5 --intro 10 --verbose
```

---

## Troubleshooting

### "g++ not found" Error
- Make sure MSYS2's bin directory is in your PATH
- Default location: `C:\msys64\mingw64\bin`

### Missing DLLs
- The Makefiles use `-static` flags to avoid DLL dependencies
- Your `.exe` should run on any Windows 10/11 without extra files

### Filesystem Errors
- The code uses C++17 `<filesystem>` which is fully supported in GCC 8+
- Older compilers may need `-lstdc++fs` linker flag (already included)

---

## File Sizes

Expected executable sizes:
- **Windows**: ~2-3 MB (statically linked)
- **Linux**: ~1-2 MB
- **Compressed (zip)**: ~800 KB - 1.2 MB

The executable is self-contained and portable!

---

## Distribution

To distribute your Windows executable:

1. **Just the EXE** (simplest):
   - Copy `show-time-calculator.exe` to target machine
   - Works on any Windows 10/11

2. **With Examples** (recommended):
   ```
   show-time-calculator/
   ├── show-time-calculator.exe
   ├── README.md
   ├── QUICK_START.md
   └── abc-files/
       └── (sample ABC files)
   ```

3. **Create an installer** (optional):
   - Use NSIS or Inno Setup
   - Not required - the EXE is already portable

---

## Need Help?

See these files for more details:
- `BUILD_WINDOWS.md` - Complete build instructions
- `README.md` - Project documentation
- `QUICK_START.md` - Usage guide
