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
 * \tparam T The type, after the name of the parameter
 * \param value The value
 * \param[in] other The same with its direction
 * \pre The precondition
 * \return The result
 * \note The note
 * \warning The warning
 * \stddiff The difference to the standard
 */
template <typename T>
int Compute(T value, int other);

int first{0};  // A comment behind code
// And one of its own below it, in another column, which is a comment of its own

//! Don't: an apostrophe is a letter of the word

//!< A member comment as Doxygen writes it

int member{0}; /*!< The member as a block */

int other{0}; /**< The member as Javadoc's block */

int reset{0};
void Reset() { reset = 0; /* Reset */ }

// Each literal below, read wrong, would hide the comment behind it.
uint32_t const kCount{1'000};  // The count
uint32_t const kHex{0xFF'FF};  // The mask
char const* const kQuoted{R"(a "b)"};  // The raw string
char const kChar{u8'a'};  // The character

#if 0
#error don't build this  // The reason, a comment behind an error
#warning nor this  // The reason, behind a warning
#endif

#if 0
x = '}
// Namespace is prose here: an open quote above ends at its line, and no brace
// stands before this comment
#endif
