patch

- **`tools/coverage.sh`** looks for the counts without a pipe into `grep -q`, whose exit code is
  subject to a race under `pipefail`, as shellcheck 0.12 reports (SC2337).
