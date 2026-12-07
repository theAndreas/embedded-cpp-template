#!/usr/bin/env python3
#
# Copyright 2026 Andreas Burnickl
# SPDX-License-Identifier: GPL-3.0-or-later
"""Checks template/tools/changelog.py, each case in a repository of its own in a temporary folder.

check passes where changelog.d/ is missing or holds entries, and fails on a file whose first line
is no kind of version, with no blank line after it, with nothing after it or not in UTF-8, and on
a folder or a file not *.md in changelog.d/, each with a message rather than a traceback; a
.gitkeep passes. release gathers the entries into a section above the last version, the leads
first and the lists after, in the order of the file names; raises the version by the greatest
kind and keeps its v; takes a version given, written with the v of the last one or without as
that one is, with a v as the first; removes the files it gathered; and refuses where there is
nothing, an entry is wrong, changelog.d/ holds what is no file *.md, the version cannot be told,
is none, or is not above the last one of CHANGELOG.md, or CHANGELOG.md is not UTF-8, without
touching a file. And it writes the version, without its v, into library.properties, library.json
and project() of CMakeLists.txt, where there are, the last only where it says VERSION if there is
a library.properties, and of library.json the version of the top level, not a dependency's before
it; where a file that has to name the version names none, as a project() over several lines,
which release.yml does not read, it refuses. A header given with --header gets the version in
its one macro <NAME>_VERSION, however its define is spaced, its line endings kept; one that does
not exist, is a folder, is not in UTF-8, or defines no such macro as a string or more than one, is
refused, and a good one given beside it is not written either. The template's own
changelog.d/ passes check as well.

Usage:
  tests/changelog.py
"""

import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SCRIPT = ROOT / "template" / "tools" / "changelog.py"

CHANGELOG = """# Changes

What changed.

## v1.2.3

The last one.

- **Old:** item.
"""


def run(root: Path, *args: str) -> subprocess.CompletedProcess:
    return subprocess.run(
        [sys.executable, str(SCRIPT), "--root", str(root), *args],
        capture_output=True,
        text=True,
        check=False,
    )


def repository(work: Path, name: str, entries: dict[str, str], changelog: str | None) -> Path:
    root = work / name
    (root / "changelog.d").mkdir(parents=True)
    for file, text in entries.items():
        (root / "changelog.d" / file).write_text(text, errors="surrogateescape")
    if changelog is not None:
        (root / "CHANGELOG.md").write_text(changelog)
    return root


def files(root: Path) -> dict[str, bytes]:
    return {str(p.relative_to(root)): p.read_bytes()
            for p in sorted(root.rglob("*")) if p.is_file()}


def expect(errors: list[str], case: str, result: subprocess.CompletedProcess, status: int) -> None:
    if result.returncode != status:
        errors.append(f"{case}: ended with {result.returncode}, not {status}: {result.stderr}")
    elif "Traceback" in result.stderr:
        errors.append(f"{case}: ended in a traceback, not a message: {result.stderr}")


def check_cases(work: Path) -> list[str]:
    errors = []
    empty = work / "empty"
    empty.mkdir()
    expect(errors, "check without changelog.d/", run(empty, "check"), 0)
    good = repository(work, "good", {"a.md": "patch\n\nLead.\n", "b.md": "major\n\n- Item.\n"},
                      None)
    expect(errors, "check of entries", run(good, "check"), 0)
    bad = {
        "kind": "unreleased\n\nLead.\n",
        "blank": "minor\nLead.\n",
        "nothing": "minor\n\n\n",
        "empty": "",
        "no UTF-8": "minor\n\n- Gr\udcff.\n",
    }
    for case, text in bad.items():
        root = repository(work, f"bad_{case}", {"x.md": text}, None)
        expect(errors, f"check of an entry with {case}", run(root, "check"), 1)
    strays = {"a folder": "feature/foo.md", "a file not *.md": "other.txt",
              "a folder *.md": "dir.md/x.md"}
    for case, name in strays.items():
        root = repository(work, f"stray_{name.replace('/', '_')}", {"y.md": "patch\n\n- Y.\n"},
                          CHANGELOG)
        (root / "changelog.d" / name).parent.mkdir(exist_ok=True)
        (root / "changelog.d" / name).write_text("patch\n\n- X.\n")
        expect(errors, f"check of changelog.d/ with {case}", run(root, "check"), 1)
        before = files(root)
        expect(errors, f"release of changelog.d/ with {case}", run(root, "release"), 1)
        if files(root) != before:
            errors.append(f"release of changelog.d/ with {case}: changed the files")
    expect(errors, "the template's own changelog.d/", run(ROOT, "check"), 0)
    return errors


