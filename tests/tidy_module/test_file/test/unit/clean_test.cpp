// The cases of house-test-file that pass: a test file of tests alone, each with
// its block above it, in the form of testing.md TS-38. Nothing here is
// reported.

#include "support.h"

namespace demo {
namespace {

using ::testing::Test;
namespace gt = ::testing;
using namespace demo;

/*!
 * Test that a block of one sentence passes.
 */
TEST(TwiceTest, DoublesAValue) { EXPECT_EQ(Twice(2), 4); }

/*!
 * Test that a block whose sentence takes two lines passes, as clang-format
 * wraps a long one.
 */
TEST_F(CounterTest, StartsAtZero) { EXPECT_EQ(count_, 0); }

/*!
 * Test that a block with the steps of its test passes.
 *
 * - Its steps, where they add something.
 */
TEST_P(ScaleTest, KeepsItsSign) { EXPECT_TRUE(Twice(GetParam()) >= 0); }

INSTANTIATE_TEST_SUITE_P(Positive, ScaleTest, gt::Values<int>{});

/*!
 * Test that neither Test nor Works is a word of its own in Testable and
 * Networks.
 */
TEST(TwiceTest, IsTestableOnNetworks) { EXPECT_TRUE(true); }

  /*!
   * Test that an indented block passes, as the check reads a line without the
   * white space around it.
   */
TEST(TwiceTest, DoublesZero) { EXPECT_EQ(Twice(0), 0); }

}  // namespace
}  // namespace demo
