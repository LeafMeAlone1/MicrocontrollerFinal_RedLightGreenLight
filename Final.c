#include "stm32l476xx.h"
#include "motor.h"
#include "set_light.h"
#include "LCD.h"
#include "stdio.h"

//#include "EXTIs.h" // keep off for now
#include "players.h"


/*
begin
	if (~rand)
		if (b4)
			set red light
		if (b5)
			set green light
	else
		randomly set red or green with times between 2 sec and 10 sec
	if (b1)
		move motor1 one step
	if (b2)
		move motor2 one step
	if (b3)
		move motor3 one step
	if (moving on red light)
		send correct motor back to start
	if (someone wins)
		play noise?
end
*/

volatile uint32_t number;
int main ()
{
	/******************** Easton, David, and Tanner *******************************************
  // This secion is used to set put the peripherals and initial conditions
	

	Pin List:
	button_1 for motor 1----- = PB0 pull down
	button_2 for motor 2----- = PB1 pull down
	button_3 for motor 3----- = PB3 pull down
	button_4 for RED light--- = PA0   
	button_5 for GREEN light- = PA4     
	red	LED------------------ = PA1
	green LED---------------- = PA6
	motor 1------------------ = PC0-PC3
	motor 2------------------ = PC4-PC7
	motor 3------------------ = PC8-PC11
	rand flag---------------- = PA7
	LCD---------------------- = PB4 - PB9
	
  ******************************************************************************************/
	//configure clocks
	RCC-> CR |= RCC_CR_HSION;  //turn on hsi clock
	while ((RCC->CR&RCC_CR_HSIRDY)==0); //wait for ready
	RCC-> CFGR |= 0x00000001;      //set system clock to hsi
	while ((RCC->CFGR&0x00000005)==0);   //wait for hsi to be set
	
	
	
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN; //turn on clock for GPIOA
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN; //turn on clock for GPIOB
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN; //turn on clock for GPIOC
	
	RCC->AHB2ENR |= RCC_AHB2ENR_RNGEN; //turn on clock for RNG
	
	//configure input/output bits
	GPIOA->MODER&=0xFFFF0CF0;  // clear bits for PA 0,1,4,6,7
	GPIOA->MODER|=0x00001C04;	 //set 0,4,7 to input and 1,6 to output
	GPIOB->MODER&=0xFFFFFF30;  //clear bits for PB 0,1,3
	GPIOB->MODER|=0x00000030;  //set 0,1,3 to input
	GPIOC->MODER&=0xFF000000;  //clear PC0-11
	GPIOC->MODER|=0x00555555;  //set PC0-11 to output
	
	void LCD_Init(void);
	// set initial conditions
	int state = 0;
	int players [3] = {0};
	int winner = 0;
	char WinString[40];
	
	
	
	//******************** Easton, David, and Tanner *******************************************
  // This secion is where the code starts
  //******************************************************************************************
	while (1)
	{
		switch(state)
		{
			/******************** Easton, David, and Tanner *******************************************
			// state 0 = game setup
			******************************************************************************************/
			case(0): // Set up game (choose if Light operater will be person or comupter (maybe later we can also have user choose how many players there will be) )
				LCD_DisplayStringL(0,(unsigned char*)"Welcome To Red Light Green Light");
				LCD_DisplayStringL(1,(unsigned char*)"press button to activate player");
			
				// check if player 1 will join the game or start the game,if already joined

				if (player1_update() == 1)
				{
					if (players[0] < 1 )
					{
						LCD_DisplayStringL(0,(unsigned char*)"player 1 has joined the game");
						players[0]++;
						delay_ms(10);
						LCD_Clear();
					}else 
					{
						state = 1;
					}
				}
				
				// check if player 2 will join the game or start the game,if already joined

				if (player2_update() == 1)
				{
					if (players[1] < 1)
					{
						LCD_DisplayStringL(0,(unsigned char*)"player 2 has joined the game");
						players[1]++;
						delay_ms(10);
						LCD_Clear();
					}else 
					{
						state = 1;
					}
				}
				
				// check if player 3 will join the game or start the game,if already joined
				if (player3_update() == 1)
				{
					if (players[2] < 1)
					{
						LCD_DisplayStringL(0,(unsigned char*)"player 3 has joined the game");
						players[2]++;
						delay_ms(10);
						LCD_Clear();
					}else 
					{
						state = 1;
					}
				}
				
				// transfer to game play
				if (state == 1)
				{
					LCD_Clear();
					LCD_DisplayStringL(0,(unsigned char*)"Game will start in:");
					delay_ms(10);
					LCD_Clear();
					LCD_DisplayStringL(0,(unsigned char*)"            3");
					delay_ms(10);
					LCD_Clear();
					LCD_DisplayStringL(0,(unsigned char*)"            2");
					delay_ms(10);
					LCD_Clear();
					LCD_DisplayStringL(0,(unsigned char*)"            1");
					delay_ms(10);					
				}			
			break;
			
			/******************** Easton, David, and Tanner *******************************************
			// state 1 = game play
			******************************************************************************************/
			case(1): // game play!!
				if(GPIOA->ODR&0x00000002)  //if red light is on
				{
						if(GPIOB->IDR&0x00000001) //check if motor 1 is moving
							step1_r(count_1);				//reset motor 1
						if(GPIOB->IDR&0x00000002) //check if motor 2 is moving
							step2_r(count_2);				//reset motor 2
						if(GPIOB->IDR&0x00000004) //check if motor 3 is moving
							step3_r(count_3);				//reset motor 3
				}
					
				if (~(GPIOA->IDR & 0x00000080)) //check if rand falg is off
				{	
					if (GPIOA->IDR & 0x00000001) //check if button 4
					{
						set_light(1); //set light red
						delay_ms(800);  //delay should be closer to like 200ms
						if(GPIOB->IDR&0x00000001) //check if motor 1 is moving
							step1_r(count_1);				//reset motor 1
						if(GPIOB->IDR&0x00000002) //check if motor 2 is moving
							step2_r(count_2);				//reset motor 2
						if(GPIOB->IDR&0x00000004) //check if motor 3 is moving
							step3_r(count_3);				//reset motor 3
					}
					else if(GPIOA->IDR&0x00000010) //if button 5
					{
						set_light(0); //set light green
					}
				}
				else
				{
					RNG->CR |= RNG_CR_RNGEN; //enable random number generator
					while ((RNG->SR)==0); //wait for random number generator to be done
					number=RNG->DR; //stores random number 
					number=number>>10;  //puts number into ARR range for 0-7 seconds
					TIM2->ARR=number+1185185;   //stores that number into ARR and adds 2 second minimum
					TIM2->CR1|=TIM_CR1_CEN;  //start the timer interrupt
				}
				if (GPIOB->IDR & 0x00000001) //check if PB0
				{
					step1();//step motor 1
				}
				if (GPIOB->IDR & 0x00000002) //check if PB1
				{
					step2();//step motor 2
				}
				if (GPIOB->IDR & 0x00000008) //check if PB3
				{
					step3();//step motor 3
				}
			break;
				
			/******************** Easton, David, and Tanner *******************************************
			// state 2 = celebrate player and restart game
			******************************************************************************************/
			case(2): //Display winner. and Celebrate!! ()
				
				sprintf(WinString, "Congradulations player %u, you won", winner); // Convert integer to string
				WinString[39] = '\0';
				LCD_DisplayString((unsigned char*) WinString );
				delay_ms(100);
				LCD_Clear();
				
				// reset game and variables.
				state  = 0;
				players[0] = 0;
				players[1] = 0;
				players[2] = 0;
				winner = 0;
				 LCD_Clear();
			break;
		}
		
	}
}

