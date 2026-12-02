#include "adc.h"
#include <LPC214x.h>
#include "timer.h"
#include "lcd.h"
#include "adc_defines.h"

void ADCinit()
{
	PINSEL1&=~((3<<((AD01_PIN-16)*2))| // clear the old pin settings first
						 (3<<((AD02_PIN-16)*2)));//cleared
	
	PINSEL1|=(AD01_PIN_FUNC<<((AD01_PIN-16)*2))| // make P0.28 and P0.29 ADC pins
					 (AD02_PIN_FUNC<<((AD02_PIN-16)*2));
	
	AD0CR|=(ACLKDIV<<CLKDIV_POS)| // set the ADC clock divider
				(1<<PDNBIT_POS); // switch the ADC power on
	
	LCDstring("ADC INITIALISED");
	delay_ms(500);
	LCDinstruct(LCD_CLEAR);
}

f32 ADCip(u8 chno)
{
	u32 temp_ADDR;
	u16 dval;
	f32 ear;
	AD0CR&=~(0xff<<SEL_POS);//clear sel // clear the old channel choice
	AD0CR|=(1<<chno)|//select needed channel // pick the channel we want
				(1<<START_POS);//start conversion // start the reading
	delay_us(3); // wait a little for the reading
	do
	{
		temp_ADDR=AD0GDR; // read the ADC answer register
	}while(!((temp_ADDR>>DONEBIT_POS)&1)); // wait until the reading is done
	AD0CR&=~(1<<START_POS);//end conv // stop the reading
	dval=(temp_ADDR>>DATA_POS)&0x3ff; // take the 10-bit answer
	ear=(dval)*(3.3f/0x3ff); // change counts into volts (0 to 3.3 V)
	return ear;
}
