#include "stm32l476xx.h"
#include "motor.h"
/*
begin
	move motor one step
	increase total step count
end
*/


volatile unsigned int next_state1=0x00000001;
volatile unsigned int next_state2=0x00000010;
volatile unsigned int next_state3=0x00000100;


/*
void motor(unsigned int m, unsigned int six_degrees)
{
		for (unsigned int n=0; n < six_degrees; n++)
	{
		switch (m) 
		{
			case 1: step1();
			case 2: step2();
			case 3: step3();
		}
	}
}
*/
void step1(void)
{
		count_1++;
		GPIOC->ODR&=0xFFFFFFF0;
		if (next_state1==0x00000001)
		{
			next_state1=0x00000008;
			GPIOC->ODR|=next_state1;
		}
		else if (next_state1==0x00000008)
		{
			next_state1=0x00000004;
			GPIOC->ODR|=next_state1;
		}
		else if (next_state1==0x00000004)
		{
			next_state1=0x00000002;
			GPIOC->ODR|=next_state1;
		}
		else if (next_state1==0x00000002)
		{
			next_state1=0x00000001;
			GPIOC->ODR|=next_state1;
		}
		delay_ms(20);
	
}

void step2(void)
{
		count_2++;
		GPIOC->ODR&=0xFFFFFF0F;
		if (next_state1==0x00000010)
		{
			next_state1=0x00000080;
			GPIOC->ODR|=next_state1;
		}
		else if (next_state1==0x00000080)
		{
			next_state1=0x00000040;
			GPIOC->ODR|=next_state1;
		}
		else if (next_state1==0x00000040)
		{
			next_state1=0x00000020;
			GPIOC->ODR|=next_state1;
		}
		else if (next_state1==0x00000020)
		{
			next_state1=0x00000010;
			GPIOC->ODR|=next_state1;
		}
		delay_ms(20);
	
}

void step3(void)
{
		count_3++;
		GPIOC->ODR&=0xFFFFF0FF;
		if (next_state1==0x00000100)
		{
			next_state1=0x00000800;
			GPIOC->ODR|=next_state1;
		}
		else if (next_state1==0x00000800)
		{
			next_state1=0x00000400;
			GPIOC->ODR|=next_state1;
		}
		else if (next_state1==0x00000400)
		{
			next_state1=0x00000200;
			GPIOC->ODR|=next_state1;
		}
		else if (next_state1==0x00000200)
		{
			next_state1=0x00000100;
			GPIOC->ODR|=next_state1;
		}
		delay_ms(20);
	
}

void step1_r(uint32_t N)
{
		count_1=0;
		for(uint32_t i=0; i<N; i++)
	{
		GPIOC->ODR&=0xFFFFFFF0;
		if (next_state1==0x00000008)
		{
			next_state1=0x00000001;
			GPIOC->ODR|=next_state1;
		}
		else if (next_state1==0x00000004)
		{
			next_state1=0x00000008;
			GPIOC->ODR|=next_state1;
		}
		else if (next_state1==0x00000002)
		{
			next_state1=0x00000004;
			GPIOC->ODR|=next_state1;
		}
		else if (next_state1==0x00000001)
		{
			next_state1=0x00000002;
			GPIOC->ODR|=next_state1;
		}
		delay_ms(20);
	}
}

void step2_r(uint32_t N)
{
		count_2=0;
		for (uint32_t i=0; i<N; i++)
	{
		GPIOC->ODR&=0xFFFFFF0F;
		if (next_state1==0x00000080)
		{
			next_state1=0x00000010;
			GPIOC->ODR|=next_state1;
		}
		else if (next_state1==0x00000040)
		{
			next_state1=0x00000080;
			GPIOC->ODR|=next_state1;
		}
		else if (next_state1==0x00000020)
		{
			next_state1=0x00000040;
			GPIOC->ODR|=next_state1;
		}
		else if (next_state1==0x00000010)
		{
			next_state1=0x00000020;
			GPIOC->ODR|=next_state1;
		}
		delay_ms(20);
	}
}

void step3_r(uint32_t N)
{
		count_3=0;
		for(uint32_t i=0; i<N; i++)
		{
		GPIOC->ODR&=0xFFFFF0FF;
		if (next_state1==0x00000800)
		{
			next_state1=0x00000100;
			GPIOC->ODR|=next_state1;
		}
		else if (next_state1==0x00000400)
		{
			next_state1=0x00000800;
			GPIOC->ODR|=next_state1;
		}
		else if (next_state1==0x00000200)
		{
			next_state1=0x00000400;
			GPIOC->ODR|=next_state1;
		}
		else if (next_state1==0x00000100)
		{
			next_state1=0x00000200;
			GPIOC->ODR|=next_state1;
		}
		delay_ms(20);
	}
}

void delay_ms(unsigned int ms) {
	unsigned int i,j;
	for(i=0;i<ms;i++) //loop number of quarter milliseconds
	{
		for(j=0;j<200;j++); //loop 200 times
	}
}
