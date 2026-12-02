#ifndef SHARED_VARS_H
#define SHARED_VARS_H

#include "type.h"

#define PROTEUS_MODE 0//1=Proteus,0=hardware
#define DEBUG_MODE 0//1=EINT3 debug on,0=off

extern volatile u8 estop_status; // 1 = emergency stop is on
extern volatile u8 config_mode_triggered; // 1 = config button was pressed
extern volatile u8 pump_status; // 1 = pump is ON, 0 = OFF
extern u8 mode_auto; // 1 = AUTO mode, 0 = MANUAL mode
extern u16 pump_duration; // max pump run time, in seconds
extern u8 dry_soil_level; // pump starts when soil is below this %
extern u8 targ_soil_level; // pump stops when soil reaches this %
extern u8 schd1_cmpltd; // 1 = morning watering already done today
extern u8 schd2_cmpltd; // 1 = evening watering already done today
extern u32 schd1; // morning watering time, hour and minute packed in one number
extern u32 schd2; // evening watering time, hour and minute packed in one number
extern u8 midnight_reset_done; // 1 = today's done-flags already cleared at midnight
extern u32 sw_start; // timer count when the pump stopwatch was started

#endif
