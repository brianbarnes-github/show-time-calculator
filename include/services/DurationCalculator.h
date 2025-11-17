#pragma once

#include "interfaces/IDurationCalculator.h"
#include <string>
#include <regex>

namespace showtimecalc {
namespace services {

class DurationCalculator : public interfaces::IDurationCalculator {
public:
    domain::Duration calculate(const domain::AbcSong& song) override;

private:
    double parseDefaultNoteLength(const std::string& length);
    double parseNoteDuration(const std::string& note, double defaultLength);
    double parseChordDuration(const std::string& chord, double defaultLength);
    double calculateTotalBeats(const std::string& notation, double defaultLength);
    double beatsToSeconds(double beats, int tempo);
};

} // namespace services
} // namespace showtimecalc
