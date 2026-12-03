#include "irrigation.h"
#include <LPC214x.h>
#include "lcd.h"
#include "keypad.h"
#include "menu.h"
#include "gpio.h"
#include "adc.h"
#include "rtc.h"
#include "uart.h"
#include "timer.h"
#include "shared_vars.h"

void estop_ack(void)
{
    __disable_irq();//block config menu (EINT1 IRQ) during ack
    IOCLR0=1<<PUMP_PIN;//double check: pump OFF
    pump_status=0; // main() must know the pump is off
    LCDinstruct(LCD_CLEAR);
    LCDstring("EMERGENCY STOP\nPUMP:OFF LATCHED");
    UART0printf("%s EINT2 EMERGENCY STOP | PUMP=OFF | LATCHED\n", RTCfetchtime());
    while (1)//wait for Estop release, with debounce 
    {
#if PROTEUS_MODE//proteus only
        PINSEL0&=~(3<<14); // P0.7 back to GPIO, so we can read the pin (Proteus only)
#endif
        while(!((IOPIN0>>ESTOP_PIN)&1));//wait until released
        delay_ms(20);//bouncing delay
        while(!((IOPIN0>>ESTOP_PIN)&1));//double check
#if PROTEUS_MODE//proteus only
        PINSEL0|=(3<<14); // P0.7 back to EINT2 (Proteus only)
#endif
        EXTINT=(1<<2); // clear the EINT2 flag
        while(KEYPADinput(1)!='D'); // wait for the D key
        while(KEYPADinput(1)!='#'); // then wait for the # key
        __disable_fiq(); // stop the emergency interrupt, so the pin cannot change now
#if PROTEUS_MODE//proteus only
        PINSEL0&=~(3<<14); // P0.7 back to GPIO, so we can read the pin (Proteus only)
#endif
        delay_ms(20); // wait, then check the pin again
        if((IOPIN0>>ESTOP_PIN)&1) // is the button still let go?
        {
#if PROTEUS_MODE//proteus only
            PINSEL0|=(3<<14); // P0.7 back to EINT2 (Proteus only)
#endif
            EXTINT=(1<<2); // clear the EINT2 flag
            estop_status=0; // emergency stop is cleared
            __enable_fiq(); // allow the emergency interrupt again
            UART0printf("%s E-STOP ACKNOWLEDGED | STANDBY\n",RTCfetchtime());
            refresh();
            break; // leave the wait loop, all done
        }
        else
        {
#if PROTEUS_MODE//proteus only
            PINSEL0|=(3<<14); // P0.7 back to EINT2 (Proteus only)
#endif
            __enable_fiq(); // allow the emergency interrupt again
        }
    }
    __enable_irq(); // allow normal interrupts again
}
void refresh(void)
{
	u8 moist=get_moisture(); // read soil moisture in percent
	f32 temp=get_temp(); // read temperature in degrees C
	LCDinstruct(LCD_CLEAR);
	if(moist==100) // 100% needs a shorter label, or the line is too long
		LCDstring("S:"); // short label, so the line fits in 16 letters
	else
		LCDstring("SOIL:"); // normal label
	LCDu32(moist); // show the moisture number
	LCDstring("% T:"); // show % and the T for temperature
	LCDf32(temp,1); // show temperature with 1 digit after the point
	LCDchar('C'); // C means degrees Celsius
	mode_auto?LCDstring("\nAUTO PUMP:"):LCDstring("\nMANUAL PUMP:"); // show the mode
	pump_status?LCDstring("ON"):LCDstring("OFF"); // show if the pump is on or off
	UART0printf("%s SOIL=%d%% TEMP=%fC PUMP=%s\n",RTCfetchtime(),moist,temp,pump_status?"ON":"OFF"); // send the same numbers to the PC
}

