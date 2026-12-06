// Not reported by house-unused-core-include: a macro of the core, tested by
// defined().

#include <Arduino.h>

#if defined(SERIAL_RX_BUFFER_SIZE)
int const kBuffered{1};
#endif