def release_cases(work: Path) -> list[str]:
    errors = []
    root = repository(work, "release", {
        "b-second.md": "minor\n\nSecond lead.\n\n- **B:** item\n  continued.\n",
        "a-first.md": "patch\n\nFirst lead,\nwrapped.\n\n- **A:** item.\n- **A2:** item.\n",
        "c-lead-only.md": "patch\n\nThird lead.\n",
    }, CHANGELOG)
    result = run(root, "release")
    expect(errors, "release", result, 0)
    if result.stdout.strip() != "v1.3.0":
        errors.append(f"release: printed {result.stdout.strip()!r}, not 'v1.3.0'")
    wanted = CHANGELOG.replace("## v1.2.3", """## v1.3.0

First lead,
wrapped.

Second lead.

Third lead.

- **A:** item.
- **A2:** item.
- **B:** item
  continued.

## v1.2.3""")
    if files(root) != {"CHANGELOG.md": wanted.encode()}:
        errors.append(f"release: left {files(root)}, not CHANGELOG.md alone as wanted")

    kinds = {"major": "2.0.0", "patch": "1.2.4"}
    for kind, version in kinds.items():
        root = repository(work, f"kind_{kind}", {"x.md": f"{kind}\n\n- X.\n"},
                          CHANGELOG.replace("v1.2.3", "1.2.3"))
        result = run(root, "release")
        expect(errors, f"release of {kind}", result, 0)
        if result.stdout.strip() != version:
            errors.append(f"release of {kind}: printed {result.stdout.strip()!r}, not {version}")
        written = (root / "CHANGELOG.md").read_text()
        top = f"# Changes\n\nWhat changed.\n\n## {version}\n\n- X.\n\n## 1.2.3"
        if not written.startswith(top):
            errors.append(f"release of {kind}: wrote {written!r}")

    root = repository(work, "given_without_v", {"x.md": "patch\n\n- X.\n"}, CHANGELOG)
    result = run(root, "release", "1.3.0")
    expect(errors, "release of a version given without v", result, 0)
    written = (root / "CHANGELOG.md").read_text()
    if result.stdout.strip() != "v1.3.0" or "## v1.3.0\n" not in written:
        errors.append(f"release of 1.3.0: printed {result.stdout.strip()!r}, not the v of v1.2.3")

    root = repository(work, "given", {"x.md": "patch\n\n- X.\n"}, None)
    (root / "changelog.d" / ".gitkeep").write_text("")
    expect(errors, "check of changelog.d/ with a .gitkeep", run(root, "check"), 0)
    result = run(root, "release", "0.1.0")
    expect(errors, "release of a version given without CHANGELOG.md", result, 0)
    written = (root / "CHANGELOG.md").read_text()
    if result.stdout.strip() != "v0.1.0" or written != "# Changes\n\n## v0.1.0\n\n- X.\n":
        errors.append(f"release without CHANGELOG.md: wrote {written!r}")

    root = repository(work, "not_utf8", {"x.md": "patch\n\n- X.\n"}, None)
    (root / "CHANGELOG.md").write_bytes(b"# Changes\n\n\xff\n")
    expect(errors, "release into a CHANGELOG.md not in UTF-8", run(root, "release", "1.0.0"), 1)

    refused = {
        "nothing to release": ({}, CHANGELOG, ()),
        "a wrong entry": ({"x.md": "big\n\n- X.\n", "y.md": "patch\n\n- Y.\n"}, CHANGELOG, ()),
        "no version to raise": ({"x.md": "patch\n\n- X.\n"}, "# Changes\n", ()),
        "a version it has": ({"x.md": "patch\n\n- X.\n"}, CHANGELOG, ("v1.2.3",)),
        "a version it has without v": ({"x.md": "patch\n\n- X.\n"}, CHANGELOG, ("1.2.3",)),
        "a version below the last": ({"x.md": "patch\n\n- X.\n"}, CHANGELOG, ("v1.1.9",)),
        "no version x.y.z": ({"x.md": "patch\n\n- X.\n"}, CHANGELOG, ("next",)),
    }
    for case, (entries, changelog, args) in refused.items():
        root = repository(work, f"refused_{len(errors)}_{case.replace(' ', '_')}", entries,
                          changelog)
        before = files(root)
        expect(errors, f"release with {case}", run(root, "release", *args), 1)
        if files(root) != before:
            errors.append(f"release with {case}: changed the files")
    return errors


