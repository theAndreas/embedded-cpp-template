patch

The template checks every change against an update of a project, not only against a project made
anew.

- **`tests/update.sh`:** makes a project from the last release, with changes of its own in its own
  files, in the notes of `AGENTS.md` and at the end of the lists of `.clang-tidy`, takes it to the
  change with `copier update`, and fails on a conflict, a change of the project's lost, a file of
  the template otherwise than a project made now has it, or `make lint` or `make tests` failing.
  The workflow Template runs it for an Arduino library, a library of CMake alone and a firmware.

On the update: nothing to do for this change. A project that takes this version from one before
v0.33.0, with notes of its own in AGENTS.md, gets a conflict at the end of the comment above them,
which v0.33.0 lengthened, as the test shows: keep the template's comment and the notes below it.
