#include <LPC214x.h>
#include "type.h"
#include "timer.h"
#include "lcd.h"
#include "gpio.h"
#include "keypad.h"
#include "adc.h"
#include "rtc.h"
#include "interrupt.h"
#include "uart.h"
#include "irrigation.h"
#include "menu.h"

volatile u8 estop_status=0; // 0 = no emergency stop now
volatile u8 config_mode_triggered=0; // 0 = config menu not asked for yet
volatile u8 pump_status=0; // pump starts OFF
u8 mode_auto=0; // starts in MANUAL mode
u16 pump_duration=120; // max pump run is 120 seconds
u8 dry_soil_level=35; // pump starts when soil is below 35%
u8 targ_soil_level=60; // pump stops when soil reaches 60%
u8 schd1_cmpltd=0; // morning watering not done yet
u8 schd2_cmpltd=0; // evening watering not done yet
u32 schd1=0; // morning time is set below
u32 schd2=0; // evening time is set below
u8 midnight_reset_done=0; // midnight clear not done yet

#define SCHDL1_HR 6 // morning watering at 6 o'clock
#define SCHDL1_MN 0 // morning watering, minute 0
#define SCHDL2_HR 18 // evening watering at 6 pm
#define SCHDL2_MN 0 // evening watering, minute 0


s32 main()
{
	u8 sec=0,last_sec=0;
	schd1=((SCHDL1_HR&0x1f)<<16)|((SCHDL1_MN&0x3f)<<8);//time=((hr&0x1f)<<16)|((min&0x3f)<<8);
	schd2=((SCHDL2_HR&0x1f)<<16)|((SCHDL2_MN&0x3f)<<8);//time=((hr&0x1f)<<16)|((min&0x3f)<<8);
	LCDinit(); // LCD first, so we can see errors on screen
	GPIOinit();
	IOCLR0=(1<<PUMP_PIN);pump_status=OFF; // pump OFF before anything else
	KEYPADinit();
	ADCinit();
	RTCinit();
	TIMER0init();
	VICinit();
	UART0init();
	UART0printf("AGROTIMER READY | %s %s | MANUAL\n",RTCfetchdate(),RTCfetchtime()); // log that the system started
	refresh(); // show the first screen
	while(1)
	{
		if(estop_status) // emergency stop is on
			estop_ack();
		if((!estop_status)&&config_mode_triggered) // config button pressed, and no emergency
			config_menu_req();
		if((!estop_status)&&mode_sw_status()) // mode button pressed, and no emergency
			mode_change();
		if((!estop_status)&&(!mode_auto)&&man_sw_status()) // manual button pressed, only in MANUAL mode
			man_sw();
		if((!estop_status)&&pump_status) // pump is running, so check if it must stop
			update_pump_state();
		if((HOUR==0)&&(MIN==0)&&!midnight_reset_done) // it is midnight, and we did not clear yet today
		{
			schd1_cmpltd = 0; // morning watering can run again tomorrow
			schd2_cmpltd = 0; // evening watering can run again tomorrow
			midnight_reset_done = 1; // do this clear only once per midnight
		}
		if(midnight_reset_done&&(HOUR!=0)) // past midnight now, so allow the next clear
			midnight_reset_done=0;
		if((!estop_status)&&((!schd1_cmpltd)||(!schd2_cmpltd))&&mode_auto) // AUTO mode, and a watering time is still pending
			checkalarm();
		sec=SEC; // read the clock seconds
		if(sec!=last_sec) // a new second started
		{
			last_sec=sec;
			if((!estop_status)&&(!(last_sec%5))) // every 5 seconds, update the screen
				refresh();
		}
	}
}
