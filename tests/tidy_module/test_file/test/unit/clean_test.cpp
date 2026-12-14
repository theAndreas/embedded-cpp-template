// The cases of house-test-file that pass: a test file of tests alone, each with
// its comment above it, in the forms testing.md TS-38 allows. Nothing here is
// reported.

#include "support.h"

namespace demo {
namespace {

using ::testing::Test;
namespace gt = ::testing;
using namespace demo;

// A comment of one line.
TEST(TwiceTest, DoublesAValue) { EXPECT_EQ(Twice(2), 4); }

// A comment of two lines, the second right above the test, which is what
// counts.
TEST_F(CounterTest, StartsAtZero) { EXPECT_EQ(count_, 0); }

/*
 * A block of three lines or more.
 * - Its steps, where they add something.
 */
TEST_P(ScaleTest, KeepsItsSign) { EXPECT_TRUE(Twice(GetParam()) >= 0); }

INSTANTIATE_TEST_SUITE_P(Positive, ScaleTest, gt::Values<int>{});

// Neither Test nor Works as a word of its own: Testable and Networks are
// words of their own.
TEST(TwiceTest, IsTestableOnNetworks) { EXPECT_TRUE(true); }

}  // namespace
}  // namespace demo
