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
