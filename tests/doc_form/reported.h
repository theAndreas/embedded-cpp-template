// The cases of doc_form.py that it reports: each line with the mark of
// tests/doc_form.py is reported, and no other line.

/// A comment of three slashes.  <- reported
int first{0};

//! A comment of Qt's.  <- reported
int second{0};

int third{0};  //!< A member comment of Qt's.  <- reported

/** Javadoc's block.  <- reported
 */
int Fourth();

int fifth{0}; /**< Javadoc's member block. */  // <- reported

/*! \brief A brief on the line of the opening,  <- reported
 *         wrapped to a second line. */  // <- reported, the end behind its text
int Sixth();

/*!
 * \brief A block whose end stands behind its text. */  // <- reported
int Seventh();

/*!
 * \brief A block with a line that lacks its star.
   which is this line.  <- reported
 */
int Eighth();

int ninth{0}; /*!< A member comment over  <- reported
                   two lines. */

/*!
 * @brief A command written with an at sign.  <- reported
 */
int Tenth();

/*!
 * \brief A block whose end has a star too many.
 * */  // <- reported
int StrayStar();

/*!
 *@brief A command with no space before its at sign.  <- reported
 */
int Eleventh();

/*!@brief A one-line block with it. */  // <- reported
int Twelfth();

int thirteenth{0}; /*! \brief A block behind code, given to what follows. */  // <- reported
int fourteenth{0};

/*!< A member comment on a line of its own, given to what stands before.  <- reported */

//!TODO A marker that Doxygen reads as well.  <- reported

int fifteenth{0};  ///< A member comment of three slashes.  <- reported

/* A plain block with its text on the line of the opening,  <- reported
 * and its end behind its text. */  // <- reported

/*
 * A plain block with a line that lacks its star,
   which is this line.  <- reported
 */

/*
 * A plain block whose end has a star too many.
 * */  // <- reported

int sixteenth{0}; /* A plain block behind code,  <- reported
                     over two lines. */  // <- reported

// A comment on the implementation of three lines,  <- reported
// which documentation.md writes as a block, as
// it does one of more than one paragraph.

// A first paragraph.  <- reported
//
// A second one.

void Function() {
  // A comment inside a function, indented,  <- reported
  // of three lines, which a line of code
  // ends.
  static_cast<void>(0);
}

// A run that a tool's line ends counts the lines before it.  <- reported
// The line of the tool,
// as clang-format's, is after them.
// clang-format off

// NOLINTEND(readability-magic-numbers)
// A run after the end of a range, which ends it rather than  <- reported
// making the lines after it a reason, of three lines that a
// suppression does not follow.

// A run of three lines that names NOLINT in its prose only, which makes  <- reported
// it no reason of a suppression, as no suppression is in it or below
// it.

// Copyright notices below the top of a file, which are no licence,  <- reported
// count as any other lines do, so that these three lines are
// reported.

// A run of three lines whose last line starts with a word of a  <- reported
// suppression is no reason of one, as the word stands in its prose:
// NOLINTNEXTLINE is no suppression without its parenthesis.

// NOLINTBEGIN(readability-magic-numbers)
int const kInRange{42};
// A run that the end of a range follows, which suppresses nothing,  <- reported
// so that the run is the reason of no suppression and is reported as
// any other.
// NOLINTEND(readability-magic-numbers)

// cppcheck-suppress-begin unusedFunction
void UnusedRange();
// A run that the end of a range of cppcheck follows, which suppresses  <- reported
// nothing, so that the run is the reason of no suppression and is
// reported as any other.
// cppcheck-suppress-end unusedFunction

// NOLINTNEXTLINE(readability-magic-numbers)  <- reported
// A suppression of the line below, as the first line of a run, makes it
// no reason: it suppresses a line of the comment, and what follows the
// run has none.
int const kAfterRun{42};

// A run that a string with the text of a suppression follows, which is  <- reported
// no comment, so that the run is the reason of nothing and is reported
// as any other.
char const* const kSuppressionText{"// NOLINT(readability-magic-numbers)"};

// Two lines of a comment before a comment of Qt's,
// which is no part of the run but reported for its own form:
//! The comment of Qt's.  <- reported
