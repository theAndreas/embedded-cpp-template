// A header of a library that includes the core and uses it, a declaration and
// a macro of it, which a file that includes it and the core does not make a
// user of the core.

#ifndef USES_CORE_H_
#define USES_CORE_H_

#include <Arduino.h>

inline void Hello() { Serial.write('h'); }
inline int Level() { return HIGH; }

#endif  // USES_CORE_H_
