minor

A comment on the implementation of three `//` lines or more fails `make lint`: documentation.md
writes it as a block `/* ... */`, which nothing checked, so that runs of `//` lines piled up.

- **`tools/lib/lint/doc_form.py`**, run by `tools/lint.sh`, reports a run of three `//` lines
  or more, each on a line of its own, one below the other in one column. A line a tool reads
  ends a run, as `// clang-format off` or a case's `// Expected: ...`; the licence at the top of
  a file and an empty `//` at either end do not count. The reason of a suppression passes: a run
  that a line with a `// NOLINT` or a `// NOLINTBEGIN` follows, or that ends in a
  `// NOLINTNEXTLINE`.
- **documentation.md** names what stays `//` lines: what a tool reads, and the reason of a
  suppression.
- **On the update:** rewrite each run `make lint` reports, by hand, as a block: `/*` on a line of
  its own, ` * ` in place of each `// ` and ` *` in place of an empty `//`, and ` */` on a line of
  its own. Where a file's comment follows the licence after an empty `//`, a blank line parts
  them instead.
