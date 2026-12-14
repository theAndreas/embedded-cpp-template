minor

The tests on the host lie at three levels, each test file holds its tests alone, and each test
says in a comment what it shows. A project moves its tests by hand: `copier update` leaves
`test/` and `CMakeLists.txt` to the project.

- **Three levels** (testing.md TS-33 to TS-35): `test/unit/`, mirroring `src/`, one unit through
  its API; `test/multi_unit/`, several units together; `test/component/`, a use case as a user
  of the code sees it. Each level is a program of its own, labelled in CTest; `make unit` runs
  the unit tests alone, in seconds. A test file in no level fails the configuration, as no
  program would build it. Coverage counts the unit tests alone (TS-4).
- **A test file holds only tests** (TS-36, TS-37): its fixture and helpers lie in a header of
  `test/support/fixtures/`, at the test file's path, `fixtures/unit/Text/MaxMatrixTextFixture.h`
  for `unit/Text/MaxMatrixTextTest.cpp`; what several files share, a fake, the printers of the
  types, in `test/support/` as well, whose sources go into every test program. A fake has a test
  of its own.
- **A comment above each test** (TS-38) says what its name cannot: the case and why that case;
  three lines or more are a block that lists the steps.
- **The new check `house-test-file`** reports, in the folders of the levels, a declaration
  beside the tests, a test without its comment, and a name against TS-7.
- **Each test program also runs as a whole**, shuffled and twice, which finds a test that passes
  only after another (TS-17).
- **Further rules**: the order of the tests in a file (TS-39), the values of a case in the test
  rather than its fixture (TS-40), the real thing before a fake and state before calls (TS-41),
  a template tested with each kind of type its contract allows (TS-42), and `PrintTo()` for the
  types a test compares (TS-43).

On the update, `make tidy` and the other checks pass as before: the new check reads only the
folders of the levels, and the coverage counts every test until there are labels. To move:

1. Move each test file below `test/unit/`, or `test/multi_unit/` and `test/component/` where it
   shows more than one unit; its fixture and helpers into `test/support/fixtures/`, a simulator
   or fake that several test files use into `test/support/`. The mock of the core stays in `test/mock/`.
2. In the same change, in `CMakeLists.txt`, replace the test program of `add_variant()` by
   `add_host_tests(VARIANT ${name} LIBRARY <namespace>_${name} FEATURE <the standard>)` and remove
   the glob of the test sources, as the template's `CMakeLists.txt` now has it: it fails on a test
   file in no level, and `make unit` needs the target it adds.
3. `make tidy` then names each declaration beside the tests and each test without its comment.
   A project with rules of its own numbered from TS-33 renumbers them.
