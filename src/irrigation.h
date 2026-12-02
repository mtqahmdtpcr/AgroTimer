#ifndef IRRIGATION_H
#define IRRIGATION_H

#include "type.h"

#define ESTOP_PIN 7//estop p0.7 fiq

void estop_ack(void); // wait for release, then D and #, to clear the emergency stop
void refresh(void); // show soil, temp and pump on the LCD and UART
void config_menu_req(void); // open the settings menu after the config button
void mode_change(void); // flip between AUTO and MANUAL mode
void man_sw(void); // turn the pump on or off by hand
void update_pump_state(void); // stop the pump on timeout or when the soil is wet enough
void checkalarm(void); // check if a watering time has come
f32 get_temp(void); // read temperature in degrees C
u8 get_moisture(void); // read soil moisture in percent

#endif
