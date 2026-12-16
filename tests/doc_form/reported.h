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
