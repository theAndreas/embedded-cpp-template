patch

The passes of `make tidy` that a pull request reads in CI are found again: since v0.37.0 a run
restored them under one key and saved them under another, in a project whose tests fetch a library
by FetchContent, so that every pull request read every file. In LedCube that took 9 to 12 minutes.

- **`static-analysis.yml`** computes the prefix of the key once, before `make tidy`, and leaves
  `build/` and `.pio/` out of it: after the build, the `.clang-tidy` that a fetched library lays
  into `build/` gave another prefix. Nothing to do on the update; the first run on main saves the
  passes that the pull requests after it read.
