// Not reported by house-test-file: a test file outside the folders of the
// levels, test/unit/, test/multi_unit/ and test/component/, as one of a project
// not yet moved into them.

#include <gtest/gtest.h>

namespace {

int Twice(int value) { return value * 2; }

TEST(Twice, Doubles_A_Value) { EXPECT_EQ(Twice(2), 4); }

}  // namespace
