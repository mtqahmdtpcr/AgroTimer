#include "lcd.h"
#include "keypad.h"
#include "rtc.h"
#include "uart.h"
#include "menu.h"
#include "shared_vars.h"

void config_menu(void)
{
	u8 kpin;

	while(!estop_status) // stay in the menu until emergency
	{
		LCDinstruct(LCD_CLEAR);
		LCDstring("1.RTC     2.SOIL\n3.SCHED   4.TIME"); // menu linex
		kpin=KEYPADinput(0); // wait for a key
		if(kpin=='1') // key 1 = set date and time
			RTCcnfgWlcd();
		else if(kpin=='2') // key 2 = soil settings
			soil_settings();
		else if(kpin=='3') // key 3 = watering times
			alarm_settings();
		else if(kpin=='4') // key 4 = max pump time
			pump_timer_settings();
		else if((kpin=='*')||(kpin=='D')) // * or D = leave the menu
			return;
	}
}

void soil_settings(void)
{
	u8 kpin;
	s8 temp;
	while(!estop_status) // stay here until emergency
	{
		LCDinstruct(LCD_CLEAR);
		LCDstring("1.DRY MOISTURE\n2.TARG MOISTURE"); // line 2
		kpin=KEYPADinput(0);
		if((!kpin)||(kpin=='*')||(kpin=='D')) // no key, * or D = go back
			return;
		else if(kpin=='1') // key 1 = dry level
		{
			LCDinstruct(LCD_CLEAR);
			LCDstring("DRY MOISTURE");
			temp=takenumip(PERCENT_IP,dry_soil_level); // type the new dry level
			if(temp==-1)//if estop,D,#
				continue;
			else if(temp>=targ_soil_level) // dry level must be below the target level
			{
				LCDinstruct(LCD_CLEAR);
				LCDstring("INVALID VALUE!\nPRESS ANY KEY"); // show the error, wait for a key
				KEYPADinput(0);
			}
			else
			{
				dry_soil_level=temp; // save the new dry level
				UART0printf("%s DRY SETPOINT UPDATED TO %d%%\n",RTCfetchtime(),dry_soil_level); // log the new dry level
			}
		}
		else if(kpin=='2') // key 2 = target level
		{
			LCDinstruct(LCD_CLEAR);
			LCDstring("TARGET MOISTURE");
			temp=takenumip(PERCENT_IP,targ_soil_level); // type the new target level
			if(temp==-1)//if estop,D,#
				continue;
			else if((temp<=dry_soil_level)||(temp>100)) // target must be above dry, and not over 100%
			{
				LCDinstruct(LCD_CLEAR);
				LCDstring("INVALID VALUE!\nPRESS ANY KEY");
				KEYPADinput(0);
			}
			else
			{
				targ_soil_level=temp; // save the new target level
				UART0printf("%s TARGET SETPOINT UPDATED TO %d%%\n",RTCfetchtime(),targ_soil_level);
			}
		}
	}
}

void alarm_settings(void)
{
	u8 kpin;
	s8 temphr,tempmin;
	while(!estop_status) // stay here until emergency
	{
		LCDinstruct(LCD_CLEAR);
		LCDstring("1.SCHEDULE 1\n2.SCHEDULE 2"); // line 1 & 2
		kpin=KEYPADinput(0);
		if((!kpin)||(kpin=='*')||(kpin=='D')) // no key, * or D = go back
			return;
		else if(kpin=='1') // key 1 = morning time
		{
			LCDinstruct(LCD_CLEAR);
			LCDstring("SCHEDULE 1");
			temphr=takenumip(HOUR_IP,0); // type the hour
			if(temphr==-1)//if estop,D,
				return;
			tempmin=takenumip(MINUTE_IP,temphr); // type the minute
			if(tempmin==-1)//if estop,D,
				return;
			schd1=((temphr&0x1f)<<16)|((tempmin&0x3f)<<8); // pack hour and minute into one number
			schd1_cmpltd=0; // this time can run again today
			UART0printf("%s SCHEDULE1 MODIFIED TO %d%d:%d%d\n",RTCfetchtime(),temphr/10,temphr%10,tempmin/10,tempmin%10); // log the new morning time
		}
		else if(kpin=='2') // key 2 = evening time
		{
			LCDinstruct(LCD_CLEAR);
			LCDstring("SCHEDULE 2");
			temphr=takenumip(HOUR_IP,0); // type the hour
			if(temphr==-1)//if estop,D,#
				return;
			tempmin=takenumip(MINUTE_IP,temphr); // type the minute
			if(tempmin==-1)//if estop,D,#
				return;
			schd2=((temphr&0x1f)<<16)|((tempmin&0x3f)<<8); // pack hour and minute into one number
			schd2_cmpltd=0; // this time can run again today
			UART0printf("%s SCHEDULE2 MODIFIED TO %d%d:%d%d\n",RTCfetchtime(),temphr/10,temphr%10,tempmin/10,tempmin%10);
		}
	}
}

