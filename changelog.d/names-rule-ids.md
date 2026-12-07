patch

The rules of names in CodingStyle have ids, N-1 to N-5, as every other rule has. A patch
version: a project has nothing to do; a note of its own in `AGENTS.md` that departs from one of
them can now name it, as C-10 of v0.25.0 asks.

- **Ids for the rules of names:** the section Names was the only one of CodingStyle whose rules
  had no id, so a `NOLINT`, a review or a note of a project could not name one. Its five rules
  stand in a table as the others do: N-1 a name in the terms of its domain, N-2 a template
  parameter named for its role, N-3 Google's names, N-4 a type that mimics the standard takes
  its names, N-5 no name that belongs to the compiler. Their text is unchanged. `Misra.md`
  names N-3 to N-5 for Rule 5.10.1, and the comment above the names in `.clang-tidy` N-3 and
  N-4. MaxMatrix met it, whose `Byte` departs from N-4.
