// A header of the core that its main header includes, as the cores declare
// Serial in one of their own.

#ifndef CORES_DEMO_HARDWARESERIAL_H_
#define CORES_DEMO_HARDWARESERIAL_H_

#include <stdint.h>

class HardwareSerial {
 public:
  void write(uint8_t c);
};

extern HardwareSerial Serial;

#endif  // CORES_DEMO_HARDWARESERIAL_H_
