#include "interrupt.h"
#include "type.h"
#include <LPC214x.h>
#include "lcd.h"
#include "timer.h"
#include "gpio.h"
#include "interrupt_defines.h"
#include "shared_vars.h"

void VICinit()
{
	//pinconfig
	PINSEL0&=~((3<<(EINT1_PIN*2))|(3<<(EINT2_PIN*2))); // clear the pin settings first
	PINSEL0|=(EINT1_PIN_FUNC<<(EINT1_PIN*2))|(EINT2_PIN_FUNC<<(EINT2_PIN*2)); // make P0.3 and P0.7 interrupt pins
	//EXTINT
	EXTMODE|=(1<<1)|(1<<2);//edge trigger for eint1 and eint2 
	EXTPOLAR&=~((1<<1)|(1<<2));//falling edge for eint1 and eint2
	EXTINT=(1<<1)|(1<<2);//resetting
	//Select fiq
	VICIntSelect&=~((1<<EINT1_VIC_CH_NO)|(1<<EINT2_VIC_CH_NO)); // first, make both normal interrupts
	VICIntSelect|=1<<EINT2_VIC_CH_NO; // EINT2 is the fast emergency interrupt (FIQ)
	//Address
	VICVectAddr0=(u32)config_eint1_virq0_isr; // tell the CPU where the config code is
	//control
	VICVectCntl0=(1<<5)|EINT1_VIC_CH_NO; // enable this slot and pick channel 15
	//Enable
	VICIntEnable|=(1<<EINT1_VIC_CH_NO)|(1<<EINT2_VIC_CH_NO); // switch EINT1 and EINT2 on
#if DEBUG_MODE//debug EINT3 setup
	PINSEL1&=~(3<<((EINT3_PIN-16)*2)); // clear the P0.20 pin setting first
	PINSEL1|=(EINT3_PIN_FUNC<<((EINT3_PIN-16)*2));
	EXTMODE|=(1<<3); // EINT3 reacts to a press, not a held level
	EXTPOLAR&=~(1<<3); // react when the button goes down
	EXTINT=(1<<3); // clear any old EINT3 flag
	VICVectAddr1=(u32)debug_eint3_virq1_isr; // tell the CPU where the debug code is
	VICVectCntl1=(1<<5)|EINT3_VIC_CH_NO; // enable slot 1 and pick channel 17
	VICIntEnable|=(1<<EINT3_VIC_CH_NO); // switch EINT3 on
#endif
	LCDstring("VIC INITIALISED");
	delay_ms(500);
	LCDinstruct(LCD_CLEAR);
}

void config_eint1_virq0_isr()__irq
{
	IOCLR0=1<<PUMP_PIN; // pump OFF at once, safety first
	config_mode_triggered=1; // tell main() to open the menu
	pump_status=0; // main() must know the pump is off
	EXTINT=1<<1; // clear the EINT1 flag
	VICVectAddr=0; // tell the CPU the interrupt is finished
}

void estop_eint2_fiq_isr(void)__irq
{
	IOCLR0=1<<PUMP_PIN; // pump OFF at once, safety first
	estop_status=1; // tell main() the emergency stop is on
	pump_status=0;
	EXTINT=1<<2; // clear the EINT2 flag
	//VICVectAddr=0;//not needed for fiq
}

#if DEBUG_MODE//debug EINT3 isr
void debug_eint3_virq1_isr(void)__irq
{
	CCR&=~(1<<0);//disable rtc clock
	MIN=(MIN+1)%60;//+1min,rollover 60
	if(!MIN) // minute went back to 0, so hour must go up
		HOUR=(HOUR+1)%24;//hour rollover
	CCR|=1<<0;//enable rtc clock
	EXTINT=1<<3; // clear the EINT3 flag
	VICVectAddr=0; // tell the CPU the interrupt is finished
}
#endif
