minor

Every comment of a C++ source starts with a capital letter, unless with a name of the code, and
`make lint` fails on one that starts with a word of prose in lower case; `make fmt` makes it a
capital. `make lint` also fails on a Doxygen comment in another form than documentation.md's
two, as `///`, which nothing checked.

- **documentation.md:** the rule, for a `//` line, a block and a comment behind code, and for
  the text after each command of a Doxygen block, `\brief`, `\param` and the others. A comment
  may start in lower case with a name of the code as written (`count_`, `digitalWrite()`, `x`),
  a word in backticks, a word of C++ such as `true`, a directive to a tool
  (`// clang-format off`), an unused parameter's name in a block, and `// namespace demo` behind
  its closing brace.
- **`tools/lib/lint/comment_case.py`**, run by `tools/lint.sh`, reports such a comment, and with
  `--fix` capitalizes it. A comment that goes on over several `//` lines is read from its
  first.
- **`tools/lib/lint/doc_form.py`**, run by `tools/lint.sh`, reports a Doxygen comment in another
  form than documentation.md's two, `/*! ... */` and `/*!< ... */`: a `///`, `//!` or `/**`
  comment, a block whose `/*!` or `*/` is not on a line of its own, as a brief wrapped to a
  second line, a line of a block without its `*`, a `/*!` behind code or a `/*!<` on a line of
  its own, which Doxygen gives to another declaration, a command written with `@`. Doxygen read
  them all, and nothing checked their form. A line of slashes and a banner of stars, which
  Doxygen does not read, pass.
- **On the update:** run `make fmt`, then read what it changed: a name of a tool or of the code
  that reads as a word, as `simavr` or `index`, became `Simavr` or `Index`; put it in backticks
  instead. Then rewrite each Doxygen comment `make lint` reports, by hand.
