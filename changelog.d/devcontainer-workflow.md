patch

A workflow of its own builds the dev container, started by hand: `devcontainer.yml`. A patch
version: a project gets a new workflow, and nothing to do but to start it after a change to its
dev container.

- **The dev container in CI (`devcontainer.yml`):** no workflow built the image, as CI installs
  what a job needs on the runner, so that a dev container that no longer builds was found at the
  next rebuild, weeks after the change. Wordclock's `.dockerignore` let in only the old name of
  `llvm_headers.sh` after v0.27.0, and nothing saw it. The workflow builds and starts the Linux
  variant through `devcontainers/ci`, as VS Code does: the Dockerfile, the shared feature with
  its `install.sh`, and the `postCreateCommand`; then, inside, the checks of our own built against
  the image's LLVM headers, which nothing else reads, and `make lint`. A runner gets an empty SSH
  agent and X11 folder, which the variant mounts. Started from the Actions tab or with
  `gh workflow run devcontainer.yml`, after a change to `.devcontainer/`, `pyproject.toml` or
  `uv.lock`; by hand only, so what changes by itself, as a new build of
  LLVM's headers, is still seen at the next rebuild. `.devcontainer/README.md` says when.

On the update: a project whose variants differ from the template's names the one to build when
it starts the workflow, a variant that mounts nothing but an SSH agent and an X11 folder.
