#!/bin/bash
#
# Copyright 2026 Andreas Burnickl
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Makes a project from the template, as its working tree is, and runs the project's checks on
# it: what CI would run on a project that has changed nothing yet. A template change passes
# only if a project made from it passes; this is that check, for a person and for CI alike.
#
# Usage:
#   tests/check.sh [--keep] [--targets] [--no-arduino | --firmware] [--platformio] [CHECK...]
#
# CHECK is a target of the project's Makefile, as lint, tests, clang, tidy, headers or
# self-check; all of what `make check` runs if none is given. With --keep the project is left in
# build/Demo for a look, else it is removed. With --targets the project is built for two targets
# rather than one, an Uno and a Mega, as tools/project.sh describes a second target: the same
# core, so that it costs no download, and each run in simavr; and with an example for the Mega
# alone, which the Uno's EXAMPLES leave out. The table of flash and RAM shows the Uno alone, as
# SIZES_TARGETS has it, so that the Mega is built and run but has no columns, and its example no
# row. With --no-arduino the project is
# a library of CMake alone (arduino=false): built by avr-gcc from apt with the template's
# toolchain file, its examples programs of their own; with --targets as well, for an ATmega328P
# and an ATmega2560, both run in simavr, and an AVR128DA48, which takes the other branch of
# SelfCheck and is compiled and read but not run. With --firmware the project is a firmware (kind=firmware): src/, test/ and
# platform/avr/, its image built by CMake as well; with --targets for an ATmega328P and an
# AVR128DA48, which simavr does not run and a firmware does not need it to. With --platformio
# (platformio=true) an Arduino library gets library.json and its examples built by PlatformIO a
# second time, through extras/platformio/platformio.ini, a second target beside arduino-cli; and
# with --firmware the image is built by PlatformIO, through platform/avr/platformio.ini, with
# --targets as well its AVR128DA48 by CMake, two build systems in one project. The folder is named after the project, as cpplint
# takes the header guards from it. The url is the template's, as arduino-lint checks that it
# answers.

set -euo pipefail

TEMPLATE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
readonly TEMPLATE_DIR
readonly ALL_CHECKS=(lint arduino-lint tests clang cxx20 sanitize coverage tidy cppcheck headers
  docs examples sizes self-check stack fuzz)
# copier from PyPI through uvx, at a fixed version, like the tools of a project.
readonly COPIER="copier==9.19.1"
# Global, as the trap that removes it runs after main() has returned.
readonly PROJECT_DIR="${TEMPLATE_DIR}/build/Demo"

err() {
  echo "$*" >&2
}

# Runs one check in the project's folder: a target of its Makefile, with warnings as errors, as
# CI runs it; the fuzzers 10 seconds each, which shows they run, not what they would find.
run_check() {
  STRICT=1 FUZZ_SECONDS="${FUZZ_SECONDS:-10}" make "$1"
}

# A submodule of the project, as a firmware takes a library it depends on, Wordclock Utl: a
# repository beside the project whose files break this project's rules - Python with an import
# ruff reports, a library.properties of its own - so that the checks that run after it show that
# no tool reads another project's code by these rules. It has a submodule of its own, as a
# dependency may.
readonly SUBMODULE_PATH="extern/dependency"
readonly SUBMODULE_FILE="README.md"
readonly NESTED_PATH="extern/inner"
readonly SUBMODULE_PYTHON='import os'
readonly SUBMODULE_PROPERTIES='name=Dependency'
add_submodule() {
  local inner="${PROJECT_DIR}-inner"
  rm -rf "${inner}"
  git init --quiet "${inner}"
  echo "A dependency of the dependency." > "${inner}/${SUBMODULE_FILE}"
  git -C "${inner}" add --all
  git -C "${inner}" -c user.name=template -c user.email=template@localhost commit --quiet \
    --message "A dependency of the dependency"
  local origin="${PROJECT_DIR}-dependency"
  rm -rf "${origin}"
  git init --quiet "${origin}"
  echo "A dependency of the project." > "${origin}/${SUBMODULE_FILE}"
  echo "${SUBMODULE_PYTHON}" > "${origin}/tool.py"
  echo "${SUBMODULE_PROPERTIES}" > "${origin}/library.properties"
  git -C "${origin}" -c protocol.file.allow=always submodule add --quiet "${inner}" \
    "${NESTED_PATH}"
  git -C "${origin}" add --all
  git -C "${origin}" -c user.name=template -c user.email=template@localhost commit --quiet \
    --message "A dependency"
  git -c protocol.file.allow=always submodule add --quiet "${origin}" "${SUBMODULE_PATH}"
  git -c user.name=template -c user.email=template@localhost commit --quiet \
    --message "Demo: a dependency as a submodule"
}

# Takes the submodule out as a clone without --recursive has it, its repository included, so that
# make setup has to fetch it again; and lets git fetch it by a path on disk, which it refuses
# unless told, for make setup as well, hence exported.
remove_submodule() {
  git submodule deinit --quiet --force "${SUBMODULE_PATH}"
  rm -rf ".git/modules/${SUBMODULE_PATH}"
  export GIT_CONFIG_COUNT=1 GIT_CONFIG_KEY_0=protocol.file.allow GIT_CONFIG_VALUE_0=always
}

# What tools/project.sh of the project gets with --targets, after what the template wrote: the
# text of a function, expanded by the project's shell, not this one. The Uno leaves out the
# example of the Mega, MEGA_EXAMPLE, which does not compile for it; the table of flash and RAM
# leaves out the Mega.
# shellcheck disable=SC2016
readonly TWO_TARGETS='
TARGETS=(uno mega)
SIZES_TARGETS=(uno)
target_settings() {
  case "$1" in
    uno)
      EXAMPLES=(Basics SelfCheck)
      ;;
    mega)
      FQBN="arduino:avr:mega"
      SIMAVR_MCU="atmega2560"
      ;;
  esac
}'
# An example for the Mega alone, which the project gets with --targets: it stops the compiler
# for any other board, so that make examples and make tidy show that the Uno leaves it out.
readonly MEGA_EXAMPLE='// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Does nothing, on the Mega alone.

