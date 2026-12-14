// Not reported by house-test-file: a file whose name ends neither in Test.cpp
// nor in _test.cpp, as a fuzzer or a source of test/support/, may declare what
// it likes, and its tests need no comment.

#include <gtest/gtest.h>

namespace {

int Twice(int value) { return value * 2; }

TEST(Twice, Doubles_A_Value) { EXPECT_EQ(Twice(2), 4); }

}  // namespace
