// A header of a library that includes the core and uses it, which a file that
// includes it and the core does not make a user of the core.

#ifndef USES_CORE_H_
#define USES_CORE_H_

#include <Arduino.h>

inline void Hello() { Serial.write('h'); }

#endif  // USES_CORE_H_
