// A header of the project's own, no system header, that includes the core
// and uses it, for header.cpp.

#ifndef CORE_USER_H_
#define CORE_USER_H_

#include <Arduino.h>

inline void Greet() { Serial.write('g'); }

#endif  // CORE_USER_H_
