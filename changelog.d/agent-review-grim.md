minor

The review before a pull request is the skill `implementation-loop` and its agent
`fresh-reviewer`, declared in `grimoire.toml` and installed by `make setup`; the agent
`code-reviewer` is gone.

- **One reviewer, not two:** `AGENTS.md` asked for `code-reviewer`, while `implementation-loop`,
  which the dev containers of `ai-tools` install for every project, hands the review to
  `fresh-reviewer`. The project's knowledge `code-reviewer` carried is in `AGENTS.md` now, which
  `fresh-reviewer` reads; and it ran `make check` again in every round of the loop.
- **grim in the dev container:** the Dockerfile installs grim, pinned with its checksum, and
  `make setup` runs `grim install` where there is a `grimoire.lock` and grim. CI needs neither.
- **`.gitignore`:** what `grim install` writes into `.claude/`, `.agents/`, `.codex/` and
  `.opencode/` is not committed; the lock is.

On the update: `.claude/agents/code-reviewer.md` is deleted; a project that changed it gets a
conflict and decides whether its changes belong in `AGENTS.md`. A project whose dev container is
its own installs grim there and runs `grim install` where it sets up, as `tools/setup.sh` does.
