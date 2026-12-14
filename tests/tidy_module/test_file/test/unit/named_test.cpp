// The cases of house-test-file: the names of a suite and a test, testing.md
// TS-7. A line that the check reports ends in a comment `house: <how>`; any
// other line must not be reported.

#include <gtest/gtest.h>

namespace {

// A suite without Test at its end.
TEST(Clamp, LimitsAValue) { EXPECT_TRUE(true); }  // house: suite

// An underscore, which GoogleTest reserves.
TEST(ClampTest, Limits_A_Value) { EXPECT_TRUE(true); }  // house: named

// Works says nothing of what the test shows.
TEST(ClampTest, WorksForZero) { EXPECT_TRUE(true); }  // house: named

// Neither does Test as a word of the name.
TEST(ClampTest, TestsTheLowerBound) { EXPECT_TRUE(true); }  // house: named

// Nor Correctly.
TEST(ClampTest, LimitsCorrectly) { EXPECT_TRUE(true); }  // house: named

// A death test's suite ends in Test as well.
TEST(ClampDeathTest, StopsOnAnEmptyRange) { EXPECT_TRUE(true); }

}  // namespace
