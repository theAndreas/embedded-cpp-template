minor

A test file holds its tests and nothing else, without the exception for what one test alone
uses: `make tidy` fails on every declaration beside the tests that no macro of GoogleTest makes.
Whether a test's body could have held a helper was a question no check answered, so that the
helpers of one file lay in two places.

- **testing.md TS-36:** the fixture, the helpers, the constants, the table of cases of a
  parameterized suite, a type alias, a `using` and a `PrintTo()` lie in the test file's header of
  `test/support/fixtures/`. Beside the tests stand only `TEST` and its kin and the macros of a
  suite, its instances and its list of types.
- **testing.md TS-40:** the table of cases of a parameterized suite is its fixture's.
- **`house-test-file`** reports such a declaration whatever test uses it; it no longer follows
  where each declaration is used.
- **On the update:** move each declaration `make tidy` reports into the test file's fixture
  header, a function there `inline`, and include the header where it is not yet.
