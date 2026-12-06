// Not reported by house-unused-core-include: a call in a template that is never
// instantiated, whose overload is chosen where it would be.

#include <Arduino.h>

template <typename Value>
void Write(Value value) {
  digitalWrite(13, value);
}
