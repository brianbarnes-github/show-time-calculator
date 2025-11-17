# Known Issues

## No Significant Issues

The current implementation extracts duration directly from ABC file title headers, which provides 100% accuracy when the titles contain properly formatted time information.

## Requirements

**ABC File Format:**
ABC files must include duration in the title line(s) in one of these formats:
- `T: Song Title (3:29)`
- `T: Song Title ( 3:00)` (with space)
- `T: Song Title (12:45)`

**Files Without Duration:**
Files that don't include duration in the title will be skipped with a warning message:
```
[SKIPPED] filename.abc: Invalid ABC format or missing duration in title
```

## Multi-Part Files

For ABC files with multiple X: index parts (different instruments), the calculator:
1. Extracts duration from all T: title lines
2. Uses the **maximum duration** found across all parts
3. This ensures the total show time accounts for the longest-playing instrument

**Example:**
```
X:1
T: Song - Drums (3:27)

X:2
T: Song - Guitar (3:46)

X:3
T: Song - Bass (3:30)
```
Result: Uses 3:46 (Guitar part is longest)

## Padding Calculation

Padding is correctly applied **between songs only** (not before first or after last):
- 1 song: 0 gaps, 0 padding
- 2 songs: 1 gap, 1× padding
- 3 songs: 2 gaps, 2× padding
- N songs: (N-1) gaps, (N-1)× padding

**Example:**
```bash
./show-time-calculator /tmp/test --pad 5
# 3 songs of 3:29 each
# Expected: (3:29 × 3) + (5s × 2) = 10:27 + 0:10 = 10:37 ✓
```

## Testing Accuracy

To verify the calculator is working correctly:

```bash
# Test with known durations
mkdir /tmp/test-calc
# Create or copy ABC files with known durations in titles

# Run calculator
./build/bin/show-time-calculator /tmp/test-calc --verbose

# Verify:
# - Each song shows duration matching title
# - Multi-part files show maximum duration
# - Padding adds (N-1) × pad_seconds to total
```

## Future Enhancements

Potential improvements that could be added:
1. Support for hour-length durations (H:MM:SS)
2. Alternative time format detection (MM.SS, etc.)
3. Automatic duration calculation fallback if title doesn't contain time
4. JSON/CSV output formats
