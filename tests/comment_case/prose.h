// the cases of comment_case.py that it reports: a word of prose in lower case,
// here on the first line of a comment of two.

int count_{0};  // the number of calls, behind code

/* a block of one line */

/*
 * a block of three lines, its text on the line after the opening
 */

/*
 *
 * a block whose first line is left empty
 */

/*! \brief the brief of a Doxygen block. */

/*!
 * \brief A brief that starts so.
 * \param value the value, after the name of the parameter
 * \param[in] other the same with its direction
 * \return the result
 */
int Compute(int value, int other);

int first{0};  // a comment behind code
// and one of its own below it, in another column, which is a comment of its own

//! don't: an apostrophe is a letter of the word

//!< a member comment as Doxygen writes it
