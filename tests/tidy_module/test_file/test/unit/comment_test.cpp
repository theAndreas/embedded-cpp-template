// The cases of house-test-file: a test without its block above it, or with one
// not in the form of testing.md TS-38. A line that the check reports ends in a
// comment `house: comment` where there is none, `house: form` where it is not
// in the form; any other line must not be reported.

#include "support.h"

namespace demo {
namespace {

TEST(CommentTest, HasNone) { EXPECT_TRUE(true); }  // house: comment

// A comment with a blank line after it is not the test's.

TEST(CommentTest, HasABlankLineBetween) {  // house: comment
  EXPECT_TRUE(true);
}
TEST(CommentTest, FollowsTheTestBefore) {  // house: comment
  EXPECT_TRUE(true);
}

INSTANTIATE_TEST_SUITE_P(Code, ScaleTest, ::testing::Values<int>{}); /* Code */
TEST(CommentTest, FollowsCodeWithACommentBehindIt) {  // house: comment
  EXPECT_TRUE(true);
}

// NOLINTNEXTLINE(readability-magic-numbers): a directive is no comment either
TEST(CommentTest, HasADirectiveAlone) {  // house: comment
  EXPECT_TRUE(true);
}

// Test that a comment of // lines is not the block.
TEST(CommentTest, HasALineComment) { EXPECT_TRUE(true); }  // house: form

/*
 * Test that a block without the ! is not the block.
 */
TEST(CommentTest, HasAPlainBlock) { EXPECT_TRUE(true); }  // house: form

/*!
 * A block whose first line does not start so.
 */
TEST(CommentTest, StartsOtherwise) { EXPECT_TRUE(true); }  // house: form

/*!
 *
 * Test that a first line left empty is not the first line.
 */
TEST(CommentTest, StartsWithAnEmptyLine) {  // house: form
  EXPECT_TRUE(true);
}

/*!
 */
TEST(CommentTest, HasAnEmptyBlock) { EXPECT_TRUE(true); }  // house: form

/*! Test that a block of one line is not the block. */
TEST(CommentTest, HasABlockOfOneLine) { EXPECT_TRUE(true); }  // house: form

/*! Test that the first line beside the opening is not the first line.
 */
TEST(CommentTest, StartsBesideTheOpening) {  // house: form
  EXPECT_TRUE(true);
}

/*!
 * Test that a block whose end stands behind its text is not the block. */
TEST(CommentTest, EndsBehindItsText) { EXPECT_TRUE(true); }  // house: form

/** Test that a block of Javadoc's is not the block.
 */
TEST(CommentTest, HasAJavadocBlock) { EXPECT_TRUE(true); }  // house: form

/*!
 * Test thatched words are not the start.
 */
TEST(CommentTest, StartsWithALongerWord) { EXPECT_TRUE(true); }  // house: form

/*!
 * Test that steps right below the sentence are not the block.
 * - A step without the line of the star alone above it.
 */
TEST(CommentTest, HasItsStepsRightBelow) { EXPECT_TRUE(true); }  // house: form

/*!
 * Test that a block with a clang-format switch below it is the test's.
 */
// clang-format off
TEST(CommentTest, HasOneAboveAFormatSwitch) { EXPECT_TRUE(true); }
// clang-format on

/*!
 * Test that a block with a NOLINTNEXTLINE below it is the test's.
 */
// NOLINTNEXTLINE(readability-magic-numbers): the reason
TEST(CommentTest, HasOneAboveADirective) { EXPECT_TRUE(true); }

/*!
 * Test that the test that has one passes.
 */
TEST(CommentTest, HasOne) { EXPECT_TRUE(true); }

}  // namespace
}  // namespace demo
