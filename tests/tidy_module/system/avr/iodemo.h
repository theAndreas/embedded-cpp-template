// The header of a part, as avr-libc's avr/iom328p.h, with its registers.

#ifndef AVR_IODEMO_H_
#define AVR_IODEMO_H_

#include <stdint.h>

#define PORTB (*(volatile uint8_t*)(0x25))

#endif  // AVR_IODEMO_H_
