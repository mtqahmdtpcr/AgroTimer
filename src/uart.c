#include "uart.h"
#include <LPC214x.h>
#include "lcd.h"
#include "timer.h"
#include "rtc.h"
#include <stdarg.h>
#include "uart_defines.h"


void UART0init(void)
{
	//PIN CONFIG
	PINSEL0&=~((3<<(TXD0_PIN*2))|(3<<(RXD0_PIN*2))); // clear the pin settings first
	PINSEL0|=(TXD0_PIN_FUNC<<(TXD0_PIN*2))|(RXD0_PIN_FUNC<<(RXD0_PIN*2)); // make P0.0 and P0.1 UART pins
	//LCR CONFIG
	U0LCR|=(U0LCR_WL<<U0LCR_WL_POS)|(1<<U0LCR_DLAB_POS); // 8 data bits, and open the baud registers
	//BAUD CONFIG
	U0DLL=0xff&UDIVISOR; // low part of the baud divider
	U0DLM=(UDIVISOR>>8)&0xff; // high part of the baud divider
	U0LCR&=~(1<<U0LCR_DLAB_POS); // close the baud registers
	//FIFO CONFIG
	U0FCR=(U0FCR_FIFO_EN<<U0FCR_FIFO_POS)|(U0FCR_FIFO_RESET<<U0FCR_FIFO_RESET_POS); // switch the FIFO on, and reset both sides
	LCDstring("UART0");
	LCDinstruct(LCD_ROW2_COL1);
	LCDstring("INITIALISED");
	delay_ms(500);
	LCDinstruct(LCD_CLEAR);
}

void UART0TXchar(u8 data)
{
	if(data=='\n')
	{
		while(!((U0LSR>>5)&1)); // wait until the UART is free to send
		U0THR='\r';
	}
	while(!((U0LSR>>5)&1)); // wait until the UART is free to send
	U0THR=data; // put the letter into the send register
}

void UART0TXstring(char* string)
{
	for(;*string;string++) // go through the text, letter by letter
			UART0TXchar(*string); // send this letter
}

void UART0TXu32(u32 num)
{
	s8 i;
	u8 temp[11];

	if(num==0) // zero is a special case
	{
		UART0TXchar('0'); // just send 0
		return;
	}
	for (i = 0; num; num /= 10, i++) // take the digits off, last one first
		temp[i] = (num % 10) + '0'; // change a digit into a letter
	for (i--; i >= 0; i--) // send the digits in the right order
		UART0TXchar(temp[i]);
}

void UART0TXf32_1dec(f32 num)
{
    UART0TXu32((u32)num); // send the whole-number part
    UART0TXchar('.'); // send the decimal point
		num-=(u32)num; // keep only the part after the point
    UART0TXchar(((u32)(num*10))+'0'); // send the first digit after the point
}

void UART0printf(const char*format,...)
{
    va_list args; // list of the extra values given to printf
    va_start(args,format); // start reading the extra values
    while(*format) // go through the text, letter by letter
    {
        if(*format=='%') // % means a value follows
        {
            format++; // move to the letter after %
            switch(*format)
            {
                case'd':UART0TXu32(va_arg(args,u32));break; // %d means a whole number
                case'f':UART0TXf32_1dec((f32)va_arg(args,double));break; // %f means a decimal number
                case's':UART0TXstring(va_arg(args,char*));break; // %s means a word
                case'%':UART0TXchar('%');break; // %% means just the % sign
                case'\0':va_end(args);return; // end of the text, so stop
                default:UART0TXchar('%'); // unknown % letter, so send the % as it is
												UART0TXchar((u8)*format);
												break;
            }
        }
        else
            UART0TXchar((u8)*format); // send this letter as it is
        format++; // move to the next letter
    }
    va_end(args); // finish reading the extra values
}
