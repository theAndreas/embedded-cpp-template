// The main header of a core, as an Arduino core's cores/<name>/Arduino.h is to
// a project: it declares some of the core itself and brings the rest through
// headers of its own, of the core, of the variant and of avr-libc, as the cores
// do. house-unused-core-include takes every header in a folder cores/<name>/ or
// variants/ and every avr/io*.h for one of the core, as tests/tidy_module.py
// lists them in misc-include-cleaner.IgnoreHeaders.

#ifndef CORES_DEMO_ARDUINO_H_
#define CORES_DEMO_ARDUINO_H_

#include <avr/io.h>
#include <stdint.h>

#include "HardwareSerial.h"
#include "pins_arduino.h"

#define HIGH 0x1
#define SERIAL_RX_BUFFER_SIZE 64

extern "C" {
typedef unsigned int word;

void digitalWrite(uint8_t pin, uint8_t value);
}

// Declared and never defined, as the cores' __FlashStringHelper, the type F()
// gives: a file names it only through a pointer.
class FlashText;

template <typename Value>
struct CoreBox {
  Value value;
};

#endif  // CORES_DEMO_ARDUINO_H_
