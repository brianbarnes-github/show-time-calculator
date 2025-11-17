#include <gtest/gtest.h>
#include "services/DurationCalculator.h"

using namespace showtimecalc::services;
using namespace showtimecalc::domain;

class DurationCalculatorTest : public ::testing::Test {
protected:
    DurationCalculator calculator;
};

TEST_F(DurationCalculatorTest, CalculateSimpleSong) {
    // 4 quarter notes at 60 BPM = 4 seconds
    AbcSong song("test.abc", "Test");
    song.setTempo(60);
    song.setDefaultNoteLength("1/4");
    song.setNotation("A B C D");

    Duration duration = calculator.calculate(song);

    EXPECT_DOUBLE_EQ(4.0, duration.getTotalSeconds());
}

TEST_F(DurationCalculatorTest, CalculateWithRests) {
    // 4 quarter rests at 60 BPM = 4 seconds
    AbcSong song("test.abc", "Test");
    song.setTempo(60);
    song.setDefaultNoteLength("1/4");
    song.setNotation("z z z z");

    Duration duration = calculator.calculate(song);

    EXPECT_DOUBLE_EQ(4.0, duration.getTotalSeconds());
}

TEST_F(DurationCalculatorTest, CalculateWithHalfNotes) {
    // 2 half notes at 60 BPM = 4 seconds
    AbcSong song("test.abc", "Test");
    song.setTempo(60);
    song.setDefaultNoteLength("1/4");
    song.setNotation("A2 B2");

    Duration duration = calculator.calculate(song);

    EXPECT_DOUBLE_EQ(4.0, duration.getTotalSeconds());
}

TEST_F(DurationCalculatorTest, CalculateWithEighthNotes) {
    // 8 eighth notes at 60 BPM = 4 seconds
    AbcSong song("test.abc", "Test");
    song.setTempo(60);
    song.setDefaultNoteLength("1/4");
    song.setNotation("A/2 B/2 C/2 D/2 E/2 F/2 G/2 A/2");

    Duration duration = calculator.calculate(song);

    EXPECT_DOUBLE_EQ(4.0, duration.getTotalSeconds());
}

TEST_F(DurationCalculatorTest, CalculateWithDifferentTempo) {
    // 4 quarter notes at 120 BPM = 2 seconds
    AbcSong song("test.abc", "Test");
    song.setTempo(120);
    song.setDefaultNoteLength("1/4");
    song.setNotation("A B C D");

    Duration duration = calculator.calculate(song);

    EXPECT_DOUBLE_EQ(2.0, duration.getTotalSeconds());
}

TEST_F(DurationCalculatorTest, CalculateWithChords) {
    // Chords count as one beat
    // [ABC] is one quarter note at 60 BPM = 1 second
    AbcSong song("test.abc", "Test");
    song.setTempo(60);
    song.setDefaultNoteLength("1/4");
    song.setNotation("[ABC] [DEF] [GAB] [CDE]");

    Duration duration = calculator.calculate(song);

    EXPECT_DOUBLE_EQ(4.0, duration.getTotalSeconds());
}

TEST_F(DurationCalculatorTest, CalculateWithBarLines) {
    // Bar lines should not affect duration
    AbcSong song("test.abc", "Test");
    song.setTempo(60);
    song.setDefaultNoteLength("1/4");
    song.setNotation("A B | C D | E F | G A");

    Duration duration = calculator.calculate(song);

    EXPECT_DOUBLE_EQ(8.0, duration.getTotalSeconds());
}

TEST_F(DurationCalculatorTest, CalculateInvalidSong) {
    AbcSong song("test.abc", "Test");
    // Missing tempo, note length, or notation

    Duration duration = calculator.calculate(song);

    EXPECT_DOUBLE_EQ(0.0, duration.getTotalSeconds());
}

TEST_F(DurationCalculatorTest, CalculateDifferentDefaultNoteLength) {
    // 8 notes with 1/8 default at 60 BPM = 4 seconds
    AbcSong song("test.abc", "Test");
    song.setTempo(60);
    song.setDefaultNoteLength("1/8");
    song.setNotation("A B C D E F G A");

    Duration duration = calculator.calculate(song);

    EXPECT_DOUBLE_EQ(4.0, duration.getTotalSeconds());
}

TEST_F(DurationCalculatorTest, CalculateMixedDurations) {
    // At 60 BPM with 1/4 default:
    // A (1 beat) + B2 (2 beats) + C/2 (0.5 beats) + D/2 (0.5 beats) = 4 beats = 4 seconds
    AbcSong song("test.abc", "Test");
    song.setTempo(60);
    song.setDefaultNoteLength("1/4");
    song.setNotation("A B2 C/2 D/2");

    Duration duration = calculator.calculate(song);

    EXPECT_DOUBLE_EQ(4.0, duration.getTotalSeconds());
}