#ifndef __AVR_ATmega2560__
#error "This example needs the ATmega2560 of the Mega"
#endif

void setup() {}

void loop() {}'
# A test of the mock's access to flash, which every project with the mock gets: no test of the
# template includes avr/pgmspace.h, whose headers make tidy reads only through a test that does,
# as a library of its own reads its texts and tables through it.
readonly PGMSPACE_TEST='// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The mock of avr/pgmspace.h: each function reads flash as avr-libc does.

#include <avr/pgmspace.h>
#include <gtest/gtest.h>
#include <stdint.h>

namespace {

/*!
 * Test that pgm_read_byte() reads a byte by its address in flash.
 */
TEST(PgmspaceTest, ReadsAByte) {
  static uint8_t const kByte PROGMEM{0x12u};
  EXPECT_EQ(pgm_read_byte(&kByte), 0x12u);
}

/*!
 * Test that a word is read with both of its bytes.
 */
TEST(PgmspaceTest, ReadsAWord) {
  static uint16_t const kWord PROGMEM{0x1234u};
  EXPECT_EQ(pgm_read_word(&kWord), 0x1234u);
}

/*!
 * Test that a double word is read with all four of its bytes.
 */
TEST(PgmspaceTest, ReadsADoubleWord) {
  static uint32_t const kDoubleWord PROGMEM{0x12345678u};
  EXPECT_EQ(pgm_read_dword(&kDoubleWord), 0x12345678u);
}

/*!
 * Test that a pointer kept in flash leads to a byte kept there as well.
 */
TEST(PgmspaceTest, ReadsAPointer) {
  static uint8_t const kByte PROGMEM{0x12u};
  static uint8_t const* const kPointer PROGMEM{&kByte};
  EXPECT_EQ(pgm_read_ptr(static_cast<void const*>(&kPointer)), &kByte);
}

/*!
 * Test that a copy of four bytes arrives and hands back where it copied to.
 */
TEST(PgmspaceTest, CopiesBytesIntoRam) {
  static uint32_t const kDoubleWord PROGMEM{0x12345678u};
  uint32_t copy{0u};

  // NOLINTNEXTLINE(bugprone-unsafe-functions): MISRA 24.5.2, the mock itself
  void const* const result{memcpy_P(&copy, &kDoubleWord, sizeof(copy))};

  EXPECT_EQ(result, &copy);
  EXPECT_EQ(copy, 0x12345678u);
}

/*!
 * Test that bytes that are the same compare equal, and bytes that differ in the
 * last one alone do not.
 */
TEST(PgmspaceTest, ComparesBytesOfRamWithFlash) {
  static uint32_t const kDoubleWord PROGMEM{0x12345678u};
  uint32_t const same{0x12345678u};
  uint32_t const other{0x12345679u};

  // NOLINTNEXTLINE(bugprone-unsafe-functions): MISRA 24.5.2, the mock itself
  EXPECT_EQ(memcmp_P(&same, &kDoubleWord, sizeof(same)), 0);
  // NOLINTNEXTLINE(bugprone-unsafe-functions): as above
  EXPECT_NE(memcmp_P(&other, &kDoubleWord, sizeof(other)), 0);
}

/*!
 * Test that the terminating zero of a text in flash does not count.
 */
TEST(PgmspaceTest, CountsTheCharactersOfAText) {
  static char const kText[] PROGMEM = "flash";
  // NOLINTNEXTLINE(bugprone-unsafe-functions): MISRA 21.2.2, the mock itself
  EXPECT_EQ(strlen_P(kText), 5u);
}

}  // namespace'
# A header of the C library's that clang finds only among the compiler's own: clang's <limits.h>
# goes on with #include_next, and where the database does not name the folders of the target's
# compiler, it finds the host's, which does not compile for the target. A library meets it
# through any library that includes it, as the ETL does.
readonly LIMITS_HEADER='// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief The width of a byte, from the C library'"'"'s <limits.h>.
 */

#ifndef DEMO_SRC_DEMO_BYTE_WIDTH_H_
#define DEMO_SRC_DEMO_BYTE_WIDTH_H_

#include <limits.h>
#include <stdint.h>

namespace demo {

/*! \brief The bits of a byte. */
constexpr uint8_t kByteWidth{CHAR_BIT};

}  // namespace demo

#endif  // DEMO_SRC_DEMO_BYTE_WIDTH_H_'
# A test of a value no enumerator names, which coding-style.md T-15 asks of a switch over an enum
# class that has to handle one: valid, as the enum has its underlying type, though the analyzer's
# EnumCastOutOfRange reports every such cast.
readonly ENUM_CAST_FIXTURE='// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What test/unit/enum_cast_test.cpp tests, as a test file holds only tests.

#ifndef DEMO_TEST_SUPPORT_FIXTURES_UNIT_ENUM_CAST_FIXTURE_H_
#define DEMO_TEST_SUPPORT_FIXTURES_UNIT_ENUM_CAST_FIXTURE_H_

#include <stdint.h>

namespace enum_cast {

enum class Mode : uint8_t { kOff, kOn };

inline bool IsNamed(Mode mode) {
  switch (mode) {
    case Mode::kOff:
    case Mode::kOn:
      return true;
  }
  return false;
}

}  // namespace enum_cast

