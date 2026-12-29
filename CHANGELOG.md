# Changes

What changed in each version of the template, and what a project has to do when `copier update`
brings it. What the next version brings is in `changelog.d/`, an entry for each change, until its
release gathers them here.

## v0.39.2

- **`ci.yml`:** the job of the host tests by clang may take 30 minutes, not 15, as those in C++20
  may.

On the update: a project that changed this limit itself may get a conflict there, and keeps the
higher value.

## v0.39.1

The CI of a large project is not cancelled any more while it still makes progress, and the tools
are at their newest releases, from the template's Dependabot and its workflow Pins. A patch
version: `uv.lock` changes, and `uv run` installs the new versions on its next call; the
Dockerfile changes, and the next build of the dev container installs them, while a project's CI
takes them on its next run.

- **`ci.yml`:** the jobs of the host tests in C++20 may take 30 minutes, not 15.
- **`static-analysis.yml`:** clang-tidy may take 60 minutes, not 20.
- **`tools/coverage.sh`** looks for the counts without a pipe into `grep -q`, whose exit code is
  subject to a race under `pipefail`, as shellcheck 0.12 reports (SC2337).
- **clang-format 23.1.8** in place of 23.1.5, and **clang-tidy 23.1.7** in place of 23.1.6.
- **shellcheck 0.12.0.1** in place of 0.11.0.1, **ruff 0.17.8** in place of 0.17.6, and
  **copier 9.19.2** in place of 9.19.1.
- **arduino-cli 1.6.1** in place of 1.6.0, **uv 0.14.0** in place of 0.13.13, and **grim 0.17.2**
  in place of 0.17.1.

On the update: a project that changed one of these limits itself may get a conflict there, and
keeps the higher value. shellcheck 0.12 may name a pipe into `grep -q` in a project's own scripts
as well: read the output into a variable first, and test that.

## v0.39.0

simavr runs a timer in CTC with ICR as its top, so that a sketch on such a timer sees its
interrupts in `make self-check`: AtmegaTimer's Timer1 to Timer5 count so. Ubuntu's simavr 1.6 and
simavr's own branch took OCRnA as the top there and never raised the interrupt at it.

- **simavr from its sources:** the dev container builds it by `.devcontainer/simavr.sh` at
  `ARG SIMAVR_COMMIT` of the `Dockerfile`, on a fork that carries the fix until simavr takes its
  pull request 620; CI builds the same through the action `simavr`, kept between runs.
- **`tools/self_check.sh`** reads the UART where this simavr writes it, on stdout.

On the update: rebuild the dev container (**Dev Containers: Rebuild Container**), as
`make self-check` reads the UART of the new simavr only. A project whose `ci.yml` the update merges
without a conflict needs nothing more; one that added packages to the step of the examples job
that installed `simavr` keeps them there and drops `simavr`.

## v0.38.2

The template checks every change against an update of a project, not only against a project made
anew.

- **`tests/update.sh`:** makes a project from the last release, with changes of its own in its own
  files, in the notes of `AGENTS.md` and at the end of the lists of `.clang-tidy`, takes it to the
  change with `copier update`, and fails on a conflict, a change of the project's lost, a file of
  the template otherwise than a project made now has it, or `make lint` or `make tests` failing.
  The workflow Template runs it for an Arduino library, a library of CMake alone and a firmware.

On the update: nothing to do for this change. A project that takes this version from one before
v0.33.0, with notes of its own in AGENTS.md, gets a conflict at the end of the comment above them,
which v0.33.0 lengthened, as the test shows: keep the template's comment and the notes below it.

## v0.38.1

The passes of `make tidy` that a pull request reads in CI are found again: since v0.37.0 a run
restored them under one key and saved them under another, in a project whose tests fetch a library
by FetchContent, so that every pull request read every file. In LedCube that took 9 to 12 minutes.

- **`static-analysis.yml`** computes the prefix of the key once, before `make tidy`, and leaves
  `build/` and `.pio/` out of it: after the build, the `.clang-tidy` that a fetched library lays
  into `build/` gave another prefix. Nothing to do on the update; the first run on main saves the
  passes that the pull requests after it read.

## v0.38.0

CI's host jobs keep ccache's cache between runs, and the tests as C++20 run by GCC and by clang in
a job each, side by side. In LedCube that job took the longest of all, 8.6 minutes, its two halves
one after the other.

- **ccache in CI:** the host builds went through ccache in the dev container only; a runner had it
  not installed, and every run compiled every test again. The jobs of the tests, of clang and of
  C++20 install it now and keep its cache, one for each job, through the new actions
  `.github/actions/ccache`, which restores it, and `ccache-save`, which shows the job's hits and
  saves it, after failed tests as well; so a run compiles what changed since the last one.
- **`make cxx20-gcc` and `make cxx20-clang`** run each half of `make cxx20` alone, which still runs
  both. The job "Host tests in C++20" is now two, "Host tests in C++20 by GCC" and "... by clang".

On the update: nothing to do, unless a ruleset of the repository requires the check "Host tests in
C++20" to pass. It then waits for a job that no longer runs: require the two new ones in its place.

## v0.37.2

The .zip of a release holds `docs/` as well, so that what the README links there is in it too.

- **`release.yml`** packs `docs/` beside the README, the sources and the examples, where a
  project has one. Nothing to do on the update.

## v0.37.1

The dev container's README is a page of the reference of its own, as the Doxyfile meant it to be.

The reason of a suppression of cppcheck passes the check of v0.37.0 on runs of `//` lines, as the
reason of a `NOLINT` does: a run above a `// cppcheck-suppress` stays `//` lines.

- **Doxyfile:** `IMPLICIT_DIR_DOCS` is off. Doxygen took `.devcontainer/README.md` for the
  documentation of its folder, titled ".devcontainer Directory Reference" among the files, and a
  link to it ended there. A project that set it in `Doxyfile.project` can drop that line.
- **`tools/lib/lint/doc_form.py`** takes a run that a line with a `// cppcheck-suppress` follows,
  on a line of its own, behind code or opening a range, as the reason of the suppression; not one
  above a `// cppcheck-suppress-end`, which suppresses nothing.
- **documentation.md** names it among the reasons of a suppression, and that `tools/cppcheck.sh`
  puts it on the line above.

## v0.37.0

`make tidy` no longer passes a file from its cache after a change that only its directives, their
comments or its macros show, and it keeps the passes of a target's files as well; in CI a pull
request reads only the files its change reaches rather than every file again, which took the
longest of all jobs. In LedCube a second `make tidy` takes 13 s rather than 212 s.

A comment on the implementation of three `//` lines or more fails `make lint`: documentation.md
writes it as a block `/* ... */`, which nothing checked, so that runs of `//` lines piled up.

- **The key of a pass:** a `#define` added, or a NOLINT taken from the line of a `#define` or an
  `#include`, kept a pass from before, as preprocessing drops both, and so did a macro that a
  `__has_include` defines: the key now holds the bytes of the file and of every header it reads,
  as written, and every macro defined.
- **A target's files:** the database `clang_database.py` rewrites for clang is preprocessed by
  clang, as GCC's cross compiler refused its flags and so every file of the board was checked on
  every run.
- **`static-analysis.yml`:** a pull request restores the passes of the newest run; main and a
  release read every file, as the key is computed by the compiler of the database rather than by
  clang-tidy's own clang, and misses a header that only clang-tidy includes. Every run keeps the
  passes it reached, under a key whose prefix is the version of clang-tidy, the configurations and
  the checks of our own.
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
  them instead. The cache needs nothing: the first run on main fills it.

## v0.36.0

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

## v0.35.1

`.gitignore` ignores `__pycache__/`, which Python writes beside a script of `tools/` that another
imports, as `doc_form.py` imports `comment_case.py`: it showed as untracked after `make lint`, and
could be committed by mistake.

## v0.35.0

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

## v0.34.1

`.gitignore` ignores the skill `implementation-loop` that `grim install` writes for OpenCode, as
it did its agent and its rule already: `.opencode/` no longer shows as untracked in a dev
container where OpenCode is installed.

## v0.34.0

Comments read alike. Every comment of a C++ source starts with a capital letter, unless with a
name of the code: `make lint` fails on one that starts with a word of prose in lower case, and
`make fmt` makes it a capital. `make lint` also fails on a Doxygen comment in another form than
documentation.md's two, as `///`, which nothing checked. And every test has a comment of one
form, a Doxygen block whose first line starts with "Test that": `make tidy` fails on a test whose
comment is not in that form.

- **testing.md TS-38:** `/*!` and ` */` each on a line of its own, and a first line
  ` * Test that ...` that says the case, why that case and what the test expects; where the test
  takes more than one step, a line ` *` and the steps, one `- ` line each. A `//` comment or a
  block without the `!` no longer passes: the form was the writer's choice, by length, so that a
  file mixed `//` lines and blocks, sentences and fragments. Doxygen still reads no file of
  `test/`.
- **`house-test-file`** reports a test whose comment is not in that form, beside one without a
  comment, in the folders of the three levels.
- **documentation.md:** the capital, for a `//` line, a block and a comment behind code, and for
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
  instead. Rewrite each Doxygen comment `make lint` reports, and the comment above each test of
  `test/unit/`, `test/multi_unit/` and `test/component/`, by hand; `make tidy` lists the tests
  left. The tests of the skeleton, `clamp_test.cpp`, `attributes_test.cpp`, `BitTest.cpp` and
  `BlinkerTest.cpp`, show the form.

## v0.33.0

`make sanitize` runs each test program of `add_host_tests()` as a whole rather than each of its
tests in a process of its own, and CI runs the tests, the sanitizers and the coverage side by side.

The reviewer `fresh-reviewer` runs on Sonnet in Claude Code, and AGENTS.md says what of a
project's own notes belongs in it.

- **The sanitizers without a process per test:** each process registers every test of its program
  before it runs its one, which under the sanitizers took nearly all of the time: of MaxMatrix's
  1500 seconds, where the same tests as a whole, in a random order and twice, took 54. The presets
  `sanitize` and `ci-sanitize` leave out the single tests by their names,
  `<VARIANT>/<level>/<Suite>.<Test>`. Every test still runs; but the first finding ends the run of
  its program, so a second one shows after the first is fixed. Every other preset runs the tests one
  by one as before, and a test a project registers itself under another prefix runs under the
  sanitizers as before.
- **Three jobs in `ci.yml`** in place of one: "Host tests", "Host tests under ASan and UBSan" and
  "Coverage".
- **`grimoire.lock` pins `fresh-reviewer` 1.2.0:** it took the model of the session before, as a rule
  the most expensive one. For a change that needs a larger model, name it when starting the review.
- **The project's own notes short:** every session and every review loads AGENTS.md whole, so the
  comment above the notes asks for what most tasks need, the exceptions to a rule, and a table of
  which document to read when; longer notes lie in documents of `docs/`.

On the update: a repository whose branch protection asks for the check "Host tests" adds the two new
ones. A project that calls `gtest_discover_tests()` itself with a prefix that ends in a level, as
`default/unit/`, gives it another one, as `report/`: the sanitizers would leave its tests out.

Run `make setup` as well, which installs the reviewer. A project whose notes have grown long
moves them into `docs/`; the exceptions by their rule's id stay in AGENTS.md, as they count only
there.

## v0.32.0

A project's agents name no AI agent as author or helper: not in a commit, as a co-author trailer,
a "Generated with" line or the git identity, and not in a pull request, a review, an issue or a
release. AGENTS.md says so for every agent. `grimoire.toml` declares the rule
`no-ai-attribution`, which `make setup` installs for the clients that host rules, and its hook
`no-ai-attribution-guard`, which denies such a commit or write in Claude Code. grim arms the hook
only in a clone whose user consented: `make setup` asks in a terminal until the user agrees, or
`grim consent allow` and `make setup` again. `opencode.json` loads the rules grim writes for
OpenCode, and `.gitignore` leaves out `.claude/settings.local.json`, where grim registers the hook.

On the update: run `make setup`, and consent where you want the hook. A project with an
`opencode.json` of its own keeps its file where the update marks a conflict, and adds
`.opencode/rules/*.md` to its `instructions`.

`add_host_tests()` takes the option `NO_PRETTY_VALUES`, with which CTest names the case of a
parameterized test as the test does.

- **Cases by their names in CTest:** CMake puts the value of the parameter, as GoogleTest prints it,
  in place of the case's name, for a struct its bytes: `.../16-byte object <40-00 ...>` rather than
  `.../One`. The addresses its pointers hold are among them and may change with every build. With
  `NO_PRETTY_VALUES`, the option of `gtest_discover_tests()`, the names stay. A new project's
  `CMakeLists.txt` passes it, as testing.md TS-14 gives each case a name.

On the update: a project whose parameterized tests name their cases adds `NO_PRETTY_VALUES` to its
calls of `add_host_tests()`; without it nothing changes. One that handed it on through `PROPERTIES`
takes it out there.

## v0.31.2

`make tidy` reads the ESP32-S3's files again with the Arduino core 4.0. On the update: a project
that added `-mno-target-align` to the end of `GCC_ONLY_FLAGS` in
`tools/lib/build_systems/clang_database.py` as an exception of its own drops that line.

- **`-mno-target-align` is a flag of GCC alone:** the core 4.0 of pioarduino's
  platform-espressif32 61.04.00, on ESP-IDF 6.1, passes this Xtensa option of GCC, which tells
  the assembler not to align branch targets. clang stopped every translation unit at it as an
  unknown argument, so `make tidy` failed on every file of the ESP32. The database clang-tidy
  reads now leaves it out, as the other flags of code generation that clang does not know.

## v0.31.1

Two tools of the dev container at their newest releases a week old, from the template's workflow
Pins. A patch version: the Dockerfile changes, the next build of the dev container installs them,
and a project's CI, which reads their versions from the Dockerfile, takes them on its next run.

- **arduino-cli 1.6.0** in place of 1.5.1.
- **uv 0.13.13** in place of 0.12.0. Where uv needs a Python and finds none, it now downloads
  3.15 rather than 3.14; CI keeps 3.14, and the tools' environment asks for 3.12 or later.

## v0.31.0

What a test may keep beside it, what it fakes and how its files are named are each said once in
testing.md, and the words for what stands in for the real thing are defined. A project has
nothing to do on the update.

- **What one test alone uses stands right above it** (TS-36): a template or the table of cases of
  a parameterized suite of one test, which its body cannot hold, rather than in its fixture
  header, so that the test is read without a second file open (TS-40). What its body can hold
  stays in its body. `house-test-file` lets such a declaration pass when the file names it,
  outside the declaration itself, only up to the end of the body of the test right below it, or
  in a macro of that test's own suite before the next test. A declaration that another test uses
  as well, through an alias or a member too, one above another test than the one that uses it,
  and one that nothing uses are reported as before; an overloaded operator and a `PrintTo()`
  always, as GoogleTest calls them from its own templates, where the check sees no use. Left to
  review: whether the body could have held the declaration, and a type that the list of a typed
  suite names through an alias, which the check does not follow.
- **What a unit test fakes** is one rule, not two (TS-34 as TS-41): each part of the code as it
  is, a class with a state of its own too, and a fake only for the clock, the hardware or a
  memory beyond the RAM, as an EEPROM. For an Arduino project the mock of the core stands in at
  every level, as the code calls the core directly; a fake stands only for what the code is
  handed.
- **The words for what stands in**: a stub gives set answers, a fake works as the real thing in
  a simpler way, a spy records what the code did to it, and a mock expects calls given
  beforehand, which the rules do not use. The mock of the Arduino core is by these words a fake
  and a spy, and keeps its name (TS-20).
- **The cases of `test/compile_fail/` and `test/compile_warn/`** are named after the misuse each
  shows, in the form of what it misuses, as the file's name is that of its test in CTest:
  `BitOfBool.cpp` for a class, `dropped_result.cpp` for a family of functions or a macro (TS-5).
  The template's cases already are.

