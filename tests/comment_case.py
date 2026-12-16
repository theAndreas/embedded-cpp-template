#!/usr/bin/env python3
#
# Copyright 2026 Andreas Burnickl
# SPDX-License-Identifier: GPL-3.0-or-later
"""Checks template/tools/lib/lint/comment_case.py against the cases in tests/comment_case/.

Each case <name>.h has comments that start in lower case, <name>.expected.h what --fix makes
of it; a case without one has to stay as it is. The cases run as those of tests/doc_indent.py
do: --check fails exactly where --fix changes something, and what --fix made passes --check
and stays as it is under a second --fix.

Usage:
  tests/comment_case.py
"""

import subprocess
import sys
import tempfile
from pathlib import Path

from doc_indent import check_case, run

ROOT = Path(__file__).resolve().parent.parent
SCRIPT = ROOT / "template" / "tools" / "lib" / "lint" / "comment_case.py"
CASES = ROOT / "tests" / "comment_case"


def main() -> int:
    cases = sorted(p for p in CASES.glob("*.h") if not p.name.endswith(".expected.h"))
    errors = []
    with tempfile.TemporaryDirectory() as work:
        for case in cases:
            errors += check_case(case, Path(work), SCRIPT)
        if run("--neither", Path(work) / cases[0].name, subprocess.DEVNULL, SCRIPT) != 2:
            errors.append("a call without --fix or --check does not end with 2")
    for error in errors:
        print(error, file=sys.stderr)
    if errors:
        return 1
    print(f"comment_case: all cases pass ({', '.join(case.name for case in cases)})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
