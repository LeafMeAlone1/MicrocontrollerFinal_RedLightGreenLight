#include "players.h"

GPIO_TypeDef *GPIO = GPIOB;
 uint32_t  player1 = 0;
 uint32_t  player2 = 1;
 uint32_t  player3 = 3;
 
 int states[3] = {0};
 
 
void players_Init(void)
{
	setModer(GPIO,player1,'O');
	setModer(GPIO,player2,'O');
	setModer(GPIO,player3,'O');	
}




int player1_update(void)   //player 1 (motor 1)
{
	int send = 0;
	int input = (int)getPin(GPIO, (uint32_t) player1);
	
	// state 0
	if(states[0] == 0)
	{
		if (input == 1)
			states[0] = 1;
		else
			states[0] = 0;
	}
	//state 1
	else if(states[0] == 1)
	{
		if (input == 1)
			states[0] = 2;
		else
			states[0] = 0;
	}
	//State 2
	else
	{
		if (input == 1)
			states[0] = 2;
		else
		{
			states[0] = 0;
			
			send = 1;
		}
	}
	
	return send;
}


int player2_update(void)   //player 2 (motor 2)
{
	int send = 0;
	int input = (int)getPin(GPIO, (uint32_t) player2);
	
	if(states[1] == 0)
	{
		if (input == 1)
			states[1] = 1;
		else
			 states[1] = 0;
	}
	//state 1
	else if(states[1] == 1)
	{
		if (input == 1)
			states[1] = 2;
		else
			 states[1] =0;
	}
	//State 2
	else
	{
		if (input == 1)
			states[1] = 2;
		else
		{
			states[1] = 0;
			
			send = 1;
		}
	}
	
	return send;
}

int player3_update(void)   //player 3 (motor 3)
{
	int send = 0;
	int input = (int)getPin(GPIO, (uint32_t) player3);
	
	if(states[2] == 0)
	{
		if (input == 1)
			states[2] = 1;
		else
			 states[2] = 0;
	}
	//state 1
	else if(states[2] == 1)
	{
		if (input == 1)
			states[2] = 2;
		else
			 states[2] =0;
	}
	//State 2
	else
	{
		if (input == 1)
			states[2] = 2;
		else
		{
			states[2] = 0;
			
			send = 1;
		}
	}
	
	return send;

}


