minor

`add_host_tests()` takes the option `NO_PRETTY_VALUES`, with which CTest names the case of a
parameterized test as the test does.

- **Cases by their names in CTest:** CMake puts the value of the parameter, as GoogleTest prints it,
  in place of the case's name, for a struct its bytes: `.../16-byte object <40-00 ...>` rather than
  `.../One`. The addresses its pointers hold are among them and may change with every build. With
  `NO_PRETTY_VALUES`, the option of `gtest_discover_tests()`, the names stay. A new project's
  `CMakeLists.txt` passes it, as testing.md TS-14 gives each case a name.

On the update: a project whose parameterized tests name their cases adds `NO_PRETTY_VALUES` to its
calls of `add_host_tests()`; without it nothing changes. One that handed it on through `PROPERTIES`
takes it out there.
