// The cases of house-test-file: what one test alone uses, the test right below
// it, may stand above that test, testing.md TS-36. A line that the check
// reports ends in a comment `house: beside`; any other line must not be
// reported.

#include "support.h"

namespace demo {
namespace {

struct Case {
  int input;
  int expected;
};

constexpr Case kCases[]{{1, 2}, {3, 6}};

// A table and its type, which only this test reads.
TEST(TableTest, DoublesTheFirstCase) {
  EXPECT_EQ(Twice(kCases[0].input), kCases[0].expected);
}

template <typename T>
T Thrice(T value) {
  return value * 3;
}

// A template, which a body cannot hold, that only this test calls.
TEST(ThriceTest, TriplesAnInt) { EXPECT_EQ(Thrice(2), 6); }

constexpr int kWidth{4};

struct Grid {
  int cells[kWidth];
};

// A type whose width is a constant above it, both for this test alone.
TEST(GridTest, HasItsWidth) {
  Grid const grid{};
  EXPECT_EQ(sizeof(grid.cells), sizeof(int) * kWidth);
}

constexpr int kScales[]{1, 2};

// A table of the parameters of a suite of one test, which its instances take
// right after it.
TEST_P(ScaleTest, KeepsItsSign) { EXPECT_TRUE(Twice(GetParam()) >= 0); }

INSTANTIATE_TEST_SUITE_P(Small, ScaleTest, ::testing::ValuesIn(kScales));

using WidthTypes = ::testing::Types<unsigned char, unsigned>;
TYPED_TEST_SUITE(WidthTest, WidthTypes);

template <typename T>
T Half(T value) {
  return value / 2;
}

// A template that only this typed test calls, with a type of its parameter.
TYPED_TEST(WidthTest, HalvesAValue) {
  EXPECT_EQ(Half(TypeParam{4}), TypeParam{2});
}

constexpr int kShared{3};  // house: beside

// A constant that the test after it takes as well.
TEST(SharedTest, TakesIt) { EXPECT_EQ(kShared, 3); }

// The same constant.
TEST(SharedTest, TakesItAgain) { EXPECT_EQ(kShared * 2, 6); }

enum class Color { kRed, kGreen };  // house: beside

// A test that leaves the enumeration above it to the test after it.
TEST(ColorTest, NamesNoColor) { EXPECT_TRUE(true); }

// An enumerator of an enumeration above the test before.
TEST(ColorTest, TellsTwoColors) { EXPECT_TRUE(Color::kRed != Color::kGreen); }

class Counter {  // house: beside
 public:
  int Next() { return ++count_; }

 private:
  int count_{0};
};

Counter MakeCounter() { return Counter{}; }  // house: beside

// A counter, which the test after it uses as well, though by a member alone.
TEST(CounterUseTest, CountsOnce) {
  Counter counter{};
  EXPECT_EQ(counter.Next(), 1);
}

// The counter's member, its type not written.
TEST(CounterUseTest, CountsFromAFreshCounter) {
  EXPECT_EQ(MakeCounter().Next(), 1);
}

constexpr int kUnused{0};  // house: beside

// A test that leaves the constant above it unused.
TEST(UnusedTest, TakesNothing) { EXPECT_TRUE(true); }

constexpr int kAfterTheLast{1};  // house: beside

}  // namespace
}  // namespace demo
