minor

`make changelog` writes the version into the project's headers that name it as well, those that
`tools/project.mk` adds to `VERSION_HEADERS`. A minor version: a project has nothing to do; a
firmware that reports its version from a header of its own, `#define <NAME>_VERSION "x.y.z"`,
adds that header and no longer sets the version there by hand before a release.

- **Version headers:** `tools/changelog.py release` takes `--header PATH` for each, and writes the
  version into the one macro `<NAME>_VERSION` it defines as a string; a header that defines none
  or more than one is refused, with no file written. Wordclock met it: its firmware reports the
  version of `src/Version/Version.h`, which its release workflow compares with the tag, and which
  no release wrote.
