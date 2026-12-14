#!/usr/bin/env python3
#
# Copyright 2026 Andreas Burnickl
# SPDX-License-Identifier: GPL-3.0-or-later
"""Checks the template's clang-tidy module, tools/lib/tidy/tidy_module/, against tests/tidy_module/.

Each file there marks the lines a check reports with a comment `house: <how>`; how is `fix`
for a report with a fix-it, or a word that the message contains for one without. Every other
line must not be reported. Then the fix-its are applied to a copy, which has to compile as
C++11 and, checked again, to keep only the reports without a fix-it. tests/tidy_module/system/
is a folder of system headers to them, as avr-libc's are to a project.

Usage:
  tests/tidy_module.py

The module is built by template/tools/lib/tidy/tidy_module.sh into build/tidy-module, against the
headers that script finds: in the dev container, or in LLVM_INCLUDE_DIR.
"""

import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TEMPLATE = ROOT / "template"
CASES = ROOT / "tests" / "tidy_module"
STANDARD = "-std=c++11"
SYSTEM = [
    "-isystem",
    str(CASES / "system"),
    "-isystem",
    str(CASES / "system" / "cores" / "demo"),
    "-isystem",
    str(CASES / "system" / "variants" / "demo"),
]
# What house-unused-core-include takes for the core, from misc-include-cleaner's option, as a
# project's .clang-tidy sets it; that check itself is not run.
CONFIG = (
    "{Checks: '-*,house-*', CheckOptions: {misc-include-cleaner.IgnoreHeaders: "
    "'.*/cores/[^/]+/.*;.*/variants/.*;.*/avr/io[^/]*\\.h'}}"
)
MARK = re.compile(r"//\s*house:\s*(\w+)")
REPORT = re.compile(
    r"^(?P<file>[^:\s]+):(?P<line>\d+):\d+: warning: (?P<message>.*) \[house-[\w-]+\]$"
)


def build_module() -> Path:
    """Builds the module; the script says on stderr why, if it cannot."""
    result = subprocess.run(
        [
            str(TEMPLATE / "tools" / "lib" / "tidy" / "tidy_module.sh"),
            str(ROOT / "build" / "tidy-module"),
        ],
        stdout=subprocess.PIPE,
        text=True,
        check=False,
    )
    if result.returncode != 0:
        sys.exit(1)
    return Path(result.stdout.strip().splitlines()[-1])


def clang_tidy(
    module: Path, source: Path, *extra: str
) -> tuple[dict[int, str], list[str]]:
    """Runs the module's checks on source.

    Returns the message of each line of source reported, and each report in another header of
    the cases, which is no system header, as one a check must make in the main file alone: for
    those, extra holds a --header-filter.
    """
    result = subprocess.run(
        [
            "uv",
            "run",
            "--frozen",
            "--project",
            str(TEMPLATE),
            "clang-tidy",
            f"--load={module}",
            f"--config={CONFIG}",
            "--quiet",
            *extra,
            str(source),
            "--",
            STANDARD,
            *SYSTEM,
        ],
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        check=False,
    )
    reports = {}
    elsewhere = []
    for line in result.stdout.splitlines():
        match = REPORT.match(line)
        if not match:
            continue
        file = Path(match["file"]).resolve()
        if file == source.resolve():
            reports[int(match["line"])] = match["message"]
        elif file.is_relative_to(CASES) and not file.is_relative_to(CASES / "system"):
            elsewhere.append(
                f"{source.relative_to(CASES)}: reported in "
                f"{file.relative_to(CASES)}:{match['line']}: {match['message']}"
            )
    if result.returncode != 0 and not reports and not elsewhere:
        sys.exit(f"clang-tidy failed on {source}:\n{result.stdout}")
    return reports, elsewhere


def cases() -> list[Path]:
    """The files of the cases; a check that decides for a whole file has a folder of its own."""
    return sorted(CASES.rglob("*.cpp"))


def marks(source: Path) -> dict[int, str]:
    found = {}
    for number, line in enumerate(source.read_text().splitlines(), start=1):
        match = MARK.search(line)
        if match:
            found[number] = match[1]
    return found


def compare(
    source: Path, expected: dict[int, str], reports: dict[int, str]
) -> list[str]:
    errors = []
    for line in sorted(expected.keys() | reports.keys()):
        how = expected.get(line)
        message = reports.get(line)
        where = f"{source.relative_to(CASES)}:{line}"
        if how is None:
            errors.append(f"{where}: reported, but not marked: {message}")
        elif message is None:
            errors.append(f"{where}: marked `house: {how}`, but not reported")
        elif how == "fix" and ";" in message:
            errors.append(
                f"{where}: marked for a fix-it, reported without one: {message}"
            )
        elif how != "fix" and how not in message:
            errors.append(f"{where}: marked `house: {how}`, reported as: {message}")
    return errors


def check_fixed(
    module: Path, source: Path, expected: dict[int, str], work: Path
) -> list[str]:
    """Applies the fix-its to a copy; it must compile and keep only the reports without one."""
    # At the path it has below the cases, as a check may read the path, as
    # house-test-file reads the folder of a level of test.
    copy = work / source.relative_to(CASES)
    copy.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(source, copy)
    # With the headers of its folder, which a case may include as its own.
    for header in source.parent.glob("*.h"):
        shutil.copyfile(header, copy.parent / header.name)
    clang_tidy(module, copy, "--fix")
    errors = []
    compiler = os.environ.get("CXX", "c++")
    compiled = subprocess.run(
        [compiler, STANDARD, *SYSTEM, "-fsyntax-only", str(copy)],
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        check=False,
    )
    if compiled.returncode != 0:
        errors.append(
            f"{source.name}, with the fix-its applied, does not compile:\n{compiled.stdout}"
        )
    left = {line: how for line, how in expected.items() if how != "fix"}
    errors += [
        f"after the fix-its: {error}"
        for error in compare(source, left, clang_tidy(module, copy)[0])
    ]
    return errors


def main() -> int:
    module = build_module()
    errors = []
    with tempfile.TemporaryDirectory() as work:
        for source in cases():
            expected = marks(source)
            reports, elsewhere = clang_tidy(module, source, "--header-filter=.*")
            errors += compare(source, expected, reports)
            errors += elsewhere
            errors += check_fixed(module, source, expected, Path(work))
    for error in errors:
        print(error, file=sys.stderr)
    if errors:
        return 1
    print(
        f"tidy_module: all cases pass ({', '.join(str(p.relative_to(CASES)) for p in cases())})"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
