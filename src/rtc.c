#include "rtc.h"
#include <LPC214x.h>
#include "timer.h"
#include "lcd.h"
#include "keypad.h"
#include "shared_vars.h"
#include "uart.h"

#if PROTEUS_MODE // Proteus only: the clock needs a prescaler
	#include "clock.h"
	#define PREINTVAL ((int)(PCLK/32768)-1) // prescaler value for the RTC clock
	#define PREFRACVAL (PCLK-((PREINTVAL+1)*32768)) // fine part of the prescaler value
#endif

static u8 datevalidation(u8 day, u8 month, u16 year);
void RTCinit()
{
	CCR|=1<<1;//reset
	CCR&=~(1<<1);//release reset
#if !PROTEUS_MODE
	CCR|=1<<4;//use dedicated clk for rtc
#else
	PREINT=PREINTVAL; // set the prescaler (Proteus only)
	PREFRAC=PREFRACVAL; // set the fine prescaler (Proteus only)
#endif
	CCR|=1<<0;//enable
	LCDstring("RTC INITIALISED");
	delay_ms(500);
	LCDinstruct(LCD_CLEAR);
}

void RTCcnfgWlcd()
{
	s8 mode=0,kpin=0,day=0,month=0;
	s32 temp=0,year=0;
	CCR&=~(1<<0);//disable rtc
	CCR|=1<<1;//reset seconds
	CCR&=~(1<<1);//release reset
	LCDinstruct(LCD_ON_CUR_ON); // show the cursor, so the user sees where to type
INIP:
	LCDinstruct(LCD_CLEAR);
	LCDstring(RTCfetchtime());
	LCDinstruct(LCD_ROW1_COL1+5);
	LCDstring("   ");
	LCDinstruct(0xc0);
	LCDstring(RTCfetchdate());
	LCDinstruct(LCD_ROW2_COL1+11);
	LCDstring("#=OK");
	
	while(!estop_status)
	{
		if(mode==0)//hour
		{
			if(!kpin)
			{
				LCDinstruct(0x80);
				kpin=KEYPADinput(0);
				if(!kpin)
					break;
				if(kpin=='#') // # means keep the old value and move on
				{
					kpin=temp=0;
					mode++;
					continue;
				}
				else if(kpin=='*') // * means skip to the last
				{
					day=DOM; // keep the old day
					month=MONTH;
					year=YEAR;
					mode=5;
					continue;
				}
				if(!(kpin<=57&&kpin>=48)) // not a digit key (48='0', 57='9'), so ignore it
					continue;
				temp=(kpin-48)*10; // first digit of the hour, times 10
				LCDchar(kpin); // show the digit typed
			}
			else
			{
				LCDinstruct(0x81);
				kpin=KEYPADinput(0);
				if(!kpin)
					break;
				if(kpin=='*')
				{
					day=DOM;
					month=MONTH;
					year=YEAR;
					mode=5;
					continue;
				}
				else if(!(kpin<=57&&kpin>=48))
					continue;
				temp+=(kpin-48); // add the second digit
				if(temp>23) // hour cannot be more than 23
				{
					temp=kpin=0;
					LCDinstruct(LCD_CLEAR);
					LCDstring("INVALID INPUT!\nPRESS ANY KEY");
					KEYPADinput(0);
					goto INIP; // start again from the top
				}
				LCDchar(kpin);
				mode++;
				HOUR=temp; // save the hour into the clock
				temp=kpin=0;
			}
		}
		else if(mode==1)//minute
		{
			if(!kpin)
			{
				LCDinstruct(0x83);
				kpin=KEYPADinput(0);
				if(!kpin)
					break;
				if(kpin=='#') // # means keep the old value and move on
				{
					kpin=temp=0;
					mode++;
					continue;
				}
				else if(kpin=='*') // * means skip to the date
				{
					day=DOM;
					month=MONTH;
					year=YEAR;
					mode=5;
					continue;
				}
				if(!(kpin<=57&&kpin>=48))
					continue;;
				temp=(kpin-48)*10; // first digit of the minute, times 10
				LCDchar(kpin);
			}
			else
			{
				LCDinstruct(0x84);
				kpin=KEYPADinput(0);
				if(!kpin)
					break;
				if(kpin=='*')
				{
					day=DOM;
					month=MONTH;
					year=YEAR;
					mode=5;
					continue;
				}
				else if(!(kpin<=57&&kpin>=48))
					continue;
				temp+=(kpin-48);
				if(temp>59) // minute cannot be more than 59
				{
					temp=kpin=0;
					LCDinstruct(LCD_CLEAR);
					LCDstring("INVALID INPUT!\nPRESS ANY KEY");
					KEYPADinput(0);
					goto INIP;
				}
				LCDchar(kpin);
				mode++;
				MIN=temp; // save the minute into the clock
				temp=kpin=0;
			}
		}
		else if(mode==2)//day
		{
			if(!kpin)
			{
				LCDinstruct(0xc0);
				kpin=KEYPADinput(0);
				if(!kpin)
					break;
				if(kpin=='#') // # means keep the old day and move on
				{
					day=DOM;
					kpin=temp=0;
					mode++;
					continue;
				}
				else if(kpin=='*') // * means skip to the last
				{
					day=DOM;
					month=MONTH;
					year=YEAR;
					mode=5;
					continue;
				}
				if(!(kpin<=57&&kpin>=48))
					continue;
				temp=(kpin-48)*10; // first digit of the day, times 10
				LCDchar(kpin);
			}
			else
			{
				LCDinstruct(0xc1);
				kpin=KEYPADinput(0);
				if(!kpin)
					break;
				if(kpin=='*')
				{
					day=DOM;
					month=MONTH;
					year=YEAR;
					mode=5;
					continue;
				}
				else if(!(kpin<=57&&kpin>=48))
					continue;
				temp+=(kpin-48);
				if(temp>31||!temp) // day cannot be 0 or more than 31
				{
					temp=kpin=0;
					LCDinstruct(LCD_CLEAR);
					LCDstring("INVALID INPUT!\nPRESS ANY KEY");
					KEYPADinput(0);
					goto INIP;
				}
				LCDchar(kpin);
				mode++;
				day=temp; // save the day
				kpin=temp=0;
			}
		}
		else if(mode==3)//month
		{
			LCDinstruct(0xc0);
			LCDchar((day/10)+48); // change to saved day, first digit
			LCDchar((day%10)+48); // change to saved day, second digit
			if(!kpin)
			{
				LCDinstruct(0xc3);
				kpin=KEYPADinput(0);
				if(!kpin)
					break;
				if(kpin=='#') // # means keep the old month and move on
				{
					month=MONTH;
					kpin=temp=0;
					mode++;
					continue;
				}
				else if(kpin=='*') // * means skip to the year
				{
					month=MONTH;
					year=YEAR;
					mode=5;
					continue;
				}
				if(!(kpin<=57&&kpin>=48))
					continue;
				temp=(kpin-48)*10; // first digit of the month, times 10
				LCDchar(kpin);
			}
			else
			{
				LCDinstruct(0xc4);
				kpin=KEYPADinput(0);
				if(!kpin)
					break;
				if(kpin=='*')
				{
					month=MONTH;
					year=YEAR;
					mode=5;
					continue;
				}
				if(!(kpin<=57&&kpin>=48))
					continue;
				temp+=(kpin-48);
				if(temp>12||temp==0) // month cannot be 0 or more than 12
				{
					kpin=temp=0;
					LCDinstruct(LCD_CLEAR);
					LCDstring("INVALID INPUT!\nPRESS ANY KEY");
					KEYPADinput(0);
					goto INIP;
				}
				LCDchar(kpin);
				mode++;
				month=temp; // save the month
				temp=0;
			}
		}
		else if(mode==4)//year
		{
			LCDinstruct(0xc0);
			LCDchar((day/10)+48);
			LCDchar((day%10)+48);
			LCDinstruct(0xc3);
			LCDchar((month/10)+48);
			LCDchar((month%10)+48);
			if(!temp) // no year digit typed yet
			{
				LCDinstruct(0xc6);
				kpin=KEYPADinput(0);
				if(!kpin)
					break;
				if(kpin=='#') // # means keep the old year and move on
				{
					year=YEAR;
					kpin=temp=0;
					mode++;
					continue;
				}
				else if(kpin=='*') // * means finish with the old year
				{
					year=YEAR;
					mode=5;
					continue;
				}
				if(!(kpin<=57&&kpin>=49)) // first year digit must be 1 to 9, not 0
					continue;
				temp=(temp*10)+(kpin-48); // add the digit to the year
				LCDchar(kpin);
			}
			else if(!(temp/10)) // only one year digit typed so far
			{
				LCDinstruct(0xc7);
				kpin=KEYPADinput(0);
				if(!kpin)
					break;
				if(kpin=='#')
				{
					year=YEAR;
					kpin=temp=0;
					mode++;
					continue;
				}
				else if(kpin=='*')
				{
					year=YEAR;
					mode=5;
					continue;
				}
				if(!(kpin<=57&&kpin>=48))
					continue;
				temp=(temp*10)+(kpin-48);
				LCDchar(kpin);
			}
			else if(!(temp/100)) // only two year digits typed so far
			{
				LCDinstruct(0xc8);
				kpin=KEYPADinput(0);
				if(!kpin)
					break;
				if(kpin=='#')
				{
					year=YEAR;
					kpin=temp=0;
					mode++;
					continue;
				}
				else if(kpin=='*')
				{
					year=YEAR;
					mode=5;
					continue;
				}
				if(!(kpin<=57&&kpin>=48))
					continue;
				temp=(temp*10)+(kpin-48);
				LCDchar(kpin);
			}
			else
			{
				LCDinstruct(0xc9);
				kpin=KEYPADinput(0);
				if(!kpin)
					break;
				if(kpin=='*')
				{
					year=YEAR;
					mode=5;
					continue;
				}
				if(!(kpin<=57&&kpin>=48))
					continue;
				temp=(temp*10)+(kpin-48);
  			LCDchar(kpin);
				mode++;
				year=temp; // save the year
				temp=0;
			}
		}
		else
		{
			if(datevalidation(day,month,year)) // is this a real date?
			{
				DOM=day; // save the day into the clock
				MONTH=month; // save the month into the clock
				YEAR=year; // save the year into the clock
				DOW=(year-(month<3)+(year-(month<3))/4-(year-(month<3))/100+(year-(month<3))/400+"\0\3\2\5\0\3\5\1\4\6\2\4"[month-1]+day)%7; // work out the day of the week from the date
				LCDinstruct(LCD_ON_CUR_OFF);
				LCDinstruct(LCD_CLEAR);
				LCDstring("SUCCESSFULL!\nPRESS ANY KEY"); // tell the user it worked
				UART0printf("%s RTC UPDATED | %s %s\n",RTCfetchtime(),RTCfetchdate(),RTCfetchtime()); // log the new date and time
				KEYPADinput(0);
				LCDinstruct(LCD_CLEAR);
				break;
			}
			else
			{
				LCDinstruct(LCD_CLEAR);
				LCDstring("INVALID DATE\nPRESS ANY KEY"); // tell the user the date is wrong
				KEYPADinput(0);
				kpin=temp=0;
				mode=2; // go back to typing the day
				goto INIP;
			}
		}
	}
	CCR|=1<<0;//enabled again
	LCDinstruct(LCD_ON_CUR_OFF); // hide the cursor again
}

