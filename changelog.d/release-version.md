minor

`make changelog` writes the version of the release into the files that name it. A minor version:
a project has nothing to do, and no longer sets the version by hand before its tag.

- **The version of a release, written where the tag is compared with it:** `release.yml` refuses
  a tag that `library.properties`, `library.json` or `project()` of `CMakeLists.txt` names
  otherwise, and each had to be set by hand before the tag. `tools/changelog.py release`, behind
  `make changelog`, now writes the version it gathers the entries under into each of them that
  there is, without its `v`: `project()` only where it says `VERSION`, as an Arduino library's
  `CMakeLists.txt` need not. Where a file that has to name the version names none, it refuses
  and changes nothing. `tests/changelog.py` and `tests/check.sh` hold its cases.
