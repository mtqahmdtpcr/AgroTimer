#ifndef INTERRUPT_DEFINES_H
#define INTERRUPT_DEFINES_H

#include "shared_vars.h"

//pin defines
#define EINT1_PIN 3//config p0.3
#define EINT2_PIN 7//estop p0.7 fiq
//pin func defines
#define EINT1_PIN_FUNC 3
#define EINT2_PIN_FUNC 3
//vic channel triggers
#define EINT1_VIC_CH_NO 15//vir0
#define EINT2_VIC_CH_NO 16//fiq
#if DEBUG_MODE//debug EINT3
	#define EINT3_PIN 20//debug p0.20
	#define EINT3_PIN_FUNC 3
	#define EINT3_VIC_CH_NO 17//vir1
#endif

#endif
