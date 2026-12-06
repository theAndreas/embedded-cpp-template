minor

A change writes its entry of the changelog into a file of its own in `changelog.d/`, and
`make changelog` gathers them into `CHANGELOG.md` for a release. A minor version: a project that
keeps a `CHANGELOG.md` moves what stands under a heading of no version yet, as `## Unreleased`,
into a file of `changelog.d/`, its first line the kind of version, and writes the entries of its
changes there from then on; any other has nothing to do.

- **The changelog, an entry for each change:** two pull requests that each wrote their entry into
  `CHANGELOG.md` wrote the same lines, those under its top heading, and whichever was merged
  second conflicted with the first, in the template as in a project made from it. A change now
  adds a file to `changelog.d/`, named after its branch: the kind of version it asks for, major,
  minor or patch, then its lead and its list. `tools/changelog.py release`, behind
  `make changelog`, gathers them under the version's heading, the last version raised by the
  greatest kind or `VERSION=` given, removes their files and prints the version for the tag;
  `make lint` fails on a file of `changelog.d/` that is no entry. `AGENTS.md` and the agent
  `code-reviewer` ask for the entry there, and the template keeps its own changelog the same way.
  `tests/changelog.py` holds the cases of the script.