#endif  // DEMO_TEST_SUPPORT_FIXTURES_UNIT_ENUM_CAST_FIXTURE_H_'
readonly ENUM_CAST_TEST='// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A value no enumerator names, as coding-style.md T-15 has a test cast one.

#include <gtest/gtest.h>

#include "test/support/fixtures/unit/enum_cast_fixture.h"

namespace enum_cast {
namespace {

/*!
 * Test that a value of the enum, which the switch names, is taken.
 */
TEST(EnumCastTest, TakesAValueAnEnumeratorNames) {
  EXPECT_TRUE(IsNamed(Mode::kOn));
}

/*!
 * Test that a value cast from a number, which no case of the switch names, is
 * refused.
 */
TEST(EnumCastTest, RefusesAValueNoEnumeratorNames) {
  EXPECT_FALSE(IsNamed(static_cast<Mode>(2)));
}

}  // namespace
}  // namespace enum_cast'
# A fake that tests of more than one file share, in test/support/ with a source of its own, its
# unit test and a component test that uses it: each level of add_host_tests() a program of its
# own, the source of test/support/ linked into each (testing.md TS-33, TS-37).
readonly CLOCK_FAKE_HEADER='// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A clock the test sets, as a fake of test/support/ stands for one.

#ifndef DEMO_TEST_SUPPORT_FAKES_CLOCKFAKE_H_
#define DEMO_TEST_SUPPORT_FAKES_CLOCKFAKE_H_

#include <stdint.h>

namespace fakes {

// A millisecond counter that moves only when told.
class ClockFake {
 public:
  // The time, in milliseconds.
  [[nodiscard]] uint32_t Now() const { return now_ms_; }
  // Moves the time on by elapsed_ms, across its overflow as a counter does.
  void Advance(uint32_t elapsed_ms);

 private:
  uint32_t now_ms_{0u};
};

}  // namespace fakes

#endif  // DEMO_TEST_SUPPORT_FAKES_CLOCKFAKE_H_'
readonly CLOCK_FAKE_SOURCE='// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "test/support/fakes/ClockFake.h"

#include <stdint.h>

namespace fakes {

void ClockFake::Advance(uint32_t elapsed_ms) { now_ms_ += elapsed_ms; }

}  // namespace fakes'
readonly CLOCK_FAKE_TEST='// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "test/support/fakes/ClockFake.h"

#include <gtest/gtest.h>
#include <stdint.h>

namespace fakes {
namespace {

/*!
 * Test that a clock not yet moved reads zero, as a counter starts after reset.
 */
TEST(ClockFakeTest, StartsAtZero) {
  ClockFake const clock;
  EXPECT_EQ(clock.Now(), 0u);
}

/*!
 * Test that a move across the overflow wraps around, as a counter of 32 bits
 * does in 49 days.
 */
TEST(ClockFakeTest, WrapsAroundAsACounterDoes) {
  ClockFake clock;
  clock.Advance(UINT32_MAX);

  clock.Advance(2u);

  EXPECT_EQ(clock.Now(), 1u);
}

}  // namespace
}  // namespace fakes'
readonly CLOCK_COMPONENT_TEST='// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include <gtest/gtest.h>
#include <stdint.h>

#include "test/support/fakes/ClockFake.h"

namespace {

/*!
 * Test that a span measured as a difference across the overflow is right, as
 * coding-style.md H-2 asks.
 *
 * - Start a millisecond before the overflow and move on by ten.
 * - Expect a span of ten, which the sum of start and span would miss.
 */
TEST(ElapsedTimeTest, MeasuresASpanAcrossTheOverflow) {
  fakes::ClockFake clock;
  clock.Advance(UINT32_MAX);
  uint32_t const start{clock.Now()};

  clock.Advance(10u);

  EXPECT_EQ(clock.Now() - start, 10u);
}

}  // namespace'
# A parameterized test whose cases have names (testing.md TS-14): CTest has to show them, not the
# bytes of the struct, which NO_PRETTY_VALUES of add_host_tests() is for.
readonly NAMED_CASES_FIXTURE='// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The cases of test/unit/double_test.cpp and its suite, as a test file holds
// only tests.

#ifndef DEMO_TEST_SUPPORT_FIXTURES_UNIT_DOUBLE_FIXTURE_H_
#define DEMO_TEST_SUPPORT_FIXTURES_UNIT_DOUBLE_FIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

namespace doubling {

// A value and its double, with the name of the case.
struct DoubleCase {
  char const* name;
  uint32_t value;
  uint32_t expected;
};

class DoubleTest : public ::testing::TestWithParam<DoubleCase> {};

}  // namespace doubling

#endif  // DEMO_TEST_SUPPORT_FIXTURES_UNIT_DOUBLE_FIXTURE_H_'
readonly NAMED_CASES_TEST='// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include <gtest/gtest.h>

#include "test/support/fixtures/unit/double_fixture.h"

namespace doubling {
namespace {

INSTANTIATE_TEST_SUITE_P(Values, DoubleTest,
                         ::testing::Values(DoubleCase{"Zero", 0u, 0u},
                                           DoubleCase{"One", 1u, 2u}),
                         [](auto const& double_case) {
                           return double_case.param.name;
                         });

/*!
 * Test that doubling leaves one value as it is and changes another.
 */
TEST_P(DoubleTest, IsTwiceTheValue) {
  EXPECT_EQ(GetParam().value * 2u, GetParam().expected);
}

}  // namespace
}  // namespace doubling'
# A test that lies in no level, which no program would build: make tests has to fail on it.
readonly MISPLACED_TEST='// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include <gtest/gtest.h>

