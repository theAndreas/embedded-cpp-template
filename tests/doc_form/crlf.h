// A file whose lines end in CR LF.

/*! \brief The text on the line of the opening,  <- reported
 *         wrapped. */  // <- reported
int First();

/*!
   a line without its star.  <- reported
 */
int Second();

/* A plain block with the text on the line of the opening.  <- reported
 */

/*
 * A plain block of its own form.
 */

/*!
 * \brief A block of its own form.
 */
int Third();