PROPERTIES = "name=Demo\nversion=0.1.0\nauthor=Someone\n"
LIBRARY_JSON = ('{\n  "name": "Demo",\n  "version": "0.1.0",\n'
                '  "dependencies": {"x": {"version": "1.0.0"}}\n}\n')
LIBRARY_JSON_DEPENDENCY_FIRST = ('{\n  "name": "Demo",\n  "dependencies": [\n    {\n'
                                 '      "name": "Dep",\n      "version": "^1.0.0"\n    }\n  ],\n'
                                 '  "version": "0.1.0"\n}\n')
CMAKE = "cmake_minimum_required(VERSION 3.25)\nproject(Demo VERSION 0.1.0 LANGUAGES CXX)\n"
CMAKE_WITHOUT = "cmake_minimum_required(VERSION 3.25)\nproject(Demo LANGUAGES CXX)\n"


def version_cases(work: Path) -> list[str]:
    """The version written into the files that name it, or none of them touched."""
    errors = []
    written = {
        "an Arduino library": {"library.properties": PROPERTIES, "library.json": LIBRARY_JSON,
                               "CMakeLists.txt": CMAKE},
        "an Arduino library whose project() has no VERSION": {
            "library.properties": PROPERTIES, "CMakeLists.txt": CMAKE_WITHOUT},
        "a library of CMake alone": {"CMakeLists.txt": CMAKE},
        "a library.json with a dependency's version before its own": {
            "library.properties": PROPERTIES, "library.json": LIBRARY_JSON_DEPENDENCY_FIRST},
        "a library.json with a dependency's version before its own, which is the release's": {
            "library.properties": PROPERTIES,
            "library.json": LIBRARY_JSON_DEPENDENCY_FIRST.replace("0.1.0", "1.3.0")},
    }
    for case, project in written.items():
        root = repository(work, f"version_{len(errors)}_{case.replace(' ', '_')}",
                          {"x.md": "minor\n\n- X.\n"}, CHANGELOG)
        for name, text in project.items():
            (root / name).write_text(text)
        expect(errors, f"release of {case}", run(root, "release"), 0)
        for name, text in project.items():
            wanted = text.replace("version=0.1.0", "version=1.3.0").replace(
                '"version": "0.1.0"', '"version": "1.3.0"').replace(
                "VERSION 0.1.0", "VERSION 1.3.0")
            if (root / name).read_text() != wanted:
                errors.append(f"release of {case}: wrote {(root / name).read_text()!r} "
                              f"into {name}, not {wanted!r}")

    refused = {
        "a library.properties without version=": {"library.properties": "name=Demo\n"},
        "a library.json without version": {"library.properties": PROPERTIES,
                                           "library.json": '{"name": "Demo"}\n'},
        "a project() without VERSION and no library.properties": {"CMakeLists.txt": CMAKE_WITHOUT},
        "a project() over several lines": {
            "CMakeLists.txt": "project(Demo\n  VERSION 0.1.0\n  LANGUAGES CXX)\n"},
        "a library.json that is no JSON": {"library.properties": PROPERTIES,
                                           "library.json": '"version": "0.1.0",\n'},
        "a library.json that is a list": {"library.properties": PROPERTIES,
                                          "library.json": '[\n  "version": "0.1.0"\n]\n'},
    }
    for case, project in refused.items():
        root = repository(work, f"version_refused_{len(errors)}_{case.replace(' ', '_')}",
                          {"x.md": "minor\n\n- X.\n"}, CHANGELOG)
        for name, text in project.items():
            (root / name).write_text(text)
        before = files(root)
        expect(errors, f"release of {case}", run(root, "release"), 1)
        if files(root) != before:
            errors.append(f"release of {case}: changed the files")
    return errors


