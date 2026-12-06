// The cases of house-unused-core-include that it reports: a file that includes
// the core, or avr-libc's <avr/io.h>, and names nothing that either declares.
// A line that the check reports ends in a comment `house: fix`; any other line
// must not be reported. The other files of this folder are the cases it does
// not report, one in each, as one name of the core makes the whole file a
// user of it. tests/tidy_module.py runs the check on each and compiles it as
// C++11.

// The header of a library that includes the core and uses it: what it names
// does not count for this file.
#include <uses_core.h>
// Reported, with a fix-it that removes the line.
#include <Arduino.h>  // house: fix
#include <avr/io.h>   // house: fix
#include <stdint.h>
// Not reported, as misc-include-cleaner keeps them.
#include <pins_arduino.h>  // IWYU pragma: keep
#include <avr/iodemo.h>     // IWYU pragma: export

// A macro that is not defined names nothing, as an include guard does.
#ifdef NOT_DEFINED
#endif

// uint8_t comes through the core as well, but from <stdint.h>, which this file
// includes for it.
uint8_t Twice(uint8_t value) { return static_cast<uint8_t>(value * 2U); }

void Greets() { Hello(); }
