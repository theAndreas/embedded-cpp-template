// Not reported by house-unused-core-include: a type of the core named through
// another namespace's using-declaration, with the core included after the
// header that declares it.

#include <core_alias.h>
#include <Arduino.h>

alias::HardwareSerial* port{nullptr};
