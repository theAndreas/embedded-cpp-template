// Not reported by house-unused-core-include: a macro of the core, tested by
// #ifndef.

#include <Arduino.h>

#ifndef SERIAL_RX_BUFFER_SIZE
int const kUnbuffered{1};
#endif
