// What the tests of clean_test.cpp share, as test/support/ holds it: a fixture
// and a helper, which a test file may use but not declare.

#ifndef TESTS_TIDY_MODULE_TEST_FILE_TEST_UNIT_SUPPORT_H_
#define TESTS_TIDY_MODULE_TEST_FILE_TEST_UNIT_SUPPORT_H_

#include <gtest/gtest.h>

namespace demo {

inline int Twice(int value) { return value * 2; }

class CounterTest : public ::testing::Test {
 protected:
  int count_{0};
};

class ScaleTest : public ::testing::TestWithParam<int> {};

template <typename T>
class WidthTest : public ::testing::Test {};

template <typename T>
class SizeTest : public ::testing::Test {};

}  // namespace demo

#endif  // TESTS_TIDY_MODULE_TEST_FILE_TEST_UNIT_SUPPORT_H_
