#include "services/AbcParser.h"
#include <sstream>
#include <algorithm>

namespace showtimecalc {
namespace services {

std::unique_ptr<domain::AbcSong> AbcParser::parse(const std::string& filename, const std::string& content) {
    std::string title = extractTitle(content);
    auto song = std::make_unique<domain::AbcSong>(filename, title);

    // Extract duration from ALL title lines (all X: parts) and use the largest
    int maxDurationSeconds = 0;
    std::regex titleRegex(R"(^T:\s*(.+)$)", std::regex::multiline);
    auto titlesBegin = std::sregex_iterator(content.begin(), content.end(), titleRegex);
    auto titlesEnd = std::sregex_iterator();

    for (std::sregex_iterator i = titlesBegin; i != titlesEnd; ++i) {
        std::smatch match = *i;
        std::string partTitle = match[1].str();
        int partDuration = extractDurationFromTitle(partTitle);
        if (partDuration > maxDurationSeconds) {
            maxDurationSeconds = partDuration;
        }
    }

    song->setDurationSeconds(maxDurationSeconds);

    // Still extract these for reference, though not used for calculation
    int tempo = extractTempo(content);
    song->setTempo(tempo);

    std::string noteLength = extractDefaultNoteLength(content);
    if (noteLength.empty()) {
        std::string meter = extractMeter(content);
        if (!meter.empty()) {
            noteLength = deriveNoteLengthFromMeter(meter);
        }
    }
    song->setDefaultNoteLength(noteLength);

    std::string notation = extractLongestDurationPart(content, noteLength, tempo);
    song->setNotation(notation);

    return song;
}

std::string AbcParser::extractTitle(const std::string& content) {
    std::regex titleRegex(R"(^T:\s*(.+)$)", std::regex::multiline);
    std::smatch match;

    if (std::regex_search(content, match, titleRegex)) {
        return match[1].str();
    }

    return "Unknown";
}

int AbcParser::extractDurationFromTitle(const std::string& title) {
    // Extract duration in format (M:SS) or (MM:SS) from title
    // Examples: "Song Title (3:29)", "Song Title [Part] (4:22)", "Song Title ( 3:00)"
    // Allow optional spaces: "( 3:00)" or "(3:00)"
    std::regex durationRegex(R"(\(\s*(\d+):(\d+)\s*\))");
    std::smatch match;

    if (std::regex_search(title, match, durationRegex)) {
        int minutes = std::stoi(match[1].str());
        int seconds = std::stoi(match[2].str());
        return minutes * 60 + seconds;
    }

    return 0;
}

int AbcParser::extractTempo(const std::string& content) {
    std::regex tempoRegex(R"(^Q:\s*(\d+))", std::regex::multiline);
    std::smatch match;

    if (std::regex_search(content, match, tempoRegex)) {
        return std::stoi(match[1].str());
    }

    return 0;
}

std::string AbcParser::extractDefaultNoteLength(const std::string& content) {
    std::regex lengthRegex(R"(^L:\s*(\d+/\d+))", std::regex::multiline);
    std::smatch match;

    if (std::regex_search(content, match, lengthRegex)) {
        return match[1].str();
    }

    return "";
}

std::string AbcParser::extractMeter(const std::string& content) {
    std::regex meterRegex(R"(^M:\s*(\d+/\d+))", std::regex::multiline);
    std::smatch match;

    if (std::regex_search(content, match, meterRegex)) {
        return match[1].str();
    }

    return "";
}

std::string AbcParser::deriveNoteLengthFromMeter(const std::string& meter) {
    // ABC standard: if L: is not present, derive from M:
    // M: < 3/4 -> L: 1/16
    // M: >= 3/4 -> L: 1/8

    size_t slashPos = meter.find('/');
    if (slashPos == std::string::npos) {
        return "1/8"; // default
    }

    int numerator = std::stoi(meter.substr(0, slashPos));
    int denominator = std::stoi(meter.substr(slashPos + 1));

    double meterValue = static_cast<double>(numerator) / denominator;

    if (meterValue < 0.75) {
        return "1/16";
    } else {
        return "1/8";
    }
}

std::string AbcParser::extractNotation(const std::string& content) {
    std::istringstream stream(content);
    std::string line;
    std::ostringstream notation;
    bool inNotation = false;

    while (std::getline(stream, line)) {
        // Start collecting notation after headers (after K: key signature)
        if (line.empty()) continue;

        if (line[0] == 'K' && line[1] == ':') {
            inNotation = true;
            continue;
        }

        // Skip comment lines, header lines, and dynamics
        if (line[0] == '%' || line[0] == 'X' || line[0] == 'T' ||
            line[0] == 'L' || line[0] == 'Q' || line[0] == 'N' ||
            line[0] == 'S' || line[0] == 'M' || line[0] == 'Z' || line[0] == '+') {
            continue;
        }

        if (inNotation) {
            notation << line << " ";
        }
    }

    return cleanNotation(notation.str());
}

std::string AbcParser::extractFirstPart(const std::string& content) {
    std::istringstream stream(content);
    std::string line;
    std::ostringstream notation;
    bool inNotation = false;
    bool inFirstPart = true;

    while (std::getline(stream, line)) {
        if (line.empty()) continue;

        // Stop when we hit the second X: marker
        if (line[0] == 'X' && line[1] == ':') {
            if (inNotation) {
                // We've finished the first part
                break;
            }
            inFirstPart = true;
            continue;
        }

        // K: marks the end of headers and start of notation
        if (line[0] == 'K' && line[1] == ':') {
            inNotation = true;
            continue;
        }

        // Skip comment lines, header lines, and dynamics
        if (line[0] == '%' || line[0] == 'T' ||
            line[0] == 'L' || line[0] == 'Q' || line[0] == 'N' ||
            line[0] == 'S' || line[0] == 'M' || line[0] == 'Z' || line[0] == '+') {
            continue;
        }

        // Collect notation only from first part
        if (inNotation && inFirstPart) {
            notation << line << " ";
        }
    }

    return cleanNotation(notation.str());
}

std::string AbcParser::extractLongestDurationPart(const std::string& content, const std::string& defaultNoteLength, int tempo) {
    std::istringstream stream(content);
    std::string line;
    std::vector<std::string> parts;
    std::ostringstream currentPart;
    bool inNotation = false;

    // Split content into parts based on X: markers
    while (std::getline(stream, line)) {
        if (line.empty()) continue;

        // X: marks the start of a new part
        if (line[0] == 'X' && line[1] == ':') {
            if (!currentPart.str().empty()) {
                parts.push_back(currentPart.str());
                currentPart.str("");
                currentPart.clear();
            }
            inNotation = false;
            continue;
        }

        // K: marks the end of headers and start of notation
        if (line[0] == 'K' && line[1] == ':') {
            inNotation = true;
            continue;
        }

        // Skip comment lines, header lines, and dynamics
        if (line[0] == '%' || line[0] == 'T' ||
            line[0] == 'L' || line[0] == 'Q' || line[0] == 'N' ||
            line[0] == 'S' || line[0] == 'M' || line[0] == 'Z' || line[0] == '+') {
            continue;
        }

        // Collect notation for current part
        if (inNotation) {
            currentPart << line << " ";
        }
    }

    // Don't forget the last part
    if (!currentPart.str().empty()) {
        parts.push_back(currentPart.str());
    }

    // If only one part, return it
    if (parts.size() <= 1) {
        return cleanNotation(parts.empty() ? "" : parts[0]);
    }

    // Find the part with the most notation (character count)
    // This is a proxy for duration - more notation usually = longer duration
    std::string longest = parts[0];
    for (const auto& part : parts) {
        if (part.length() > longest.length()) {
            longest = part;
        }
    }

    return cleanNotation(longest);
}

std::string AbcParser::extractLongestPart(const std::string& content, const std::string& defaultNoteLength, int tempo) {
    std::istringstream stream(content);
    std::string line;
    std::vector<std::string> parts;
    std::ostringstream currentPart;
    bool inNotation = false;

    // Split content into parts based on X: markers
    while (std::getline(stream, line)) {
        if (line.empty()) continue;

        // X: marks the start of a new part
        if (line[0] == 'X' && line[1] == ':') {
            if (!currentPart.str().empty()) {
                parts.push_back(currentPart.str());
                currentPart.str("");
                currentPart.clear();
            }
            inNotation = false;
            continue;
        }

        // K: marks the end of headers and start of notation
        if (line[0] == 'K' && line[1] == ':') {
            inNotation = true;
            continue;
        }

        // Skip comment lines, header lines, and dynamics
        if (line[0] == '%' || line[0] == 'T' ||
            line[0] == 'L' || line[0] == 'Q' || line[0] == 'N' ||
            line[0] == 'S' || line[0] == 'M' || line[0] == 'Z' || line[0] == '+') {
            continue;
        }

        // Collect notation for current part
        if (inNotation) {
            currentPart << line << " ";
        }
    }

    // Don't forget the last part
    if (!currentPart.str().empty()) {
        parts.push_back(currentPart.str());
    }

    // If only one part, return it
    if (parts.size() <= 1) {
        return cleanNotation(parts.empty() ? "" : parts[0]);
    }

    // Find the longest part (most characters of notation)
    std::string longest = parts[0];
    for (const auto& part : parts) {
        if (part.length() > longest.length()) {
            longest = part;
        }
    }

    return cleanNotation(longest);
}

std::string AbcParser::cleanNotation(const std::string& notation) {
    std::string cleaned = notation;

    // Remove repeat markers (we ignore repeats per requirements)
    cleaned = std::regex_replace(cleaned, std::regex(R"(\|:)"), "|");
    cleaned = std::regex_replace(cleaned, std::regex(R"(:\|)"), "|");
    cleaned = std::regex_replace(cleaned, std::regex(R"(\[1)"), "");
    cleaned = std::regex_replace(cleaned, std::regex(R"(\[2)"), "");
    cleaned = std::regex_replace(cleaned, std::regex(R"(\[\d+)"), "");

    // Remove dynamics and other annotations
    cleaned = std::regex_replace(cleaned, std::regex(R"(\+[a-zA-Z]+\+)"), "");

    return cleaned;
}

} // namespace services
} // namespace showtimecalc
