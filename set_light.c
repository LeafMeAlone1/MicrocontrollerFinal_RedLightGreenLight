#include "stm32l476xx.h"
/*
begin
	if red
		set PA1 high
	else
		set PA6 high
end
*/

void set_light (unsigned int red)
{
	if (red==1)
	{
		GPIOA->ODR&=0xFFFFFFBD;//turn off PA6
		GPIOA->ODR|=0x00000002;//set PA1	
	}
	else
	{
			GPIOA->ODR&=0xFFFFFFBD;//turn off PA1
		GPIOA->ODR|=0x00000040;//set PA6
	}
}