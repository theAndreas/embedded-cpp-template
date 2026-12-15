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

class Unused {  // house: beside
 public:
  int Get() const { return value_; }

 private:
  int value_{0};
};

int Factorial(int n) {  // house: beside
  return (n <= 1) ? 1 : (n * Factorial(n - 1));
}

enum Level { kLow, kHigh = kLow + 1 };  // house: beside

struct Node {  // house: beside
  Node* next;
};

// A test that leaves the declarations above it unused, though each names
// itself.
TEST(SelfTest, TakesNothing) { EXPECT_TRUE(true); }

constexpr int kChainX{1};  // house: beside

// A test that leaves the constant above it to a constant after it.
TEST(ChainTest, TakesNothing) { EXPECT_TRUE(true); }

constexpr int kChainY{kChainX + 1};

// A constant above it alone.
TEST(ChainTest, TakesY) { EXPECT_EQ(kChainY, 2); }

constexpr int kTable[]{1, 2};  // house: beside

// A table that the instances of another suite after it take as well.
TEST(PlainTest, ReadsTheTable) { EXPECT_EQ(kTable[0], 1); }

INSTANTIATE_TEST_SUITE_P(Early, ScaleTest, ::testing::ValuesIn(kTable));

// A test of the suite whose instances took the table.
TEST_P(ScaleTest, StaysPositive) { EXPECT_TRUE(GetParam() >= 0); }

struct Box {  // house: beside
  int value;
};

using BoxAlias = Box;

// A type that the test after it takes as well, by an alias.
TEST(BoxTest, BuildsABox) { EXPECT_EQ(Box{1}.value, 1); }

// The type by its alias.
TEST(BoxTest, SizesTheAlias) { EXPECT_TRUE(sizeof(BoxAlias) > 0U); }

template <typename T>
struct Tag {};

template <>
struct Tag<int> {};

template <typename T>
struct Tag<T*> {};

// A template and its specializations, which a body cannot hold, for this test
// alone.
TEST(TagTest, SizesTheSpecializations) {
  EXPECT_TRUE((sizeof(Tag<int>) + sizeof(Tag<int*>) + sizeof(Tag<char>)) > 0U);
}

struct Pair {
  int first;
};

void PrintTo(Pair const& pair, int* out) {  // house: beside
  *out = pair.first;
}

// A printer, which GoogleTest calls from its own templates, though here only
// this test calls it.
TEST(PairTest, PrintsItsFirst) {
  int out{0};
  PrintTo(Pair{1}, &out);
  EXPECT_EQ(out, 1);
}

constexpr int kEarly[]{1, 2};  // house: beside
INSTANTIATE_TEST_SUITE_P(Above, ScaleTest, ::testing::ValuesIn(kEarly));

// A table that the instances of another suite above the test take as well.
TEST(EarlyTest, ReadsIt) { EXPECT_EQ(kEarly[0], 1); }

// A test of a suite whose instances, after it, take the table below them.
TEST_P(ScaleTest, StaysAtMostTwo) { EXPECT_TRUE(GetParam() <= 2); }

constexpr int kLate[]{1, 2};  // house: beside
INSTANTIATE_TEST_SUITE_P(Late, ScaleTest, ::testing::ValuesIn(kLate));

// A test that the table above it, of the instances of the test before, does
// not serve.
TEST(AfterTest, TakesNothing) { EXPECT_TRUE(true); }

struct Wide {  // house: beside
  int value;
};

// A type that the list of a typed suite after it names as well.
TEST(WideTest, IsSized) { EXPECT_TRUE(sizeof(Wide) > 0U); }

TYPED_TEST_SUITE(SizeTest, ::testing::Types<Wide>);

// A typed test over the type above the test before.
TYPED_TEST(SizeTest, SizesIt) { EXPECT_TRUE(sizeof(TypeParam) > 0U); }

constexpr int kAfterTheLast{1};  // house: beside

}  // namespace
}  // namespace demo
