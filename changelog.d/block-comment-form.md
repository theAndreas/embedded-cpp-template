minor

A block on the implementation, `/* ... */`, of more than one line takes the form of a Doxygen
block: `/*` and ` */` each on a line of their own, a ` * ` at the start of each line between.
`make lint` fails on one in another form, which nothing checked, so that a file mixed both.

- **documentation.md:** a block on the implementation is written as a Doxygen block, but its
  `!`. A block of one line, `/* count */`, and a banner of stars keep their form.
- **`tools/lib/lint/doc_form.py`**, run by `tools/lint.sh`, reports such a block whose `/*` or
  `*/` is not on a line of its own, a line of it without its `*` and a `*` before its end, as it
  does in a Doxygen block.
- **On the update:** rewrite each block `make lint` reports, by hand: move the text from the
  line of `/*` to the next, `*/` to a line of its own, and give each line its ` * `. A banner
  of other characters than stars, `/*=====`, is reported as well.
