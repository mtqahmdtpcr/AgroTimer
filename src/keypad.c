#include "keypad.h"
#include <LPC214x.h>
#include "timer.h"
#include "lcd.h"
#include "uart.h"
#include "shared_vars.h"
	
void KEYPADinit()
{
	PINSEL2&=~(1<<3);//keep P1.16-P1.23 as GPIO pins
	IODIR1|=0xf0000;//to rows as output 1.16 to 1.19
	IOCLR1=0xf0000;//to rows
	LCDstring("KEYPAD\nINITIALISED");
	delay_ms(500);
	LCDinstruct(LCD_CLEAR);
}

u8 KEYPADinput(u8 callfromestopack)
{
	s8 lut[][4]={'1','2','3','A', // key layout: rows are 1-2-3-A, 4-5-6-B, 7-8-9-C, *-0-#-D
							 '4','5','6','B',
							 '7','8','9','C',
							 '*','0','#','D'};
	u8 rownum=0,colnum=0,colvalue,i; // row, column and helper values
	if(callfromestopack)
		while((((IOPIN1>>20)&0xf)==0xf)); // wait for any key press
	else
	{
		while((((IOPIN1>>20)&0xf)==0xf)&&(!estop_status)); // wait for a key, or stop if emergency
		if(estop_status)
			return 0; // emergency happened, so no key
	}
	delay_ms(15);//bouncing delay
	colvalue=~((IOPIN1>>20)&0xf); // flip the bits: pressed column becomes 1
	colnum=(colvalue&0x1)?0:(colvalue&0x2)?1:(colvalue&0x4)?2:3; // find which column was pressed
	for(i=0;i<4;i++) // try each row, one by one
	{
		IOSET1=1<<(16+i); // turn on this row
		if(((IOPIN1>>(20+colnum))&1)) // is the pressed key in this row?
		{
			rownum=i; // remember the row
			IOCLR1=0xf0000; // turn all rows off again
			break;
		}
	}
	while(((IOPIN1>>20)&0xf)!=0xf); // wait until the key is let go
	delay_ms(250);//to avoid duplicate presses due to bouncing
	return lut[rownum][colnum];//give back the key from the table
}
