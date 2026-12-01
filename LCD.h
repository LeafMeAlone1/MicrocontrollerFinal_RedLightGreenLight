#ifndef __STM32L476R_NUCLEO_LCD_H
#define __STM32L476R_NUCLEO_LCD_H

#include "stm32l476xx.h"
#include "clock.h"
#include "stdio.h"


/******************** Easton, David, and Tanner *******************************************
  // This secion is used to set put the peripherals and initial conditions
	

GPIO_TypeDef *GPIO = GPIOB;
 E 		= PB4;
 RS 	= PB5;
 DB4 	= PB6;
 DB5 	= PB7;
 DB6 	= PB8;
 DB7 	= PB9;
	
  ******************************************************************************************/


void delay_ms(unsigned int ms);
void delay_us(unsigned int us);
void LCD_WriteCom(unsigned char com);
void LCD_WriteData(unsigned char dat);
void LCD_DisplayString(unsigned char *ptr);
void LCD_DisplayStringL(unsigned int line, unsigned char *ptr);
void LCD_DisplayTime(unsigned int min, unsigned int sec, unsigned int microsec);

void LCD_Init(void);
void LCD_Clear(void);
void Pulse(void);

#endif


