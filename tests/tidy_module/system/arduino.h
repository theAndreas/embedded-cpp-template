// A system header to the cases, as the Arduino core's Arduino.h is to a
// project: it declares byte and uses it itself, which house-arduino-byte does
// not report.

#ifndef ARDUINO_H_
#define ARDUINO_H_

#include <stdint.h>

// In extern "C", as the cores declare it.
extern "C" {
typedef uint8_t byte;

byte CoreReadsAByte();
}

#endif  // ARDUINO_H_