void TIM2_Init(void)
{
	RCC->APB1ENR1 |= RCC_APB1ENR1_TIM2EN;  //enable timer 2
	TIM2->PSC=26; //set the prescalar to 26
	TIM2->ARR=1185185;  //set default ARR so the period of interrupt is 2 seconds
	TIM2->DIER|=TIM_DIER_UIE; //set the timer as an interrupt
	NVIC_EnableIRQ(TIM2_IRQn); //enable the interrupt
}

void TIM2_IRQHandler()
{
	RNG->CR |= RNG_CR_RNGEN; //enable random number generator
	while ((RNG->SR)==0); //wait for random number generator to be done
	number=RNG->DR; //stores random number 
	number=number>>10; //sets number to an ARR for 0-7 seconds
	TIM2->ARR=number+1185185;  //store into the ARR and add 2 second minimum
	if (TIM2->SR & TIM_SR_UIF)  //if the interrupt flag is up
	{
		TIM2->SR &= ~TIM_SR_UIF;  //turn it off
	}
	if (GPIOA->ODR & 0x00000002) //check if PA1 is on (red light)
	{//set the opposite light and turn off previous light
		set_light(0);	//set light green
	}
	else if (GPIOA->ODR & 0x00000040) //check if green light is on
	{
		set_light(1);	 //set light red
	}
}
