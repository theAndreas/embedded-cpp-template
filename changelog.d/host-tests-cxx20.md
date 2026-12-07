minor

The tests on the host run a second time as C++20, by GCC and by clang: `make cxx20`, part of
`make check`, and a job of CI. A minor version: every project copies a block into its
`CMakeLists.txt`, and meets findings where its code or its tests use what C++20 removes or
deprecates, as an increment of a volatile, which it fixes before it commits the update.

- **The tests as C++20 (ROADMAP E-2):** a library promises C++11 and is checked as gnu++11 and
  C++17, while a user's newer toolchain, a core as the ESP32's or a program on a host, builds it
  as C++20, which deprecates or changes what C++17 allows: an increment of a volatile, a volatile
  parameter, a comparison that a reversed `operator==` makes ambiguous. `cmake/checks.cmake`
  declares the option `<PREFIX>_CXX20`, and `CMakeLists.txt` builds by it the code, the tests and
  what must not compile or must warn as C++20; the presets `cxx20` and `clang-cxx20`, with their
  `ci-` twins, turn it on, and `make cxx20` runs both. A firmware's code is built so as well, as
  a target's core may. A build for a target keeps its standard. `tests/check.sh` checks that an
  increment of a volatile, in the code and in a test, passes `make tests` and fails both presets.

On the update: `CMakeLists.txt` is the project's, so copier leaves it, and the configure of
`make cxx20` fails until it reads the option, rather than build C++17 under the name of C++20.
Copy the block `if(<PREFIX>_CXX20)` of the template's `CMakeLists.txt`, after the include of
`cmake/checks.cmake` in a library, after that of GoogleTest in a firmware, and use its standards
where the old file names its own: the `-std=` of the library, the `target_compile_features()` of
the tests, and the `STANDARDS` of the compile tests.
