patch

The CI of a large project is not cancelled any more while it still makes progress.

- **`ci.yml`:** the jobs of the host tests in C++20 may take 30 minutes, not 15.
- **`static-analysis.yml`:** clang-tidy may take 60 minutes, not 20.

On the update: a project that raised one of these limits itself keeps its own value where the
update merges it with a conflict.
