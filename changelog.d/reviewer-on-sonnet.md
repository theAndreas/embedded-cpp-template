minor

The reviewer `fresh-reviewer` runs on Sonnet in Claude Code, and AGENTS.md says what of a
project's own notes belongs in it.

- **`grimoire.lock` pins `fresh-reviewer` 1.2.0:** it took the model of the session before, as a rule
  the most expensive one. For a change that needs a larger model, name it when starting the review.
- **The project's own notes short:** every session and every review loads AGENTS.md whole, so the
  comment above the notes asks for what most tasks need, the exceptions to a rule, and a table of
  which document to read when; longer notes lie in documents of `docs/`.

On the update: run `make setup`, which installs the reviewer. A project whose notes have grown long
moves them into `docs/`; the exceptions by their rule's id stay in AGENTS.md, as they count only
there.
