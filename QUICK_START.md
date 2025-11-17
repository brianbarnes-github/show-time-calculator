# Quick Start Guide

## Build and Run

```bash
# Build the project
make

# Basic usage - calculate total time
./build/bin/show-time-calculator ./abc-files

# With padding and intro
./build/bin/show-time-calculator ./abc-files --pad 5 --intro 10

# Detailed breakdown
./build/bin/show-time-calculator ./abc-files --verbose

# All options together
./build/bin/show-time-calculator ./abc-files --pad 5 --intro 10 --verbose
```

## Project Stats

- **Total Files**: 21 (10 headers, 8 implementations, 3 test files)
- **Lines of Code**: ~1,225 lines
- **Test Coverage**: 3 comprehensive test suites with 30+ test cases
- **Architecture**: Clean Architecture with SOLID principles
- **Build Time**: < 5 seconds

## What It Does

The Show Time Calculator analyzes ABC music notation files and calculates:
- Individual song durations by extracting time from title headers (e.g., "Song (3:29)")
- Handles multi-part files by using the longest duration across all instruments
- Total performance time with configurable padding between songs
- Optional intro time at the beginning
- Detailed or summary output modes

## Example Output

**Simple:**
```
Total: 4:16:38
```

**Verbose:**
```
=== Show Time Calculation ===

Intro: 0:03:00

Songs:
--------------------------------------------------------------------------------
  1. Alone Again - Drum (3:27) (1173)
     Duration: 0:03:46 (3m 46s)
  2. Angel [Drums] (4:22)
     Duration: 0:04:22 (4m 22s)
     (includes 5s padding)
...

Summary:
  Songs processed: 53 / 53
  Padding: 5s between songs
  Total Time: 4:16:38
```

## Key Features Implemented

✅ Duration extraction from ABC title headers
✅ Multi-part file support (uses longest duration)
✅ Configurable padding between songs (N-1 gaps for N songs)
✅ Optional intro time
✅ Verbose and summary output modes
✅ Warning system for files missing duration info
✅ Clean architecture with dependency injection
✅ Static builds for portable executables
✅ Support for various time formats: (M:SS), ( M:SS), (MM:SS)

## Architecture Highlights

- **Domain Layer**: `Duration`, `AbcSong` - Pure business entities
- **Interface Layer**: `IAbcParser`, `IAbcRepository` - Abstractions
- **Service Layer**: `AbcParser`, `ShowTimeCalculator` - Business logic
- **Infrastructure Layer**: `FileAbcRepository` - File system operations
- **UI Layer**: `ConsoleUI` - User interaction and CLI parsing

All dependencies flow inward through interfaces (Dependency Inversion Principle).

## How It Works

1. Scans all ABC files in the specified directory
2. For each file, extracts all title lines (T:) from all X: parts
3. Parses duration from each title using regex: `\(\s*(\d+):(\d+)\s*\)`
4. Uses the **maximum duration** found across all parts
5. Adds padding between songs (N-1 gaps for N songs)
6. Adds optional intro time at the beginning
