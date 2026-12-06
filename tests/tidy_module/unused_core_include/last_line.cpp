// A case of house-unused-core-include that it reports: an include on the
// last line of a file, which ends without an end of line. The fix-it removes
// the line, and nothing of it is left.

#include <stdint.h>

uint8_t Zero() { return 0; }

#include <Arduino.h>  // house: fix