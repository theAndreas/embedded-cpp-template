// The cases of comment_case.py that it reports: a word of prose in lower case,
// here on the first line of a comment of two.

int count_{0};  // The number of calls, behind code

/* A block of one line */

/*
 * A block of three lines, its text on the line after the opening
 */

/*
 *
 * A block whose first line is left empty
 */

/*! \brief The brief of a Doxygen block. */

/*!
 * \brief A brief that starts so.
 * \param value The value, after the name of the parameter
 * \param[in] other The same with its direction
 * \return The result
 */
int Compute(int value, int other);

int first{0};  // A comment behind code
// And one of its own below it, in another column, which is a comment of its own

//! Don't: an apostrophe is a letter of the word

//!< A member comment as Doxygen writes it
