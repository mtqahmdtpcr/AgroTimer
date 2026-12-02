#ifndef ADC_DEFINES_H
#define ADC_DEFINES_H

//defines for clock
#include "clock.h"
#define ACLK 3000000 // ADC clock, 3 MHz
#define ACLKDIV ((PCLK/ACLK)-1) // divider that makes 3 MHz from PCLK
//define for pin connect block
#define AD01_PIN 28//for moisture sensor - p0.28
#define AD01_PIN_FUNC 1
#define AD02_PIN 29//for temp sensor - p0.29
#define AD02_PIN_FUNC 1
//defines for ad0cr
#define SEL_POS 0//8bits each representing each channel // channel bits start here
#define CLKDIV_POS 8//8bits // clock divider bits start here
#define PDNBIT_POS 21//1bit 1:active 0:powerdown // 1 = ADC power on
#define START_POS 24//3bits, but LSB is enough for s/w control // start bit, here we start a reading
//defines for ad0gdr
#define DONEBIT_POS 31//1bit // 1 = reading is ready
#define DATA_POS 6//10bits // answer bits start here

#endif
