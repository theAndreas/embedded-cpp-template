minor

Every comment of a C++ source starts with a capital letter, unless with a name of the code, and
`make lint` fails on one that starts with a word of prose in lower case; `make fmt` makes it a
capital.

- **documentation.md:** the rule, for a `//` line, a block and a comment behind code, and for
  the text after each command of a Doxygen block, `\brief`, `\param` and the others. A comment
  may start in lower case with a name of the code as written (`count_`, `digitalWrite()`, `x`),
  a word in backticks, a word of C++ such as `true`, a directive to a tool
  (`// clang-format off`), an unused parameter's name in a block, and `// namespace demo` behind
  its closing brace.
- **`tools/lib/lint/comment_case.py`**, run by `tools/lint.sh`, reports such a comment, and with
  `--fix` capitalizes it. A comment that goes on over several `//` lines is read from its
  first.
- **On the update:** run `make fmt`, then read what it changed: a name of a tool or of the code
  that reads as a word, as `simavr` or `index`, became `Simavr` or `Index`; put it in backticks
  instead.