namespace {

/*!
 * Test that nothing runs, as it is never built.
 */
TEST(MisplacedTest, IsNeverBuilt) { EXPECT_TRUE(true); }

}  // namespace'
readonly MISPLACED_FINDING='A test outside test/unit/, test/multi_unit/ and test/component/'
# A test file with a helper beside its tests and a test without its comment: make tidy has to
# report each (testing.md TS-36, TS-38).
readonly HELPER_TEST='// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include <gtest/gtest.h>

namespace {

int Twice(int value) { return value * 2; }

TEST(HelperTest, DoublesAValue) { EXPECT_EQ(Twice(2), 4); }

/*!
 * Test that zero doubles, with the helper of the test above.
 */
TEST(HelperTest, DoublesZero) { EXPECT_EQ(Twice(0), 0); }

}  // namespace'
readonly HELPER_FINDINGS=("helper_test.cpp:[0-9:]+ (warning|error): 'Twice' declared beside the tests"
  'helper_test.cpp:[0-9:]+ (warning|error): a test without its comment')
# A header that includes what it does not use, on which make tidy has to fail: misc-include-cleaner
# reports in the main file of a translation unit alone, and a header of src/ is one only where
# tools/tidy.sh reads it as a file of its own. Written after the checks have passed, and removed
# after the run that has to fail.
readonly UNUSED_INCLUDE_HEADER='// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Includes <stdint.h> and uses nothing of it.
 */

#ifndef DEMO_SRC_UNUSED_INCLUDE_H_
#define DEMO_SRC_UNUSED_INCLUDE_H_

#include <stdint.h>

#endif  // DEMO_SRC_UNUSED_INCLUDE_H_'
# A source with an umlaut in a comment, as MaxMatrix had in its font, an example, a test script
# and a comment (coding-style.md F-10): make lint has to name its file and line. As bytes, so that
# this script itself stays ASCII.
NOT_ASCII_SOURCE="$(printf '%s\n' '// Copyright 2026 Andreas Burnickl' \
  '// SPDX-License-Identifier: GPL-3.0-or-later' '' \
  "// The size of a glyph, Gr$(printf '\xc3\xb6\xc3\x9f')e in German.")"
readonly NOT_ASCII_SOURCE
# The finding make lint has to print for it, and the line that names the rule.
readonly NOT_ASCII_FINDING='not_ascii\.cpp:4:// The size'
readonly NOT_ASCII_RULE='Not ASCII \(coding-style.md F-10\)'
# A document in upper case in docs/, and one of the project's own at the root (coding-style.md
# F-16): make lint has to name each.
readonly BAD_DOCUMENT_FINDING='docs/CodingStyle\.md: a document is named in lower case'
readonly ROOT_DOCUMENT_FINDING='ROADMAP\.md: a document of the project.s own lies in docs/'
# An entry of changelog.d/ whose first line is no kind of version: make lint has to name it. And
# a good one, which make changelog gathers as the first version into the CHANGELOG.md the
# template wrote, the version written into library.properties, or project() of CMakeLists.txt
# where there is none, as release.yml compares the tag with it.
readonly BAD_CHANGELOG_ENTRY='Unreleased

- **Something:** changed.'
readonly BAD_CHANGELOG_FINDING='changelog\.d/bad\.md: the first line is the kind of version'
readonly CHANGELOG_ENTRY='minor

- **Something:** changed.'
readonly CHANGELOG_RELEASED='## v0.2.0

- **Something:** changed.'
# A source of an Arduino library that hands a product of two bytes back as a byte: avr-gcc 7.3
# warns of it under -Wconversion, GCC 15 and clang on the host let it pass, so that only the
# warnings make examples gives the board's compiler find it.
readonly NARROWING_SOURCE='// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include <stdint.h>

uint8_t DemoProduct(uint8_t first, uint8_t second) { return first * second; }'
# The finding make examples has to print for it.
readonly NARROWING_FINDING='narrowing\.cpp:[0-9]+:[0-9]+: warning: conversion'
# A source and a test that are clean in C++11 and C++17 and warn in C++20, which deprecates an
# increment of a volatile (a compound assignment no longer: C++23 took that back, and GCC and
# clang apply it to C++20 as well): make tests has to pass each, and both presets of make cxx20
# to fail on it, so that the build of C++20 is one, by each compiler, of the code and the tests.
readonly VOLATILE_SOURCE='// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include <stdint.h>

namespace demo {

volatile uint32_t ticks{0u};

void CountTick() { ++ticks; }

}  // namespace demo'
readonly VOLATILE_TEST='// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include <gtest/gtest.h>
#include <stdint.h>

namespace {

/*!
 * Test that a volatile counts a tick by an increment, which C++20 deprecates.
 */
TEST(VolatileCountTest, CountsATick) {
  uint32_t volatile ticks{0u};
  ++ticks;
  uint32_t const count{ticks};
  EXPECT_EQ(count, 1u);
}

}  // namespace'
# The finding each preset of make cxx20 has to print for them, after the file's name.
readonly VOLATILE_FINDING=':[0-9:]+ (warning|error): .*volatile.* deprecated'
# An example that includes SPI, a library that comes with the core and warns under -Wconversion
# itself: make examples has to leave its warnings out, as those of the core.
readonly SPI_EXAMPLE='// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Begins the bus, with the library of the core.

#include <SPI.h>

void setup() { SPI.begin(); }

