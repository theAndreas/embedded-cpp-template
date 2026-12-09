minor

A document is named in lower case, its words joined by a hyphen, and lies in `docs/`; only the
names a host or a tool looks for, as `README.md` and `CHANGELOG.md`, keep their upper case.
coding-style.md F-16 says so, and `make lint` checks it at the root and in `docs/`. A minor
version: the template's documents change their names, and a project renames its own before it
commits the update.

- **Names of documents (F-16):** the projects wrote them in three ways, `ROADMAP.md` at the root,
  `docs/CodingStyle.md`, `docs/code-inspections.md`, and `docs/targets/avr.md` in lower case
  beside the others. Now `docs/coding-style.md`, `docs/documentation.md`, `docs/misra.md` and
  `docs/testing.md`, and a reference to a rule names the file, coding-style.md T-3, where it
  said CodingStyle T-3. A link in another case than its file works on Windows and macOS and
  breaks on GitHub, which one form rules out. A script is named with `_`, as Python imports no
  name with a hyphen, so `.devcontainer/llvm-headers.sh` is `llvm_headers.sh`; a source keeps
  the name of its class (F-3). The template's own roadmap is `docs/roadmap.md`.
- **The check:** `make lint` names a `*.md` in `docs/` that is not in lower case with hyphens,
  and one at the root that is not `README.md`, `CHANGELOG.md`, `AGENTS.md`, `CLAUDE.md`,
  `CONTRIBUTING.md`, `CODE_OF_CONDUCT.md`, `SECURITY.md` or `LICENSE.md`. Elsewhere a tool may
  set the name, as GitHub's issue templates or a skill's `SKILL.md`, and an entry of
  `changelog.d/` takes its branch's, so review looks there. `tests/check.sh` checks that it fails
  on `docs/CodingStyle.md` and on `ROADMAP.md` at the root.

On the update: copier removes the four documents and writes them under their new names. Rename
the project's own documents as `make lint` names them, a roadmap or a list of open items to
`docs/roadmap.md`, and replace `CodingStyle` by `coding-style.md`, and `Documentation.md`,
`Misra.md` and `Testing.md` by their names in lower case, in the comments and the `NOLINT`s of
the code, in `AGENTS.md` and in the links of `README.md`.

On a file system that ignores case, as macOS's and Windows', copier writes `docs/misra.md` over
`docs/Misra.md` and then removes the old name, and with it the new file; the same for
`documentation.md` and `testing.md`. Check that the three are there after the update; where one
is missing, take it back from git and rename it, `git restore docs/Misra.md` and
`git mv docs/Misra.md docs/misra.md`. The template changes their text only in the references,
which the replace above brings, and `ROADMAP I-4` in `misra.md`, now `template roadmap I-4`.
