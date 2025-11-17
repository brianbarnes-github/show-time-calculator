# Show Time Calculator

## Project Overview
A C++ console application that calculates the total duration of musical performances by analyzing ABC music notation files.

**Key Features:**
- Extracts song duration directly from ABC file title headers
- Handles multi-part ABC files by using the longest duration across all instruments
- Supports configurable padding between songs and intro time
- Provides both summary and detailed output modes
- Robust error handling with warnings for files missing duration info

---

## App Usage

### Command Line Interface
```bash
./show-time-calculator <folder> [--pad <seconds>] [--intro <seconds>] [--verbose]
```

### Arguments
- `<folder>`: Path to directory containing .abc files (required)
- `--pad <seconds>`: Seconds of padding between each song (optional, default: 0)
- `--intro <seconds>`: Seconds to add at the beginning (optional, default: 0)
- `--verbose`: Show detailed breakdown of each song (optional)

### Examples
```bash
./show-time-calculator ./abc-files
./show-time-calculator ./abc-files --pad 5 --intro 10
./show-time-calculator ./abc-files --pad 5 --intro 10 --verbose
```

### Output Modes
- **Default**: Total time only (e.g., "Total: 1:23:45")
- **Verbose**: Lists each song with duration, padding applied, then total

### How Duration Extraction Works
1. Scans all ABC files in the specified directory
2. For each file, extracts all T: (title) lines from all X: parts
3. Parses duration from each title using regex: `\(\s*(\d+):(\d+)\s*\)`
4. Uses the **maximum duration** found across all parts
5. Adds padding between songs (N-1 gaps for N songs)
6. Adds optional intro time at the beginning

**Supported Time Formats:**
- `(M:SS)` - e.g., `(3:29)`, `(4:22)`
- `( M:SS)` - with leading space, e.g., `( 3:00)`
- `(MM:SS)` - e.g., `(12:45)` 

## Technology Stack
- **Language**: C++17
- **Build System**: CMake 3.14+
- **Testing**: Google Test + Google Mock
- **Compiler**: GCC/Clang/MSVC

---

## Architecture

### Layers
- **Domain**: AbcSong, Duration entities (business logic)
- **Interfaces**: IAbcRepository, IAbcParser (abstractions)
- **Services**: ShowTimeCalculator (business operations), AbcParser (parsing logic)
- **Infrastructure**: FileAbcRepository (file system access)
- **UI**: ConsoleUI (user interaction, CLI parsing)

### Dependencies Flow
```
UI → ShowTimeCalculator → IAbcParser → AbcParser
                       → IAbcRepository → FileAbcRepository
```

### Key Classes
- **AbcSong**: Represents a parsed song with metadata and duration
- **Duration**: Value object for time calculations and formatting
- **AbcParser**: Parses ABC files and extracts duration from title headers
- **ShowTimeCalculator**: Orchestrates parsing and aggregation of total time
- **FileAbcRepository**: Reads .abc files from directory
- **ConsoleUI**: Handles CLI arguments and output formatting

---

## SOLID Principles Applied

### Single Responsibility
- `AbcSong`: Represents a song entity with metadata and duration
- `Duration`: Handles time calculations and formatting
- `AbcParser`: Parses ABC files and extracts duration from titles
- `ShowTimeCalculator`: Orchestrates show time calculation and aggregation
- `FileAbcRepository`: Manages file system access
- `ConsoleUI`: Handles user interaction and CLI parsing

### Open/Closed
- Use interfaces for extensibility
- Can add new parsers (different file formats) without changing calculator
- Can add new repository types (database, web API) without changing service

### Liskov Substitution
- All IAbcRepository implementations are interchangeable
- All IAbcParser implementations are interchangeable

### Interface Segregation
- `IAbcRepository`: Only file access operations
- `IAbcParser`: Only parsing operations

### Dependency Inversion
- ShowTimeCalculator depends on IAbcRepository and IAbcParser interfaces
- UI depends on ShowTimeCalculator service
- All concrete implementations are injected via constructors

---