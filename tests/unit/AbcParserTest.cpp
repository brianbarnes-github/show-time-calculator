#include <gtest/gtest.h>
#include "services/AbcParser.h"

using namespace showtimecalc::services;
using namespace showtimecalc::domain;

class AbcParserTest : public ::testing::Test {
protected:
    AbcParser parser;
};

TEST_F(AbcParserTest, ParseValidAbcFile) {
    std::string content = R"(X:1
T: Test Song - Drum (3:27) (1173)
L: 1/4
Q: 88
K: C

z4 | a/2 z/2 E/2 a/4 a/4 a/2
)";

    auto song = parser.parse("test.abc", content);

    ASSERT_NE(nullptr, song);
    EXPECT_EQ("test.abc", song->getFilename());
    EXPECT_EQ("Test Song - Drum (3:27) (1173)", song->getTitle());
    EXPECT_EQ(88, song->getTempo());
    EXPECT_EQ("1/4", song->getDefaultNoteLength());
    EXPECT_FALSE(song->getNotation().empty());
}

TEST_F(AbcParserTest, ParseMissingTempo) {
    std::string content = R"(X:1
T: Test Song
L: 1/4
K: C

z4 | a/2 z/2
)";

    auto song = parser.parse("test.abc", content);

    ASSERT_NE(nullptr, song);
    EXPECT_EQ(0, song->getTempo());
    EXPECT_FALSE(song->isValid());
}

TEST_F(AbcParserTest, ParseMissingNoteLength) {
    std::string content = R"(X:1
T: Test Song
Q: 88
K: C

z4 | a/2 z/2
)";

    auto song = parser.parse("test.abc", content);

    ASSERT_NE(nullptr, song);
    EXPECT_TRUE(song->getDefaultNoteLength().empty());
    EXPECT_FALSE(song->isValid());
}

TEST_F(AbcParserTest, ParseRemovesRepeats) {
    std::string content = R"(X:1
T: Test Song
L: 1/4
Q: 88
K: C

|: z4 :| [1 a2 | [2 b2
)";

    auto song = parser.parse("test.abc", content);

    ASSERT_NE(nullptr, song);
    std::string notation = song->getNotation();

    // Should not contain repeat markers
    EXPECT_EQ(std::string::npos, notation.find("|:"));
    EXPECT_EQ(std::string::npos, notation.find(":|"));
    EXPECT_EQ(std::string::npos, notation.find("[1"));
    EXPECT_EQ(std::string::npos, notation.find("[2"));
}

TEST_F(AbcParserTest, ParseRemovesDynamics) {
    std::string content = R"(X:1
T: Test Song
L: 1/4
Q: 88
K: C

+mf+ z4 +ff+ a2
)";

    auto song = parser.parse("test.abc", content);

    ASSERT_NE(nullptr, song);
    std::string notation = song->getNotation();

    // Should not contain dynamics
    EXPECT_EQ(std::string::npos, notation.find("+mf+"));
    EXPECT_EQ(std::string::npos, notation.find("+ff+"));
}

TEST_F(AbcParserTest, ParseDefaultTitle) {
    std::string content = R"(X:1
L: 1/4
Q: 88
K: C

z4
)";

    auto song = parser.parse("test.abc", content);

    ASSERT_NE(nullptr, song);
    EXPECT_EQ("Unknown", song->getTitle());
}
