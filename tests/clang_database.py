#!/usr/bin/env python3
#
# Copyright 2026 Andreas Burnickl
# SPDX-License-Identifier: GPL-3.0-or-later
"""Checks template/tools/lib/build_systems/clang_database.py: that clang reads a database of a
GCC cross compiler as that compiler compiles it.

A compiler of our own stands in for avr-g++ in a temporary folder: it answers -v with its include
folders and the -dump options with its version, as GCC does. The database of one source it compiles
is rewritten by the script, and the cases read the arguments it wrote: the target named, a flag of
GCC alone dropped, the compiler's folders passed in its order, and the version of GCC clang gives
itself, which a header that asks __GNUC__ goes by, as the ETL keeps Arduino's macros min() and max()
out of its own functions only from GCC 4.6 on, and clang says it is GCC 4.2.1 unless told.

Usage:
  tests/clang_database.py
"""

import json
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SCRIPT = ROOT / "template" / "tools" / "lib" / "build_systems" / "clang_database.py"
VERSION = "7.3.0"
INCLUDES = ["/opt/avr/include/c++", "/opt/avr/include"]
# A flag of GCC alone, which clang stops every translation unit at as unknown: an Xtensa option
# of GCC for the assembler, which ESP-IDF 6.1 passes.
DROPPED = "-mno-target-align"

# GCC's answers: -dumpfullversion, with -dumpversion for one older than 7, prints the version;
# -v prints the include folders on stderr.
COMPILER = f"""#!/bin/sh
case "$*" in
  *-dumpfullversion*|*-dumpversion*) echo {VERSION} ;;
  *-v*)
    echo '#include <...> search starts here:' >&2
    echo ' {INCLUDES[0]}' >&2
    echo ' {INCLUDES[1]}' >&2
    echo 'End of search list.' >&2
    ;;
esac
"""


def rewritten(work: Path) -> list[str]:
    """The arguments the script writes for a source that the compiler compiles."""
    compiler = work / "bin" / "avr-g++"
    compiler.parent.mkdir()
    compiler.write_text(COMPILER)
    compiler.chmod(0o755)
    build = work / "build"
    build.mkdir()
    source = work / "a.cpp"
    database = [{"directory": str(work), "file": str(source),
                 "arguments": [str(compiler), "-mmcu=atmega328p", DROPPED, "-c", str(source)]}]
    (build / "compile_commands.json").write_text(json.dumps(database))
    output = work / "clang"
    subprocess.run([sys.executable, str(SCRIPT), str(build), str(output)], check=True)
    return json.loads((output / "compile_commands.json").read_text())[0]["arguments"]


def main() -> int:
    errors = []
    with tempfile.TemporaryDirectory() as folder:
        arguments = rewritten(Path(folder))
    if "--target=avr" not in arguments:
        errors.append(f"the target: not --target=avr in {arguments}")
    if f"-fgnuc-version={VERSION}" not in arguments:
        errors.append(f"the version of GCC: not -fgnuc-version={VERSION} in {arguments}")
    if DROPPED in arguments:
        errors.append(f"a flag of GCC alone: {DROPPED} kept in {arguments}")
    folders = [arguments[index + 1] for index, argument in enumerate(arguments)
               if argument == "-isystem"]
    if folders != INCLUDES:
        errors.append(f"the include folders: {folders}, not {INCLUDES}")

    for error in errors:
        print(error, file=sys.stderr)
    print(f"clang_database.py: {'failed' if errors else 'every case as expected'}")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