void loop() {}'
# The finding make tidy has to print for it.
readonly UNUSED_INCLUDE_FINDING='unused_include\.h:[0-9]+:[0-9]+: .*\[misc-include-cleaner'
# A .clang-tidy that turns misc-include-cleaner off for a folder of src/, src/off/, as Wordclock's
# does for all of its code: the pass of the includes of each header follows the configuration of
# the header's folder rather than naming the check against it. The same header in src/off/ is
# then left alone, while the one in src/ still fails; src/off/ sorts first, so a pass that asked
# once, for the first header, would leave out both.
readonly NO_INCLUDE_CLEANER_CONFIG='InheritParentConfig: true
Checks: -misc-include-cleaner'
# The finding make tidy must not print for the header in src/off/.
readonly OFF_UNUSED_INCLUDE_FINDING='off/unused_include\.h:[0-9]+:[0-9]+: .*\[misc-include-cleaner'
# A header that includes the core's header and names nothing of it, as MaxMatrix had four (its
# #190): misc-include-cleaner leaves the core out, used or not, and house-unused-core-include
# reports it. Arduino.h for an Arduino library, else <avr/io.h>, which the same list names; @CORE@
# and @GUARD@ are replaced. It goes into src/ and into src/off/, whose .clang-tidy turns
# misc-include-cleaner off but not this check, so that the pass of the includes of each header
# runs the one without the other there.
readonly UNUSED_CORE_HEADER='// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Includes the core and uses nothing of it.
 */

#ifndef @GUARD@
#define @GUARD@

#include <@CORE@>

#endif  // @GUARD@'
# The findings make tidy has to print for it.
readonly UNUSED_CORE_FINDING='(^|/)src/unused_core\.h:[0-9]+:[0-9]+: .*\[house-unused-core-include'
readonly OFF_UNUSED_CORE_FINDING='off/unused_core\.h:[0-9]+:[0-9]+: .*\[house-unused-core-include'
# The same for a firmware.
# shellcheck disable=SC2016
readonly TWO_FIRMWARE_TARGETS='
TARGETS=(atmega328p avr128da48)
target_settings() {
  case "$1" in
    avr128da48)
      CMAKE_DEFINES=(-DPLATFORM=avr -DAVR_MCU=avr128da48 -DAVR_F_CPU=24000000)
      ;;
  esac
}'
# The same for a firmware of --platformio: the second target built by CMake rather than by
# PlatformIO, as Wordclock builds its AVR, so that one project mixes two build systems.
# shellcheck disable=SC2016
readonly MIXED_TARGETS='
TARGETS=(atmega328p avr128da48)
target_settings() {
  case "$1" in
    avr128da48)
      BUILD_SYSTEM="cmake"
      CMAKE_TOOLCHAIN="cmake/toolchains/avr-gcc.cmake"
      CMAKE_DEFINES=(-DPLATFORM=avr -DAVR_MCU=avr128da48 -DAVR_F_CPU=24000000)
      ;;
  esac
}'
# The same for a project of --no-arduino, with a third target.
# shellcheck disable=SC2016
readonly TWO_CMAKE_TARGETS='
TARGETS=(atmega328p atmega2560 avr128da48)
target_settings() {
  case "$1" in
    atmega2560)
      CMAKE_DEFINES=(-DAVR_MCU=atmega2560 -DAVR_F_CPU=16000000)
      SIMAVR_MCU="atmega2560"
      ;;
    avr128da48)
      CMAKE_DEFINES=(-DAVR_MCU=avr128da48 -DAVR_F_CPU=24000000)
      SIMAVR_MCU=""
      ;;
  esac
}'