HEADER = '#ifndef DEMO_VERSION\n#define DEMO_VERSION "0.1.0"\n#endif\n'


def header_cases(work: Path) -> list[str]:
    """The version written into the headers given, or no file touched."""
    errors = []
    written = {
        "a header": HEADER,
        "a header whose define is indented":
            '#ifndef DEMO_VERSION\n#  define DEMO_VERSION  "0.1.0"\n#endif\n',
        "a header that names other macros": '#define DEMO_NAME "demo"\n' + HEADER,
        "a header with Windows line endings": HEADER.replace("\n", "\r\n"),
    }
    for case, header in written.items():
        root = repository(work, f"header_{case.replace(' ', '_')}", {"x.md": "minor\n\n- X.\n"},
                          CHANGELOG)
        (root / "CMakeLists.txt").write_text(CMAKE)
        (root / "src").mkdir()
        (root / "src" / "Version.h").write_bytes(header.encode())
        expect(errors, f"release of {case}", run(root, "release", "--header", "src/Version.h"), 0)
        wanted = header.replace('"0.1.0"', '"1.3.0"').encode()
        if (root / "src" / "Version.h").read_bytes() != wanted:
            errors.append(f"release of {case}: wrote {(root / 'src' / 'Version.h').read_bytes()!r}")
        if "VERSION 1.3.0" not in (root / "CMakeLists.txt").read_text():
            errors.append(f"release of {case}: left project() at its version")

    refused = {
        "a header that does not exist": None,
        "a folder named as a header": "folder",
        "a header without the macro": "#define DEMO_NAME \"demo\"\n",
        "a header whose macro is no string": "#define DEMO_VERSION 1\n",
        "a header with two macros": HEADER + '#define OTHER_VERSION "2.0.0"\n',
        "a header not in UTF-8": b"#define DEMO_VERSION \"\xff\"\n",
    }
    for case, header in refused.items():
        root = repository(work, f"header_refused_{case.replace(' ', '_')}",
                          {"x.md": "minor\n\n- X.\n"}, CHANGELOG)
        (root / "CMakeLists.txt").write_text(CMAKE)
        (root / "src").mkdir()
        if header == "folder":
            (root / "src" / "Version.h").mkdir()
        elif isinstance(header, bytes):
            (root / "src" / "Version.h").write_bytes(header)
        elif header is not None:
            (root / "src" / "Version.h").write_text(header)
        before = files(root)
        result = run(root, "release", "--header", "src/Version.h")
        expect(errors, f"release of {case}", result, 1)
        if "Traceback" in result.stderr:
            errors.append(f"release of {case}: a traceback rather than a message")
        if files(root) != before:
            errors.append(f"release of {case}: changed the files")

    # A good header beside a refused one: neither is written, nor any other file.
    root = repository(work, "header_refused_beside_a_good_one", {"x.md": "minor\n\n- X.\n"},
                      CHANGELOG)
    (root / "CMakeLists.txt").write_text(CMAKE)
    (root / "good.h").write_text(HEADER)
    (root / "bad.h").write_text("#define DEMO_NAME \"demo\"\n")
    before = files(root)
    expect(errors, "release of a good header beside a refused one",
           run(root, "release", "1.4.0", "--header", "good.h", "--header", "bad.h"), 1)
    if files(root) != before:
        errors.append("release of a good header beside a refused one: changed the files")
    return errors


def main() -> int:
    with tempfile.TemporaryDirectory() as work:
        errors = (check_cases(Path(work)) + release_cases(Path(work)) + version_cases(Path(work))
                  + header_cases(Path(work)))
    for error in errors:
        print(error, file=sys.stderr)
    if errors:
        return 1
    print("changelog: all cases pass")
    return 0


if __name__ == "__main__":
    sys.exit(main())
