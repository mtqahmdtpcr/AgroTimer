#ifndef INTERRUPT_H
#define INTERRUPT_H

#include "shared_vars.h"

void VICinit(void); // set up EINT1, EINT2 and the interrupt controller
void config_eint1_virq0_isr(void)__irq; // runs when the config button (EINT1) is pressed
void estop_eint2_fiq_isr(void)__irq; // runs when the emergency button (EINT2) is pressed
#if DEBUG_MODE//debug EINT3
void debug_eint3_virq1_isr(void)__irq; // runs when the debug button (EINT3) is pressed
#endif

#endif
