// The cases of doc_form.py that pass: the forms of documentation.md, and what
// is no comment in a form of its own.

#include <stdint.h>

/*!
 * \brief A block of its own form.
 *
 * Its details, with an address, someone@example.com, that is no command.
 *
 * \param value The value.
 */
int Compute(int value);

/*! \brief A block of one line. */
int Width();

struct Point {
  uint8_t x; /*!< A member behind its declaration. */
};

/*
 * A plain block, which Doxygen does not read, in the form of a Doxygen block
 * but its "!".
 */

/* A plain block of one line. */

int Sum(int first, int /* second */);

// A plain comment, with /// and /** inside it.

char const* const kText{"/// not a comment, as it lies in a string"};

/**/

////////////////////////////////////////////////////////////////////////////////
//////// A line of slashes, which Doxygen does not read

/*******************************************************************************
 * A banner of stars, which Doxygen does not read either.
 ******************************************************************************/

/****/

void Body() {
  /*!
   * \brief A block inside a function, indented.
   */
  int local{0};
  /*
   * A plain block inside a function, indented.
   */
  static_cast<void>(local);
}

/*! \cond DEMO_INTERNAL */
/*! \endcond */

/*!
 * \brief A block with an example, in which Doxygen reads no command.
 *
 * \code{.py}
 * @property
 * /// a comment of the example
 * \endcode
 *
 * \verbatim
 * @todo as written
 * \endverbatim
 */
int WithExample();

char const* const kRaw{R"(/** /// @brief)"};

char const* const kPlain{"/* not a block, as it lies in a string"};

char const* const kRawBlock{R"(/* a block in a raw string,
over two lines */)"};

// A comment of two lines, which stays a run of // lines:
// documentation.md writes a block from three lines on.

// Two runs, each of two lines, that a blank line parts:
// each counts alone.

// The same for two runs in two columns,
// one below the other.
  // The second, indented, is the comment of
  // a line in another column.

// The reason of a suppression, which coding-style.md S-1 puts on the line
// above it, stays // lines, so that a Doxygen block can stand above it as
// well, as documentation.md has only a NOLINTNEXTLINE between them.
// NOLINTNEXTLINE(readability-magic-numbers)
int const kSuppressed{42};

// A comment of two lines before a tool's line,
// which ends it rather than counting in it.
// clang-format off
// clang-format on

int const kBehind{0};  // Comments behind code,
int const kOne{1};     // one on each line, as a table
int const kTwo{2};     // explains its rows, are no run.

namespace demo {
}  // namespace demo

// The reason of a suppression behind code, which coding-style.md S-1 puts on
// the line above it, stays // lines as well, as does the reason above the
// first line of a range.
void Declared();  // NOLINT(readability-redundant-declaration)

// The reason of the suppression of a range, three lines long, which
// coding-style.md S-2 allows around one entity, stays // lines, as the
// line that opens the range is the line it is for.
// NOLINTBEGIN(readability-magic-numbers)
int const kRange{42};
// NOLINTEND(readability-magic-numbers)

int const kWrapped{0};  // A comment behind code that goes on
                        // in its column on the lines below,
                        // as comment_case.py reads it, is
                        // one comment, no run.

// Two lines before a line of slashes,
// which is no part of the run.
////////////////////////////////////////////////////////////////////////////////

// Two lines before cppcheck's line,
// which ends the run.
// cppcheck-suppress unusedFunction

// The reason of a suppression of cppcheck, which tools/cppcheck.sh puts on
// the line above it as well, stays // lines, whether the suppression
// stands on a line of its own, behind code or opens a range.
// cppcheck-suppress unusedFunction
void Unused();
// A reason of three lines above a suppression of cppcheck behind code,
// which suppresses a finding on its own line, as a NOLINT does there.
// The run is its reason.
void Unused(int);  // cppcheck-suppress unusedFunction
// The reason of the suppression of a range of cppcheck, three lines long,
// which stays // lines, as the line that opens the range is the line it
// is for.
// cppcheck-suppress-begin unusedFunction
void UnusedToo();
// cppcheck-suppress-end unusedFunction

// Two lines before a pragma of include-what-you-use,
// which ends the run.
// IWYU pragma: keep

// clang-format off
// clang-format on
// Two lines after the line of a tool that turns it on again,
// which ends no run and counts in none.

void Spaced() {
  //
  // Two lines after an empty one, which counts at neither end of a run,
  // below the top of a file as well.
}
