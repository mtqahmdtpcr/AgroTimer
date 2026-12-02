#ifndef LCD_DEFINES_H
#define LCD_DEFINES_H

#define LCD_RS (1<<16)//P0.16
#define LCD_EN_HIGH (IOSET0=(1<<17))//P0.17
#define LCD_EN_LOW  (IOCLR0=(1<<17))
#define LCD_DATA    (0xFF<<8)//P0.8 - P0.15

#endif
