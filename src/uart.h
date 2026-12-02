#ifndef UART_H
#define UART_H

#include "type.h"

//declarations
void UART0init(void); // set up UART0 at 9600 baud
void UART0TXchar(u8); // send one letter
void UART0TXstring(char*); // send a whole word
void UART0TXu32(u32); // send a number
void UART0TXf32_1dec(f32); // send a decimal with 1 digit after the point
void UART0printf(const char*,...);//alternate of printf for uart TX

#endif
