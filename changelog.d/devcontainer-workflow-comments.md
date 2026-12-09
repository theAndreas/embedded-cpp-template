patch

The comments of `devcontainer.yml` say what holds for every project. Nothing to do on the update.

- **`devcontainer.yml` named the template's set-up:** its comments said the `postCreateCommand`
  runs `tools/setup.sh`, which checks out the submodules and prepares the build. A project with
  a set-up of its own got the comment all the same; Wordclock's feature checks out the
  submodules in its `onCreateCommand` and runs commands of its own after it. The comments now
  speak of the lifecycle commands and name the template's as an example.

On the update: a runner's uid is 1001, and the dev container CLI moves the remote user to it,
re-owning the home but nothing else. A project whose image gives the remote user a folder
outside the home, as Wordclock's tool environment in `/opt`, takes it over when the container
is created; the workflow's first run in Wordclock found it.
