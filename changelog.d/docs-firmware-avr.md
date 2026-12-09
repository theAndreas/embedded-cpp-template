patch

The rules a firmware gets name its standard and its checks, not a library's.

- **`docs/targets/avr.md`:** a firmware is built as `gnu++17` and writes `[[nodiscard]]` as it is;
  the profile named `gnu++11` and a `<PREFIX>_NODISCARD` that only a library has. A flash pointer
  read as one into RAM is shown by the board, not by a SelfCheck a firmware does not have, and
  the profile names the part the image is built for beside the ATmega328P it measures by.
- **`docs/testing.md`:** a firmware has four kinds of test, not five, and its compiler is
  avr-gcc 14 in C++17; an Arduino library's 7.3 in C++11 and a CMake library's 14 in C++11.
- **`docs/misra.md`:** Rule 4.1.1 names C++17 for a firmware.

On the update: a firmware that wrote these departures into its own notes can drop them.
