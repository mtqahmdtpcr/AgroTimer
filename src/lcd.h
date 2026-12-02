#ifndef LCD_H
#define LCD_H

#include "type.h"
#include <LPC214x.h>

// LCD defines
#define LCD_OFF         0x08 // display off
#define LCD_ON_CUR_ON   0x0E // display on, cursor on
#define LCD_ON_BLINK_ON 0x0F // display on, cursor blinking
#define LCD_ON_CUR_OFF  0x0C // display on, cursor off
#define LCD_CLEAR       0x01 // clear the screen
#define LCD_HOME        0x02 // cursor back to the start
#define LCD_ROW1_COL1   0x80 // start of row 1
#define LCD_ROW2_COL1   0xC0 // start of row 2

// Prototypes
void LCDinit(void); // set up LCD pins and start the LCD
void LCDsend(u8 data); // send one byte to the LCD
void LCDinstruct(u8 cmd); // send a command, not a letter
void LCDchar(u8 data); // show one letter
void LCDstring(const char* string); // show a whole word
void LCDs32(s32 num); // show a signed number
void LCDu32(u32 num); // show a plain number
void LCDf32(f32 num, u8 nod); // show a decimal number
void LCDCustChar(const u8* data, u8 loc); // make a special character

#endif
