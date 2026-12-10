minor

What Dependabot cannot read is moved every week as well: a tool the Dockerfile downloads with
its checksum, and a platform or a library a `platformio.ini` names by its URL. A comment `pin:`
above each says where its versions come from; `make pins` checks them against the newest
release or commit a week old, `FIX=1` moves them, and the workflow Pins does so in a pull
request of its own. A minor version: a script, a workflow and an action come, and the workflows
of a pull request can be started by hand.

- **`tools/pins.py` and `make pins`:** the pins of `PIN_FILES`, which `tools/project.mk` adds,
  each against its repository on GitHub; a tool's checksums from the files it downloads.
- **The workflow Pins:** every Monday, `make pins FIX=1`, and what moved goes into a pull request
  on the branch `pins`, by the action `pins-pull-request`. The workflow's token opens it, for
  which GitHub starts no workflow, so the action starts each workflow that runs on a pull
  request and has `workflow_dispatch`; `ci.yml`, `static-analysis.yml` and `docs.yml` have it
  now. While its pull request is open, the next week's run leaves the branch alone.
- **The Dockerfile's tools:** arduino-cli, arduino-lint, uv and grim carry their comment `pin:`;
  the template's own workflow moves them, and `copier update` brings the new versions, so a
  project does not list the Dockerfile in `PIN_FILES`.

On the update: allow the workflow its pull request, in Settings, Actions, General, "Allow GitHub
Actions to create and approve pull requests"; without it the workflow fails at that step. Add
`workflow_dispatch` to a workflow of the project's own that runs on a pull request, so that the
pull request of the pins starts it as well. A project with pins of its own marks each with a
comment `pin:` and adds its file to `PIN_FILES`.
