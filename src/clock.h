#ifndef CLOCK_H
#define CLOCK_H

#define FOSC 12000000 // crystal speed, 12 MHz
#define CCLK (FOSC*5) // CPU speed, 60 MHz
#define PCLK (CCLK/4) // speed for most parts, 15 MHz

#endif
