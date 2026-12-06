patch

`house-unused-core-include` takes a type of the core named with `const` or `volatile`. A patch
version: a project has nothing to do.

- **A type of the core with const, used:** the check reported an include of `Arduino.h` as unused
  where the file named a type of the core only with a qualifier, as `__FlashStringHelper const*`,
  the type `F()` gives, or `HardwareSerial const&`, and its fix-it took away what the file needs.
  Utl met it in `flash_string_view.h`, `error_group.h` and `messages.h`. The type under the
  qualifier now counts as named. `tests/tidy_module/unused_core_include/incomplete_class.cpp` and
  `qualified.cpp` hold the cases.
