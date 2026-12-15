minor

A project's agents name no AI agent as author or helper: not in a commit, as a co-author trailer,
a "Generated with" line or the git identity, and not in a pull request, a review, an issue or a
release. AGENTS.md says so for every agent. `grimoire.toml` declares the rule
`no-ai-attribution`, which `make setup` installs for the clients that host rules, and its hook
`no-ai-attribution-guard`, which denies such a commit or write in Claude Code. grim arms the hook
only in a clone whose user consented: `make setup` asks in a terminal until the user agrees, or
`grim consent allow` and `make setup` again. `opencode.json` loads the rules grim writes for
OpenCode, and `.gitignore` leaves out `.claude/settings.local.json`, where grim registers the hook.

On the update: run `make setup`, and consent where you want the hook. A project with an
`opencode.json` of its own keeps its file where the update marks a conflict, and adds
`.opencode/rules/*.md` to its `instructions`.
