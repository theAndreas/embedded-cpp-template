// The cases of comment_case.py that pass: no comment starts with a word of
// prose in lower case. A comment of more than one line goes on in lower case,
// as here.

#include <stdint.h>

namespace demo {

int ok{0};     // A comment behind code, and the line below it, in its column,
               // goes on with it.
int count_{0};  // count_ is a name of the code as written.

// digitalWrite() is one too, and so are kMask, Bit::Read, x2 and std::array.
// kMask
// `index` stands in backticks, as a name that reads as a word.
// true and constexpr are words of C++.
// e.g. holds a point.
// https://example.com is no word either.
// NOLINTNEXTLINE(readability-magic-numbers): a directive
// clang-format off
// cppcheck-suppress unusedFunction
// 3 is no letter.
// "a quote" neither.

void Unused(int /* count */, int /*other*/);

char const* const kText{"// not a comment, as it lies in a string"};
char const* const kBlock{"/* nor this */"};
char const* const kRaw{R"(// nor a raw string's ")"};
char const kQuote{'"'};
uint32_t const kLarge{1'000};  // A separator of digits opens no character.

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

}  // namespace demo
