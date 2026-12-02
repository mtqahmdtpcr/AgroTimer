#ifndef ADC_H
#define ADC_H

#include "type.h"
//declarations
void ADCinit(void); // set up the ADC pins and clock
f32 ADCip(u8 chno); // read one ADC channel, answer in volts

#endif
