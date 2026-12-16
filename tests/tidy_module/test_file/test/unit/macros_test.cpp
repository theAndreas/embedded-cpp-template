// The cases of house-test-file that pass: the other macros of GoogleTest, their
// instances and types among them, a test left out by DISABLED_, and a block
// above a NOLINTNEXTLINE. Nothing here is reported.

#include "support.h"

namespace demo {
namespace {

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

INSTANTIATE_TEST_SUITE_P(Small, ScaleTest, ::testing::ValuesIn(kScales));

/*!
 * Test that a parameterized test, its table in the support header, passes.
 */
TEST_P(ScaleTest, KeepsItsSign) { EXPECT_TRUE(Twice(GetParam()) >= 0); }

TYPED_TEST_SUITE(SizeTest, ::testing::Types<int>);

/*!
 * Test that a typed test, its list of types written in its macro, passes.
 */
TYPED_TEST(SizeTest, IsSized) { EXPECT_TRUE(sizeof(TypeParam) > 0U); }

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
