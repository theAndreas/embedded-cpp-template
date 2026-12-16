#!/usr/bin/env python3
# Copyright 2026 Andreas Burnickl
# SPDX-License-Identifier: GPL-3.0-or-later
"""Checks that every Doxygen comment of a C++ source has the form of documentation.md.

documentation.md knows two forms: a block `/*! ... */` above what it documents, and
`/*!< ... */` behind a member on its line. Reported is every other form Doxygen reads, which
the other checks would pass unread, as comment_case.py reads only these two:

- a `///` or a `//!` comment, and Javadoc's block `/**`;
- a block whose text starts on the line of its `/*!`, or whose end stands behind its text,
  where the block takes more than one line; a one-line block, `/*! \\brief ... */`, is fine;
- a line inside a block that does not start with its `*`;
- a `/*!<` comment over more than one line, which documentation.md writes as a one-line block
  above;
- a command written with `@`, `@brief`, where documentation.md writes `\\brief`.

The comments are read as comment_case.py reads them, so that a string is no comment.

Usage:
    tools/lib/lint/doc_form.py FILE...
"""

import argparse
import bisect
import re
import sys
from pathlib import Path

from comment_case import comments

# A command of Doxygen written with @, after white space or at the start of a line.
AT_COMMAND = re.compile(r'(?:^|(?<=\s))@[a-z]+\b', re.ASCII | re.MULTILINE)


def problems(text):
    """The offset in text and the message of each comment not in the form."""
    found = []
    for offset, body, kind, _, _ in comments(text):
        start = offset - 2
        if kind == '//':
            if body[:1] in ('/', '!'):
                found.append((start, f"a Doxygen comment '//{body[:1]}': write /*! ... */ "
                                     'above, or /*!< ... */ behind a member'))
            continue
        if body.startswith('*') and len(body) > 1:
            found.append((start, "Javadoc's block '/**': write /*! ... */"))
            continue
        if not body.startswith('!'):
            continue
        found += [(offset + match.start(), f"the command '{match[0]}': write it with a "
                   'backslash, as \\' + match[0][1:]) for match in AT_COMMAND.finditer(body)]
        if '\n' not in body:
            continue
        lines = body.split('\n')
        if body.startswith('!<'):
            found.append((start, 'a /*!< comment over more than one line: write a one-line '
                                 'block /*! \\brief ... */ above'))
            continue
        if lines[0][1:].strip():
            found.append((start, 'the text of a block on the line of its /*!: put /*! on a '
                                 'line of its own'))
        if lines[-1].strip():
            found.append((offset + len(body), 'the end of a block behind its text: put */ on a '
                                              'line of its own'))
        line_offset = offset + len(lines[0]) + 1
        for line in lines[1:-1]:
            if not line.lstrip().startswith('*'):
                found.append((line_offset, "a line of a block without its '*'"))
            line_offset += len(line) + 1
    return sorted(found)


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('files', type=Path, nargs='*', metavar='FILE')
    arguments = parser.parse_args()

    failed = 0
    for file in arguments.files:
        with file.open(encoding='utf-8', newline='') as source:
            text = source.read()
        newlines = [match.start() for match in re.finditer('\n', text)]
        for offset, message in problems(text):
            line = bisect.bisect_left(newlines, offset) + 1
            print(f'{file}:{line}: {message} (documentation.md)')
            failed = 1
    return failed


if __name__ == '__main__':
    sys.exit(main())
