// The cases of house-test-file: a test without its comment on the line above.
// A line that the check reports ends in a comment `house: comment`; any other
// line must not be reported.

#include <gtest/gtest.h>

namespace {

TEST(CommentTest, HasNone) { EXPECT_TRUE(true); }  // house: comment

// A comment with a blank line after it is not the test's.

TEST(CommentTest, HasABlankLineBetween) {  // house: comment
  EXPECT_TRUE(true);
}
TEST(CommentTest, FollowsTheTestBefore) {  // house: comment
  EXPECT_TRUE(true);
}

int const kValue{0}; /* A comment behind code is not the test's. */  // house: beside
TEST(CommentTest, FollowsCodeWithACommentBehindIt) {  // house: comment
  EXPECT_TRUE(kValue == 0);
}

// NOLINTNEXTLINE(readability-magic-numbers): a directive is no comment either
TEST(CommentTest, HasADirectiveAlone) {  // house: comment
  EXPECT_TRUE(true);
}

// The test that has one.
TEST(CommentTest, HasOne) { EXPECT_TRUE(true); }

}  // namespace
