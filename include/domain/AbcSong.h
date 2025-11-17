#pragma once

#include <string>
#include <vector>

namespace showtimecalc {
namespace domain {

class AbcSong {
public:
    AbcSong(const std::string& filename, const std::string& title);

    const std::string& getFilename() const { return filename_; }
    const std::string& getTitle() const { return title_; }

    void setTempo(int bpm) { tempo_ = bpm; }
    int getTempo() const { return tempo_; }

    void setDefaultNoteLength(const std::string& length) { defaultNoteLength_ = length; }
    const std::string& getDefaultNoteLength() const { return defaultNoteLength_; }

    void setNotation(const std::string& notation) { notation_ = notation; }
    const std::string& getNotation() const { return notation_; }

    void setDurationSeconds(int seconds) { durationSeconds_ = seconds; }
    int getDurationSeconds() const { return durationSeconds_; }

    bool isValid() const { return durationSeconds_ > 0; }

private:
    std::string filename_;
    std::string title_;
    int tempo_ = 0;
    std::string defaultNoteLength_;
    std::string notation_;
    int durationSeconds_ = 0;
};

} // namespace domain
} // namespace showtimecalc
