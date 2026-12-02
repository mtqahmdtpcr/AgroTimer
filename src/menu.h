#ifndef MENU_H
#define MENU_H

#include "type.h"

#define PERCENT_IP 0 // typing a percent value
#define HOUR_IP    1 // typing an hour
#define MINUTE_IP  2 // typing a minute
#define TIMER_IP  3 // typing seconds

void config_menu(void); // show the 1.RTC 2.SOIL 3.SCHED 4.TIME menu
void soil_settings(void); // change dry and target moisture
void alarm_settings(void); // change the two watering times
void pump_timer_settings(void); // change max pump run time
s16 takenumip(u8 mode,u16 value); // type a number on the keypad, -1 = cancelled

#endif
