# Roadmap

Where the template and the projects made from it are going: what is done, what comes next, and
the ideas not yet decided. The open items carry an id, so that a commit, a pull request or a
discussion can name one. A done item moves to its milestone's list; `CHANGELOG.md` says what
each version of the template brings.

## Milestones

### M1 - The template, v0.1.0 (done, 2026-11-08)

Utl's checks, CI and dev container, made general, with copier to make and update a project.
See `CHANGELOG.md` for what it brings beyond Utl: the C++ Core Guidelines and CERT in
clang-tidy, cppcheck, `-Wconversion`, the warnings an IDE such as CLion reports, and
`tools/project.sh` for what is the project's.

### M2 - Utl on the template (done)

| Id | Item | Status |
|---|---|---|
| T-1 | Bring Utl in with `copier copy --overwrite`; its variants `ram`, `flash`, `checked`, the plugin `avr-flash-vtbl` and the Keypad workflow into `tools/project.sh` and hooks | done, Utl #52 |
| T-2 | Fix what the new warnings find in Utl: `-Wconversion`, `-Wsign-conversion`, `-Wshadow`, about ten places | done, Utl #52 |
| T-3 | Answer the new Core Guidelines findings in Utl: `reinterpret_cast`, union access, special members, macros; each fixed or NOLINT with its reason | done, Utl #52 |
| T-4 | `CPPCHECK=0` in Utl until cppcheck parses `src/utl/array.h:181`, which 2.19 and 2.22 cannot: a pack expansion of `decltype` in a qualified default template argument before `>>`. Utl gives it an alias of its own, `internal::BracedFrom<T, Ts...>`; `tools/cppcheck.sh` defines `__has_include`, which cppcheck knows from C++17 only | done: [reported](https://sourceforge.net/p/cppcheck/discussion/general/thread/2b84ff7b0e/) 2026-11-10, accepted as [#15192](https://trac.cppcheck.net/ticket/15192), cppcheck on in Utl #54; the alias can go once a release fixes it |
| T-5 | `tools/docs.sh` failed silently on a log without a warning: fixed in the template, comes with T-1 | done |
| T-6 | Utl on v0.2.0 with `copier update`: the first update a project takes; the Keypad check into `tools/project.mk` | done, no conflict |

### M2b - Wordclock's workflow, v0.2.0 (done but W-11)

What Wordclock (AndreasBur/Wordclock) grew on 2026-11-06 and 07, into the template, and from
there into Utl with `copier update`: the first update a project takes, and so the proof that the
mechanism carries.

| Id | Item | Status |
|---|---|---|
| W-1 | One way in: a Makefile that names every build and check, `make` lists them, `make check` is what CI runs and `make lint` the checks of seconds; every step of every workflow is one of its targets | done, v0.2.0 |
| W-2 | Warnings as errors in CI and under `make check`, not in a developer's build: `ci-` presets with `CMAKE_COMPILE_WARNING_AS_ERROR`, chosen by `STRICT`, which `CI=true` sets | done, v0.2.0 |
| W-3 | One pinned Python environment, `pyproject.toml` and `uv.lock`, for clang-format, cpplint, clang-tidy, gcovr, shellcheck, actionlint and ruff, the same in the image and in CI, instead of a pin per `uvx` call | done, v0.2.0 |
| W-4 | Composite actions: `apt-install`, the downloads cached and a stalled mirror retried; `uv-sync`, uv at the Dockerfile's version | done, v0.2.0 |
| W-5 | Dependabot for the actions and `uv.lock`, weekly, a week's cooldown | done, v0.2.0 |
| W-6 | `permissions: contents: read`; `ci.yml` callable (`workflow_call`), and `release.yml` on a tag: CI passes, the tag matches `version=` of `library.properties`, the release is published | done, v0.2.0 |
| W-7 | `static-analysis.yml` of its own, beside `ci.yml`, for a badge of its own: clang-tidy, cppcheck, the Doxygen blocks | done, v0.2.0 |
| W-8 | The host tests a second time with clang, as a preset | done, v0.2.0 |
| W-9 | Every header compiled as the only include of an empty file (`self-contained-headers.py`), per target | done, v0.2.0 |
| W-10 | The sizes the README states checked against the build (`documented-sizes.py`); Utl's table of flash and RAM | done, v0.3.0: `make sizes`, the table between `<!-- sizes -->` markers, exact; Utl's table gets the markers with its next `copier update` |
| W-11 | The AVR's deepest stack against the RAM it has (`avr-stack.py`), for an Arduino sketch | done for a target CMake builds (`make stack`, E-1 step 3b); not for arduino-cli, whose arduino:avr brings avr-gcc 7.3, and `-fcallgraph-info` came with GCC 10. A call through a pointer reaches every function whose address the program takes, as `-Wl,--emit-relocs` keeps them, narrowed by the rules of the project's `tools/stack.toml`; what each rule cuts is kept in `tools/stack_cuts.txt` and checked, so that a change of the programs that changes it fails |
| W-12 | ruff over the Python scripts, with the checks that answer "is this wrong" | done, v0.2.0 |
| W-13 | A CLAUDE.md of the conventions every project shares, from Wordclock's and Utl's: `AGENTS.md`, `docs/coding-style.md` | done, v0.3.0 |

### M2c - A dev container that starts in seconds (measured; D-1 later)

A rebuild builds the whole image on the developer's machine: the base image, apt, arduino-cli,
uv, clangd. Every project builds the same image again, and every machine does.

| Id | Item | Status |
|---|---|---|
| D-1 | One image for every project made from the template, built by the template's CI on each tag and pushed to ghcr.io; `devcontainer.json` names it by the template's version, so a rebuild pulls it, and `copier update` moves it on | later: D-3 found it saves only the Dockerfile's part of a cold rebuild, 15 s on a runner, and nothing of a warm one, against a build per tag, two architectures and the site variant. Taken up where a developer's Rebuild Without Cache takes minutes more than a Rebuild Container |
| D-2 | What differs per project stays out of the image: the Arduino core in its volume, the project's hooks in `postCreateCommand`; a site variant (the internal base image) builds on top of the shared image | later, with D-1 |
| D-3 | Measure first: a rebuild now, cold and warm, and with the pulled image, so that the gain is a number | done, 2026-12-07, on a GitHub runner (ubuntu-24.04), with the WSL2 variant of a library made from v0.25.0: the base image pulled in 15 to 33 s; the Dockerfile above it, cold, 15 s, `apt-get install` 7.5 of them and the LLVM headers 1.9; the first start with empty volumes, `postCreateCommand` included, 17 s; Rebuild Container 3 s; Rebuild Without Cache 13 s; a start from a present image 3 s. The base image is 821 MiB packed and 2119 unpacked, what the Dockerfile adds 107 and 293: the image of D-1 would bring about as many bytes from a registry as the build fetches from apt and GitHub, and the base image stays the bulk of a cold start. Not measured: a developer's machine, where only Rebuild Without Cache against Rebuild Container would show a gain |

### M3 - The other projects (done but R-4, R-5)

| Id | Item | Status |
|---|---|---|
| R-1 | MaxMatrix: bring in; take into the template what it does better (`cross-clang-tidy.py`, the apt cache of `apt-install.sh`, the Wokwi simulation). On coding-style.md: clang-format once (Google, `const` already right), its classes from the prefix `MaxMatrix` into a namespace, as a library's are (F-9); its file names stay (F-3) | done: on the template at v0.5.1 (MaxMatrix #75); the apt cache came with v0.2.0, clang-tidy per variant with its libraries and `HOST_CODE` with v0.5.0; the Wokwi simulation stays its own (`tools/wokwi.py`) |
| R-2 | XmegaTimer: bring in; ATxmega E5 with a third-party core (`ARDUINO_BOARD_URLS`), no simavr (`SIMAVR_MCU=""`) | done, XmegaTimer #2; its default branch `main` since 2026-11-12 |
| R-3 | TimerTwo: bring in, or retire it if Utl or the ETL covers it | done: on the template at v0.5.1 (TimerTwo #10) and retired: v2.0.0 points to AtmegaTimer, made from the template, and leaves the Library Manager to it (TimerTwo #9, #11) |
| R-4 | Wordclock (AndreasBur/Wordclock): a firmware for ESP32-S3, RP2350 and AVR128DA48 with a simulator, `firmware/` portable and `platform/<target>/` per port, built by CMake and PlatformIO. The model of the template's firmware flavor (E-1) and of its tools (`avr-stack.py`, `documented-sizes.py`, the fuzzing); profiles for AVR-Dx, ESP32-S3 and RP2350 in `docs/targets/`. On coding-style.md: clang-format once, `const` right, `byte` to `uint8_t` or `etl::byte` (T-17), `firmware/inc/` and `firmware/src/` into a folder per module (F-12), its file names and the global namespace stay (F-3, F-9). The default branch from `master` to `main`, as the template's and the other projects' are, with what names it: the triggers of `ci.yml` and `static-analysis.yml`, the badges of the README, "Delivering a change" in CLAUDE.md | open. Done: `src/` a folder per module and `platform/<target>/` (F-12), clang-format once with `const` right, the default branch `main` with its badges and CLAUDE.md (the triggers keep `master` beside `main`, as the template's own do), and the template at v0.25.0. Left: `byte` to `uint8_t` or a type of a byte (T-17), 1717 places, for which Wordclock's `.clang-tidy` turns `house-arduino-byte` off until a pull request of its own; and the profiles of AVR-Dx, ESP32-S3 and RP2350 in the template's `docs/targets/`, which holds `avr.md` alone |
| R-5 | simavr runs AtmegaTimer's Timer1 in CTC with ICR as its top, which LedCube takes for the Mega (its U-6): Ubuntu's 1.6 and simavr's own branch took OCR1A as the top and raised no interrupt at it, so `make self-check` saw no callback. Fixed in a fork, offered to simavr as buserror/simavr#620; the dev container and CI build it from the fork at a pinned commit (`.devcontainer/simavr.sh`, the action `simavr`). Once simavr has merged it, the pin goes to simavr's own repository | the fork pinned; back to simavr's own once #620 is merged |

### M4 - Checks of our own

| Id | Item | Status |
|---|---|---|
| C-1 | Find out whether the clang-tidy pinned from PyPI loads a plugin (`-load`); if not, clang-tidy and the LLVM headers from apt, pinned in the Dockerfile | done: it loads one and exports the symbols a module needs; only the headers come from apt.llvm.org, at the major version |
| C-2 | A clang-tidy module of our own, with the first check: braced initialization in a member initializer list, with a fix-it (Utl's `function_ref.h:106` slipped through) | done: `house-braced-member-init` |
| C-3 | Further candidates: a NOLINT names its check and its reason; a template parameter is not a single letter (coding-style.md N-2); an expression of too many steps, to split (coding-style.md T-18); a cast to `void` of a result `_NODISCARD` marks, which no compiler reports where the macro is `[[nodiscard]]` (coding-style.md FN-10) | idea |
| C-4 | Rule of six: a class that declares one special member declares all six, the default constructor too; `cppcoreguidelines-special-member-functions` checks the five, nothing the sixth | idea |
| C-5 | Fixed-width integer types (MISRA C:2012 Dir 4.6, AUTOSAR A3-9-1): no `int`, `unsigned` in `src/`, but `char` for text, `bool`, `size_t`, and what the Arduino core's signatures give, as the `int` of `analogRead()`. `google-runtime-int`, which is on, reports only `short` and `long`. Utl keeps to it already | idea |
| C-6 | Braced initialization outside the member initializer list (coding-style.md T-3): a variable and a data member's default, `auto` as well, with a fix-it where braces keep the meaning | done: `house-braced-var-init` |
| C-7 | MC/DC, idea I-12 before: each condition of a decision shown to turn its outcome alone, GCC's `-fcondition-coverage` from GCC 14, as gcovr reads it; and `make coverage` fails below every line, branch and condition of `src/`, which TS-4 asked for and only review checked | done, #40 |
| C-8 | A source file is ASCII (coding-style.md F-10): a step of `make lint` that fails on a byte above 0x7F in a source, an example or a test, and names the file and the line. MaxMatrix had umlauts in its font, an example, a test script and a comment, found only by asking whether every rule of review was kept (its OIL 41) | done: `make lint` |
| C-9 | Never Arduino's `byte` (coding-style.md T-17): a check of the house module that reports the type, not the word, so that a comment or a name that contains it passes; with C-5 it closes the integer types to review. MaxMatrix had it in 248 lines of `src/`, and its AGENTS.md asked for it | done: `house-arduino-byte` |
| C-10 | A project's notes in `AGENTS.md` depart from `docs/` only as a `NOLINT` departs from a check (S-1): naming the rule's id and the reason; a note without an id is no exception, and the template's rule holds. The template's `AGENTS.md` says so above "The project's own notes". MaxMatrix's notes asked for `byte` and UTF-8, against T-17 and F-10, and no one held them against the rules | done: `AGENTS.md` above the notes, and the agent `code-reviewer` holds a note against the rules |
| C-11 | Bits through one class (coding-style.md H-9): `house-bitwise-in-bit-class` reports a bitwise operator on an integer outside the class, `Bit` by default; but for a `\|` of named masks in a `constexpr`, a macro of a system header as `_BV()`, and the body of a type's own bitwise operator. `Bit` comes into the skeleton from Utl, with `Combine()` for a mask of masks | done |
| C-12 | No `friend` but a hidden friend (coding-style.md C-12): `house-no-friend` | done |
| C-13 | One form per operator (coding-style.md C-15): a member where it changes its operand or is unary, a hidden friend where it is binary; `house-operator-form` | done |
| C-14 | Parentheses that make the precedence explicit (coding-style.md T-23, MISRA C++:2023 8.0.1): `house-operator-precedence`, with a fix-it, for a comparison in a logical operator and the operands of `?:` as well, which `readability-math-missing-parentheses` left out; it holds the rule in full, so that check is off | done |
| C-15 | An `if … else if` chain ends with `else` (coding-style.md T-24, MISRA C++:2023 9.4.1): `house-else-if-without-else`, as `hicpp-multiway-paths-covered`, which checked it, is gone in clang-tidy 23 | done |
| C-16 | Unary minus only on a signed operand (coding-style.md T-25, MISRA C++:2023 8.3.1): `house-unary-minus-unsigned`, by the type before the promotion, as no check of clang-tidy and no warning of GCC or clang reports it | done |
| C-17 | The signatures of copy and move functions (coding-style.md C-17, MISRA C++:2023 15.0.2): `house-copy-move-signature`, for the ref-qualifier `&` of an assignment, the `noexcept` of a move and the parameter, with a fix-it for the first two. `misra.md` had named two checks that leave them out: `misc-unconventional-assign-operator` checks the return type, and `performance-noexcept-move-constructor` reports nothing under `-fno-exceptions`, as a small target builds; the ref-qualifier was in no rule and no check | done |
| C-18 | The warnings of the host build in the build for each board (coding-style.md T-1, T-2): `make examples` gives arduino-cli `-Wconversion -Wsign-conversion -Wshadow`, as CMake and PlatformIO have them, and fails on a warning in the project's own files alone. avr-gcc 7.3 reports a narrowing after the promotion that GCC 15 and clang let pass, and a 32-bit board the cast back from a fast type, which MaxMatrix's T-1 work found by hand | done |
| C-19 | An include of the core's header that a file does not use (coding-style.md F-5), idea I-16 before: `house-unused-core-include` reports an include of a header that `misc-include-cleaner.IgnoreHeaders` lists, as `Arduino.h` or `<avr/io.h>`, where the file names nothing that a header of the list declares; the pass of the includes of each header runs it beside `misc-include-cleaner`, each where the header's folder turns it on. MaxMatrix had four (its #190) | done |
| C-20 | Every `make` target the documents name is one the Makefile has: a step of `make lint` that reads each `make <target>` of `AGENTS.md`, `README.md` and `docs/` and fails on one that neither the `Makefile` nor `tools/project.mk` defines, naming the file and the line. They name the targets by hand, and `make help` lists what there is; [meddimeister/repo-template](https://github.com/meddimeister/repo-template) fails its CI where its documents name other targets than its build has | idea |

### M5 - A generic embedded library on the ETL

| Id | Item | Status |
|---|---|---|
| E-1 | A second flavor of the template, chosen by a copier question: CMake first, the library for any target, Arduino as one user of it ; `docs/targets/` holds a profile per target, `avr.md` the first, and a copier question picks it once there is a second. Decided 2026-11-13: whether Arduino is used is a property of a target, not of the project (Wordclock's AVR-Dx is built bare by CMake, its ESP32-S3 and RP2350 through PlatformIO with the Arduino core). So `kind: library \| firmware` decides the skeleton and what is delivered, `arduino` only whether a library is an Arduino library, and `TARGETS` in `tools/project.sh` each name a `BUILD_SYSTEM` of `arduino-cli`, `cmake` or `platformio`, one implementation of build, compilation database and ELF for each; PlatformIO for a library as well (`library.json`). Steps: (1) `TARGETS`, arduino-cli the first build system, nothing changes for a project of one target; (2) `cmake` and `arduino: no`; (3) `kind: firmware`, with Wordclock's tools (W-11, `documented-sizes.py` per target, I-10); (4) `platformio` | (1) done, #36; (2) done, #37; (3a) firmware, #38; (3b) the stack check (W-11), #39; (3c) fuzzing (I-10), #41; (4a) `platformio` as a build system, a firmware built by it, done, v0.7.0; (4b) an Arduino library with `library.json`, its examples built by PlatformIO against it as a second target beside arduino-cli, by `pio run` with the sketch as the sources rather than `pio ci`, which copies them and leaves clang-tidy a database of the copies, done; a library of CMake alone for PlatformIO, idea |
| E-2 | A CI matrix of C++11, 14, 17 and 20, GCC and Clang, on the host, plus avr-gcc through arduino-cli; the ETL's own CI is the model: GCC and Clang from C++11 to C++26, cross builds, a build without the STL | done in part, as decided on 2026-12-07: the tests on the host as C++20 as well, by GCC and clang, `make cxx20`; C++14 lies between the gnu++11 and C++17 already built and finds little of its own, and the tests need GoogleTest's C++14 or later, so C++11 and 14 stay with the library's build as gnu++11 |
| E-3 | The [ETL](https://github.com/ETLCPP/etl) (MIT) as a pinned dependency: CMake for the host, `etl-arduino` for Arduino; it ships CMake first, and Meson, Bazel (since 2026-04), PlatformIO and Arduino besides. A library of our own on top for what it lacks or does otherwise: errors as `Result` with groups, text and tables in flash. Recommended over a fork, which would have to follow a very active upstream; a fix goes upstream | idea |
| E-4 | Decide what of Utl moves onto the ETL: it has `variant`, `optional`, `expected`, `span`, `string_view`, `vector`, `delegate`, `inplace_function`, `queue_spsc_isr` | idea |
| I-10 | Fuzzing of what reads bytes or text, as a parser or a protocol: libFuzzer with the sanitizers on the host, a `make fuzz` with a limit of time, the corpus of inputs in the repository; Wordclock's fuzzing (R-4) is the model | done, E-1 step 3c: `make fuzz`, `add_fuzzers()`, testing.md TS-28 to TS-31 |

### M6 - Working with a coding agent

What a project asks of a coding agent beyond the rules of the code, which `AGENTS.md` holds, and
what the template brings for an agent to do it.

| Id | Item | Status |
|---|---|---|
| A-1 | A review before every pull request of new behaviour, by a reviewer who has not seen how the change came about: `AGENTS.md` asks for it under "Done", and `grimoire.toml` declares the reviewer, `fresh-reviewer` of the skill `implementation-loop`, which holds the change against `AGENTS.md` and `docs/` once the loop's checks have passed; it replaced the agent `code-reviewer` the template carried, which ran `make check` again in every round. Utl's pull requests of `variant`, #86 to #88, went in with `make check` alone | done |
| A-2 | No AI attribution in a project's commits, pull requests, comments and issues: `AGENTS.md` says so for every agent, and `grimoire.toml` declares the rule `no-ai-attribution` and its hook `no-ai-attribution-guard` of agent-skills, which denies such a commit or write in Claude Code once a clone's user consented | done |
| A-3 | "Done" of `AGENTS.md` checked before an agent ends its turn: a Stop hook that, where `src/` or `examples/` changed and `changelog.d/` did not, stops the agent once for the change and has it go through "Done", the entry, the documentation and the table of sizes, or say in its answer that none is touched; a hook of agent-skills in `grimoire.toml`, as `no-ai-attribution-guard` is declared there. The reviewer finds a missing entry only after the work, the hook while the agent still has it at hand; meddimeister/repo-template keeps its specification in step with its code so | idea |

### M7 - An update tested before it is released

A project takes each version with `copier update`, and until now Utl, LedCube, MaxMatrix and
Wordclock found first what an update does to a project: `tests/check.sh` makes a project anew and
never updates one. meddimeister/repo-template checks in its CI that the files of a project survive
an update of its template.

| Id | Item | Status |
|---|---|---|
| U-1 | `tests/update.sh`: a project made from the last release, with changes of its own where `AGENTS.md`, `.clang-tidy` and copier's files of the project's say a project makes them, taken to the working tree with `copier update`; it fails on a conflict, on a change of the project's lost, on a file of the template otherwise than a project made now has it with the same changes, and where `make lint` or `make tests` fails afterwards. In the workflow Template for an Arduino library, a library of CMake alone and a firmware | done: from v0.33.0 clean; from v0.26.0 it shows the conflict v0.33.0 gave every project with notes of its own in `AGENTS.md`, as it changed the last line of the comment above them |
| U-2 | A project's exception at the end of a list in `.clang-tidy` conflicts with every exception the template adds at the end of the same list, as a three-way merge marks two changes to the same place: U-1 shows it for `Checks:`. `.clang-tidy`'s head comment and the README promise that the update keeps the project's exceptions. Ways to weigh: a project's exceptions in a list of their own, if clang-tidy reads one, as a `.clang-tidy` of the project in a folder above that the template's inherits; or the promise worded as it holds, the conflict marked once and resolved by keeping both | idea |

## Ideas, not yet decided

| Id | Idea |
|---|---|
| I-1 | `utl::variant`, without exceptions, `visit` without a table of function pointers in RAM; or `etl::variant` after E-4 |
| I-2 | The host warnings of `cmake/checks.cmake` for GCC as well: `-Wold-style-cast`, `-Wzero-as-null-pointer-constant`, `-Wundef`, `-Wnull-dereference`, which only clang-tidy passes now |
| I-3 | A flavor for host programs, such as FontCreator |
| I-4 | MISRA C++:2023 and AUTOSAR C++14: evaluate a commercial checker, as PVS-Studio or Cppcheck Premium; only if a project needs the evidence |
| I-5 | Utl's names: the API mimics the standard in part and Google in part; decide one scheme for a library that mimics the standard |
| I-6 | A test of what must not compile in the skeleton, as an example of `add_compile_fail_tests()`: done, `test/compile_fail/BitOfBool.cpp` and `BitOfSigned.cpp` of the skeleton's `Bit` (#66) |
| I-7 | clangd from PyPI is one major version behind clang-tidy (22 against 23); follow when 23 is there |
| I-8 | A Nix flake as a second way to the same tools, beside the dev container: `nix develop` on a host without Docker, every tool pinned by `flake.lock`, the apt packages too, which the Dockerfile leaves to the distribution. The Makefile of W-1 is the contract both fulfil; one source of the versions, or the two drift |
| I-9 | A `MODULE.bazel` for a project that consumes the library with Bazel, as the ETL ships one beside CMake; the build of our own stays CMake and arduino-cli |
| I-11 | A build per variant of the configuration: each switch of the library on in one tested build and off in another, all on and all off, so that one configuration cannot hide a break in another |
| I-13 | clang's `-Wglobal-constructors` and `-Wexit-time-destructors` for coding-style.md M-5, an object of static storage made when compiling and without a destructor; GCC has neither |
| I-14 | `make tidy` for a change rather than for all: a cache in `build/tidy/` of the files that passed, keyed by a hash of the file preprocessed with its comments (`-E -CC`, so that a header and a `NOLINT` count), its flags, every `.clang-tidy`, the version of clang-tidy and the module, and `tidy.sh`; a list of changed files from git would miss a changed header. A pull request in CI takes the passes of the newest run, those of that run alone; main and a release read all, as the key is computed by the compiler of the database rather than by clang-tidy's own clang. Measured in MaxMatrix on 2026-11-12: of 387 s, clang's static analyzer took two minutes per variant of one test file of 2000 lines, the other checks 2 s; clangd is fast as its `FastCheckFilter` leaves the analyzer out. So first a project splits such a file, which #29 then reads on every core; next, if still slow, a `make tidy` without `clang-analyzer-*` for the edit loop, as clangd runs it, the analyzer in `make check` and CI; the cache last |
| I-15 | T-17 before C++17: a class with an `explicit constexpr` constructor and the interface of `std::byte` rather than an `enum class`, which cannot be made from a number in braces, `Byte{0x3C}`, before C++17 (avr-gcc 7.3 and GCC in gnu++11 refuse it); `utl::byte` in Utl for the projects that use it. MaxMatrix built its `max_matrix::Byte` and measured it (its OIL 41, 42): with avr-gcc 7.3 every example 34 to 50 bytes of flash smaller than with `uint8_t`, and so with 16.1, but only with a default constructor as trivial as `std::byte`'s, against T-13, as an initialized member had every buffer of it cleared by a loop at start and kept `memset()` from it; and a constant of it passed by value lies in RAM, being odr-used, so the values of registers that are numbers stay numbers. Both belong into the rule |
| I-16 | An include of the core's header that a header of `src/` does not use, as `#include "Arduino.h"`: the pass of the includes of each header reads a header of an Arduino library with the board's flags alone, and there the header lies in `cores/`, which `misc-include-cleaner.IgnoreHeaders` leaves out of the check, unused or not, so that it reports no core header that is missing a symbol it does not name. clangd reads the same header with the host's database, against the mock in `test/mock/`, and reports it. MaxMatrix had it in four headers (its #190). Ways to weigh: the pass also with the host's database for the headers of `src/`, as the mock stands in for the core, which brings the mock's own gaps; or the core's main header kept out of `IgnoreHeaders`, which brings back the reports of what it gives through headers of its own. Weighed on 2026-12-06 in a project made from the template, for an Uno: the second way reported four of five headers that use the core, through `Serial`, `F()`, `A0` and `PORTB`, which other headers of the core and the variant declare; the first failed with an error of the compiler on every header that names what the mock lacks, as `HIGH`, `A0` or `PORTB`. Done a third way, a check of the house that reads the board, C-19 |
| I-17 | Mutation testing, as with Mull: changes the code under test, a `<` to `<=`, a constant by one, and reports each change no test notices. Coverage (testing.md TS-4) shows that a line ran, not that a test would see it wrong; this shows the latter. Its cost, a build and a run of the tests per change, is to be measured on Utl first |
| I-18 | Golden files for what the code draws or sends, a frame of LedCube or MaxMatrix, a bit pattern: the expected output in a file beside the test, compared whole and shown as a picture where it differs, rather than one expectation per byte |
| I-19 | Utl, LedCube, MaxMatrix and Wordclock on the three levels of testing.md TS-33: their tests into `test/unit/` and the others, their simulators and fakes into `test/support/`, a comment above each test (TS-38), `add_host_tests()` in their `CMakeLists.txt` |

## Decisions

- **Initialization in the member initializer list**, C.49, is checked by
  `cppcoreguidelines-prefer-member-initializer`; a default the same for every constructor goes
  into the class, C.48, by `modernize-use-default-member-init`. Both are on.

- **No `-Weffc++`**: GCC 15 reports two of Scott Meyers' items with it, a member assigned in
  the body instead of initialized, and a base with virtual functions but no virtual destructor;
  clang-tidy reports both already (`cppcoreguidelines-prefer-member-initializer`,
  `cppcoreguidelines-virtual-class-destructor`), together with the default member initializer
  and `= default` that `-Weffc++` does not know. Clang ignores the flag. The items are those of
  the 1998 edition, and the flag is known for warnings on correct code.
- **Operators as hidden friends** (coding-style.md C-15), not as free functions on the public
  interface nor as members: both operands convert alike, which a member's left one does not,
  and a hidden friend is found only through its class, so the compiler does not weigh it for
  every other `operator==`, nor lists it in their error messages. It is the one `friend` left
  (C-12), and needs no accessor that exists only for the operator.
- **copier, not a GitHub template**: a GitHub template is copied once and then drifts; copier
  updates a project as a three-way merge.
- **The template's files under GPL-3.0-or-later**, as Utl's were; a project picks its own licence.
- **cert-\* without its aliases**: on Utl it reported only what bugprone- checks report already,
  each wanting a second NOLINT.
- **The bounds profile of the Core Guidelines off**: it wants `gsl::span` and `gsl::at`;
  pointer arithmetic stays on, for a project to turn off with its reason.
