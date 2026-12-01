#include "stm32l476xx.h"

void delay_us(int us);

double Check_Sensor()
{
	int count=0;
	GPIOB->ODR&=0xFFFFFBFF;
	delay_us(2);
	GPIOB->ODR|=0x00000400;//pulse 10us
	delay_us(10);
	GPIOB->ODR&=0xFFFFFBFF;
	while(!(GPIOB->IDR&0x00000800));
	while(GPIOB->IDR&0x00000800)//while echo is high, count
	{
		delay_us(1);
		count++;
	}
	double distance_cm=(double)count/58.0;  //convert to distance
	return distance_cm; //return distance in cm
}

void delay_us(int us)
{
	int cycles;
	cycles=us*16;
	for (int i=0; i<cycles; i++);
}