#pragma once

#include "interfaces/IAbcParser.h"
#include <regex>

namespace showtimecalc {
namespace services {

class AbcParser : public interfaces::IAbcParser {
public:
    std::unique_ptr<domain::AbcSong> parse(const std::string& filename, const std::string& content) override;

private:
    std::string extractTitle(const std::string& content);
    int extractDurationFromTitle(const std::string& title);
    int extractTempo(const std::string& content);
    std::string extractDefaultNoteLength(const std::string& content);
    std::string extractMeter(const std::string& content);
    std::string deriveNoteLengthFromMeter(const std::string& meter);
    std::string extractNotation(const std::string& content);
    std::string extractFirstPart(const std::string& content);
    std::string extractLongestDurationPart(const std::string& content, const std::string& defaultNoteLength, int tempo);
    std::string extractLongestPart(const std::string& content, const std::string& defaultNoteLength, int tempo);
    std::string cleanNotation(const std::string& notation);
};

} // namespace services
} // namespace showtimecalc
