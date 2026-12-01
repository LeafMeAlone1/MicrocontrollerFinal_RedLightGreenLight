#ifndef __STM32L476R_NUCLEO_EXTIS_H
#define __STM32L476R_NUCLEO_EXTIS_H
#include "stm32l476xx.h"
#include "clock.h"

extern 	volatile int state;

void EXTI_Init(void);
void EXTI0_IRQHandler(void);   //player 1 (motor 1)
void EXTI1_IRQHandler(void);	 // Player 2 (motor 2)
void EXTI2_IRQHandler(void);	 // player 3 (motor 3) 

#endif



