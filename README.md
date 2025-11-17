# Show Time Calculator

A C++ console application that calculates the total duration of musical performances by analyzing ABC music notation files.

## Features

- Extracts song duration directly from ABC file titles (e.g., "Song Title (3:29)")
- Handles multi-part ABC files by using the longest duration across all parts/instruments
- Supports configurable padding between songs and intro time
- Provides both summary and detailed output modes
- Robust error handling with warnings for unparseable files
- Clean architecture with SOLID principles
- Static builds for portable executables

## Requirements

- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- CMake 3.14 or higher (optional - can use Make instead)
- Internet connection (for downloading Google Test during build)

**Windows Users:** See [WINDOWS_BUILD_SUMMARY.md](WINDOWS_BUILD_SUMMARY.md) for detailed Windows build instructions.

## Building the Project

### Option 1: Using Make (Simpler)

```bash
# Build the project
make

# Run the application
./build/bin/show-time-calculator

# Clean build artifacts
make clean
```

### Option 2: Using CMake (For tests)

**Linux/macOS:**

```bash
# Create build directory
mkdir build
cd build

# Configure with CMake
cmake ..

# Build
cmake --build .

# Run tests
ctest --output-on-failure
# or
./run-tests
```

**Windows:**

```bash
# Create build directory
mkdir build
cd build

# Configure with CMake
cmake ..

# Build
cmake --build . --config Release

# Run tests
ctest -C Release --output-on-failure
```

## Usage

### Command Line Interface

```bash
./show-time-calculator <directory> [OPTIONS]
```

### Arguments

- `<directory>` - Path to directory containing .abc files (required)

### Options

- `--pad, -p <seconds>` - Seconds of padding between songs (default: 0)
- `--intro, -i <seconds>` - Seconds to add at the beginning (default: 0)
- `--verbose, -v` - Show detailed breakdown of each song
- `--help, -h` - Show help message

### Examples

**Basic usage:**
```bash
./show-time-calculator ./abc-files
```
Output:
```
Total: 1:23:45
```

**With padding and intro:**
```bash
./show-time-calculator ./abc-files --pad 5 --intro 10
```

**Verbose output:**
```bash
./show-time-calculator ./abc-files --pad 5 --intro 10 --verbose
```
Output:
```
=== Show Time Calculation ===

Intro: 0:00:10

Songs:
--------------------------------------------------------------------------------
  1. Alone Again - Drum (3:27) (1173)
     Duration: 0:03:46 (3m 46s)
  2. Angel [Drums] (4:22)
     Duration: 0:04:22 (4m 22s)
     (includes 5s padding)
  3. Back In Black [Drums] (4:15)
     Duration: 0:04:15 (4m 15s)
     (includes 5s padding)
--------------------------------------------------------------------------------

Summary:
  Songs processed: 3 / 3
  Padding: 5s between songs
  Total Time: 0:12:24
```

## How It Works

The calculator extracts duration information directly from ABC file title headers:

1. **Single-part files**: Extracts time from the title line
   ```
   T: Song Title (3:29)
   ```

2. **Multi-part files**: Scans all X: index parts and uses the longest duration
   ```
   X:1
   T: Song - Drums (3:27)

   X:2
   T: Song - Guitar (3:30)

   X:3
   T: Song - Bass (3:46)  ← Uses this (longest)
   ```

3. **Padding calculation**: Adds padding between songs (not before first or after last)
   - 3 songs with 5s padding = 2 gaps = 10 seconds total padding

### Supported Time Formats

- `(M:SS)` - e.g., `(3:29)`, `(4:22)`
- `( M:SS)` - with leading space, e.g., `( 3:00)`
- `(MM:SS)` - e.g., `(12:45)`

## Architecture

The application follows clean architecture principles with clear separation of concerns:

```
UI → ShowTimeCalculator → IAbcParser → AbcParser
                       → IAbcRepository → FileAbcRepository
```

### Layers

- **Domain**: `AbcSong`, `Duration` (business logic)
- **Interfaces**: `IAbcRepository`, `IAbcParser` (abstractions)
- **Services**: `ShowTimeCalculator`, `AbcParser` (business operations)
- **Infrastructure**: `FileAbcRepository` (file system access)
- **UI**: `ConsoleUI` (user interaction, CLI parsing)

### SOLID Principles

- **Single Responsibility**: Each class has one clear responsibility
- **Open/Closed**: Use interfaces for extensibility
- **Liskov Substitution**: All implementations are interchangeable through interfaces
- **Interface Segregation**: Focused, single-purpose interfaces
- **Dependency Inversion**: Depend on abstractions, not concretions

## Project Structure

```
show-time-calculator/
├── CMakeLists.txt
├── README.md
├── claude.md                    # Architecture documentation
├── include/
│   ├── domain/
│   │   ├── AbcSong.h
│   │   └── Duration.h
│   ├── interfaces/
│   │   ├── IAbcParser.h
│   │   ├── IAbcRepository.h
│   │   └── IDurationCalculator.h
│   ├── services/
│   │   ├── AbcParser.h
│   │   ├── DurationCalculator.h
│   │   └── ShowTimeCalculator.h
│   ├── infrastructure/
│   │   └── FileAbcRepository.h
│   └── ui/
│       └── ConsoleUI.h
├── src/
│   ├── domain/
│   │   ├── AbcSong.cpp
│   │   └── Duration.cpp
│   ├── services/
│   │   ├── AbcParser.cpp
│   │   ├── DurationCalculator.cpp
│   │   └── ShowTimeCalculator.cpp
│   ├── infrastructure/
│   │   └── FileAbcRepository.cpp
│   ├── ui/
│   │   └── ConsoleUI.cpp
│   └── main.cpp
├── tests/
│   └── unit/
│       ├── AbcParserTest.cpp
│       ├── DurationCalculatorTest.cpp
│       └── DurationTest.cpp
└── abc-files/                   # Sample ABC files
```

## Running Tests

The project includes comprehensive unit tests using Google Test:

```bash
# From build directory
./run-tests

# Or with CTest
ctest --output-on-failure

# Run specific test
./run-tests --gtest_filter=DurationTest.*
```

## Installation

After building, you can install the executable to your system:

```bash
# From build directory
sudo cmake --install .
```

The executable will be installed to `/usr/local/bin` by default.

## License

This project is for educational purposes demonstrating clean architecture and SOLID principles in C++.

## Contributing

This is a demonstration project, but contributions for improvements are welcome:
- Bug fixes
- Enhanced ABC notation support
- Additional output formats
- Performance optimizations
- More comprehensive tests

## Troubleshooting

### Build Issues

**Error: C++17 not supported**
- Ensure your compiler supports C++17 (GCC 7+, Clang 5+, MSVC 2017+)

**Error: filesystem not found**
- For older GCC versions (< 9.0), the CMake file automatically links `stdc++fs`

### Runtime Issues

**Error: Directory does not exist**
- Verify the path to your ABC files directory is correct
- Use absolute or relative paths

**Warning: Files skipped**
- Check that ABC files have a duration in the title: `T: Song Name (M:SS)`
- Ensure the time format is `(M:SS)` or `(MM:SS)` in parentheses

## Contact

For issues or questions about this project, please refer to the documentation in `claude.md`.
