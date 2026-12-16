// The cases of comment_case.py that pass: no comment starts with a word of
// prose in lower case. A comment of more than one line goes on in lower case,
// as here. Each case stands apart, so that it is a comment's first line.

#include <stdint.h>

namespace demo {

int ok{0};     // A comment behind code, and the line below it, in its column,
               // goes on with it.

int count_{0};  // count_ is a name of the code as written.

// digitalWrite() is one too.

// kMask as well.

// Bit::Read as well.

// x2 as well.

// x is a letter alone, which names a variable.

// `index` stands in backticks, as a name that reads as a word.

// true is a word of C++.

// constexpr too.

// bool too.

// e.g. holds a point.

// https://example.com is no word either.

// non-zero has a hyphen.

// NOLINTNEXTLINE(readability-magic-numbers): a directive

// clang-format off

// clang-format on

// cppcheck-suppress unusedFunction

// 3 is no letter.

// "a quote" neither.

void Unused(int /* count */, int /*other*/);

char const* const kText{"// not a comment, as it lies in a string"};
char const* const kBlock{"/* nor this */"};
char const* const kRaw{R"(// nor a raw string's ")"};
char const kQuote{'"'};
uint32_t const kMask{0xFF'FF};  // The mask of the low half, which
                                // goes on here.

/*!
 * \brief A block that starts so.
 * \param value A parameter whose text starts so.
 * \return `true` in backticks, and \c true as Doxygen writes it.
 */
bool Check(int value);

/*! \cond */
/*! \endcond */

#define DEMO_LATER 0
#if DEMO_LATER
#error don't build this: a quote in an error opens nothing
#endif

extern "C" {
}  // extern "C"

struct Pedantic {
};  // namespace demo, as cpplint asks behind a brace and a semicolon too

}  // namespace demo
