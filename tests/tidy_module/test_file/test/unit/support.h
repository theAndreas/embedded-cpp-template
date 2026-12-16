// What the tests of the cases share, as test/support/ holds it: the fixtures,
// a helper, a table of cases and the aliases, which a test file may use but not
// declare.

#ifndef TESTS_TIDY_MODULE_TEST_FILE_TEST_UNIT_SUPPORT_H_
#define TESTS_TIDY_MODULE_TEST_FILE_TEST_UNIT_SUPPORT_H_

#include <gtest/gtest.h>

namespace demo {

inline int Twice(int value) { return value * 2; }

class CounterTest : public ::testing::Test {
 protected:
  int count_{0};
};

// The suite of the death tests of CounterTest, as TS-7 names it.
typedef CounterTest CounterDeathTest;

class ScaleTest : public ::testing::TestWithParam<int> {};

// The scales the instances of ScaleTest take.
constexpr int kScales[]{1, 2};

template <typename T>
class WidthTest : public ::testing::Test {};

// The types WidthTest is instantiated for.
using WidthTypes = ::testing::Types<unsigned char, signed char, unsigned>;

template <typename T>
class SizeTest : public ::testing::Test {};

}  // namespace demo

#endif  // TESTS_TIDY_MODULE_TEST_FILE_TEST_UNIT_SUPPORT_H_
