patch

The reason of a suppression of cppcheck passes the check of v0.37.0 on runs of `//` lines, as the
reason of a `NOLINT` does: a run above a `// cppcheck-suppress` stays `//` lines.

- **`tools/lib/lint/doc_form.py`** takes a run that a line with a `// cppcheck-suppress` follows,
  on a line of its own, behind code or opening a range, as the reason of the suppression; not one
  above a `// cppcheck-suppress-end`, which suppresses nothing.
- **documentation.md** names it among the reasons of a suppression, and that `tools/cppcheck.sh`
  puts it on the line above.
