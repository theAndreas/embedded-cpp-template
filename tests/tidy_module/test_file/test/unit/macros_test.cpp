// The cases of house-test-file that pass: the other macros of GoogleTest, a
// type alias, a test left out by DISABLED_, and a comment above a
// NOLINTNEXTLINE. Nothing here is reported.

#include "support.h"

namespace demo {
namespace {

using WidthTypes = ::testing::Types<unsigned char, signed char, unsigned>;
typedef CounterTest CounterDeathTest;

TYPED_TEST_SUITE(WidthTest, WidthTypes);

// A typed test, its body a member of a class template.
TYPED_TEST(WidthTest, HoldsZero) { EXPECT_EQ(TypeParam{0}, TypeParam{}); }

// The long name of TEST, which TEST expands to.
GTEST_TEST(TwiceTest, DoublesZero) { EXPECT_EQ(Twice(0), 0); }

// A death test of a fixture, by its alias.
TEST_F(CounterDeathTest, StartsAtZero) { EXPECT_EQ(count_, 0); }

INSTANTIATE_TEST_CASE_P(Negative, ScaleTest, ::testing::Values<int>{});

// A test left out, the one underscore a name may have.
TEST(TwiceTest, DISABLED_DoublesALargeValue) { EXPECT_EQ(Twice(4), 8); }

// A comment above the NOLINTNEXTLINE, which belongs to the line below it.
// NOLINTNEXTLINE(readability-magic-numbers): the reason
TEST(TwiceTest, DoublesANegativeValue) { EXPECT_EQ(Twice(-1), -2); }

}  // namespace
}  // namespace demo
