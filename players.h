#ifndef __STM32L476R_NUCLEO_PLAYERS_H
#define __STM32L476R_NUCLEO_PLAYERS_H

#include "stm32l476xx.h"
#include "clock.h"

//extern 	volatile int state;

void players_Init(void);
int player1_update(void);   //player 1 (motor 1)
int player2_update(void);	 // Player 2 (motor 2)
int player3_update(void);	 // player 3 (motor 3) 

#endif
