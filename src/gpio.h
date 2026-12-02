#ifndef GPIO_H
#define GPIO_H

#define ON 1 // value for ON
#define OFF 0 // value for OFF
#define PUMP_PIN 4//p0.4, output

#include "type.h"

void GPIOinit(void); // set pump and switch pins as in or out
u8 mode_sw_status(void); // 1 = mode button was pressed
u8 man_sw_status(void); // 1 = manual pump button was pressed
void pump_sw(u8); // the only place that turns the pump on or off

#endif
