#include <gtest/gtest.h>
#include "domain/Duration.h"

using namespace showtimecalc::domain;

class DurationTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

TEST_F(DurationTest, DefaultConstructor) {
    Duration d;
    EXPECT_EQ(0.0, d.getTotalSeconds());
    EXPECT_EQ(0, d.getHours());
    EXPECT_EQ(0, d.getMinutes());
    EXPECT_EQ(0, d.getSeconds());
}

TEST_F(DurationTest, ConstructorWithSeconds) {
    Duration d(3665.0); // 1h 1m 5s
    EXPECT_DOUBLE_EQ(3665.0, d.getTotalSeconds());
    EXPECT_EQ(1, d.getHours());
    EXPECT_EQ(1, d.getMinutes());
    EXPECT_EQ(5, d.getSeconds());
}

TEST_F(DurationTest, ConstructorWithComponents) {
    Duration d(2, 30, 45); // 2h 30m 45s
    EXPECT_DOUBLE_EQ(9045.0, d.getTotalSeconds());
    EXPECT_EQ(2, d.getHours());
    EXPECT_EQ(30, d.getMinutes());
    EXPECT_EQ(45, d.getSeconds());
}

TEST_F(DurationTest, Addition) {
    Duration d1(3600.0); // 1 hour
    Duration d2(1800.0); // 30 minutes
    Duration result = d1 + d2;

    EXPECT_DOUBLE_EQ(5400.0, result.getTotalSeconds());
    EXPECT_EQ(1, result.getHours());
    EXPECT_EQ(30, result.getMinutes());
    EXPECT_EQ(0, result.getSeconds());
}

TEST_F(DurationTest, AdditionAssignment) {
    Duration d1(3600.0); // 1 hour
    Duration d2(900.0);  // 15 minutes
    d1 += d2;

    EXPECT_DOUBLE_EQ(4500.0, d1.getTotalSeconds());
    EXPECT_EQ(1, d1.getHours());
    EXPECT_EQ(15, d1.getMinutes());
    EXPECT_EQ(0, d1.getSeconds());
}

TEST_F(DurationTest, ToStringFormat) {
    Duration d(3665.0); // 1h 1m 5s
    EXPECT_EQ("1:01:05", d.toString());
}

TEST_F(DurationTest, ToStringZeroPadding) {
    Duration d(3605.0); // 1h 0m 5s
    EXPECT_EQ("1:00:05", d.toString());
}

TEST_F(DurationTest, ToDetailedString) {
    Duration d1(3665.0); // 1h 1m 5s
    EXPECT_EQ("1h 1m 5s", d1.toDetailedString());

    Duration d2(65.0); // 1m 5s
    EXPECT_EQ("1m 5s", d2.toDetailedString());

    Duration d3(5.0); // 5s
    EXPECT_EQ("5s", d3.toDetailedString());
}
