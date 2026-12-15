minor

`make sanitize` runs each test program of `add_host_tests()` as a whole rather than each of its
tests in a process of its own, and CI runs the tests, the sanitizers and the coverage side by side.

- **The sanitizers without a process per test:** each process registers every test of its program
  before it runs its one, which under the sanitizers took nearly all of the time: of MaxMatrix's
  1500 seconds, where the same tests as a whole, in a random order and twice, took 54. The single
  tests carry the label `single` beside their level, and the presets `sanitize` and `ci-sanitize`
  leave it out. Every test still runs; but the first finding ends the run of its program, so a
  second one shows after the first is fixed. Every other preset runs the tests one by one as before,
  and a test a project registers itself, without the label, runs under the sanitizers as before.
- **Three jobs in `ci.yml`** in place of one: "Host tests", "Host tests under ASan and UBSan" and
  "Coverage".

On the update: a repository whose branch protection asks for the check "Host tests" adds the two new
ones. A project that lists the labels of CTest itself, as in a filter of its own, finds `single` there.
