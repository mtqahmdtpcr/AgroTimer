#include "timer.h"
#include "type.h"
#include <LPC214x.h>
#include "lcd.h"

#include "clock.h"
#define DELAY_PR ((PCLK/1000000)-1) // 14, so Timer0 counts every 1 us

static u8 timer0_started=0; // 0 = Timer0 not started yet

u32 sw_start=0;//T0TC value when SET was called
static u32 sw_duration=0;//how many us were asked for
static u8  sw_armed=0;//1 = a stopwatch is running, 0 = none

void TIMER0init()
{
	if(timer0_started) // already started, only show the message
	{
		LCDstring("TIMER0");
		LCDinstruct(LCD_ROW2_COL1);
		LCDstring("INITIALISED");
		delay_ms(500);
		LCDinstruct(LCD_CLEAR);
		return;
	}
	T0TCR=0x02;//reset TC and PC
	T0PR=DELAY_PR;//14: TC increments every 1 us
	T0MCR=0x00;//no match interrupt / reset - free-running
	T0PC=0; // clear the prescaler counter
	T0TC=0; // start counting from 0
	T0TCR=0x01;//enable Timer0, clear reset bit
	timer0_started=1; // remember that Timer0 is now running
}

static void delay_us_chunk(u32 us)
{
	u32 start;
	if(!timer0_started) // start Timer0 if it is not running yet
		TIMER0init();
	start=T0TC; // note the time now
	while((T0TC-start)<us); // wait until enough microseconds passed
}

void delay_us(u32 d)
{
	while(d)
	{
		u32 chunk=(d>1000000)?1000000:d; // wait in pieces of 1 second or less
		delay_us_chunk(chunk);
		d-=chunk; // this piece is done, do the next
	}
}

void delay_ms(u32 d)
{
	while(d)
	{
		u32 chunk=(d>1000)?1000:d; // wait in pieces of 1 second or less
		delay_us(chunk*1000);//chunk <= 1000, so <= 1,000,000 us
		d-=chunk;
	}
}

void delay_s(u32 d)
{
	u32 i;
	for(i=0;i<d;i++)//repeat once per second
		delay_ms(1000);//wait 1 second
}

void delay_m(u32 d)
{
	u32 i;
	for(i=0;i<d;i++) // repeat once per minute
		delay_s(60); // wait 1 minute
}

u8 stopwatch(u8 mode, u32 s)
{
	if(mode==STOPWATCH_SET) // user wants to start the stopwatch
	{
		if(!timer0_started) // start Timer0 if needed
			TIMER0init();
		sw_start=T0TC; // note the start time
		sw_duration=s*1000000; // seconds changed into microseconds
		sw_armed=1; // the stopwatch is now running
		return 0;
	}
	else if(mode==STOPWATCH_CANCEL) // user wants to stop it
	{
		sw_armed=0; // no stopwatch running now
		sw_start=0;
		sw_duration=0;
		return 0;
	}
	else if(mode==STOPWATCH_RESET) // user wants to start the same time again
	{
		if(!sw_armed) // nothing running, so nothing to restart
			return 0;//nothing running to restart - SET it first
		sw_start=T0TC;//same duration, new start, still armed
		return 0;
	}
	else if(mode==STOPWATCH_CHECK) // user asks if the time is up
	{
		if(!sw_armed) // no stopwatch running, so time is not up
			return 0;
		if((T0TC-sw_start)>=sw_duration) // enough time passed (works even after the counter wraps)
		{
			sw_armed=0;//one-shot: must SET again to reuse
			return 1;
		}
		return 0;
	}
	return 0; // unknown mode, do nothing
}