On the update, a declaration moved into a fixture header only because one test needs it can move
back above that test, and a unit test that fakes a part of the code without time or hardware can
use the real part, each when it is next touched.

## v0.30.0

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
   or fake that several test files use into `test/support/`. The mock of the core stays in
   `test/mock/`.
2. In the same change, in `CMakeLists.txt`, replace the test program of `add_variant()` by
   `add_host_tests(VARIANT ${name} LIBRARY <namespace>_${name} FEATURE <the standard>)` and remove
   the glob of the test sources, as the template's `CMakeLists.txt` now has it: it fails on a test
   file in no level, and `make unit` needs the target it adds.
3. `make tidy` then names each declaration beside the tests and each test without its comment.
   A project with rules of its own numbered from TS-33 renumbers them.

## v0.29.1

Two linters of the tools' environment at their newest releases, from the template's Dependabot.
A patch version: `uv.lock` changes, and `uv run` installs the new versions on its next call.

- **clang-tidy 23.1.6** in place of 23.1.4.
- **gcovr 8.9** in place of 8.8.

## v0.29.0

What Dependabot cannot read is moved every week as well: a tool the Dockerfile downloads with
its checksum, and a platform or a library a `platformio.ini` names by its URL. A comment `pin:`
above each says where its versions come from; `make pins` checks them against the newest
release or commit a week old, `FIX=1` moves them, and the workflow Pins does so in a pull
request of its own. A minor version: a script, a workflow and an action come, and the workflows
of a pull request can be started by hand.

- **`tools/pins.py` and `make pins`:** the pins of `PIN_FILES`, which `tools/project.mk` adds,
  each against its repository on GitHub; a tool's checksums from the files it downloads.
- **The workflow Pins:** every Monday, `make pins FIX=1`, and what moved goes into a pull request
  on the branch `pins`, by the action `pins-pull-request`. The workflow's token opens it, for
  which GitHub starts no workflow, so the action starts each workflow that runs on a pull
  request and has `workflow_dispatch`; `ci.yml`, `static-analysis.yml` and `docs.yml` have it
  now. While its pull request is open, the next week's run leaves the branch alone.
- **The Dockerfile's tools:** arduino-cli, arduino-lint, uv and grim carry their comment `pin:`;
  the template's own workflow moves them, and `copier update` brings the new versions, so a
  project does not list the Dockerfile in `PIN_FILES`.

On the update: allow the workflow its pull request, in Settings, Actions, General, "Allow GitHub
Actions to create and approve pull requests"; without it the workflow fails at that step. Add
`workflow_dispatch` to a workflow of the project's own that runs on a pull request, so that the
pull request of the pins starts it as well. A project with pins of its own marks each with a
comment `pin:` and adds its file to `PIN_FILES`.

## v0.28.0

The review before a pull request is the skill `implementation-loop` and its agent
`fresh-reviewer`, declared in `grimoire.toml` and installed by `make setup`; the agent
`code-reviewer` is gone. And the rules a firmware gets name its standard and its checks, not a
library's. A minor version: a file of the template goes, two come, and a project whose dev
container is its own installs grim itself.

- **One reviewer, not two:** `AGENTS.md` asked for `code-reviewer`, while `implementation-loop`,
  which the dev containers of `ai-tools` install for every project, hands the review to
  `fresh-reviewer`. The project's knowledge `code-reviewer` carried is in `AGENTS.md` now, which
  `fresh-reviewer` reads from version 1.1 on, the rules' ids and "Done" among it; and
  `code-reviewer` ran `make check` again in every round of the loop.
- **grim in the dev container:** the Dockerfile installs grim, pinned with its checksum, and
  `make setup` runs `grim install` where there is a `grimoire.lock` and grim. CI needs neither.
- **`.gitignore`:** what `grim install` writes into `.claude/`, `.agents/`, `.codex/` and
  `.opencode/` is not committed; the lock is.
- **`docs/targets/avr.md`:** a firmware is built as `gnu++17` and writes `[[nodiscard]]` as it is;
  the profile named `gnu++11` and a `<PREFIX>_NODISCARD` that only a library has. A flash pointer
  read as one into RAM is shown by the board, not by a SelfCheck a firmware does not have, and
  the profile names the part the image is built for beside the ATmega328P it measures by.
- **`docs/testing.md`:** a firmware has four kinds of test, not five, and its compiler is
  avr-gcc 14 in C++17; an Arduino library's 7.3 in C++11 and a CMake library's 14 in C++11.
- **`docs/misra.md`:** Rule 4.1.1 names C++17 for a firmware.
- **`devcontainer.yml` named the template's set-up:** its comments said the `postCreateCommand`
  runs `tools/setup.sh`, which checks out the submodules and prepares the build. A project with
  a set-up of its own got the comment all the same; Wordclock's feature checks out the
  submodules in its `onCreateCommand` and runs commands of its own after it. The comments now
  speak of the lifecycle commands and name the template's as an example.

On the update: `.claude/agents/code-reviewer.md` is deleted; a project that changed it gets a
conflict and decides whether its changes belong in `AGENTS.md`. A project whose dev container is
its own installs grim there and runs `grim install` where it sets up, as `tools/setup.sh` does.
A firmware that wrote the standard into its own notes as a departure can drop it.

A runner's uid is 1001, and the dev container CLI moves the remote user to it, re-owning the
home but nothing else. A project whose image gives the remote user a folder outside the home, as
Wordclock's tool environment in `/opt`, takes it over when the container is created; the
workflow's first run in Wordclock found it.

## v0.27.1

A workflow of its own builds the dev container, started by hand: `devcontainer.yml`. A patch
version: a project gets a new workflow, and nothing to do but to start it after a change to its
dev container.

- **The dev container in CI (`devcontainer.yml`):** no workflow built the image, as CI installs
  what a job needs on the runner, so that a dev container that no longer builds was found at the
  next rebuild, weeks after the change. Wordclock's `.dockerignore` let in only the old name of
  `llvm_headers.sh` after v0.27.0, and nothing saw it. The workflow builds and starts the Linux
  variant through `devcontainers/ci`, as VS Code does: the Dockerfile, the shared feature with
  its `install.sh`, and the `postCreateCommand`; then, inside, the checks of our own built against
  the image's LLVM headers, which nothing else reads, and `make lint`. A runner gets an empty SSH
  agent and X11 folder, which the variant mounts. Started from the Actions tab or with
  `gh workflow run devcontainer.yml`, after a change to `.devcontainer/`, `pyproject.toml` or
  `uv.lock`; by hand only, so what changes by itself, as a new build of
  LLVM's headers, is still seen at the next rebuild. `.devcontainer/README.md` says when.

On the update: a project whose variants differ from the template's names the one to build when
it starts the workflow, a variant that mounts nothing but an SSH agent and an X11 folder.

## v0.27.0

A document is named in lower case, its words joined by a hyphen, and lies in `docs/`; only the
names a host or a tool looks for, as `README.md` and `CHANGELOG.md`, keep their upper case.
coding-style.md F-16 says so, and `make lint` checks it at the root and in `docs/`. A minor
version: the template's documents change their names, and a project renames its own before it
commits the update.

- **Names of documents (F-16):** the projects wrote them in three ways, `ROADMAP.md` at the root,
  `docs/CodingStyle.md`, `docs/code-inspections.md`, and `docs/targets/avr.md` in lower case
  beside the others. Now `docs/coding-style.md`, `docs/documentation.md`, `docs/misra.md` and
  `docs/testing.md`, and a reference to a rule names the file, coding-style.md T-3, where it
  said CodingStyle T-3. A link in another case than its file works on Windows and macOS and
  breaks on GitHub, which one form rules out. A script is named with `_`, as Python imports no
  name with a hyphen, so `.devcontainer/llvm-headers.sh` is `llvm_headers.sh`; a source keeps
  the name of its class (F-3). The template's own roadmap is `docs/roadmap.md`.
- **The check:** `make lint` names a `*.md` in `docs/` that is not in lower case with hyphens,
  and one at the root that is not `README.md`, `CHANGELOG.md`, `AGENTS.md`, `CLAUDE.md`,
  `CONTRIBUTING.md`, `CODE_OF_CONDUCT.md`, `SECURITY.md` or `LICENSE.md`. Elsewhere a tool may
  set the name, as GitHub's issue templates or a skill's `SKILL.md`, and an entry of
  `changelog.d/` takes its branch's, so review looks there. `tests/check.sh` checks that it fails
  on `docs/CodingStyle.md` and on `ROADMAP.md` at the root.

On the update: copier removes the four documents and writes them under their new names. Rename
the project's own documents as `make lint` names them, a roadmap or a list of open items to
`docs/roadmap.md`, and replace `CodingStyle` by `coding-style.md`, and `Documentation.md`,
`Misra.md` and `Testing.md` by their names in lower case, in the comments and the `NOLINT`s of
the code, in `AGENTS.md` and in the links of `README.md`.

On a file system that ignores case, as macOS's and Windows', copier writes `docs/misra.md` over
`docs/Misra.md` and then removes the old name, and with it the new file; the same for
`documentation.md` and `testing.md`. Check that the three are there after the update; where one
is missing, take it back from git and rename it, `git restore docs/Misra.md` and
`git mv docs/Misra.md docs/misra.md`. The template changes their text only in the references,
which the replace above brings, and `ROADMAP I-4` in `misra.md`, now `template roadmap I-4`.

A line of the project's own in one of the four documents, a rule it added or one it changed, does
not come along: copier carries no change across a file that changes its name, and writes the new
one as the template has it. Compare each old document with its new name, as
`git show HEAD:docs/Testing.md | diff - docs/testing.md`, and bring back what is the project's;
beside it, the diff shows only the references this version renames and, in `coding-style.md`,
F-16. Utl lost its rule TS-32 so.

## v0.26.0

The tests on the host run a second time as C++20, by GCC and by clang: `make cxx20`, part of
`make check`, and a job of CI. A minor version: every project copies a block into its
`CMakeLists.txt`, and meets findings where its code or its tests use what C++20 removes or
deprecates, as an increment of a volatile, which it fixes before it commits the update.

- **The tests as C++20 (ROADMAP E-2):** a library promises C++11 and is checked as gnu++11 and
  C++17, while a user's newer toolchain, a core as the ESP32's or a program on a host, builds it
  as C++20, which deprecates or changes what C++17 allows: an increment of a volatile, a volatile
  parameter, a comparison that a reversed `operator==` makes ambiguous. `cmake/checks.cmake`
  declares the option `<PREFIX>_CXX20`, and `CMakeLists.txt` builds by it the code, the tests and
  what must not compile or must warn as C++20; the presets `cxx20` and `clang-cxx20`, with their
  `ci-` twins, turn it on, and `make cxx20` runs both. A firmware's code is built so as well, as
  a target's core may. A build for a target keeps its standard. `tests/check.sh` checks that an
  increment of a volatile, in the code and in a test, passes `make tests` and fails both presets.

On the update: `CMakeLists.txt` is the project's, so copier leaves it, and the configure of
`make cxx20` fails until it reads the option, rather than build C++17 under the name of C++20.
Copy the block `if(<PREFIX>_CXX20)` of the template's `CMakeLists.txt`, after the include of
`cmake/checks.cmake` in a library, after that of GoogleTest in a firmware, and use its standards
where the old file names its own: the `-std=` of the library, the `target_compile_features()` of
the tests, and the `STANDARDS` of the compile tests.

## v0.25.1

The rules of names in CodingStyle have ids, N-1 to N-5, as every other rule has. A patch
version: a project has nothing to do; a note of its own in `AGENTS.md` that departs from one of
them can now name it, as C-10 of v0.25.0 asks.

- **Ids for the rules of names:** the section Names was the only one of CodingStyle whose rules
  had no id, so a `NOLINT`, a review or a note of a project could not name one. Its five rules
  stand in a table as the others do: N-1 a name in the terms of its domain, N-2 a template
  parameter named for its role, N-3 Google's names, N-4 a type that mimics the standard takes
  its names, N-5 no name that belongs to the compiler. Their text is unchanged. `Misra.md`
  names N-3 to N-5 for Rule 5.10.1, and the comment above the names in `.clang-tidy` N-3 and
  N-4. MaxMatrix met it, whose `Byte` departs from N-4.

## v0.25.0

A note of a project's own in `AGENTS.md` departs from a rule of `docs/` only where it names the
rule's id and its reason, as a `NOLINT` does, and `make changelog` writes the version into the
project's headers that name it as well, those that `tools/project.mk` adds to `VERSION_HEADERS`.
A minor version: a project whose notes ask for what a rule forbids gives each such note the
rule's id and the reason, or takes it out; a firmware that reports its version from a header of
its own, `#define <NAME>_VERSION "x.y.z"`, adds that header and no longer sets the version there
by hand before a release; any other has nothing to do.

- **A project's notes name the rule they depart from (CodingStyle S-1):** `AGENTS.md` said that
  `docs/` holds without exception, and the notes at its end, which the project writes, could ask
  for the opposite without a word of the rule: MaxMatrix's asked for Arduino's `byte` and for
  UTF-8 in the sources, against T-17 and F-10, and no agent and no review held them against the
  rules. `AGENTS.md` now says above the notes that one departs from a rule only by its id and
  reason, and that an agent follows the rule where a note names none and says which note goes
  against it. The agent `code-reviewer` holds a note that a change adds or follows against the
  same. ROADMAP C-10.
- **Version headers:** `tools/changelog.py release` takes `--header PATH` for each, and writes the
  version into the one macro `<NAME>_VERSION` it defines as a string; a header that defines none
  or more than one is refused, with no file written. Wordclock met it: its firmware reports the
  version of `src/Version/Version.h`, which its release workflow compares with the tag, and which
  no release wrote.

## v0.24.1

`house-unused-core-include` takes a type of the core named with `const` or `volatile`. A patch
version: a project has nothing to do.

- **A type of the core with const, used:** the check reported an include of `Arduino.h` as unused
  where the file named a type of the core only with a qualifier, as `__FlashStringHelper const*`,
  the type `F()` gives, or `HardwareSerial const&`, and its fix-it took away what the file needs.
  Utl met it in `flash_string_view.h`, `error_group.h` and `messages.h`. The type under the
  qualifier now counts as named. `tests/tidy_module/unused_core_include/incomplete_class.cpp` and
  `qualified.cpp` hold the cases.

## v0.24.0

`house-unused-core-include` reports an include of the core's header that a file does not use,
`house-no-friend` takes a CRTP base by its bare name, and the changelog is kept as an entry for
each change in `changelog.d/`, which `make changelog` gathers into `CHANGELOG.md` for a release,
the version written into the files that name it. A minor version: a project meets a finding where
a file includes `Arduino.h` or `<avr/io.h>` and names nothing of the core, its variant or the
part's registers, and removes the include, as the fix-it does. One that keeps a `CHANGELOG.md`
moves what stands under a heading of no version yet, as `## Unreleased`, into a file of
`changelog.d/`, its first line the kind of version; one that keeps none gets one from the update,
and gives its first release a version, `make changelog VERSION=`. Either writes the entries of
its changes into `changelog.d/` from then on, and no longer sets the version by hand before its
tag. One that wrote a `using` alias only for `house-no-friend` may drop it.

