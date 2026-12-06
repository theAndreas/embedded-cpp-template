#!/usr/bin/env python3
# Copyright 2026 Andreas Burnickl
# SPDX-License-Identifier: GPL-3.0-or-later
"""The entries of the next version, a file each in changelog.d/, gathered into CHANGELOG.md.

Two pull requests that each write their entry into CHANGELOG.md write the same lines, those
under its top heading, and whichever is merged second conflicts with the first, every time.
So a change does not touch CHANGELOG.md: it adds a file of its own to changelog.d/, named
after its branch, a / of the branch's name written as -, which no other change writes; a
file whose name starts with a dot, as .gitkeep, is no entry and is left alone. A
release gathers them into a section of CHANGELOG.md, under the version's heading above the
others, and removes them.

A file of changelog.d/ is Markdown; its first line is the kind of version the change asks
for, major, minor or patch, and the entry follows after a blank line:

    minor

    What the change brings, and what a project has to do when it takes it.

    - **What changed:** in detail.

The paragraphs before the first item of the list are the entry's lead. The section a release
writes holds the leads of all the entries, in the order of their file names, then their lists
as one list. Where it gathers more than one entry, read the leads before the release's commit
and join what they say twice.

    check              Fails on a file of changelog.d/ that is not such an entry, and on
                       anything there but a file *.md, which a release would leave out. Part
                       of `make lint`.
    release [VERSION]  Gathers the entries into CHANGELOG.md and removes their files; the
                       version is the one given, above the last one of CHANGELOG.md and
                       written with its v or without as that one is, with a v where it is the
                       first; or the last one raised by the greatest kind of the entries.
                       Prints the version, for its tag.

--root names the repository, the folder above tools/ by default.

Usage:
    tools/changelog.py [--root DIR] check
    tools/changelog.py [--root DIR] release [VERSION]
"""

import argparse
import re
import sys
from pathlib import Path

KINDS = ('patch', 'minor', 'major')
HEADER = '# Changes\n'
VERSION = re.compile(r'^## (v?)(\d+)\.(\d+)\.(\d+)\b', re.MULTILINE)
ITEM = re.compile(r'^[-*] ')


class Entry:
    """One file of changelog.d/: its kind, its lead and its list."""

    def __init__(self, path: Path):
        self.path = path
        try:
            lines = path.read_text(encoding='utf-8').splitlines()
        except UnicodeDecodeError:
            lines = ['(not UTF-8)']
        self.kind = lines[0].strip() if lines else ''
        self.blank = len(lines) > 1 and not lines[1].strip()
        body = lines[2:]
        first_item = next((i for i, line in enumerate(body) if ITEM.match(line)), len(body))
        self.lead = '\n'.join(body[:first_item]).strip()
        self.items = '\n'.join(body[first_item:]).strip()

    def errors(self) -> list[str]:
        if self.kind not in KINDS:
            return [f'{self.path}: the first line is the kind of version, one of '
                    f'{", ".join(KINDS)}, not "{self.kind}"']
        if not self.blank:
            return [f'{self.path}: a blank line follows the kind']
        if not (self.lead or self.items):
            return [f'{self.path}: no entry after the kind']
        return []


def entries(root: Path) -> list[Entry]:
    folder = root / 'changelog.d'
    if not folder.is_dir():
        return []
    return [Entry(path) for path in sorted(folder.glob('*.md')) if path.is_file()]


def strays(root: Path) -> list[str]:
    """What lies in changelog.d/ but is no file *.md, which no release would gather."""
    folder = root / 'changelog.d'
    if not folder.is_dir():
        return []
    return [f'{path}: changelog.d/ holds a file <name>.md for each entry, nothing else'
            for path in sorted(folder.iterdir())
            if not (path.is_file() and path.suffix == '.md') and not path.name.startswith('.')]


def check(root: Path) -> int:
    errors = strays(root) + [error for entry in entries(root) for error in entry.errors()]
    for error in errors:
        print(error, file=sys.stderr)
    return 1 if errors else 0


def last_version(changelog: str) -> tuple[str, tuple[int, int, int]] | None:
    """The v of the changelog's last version, if it has one, and its numbers."""
    last = VERSION.search(changelog)
    if not last:
        return None
    major, minor, patch = (int(part) for part in last.group(2, 3, 4))
    return last.group(1), (major, minor, patch)


def next_version(changelog: str, kind: str) -> str:
    """The last version of the changelog, raised by kind; its v kept, if it has one."""
    last = last_version(changelog)
    if not last:
        raise ValueError('CHANGELOG.md has no version yet: give the first one')
    prefix, (major, minor, patch) = last
    if kind == 'major':
        major, minor, patch = major + 1, 0, 0
    elif kind == 'minor':
        minor, patch = minor + 1, 0
    else:
        patch += 1
    return f'{prefix}{major}.{minor}.{patch}'


def section(version: str, gathered: list[Entry]) -> str:
    leads = [entry.lead for entry in gathered if entry.lead]
    items = [entry.items for entry in gathered if entry.items]
    parts = [f'## {version}', *leads]
    if items:
        parts.append('\n'.join(items))
    return '\n\n'.join(parts) + '\n'


def insert(changelog: str, text: str) -> str:
    """The changelog with text before its first section, or at its end where it has none."""
    first = re.search(r'^## ', changelog, re.MULTILINE)
    if first:
        return changelog[:first.start()] + text + '\n' + changelog[first.start():]
    return changelog.rstrip('\n') + '\n\n' + text


def release(root: Path, version: str | None) -> int:
    if check(root):
        return 1
    gathered = entries(root)
    if not gathered:
        print('changelog.d/ holds no entry to release', file=sys.stderr)
        return 1
    path = root / 'CHANGELOG.md'
    try:
        changelog = path.read_text(encoding='utf-8') if path.is_file() else HEADER
    except UnicodeDecodeError:
        print(f'{path} is not UTF-8', file=sys.stderr)
        return 1
    if version is None:
        kind = max((entry.kind for entry in gathered), key=KINDS.index)
        try:
            version = next_version(changelog, kind)
        except ValueError as error:
            print(error, file=sys.stderr)
            return 1
    else:
        given = re.fullmatch(r'v?(\d+)\.(\d+)\.(\d+)', version)
        if not given:
            print(f'{version} is no version x.y.z', file=sys.stderr)
            return 1
        last = last_version(changelog)
        numbers = tuple(int(part) for part in given.groups())
        if last and numbers <= last[1]:
            print(f'{version} is not above the last version of CHANGELOG.md, '
                  f'{last[0]}{".".join(map(str, last[1]))}', file=sys.stderr)
            return 1
        # The tag is the version, and the release workflow runs on a tag v*: the first version
        # has its v, the others take the last one's.
        version = (last[0] if last else 'v') + '.'.join(given.groups())
    path.write_text(insert(changelog, section(version, gathered)), encoding='utf-8')
    for entry in gathered:
        entry.path.unlink()
    print(version)
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--root', type=Path, default=Path(__file__).resolve().parent.parent)
    commands = parser.add_subparsers(dest='command', required=True)
    commands.add_parser('check')
    release_parser = commands.add_parser('release')
    release_parser.add_argument('version', nargs='?')
    args = parser.parse_args()
    if args.command == 'check':
        return check(args.root)
    return release(args.root, args.version)


if __name__ == '__main__':
    sys.exit(main())