void pump_timer_settings(void)
{
	s16 temp;
	LCDinstruct(LCD_CLEAR);
	LCDstring("MAX PUMP RUNTIME");
	temp=takenumip(TIMER_IP,pump_duration);
	if(temp==-1)
		return;
	else if((temp>0)&&(temp<=300)) // max run time must be 1 to 300 seconds
	{
		pump_duration=temp; // save the new max run time
		UART0printf("%s MAX PUMP RUNTIME UPDATED TO %ds\n",RTCfetchtime(),pump_duration);
	}
}

s16 takenumip(u8 mode,u16 value)
{
	u8 kpin;
	s16 result=0;
	if(mode==PERCENT_IP||mode==TIMER_IP) // for percent and seconds, start from the old value
		result=value; // show the old value first
	while(!estop_status)
	{
		LCDinstruct(LCD_ROW2_COL1); // go to row 2
		LCDstring("                "); // clear row 2
		LCDinstruct(LCD_ROW2_COL1);
		switch (mode)
		{
			case PERCENT_IP:LCDu32(result); // show the number
											LCDchar('%'); // show the % sign
											break;
			
			case HOUR_IP:LCDchar((result/10)+48); // show the first digit of the hour
										LCDchar((result%10)+48); // show the second digit of the hour
										LCDstring(":00"); // show :00 after the hour
										break;
		
			case MINUTE_IP:LCDchar((value/10)+48); // show the hour, first digit
										 LCDchar((value%10)+48); // show the hour, second digit
										 LCDchar(':'); // show the : sign
										 LCDchar((result/10)+48); // show the minute, first digit
										 LCDchar((result%10)+48); // show the minute, second digit
											break;
			
			case TIMER_IP:LCDu32(result); // show the number
										LCDchar('s'); // s means seconds
										break;
		}
		LCDinstruct(LCD_ROW2_COL1+11); // go to column 11 on row 2
		LCDstring("#=OK"); // tell the user # means OK
		kpin=KEYPADinput(0); // wait for a key
		
		switch(kpin)
		{
			case 0:return-1; // no key (emergency), so cancel
			
			case '*':if(result) // * means backspace
								result/=10; // drop the last digit
							 else
								return -1; // nothing to drop, so cancel
							 break;
							 
			case '#':return result; // # means OK, give back the number
			case '0':case '1':case '2':case '3':case '4': // a digit key was pressed
			case '5':case '6':case '7':case '8':case '9':
			switch(mode)
			{
				case PERCENT_IP:if(((result*10)+(kpin-48))<101) // new number must stay at 100 or less
												result=(result*10)+(kpin-48); // add the digit to the number
											break;
												
				case   TIMER_IP:if(((result*10)+(kpin-48))<301) // new number must stay at 300 or less
												result=(result*10)+(kpin-48);
											break;
				
				case HOUR_IP:if(((result*10)+(kpin-48))<24) // hour must stay below 24
												result=(result*10)+(kpin-48);
											break;
				case MINUTE_IP:if(((result*10)+(kpin-48))<60) // minute must stay below 60
												result=(result*10)+(kpin-48);
											break;
			}
			break;
		}
	}
	return -1; // emergency happened, so cancel
}
