#ifndef KEYPAD_H
#define KEYPAD_H

#include "type.h"

void KEYPADinit(void);//set keypad rows as outputs
u8 KEYPADinput(u8 callfromestopack); // wait for one key press and give back that key

#endif
