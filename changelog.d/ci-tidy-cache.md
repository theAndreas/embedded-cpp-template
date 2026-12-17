patch

`make tidy` no longer passes a file from its cache after a change that only its directives, their
comments or its macros show, and it keeps the passes of a target's files as well; in CI a pull
request reads only the files its change reaches rather than every file again, which took the
longest of all jobs. In LedCube a second `make tidy` takes 13 s rather than 212 s.

- **The key of a pass:** a `#define` added, or a NOLINT taken from the line of a `#define` or an
  `#include`, kept a pass from before, as preprocessing drops both, and so did a macro that a
  `__has_include` defines: the key now holds the bytes of the file and of every header it reads,
  as written, and every macro defined.
- **A target's files:** the database `clang_database.py` rewrites for clang is preprocessed by
  clang, as GCC's cross compiler refused its flags and so every file of the board was checked on
  every run.
- **`static-analysis.yml`:** a pull request restores the passes of the newest run; main and a
  release read every file, as the key is computed by the compiler of the database rather than by
  clang-tidy's own clang, and misses a header that only clang-tidy includes. Every run keeps the
  passes it reached, under a key whose prefix is the version of clang-tidy, the configurations and
  the checks of our own.
- **On the update:** nothing to do; the first run on main fills the cache.
