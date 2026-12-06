// Not reported by house-unused-core-include: a member of the core's class,
// called through an object of another header's class, which includes the core
// itself.

#include <display.h>
#include <Arduino.h>

void Show(Display& display) { display.out.write(1); }
