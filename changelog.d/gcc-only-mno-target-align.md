patch

`make tidy` reads the ESP32-S3's files again with the Arduino core 4.0. On the update: a project
that added `-mno-target-align` to the end of `GCC_ONLY_FLAGS` in
`tools/lib/build_systems/clang_database.py` as an exception of its own drops that line.

- **`-mno-target-align` is a flag of GCC alone:** the core 4.0 of pioarduino's
  platform-espressif32 61.04.00, on ESP-IDF 6.1, passes this Xtensa option of GCC, which tells
  the assembler not to align branch targets. clang stopped every translation unit at it as an
  unknown argument, so `make tidy` failed on every file of the ESP32. The database clang-tidy
  reads now leaves it out, as the other flags of code generation that clang does not know.
