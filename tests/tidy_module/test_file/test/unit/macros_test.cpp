// The cases of house-test-file that pass: the other macros of GoogleTest, a
// type alias, a test left out by DISABLED_, and a block above a
// NOLINTNEXTLINE. Nothing here is reported.

#include "support.h"

namespace demo {
namespace {

using WidthTypes = ::testing::Types<unsigned char, signed char, unsigned>;
typedef CounterTest CounterDeathTest;

TYPED_TEST_SUITE(WidthTest, WidthTypes);

/*!
 * Test that a typed test, its body a member of a class template, passes.
 */
TYPED_TEST(WidthTest, HoldsZero) { EXPECT_EQ(TypeParam{0}, TypeParam{}); }

/*!
 * Test that GTEST_TEST, the long name that TEST expands to, passes.
 */
GTEST_TEST(TwiceTest, DoublesZero) { EXPECT_EQ(Twice(0), 0); }

/*!
 * Test that a death test of a fixture, by its alias, passes.
 */
TEST_F(CounterDeathTest, StartsAtZero) { EXPECT_EQ(count_, 0); }

INSTANTIATE_TEST_CASE_P(Negative, ScaleTest, ::testing::Values<int>{});

/*!
 * Test that a test left out by DISABLED_, the one underscore a name may have,
 * passes.
 */
TEST(TwiceTest, DISABLED_DoublesALargeValue) { EXPECT_EQ(Twice(4), 8); }

/*!
 * Test that a block above a NOLINTNEXTLINE, which belongs to the line below it,
 * passes.
 */
// NOLINTNEXTLINE(readability-magic-numbers): the reason
TEST(TwiceTest, DoublesANegativeValue) { EXPECT_EQ(Twice(-1), -2); }

}  // namespace
}  // namespace demo
