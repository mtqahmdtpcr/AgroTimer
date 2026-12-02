#ifndef RTC_H
#define RTC_H

#include "type.h"

void RTCinit(void); // start the real-time clock
void RTCcnfgWlcd(void); // set date and time from the keypad
char* RTCfetchtime(void); // give time as text, like 06:00:00
char* RTCfetchdate(void); // give date as text, like 02/12/2026

#endif
