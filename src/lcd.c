#include "lcd.h"
#include "timer.h"
#include "lcd_defines.h"

void LCDinit()
{
	PINSEL0&=~(0xFFFF0000);//P0.8-P0.15 as GPIO
	PINSEL1&=~(0x0000000F);//P0.16-P0.17 as GPIO
	IODIR0|=(0x0003FF00);//P0.8-P0.17 as Output
	LCD_EN_LOW;
	delay_ms(15);//Wait>15ms after VCC rises
	
	LCDinstruct(0x30);        // Function reset 8-bit
	delay_ms(5); // short wait before the next reset
	LCDinstruct(0x30);        // Function reset 8-bit
	delay_us(160); // very short wait
	LCDinstruct(0x30);        // Function reset 8-bit
	delay_us(160);

	LCDinstruct(0x38);        // Function set: 8-bit, 2 line, 5x8 font
	LCDinstruct(LCD_OFF);     // Display off, cursor off, blink off
	LCDinstruct(LCD_CLEAR);   // Clear display
	LCDinstruct(0x06);        // Entry mode: increment cursor, no shift
	LCDinstruct(LCD_ON_CUR_OFF); // Display on, cursor off
	delay_ms(2);
	LCDstring("LCD INITIALISED");
	delay_ms(500);
	LCDinstruct(LCD_CLEAR);
}

void LCDsend(u8 data)
{
	IOCLR0 = LCD_DATA; // clear the data pins first
	IOSET0 = ((u32)data<<8); // put the byte on P0.8-P0.15
	LCD_EN_HIGH;//pulse the Enable pin high
	delay_us(1);//hold the pulse a moment
	LCD_EN_LOW;//pulse the Enable pin low, LCD reads the byte now
	delay_ms(2);//let the LCD finish
}

void LCDinstruct(u8 cmd)
{
	IOCLR0=LCD_RS;//RS low means this is a command
	LCDsend(cmd);
	if(cmd==LCD_CLEAR||cmd==LCD_HOME)//clear and home need more time
		delay_ms(2);
}

void LCDchar(u8 data)
{
	if(data=='\n')
		LCDinstruct(LCD_ROW2_COL1);
	else
	{
		IOSET0=LCD_RS;//RS high means this is a letter
		LCDsend(data);
	}
}

void LCDstring(const char* string)
{
	if (!string) return;//no text given, do nothing
	for(;*string;string++)//go through the text, letter by letter
			LCDchar((u8)*string);
}

void LCDs32(s32 num)
{
	u8 temp[11]; // room for the digits, backwards
	s8 i, maxflag = 0; // counter, and a flag for the biggest negative number

	if(num==0)//zero is a special case
	{
		LCDchar('0'); // just show 0
		return;
	}
	if(num<0)//negative number
	{
		LCDchar('-'); // show the minus sign
		if (num != (s32)0x80000000) // the smallest number cannot be flipped safely
			num = -num; // make it positive
		else
		{
			num=-(num+1); // flip it almost fully, fix the last digit later
			maxflag=1; // remember to fix the last digit
		}
	}
	for(i=0;num;num/=10,i++) // take the digits off, last one first
		temp[i]=(num%10)+'0'; // change a digit into a letter
	if (maxflag)//fix the last digit of the smallest number
		temp[0]++; // add 1 to the last digit
	for(i--;i>=0;i--) // show the digits in the right order
		LCDchar(temp[i]);
}

void LCDu32(u32 num)
{
	s8 i;
	u8 temp[11];
	if (num == 0) // zero is a special case
	{
		LCDchar('0'); // just show 0
		return;
	}
	for (i = 0; num; num /= 10, i++) // take the digits off, last one first
		temp[i] = (num % 10) + '0'; // change a digit into a letter
	for (i--; i >= 0; i--) // show the digits in the right order
		LCDchar(temp[i]);
}

void LCDf32(f32 num, u8 nod)
{
	u8 i, fract;
	if(num<0)//negative number
	{
		LCDchar('-'); // show the minus sign
		num=-num; // make it positive
	}
	LCDu32((u32)num); // show the whole-number part
	num=num-((u32)num); // keep only the part after the point
	if(nod>0) // only if digits after the point are wanted
	{
		LCDchar('.'); // show the decimal point
		for (i = 0; i < nod; i++) // one digit at a time
		{
			num *= 10; // move the next digit before the point
			fract = (u8)num; // take that digit
			LCDchar(fract + '0'); // change the digit into a letter
			num -= fract; // keep the rest for the next digit
		}
	}
}

void LCDCustChar(const u8* data, u8 loc)
{
	u8 i;
	if (!data)return;//no shape given, do nothing
	LCDinstruct(0x40+(8*(loc&0x07))); // go to the special-character memory, slot 0-7
	for (i = 0; i < 8; i++) // a shape is 8 rows
		LCDchar(data[i]); // send one row of the shape
	LCDinstruct(LCD_ROW1_COL1); // back to the start of the screen
}
