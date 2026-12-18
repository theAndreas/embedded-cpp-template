minor

CI's host jobs keep ccache's cache between runs, and the tests as C++20 run by GCC and by clang in
a job each, side by side. In LedCube that job took the longest of all, 8.6 minutes, its two halves
one after the other.

- **ccache in CI:** the host builds went through ccache in the dev container only; a runner had it
  not installed, and every run compiled every test again. The jobs of the tests, of clang and of
  C++20 install it now and keep its cache, one for each job, through the new actions
  `.github/actions/ccache`, which restores it, and `ccache-save`, which shows the job's hits and
  saves it, after failed tests as well; so a run compiles what changed since the last one.
- **`make cxx20-gcc` and `make cxx20-clang`** run each half of `make cxx20` alone, which still runs
  both. The job "Host tests in C++20" is now two, "Host tests in C++20 by GCC" and "... by clang".

On the update: nothing to do, unless a ruleset of the repository requires the check "Host tests in
C++20" to pass. It then waits for a job that no longer runs: require the two new ones in its place.
