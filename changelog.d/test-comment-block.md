minor

Every test has a comment of one form, a Doxygen block whose first line starts with "Test that",
and `make tidy` fails on a test whose comment is not in that form.

- **testing.md TS-38:** `/*!` and ` */` each on a line of its own, and a first line
  ` * Test that ...` that says the case, why that case and what the test expects; where the test
  takes more than one step, a line ` *` and the steps, one `- ` line each. A `//` comment or a
  block without the `!` no longer passes: the form was the writer's choice, by length, so that a
  file mixed `//` lines and blocks, sentences and fragments. Doxygen still reads no file of
  `test/`.
- **`house-test-file`** reports a test whose comment is not in that form, beside one without a
  comment, in the folders of the three levels.
- **On the update:** rewrite the comment above each test of `test/unit/`, `test/multi_unit/` and
  `test/component/`; `make tidy` lists those left. The tests of the skeleton, `clamp_test.cpp`,
  `attributes_test.cpp`, `BitTest.cpp` and `BlinkerTest.cpp`, show the form.
