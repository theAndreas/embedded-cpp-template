#!/usr/bin/env python3
#
# Copyright 2026 Andreas Burnickl
# SPDX-License-Identifier: GPL-3.0-or-later
"""Checks template/tools/lib/lint/doc_form.py against the cases in tests/doc_form/.

In each case, the lines that hold the mark "<- reported" are those the script has to report,
each once at least, and it must report no other line; a case without a mark passes.

Usage:
  tests/doc_form.py
"""

import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SCRIPT = ROOT / "template" / "tools" / "lib" / "lint" / "doc_form.py"
CASES = ROOT / "tests" / "doc_form"
MARK = "<- reported"


def check_case(case: Path) -> list[str]:
    marked = {
        number
        for number, line in enumerate(case.read_text().splitlines(), start=1)
        if MARK in line
    }
    result = subprocess.run(
        [sys.executable, str(SCRIPT), str(case)],
        stdout=subprocess.PIPE,
        text=True,
        check=False,
    )
    reported = {
        int(match[1])
        for match in re.finditer(r"^[^:]+:(\d+): ", result.stdout, re.MULTILINE)
    }
    errors = [f"{case.name}:{line}: marked, but not reported" for line in sorted(marked - reported)]
    errors += [f"{case.name}:{line}: reported, but not marked" for line in sorted(reported - marked)]
    wanted = 1 if marked else 0
    if result.returncode != wanted:
        errors.append(f"{case.name}: ended with {result.returncode}, not {wanted}")
    return errors


def check_not_utf8() -> list[str]:
    """A file that is not UTF-8 fails, said in a line, with no traceback."""
    with tempfile.TemporaryDirectory() as work:
        source = Path(work) / "latin1.h"
        source.write_bytes(b"/// caf\xe9 au lait\n")
        result = subprocess.run([sys.executable, str(SCRIPT), str(source)],
                                capture_output=True, text=True, check=False)
    if result.returncode != 1 or "not UTF-8" not in result.stdout or result.stderr:
        return [f"a file that is not UTF-8: ended with {result.returncode}, said "
                f"{result.stdout!r}{result.stderr!r}"]
    return []


def main() -> int:
    cases = sorted(CASES.glob("*.h"))
    errors = []
    for case in cases:
        errors += check_case(case)
    errors += check_not_utf8()
    for error in errors:
        print(error, file=sys.stderr)
    if errors:
        return 1
    print(f"doc_form: all cases pass ({', '.join(case.name for case in cases)})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
