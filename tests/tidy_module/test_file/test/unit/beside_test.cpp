// The cases of house-test-file: a declaration beside the tests, whatever it is
// and however many tests use it. A line that the check reports ends in a
// comment `house: beside`; any other line must not be reported.

#include "support.h"

namespace demo {

int Thrice(int value) { return value * 3; }  // house: beside

namespace {

constexpr int kLimit{10};  // house: beside

enum class Mode { kOff, kOn };  // house: beside

class Doubler {  // house: beside
 public:
  int Twice(int value) const { return value * 2; }
};

template <typename T>
T Same(T value) {  // house: beside
  return value;
}

static_assert(kLimit == 10, "the limit");  // house: beside

/*!
 * Test that a value triples, in a test that passes.
 */
TEST(ThriceTest, TriplesAValue) { EXPECT_EQ(Thrice(kLimit), 30); }

/*!
 * Test that a test may declare what it needs inside itself.
 */
TEST(ThriceTest, TakesALocalConstant) {
  constexpr int kValue{2};
  static_assert(kValue == 2, "inside a test");
  EXPECT_EQ(Same(Thrice(kValue)), 6);
  EXPECT_TRUE(Mode::kOn != Mode::kOff);
  EXPECT_EQ(Doubler{}.Twice(kValue), 4);
  EXPECT_TRUE(kValue < kLimit);
}

struct Case {  // house: beside
  int input;
  int expected;
};

constexpr Case kCases[]{{1, 2}, {3, 6}};  // house: beside

/*!
 * Test that a table and its type, though only this test reads them, may not
 * stand above it.
 */
TEST(TableTest, DoublesTheFirstCase) {
  EXPECT_EQ(Twice(kCases[0].input), kCases[0].expected);
}

template <typename T>
T Quadruple(T value) {  // house: beside
  return value * 4;
}

/*!
 * Test that a template, though a body cannot hold it, may not stand above the
 * one test that calls it.
 */
TEST(QuadrupleTest, QuadruplesAnInt) { EXPECT_EQ(Quadruple(2), 8); }

constexpr int kOwnScales[]{3, 4};  // house: beside

INSTANTIATE_TEST_SUITE_P(Own, ScaleTest, ::testing::ValuesIn(kOwnScales));

/*!
 * Test that the table of a parameterized suite of one test may not stand above
 * it either.
 */
TEST_P(ScaleTest, StaysPositive) { EXPECT_TRUE(GetParam() > 0); }

using Count = int;  // house: beside
typedef int Total;  // house: beside
using ::testing::Test;  // house: beside
using namespace ::testing;  // house: beside
namespace gt = ::testing;  // house: beside

struct Pair {  // house: beside
  int first;
};

void PrintTo(Pair const& pair, int* out) {  // house: beside
  *out = pair.first;
}

/*!
 * Test that aliases and a printer, which name or print what is declared
 * elsewhere, may not stand beside the tests.
 */
TEST(AliasTest, CountsAndTotals) {
  int out{0};
  PrintTo(Pair{Count{1} + Total{1}}, &out);
  EXPECT_EQ(out, 2);
}

}  // namespace
}  // namespace demo
