// Not reported by house-unused-core-include: a macro of the core, tested.

#include <Arduino.h>

#ifdef SERIAL_RX_BUFFER_SIZE
int const kBuffered{1};
#endif
