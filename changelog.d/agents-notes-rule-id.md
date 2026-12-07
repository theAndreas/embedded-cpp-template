minor

A note of a project's own in `AGENTS.md` departs from a rule of `docs/` only where it names the
rule's id and its reason, as a `NOLINT` does. A minor version: a project whose notes ask for what
a rule forbids gives each such note the rule's id and the reason, or takes it out; any other has
nothing to do.

- **A project's notes name the rule they depart from (CodingStyle S-1):** `AGENTS.md` said that
  `docs/` holds without exception, and the notes at its end, which the project writes, could ask
  for the opposite without a word of the rule: MaxMatrix's asked for Arduino's `byte` and for
  UTF-8 in the sources, against T-17 and F-10, and no agent and no review held them against the
  rules. `AGENTS.md` now says above the notes that one departs from a rule only by its id and
  reason, and that an agent follows the rule where a note names none and says which note goes
  against it. The agent `code-reviewer` holds a note that a change adds or follows against the
  same. ROADMAP C-10.