void config_menu_req(void)
{
	IOCLR0=1<<PUMP_PIN;//double check
	pump_status=0;
	UART0printf("%s EINT1 CONFIG REQUEST | PUMP=OFF\n",RTCfetchtime()); // log that the menu was opened
	config_menu();
	if(!estop_status) // only log this if no emergency happened
	{
		UART0printf("%s CONFIG EXIT | STANDBY\n",RTCfetchtime());
		refresh();
	}
	config_mode_triggered=0; // menu is done, clear the flag

}

void mode_change(void)
{
	pump_sw(OFF);//stop the pump before changing mode
	mode_auto^=1; // flip the mode: AUTO becomes MANUAL, and back
	UART0printf("%s MODE CHANGED TO %s\n",RTCfetchtime(),mode_auto?"AUTO":"MANUAL"); // log the new mode
	refresh();
}

void man_sw(void)
{
	if(pump_status) // pump is on, so turn it off
		pump_sw(OFF);
	else
		pump_sw(ON); // pump is off, so turn it on
	if(!estop_status) // only log this if no emergency happened
	{
		UART0printf("%s MANUAL PUMP:%s\n",RTCfetchtime(),pump_status?"ON":"OFF");
		refresh();
	}
}

void update_pump_state(void)
{
	u32 run_s = 0;
	if(stopwatch(STOPWATCH_CHECK,0)) // has the max run time passed?
	{
		pump_sw(OFF); // stop the pump
		UART0printf("%s PUMP TIMEOUT | PUMP=OFF | %ds | SOIL=%d%%\n",RTCfetchtime(),pump_duration,get_moisture()); // log why the pump stopped
		refresh();
	}
	else if(mode_auto&&(get_moisture()>=targ_soil_level)) // AUTO only: soil is wet enough now
	{
		run_s=(T0TC-sw_start)/1000000;// elapsed time till pump on
		pump_sw(OFF);
		UART0printf("%s TARGET REACHED | PUMP=OFF | %ds\n",RTCfetchtime(),run_s);// log how long the pump ran
		refresh();
	}
}

void checkalarm(void)
{

	if((!schd1_cmpltd)&&((CTIME0&0x001f3f00)==schd1)) // morning time not done yet, and the clock shows that time
	{
		if(get_moisture()<dry_soil_level) // soil is dry, so watering is needed
		{
			pump_sw(ON); // start the pump
			UART0printf("%s SCHEDULE MATCH | SOIL DRY | PUMP=ON\n",RTCfetchtime()); // log that watering started
			refresh();
		}
		else
			UART0printf("%s SCHEDULE MATCH | SOIL WET | PUMP=OFF\n",RTCfetchtime()); // log that watering was skipped, soil is wet
		schd1_cmpltd=1; // morning watering is done for today
	}
	
	if((!schd2_cmpltd)&&((CTIME0&0x001f3f00)==schd2)) // same check for the evening time (a second if, not else-if, so both can run)
	{
		if(get_moisture()<dry_soil_level) // soil is dry, so watering is needed
		{
			pump_sw(ON); // start the pump
			UART0printf("%s SCHEDULE MATCH | SOIL DRY | PUMP=ON\n",RTCfetchtime());
			refresh();
		}
		else
			UART0printf("%s SCHEDULE MATCH | SOIL WET | PUMP=OFF\n",RTCfetchtime());
		schd2_cmpltd=1; // evening watering is done for today
	}
}

f32 get_temp(void)
{
	f32 temp;
	temp=(ADCip(2)*100.0f); // LM35 gives 10 mV per degree, so volts x 100 = degrees C
	return temp;
}

u8 get_moisture(void)
{
	f32 temp;
	u8 percent;
	temp=ADCip(1); // read soil sensor volts
	temp=(temp>2.83870f)?2.83870f:temp; // driest soil is 2.84 V, never go above it
	temp=(temp<0.80645f)?0.80645f:temp; // wettest soil is 0.81 V, never go below it
	percent=10+(((2.83870f-temp)*90)/2.03225f); // change volts into percent, 10% to 100%
	//percent = 10 + ((ADC_at_10 - ADC_now) * (100 - 10)) / (ADC_at_10 - ADC_at_100);
	return percent;
}
