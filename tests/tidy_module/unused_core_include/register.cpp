// Not reported by house-unused-core-include: a register of the part, through
// the core and through <avr/io.h>.

#include <Arduino.h>
#include <avr/io.h>

void Clear() { PORTB = 0; }