static u8 datevalidation(u8 day, u8 month, u16 year)
{
	if((!day)||(!month)) // day and month cannot be 0
		return 0;
	if(month==1||month==3||month==5||month==7||month==8||month==10||month==12) // months with 31 days
	{
		if(day>31) // too many days for this month
			return 0;
		else
			return 1;
	}
	else if(month==2) // February
	{
		if(!(year%4)) // leap year (every 4 years)
		{
			if(day>29) // leap February has 29 days at most
				return 0;
			else
				return 1;
		}
		else
		{
			if(day>28) // normal February has 28 days at most
				return 0;
			else
				return 1;
		}
	}
	else
	{
		if(day>30) // other months have 30 days at most
			return 0;
		else
			return 1;
	}
}



char* RTCfetchtime()
{
	static char time[9]={0}; // room for HH:MM:SS plus the end mark
	time[0]=(HOUR/10)+48; // hour, first digit, changed into a letter
	time[1]=(HOUR%10)+48; // hour, second digit
	time[2]=':'; // the : sign
	time[3]=(MIN/10)+48; // minute, first digit
	time[4]=(MIN%10)+48; // minute, second digit
	time[5]=':'; // the : sign
	time[6]=(SEC/10)+48; // second, first digit
	time[7]=(SEC%10)+48; // second, second digit
	return time; // give back the time text
}

char* RTCfetchdate()
{
	u8 i;
	u32 year=YEAR;
	static char date[11]={0}; // room for DD/MM/YYYY plus the end mark
	date[0]=(DOM/10)+48; // day, first digit
	date[1]=(DOM%10)+48; // day, second digit
	date[2]='/'; // the / sign
	date[3]=(MONTH/10)+48; // month, first digit
	date[4]=(MONTH%10)+48; // month, second digit
	date[5]='/'; // the / sign
	for(i=9;i>=6;i--,year/=10) // fill the year in, last digit first
		date[i]=(year%10)+48; // one year digit, changed into a letter
	return date; // give back the date text
}
