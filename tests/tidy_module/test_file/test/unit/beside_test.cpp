// The cases of house-test-file: a declaration beside the tests. A line that
// the check reports ends in a comment `house: beside`; any other line must not
// be reported.

#include <gtest/gtest.h>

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

}  // namespace
}  // namespace demo
