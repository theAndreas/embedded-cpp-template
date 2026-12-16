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
 * \tparam T the type, after the name of the parameter
 * \param value the value
 * \param[in] other the same with its direction
 * \pre the precondition
 * \return the result
 * \note the note
 * \warning the warning
 * \stddiff the difference to the standard
 */
template <typename T>
int Compute(T value, int other);

int first{0};  // a comment behind code
// and one of its own below it, in another column, which is a comment of its own

//! don't: an apostrophe is a letter of the word

//!< a member comment as Doxygen writes it

int member{0}; /*!< the member as a block */

int other{0}; /**< the member as Javadoc's block */

int reset{0};
void Reset() { reset = 0; /* reset */ }

// Each literal below, read wrong, would hide the comment behind it.
uint32_t const kCount{1'000};  // the count
uint32_t const kHex{0xFF'FF};  // the mask
char const* const kQuoted{R"(a "b)"};  // the raw string
char const kChar{u8'a'};  // the character

#if 0
#error don't build this  // the reason, a comment behind an error
#warning nor this  // the reason, behind a warning
#endif

#if 0
x = '}
// namespace is prose here: an open quote above ends at its line, and no brace
// stands before this comment
#endif
