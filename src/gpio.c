#include "gpio.h"
#include <LPC214x.h>
#include "lcd.h"
#include "timer.h"
#include "uart.h"
#include "shared_vars.h"
#include "gpio_defines.h"

void GPIOinit()
{
	PINSEL0&=~(3<<(PUMP_PIN*2));//set as gpio // make P0.4 a plain GPIO pin
	PINSEL1&=~((3<<((MODE_PIN-16)*2))| // make P0.18 and P0.19 plain GPIO pins
						 (3<<((MANUAL_PIN-16)*2)));//set as gpio
	IODIR0|=1<<PUMP_PIN;//set pump pin as output // pump pin is an output
	IOCLR0=1<<PUMP_PIN;//off at beginning // pump OFF at start
	LCDstring("GPIO INITIALISED");
	delay_ms(500);
	LCDinstruct(LCD_CLEAR);
}

u8 mode_sw_status(void)
{
	if(!((IOPIN0>>MODE_PIN)&1)) // button pressed (pin is low)
	{
		delay_ms(20);//bouncing
		while(!((IOPIN0>>MODE_PIN)&1)); // wait until the button is let go
		delay_ms(20);//bouncing
		return 1; // yes, the button was pressed
	}
	return 0; // no, the button was not pressed
}

u8 man_sw_status(void)
{
	if(!((IOPIN0>>MANUAL_PIN)&1)) // button pressed (pin is low)
	{
		delay_ms(20);//bouncing
		while(!((IOPIN0>>MANUAL_PIN)&1)); // wait until the button is let go
		delay_ms(20);//bouncing
		return 1; // yes, the button was pressed
	}
	return 0; // no, the button was not pressed
}

void pump_sw(u8 mode)
{
    __disable_fiq(); // stop the emergency interrupt for a moment
    __disable_irq(); // stop normal interrupts too
    if((mode==ON)&&(pump_status==OFF)&&(!estop_status)) // only start if pump is off and no emergency
    {
        IO0SET=(1<<PUMP_PIN); // turn the pump ON
        pump_status=ON;
        stopwatch(STOPWATCH_SET,pump_duration); // start the max-run timer
    }
    else if((mode==OFF)&&(pump_status==ON)) // only stop if the pump is on
    {
        IOCLR0=(1<<PUMP_PIN); // turn the pump OFF
        pump_status=OFF;
        stopwatch(STOPWATCH_STOP,0); // cancel the max-run timer
    }
    __enable_irq(); // allow normal interrupts again
    __enable_fiq(); // allow the emergency interrupt again
}
