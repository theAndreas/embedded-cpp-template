// A header of a library whose class holds an object of the core, so that a
// file calls a member of the core through it.

#ifndef DISPLAY_H_
#define DISPLAY_H_

#include <Arduino.h>

struct Display {
  HardwareSerial& out;
};

#endif  // DISPLAY_H_
