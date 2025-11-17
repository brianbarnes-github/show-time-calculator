#include "services/DurationCalculator.h"
#include <cctype>
#include <stdexcept>

namespace showtimecalc {
namespace services {

domain::Duration DurationCalculator::calculate(const domain::AbcSong& song) {
    if (!song.isValid()) {
        return domain::Duration(0.0);
    }

    double defaultLength = parseDefaultNoteLength(song.getDefaultNoteLength());
    double totalBeats = calculateTotalBeats(song.getNotation(), defaultLength);
    double seconds = beatsToSeconds(totalBeats, song.getTempo());

    return domain::Duration(seconds);
}

double DurationCalculator::parseDefaultNoteLength(const std::string& length) {
    // Parse fractions like "1/4", "1/8", etc.
    size_t slashPos = length.find('/');
    if (slashPos == std::string::npos) {
        return 1.0;
    }

    int numerator = std::stoi(length.substr(0, slashPos));
    int denominator = std::stoi(length.substr(slashPos + 1));

    return static_cast<double>(numerator) / denominator;
}

double DurationCalculator::parseNoteDuration(const std::string& note, double defaultLength) {
    // ABC notation duration modifiers:
    // /2 = half duration (divide by 2)
    // /4 = quarter duration (divide by 4)
    // / = half duration (same as /2)
    // 2 = double duration (multiply by 2)
    // 3 = triple duration (multiply by 3)
    // 33033/8000 = complex fraction (multiply by numerator/denominator)
    // [z107/800] = complex fraction in chord

    double duration = defaultLength;

    // Check for complex fraction format: MULTIPLE digits before / and after /
    // Example: z33033/8000 has 5 digits before /, [z107/800] has 3 digits
    // But [z/8] has 0 digits before /, so it's a simple modifier
    size_t slashPos = note.find('/');
    if (slashPos != std::string::npos && slashPos > 0) {
        // Extract numerator (all digits before /)
        std::string numeratorStr;
        for (size_t i = slashPos - 1; i < note.length(); --i) {
            if (std::isdigit(note[i])) {
                numeratorStr = note[i] + numeratorStr;
            } else {
                break;
            }
            if (i == 0) break;
        }

        // Extract denominator (all digits after /)
        std::string denominatorStr;
        for (size_t i = slashPos + 1; i < note.length(); ++i) {
            if (std::isdigit(note[i])) {
                denominatorStr += note[i];
            } else {
                break;
            }
        }

        // If we found both numerator and denominator, it's a fraction
        // Two types:
        // 1. Vydor's absolute fractions: 33033/8000, 481/1000, 9/16 (absolute beats)
        // 2. Standard ABC: uses /2, /4 (divisor only) or 2, 3 (multiplier only), not both together
        // Rule: if BOTH numerator and denominator exist, it's an absolute Vydor fraction
        if (!numeratorStr.empty() && !denominatorStr.empty()) {
            int numerator = std::stoi(numeratorStr);
            int denominator = std::stoi(denominatorStr);
            // Treat as absolute beat value (Vydor's notation)
            return static_cast<double>(numerator) / denominator;
        }
    }

    // Fall back to simple modifiers (2, 3, /2, /4, /8, etc.)
    size_t i = 0;
    while (i < note.length()) {
        if (note[i] == '/') {
            if (i + 1 < note.length() && std::isdigit(note[i + 1])) {
                // Could be /8, /16, etc - extract all digits
                std::string divisorStr;
                size_t j = i + 1;
                while (j < note.length() && std::isdigit(note[j])) {
                    divisorStr += note[j];
                    j++;
                }
                int divisor = std::stoi(divisorStr);
                duration /= divisor;
                i = j;
            } else {
                duration /= 2.0;
                i++;
            }
        } else if (std::isdigit(note[i])) {
            int multiplier = note[i] - '0';
            duration *= multiplier;
            i++;
        } else {
            i++;
        }
    }

    return duration;
}

double DurationCalculator::parseChordDuration(const std::string& chord, double defaultLength) {
    // Extract duration from the first note in the chord
    // Examples:
    // [=C481/1000] -> extract "481/1000"
    // [=G9/16=e9/16-...] -> extract "9/16"
    // [z/8] -> extract "/8"
    // [=E/8-=e/8=g/8=c'/8] -> extract "/8"

    // Strategy: Find the first note (letter), then extract everything up to the next note or end
    std::string firstNoteDuration;
    bool foundNote = false;

    for (size_t i = 0; i < chord.length(); ++i) {
        char ch = chord[i];

        // Before finding first note, skip accidentals
        if (!foundNote && (ch == '=' || ch == '^' || ch == '_')) {
            continue;
        }

        // Check if this is a note letter (a-g, A-G, z, Z, x, X)
        if (std::isalpha(ch) && ch != '-') {
            if (foundNote) {
                // We've hit the start of the second note, stop parsing
                break;
            }
            // Found the first note
            foundNote = true;
            firstNoteDuration += ch;
            continue;
        }

        // After finding the note, collect its duration modifiers
        if (foundNote) {
            // Skip tie markers
            if (ch == '-') {
                continue;
            }
            // Collect digits and slashes that are part of duration
            if (std::isdigit(ch) || ch == '/') {
                firstNoteDuration += ch;
            }
            // Skip everything else (accidentals, octave markers, etc.)
        }
    }

    // Parse the extracted duration
    if (firstNoteDuration.empty()) {
        return defaultLength;
    }

    return parseNoteDuration(firstNoteDuration, defaultLength);
}

double DurationCalculator::calculateTotalBeats(const std::string& notation, double defaultLength) {
    double totalBeats = 0.0;
    std::string currentToken;

    for (size_t i = 0; i < notation.length(); ++i) {
        char c = notation[i];

        // Skip whitespace and bar lines
        if (std::isspace(c) || c == '|') {
            if (!currentToken.empty()) {
                totalBeats += parseNoteDuration(currentToken, defaultLength);
                currentToken.clear();
            }
            continue;
        }

        // Handle chords [ABC] with duration parsing
        if (c == '[') {
            size_t end = notation.find(']', i);
            if (end != std::string::npos) {
                std::string chord = notation.substr(i + 1, end - i - 1);
                // Chords: all notes play simultaneously, so duration = first note's duration
                // Examples: [=C481/1000], [=G9/16=e9/16-...], [z/8]
                double chordDuration = parseChordDuration(chord, defaultLength);
                totalBeats += chordDuration;
                i = end;
                continue;
            }
        }

        // Check if it's a note (a-g, A-G) or rest (z, Z, x, X)
        if (std::isalpha(c)) {
            if (!currentToken.empty()) {
                totalBeats += parseNoteDuration(currentToken, defaultLength);
            }
            currentToken = c;
        } else {
            // Duration modifier or accidental (^, =, _)
            currentToken += c;
        }
    }

    // Process last token
    if (!currentToken.empty()) {
        totalBeats += parseNoteDuration(currentToken, defaultLength);
    }

    return totalBeats;
}

double DurationCalculator::beatsToSeconds(double beats, int tempo) {
    // Tempo is in beats per minute (BPM)
    // seconds = (beats / BPM) * 60
    return (beats / tempo) * 60.0;
}

} // namespace services
} // namespace showtimecalc
