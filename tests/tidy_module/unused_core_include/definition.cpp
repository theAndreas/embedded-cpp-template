// Not reported by house-unused-core-include: the definition of a function the
// core declares, whose C linkage its declaration gives.

#include <Arduino.h>
#include <stdint.h>

void digitalWrite(uint8_t pin, uint8_t value) {
  static_cast<void>(pin);
  static_cast<void>(value);
}