main() {
  local keep=0
  local targets=0
  local arduino=true
  local kind=library
  local platformio=false
  while [[ "${1:-}" == --* ]]; do
    case "$1" in
      --keep) keep=1 ;;
      --targets) targets=1 ;;
      --no-arduino) arduino=false ;;
      --firmware)
        kind=firmware
        arduino=false
        ;;
      --platformio) platformio=true ;;
      *)
        err "Usage: $0 [--keep] [--targets] [--no-arduino | --firmware] [--platformio] [CHECK...]"
        exit 2
        ;;
    esac
    shift
  done
  if [[ "${platformio}" == true && "${kind}" == library ]]; then
    if [[ "${arduino}" != true ]]; then
      err "--platformio is for an Arduino library or, with --firmware, a firmware."
      exit 2
    fi
    if ((targets)); then
      err "--platformio --targets is for a firmware: an Arduino library of PlatformIO has two."
      exit 2
    fi
  fi
  local checks=("$@")
  if ((${#checks[@]} == 0)); then
    checks=("${ALL_CHECKS[@]}")
  fi

  rm -rf "${PROJECT_DIR}"
  mkdir -p "$(dirname "${PROJECT_DIR}")"
  uvx "${COPIER}" copy --quiet --defaults --vcs-ref HEAD \
    --data project_name=Demo \
    --data "kind=${kind}" \
    --data "platformio=${platformio}" \
    --data "arduino=${arduino}" \
    --data "description=A library made from the template, to check it." \
    --data "url=https://github.com/theAndreas/embedded-cpp-template" \
    "${TEMPLATE_DIR}" "${PROJECT_DIR}"
  if ((!keep)); then
    trap 'rm -rf "${PROJECT_DIR}" "${PROJECT_DIR}-dependency" "${PROJECT_DIR}-inner"' EXIT
  fi

  # A project is a repository: the tools list its files with git.
  cd "${PROJECT_DIR}"
  if [[ -f test/mock/avr/pgmspace.h ]]; then
    mkdir -p test/unit/mock
    echo "${PGMSPACE_TEST}" > test/unit/mock/pgmspace_test.cpp
  fi
  if [[ -d src/demo ]]; then
    echo "${LIMITS_HEADER}" > src/demo/byte_width.h
  fi
  mkdir -p test/support/fixtures/unit
  echo "${ENUM_CAST_FIXTURE}" > test/support/fixtures/unit/enum_cast_fixture.h
  echo "${ENUM_CAST_TEST}" > test/unit/enum_cast_test.cpp
  echo "${NAMED_CASES_FIXTURE}" > test/support/fixtures/unit/double_fixture.h
  echo "${NAMED_CASES_TEST}" > test/unit/double_test.cpp
  mkdir -p test/support/fakes test/unit/support/fakes test/component
  echo "${CLOCK_FAKE_HEADER}" > test/support/fakes/ClockFake.h
  echo "${CLOCK_FAKE_SOURCE}" > test/support/fakes/ClockFake.cpp
  echo "${CLOCK_FAKE_TEST}" > test/unit/support/fakes/ClockFakeTest.cpp
  echo "${CLOCK_COMPONENT_TEST}" > test/component/ElapsedTimeTest.cpp
  if ((targets)); then
    if [[ "${platformio}" == true && "${kind}" == firmware ]]; then
      echo "${MIXED_TARGETS}" >> tools/project.sh
    elif [[ "${kind}" == firmware ]]; then
      echo "${TWO_FIRMWARE_TARGETS}" >> tools/project.sh
    elif [[ "${arduino}" == true ]]; then
      echo "${TWO_TARGETS}" >> tools/project.sh
      mkdir -p examples/Mega
      echo "${MEGA_EXAMPLE}" > examples/Mega/Mega.ino
    else
      echo "${TWO_CMAKE_TARGETS}" >> tools/project.sh
    fi
  fi
  git init --quiet
  git add --all
  git -c user.name=template -c user.email=template@localhost commit --quiet \
    --message "Demo: from the template"

  local failed=()
  local check
  add_submodule
  if [[ " ${checks[*]} " =~ \ (tidy|headers|examples|self-check)\  ]]; then
    remove_submodule
    # Without a terminal, so that grim asks no consent to arm a hook for the demo: it skips them.
    make setup </dev/null >/dev/null
    if [[ ! -f "${SUBMODULE_PATH}/${SUBMODULE_FILE}" ]]; then
      err "make setup left the submodule ${SUBMODULE_PATH} empty."
      failed+=("setup-submodule")
    fi
    if [[ ! -f "${SUBMODULE_PATH}/${NESTED_PATH}/${SUBMODULE_FILE}" ]]; then
      err "make setup left the submodule ${NESTED_PATH} of ${SUBMODULE_PATH} empty."
      failed+=("setup-submodule-nested")
    fi
    # One checked out already stays where its developer took it: on a branch, a commit ahead of
    # the one the project records; and its own submodule, taken out, is checked out again.
    git -C "${SUBMODULE_PATH}" switch --quiet --create work
    echo "A change of its developer's." >> "${SUBMODULE_PATH}/${SUBMODULE_FILE}"
    git -C "${SUBMODULE_PATH}" -c user.name=template -c user.email=template@localhost commit \
      --quiet --all --message "A change"
    git -C "${SUBMODULE_PATH}" submodule deinit --quiet --force "${NESTED_PATH}"
    make setup </dev/null >/dev/null
    local branch
    branch="$(git -C "${SUBMODULE_PATH}" branch --show-current)"
    if [[ "${branch}" != work ]]; then
      err "make setup took the submodule ${SUBMODULE_PATH} off its branch."
      failed+=("setup-submodule-branch")
    fi
    if [[ ! -f "${SUBMODULE_PATH}/${NESTED_PATH}/${SUBMODULE_FILE}" ]]; then
      err "make setup left the submodule ${NESTED_PATH} of ${SUBMODULE_PATH} empty on a second run."
      failed+=("setup-submodule-nested-again")
    fi
  fi
  for check in "${checks[@]}"; do
    echo "=== ${check}"
    if ! run_check "${check}"; then
      failed+=("${check}")
    fi
  done
  if [[ " ${checks[*]} " =~ \ tests\  ]]; then
    local output
    echo "=== unit, the unit tests alone"
    if ! output="$(STRICT=1 make unit 2>&1)"; then
      err "${output}"
      err "make unit failed."
      failed+=("unit")
    elif ! grep -q 'default/unit/ClockFakeTest' <<< "${output}" ||
      grep -Eq 'default/(component|unit/shuffled)' <<< "${output}"; then
      err "${output}"
      err "make unit left out a unit test, or ran a component test or the shuffled run."
      failed+=("unit")
    fi
    echo "=== tests, each level a program, shuffled as well"
    if ! output="$(ctest --test-dir build/host -N 2>&1)" ||
      ! grep -q 'default/component/ElapsedTimeTest.MeasuresASpanAcrossTheOverflow' <<< "${output}" ||
      ! grep -q 'default/unit/shuffled' <<< "${output}" ||
      ! grep -q 'default/component/shuffled' <<< "${output}"; then
      err "${output}"
      err "make tests built no program of the component level, or no shuffled run."
      failed+=("tests-levels")
    fi
    echo "=== tests, the cases of a parameterized test by their names"
    if ! grep -q 'default/unit/Values/DoubleTest.IsTwiceTheValue/One$' <<< "${output}"; then
      err "${output}"
      err "make tests named the cases of test/unit/double_test.cpp otherwise than the test does."
      failed+=("tests-case-names")
    fi
    echo "=== tests, a test that lies in no level"
    echo "${MISPLACED_TEST}" > test/misplaced_test.cpp
    if output="$(run_check tests 2>&1)"; then
      err "make tests passed test/misplaced_test.cpp, which no program builds."
      failed+=("tests-misplaced")
    elif ! grep -q "${MISPLACED_FINDING}" <<< "${output}" ||
      ! grep -q 'test/misplaced_test.cpp' <<< "${output}"; then
      err "${output}"
      err "make tests failed, but not on test/misplaced_test.cpp, which lies in no level."
      failed+=("tests-misplaced")
    fi
    rm test/misplaced_test.cpp
  fi
  if [[ " ${checks[*]} " =~ \ sanitize\  ]]; then
    local output
    echo "=== sanitize, each program as a whole, not its tests one by one"
    if ! output="$(ctest --preset ci-sanitize -N 2>&1)" ||
      ! grep -q 'default/unit/shuffled' <<< "${output}" ||
      ! grep -q 'default/component/shuffled' <<< "${output}" ||
      grep -q 'default/unit/ClockFakeTest' <<< "${output}"; then
      err "${output}"
      err "make sanitize left out the shuffled run of a program, or ran its tests one by one as well."
      failed+=("sanitize-shuffled")
    fi
  fi
  if [[ " ${checks[*]} " =~ \ tidy\  ]]; then
    echo "=== tidy, a test file with a helper and a test without its comment"
    echo "${HELPER_TEST}" > test/unit/helper_test.cpp
    local output finding
    if output="$(run_check tidy 2>&1)"; then
      err "make tidy passed test/unit/helper_test.cpp, with a helper and a test without comment."
      failed+=("tidy-test-file")
    else
      for finding in "${HELPER_FINDINGS[@]}"; do
        if ! grep -Eq "${finding}" <<< "${output}"; then
          err "${output}"
          err "make tidy failed, but did not report: ${finding}"
          failed+=("tidy-test-file")
        fi
      done
    fi
    rm test/unit/helper_test.cpp
    echo "=== tidy, a header that includes what it does not use"
    echo "${UNUSED_INCLUDE_HEADER}" > src/unused_include.h
    local output
    if output="$(run_check tidy 2>&1)"; then
      err "make tidy passed a header that includes what it does not use."
      failed+=("tidy-unused-include")
    elif ! grep -Eq "${UNUSED_INCLUDE_FINDING}" <<< "${output}"; then
      err "${output}"
      err "make tidy failed, but not on the unused include of src/unused_include.h."
      failed+=("tidy-unused-include")
    fi
    echo "=== tidy, the same header in a folder whose .clang-tidy turns misc-include-cleaner off"
    mkdir src/off
    echo "${NO_INCLUDE_CLEANER_CONFIG}" > src/off/.clang-tidy
    sed 's/DEMO_SRC_UNUSED_INCLUDE_H_/DEMO_SRC_OFF_UNUSED_INCLUDE_H_/' src/unused_include.h \
      > src/off/unused_include.h
    if output="$(run_check tidy 2>&1)"; then
      err "make tidy passed src/unused_include.h beside src/off/, whose .clang-tidy is the other's."
      failed+=("tidy-include-cleaner-folder")
    elif grep -Eq "${OFF_UNUSED_INCLUDE_FINDING}" <<< "${output}" ||
      ! grep -Eq "${UNUSED_INCLUDE_FINDING}" <<< "${output}"; then
      err "${output}"
      err "make tidy read src/off/unused_include.h or left out src/unused_include.h."
      failed+=("tidy-include-cleaner-folder")
    fi
    rm src/unused_include.h
    if ! output="$(run_check tidy 2>&1)"; then
      err "${output}"
      err "make tidy failed where src/off/.clang-tidy turns misc-include-cleaner off."
      failed+=("tidy-include-cleaner-off")
    fi
    echo "=== tidy, a header that includes the core and uses nothing of it, in src/ and src/off/"
    local core='avr/io.h'
    if [[ "${arduino}" == true ]]; then
      core='Arduino.h'
    fi
    sed -e "s|@CORE@|${core}|" -e 's/@GUARD@/DEMO_SRC_UNUSED_CORE_H_/' \
      <<< "${UNUSED_CORE_HEADER}" > src/unused_core.h
    sed -e "s|@CORE@|${core}|" -e 's/@GUARD@/DEMO_SRC_OFF_UNUSED_CORE_H_/' \
      <<< "${UNUSED_CORE_HEADER}" > src/off/unused_core.h
    if output="$(run_check tidy 2>&1)"; then
      err "make tidy passed a header that includes ${core} and uses nothing of it."
      failed+=("tidy-unused-core-include")
    elif ! grep -Eq "${UNUSED_CORE_FINDING}" <<< "${output}" ||
      ! grep -Eq "${OFF_UNUSED_CORE_FINDING}" <<< "${output}"; then
      err "${output}"
      err "make tidy failed, but not on the include of ${core} in src/ and in src/off/."
      failed+=("tidy-unused-core-include")
    fi
    rm src/unused_core.h
    rm -r src/off
  fi
  if [[ " ${checks[*]} " =~ \ lint\  ]]; then
    echo "=== lint, a source that is not ASCII"
    local output
    echo "${NOT_ASCII_SOURCE}" > src/not_ascii.cpp
    if output="$(run_check lint 2>&1)"; then
      err "make lint passed src/not_ascii.cpp, which has an umlaut."
      failed+=("lint-ascii")
    elif ! grep -Eq "${NOT_ASCII_FINDING}" <<< "${output}" ||
      ! grep -Eq "${NOT_ASCII_RULE}" <<< "${output}"; then
      err "${output}"
      err "make lint failed, but did not name the umlaut of src/not_ascii.cpp."
      failed+=("lint-ascii")
    fi
    rm src/not_ascii.cpp
    echo "=== lint, an entry of changelog.d/ that is none"
    mkdir changelog.d
    echo "${BAD_CHANGELOG_ENTRY}" > changelog.d/bad.md
    if output="$(run_check lint 2>&1)"; then
      err "make lint passed changelog.d/bad.md, whose first line is no kind of version."
      failed+=("lint-changelog")
    elif ! grep -Eq "${BAD_CHANGELOG_FINDING}" <<< "${output}"; then
      err "${output}"
      err "make lint failed, but did not name changelog.d/bad.md."
      failed+=("lint-changelog")
    fi
    rm changelog.d/bad.md
    echo "=== lint, documents named otherwise than F-16 asks"
    echo '# Writing the code' > docs/CodingStyle.md
    echo '# Roadmap' > ROADMAP.md
    if output="$(run_check lint 2>&1)"; then
      err "make lint passed docs/CodingStyle.md and ROADMAP.md."
      failed+=("lint-document-names")
    elif ! grep -Eq "${BAD_DOCUMENT_FINDING}" <<< "${output}" ||
      ! grep -Eq "${ROOT_DOCUMENT_FINDING}" <<< "${output}"; then
      err "${output}"
      err "make lint failed, but did not name docs/CodingStyle.md and ROADMAP.md."
      failed+=("lint-document-names")
    fi
    rm docs/CodingStyle.md ROADMAP.md
    echo "=== changelog, an entry gathered into CHANGELOG.md"
    echo "${CHANGELOG_ENTRY}" > changelog.d/good.md
    local released=""
    local version_file="CMakeLists.txt" version_line="VERSION 0.2.0"
    if [[ -f library.properties ]]; then
      version_file="library.properties" version_line="version=0.2.0"
    fi
    # A header of the project's that names its version, as tools/project.mk adds one.
    printf '#define DEMO_VERSION "0.1.0"\n' > version_header.h
    echo 'VERSION_HEADERS += version_header.h' >> tools/project.mk
    if output="$(make changelog VERSION=v0.2.0 2>&1)"; then
      released="$(< CHANGELOG.md)"
    fi
    # The template's header, then the section.
    if [[ "${released}" != "# Changes"*$'\n\n'"${CHANGELOG_RELEASED}" ||
      -e changelog.d/good.md ]]; then
      err "${output}"
      err "make changelog did not gather changelog.d/good.md into CHANGELOG.md as v0.2.0."
      failed+=("changelog")
    elif ! grep -Fq "${version_line}" "${version_file}"; then
      err "make changelog VERSION=v0.2.0 did not write ${version_line} into ${version_file}."
      failed+=("changelog")
    elif [[ -f library.json ]] && ! grep -Fq '"version": "0.2.0"' library.json; then
      err "make changelog VERSION=v0.2.0 did not write the version into library.json."
      failed+=("changelog")
    elif ! grep -Fq '#define DEMO_VERSION "0.2.0"' version_header.h; then
      err "make changelog VERSION=v0.2.0 did not write the version into version_header.h," \
        "a header of VERSION_HEADERS."
      failed+=("changelog")
    fi
    rm -rf changelog.d version_header.h
    local versioned
    versioned="$(git ls-files CHANGELOG.md library.properties library.json CMakeLists.txt \
      tools/project.mk)"
    local versioned_files
    mapfile -t versioned_files <<< "${versioned}"
    git checkout --quiet -- "${versioned_files[@]}"
  fi
  if [[ " ${checks[*]} " =~ \ examples\  && "${arduino}" == true && "${kind}" == library ]]; then
    local output
    echo "=== examples, an example that includes a library of the core"
    mkdir -p examples/Spi
    echo "${SPI_EXAMPLE}" > examples/Spi/Spi.ino
    if ! output="$(run_check examples 2>&1)"; then
      err "${output}"
      err "make examples failed on examples/Spi, whose warnings lie in the core's SPI."
      failed+=("examples-core-library")
    fi
    rm -r examples/Spi
    echo "=== examples, a narrowing the board's compiler reports"
    echo "${NARROWING_SOURCE}" > src/narrowing.cpp
    if output="$(run_check examples 2>&1)"; then
      err "make examples passed src/narrowing.cpp, which hands a product of two bytes back as one."
      failed+=("examples-conversion")
    elif ! grep -Eq "${NARROWING_FINDING}" <<< "${output}"; then
      err "${output}"
      err "make examples failed, but not on the conversion in src/narrowing.cpp."
      failed+=("examples-conversion")
    fi
    rm src/narrowing.cpp
  fi
  if [[ " ${checks[*]} " =~ \ cxx20\  ]]; then
    local output file name preset
    for file in src/demo/volatile_count.cpp test/unit/demo/volatile_count_test.cpp; do
      echo "=== cxx20, an increment of a volatile in ${file}, which C++20 deprecates"
      mkdir -p "$(dirname "${file}")"
      if [[ "${file}" == test/* ]]; then
        echo "${VOLATILE_TEST}" > "${file}"
      else
        echo "${VOLATILE_SOURCE}" > "${file}"
      fi
      name="$(basename "${file}")"
      if ! output="$(run_check tests 2>&1)"; then
        err "${output}"
        err "make tests failed on ${file}, which C++11 and C++17 allow."
        failed+=("cxx20-volatile")
      else
        for preset in ci-cxx20 ci-clang-cxx20; do
          if output="$(cmake --workflow --preset "${preset}" 2>&1)"; then
            err "The preset ${preset} passed ${file}, whose ++ of a volatile C++20 deprecates."
            failed+=("cxx20-volatile")
          elif ! grep -Eq "${name//./\\.}${VOLATILE_FINDING}" <<< "${output}"; then
            err "${output}"
            err "The preset ${preset} failed, but not on the volatile of ${file}."
            failed+=("cxx20-volatile")
          fi
        done
      fi
      rm "${file}"
      rmdir --ignore-fail-on-non-empty "$(dirname "${file}")"
    done
  fi
  if ((${#failed[@]} > 0)); then
    err "Failed: ${failed[*]}"
    exit 1
  fi
  echo "All passed: ${checks[*]}"
}

main "$@"
