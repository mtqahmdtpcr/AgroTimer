#ifndef DELAY_H
#define DELAY_H

#include "type.h"
//prototypes
void TIMER0init(void); // start Timer0, one tick every 1 us
void delay_us(u32); // wait some microseconds
void delay_ms(u32); // wait some milliseconds
void delay_s(u32); // wait some seconds
void delay_m(u32); // wait some minutes
u8 stopwatch(u8 mode, u32 us); // non-blocking timer: set, check, cancel, reset
//stopwatch func macros
#define STOPWATCH_SET   0 // start the stopwatch
#define STOPWATCH_CHECK 1 // ask if the time is up
#define STOPWATCH_CANCEL 2 // stop it
#define STOPWATCH_STOP STOPWATCH_CANCEL // same as cancel
#define STOPWATCH_RESET  3 // start the same time again

#endif