- **An unused include of the core's header, checked (CodingStyle F-5):** `misc-include-cleaner`
  leaves out every header its option `IgnoreHeaders` lists, the core's, the variants' and
  avr-libc's of a part's registers, used or not, so that a header of `src/` that included
  `Arduino.h` without using it passed `make tidy`, while clangd, which reads it against the mock,
  reported it. MaxMatrix had four (its #190). The new check of the house module reads the same
  list: an include of a header it names is reported where the file names nothing that a header of
  the list declares, as a function, a variable, a member, a type or a macro, `Serial`, `F()`,
  `HIGH`, `A0` or `PORTB`, a macro tested by `#ifdef` or named in a `#define` among them, nor
  defines a function one of them declares, as `setup()`; `uint8_t` does not count, though the core
  includes `<stdint.h>`. An include whose line says `IWYU pragma: keep` or `export` passes, a
  block of `begin_keep` and `end_keep` does not. The
  pass of the includes of each header runs it beside `misc-include-cleaner`, each where the
  `.clang-tidy` of the header's folder turns it on, and the sources read it with the other checks;
  the `-include Arduino.h` of a sketch is no include of the file. Of the two ways ROADMAP I-16
  named, the core's header kept out of the list reported four of five headers that use the core,
  and the host's database failed on every header that names what the mock lacks.
  `tests/tidy_module/unused_core_include/` holds its cases, one file each, and `tests/check.sh`
  gives the demo a header that includes the core and names nothing of it. ROADMAP C-19.
- **A CRTP base befriended by its bare name passes:** CodingStyle C-12 lets a class befriend its
  own CRTP base, and the check took it written with its arguments or through an alias, but not by
  the bare name of the base's template, `friend class Overlay;`. The base's injected name, which
  the class inherits, makes that the very specialization the class derives from, so it is the
  same friend; the check now compares it with the class's direct bases. Wordclock met it in 19
  classes, its command parsers and overlays. A bare name whose base is another class's, or a base
  of a base, is still reported. A variadic base, whose arguments hold the class in a parameter
  pack, passes by either spelling.
- **The changelog, an entry for each change:** two pull requests that each wrote their entry into
  `CHANGELOG.md` wrote the same lines, those under its top heading, and whichever was merged
  second conflicted with the first, in the template as in a project made from it. A change now
  adds a file to `changelog.d/`, named after its branch: the kind of version it asks for, major,
  minor or patch, then its lead and its list. `tools/changelog.py release`, behind
  `make changelog`, gathers them under the version's heading, the last version raised by the
  greatest kind or `VERSION=` given, removes their files and prints the version for the tag;
  `make lint` fails on a file of `changelog.d/` that is no entry. A project made from the
  template has a `CHANGELOG.md` of its own from the start, as Utl, which kept none, had nothing
  but the release notes GitHub writes, a list of the titles of its pull requests. `AGENTS.md` and
  the agent `code-reviewer` ask for the entry in `changelog.d/`, and the template keeps its own
  changelog the same way. `tests/changelog.py` holds the cases of the script.
- **The version of a release, written where the tag is compared with it:** `release.yml` refuses
  a tag that `library.properties`, `library.json` or `project()` of `CMakeLists.txt` names
  otherwise, and each had to be set by hand before the tag. `tools/changelog.py release`, behind
  `make changelog`, now writes the version it gathers the entries under into each of them that
  there is, without its `v`: `project()` only where it says `VERSION`, as an Arduino library's
  `CMakeLists.txt` need not. Where a file that has to name the version names none, it refuses
  and changes nothing. `tests/changelog.py` and `tests/check.sh` hold its cases.

## v0.23.0

Two checks of rules that review alone held: `make lint` checks that every source is ASCII, and
`house-arduino-byte` reports Arduino's `byte`. A minor version: a project meets a finding where its
C++ sources, scripts or Python files hold a byte above 0x7F, which it writes as an escape or by its
name (CodingStyle F-10), and where it writes the type `byte`, which takes `uint8_t` for a number or
its type of a byte for raw data (T-17); any other has nothing to do. A new project's author and
description are ASCII as well.

- **A source is ASCII, checked:** CodingStyle F-10 asks it, but only review checked it, and
  MaxMatrix had umlauts in its font, an example, a test script and a comment before anyone asked.
  `tools/lint.sh` now names the file and the line of every byte above 0x7F in the C++ sources,
  scripts and Python files of the repository, the template's own in `tools/` among them, and
  fails; Markdown, where a dash or an arrow is text, is left alone. `house-else-if-without-else`
  had an ellipsis in its header, now three dots. `tests/check.sh` gives the demo a source with an
  umlaut in a comment, which `make lint` has to name. ROADMAP C-8.
- **The author and the description of a new project are ASCII:** both go into the sources, the
  author into the copyright line of every one, so that a new project of a Juergen written with an
  umlaut would fail `make lint` at once. `copier.yml` refuses either with a byte beyond ASCII and
  says why.
- **`house-arduino-byte`: never Arduino's `byte` (CodingStyle T-17):** the rule was checked by
  review alone, and MaxMatrix had the type in 248 lines of `src/`, as its own notes asked for it.
  The check of the house module reports every place the type `::byte` of the global namespace is
  written, a typedef or a using of it alike: a variable's, a parameter's or a return type, a cast,
  a template argument, an alias of it where the alias is declared. A `byte` of a namespace, as
  `std::byte` or a project's own after its pattern, a name or a comment that contains the word,
  and the core's own header pass. A mock of the core in `test/mock/` is no system header in a
  library of the template, so where it copies a signature of the core with `byte` it is reported,
  and writes `uint8_t`; the alias it declares passes. No fix-it, as only the author knows whether
  the byte is a number or raw data. `tests/tidy_module/arduino_byte.cpp` holds its cases.
  ROADMAP C-9.

## v0.22.0

The examples of an Arduino library are compiled with the warnings of the host build. A minor
version: a project meets findings in its own files on the update, as the board's compiler sees
more than the host's, and fixes them before it commits the update.

- **`make examples` warns of a conversion, for every board:** arduino-cli compiled the examples
  with `--warnings all` alone, which is `-Wall -Wextra`, while the host build, CMake for a firmware
  and PlatformIO had `-Wconversion -Wsign-conversion -Wshadow` as well. The board's compiler sees
  what the host's lets pass: avr-gcc 7.3 warns of a sum or a product of two `uint8_t` handed back as
  a `uint8_t`, which GCC 15 and clang take; and on a 32-bit board, where `uint_fast8_t` is 32 bits
  wide, of a fast value that CodingStyle T-1 asks to cast back to its exact width, which no build
  of the AVR can show. `tools/lib/build_systems/arduino_cli.sh` passes the three to every C++ file,
  before a variant's own flags, which may turn one off again, and fails, as PlatformIO's build
  does, only on a warning in a file of the project's own, or on one with no file, as of an option.
  Every library outside the repository is left out with the core: one that comes with it, as SPI,
  which warns as well, and one installed beside it, as a library a project depends on, whose
  warnings failed `make examples` before and no longer do. `tests/check.sh` gives the demo a
  source that hands a product of two bytes back as one, which `make examples` has to report, and
  an example that includes SPI, which it has to pass. In MaxMatrix one example on the Uno showed
  17 such warnings in four files of its library.
- **A checkout reached through a symbolic link keeps its warnings:** the builds of arduino-cli and
  PlatformIO read a warning as the project's own by its real path, but compared it with the path
  of the repository as `make` was started in it, so that behind a link every warning of the
  project's own was left out. Both now compare real paths, in `own_warnings()` of
  `tools/common.sh`, which the two share.

## v0.21.0

Coding agents and gh out of the dev container, new rules of CodingStyle and `tools/lib/` in a
folder for what each script serves. A minor version: a project rebuilds its container after
`copier update`. Whoever wants the agents adds their features to
`dev.containers.defaultFeatures` in the user settings of VS Code (see `.devcontainer/README.md`);
the volumes `<namespace>-codex`, `<namespace>-claude` and `<namespace>-gh` are no longer used and
can be removed with `docker volume rm`. A library with a dependency says in its README why; the
other rules apply to code a project touches. A file of the project's own that names a script of
`tools/lib/` by its old path names the new one.

- **A switch is `1` or `0`:** CodingStyle T-27 asks a switch of the configuration to be `1` or `0`,
  tested as `#if X`, and no pair of names for its values, as `STD_ON` and `STD_OFF`, which a missing
  definition turns on without a word. A project that still has such a pair moves off it when it
  touches the switches; `-Wundef` reports a name `#if` does not know meanwhile.
- **No code for later, in a library:** `AGENTS.md` says that the rule does not ask for a caller
  in the repository: a function of the public API is used where a sketch, a program or another
  library has a use for it. What the rule forbids is what no use case asks for. A firmware's
  `AGENTS.md` is unchanged, and a project has nothing to do on the update.
- **Fast integer types for local values:** CodingStyle T-1 asks a loop counter, an index or an
  intermediate that is neither stored nor sent for `uint_fast8_t` or `uint_fast16_t`, the exact type
  on an 8-bit target and a register on a 32-bit one; what is stored or sent keeps its exact width.
  A project changes its counters when it touches them; the AVR's build shows no missing cast, a
  build with `-Wconversion` for a 32-bit target does.
- **Check once, return nothing that cannot fail:** CodingStyle E-4 asks a function to check its input
  once and collect no error from steps that can no longer fail, one that cannot fail to return nothing,
  and a question with one obvious no to answer a `bool`. A project follows it when it touches a function.
- **A checked twin ends in `At`:** CodingStyle E-5 names the checked form of a function with an
  unchecked twin `...At`, as `at()` of `std::array`. A project renames such a pair when it touches it.
- **A library takes a dependency only for a reason:** CodingStyle M-3 and `AGENTS.md` of a library
  ask for a reason that outweighs a new dependency, as every user has to install it too, and the
  README to give it. A firmware is unchanged. A library with a dependency says in its README why.
- **No Claude Code, Codex, gh or Node in the container:** the shared feature no longer depends on
  the official features of Claude Code, gh and Node, installs no extension of Claude Code or
  Codex, and mounts no volume for their logins; `CLAUDE_CONFIG_DIR`, `GH_HOST` and the
  `postAttachCommand` with `gh auth setup-git` are gone with them, as are the directories the
  `Dockerfile` made for those volumes.
- **No class of statics:** CodingStyle C-18 asks a family of functions without state for a namespace,
  not a class whose every function is `static`; a class template such as `Bit<T>` stays, as does a
  class used as a template argument. A project
  moves such a class when it touches it, its file then named after the family in lower case (F-3).
- **A large value with an error, on the AVR:** CodingStyle FN-8 names two exceptions to returning a
  result, an object that exists already and a large value with an error where the profile says so;
  the AVR's profile says so in AVR-8, from about 4 bytes on. A project changes such a function when
  it touches it, and measures the size before and after.
- **`tools/lib/` in a folder for what each script serves:** `build_systems/` the build systems,
  `arduino_cli.sh`, `cmake.sh` and `platformio.sh`, with `clang_database.py` and
  `sketch_database.py`, which they call; `lint/` `doc_indent.py` and `cpplint_house.py`, for
  `lint.sh`; `tidy/` `tidy_module.sh`, the module's sources in `tidy_module/`, and
  `tidy_cache.py`, for `tidy.sh`; `stack/` `avr_stack.py` and `stack_cuts.py`, which lay in
  `tools/` beside the scripts `make` calls, though only `stack.sh` calls them. `tools/` holds
  what `make` calls, `common.sh` and the project's own files, as before; `tools/README.md` says
  what each file of `lib/` is in a table of its own. The template's files move with the update;
  a file of the project's own that names one of them by its old path names the new one.

## v0.20.0

A review before every pull request of new behaviour, with the reviewer for Claude that the
template brings, and a library a project depends on as a git submodule. A minor version: a
project with an agent of its own at `.claude/agents/code-reviewer.md` gets a conflict and keeps
its own under another name or takes the template's; one with a private submodule in another
repository gives the checkouts a token that reads it; any other has nothing to do on the update.

- **CodingStyle FN-17, the return type in front:** the rule says what the template did without
  a word, with `modernize-use-trailing-return-type` off since the start: a trailing return type
  only where the type is spelled with a parameter, as `-> decltype(t.Get())`, which C++11 has no
  other way to. Checked by review; no check of clang-tidy asks for the front. A project has
  nothing to do on the update.
- **A review before every pull request of new behaviour:** `AGENTS.md` asks, under "Done", that
  a reviewer who has not seen how a change came about reads it before its pull request, a
  subagent or a new session, given the task and the change rather than the reasoning; each real
  finding is fixed, and the answer says what was found, fixed and left. A change without
  new behaviour needs none. For Claude the template brings that reviewer,
  `.claude/agents/code-reviewer.md`: it holds the change against `AGENTS.md` and the rules of
  `docs/`, naming a rule by its id where it has one, runs `make check`, changes nothing, and
  answers with each finding's weight and a verdict. It is the template's, as `AGENTS.md` is, and
  comes with the update; a user's own agent of the same name is not used in the project. A
  project with nothing at that path has nothing to do on the update; one with an agent of its own
  there gets a conflict, and keeps its own under another name or takes the template's.
- **A project may take a library it depends on as a git submodule:** in `extern/<Name>/`, as
  Wordclock is to take Utl, for all six of its builds from one pinned version. Every checkout of
  the workflows fetches the submodules, and `make setup`, which the dev container runs when it is
  created, checks out those a clone without `--recursive` left empty, and leaves one already
  checked out where its developer took it. The release packs the submodules beside the sources,
  which `git archive` left out. `make lint` gives ruff the project's own Python alone, and `make
  arduino-lint` copies no submodule, so that neither reads another project's files by this one's
  rules; `AGENTS.md` says where a dependency goes and that its headers are included as a
  system's, `SYSTEM` in CMake or `-isystem`, which keeps the warnings, clang-tidy and cppcheck out
  of them as well. `tests/check.sh` gives the project a submodule of files that break its rules,
  takes it out as a clone without `--recursive` has it, and checks that `make setup` brings it
  back and keeps it on its branch on a second run. A project without submodules has nothing to
  do on the update; one with a private submodule in another repository gives the checkouts a
  token that reads it, as CI's own reads no other private repository.

## v0.19.2

`make tidy` reads the includes of each header only where `.clang-tidy` turns `misc-include-cleaner`
on. A patch version: a project that turns the check off loses the findings v0.19.0 brought it
against its configuration; any other has nothing to do on the update.

- **`make tidy` reads the includes of each header only where `.clang-tidy` asks for it:** the pass
  that v0.19.0 added names `misc-include-cleaner` itself, and so brought the check back in a
  project that turns it off, for all of `src/` or a folder of it; Wordclock, which turns it off
  with its reason, met 233 findings on the update. `tools/tidy.sh` now reads each header so only
  where the configuration of its folder turns the check on, as `clang-tidy --list-checks` says,
  and stops where clang-tidy cannot say. `tests/check.sh` puts the header of an unused include
  into `src/off/` as well, whose `.clang-tidy` turns the check off: `make tidy` has to report
  the one in `src/` and not the other. A project that keeps the check on has nothing to do.

## v0.19.1

clangd reads `src/` of a library as the C++11 it is, so that the editor no longer asks for what
only C++17 allows. A patch version: a project has nothing to do on the update but restart clangd.

- **clangd reads `src/` of a library as C++11:** it read a header with the command of a source
  that includes it, a test of C++17 among them, and asked in the editor for what C++17 allows,
  as concatenated namespaces, which `make check` rejects in a library's gnu++11. `.clangd` adds
  `-std=gnu++11` for `src/` of a library, as `tools/tidy.sh` reads it; a firmware, which is
  gnu++17, keeps its command. A project has nothing to do but restart clangd.

## v0.19.0

`make tidy` checks the includes of each header of `src/`, and an Arduino library of headers alone
has them read with each target's flags. A minor version: a project may meet findings in its
headers on the update, and fixes them before it commits the update; any other has nothing to do.

- **`make tidy` checks the includes of each header:** `misc-include-cleaner` reports in the main
  file of a translation unit alone, and no header of `src/` was one, so a header that included
  what it did not use, or used what it reached only through another header, passed; clangd
  showed it in the editor, CI did not. `tools/tidy.sh` now reads each header of `src/` once more
  as a file of its own, with that check alone, for each target. A project may meet findings in
  its headers on the update: an include to add or to drop, or one that a macro needs where a
  sketch calls it, which keeps its place with `// IWYU pragma: keep` and the reason.
- **An Arduino library of headers alone reads `build/tidy/headers.cpp`:** its entry took the
  command of an example, which names the `.ino` relative to its folder, and the name was not
  replaced; clang-tidy read the example a second time instead of the headers. A header that no
  example includes was not read with the target's flags; it now is, and may show findings.

## v0.18.4

A test of a value no enumerator names, as CodingStyle T-15 asks for, passes `make tidy`. A patch
version: a project whose tests cast so takes the two lines of `test/.clang-tidy` over by hand, as
`copier update` leaves `test/` alone; any other has nothing to do.

- **A test of a value no enumerator names passes `make tidy`:** CodingStyle T-15 has a test cast
  a value no enumerator names, to reach what a switch over an enum class does with it, and the
  analyzer's `clang-analyzer-optin.core.EnumCastOutOfRange` reported every such cast, though it
  is valid, as the enum has its underlying type. `test/.clang-tidy` turns it off, with its reason
  beside the others, and `tests/check.sh` gives every project such a test. As `copier update`
  leaves `test/` alone, a project whose tests cast so takes the two lines into its own
  `test/.clang-tidy` by hand, and drops the `NOLINT`s it wrote instead.

## v0.18.3

`make tidy` reads the code as the GCC that compiles it, so that an Arduino library that includes
the ETL passes it. A patch version: a project has nothing to do on the update.

- **`make tidy` reads the code as the GCC that compiles it:** clang says it is GCC 4.2.1 unless
  told, and a header that asks `__GNUC__` took the branch of that old GCC. The ETL keeps
  Arduino's macros `min()` and `max()` out of its own functions of those names only from GCC 4.6
  on, so that every file of an Arduino library that includes the ETL still stopped with an error,
  in `etl/limits.h`, once v0.18.2 let clang read avr-gcc's headers. `tools/lib/clang_database.py`
  now asks the compiler for its version and passes it as `-fgnuc-version`, and
  `tests/clang_database.py` checks what it writes. A project has nothing to do.

## v0.18.2

`make tidy` reads an Arduino library with avr-gcc's own headers, so that a library that includes
the C library's `<limits.h>`, as through the ETL, passes it. A patch version: a project has
nothing to do on the update.

- **`make tidy` reads a library of arduino-cli with avr-gcc's own headers:** the database that
  clang-tidy read for an Arduino library named avr-gcc's flags as arduino-cli gave them, and
  clang guessed the folders of the C library for the host. Its `<limits.h>` went on with
  `#include_next` to the host's, which does not compile for the AVR: every file that included
  it, as every one that includes the ETL, stopped with an error, and the checks reported what
  was left, as parameters "easily swapped" that are used together. The database is now
  rewritten by `tools/lib/clang_database.py`, as those of CMake and PlatformIO were: the target
  named, avr-gcc's folders in its order, the host's left out. `tests/check.sh` gives every
  library a header that includes `<limits.h>`, so that `make tidy` reads one. A project has
  nothing to do.
- **The update note of v0.18.1 says that a project takes the mock over by hand:** it said a
  project had nothing to do, but `copier update` leaves `test/` alone, the mock with it.

## v0.18.1

The mock of `avr/pgmspace.h` passes `make tidy` in a project whose tests include it. A patch
version: a project whose tests include the mock takes it over by hand, as `copier update` leaves
`test/` alone; any other has nothing to do.

- **The mock of `avr/pgmspace.h` passes `make tidy`:** since v0.15.0, `bugprone-unsafe-functions`
  reported the `memcpy()`, `memcmp()` and `strlen()` through which the mock reads flash, in every
  project whose tests include it, as one that reads its texts and tables from flash does. No test
  of the template included it, so its own checks did not see it. Each call now has its `NOLINT`
  and reason, as the mock stands in for avr-libc's functions of the same names, and `Misra.md`
  records the deviation under 21.2.2 and 24.5.2. `tests/check.sh` gives every project it makes
  with the mock a test of it, so that `make tidy` reads it. On the update, a project whose tests
  include the mock copies `test/mock/avr/pgmspace.h` from a project made anew, or puts the
  `NOLINT`s and their comments into its own, as `copier update` leaves `test/` alone; one whose
  `make tidy` passes has nothing to do.

## v0.18.0

A project can leave a target out of the README's table of flash and RAM, and `make stack` fails
where what a rule of `tools/stack.toml` cuts changes. A minor version: a project with a
`tools/stack.toml` runs `make stack FIX=1` once on the update, reads what it lists, and commits
`tools/stack_cuts.txt`; one without has nothing to do.

- **The table of flash and RAM shows the targets a project names:** `SIZES_TARGETS` in
  `tools/project.sh` names the targets whose columns `make examples` writes into the table that
  `make sizes` checks against the README, all of `TARGETS` if it names none. A target left out is
  built, checked and run in simavr as before; it only has no columns, as one that exists for a
  check alone, as a second build of the examples by CMake for `make stack`, whose sizes no user
  of the project gets. Where the table shows one target, its columns are named by the variant
  alone, as in a project of one target. A name that is no target of `TARGETS` fails `make
  examples`. A project has nothing to do on the update: without `SIZES_TARGETS` the table is as
  it was.
- **`make stack` notices when what a rule of `tools/stack.toml` cuts changes:** a rule is a fact
  of the project's programs as they are, and a change of them can make it false without a word:
  it then cuts a call that happens, and `make stack` reports a bound that is too low, and passes.
  `tools/avr_stack.py --cuts` now writes which calls through a pointer each rule cut, and
  `tools/stack_cuts.py` checks them, once every program passed, against `tools/stack_cuts.txt`,
  which the project keeps beside its `tools/stack.toml`: each cut call, caller and callee, with
  the programs it is cut in, as `make sizes` checks the README's table. Where they differ, `make
  stack` fails with the difference, so that the reason of each rule whose cuts changed is read
  again; `make stack FIX=1` then writes what it found. A rule that cuts nothing in any program is
  listed as such, as it is stale or covered by an earlier one. A project with a
  `tools/stack.toml` runs `make stack FIX=1` once on the update and commits
  `tools/stack_cuts.txt`; one without has nothing to do.

## v0.17.1

`make stack` follows a call through a pointer, which it refused, so that a program with a virtual
function or a `function_ref` is added up as well. A patch version: a program that passed passes
as it did, and a project has nothing to do on the update; one whose programs call through a
pointer adds a rule to `tools/stack.toml` where `make stack` names one.

- **`make stack` follows a call through a pointer:** `tools/avr_stack.py` refused every program
  that calls through one, and so every program with a virtual function, as the Arduino core's
  `Print`, or a `function_ref`. It now takes such a call to reach every function whose address
  the program takes, and counts the deepest: more than any one call reaches, never less. Which
  addresses those are the relocations of the program say, which
  `cmake/toolchains/avr-gcc.cmake` keeps with `-Wl,--emit-relocs`; the image is byte for byte
  the same. Where a function that calls through a pointer has its own address taken, as a
  trampoline does, that reads as a recursion and is refused, naming the call; a rule in
  `tools/stack.toml` of the project then says which functions a caller never reaches through a
  pointer, with its reason, and `tools/stack.sh` hands the file over. A project has nothing to
  do on the update: a program that passed before passes as it did, and one with a call through a
  pointer, which `make stack` refused, is now added up, with a rule where it names one.

## v0.17.0

An Arduino library may have a `library.json` for PlatformIO's registry, its examples then built
by PlatformIO a second time, as a target beside arduino-cli. A minor version: a new option of
`copier`, which a project made before takes only if it answers it, and has nothing to do
otherwise.

- **An Arduino library for PlatformIO as well:** the copier question `platformio`, so far a
  firmware's, is asked of an Arduino library too. Answered yes, the library gets a `library.json`
  for PlatformIO's registry, and its examples are built by PlatformIO a second time, through
  `extras/platformio/platformio.ini`, which names the repository in `lib_deps`, so that PlatformIO
  reads the `library.json` as a project of its registry does: `tools/project.sh` gets a second
  target, `platformio`, beside the first of arduino-cli, which `make examples`, `make
  self-check`, `make tidy` and `make headers` walk as any other. `tools/lib/platformio.sh` builds
  each example of a library with the sketch as the sources, and `tools/lib/sketch_database.py`
  writes the flags of one for every source, for clang-tidy, with the core's headers as
  `-isystem`. The release checks the version of `library.json` against the tag and packs it.
  PlatformIO declares the functions a sketch lacks before its first one: where that lies in an
  unnamed namespace, the sketch declares `setup()` and `loop()` itself, as the skeleton's
  SelfCheck does. A project made before has nothing to do; one that wants it answers
  `uv run copier update --data platformio=true`, which writes `library.json` and the
  `platformio.ini`, and adds the target to its `tools/project.sh` as the template's says.

## v0.16.1

`Misra.md` names, in each row a check covers in part, what review takes, and the rows are read
against the text of MISRA C++:2023. A patch version: only the documentation changes, and a
project has nothing to do on the update.

- **`Misra.md` names what review takes where a check covers a rule in part:** each such row
  says after `in part:` which cases the check does not find, as the rule's text is not in the
  file and an unnamed rest is checked by no one; that is how the `&` of 15.0.2 went unseen.
  Each check was run on cases of its rule under the template's flags: 13.3.2 is covered in full
  by `google-default-arguments`, which forbids a default on a virtual function at all;
  `clang-analyzer-*` is no longer named for 0.0.2, as it reported none of its cases; and checks
  that were on but unnamed are named, as `misc-use-anonymous-namespace` for 6.5.2 and
  `bugprone-derived-method-shadowing-base-method` for 6.4.2. Read against the text of the
  standard, 7.0.2 is covered in part, as no check finds an explicit cast to `bool`, and 8.2.7
  in full, as a pointer cast to `bool` is a matter of 7.0.2. The legend asks the same of a row
  to come, and that a check be named only for what it reports under the project's flags. Nothing
  to do on the update.

## v0.16.0

The signatures of copy and move functions are a rule of CodingStyle, C-17, and a check of the
house module, `house-copy-move-signature`. A minor version: a project adds the `&` and the
`noexcept` that the check reports, most by its fix-it, and keeps a proxy's assignments with a
`NOLINT` and its reason.

- **The signatures of copy and move functions are a rule and a check:** CodingStyle C-17 and
  `house-copy-move-signature` (MISRA C++:2023 15.0.2). A copy or move function written by hand
  has the signature the rule gives, `X& operator=(X const&) &` and `X& operator=(X&&) & noexcept`
  among them: an assignment to a temporary no longer compiles, and a move is `noexcept`.
  `Misra.md` had named two checks for the rule that leave this out:
  `misc-unconventional-assign-operator` checks the return type only, and
  `performance-noexcept-move-constructor` reports nothing under `-fno-exceptions`, as a small
  target builds. A project adds the `&` and the `noexcept` where the check reports them, most by
  its fix-it; a proxy that is assigned as a temporary keeps its assignments, with a `NOLINT` and
  its reason.

## v0.15.1

A dev container for macOS, with Docker Desktop or OrbStack. A patch version: a project changes
nothing of its own; on a Mac, **Dev Containers: Reopen in Container** offers the new entry.

- **A dev container for macOS:** `.devcontainer/macos/`, for Docker Desktop and OrbStack, which
  mounts nothing, as the Linux variant's X11 socket and SSH agent do not exist there in a form a
  container can bind; it takes the agent from VS Code's forwarding, as the WSL2 variant does. The
  image is the same, built for arm64 on Apple silicon. The README says how to get a key from the
  keychain into the agent. Nothing to do on the update; a Mac picks the new entry in **Dev
  Containers: Reopen in Container**.

## v0.15.0

The functions of the C library that MISRA C++:2023 bans are reported by name; two rules that review
held are rules of CodingStyle, T-26 and C-16; and `Misra.md` records two more deviations. A minor
version: a project replaces the calls the check reports, or suppresses one with its reason, and
brings its loops and getters to the new rules as its review finds them.

- **The functions of the C library that MISRA C++:2023 bans are reported by name:**
  `bugprone-unsafe-functions` gets the list of `.clang-tidy`, a group per rule: the C strings,
  as `strcpy()` and `strtoul()` (21.2.2), `<cctype>` (24.5.1), `memcpy()` and its kin (24.5.2),
  the streams of `<cstdio>` (30.0.1), what ends the program (18.5.2), `<csignal>` (21.10.3) and
  `setlocale()` (25.5.1), and avr-libc's variants that read flash, as `strcmp_P()`. `Misra.md`
  left the seven rules to review. The fuzzers keep `std::abort()` (TS-29) and `std::memcpy()` for
  their bytes, each with a `NOLINT` and a deviation in `Misra.md`. A project replaces what the
  check reports, or suppresses it for the line with its reason.
- **Two rules of MISRA C++:2023 that review held are rules of CodingStyle now:** T-26, a `for`
  loop counts, and one that does more is a `while` (9.5.1); and C-16, a member function that
  returns a reference into its object is `&`-qualified, its `const` overload `const&` with a
  `const&&` overload deleted, so that no call on a temporary hands out a reference that dangles
  (6.8.4). Both stay with review, as no check finds them.
- **`Misra.md` records two deviations:** the numeric value of a char where it is what the code is
  for, a digit parsed or printed, a char's code as an index and UTF-8 decoded (7.0.3), and a text
  declared `extern` by M-4, which leaves its size to its definition (6.0.2).

## v0.14.0

Two checks of MISRA C++:2023 that review held until now: `house-else-if-without-else` ends an
`if … else if` chain with `else` (9.4.1), and `house-unary-minus-unsigned` takes unary minus only on
a signed operand (8.3.1); `Misra.md` claims for a check only what the check finds; and the host
tests in CI have 30 minutes. A minor version: a project adds the `else` and the casts the checks
ask for to its own code, as below.

- **`Misra.md` claims for a check only what the check finds.** Five rows named a tool that misses
  part of the rule, measured against the tools: `-Wsign-conversion` reports a signed operand
  that turns unsigned, not the promotion of a `uint8_t` to `int` (7.0.5); `-Wunused-result` only
  a result marked as FN-10 asks (0.1.2); `-Wcomma` and `readability-isolate-declaration` leave
  out the head of a `for` loop (8.19.1, 10.0.1); and cpplint's `runtime/explicit` a conversion
  operator (15.1.3). Each now says *in part* and what review takes. 7.0.5 and 0.1.2 are
  deviations of the template, with their reasons: a cast at every promotion would hide the
  computation, which T-19 already widens where it could overflow, and FN-10 marks only what is a
  mistake to drop. CodingStyle C-4 names the conversion operator beside the constructor.
- **The update note of v0.13.0 says how to take out parentheses put in twice:** a run of
  `clang-tidy --fix` over several files puts the parentheses twice into a header they share. The
  note now says how to take the second pair out.
- **`Misra.md` records the `switch` without `default` as a deviation (9.4.2).** CodingStyle T-15
  leaves out the `default` of a `switch` over an `enum class`, so that `-Wswitch` reports a value
  added later, but the row named T-15 as if it covered the rule. It now says why the template
  departs from it there, and that the rest of the structure of a `switch`, as where its labels
  stand and how many branches it has, is left to review.
- **`house-else-if-without-else`: an `if … else if` chain ends with `else` (CodingStyle T-24,
  MISRA C++:2023 9.4.1).** As a `switch` has its `default`, the chain says what happens when no
  condition holds; an empty `else` says in a comment why nothing does. `Misra.md` left the rule
  to review, as `hicpp-multiway-paths-covered`, which checked it, is gone in clang-tidy 23.
- **`house-unary-minus-unsigned`: unary minus only on a signed operand (CodingStyle T-25,
  MISRA C++:2023 8.3.1).** On an unsigned operand the result depends on its width: `-count` of a
  `uint8_t` is a negative `int`, of a `uint32_t` a large positive number. `Misra.md` left the rule
  to review, as neither clang-tidy nor a compiler reports it.
- **The host tests in CI have 30 minutes rather than 15.** The job builds and runs every test
  three times, by GCC, under the sanitizers and with coverage, and grows with the tests a project
  has: a project whose tests had been split into one behaviour each took 10 to 11 minutes, and a
  slower runner reached the 15.

On the update: `make tidy` reports the `if` of every chain that lacks its `else`, and every
unary minus on an unsigned operand, without a fix-it, as only the author knows what the `else`
does and which signed type the operand takes. A project that keeps its own `Misra.md`
takes the rows over.

## v0.13.0

`house-operator-precedence` holds MISRA C++:2023 Rule 8.0.1 in full: an operand that is an
operation of higher precedence stands in parentheses. A minor version: a project applies the
check's fix-its to its own code, as below.

- **`house-operator-precedence`: parentheses that make the precedence explicit (CodingStyle T-23,
  MISRA C++:2023 8.0.1).** An operand that is itself an operation of higher precedence stands in
  parentheses: `(a == b) && ready`, `(x + 1) < limit`, `ready ? (a + b) : c`, and the operand of
  `sizeof`. `Misra.md` named `readability-math-missing-parentheses` for the rule, which holds only
  arithmetic and bits mixed, so that a comparison in `&&` or `||` and the operands of `?:` passed
  every check. The new check holds the rule in full, for built-in and overloaded operators, with a
  fix-it, and `readability-math-missing-parentheses` is off, as a part of it. The example of T-18
  puts its comparisons in parentheses as well.

On the update: `make tidy` reports every operand that lacks its parentheses, each with a fix-it;
`clang-tidy --load=build/tidy/module/house.so --checks='-*,house-operator-precedence' --fix
-p <database> <file>` applies them, and `make fmt` lays the result out. A run over several files
that include the same header puts its parentheses in twice, once per file: a second run with
`--checks='-*,readability-redundant-parentheses' --fix` takes the second pair out. A project
that wants the precedence implicit somewhere suppresses the check for the line, with its reason
(S-1).

## v0.12.1

A rebuild of the dev container keeps ccache's cache and survives a download that fails once, and
`misc-include-cleaner` takes `SREG` from `<avr/io.h>`. A patch version: a project changes nothing
of its own, and rebuilds its dev container.

- **`misc-include-cleaner` leaves out `avr/common.h`, as `avr/io*.h`:** avr-libc keeps `SREG`,
  the stack pointer and the other registers every AVR has in `avr/common.h`, which `<avr/io.h>`
  includes, and include-cleaner asked a file that wrote `SREG` for that header, though
  `<avr/io.h>` is the one to include. Found in MaxMatrix, which saves and restores `SREG` around
  a write to a port.
- **ccache keeps its cache across a rebuild of the dev container:** it lay in
  `~/.cache/ccache` on the container's own file system, which a rebuild throws away, so the first
  `make check` after one compiled every host build again. The volume `<namespace>-ccache` keeps
  it, as `<namespace>-uv-cache` keeps uv's.
- **`make setup` tries a download three times:** arduino-cli gives up at once where a server
  resets the connection, and a single reset of `core update-index` failed the dev container's
  `postCreateCommand` on a rebuild of MaxMatrix; VS Code then skipped everything after it, the
  compilation databases, and on that attach the copy of `.gitconfig` and `gh auth setup-git`.
  `download` in `tools/common.sh` runs a command that downloads again after 10 and 20 seconds;
  arduino-cli's setup and PlatformIO's go through it, and a third failure still fails.

On the update: rebuild the dev container; the volume of ccache starts empty and fills with the
first build. A project that added `avr/common.h` to `IgnoreHeaders` itself, or included it, can
drop that.

## v0.12.0

A project of several targets can have an example for one board alone: `EXAMPLES` names the
examples a target compiles. A minor version, for the new setting; a project that sets none
changes nothing.

- **`EXAMPLES` in `tools/project.sh`: the examples a target compiles.** An example of one board
  alone, as one of a timer only the Mega has, stops the compiler for any other board: `make
  examples` compiled every example for every target, and `make tidy` read every one with each
  target's flags, so a project of several targets could have none. `target_settings()` sets
  `EXAMPLES` to the names of the folders of `examples/` a target compiles, all of them if it
  does not. `make examples`, the table of sizes and clang-tidy take those alone; an example
  that a target leaves out has empty cells in its columns. A name that is no folder of
  `examples/` fails, and so does an example that no target compiles, as clang-tidy would never
  read it. For AtmegaTimer's examples of Timer3 to Timer5 (its ROADMAP A-9).

On the update: nothing to do. A project that sets no `EXAMPLES` compiles every example for
every target, as before.

## v0.11.3

The dev container keeps the Python tools in an environment of its own, so that a `.venv` made on
the host no longer stops them from starting. A patch version: a project changes nothing of its
own, and rebuilds its dev container.

- **The dev container keeps the Python tools in `.venv-devcontainer`:** the workspace is the
  host's folder, and a `.venv` that uv made on the host names the host's paths in its scripts.
  uv took it as current, and in the container clang-tidy, cpplint, copier and the others failed
  to start, `make tidy` with `Failed to spawn: clang-tidy`; found in AtmegaTimer, whose `.venv`
  came from the host. `UV_PROJECT_ENVIRONMENT` gives the container an environment of its own,
  relative, so that each worktree has its own as before. `.gitignore` ignores it.

On the update: rebuild the dev container, whose `postCreateCommand` makes `.venv-devcontainer`. A
`.venv` the container made before can go; one of the host stays the host's.

## v0.11.2

A class may befriend its own CRTP base (C-12), so that `house-no-friend` passes a `friend Base;`
that kept hooks private. A patch version: a project changes nothing of its own; one that turned
the check off or wrote a NOLINT for such a friend can undo that.

- **C-12 lets a class befriend its own CRTP base:** a CRTP base calls hooks of its derived class,
  which the class keeps private with `friend Base;`, so that a sketch or a test cannot call them;
  `house-no-friend` reported that friend, and the hooks had to be public to pass. The friend of a
  direct base whose class template takes the class itself as an argument passes now, written as
  the base, through an alias or with the injected name; a base of another class, or a class that
  is no base, is still reported. The derived side of v0.11.0's `friend Self;`. AtmegaTimer's
  modes befriend their core so, and kept `house-no-friend` off for it (AtmegaTimer A-13).

On the update: a NOLINT(house-no-friend) on a class's `friend` of its own CRTP base can go, and a
project that turned the check off for it turns it on again.

## v0.11.1

A shorter `make check`: the fuzz build builds the fuzzers alone, the host builds go through
ccache, and `make tidy` skips a file that passed before on the same input. And AVR-3 writes its
example through `Bit`. A patch version: a project changes nothing of its own, and rebuilds its dev
container for ccache.

- **`make fuzz` builds the fuzzers alone:** the preset fuzz built the whole project with clang,
  the tests and every program, only to run the fuzzers, and a project without one, as MaxMatrix,
  waited 18 to 34 seconds of `make check` for nothing. It builds the target
  `<namespace>_fuzzers` now, which `cmake/checks.cmake` makes whenever the fuzzers are on and
  `add_fuzzers()` hangs each fuzzer on: a project that calls `add_fuzzers()` nowhere builds
  nothing.
- **AVR-3 of `docs/targets/avr.md` writes its example through `Bit`:** it set the interrupt
  bit with `TIMSK1 |= _BV(TOIE1)`, which H-9 forbids and `house-bitwise-in-bit-class` reports;
  now `Bit<uint8_t>::SetBits(TIMSK1, _BV(TOIE1))`, as H-9 itself writes `DDRB`. Found on
  AtmegaTimer's update to v0.10.1.
- **The host builds go through ccache where it is installed,** which the dev container now is:
  a build in a fresh clone or worktree takes from the cache what another one compiled, as long
  as the sources are the same. For that, paths below the source folder are written relative to it
  into the debug information and `__FILE__`, so a debugger finds the sources from the project's
  root. Coverage builds hit only in their own folder, as gcovr needs their absolute paths. A
  build without ccache, as in CI, is unchanged.
- **`make tidy` skips a file that passed before on the same input:** clang-tidy read every file
  again on every run, 77 s of MaxMatrix's `make check` without a change. `tools/tidy.sh` calls
  it through `tools/lib/tidy_cache.py`, which keeps a pass under the hash of the file as
  preprocessed, comments and headers included, the compile command, the arguments, the
  configuration clang-tidy reads for it, its version and the module of our own checks. A run
  without a change takes seconds, also in another worktree; a finding is never kept and shows on
  every run. The cache lies in `~/.cache/embedded-cpp-template/tidy`, which `make clean` keeps.

On the update: rebuild the dev container for ccache; the build folders configure again on their own.

## v0.11.0

What updating Utl and MaxMatrix to v0.10.1 found: `make coverage` with a function each variant
defines on another line, cpplint and a NOLINT of a check of our own, C-12 against a CRTP base,
what must not compile in several standards, and where a project's `Bit` lies. A minor version: a
project's `CMakeLists.txt` writes `STANDARDS` for `STANDARD`.

- **`make coverage` takes a function that each variant defines on another line,** as one under
  an `#if` of the variant: the call that writes the tracefile merged the counts of the variants
  without `--merge-mode-functions=separate`, which the reports pass, and gcovr stopped with an
  error. Utl met it with `internal::Check()`, defined in two lines under `UTL_CHECK_ACCESS`
  (Utl #63). In the template since v0.7.0.
- **cpplint lets a NOLINT of a check of our own pass:** it reported `// NOLINT(house-...)` as
  an unknown category, as it knows only the prefixes of clang-tidy's own checks, and T-3 asks
  for such a NOLINT where a test checks the `=` itself. `tools/lint.sh` runs cpplint through
  `tools/lib/cpplint_house.py`, which adds `house-` to them; a misspelled category of cpplint's
  own is still reported. Utl turned `readability/nolint` off for it (Utl #63).
- **C-12 lets a CRTP base befriend its derived class:** `bugprone-crtp-constructor-accessibility`
  asks a CRTP base for private constructors and `friend Self;`, so that only the derived class
  makes one, and `house-no-friend` reported that friend, so that a CRTP base failed one check or
  the other. Utl's three in `internal/fluent.h` carried a NOLINT for it (Utl #63). The friend of
  a type parameter of the class template it lies in passes now; one of an enclosing template's
  is still reported.
- **`add_compile_fail_tests()` takes `STANDARDS std...`,** as `add_compile_warn_tests()` does,
  and makes a test per case and standard, `compile_fail/<name>/<standard>`: a project built in
  gnu++11 and tested in C++17 checked what must not compile in one of them. MaxMatrix ran both
  with a loop of its own, and lost the C++17 run when it took the template's function (#109). A
  library made from the template runs both.
- **H-9 names where a project's `Bit` lies when `copier copy` did not write it:** it named
  `Bit` of `<namespace>/Bit.h`, which only the skeleton writes, and an update writes nothing into
  `src/`; a project that came to the template earlier has a `Bit` of its own where its layout
  puts it, as MaxMatrix in `Utility/Bit.h` (#109). H-9 now names that one, in the place the
  project's `AGENTS.md` names.

On the update: a project that fixed its copy of `tools/coverage.sh` as Utl did meets the same
lines. A project that turned `readability/nolint` off for cpplint, as Utl did in `CPPLINT.cfg`,
can take that line out again, and a NOLINT(house-no-friend) on a CRTP base's `friend Self;` can
go. `CMakeLists.txt` is the project's: write `STANDARDS` for `STANDARD` in its call of
`add_compile_fail_tests()`, or the configuration stops and says so; a library adds `c++17`. A
project with a `Bit` of its own names its place in `AGENTS.md`.

## v0.10.1

What came after v0.10.0 was tagged: `make tidy` reads a header that no source includes. It was
merged after the tag, and the changelog of v0.10.0 named it already.

- **`make tidy` reads every header of `src/`,** through `build/tidy/headers.cpp`, which
  includes them all, with each target's flags: a header was read only where a source of `src/`
  or `examples/` included it, so one of templates alone, which the tests include, was never
  read. Utl had four findings in three such headers (Utl #61, #62); MaxMatrix none.

On the update: `make tidy` may report a header that no source includes; fix it as any finding.

## v0.10.0

What MaxMatrix, Utl and XmegaTimer found: cases of what must not compile stopped by a constant
evaluation as well, where FN-15's check stops, `bugprone-dynamic-static-initializers` on, and the
headers of any core as what `Arduino.h` provides.

- **`add_compile_fail_tests()` takes a stop of a constant evaluation as well as a
  `static_assert`:** a case passes when an error, or a note on it, names what its
  `// Expected: ...` line names, so a value that does not fit, which a `constexpr` function
  stops by calling one that is not, is tested as a `static_assert` is. No `static_assert` can
  test a function's argument; MaxMatrix ran such cases with a loop of its own for that (OIL 41).
  A case that compiles, or stops with another error, still fails.
- **FN-15 names where its check stops:** `cppcoreguidelines-avoid-const-or-ref-data-members`
  leaves out a class that can be neither copied nor moved, as one whose copy constructor is
  deleted, while the rule allows a reference or a `const` member nowhere. Review covers that
  case. MaxMatrix's `Batch` held its `Matrix` by reference like this, and no check reported it
  (OIL 41).
- **`bugprone-dynamic-static-initializers` is on:** the template turned it off with Utl's
  reason, the `extern` declaration in a header of an object identified by its address, whose
  definition lies in a `.cpp`. A project made from the template has no such object, and
  MaxMatrix has one, which carries its NOLINT. Utl keeps the exception as its own (Utl #59).
- **`misc-include-cleaner` takes the headers of any core as what `Arduino.h` provides,** as
  `make examples` takes their warnings since v0.9.0: it took those of `cores/arduino/` alone, so
  that a sketch on XMegaForArduino's core was told that no header provides `Serial`, which comes
  from `cores/xmega/` (XmegaTimer OIL 2).

On the update: a project that runs such cases itself can hand them to
`add_compile_fail_tests()`, its `// Expected: ...` line naming the function. Read the members of
each class that deletes its copy constructor for a reference or a `const`. Run `make tidy`
before the update merges `.clang-tidy`: where `bugprone-dynamic-static-initializers` reports a
declaration that is right, give the line a NOLINT with its reason, or, for a pattern of the
project's, add the exception at the end of the list as the project's own, with its reason. A
sketch on a third party's core loses findings of `misc-include-cleaner` it could not fix.

## v0.9.0

What bringing in XmegaTimer, on a third party's core, found in the template: the warnings of
such a core, the cores it needs beside its own, and warnings that only an instrumented build
gives.

- **`make examples` lets the warnings of a third party's core pass,** as it does those of
  Arduino's: it let only `cores/arduino/` pass, and XMegaForArduino's core warns in
  `cores/xmega/`, so that XmegaTimer failed on warnings that are not its own (XmegaTimer OIL 2).
  Any `cores/<name>/` passes now.
- **A warning fails `make sanitize`, `make coverage` and `make fuzz` under `make check` as
  well:** the presets `ci-sanitize`, `ci-coverage` and `ci-fuzz` are their twins with warnings
  as errors, as `ci-default` and `ci-clang` are of the tests, and the Makefile takes them where
  `STRICT` is set. A warning that only an instrumented build gives passed before: XmegaTimer's
  `-Wconversion` in `toMicroseconds()` came under the sanitizers alone, and `make check` passed
  (XmegaTimer OIL 2). `tools/coverage.sh` takes the preset as its argument, `coverage` unless
  given.

- **`ARDUINO_CORE` is an array, of one core or more:** `make setup` installs them all, as a
  third party's core needs where it compiles with another's tools: XMegaForArduino's takes the
  avr-gcc of `arduino:avr`, which XmegaTimer installed in `prepare()` (XmegaTimer OIL 2).
  `ARDUINO_CORE=(XMegaForArduino:avr@0.9.2 arduino:avr@1.8.8)`. A new project writes its core as
  an array of one; `target_settings()` sets it whole, as an assignment of a text would replace
  only the first.

On the update: a project that let a core's warnings pass in a copy of its own, as XmegaTimer
does in `tools/lib/arduino_cli.sh`, takes the template's again. And `make check` and CI fail
where an instrumented build warns; fix the warning as in any other build. A core written as a
text in `tools/project.sh` is an array of one to the tools; a project that installs a second
core in `prepare()` names it in `ARDUINO_CORE` instead.

## v0.8.0

Three rules of CodingStyle.md that clang-tidy now checks, by checks of our own: bits through one
class, no `friend`, and one form per operator; and a literal's suffix in lower case.

- **A literal's suffix is `u` and `L`: `192u`, `1000uL`, `1LL`** (CodingStyle T-22).
  `readability-uppercase-literal-suffix` asked for `192U`, which a hexadecimal value reads on as
  a digit; `NewSuffixes` keeps the `L` upper case, as MISRA 5.13.5 asks, and turns the `u` to
  lower case. The template's own code follows.

- **`docs_inputs()` in `tools/project.sh`:** the input folders of each run of Doxygen, one line a
  run, each into `build/docs/<n>/`, for a firmware whose backends each define a class of the same
  name, which one run would merge; a warning the runs share counts once. Without it, one run as
  before (#62).
- **`make docs` counts warnings, not lines:** one that goes on over lines of its own was counted
  once per line, and the gaps let pass could come out negative. And with no `NAMESPACE` it no
  longer speaks of `::internal`.
- **Bits through one class, H-9:** no `&`, `|`, `^`, `~`, `<<` or `>>` on an integer outside the
  bit class, nor `&=` and its like; `Bit<uint8_t>::SetBits(DDRB, _BV(DDB5))`, not
  `DDRB |= _BV(DDB5)`. The class holds once what such an expression gets wrong: the promotion to
  `int`, a shift as wide as the type, the read-modify-write of a register. A mask of named masks
  may still be or'ed in a `constexpr`. `house-bitwise-in-bit-class` checks it; it takes any class
  named `Bit` as the bit class, and leaves out the macros of a system header, as avr-libc's
  `_BV()`, and the body of a type's own bitwise operator, as a `byte`'s.
- **`Bit` in the skeleton:** Utl's class, in `src/<namespace>/Bit.h` of a library and in
  `src/Utility/Bit.h` of a firmware, with its tests and its cases of what must not compile; new
  is `Combine()`, the mask of up to four masks. SelfCheck checks it on the AVR, and SelfCheck and
  the firmware's `platform/avr/main.cpp` write their registers through it.
- **No `friend`, C-12:** but an operator defined in the class, a hidden friend.
  `house-no-friend` checks it.
- **One form per operator, C-15:** a member where it changes its operand or is unary, as `+=`,
  `++` or `-x`; a hidden friend where it is binary and leaves its operands, as `+`, `==` or `<`.
  `house-operator-form` checks it. Misra.md names the two checks at Rules 7.0.4 and 16.6.1.
- **`tests/tidy_module/system/`:** a folder of system headers for the module's cases, as
  avr-libc's are to a project.
- **Misra.md corrected:** Rule 9.5.1 is Advisory and 9.5.2 Required, not the
  other way round; 16.5.1 is Required. Checks that find only some cases of a rule are marked
  *in part*; `google-runtime-operator` does not cover 16.5.1, nor the pointer arithmetic check
  8.9.1, which are now *Review*. New in *Covered by*: `cert-err34-c`, `cert-env33-c`,
  `cert-err52-cpp`, `bugprone-unused-raii`, `misc-static-assert` and three more, all on already.
  The deviation from Rule 4.1.1 names `-fno-exceptions -fno-rtti` on the AVR.
- **The action target-setup asks for `ARG ARDUINO_CLI_VERSION` only where a target uses
  arduino-cli.** It asked always, and a firmware of CMake and PlatformIO whose Dockerfile installs
  no arduino-cli, as Wordclock's, failed every job that sets up its targets.

- **`.devcontainer/Dockerfile` builds without an `apt-packages.txt`:** it installs the list where
  there is one, as before, and nothing where there is none. The template's repository builds the
  same Dockerfile for its own container and has the list only as a template, so its container
  no longer built.
- **Testing.md: the rules of fuzzing are TS-28 to TS-31.** TS-24 to TS-26 named the sanitizers,
  the test outside the contract and the calls in the wrong order as well as the fuzzers.
- **The docs for every kind of project:** Testing.md, CodingStyle.md FN-10 and M-3, Misra.md
  Rule 6.0.4, AGENTS.md and the dev container's README spoke of SelfCheck, the mock,
  `_NODISCARD`, `Discard()` and `test/compile_warn/` to a firmware, or of the mock and a sketch
  to a library of CMake alone, which have none; each says now what that kind has.
- **`make tidy` reads the headers of `platform/`:** `HeaderFilterRegex` of `.clang-tidy` named
  `src/` and `examples/` only, so a header of a firmware's backend was compiled and its findings
  dropped.
- **CI runs `make arduino-lint`,** as a developer does, with arduino-lint installed by the new
  action `arduino-lint-setup` at the version `.devcontainer/Dockerfile` pins, in place of
  arduino-lint's own action with flags of its own: it ran without `--compliance strict`, so
  `make check` could fail where CI passed. `tools/arduino_lint.sh` loses `--copy-only`, which
  only that action needed.
- **`apt-packages.txt` of a firmware of PlatformIO names `gcc-avr avr-libc`,** for a target that
  CMake builds beside those PlatformIO builds, as `tests/check.sh --platformio --targets` makes
  one; it had them for a project of CMake alone only. `platformio.ini` no longer speaks of a
  `-Werror` that `tools/lib/platformio.sh` does not pass.
- **The skeleton's tests mirror `src/`, as TS-5 asks:** `test/<namespace>/BitTest.cpp`,
  `clamp_test.cpp` and `attributes_test.cpp` of a library, `test/Blinker/BlinkerTest.cpp` and
  `test/Utility/BitTest.cpp` of a firmware; they lay in `test/` itself. A project made before
  keeps its files where they are: `src/` and `test/` come with `copier copy` only.
- **CodingStyle M-7 is M-6:** the cost of an entity in its block; M-6 had become H-6 and left a
  gap. A comment or a review that names M-7 means M-6 now.
- **`house-braced-var-init` fixes `char kName[] = {"font"}` to `= "font"`,** the form T-20 writes
  and `modernize-avoid-c-arrays` accepts; it wrote `{"font"}`, which that check reports.
  `house-bitwise-in-bit-class` names the project's bit class in its message, where
  `BitClasses` sets one, and leaves out the body of an operator only where it is a type's own,
  as `std::byte`'s: `&`, `|` or `^` of two of the type, `~` of one, a shift of one by a count
  that gives the type back; it left out the body of any bitwise operator, a stream's `<<`
  among them, where an integer shifted went unreported. `house-operator-form` has `<<` and a
  class of another file among its cases, and C-15 names that exemption.

On the update: `make tidy` runs the three new checks, as `.clang-tidy` turns on `house-*`, and
fails where the code breaks the rules. Move each bitwise operator into the bit class, or to one
of its functions; a project with a bit class of another name sets
`house-bitwise-in-bit-class.BitClasses` in `.clang-tidy`. Make each `friend` a public function,
and each operator a member or a hidden friend as C-15 says. A project not ready yet turns a
check off in `.clang-tidy`, with the reason, until it is (S-3). `src/` stays as it is: the
skeleton's `Bit.h` comes only with `copier copy`.

And a `U` in a suffix is a finding of `make tidy` now; clang-tidy's `--fix`
writes it as `u`, or `sed -E 's/\b(0[xX][0-9a-fA-F]+|[0-9]+)U(L{0,2})\b/\1u\2/g'` over the sources.

And four things that came with the review of the repository:

- `make tidy` reads the headers of `platform/` now and may find what it dropped before; fix it
  as in any other file.
- A `NOLINT`, a comment or a review that names TS-24 to TS-27 of the fuzzing names TS-28 to
  TS-31 now, and one that names M-7 names M-6.
- A firmware of PlatformIO with a target of `BUILD_SYSTEM="cmake"` adds `gcc-avr avr-libc` to
  its `.devcontainer/apt-packages.txt`, which is the project's and which the update leaves
  alone.
- CI runs `make arduino-lint` with `--compliance strict`, which the action did not: an Arduino
  library that passed CI before may fail there now, as `make check` failed it already.

## v0.7.5

- **`make lint` reads every shell script with shellcheck,** not those of `tools/` alone:
  `.devcontainer/llvm-headers.sh` failed the SC2312 that `.shellcheckrc` turns on, and nothing
  noticed until Wordclock's lint, which reads them all. Its last line takes the version into a
  variable first.
- **`cppcheck_flags()` in `tools/project.sh`:** further flags of cppcheck, after those of
  `tools/cppcheck.sh`, as include folders, a `--suppressions-list` or a later `--std`. A firmware
  made from the template gives `--std=c++17` there, as it is compiled as gnu++17 and cppcheck read
  it as C++11.
- **`make stack` reads a firmware linked with `-flto`, and one whose image a subfolder adds.**
  `cmake_graphs()` takes the call graphs of the link where it finds them beside the ELF,
  `<program>.elf.ltrans<N>.ltrans.ci` of `-save-temps=obj`, as the frames of the compile are those
  before LTO inlined across sources; else `CMakeFiles/<program>.dir`, wherever in the build it
  lies.
- **A build of PlatformIO fails on the project's own warnings, not on a library's.** It was
  given `-Werror` on the project's sources, which a header of a library or of the framework
  that such a source includes failed as well: Wordclock's RP2350 on `ESPAsyncWebServer`. The log
  is read for warnings in the project's own files instead, those of a hidden folder as `.pio/`
  not among them.

On the update: nothing; a firmware made before may add the `--std=c++17` of a new one.

## v0.7.4

- **The Doxygen blocks are wrapped to the project's `ColumnLimit`.** `tools/lib/doc_indent.py`
  rewrapped a command's paragraph to 80 columns whatever `.clang-format` said, and so fought
  clang-format in a project with a limit of its own: Wordclock's 100 columns turned into 160
  findings of `make lint` on blocks clang-format had left alone. It reads `ColumnLimit` from
  `.clang-format` now, 80 where it sets none.
- **`make tidy` reads a firmware of several platforms.** A target's database holds the sources
  of its own folder of `platform/`, not the others', and `tools/tidy.sh` failed on the first source
  of another target's folder. A source of `platform/` is read with the targets that compile it
  now, and one that none compiles fails, rather than going unread. `HOST_CODE` is read with the
  tests only, and `TIDY_SKIP` in `tools/project.sh` names folders a target of the project's own
  reads, as a backend's tests built by a script of their own.
- **`make headers` compiles the headers of `platform/` too.** A header of `platform/<name>/` is
  compiled on its own by each target that compiles a source of that folder, with that source's
  flags, where it lies under one of their include folders and not in a hidden one, as `.pio/`: a
  firmware's backends are compiled by their own compilers, and their headers were checked by
  none. A header of `src/` takes its flags from a source of the project's `src/`, no longer from
  any path with `/src/` in it.
- **A GCC warning or optimisation clang does not know is no error of `make tidy`.** A build that
  asks GCC for `-Wduplicated-cond`, or ESP-IDF's `-freorder-blocks`, had clang-tidy report each
  as an error of every file of the target: 373 and 56 on Wordclock. `tools/lib/clang_database.py`
  passes `-Wno-unknown-warning-option` and `-Wno-ignored-optimization-argument` now.

On the update: nothing; a project that sets no `ColumnLimit` is wrapped at 80 as before, and one
of one platform is read as before.

## v0.7.3

- **`coverage_suites()` in `tools/project.sh`:** a project's tests that `CMakeLists.txt` does not
  build, as a backend's suite compiled by a script of its own, run with `--coverage` and count
  in `make coverage` with the tests', against `COVERAGE_MINIMUM` together. Wordclock's two host
  suites reach 4.6 % of its lines that its core tests do not.
- **`make coverage` keeps the notes of a source outside its `CMakeLists.txt`'s folder.** CMake
  writes each `..` of such a path as `__`, `__/__/src/Display.cpp.gcno`, and the check for notes
  whose source is gone took them all for stale: gcov then read counts without notes and failed.

On the update: nothing.

## v0.7.2

- **`COVERAGE_MINIMUM` in `tools/project.sh`:** the percentages of lines, branches and conditions
  of `src/` that `make coverage` demands, `100 100 100` unless set. For a project brought in below
  them, as Wordclock is at 94 % of its lines: it states what it reaches and raises it as it
  reaches more, where the only choice was to leave `make coverage` out of `make check`. A
  value that is no percentage, or a fourth, fails rather than being read as 0.

On the update: nothing; a project without the setting demands 100 % as before.

## v0.7.1

Four faults of v0.7.0, found on MaxMatrix's update to it.

- **`make fuzz` links in the dev container:** it installs `libclang-rt-dev`, libFuzzer and the
  sanitizers of clang, which `clang` only recommends; CI passed, as its runner has them already.
- **`AGENTS.md` has the blank line below its title again,** which v0.7.0 dropped.
- **`make tidy` no longer warns** `could not open directory 'test/fuzz/'` in a project without
  fuzzers.
- **`make arduino-lint` passes with a file deleted and not yet staged,** as after a
  `copier update` that removes one, where `tar` failed on it.

On the update: rebuild the dev container.

## v0.7.0

`platformio`, the third build system, and a firmware built by it: the first half of E-1's step 4.

- **A target with `BUILD_SYSTEM=platformio`** is the environment `PIO_ENV` of the `platformio.ini`
  in `PIO_DIR` of `tools/project.sh`; its platform, board and framework, the Arduino core or none,
  are the `platformio.ini`'s to name and pin. `tools/lib/platformio.sh` builds it with the
  PlatformIO `uv.lock` pins, and gives it what the tools need in PlatformIO's own variables: the
  build folder per variant, the variant's flags, and `-Werror` on the project's own sources only,
  as a framework's warnings are not the project's to fix. The sizes are what pio reports; the
  database is `pio run -t compiledb`'s, moved out of the sources and rewritten for clang.
- **PlatformIO 6.2.0 in `pyproject.toml` and `uv.lock`,** pinned, as an unpinned one became 6.2.0
  under Wordclock without anybody asking. CI's `target-setup` syncs the tools and caches
  PlatformIO's platforms where a target is built by it.
- **`platformio`, a question of `copier copy` for a firmware:** yes builds the image through
  `platform/avr/platformio.ini`, `platformio/atmelavr@5.3.0` without a framework, rather than with
  CMake; the host tests stay CMake's.
- **Build systems mix in one project:** `tests/check.sh --platformio --targets` builds the
  ATmega328P by PlatformIO and the AVR128DA48 by CMake, each read by clang-tidy and its headers
  compiled by its own compiler. `make stack` adds up the second and says why not the first.
- `clang_database.py` names each file by its whole path, as PlatformIO names them relative to its
  project, and drops `PICO_PLATFORM`, a CMake variable of the Pico SDK passed on as a macro.
- `platform/avr/main.cpp` is free of warnings under avr-gcc 7 as well, which PlatformIO's
  atmelavr brings, and which warns under `-Wconversion` of `|=` on a register.

On the update: `uv sync` installs PlatformIO into the tools' environment; nothing else changes
until a target names it.

What the compiler has to warn of is tested as what it must not compile is:
`add_compile_warn_tests()` in `cmake/checks.cmake`, the cases in `test/compile_warn/`.

- **A case** does what compiles but is a mistake, as dropping a result `_NODISCARD` marks, and
  names the warning in its line `// Expected: ...`. Its test passes only if the compiler gives
  that warning, in each standard the call names: the macro may be another attribute in each.
  The case is compiled to an object with the build's warnings, as GCC reports
  `warn_unused_result` only when it generates code.
- **clang-tidy leaves the folder out,** as it does `test/compile_fail/`: a case warns on purpose
  and is in no database. MaxMatrix had to write its case into the build folder for that.
- **A new library** gets one case, a dropped `Clamp()`, in gnu++11 and C++17; a firmware the
  call, in gnu++17, and no case.

On the update: `CMakeLists.txt` is the project's, so a project that wants such tests adds the
call itself, as the template's `CMakeLists.txt` has it, and puts its cases in
`test/compile_warn/`.

`_NODISCARD` is `[[nodiscard]]` wherever the compiler has it, chosen by `__has_cpp_attribute`
rather than by `__cplusplus` (CodingStyle FN-10).

- **Why:** GCC, clang and avr-gcc 7.3 have `[[nodiscard]]` in C++11 already, and GCC's
  `warn_unused_result`, which the macro was before C++17, made every example of MaxMatrix 10 to
  30 bytes of flash larger on the Uno; with `[[nodiscard]]` they are as without the marks, to
  the byte. clang reports the attribute before C++17 only under `-Wpedantic`, which the template
  does not turn on.
- **A cast to `void`** now silences the warning on every compiler the template builds with, so
  none reports one any more; FN-10 keeps `Discard()` all the same, as a cast does not say that
  the drop is meant, and the macro still falls back to `warn_unused_result` where a compiler
  lacks the attribute.

On the update: nothing to do; a result dropped through a cast that avr-gcc reported before no
longer fails, so review looks for one (ROADMAP C-3).

`make coverage` fails unless the tests reach every line, branch and condition of `src/` (C-7, idea
I-12 before).

- **Conditions, MC/DC:** with GCC 14 and later the coverage build adds `-fcondition-coverage`,
  which shows whether each condition of a decision turns its outcome alone; gcovr counts them
  beside the lines and branches. Another compiler gets a warning when CMake configures: the
  conditions are then not checked.
- **A figure that fails:** TS-4 of `docs/Testing.md` asked for every line and branch, and review
  checked it; now gcovr fails below 100 % of each. An exclusion stays as it was,
  `GCOVR_EXCL_LINE: ` and its reason, and `GCOVR_EXCL_BR_LINE: ` takes the conditions of its
  line along with the branches.
- **What was missed:** the terminal lists the lines of each file, and of the branches; gcovr
  names no line for a condition, as it counts one as reached once either of its outcomes is, so
  the HTML report in `build/coverage/html/` marks those.

On the update: `make coverage`, and so `make check`, fails where the tests miss something they
missed before without a word. MaxMatrix, measured first, missed 6 lines, 9 branches and 11 of
394 conditions, and closed them before taking this.

`make fuzz`: fuzzers on libFuzzer, under ASan and UBSan, part of `make check` and of CI (I-10).

- **A fuzzer is `test/fuzz/<name>_fuzz.cpp` or `<Class>Fuzz.cpp`,** defining
  `LLVMFuzzerTestOneInput()`. `add_fuzzers()` of `cmake/checks.cmake` builds each against the
  library of the default variant when `<PREFIX>_FUZZ` is on, which the new preset `fuzz` turns on,
  by clang into `build/fuzz/`; the library is instrumented as well, as libFuzzer steers by the
  coverage of what it reaches.
- **`tools/fuzz.sh` runs them side by side, `FUZZ_SECONDS` each, 60 if not set,** each in a folder
  of its own below `build/fuzz/work/`, going on from the corpus the last run left, and starting
  from the seeds in `test/fuzz/corpus/<Name>/`, with `<Name>.dict` and `<Name>.options` beside the
  source where there are. What failed is named with the file that replays it.
- **CI:** a job `fuzz` in `static-analysis.yml`, which keeps the corpus between runs and uploads
  what failed; clang-tidy reads the fuzzers with the database of the preset `fuzz`.
- **The skeleton has one:** `clamp_fuzz.cpp` for a library, `BlinkerFuzz.cpp` for a firmware, with
  a `test/fuzz/.clang-tidy` that lets a fuzzer cut its input by offsets. Testing.md has the rules
  TS-28 to TS-31 (TS-24 to TS-27 until the next version, where three of them were taken).

On the update: `make check` runs `make fuzz`, which has nothing to run until the project adds
`add_fuzzers(DIRECTORY ${CMAKE_SOURCE_DIR}/test/fuzz LIBRARY <namespace>_default)` to its
`CMakeLists.txt`, which the update does not touch, and a fuzzer to `test/fuzz/`, with the
`.clang-tidy` of the skeleton's beside it.

`make stack`: the deepest stack of every program on an AVR, against the RAM it leaves free (W-11).

- **`tools/avr_stack.py`, out of Wordclock's `avr-stack.py`:** the deepest path from `main()` and
  the static constructors, plus the deepest interrupt handlers that can be on the stack at once,
  from the call graphs avr-gcc writes beside each object, and library code by its disassembly;
  against the part's RAM less `.data` and `.bss`. It refuses recursion, a call through a pointer,
  a frame of dynamic size and `malloc()`, each of which would make the sum a lower bound.
- **Made general for any AVR:** a return address of three bytes on a part with more than 128 KiB
  of flash, as the ATmega2560; one handler at a time on a classic AVR, and a handler that sets
  the interrupt flag refused, two on the megaAVR 0 and Dx series; the RAM from `RAMSTART` and
  `RAMEND`, which every part's header defines.
- **A call into libgcc the graph does not list is counted:** avr-gcc calls its helpers, as
  `__udivmodsi4` for a division of 32 bits, after it wrote the graph, so each function's own
  instructions are read for them. Wordclock's tool, which lacks this, comes out one byte short on
  its own image: 628 bytes against 629, through `__udivmodqi4` below `SetPixel`.
- **`cmake/toolchains/avr-gcc.cmake` compiles with `-fstack-usage -fcallgraph-info=su`,** which
  change no byte of the code; `tools/lib/clang_database.py` drops the second for clang.
- `tools/stack.sh` walks every program of every AVR target CMake builds, in each variant, and
  says so where there is none: arduino:avr's avr-gcc 7.3 writes no call graph.

On the update: `make check` runs `make stack` as well; for an Arduino library it has nothing to
add up and says so.

A project can be a firmware: `kind: firmware` makes an image of its own for each target rather
than a library with examples, the third step of E-1.

- **`kind`, a question of `copier copy`:** library, the default, or firmware. A firmware has its
  portable code in `src/`, a folder per module, tested on the host, and what each target needs
  beside it in `platform/<name>/`; `PLATFORM` in `CMAKE_DEFINES` of `tools/project.sh` says
  which. It is built by CMake with a toolchain file as gnu++17, as `arduino` is a library's
  question; its skeleton is a module, `Blinker`, its test, and `platform/avr/main.cpp`, which
  counts milliseconds with a timer of a classic AVR or of the megaAVR 0 and Dx series. No
  SelfCheck: an image runs as long as the part has power.
- **What a target builds is named by its build system:** `target_programs` prints the examples
  of a library or the image of a firmware; CMake writes them into `programs.txt` of its build
  folder, and the ELF files go into `programs/` rather than `examples/`. The table of sizes is
  headed `Image` for a firmware, still `Example` for a library.
- **`platform/` is read as `examples/` is:** formatted and checked by `make lint`, read by
  clang-tidy with the target's flags and by clangd through `build/tidy/clangd`, with a
  `.clang-tidy` of its own that lets an interrupt routine share a global and a register take the
  datasheet's numbers.
- copier refuses `arduino=true` for a firmware.
- **The SelfCheck of a library of CMake alone passes clang-tidy on a Dx part:** #37's compiled
  there, but clang-tidy reported `<avr/sleep.h>`, which clang does not know for a Dx part, a
  register read through avr-libc's union, and `<avr/sfr_defs.h>` unused. It now sleeps only where
  simavr runs it, on a classic AVR, writes the flat `USART0_BAUD` and its bits without `_BV`.
  `tests/check.sh --no-arduino --targets` builds and reads it for an AVR128DA48 as a third target.

On the update: nothing for a library.

A library need not be an Arduino library: `arduino: no` makes one of C++ and CMake alone, built for
its targets by avr-gcc with a toolchain file, the second step of E-1.

- **`arduino`, a question of `copier copy`:** yes, the default, makes the Arduino library it always
  made. No makes a library without `library.properties`, without the mock of the core in
  `test/mock/`, and with its examples as programs, `examples/<Name>/<Name>.cpp` with a `main()`;
  SelfCheck writes to the first USART itself, of a classic AVR as simavr runs it or of the
  megaAVR 0 and Dx series. copier then asks for the part and its clock, `mcu` and `f_cpu`, in
  place of the board and the core.
- **`cmake`, the second build system:** a target with `BUILD_SYSTEM=cmake` is `CMakeLists.txt`
  configured with the toolchain file `CMAKE_TOOLCHAIN` and the definitions `CMAKE_DEFINES` of
  `tools/project.sh`, one build folder per variant, the variant's flags in `VARIANT_FLAGS`, as
  MinSizeRel and with warnings as errors. Cross-compiled, `CMakeLists.txt` builds each example as
  `examples/<Name>.elf`, the library compiled into it. The template brings
  `cmake/toolchains/avr-gcc.cmake`, for avr-gcc and avr-libc from apt, which
  `.devcontainer/apt-packages.txt` names for such a library.
- **clang-tidy reads a CMake target as the target:** `tools/lib/clang_database.py`, out of
  Wordclock's `cross-clang-tidy.py`, rewrites GCC's database for clang, with the target, the
  compiler's own include folders and without GCC's own flags. `make headers` compiles each header
  with the target's own compiler, from the database CMake wrote.
- **What a build system does is a function of its own:** `target_setup`, `target_build`,
  `target_elf`, `target_sizes` and `target_database` in `tools/common.sh` call those of
  `tools/lib/arduino_cli.sh` or `tools/lib/cmake.sh`; `make examples` fails as well where a build
  that passed left no ELF file of an example.
- **CI follows the build systems:** the action `arduino-setup` is now `target-setup`, which
  installs arduino-cli only where a target is built by it (`tools/setup.sh --systems`).
  arduino-lint runs where there is a `library.properties`, and `release.yml` takes the version
  from `project()` of `CMakeLists.txt` where there is none.

On the update: an Arduino library has nothing to do; its workflows name `target-setup` after the
update, and `.github/actions/arduino-setup/` goes.

A project is built for one target or several, each with its build system: the first step of E-1,
which brings CMake and PlatformIO as build systems beside arduino-cli, and firmware beside the
library.

- **`TARGETS` in `tools/project.sh`:** the targets a project is built for, each with its own
  board, core and simavr MCU through `target_settings()`, and its `BUILD_SYSTEM`, of which
  arduino-cli is the first. `make setup`, `examples`, `self-check`, `tidy`, `cppcheck` and
  `headers` walk them all. A project that names no target has one, `board`, with the settings it
  always had, and nothing changes for it: its table of sizes keeps its columns, and a target
  name joins them only where there are two.
- **The arduino-cli functions in `tools/lib/arduino_cli.sh`:** `compile_example`, `elf_of`,
  `avr_gcc_bin_dir` and `list_examples` keep their names, so a `check_elf()` that calls them, as
  Utl's does, works as before; `select_target()` has set FQBN and the rest for the target.
- **New places in `build/`:** a target's builds in `build/targets/<target>/<variant>/`, its
  compilation database in `build/tidy/targets/<target>/<variant>/`. clangd reads the examples'
  through `build/tidy/clangd`, which points to the first target's, and `make headers` takes the
  list of databases from `build/tidy/databases`.
- **`tests/check.sh --targets`** makes the project for an Uno and a Mega, one core and both run
  in simavr, and the template's CI checks it beside the project of one target.

On the update: nothing to do. A script of the project's own that reads `build/<variant>/` or
`build/tidy/default/` reads the new places; one that sources `tools/common.sh` finds the first
target selected.

## v0.6.1

- **`house-braced-var-init` leaves a text in a C array alone:** `char const kName[] = "font";`
  keeps its `=`, as T-20 writes it. v0.6.0 reported it, and its fix-it, `kName[]{"font"}`, was
  then reported by `modernize-avoid-c-arrays`, whose `AllowStringArrays` lets only the `=` form
  through.

On the update: a project that took v0.6.0's fix-its for such arrays writes them with `=` again,
or `make tidy` reports them under `modernize-avoid-c-arrays`.

## v0.6.0

Braced initialization (CodingStyle.md T-3) is checked everywhere, not only in a constructor's
member initializer list.

- **`house-braced-var-init`, a second check of our own:** a variable or a data member's default
  written with `=` or parentheses is reported: local, global, `static`, a static data member, the
  variable of a `for` or of a condition, and with `auto` as well. Where braces keep the meaning,
  its fix-it writes them: `int count = 0;` becomes `int count{0};`, `Point p = {1, 2};` and
  `Point p = Point(1, 2);` become `Point p{1, 2};`. It reports without a fix-it where an argument
  narrows, where the type is a template's parameter, and where `T x = value;` initializes a class
  with an `explicit` constructor, which braces would consider; and not at all where braces would
  choose a `std::initializer_list` constructor, or for `auto list = {1, 2};`. A parameter's
  default, the variable of a range-based `for`, a structured binding and a lambda's capture are
  left alone. It holds C++11 and C++17 alike, whose trees of the same initialization differ.

On the update: `make tidy` reports every initialization with `=` or parentheses that a project
has. Most have a fix-it, which `clang-tidy --fix` applies with the module loaded; the rest want
the conversion written out, or a `NOLINT` naming T-3 and the reason.

## v0.5.2

`make check` takes minutes fewer: the tests run side by side, and clang-tidy reads one file per
core.

- **The tests run side by side:** the Makefile exports `CTEST_PARALLEL_LEVEL`, the number of
  cores unless the environment sets it, so that ctest runs as many tests at a time as there are
  cores, in every target that runs it. A project's tests wait on the clock and on ports as much
  as on a core: MaxMatrix's 1646 took 10 s rather than 94, each time `make check` runs them. A
  test that needs something to itself, as a port, says so with `RESOURCE_LOCK`.
- **clang-tidy reads one file per core:** `tools/tidy.sh` runs it through `run-clang-tidy.py`,
  which the pinned clang-tidy brings and which prints the findings of a file together. It reads
  every file of the database it is given, so `tidy.sh` writes one of the files to read alone,
  in `build/tidy/selected/`, and a file the database lacks still fails rather than going
  unread. In MaxMatrix, `make tidy` took 387 s rather than 529: the rest was one test file of
  2000 lines, which clang's static analyzer read for two minutes in each variant. Split into a
  file per header, as TS-5 asks (MaxMatrix #83), it took 130 s.

On the update: nothing to do, unless the tests of a project share something without saying so,
as a port or a file: they get a `RESOURCE_LOCK` first, or fail now and then.

## v0.5.1

A project's CI gets its Ubuntu packages when the runners' mirrors do not answer: on 2026-11-11
they reached no server of Canonical for hours, and every job that installed from apt failed.

- **apt-get update moves off a mirror that does not answer:** `.github/actions/apt-install`
  takes Azure's mirror out of the runner's list from the second attempt at `apt-get update`, as
  it did for the downloads already, so that apt goes on to archive.ubuntu.com, and the third
  attempt goes to mirrors.edge.kernel.org, one of Ubuntu's listed mirrors that Canonical does
  not run; apt checks the archive's signature whichever mirror serves it. On 2026-11-11 the
  runners reached no server of Canonical for hours, and every CI job that installed from apt
  failed before it built anything; kernel.org's mirror answered at once. The template's own CI
  installs through the action now, so that it tries a change to it first.

On the update: nothing to do. `.github/actions/apt-install` comes from the template, and
`copier update` replaces it unless the project changed it.

## v0.5.0

The scripts in `tools/`: in order, one language fewer, the indenter of the Doxygen blocks
tested, and a failure no longer hidden in a list of files. And what MaxMatrix, the second project
to come onto the template, needs of it: code of its own on the host checked as the library is,
and clang-tidy reading each variant with the libraries it includes.

- **clang-tidy reads a variant with the libraries it includes:** `tools/tidy.sh` has arduino-cli
  write the board's compilation database once for each variant, with its defines, rather than
  once for all with the defines added after. arduino-cli finds the libraries a sketch needs by
  its includes, and one that only a variant includes, as MaxMatrix's SPI under
  `MAXMATRIX_USE_SPI`, had no include folder in the database: clang-tidy stopped at
  `'SPI.h' file not found`.
- **Code of the project's own on the host:** `HOST_CODE` in `tools/project.sh`, the folders of
  code that runs on the host beside the library, as a simulator or a tool, built by
  `CMakeLists.txt`. `make lint` formats and checks them as `src/`, and `make tidy` reads them
  with the tests. A name that is no folder fails both. Empty by default.
- **`tools/` holds what `make` calls, `tools/lib/` what those scripts call:** `doc_indent.py`,
  which `lint.sh` runs, and `tidy_module.sh` with the module's sources in `tidy_module/`, which
  `tidy.sh` builds. `tools/README.md` says what each file is, and when a script is shell or
  Python. `common.sh` stays where it is, as a project's own scripts source it.
- **`tools/lib/doc_indent.py` instead of `tools/doc_indent.pl`:** the scripts are shell, which
  drives the tools, and Python, which reads and writes data; the Perl script was the one that
  nothing checked. ruff reads it now, and the template needs Perl no more. It indents what the
  Perl script indented, compared on every source and on 3000 generated blocks, with four
  exceptions, each a fix:
  - the width is counted in characters, as clang-format counts it, not in bytes: a line with
    umlauts that fits 80 columns is no longer broken;
  - a block ends where `*/` stands, also after the text of a line; before, the block went on to
    the next line that started with `*/`, and so took in the comments after it;
  - an example, `\code`, that is not closed ends with its block; before, the blocks after it
    were taken for code and left as they were;
  - a backtick that opens no code span stays; it was dropped, as was the closing one of a
    `\param` whose name is a code span.
- **Its cases:** `tests/doc_indent/`, which `tests/doc_indent.py` checks in the template's CI:
  `--fix` makes the expected file of each, `--check` fails exactly where `--fix` changes
  something, and a second `--fix` changes nothing.
- **shellcheck's check of masked returns:** `.shellcheckrc` turns on
  `check-extra-masked-returns` (SC2312). `mapfile -t files < <(git ls-files ...)` never saw git
  fail: the list was empty, and the check over it passed. A list of files comes from
  `list_files` in `tools/common.sh` now, which fails where git fails or no file matches; the
  output of every other command goes into a variable before it is used.
- **The template's own Python scripts are read by ruff** in its CI, with the rules of
  `pyproject.toml`.

On the update: a file of the project's own that names `tools/tidy_module.sh`,
`tools/tidy_module/` or the indenter by its old path names `tools/lib/` now; the template's files
move with the update. A hook in `tools/project.sh` that reads a command's output through
`< <(...)` or `$(...)` as an argument is reported by `make lint` now; give the output a variable
first, as the template's scripts do. A project that added exceptions of its own at the end of the
`Checks` of `.clang-tidy` gets a conflict there, as the note on `house-*` below them names the new
path: keep the project's lines and the template's note.

## v0.4.0

- **Ubuntu packages of the project's own:** `.devcontainer/apt-packages.txt`, one or more per
  line, which the Dockerfile installs into the dev container. The action `apt-install` takes it
  as `file:`, beside `packages:`, and the jobs of `ci.yml` and `static-analysis.yml` that build
  with CMake install it as well, so that CI has what the container has. The template writes the
  file once, empty; it is the project's, and an update leaves it alone.
- **Settings of the reference of the project's own:** `Doxyfile.project`, which `Doxyfile`
  includes at its end, so that `INPUT +=` adds a page or `PREDEFINED +=` the switch under which
  more of the API is compiled. The template writes it once; it is the project's.
- **Coverage of a target in a subdirectory:** `tools/coverage.sh` took the notes of a target that
  `add_subdirectory()` adds, as MaxMatrix's control program, for those of a deleted source, as it
  looked for the source in the root; it removed them, and gcovr failed on the counts left
  without. It finds the source in its subdirectory now.

On the update: rebuild the dev container. A project that installed packages of its own in a
workflow of its own can list them in `apt-packages.txt` and pass `file:` instead.

## v0.3.1

What the first update to v0.3.0, Utl's, found in the limits of a function's size.

- **The cognitive complexity of a test leaves GoogleTest's macros out:** `EXPECT_` and `ASSERT_`
  expand to an `if` and an `else` each, so a test without a branch of its own counted 20 and
  failed the limit of 15. `test/.clang-tidy` sets `IgnoreMacros`; a test's own branches still
  count.
- **SelfCheck has no limit of lines, as a test has none:** `examples/SelfCheck/.clang-tidy`. It is
  the test on the target, and a check of many cases is long but flat; its parameters, nesting and
  complexity keep the library's limits.

On the update: `test/` and `examples/SelfCheck/` are the project's, and an update leaves them
out. Take `test/.clang-tidy` and `examples/SelfCheck/.clang-tidy` from a new copy; this holds for
the update to v0.3.0 as well, whose `LineThreshold: none` for tests is in that `test/.clang-tidy`.

## v0.3.0

How the code is written and tested, for a person and for a coding agent; checks of our own as a
clang-tidy module; the README's sizes checked against the build.

- **The README's table of flash and RAM checked against the build:** `make sizes`, part of
  `make check` and of CI, compares the table between `<!-- sizes -->` and `<!-- /sizes -->` in
  README.md with the one the last `make examples` measured, byte for byte, as CI and the dev
  container compile with the same pinned core; `make sizes FIX=1` writes it in.
  `tools/compile_examples.sh` writes its table to `build/sizes.md` when every example compiles.
  A README without the block has nothing to check.
- **Checks of our own, as a clang-tidy module:** `tools/tidy_module/`, the module `house`, which
  `tools/tidy_module.sh` builds and `tools/tidy.sh` loads; `.clang-tidy` turns on `house-*`. The
  first check, `house-braced-member-init`, holds a constructor's member initializer list to braced
  initialization, with a fix-it where braces keep the meaning: reported without one where an
  argument narrows or the type is a template's parameter, and not at all where braces would choose
  a `std::initializer_list` constructor. The template's own cases are in `tests/tidy_module/`.
- **LLVM's headers in the dev container and in CI**, which the module is compiled against:
  `.devcontainer/llvm-headers.sh` from apt.llvm.org, at the major version `ARG LLVM_MAJOR` of the
  Dockerfile names; the action `llvm-headers` in `static-analysis.yml`.
- **cppcheck reads `__has_include` in C++11:** `tools/cppcheck.sh` passes
  `-D__has_include(x)=1`, as cppcheck knows it from C++17 only and stopped at it with a syntax
  error, where GCC and Clang accept it in every standard.
- **git signs in to GitHub through gh**: the dev container's `postAttachCommand` runs
  `gh auth setup-git` on every attach, so that `git push` takes gh's token, whose login stays in
  its volume, instead of VS Code's helper, which opens a window on the host. Without a login it
  does nothing.
- **`docs/CodingStyle.md`: how the code is written**, each rule with an id and what checks it:
  files, functions, types, classes, memory on the microcontroller, errors, names, suppressions.
  The C++ Core Guidelines, MISRA C++:2023 and the Google style, in that order; where it departs
  from Google, and why. Template parameters are named for their role, not `T`.
- **`docs/Testing.md`: how the code is tested**: which of the three kinds of test proves what,
  how a test is named and written, what the mock of the core may do, and what SelfCheck checks.
- **Rules for every target, and a profile per target**: CodingStyle.md holds for any target from
  an 8-bit microcontroller to the host; `docs/targets/avr.md` holds what the AVR alone needs, as
  text in flash, its critical sections and its registers.
- **An expression does one thing** (CodingStyle.md T-18): a computation or condition of several
  steps is split into named steps.
- **More rules in CodingStyle.md**: the promotion of a narrow type to `int`, widened before the
  arithmetic (T-19); arrays that know their size (T-20); a `char` widened through `unsigned char`
  (T-21); swappable parameters as types of their own (FN-16); a member that must exist as a
  `reference_wrapper` by M-3 (FN-15); a `switch` over an `enum class` that handles an unnamed
  value after it (T-15); objects of static storage made when compiling (M-5); constants in a
  header whose address is taken (M-4); pointer casts across targets (T-9); no downcast (M-2); no
  `virtual` for a test (C-6); no cycle of includes (F-14); examples fit to ship (F-15); reserved
  names; and how a suppression is reasoned (S-1, S-4, S-5).
- **`Discard()`** in `attributes.h`, for a result dropped on purpose (CodingStyle.md FN-10): before
  C++17 GCC warns through a cast to `void`, clang does not, so the cast passed on the host and
  failed for the target.
- **More rules in Testing.md**: the tests follow the documentation, and an exclusion from coverage
  says why, which `tools/coverage.sh` checks (TS-4); every test passes under the sanitizers
  (TS-24); arguments outside the contract (TS-25); calls in the wrong order and every transition
  of a state machine (TS-26); a table of what differs between host and target.
- **Logical constness** (CodingStyle.md FN-11): a function is `const` when it leaves unchanged
  what a user sees, the pin, register or buffer it controls through a pointer included; one that
  writes a register through a member pointer is not `const`, though it compiles as one.
- **Reuse before writing** (CodingStyle.md M-3): what the project has, then the standard library
  where every target has it, then a library like it such as the ETL or Utl; only what none has
  is written, once and for reuse.
- **Files grouped in folders**, a folder per module with header and source side by side, and
  `test/` mirroring `src/`; a test of `RingBuffer.h` is `RingBufferTest.cpp`, which clang-format
  and cpplint now take for the header's test. CMake finds sources and tests in every folder.
- **`docs/Misra.md`: MISRA C++:2023 rule by rule**, what covers each and where the project
  deviates; a draft, to be checked against the standard.
- **The size of a function is limited**: 40 lines of body, 4 parameters, 3 levels of nesting, a
  cognitive complexity of 15; a test has no limit of lines.
- **`{namespace}/attributes.h` in the skeleton**: `PREFIX_NODISCARD`, `[[nodiscard]]` from C++17
  and GCC's `warn_unused_result` before it; the skeleton's functions use it. A project made
  before takes the file from a new copy.
- **Integers of fixed width in `src/`**, a loop counter among them (CodingStyle.md T-1).
- **`AGENTS.md` for a coding agent**, which any agent reads, and `CLAUDE.md`, which imports it for
  Claude Code: what to read before writing code, and what to run after.

On the update from v0.2.1:

- Rebuild the dev container, for LLVM's headers and for gh's sign-in.
- `make tidy` may now report what passed before. A member initializer written in parentheses:
  `tools/tidy.sh` applies nothing, but clang-tidy's `--fix` swaps the parentheses where it says
  so. A function that is too large: split it, or suppress the finding with its reason.
- `CMakeLists.txt` is the project's and is not updated: to build a module in a folder of its own,
  take its two `file(GLOB_RECURSE ...)` lines and the `list(FILTER ...)` from a new copy.
- Notes of the project's own for an agent go at the end of `AGENTS.md`.
- A table of flash and RAM in the README is checked once it stands between `<!-- sizes -->` and
  `<!-- /sizes -->`; `make examples` and `make sizes FIX=1` write the measured one in.

## v0.2.1

- `tools/coverage.sh` fails when the tests left no counts, rather than reporting 0 of 0 lines.

On the update from v0.1.0: remove `build/` once. The presets name the compiler now, and CMake
makes a build directory configured with another one anew, dropping the preset's options with
the old cache: `--coverage` and warnings as errors went missing without a word.

## v0.2.0

The workflow as Wordclock grew it: one way in, warnings as errors in CI only, one pinned
environment for the Python tools.

- **A Makefile names every build and check.** `make` lists them, `make check` is what CI runs,
  `make lint` the checks of seconds. Every step of every workflow is one of its targets. A
  project's own targets go into `tools/project.mk`; one added to `PROJECT_CHECKS` is part of
  `make check`.
- **Warnings are errors in CI and under `make check`, not in a developer's build:** the `ci-`
  presets turn on `CMAKE_COMPILE_WARNING_AS_ERROR`, chosen by `STRICT`, which `CI=true` sets.
  `cmake/checks.cmake` no longer adds `-Werror`.
- **The tests a second time by clang:** the preset and target `clang`, and a CI job.
- **Every header of `src/` compiled on its own**, for the host and for the board:
  `make headers`, `tools/self_contained_headers.py`.
- **The Python tools pinned in `pyproject.toml` and `uv.lock`**, run with `uv run --frozen`:
  clang-format, clang-tidy, cpplint, gcovr, shellcheck, actionlint, ruff and copier. The
  template's Dependabot keeps them and the actions current. ruff reads the Python scripts.
- **CI:** `static-analysis.yml` beside `ci.yml`, each with its badge; `release.yml` publishes a
  tag whose checks pass and whose version is that of `library.properties`, with the library as a
  `.zip`; `permissions: contents: read`; composite actions `apt-install` (cached, a stalled
  mirror retried), `uv-sync` and `arduino-setup` (arduino-cli at the Dockerfile's version, the
  core cached).
- `make arduino-lint` checks what git has, not the working tree with its `.venv`.
- The dev container installs clang, and syncs the Python tools when it is created.

On the update: move a project's own steps of `ci.yml` into a workflow of its own, and its own
commands into `tools/project.mk`. `.venv/` is ignored now; a `uvx` call of a project's own
script becomes `uv run --frozen`.

## v0.1.0

The template, out of Utl's checks, CI and dev container, made general:

- What is the project's lies in `tools/project.sh`: the board, the core, the variants, and the
  hooks `variant_flags()`, `prepare()` and `check_elf()`. `tools/setup.sh` installs the core and
  runs `prepare()`, in the dev container and in CI.
- clang-tidy adds the C++ Core Guidelines and CERT, without the aliases of checks that are on
  and without what the AVR cannot have; each exception says why.
- cppcheck beside clang-tidy, from MaxMatrix: `tools/cppcheck.sh`. A project whose code
  cppcheck cannot parse sets `CPPCHECK=0`, with the reason.
- The host build warns with `-Wconversion -Wsign-conversion -Wshadow` as well, from
  `cmake/checks.cmake`.
- `.editorconfig`, from MaxMatrix.
- `cppcoreguidelines-special-member-functions` accepts a class that deletes its copy without
  declaring its moves; `test/.clang-tidy` lets a test cast as `F()` does and keep globals.
- The starting point of a new library, `src/`, `test/` and the examples, comes only with
  `copier copy` and the answer `skeleton`; a project brought in answers no.
