// The cases of house-test-file: the names of a suite and a test, testing.md
// TS-7. A line that the check reports ends in a comment `house: <how>`; any
// other line must not be reported.

#include <gtest/gtest.h>

namespace {

/*!
 * Test that a suite without Test at its end is reported.
 */
TEST(Clamp, LimitsAValue) { EXPECT_TRUE(true); }  // house: suite

/*!
 * Test that an underscore, which GoogleTest reserves, is reported.
 */
TEST(ClampTest, Limits_A_Value) { EXPECT_TRUE(true); }  // house: named

/*!
 * Test that Works, which says nothing of what a test shows, is reported.
 */
TEST(ClampTest, WorksForZero) { EXPECT_TRUE(true); }  // house: named

/*!
 * Test that Test as a word of the name is reported as well.
 */
TEST(ClampTest, TestsTheLowerBound) { EXPECT_TRUE(true); }  // house: named

/*!
 * Test that Correctly is reported too.
 */
TEST(ClampTest, LimitsCorrectly) { EXPECT_TRUE(true); }  // house: named

/*!
 * Test that a death test's suite, which ends in Test as well, passes.
 */
TEST(ClampDeathTest, StopsOnAnEmptyRange) { EXPECT_TRUE(true); }

}  // namespace
