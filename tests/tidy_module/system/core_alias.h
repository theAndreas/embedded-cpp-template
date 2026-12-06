// A namespace that takes a type of the core by a using-declaration, so that a
// file names the core's type through it.

#ifndef CORE_ALIAS_H_
#define CORE_ALIAS_H_

#include <Arduino.h>

namespace alias {
using ::HardwareSerial;
}  // namespace alias

#endif  // CORE_ALIAS_H_
