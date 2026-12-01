#include "LCD.h"


GPIO_TypeDef *GPIO = GPIOB;
 uint32_t  E = 4;
 uint32_t  RS = 5;
 uint32_t  DB4 = 6;
 uint32_t  DB5 = 7;
 uint32_t  DB6 = 8;
 uint32_t  DB7 = 9;


 


void LCD_Init(void){

	
	// Enable the HSI clock
	RCC ->CR  |= RCC_CR_HSION;
	//check when clock is ready
	while((RCC->CR & RCC_CR_HSIRDY) == 0);
	
	//set GPIOB clock on
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;
	
	// switch to HSI clock
	RCC->CFGR &= ~RCC_CFGR_SW;
	RCC->CFGR |= RCC_CFGR_SW_HSI;

	//make sure we are using HSI clock 
	while((RCC->CFGR & RCC_CFGR_SWS_HSI) == 0);
	
	//Set    PB1 to PB6 as outputs

	setModer(GPIO,E,'O');
	setModer(GPIO,RS,'O');
	setModer(GPIO,DB4,'O');
	setModer(GPIO,DB5,'O');
	setModer(GPIO,DB6,'O');
	setModer(GPIO,DB7,'O');
	
	
	// Display initialization
	LCD_WriteCom(0x28);  //put into 4-bit mode
	LCD_WriteCom(0x0c); //display switch
	LCD_WriteCom(0x06); // input mode Style setting
	LCD_WriteCom(0x01); //clear
	LCD_WriteCom(0x40); // reset adress to start
	
	
	delay_ms(50);

}void LCD_Clear(void){
	LCD_WriteCom(0x01); //clear
	delay_ms(1);
}

void delay_ms(unsigned int ms) {
	unsigned int i, j;
	for (i = 0; i < ms; i++)
	{
		for (j = 0; j < 16000; j++);
	}
	
}

void delay_us(unsigned int us) {
	unsigned int i, j;
	for (i = 0; i < us; i++)
	{
		for (j = 0; j < 16; j++);	}
	
}



void LCD_WriteCom(unsigned char com) {

	setPin(GPIO,RS,0);												//set RS to 0
	
	unsigned char com1, com2;
	//com1= (com&0xf0);
	//com2= (com&0x0f)<<4;
	com1= (com&0xf0)>>4;
	com2= (com&0x0f);
	
	setPin(GPIO,E,0);													// set E = 0;
	
	// send upper command data (com1)
	//GPIOB->ODR &= 0xFFFFFF87;
	//GPIOB->ODR |= (com1>>1);
	setPin(GPIO,DB4,	((com1 >> 0)&1)	);
	setPin(GPIO,DB5,	((com1 >> 1)&1)	);
	setPin(GPIO,DB6,	((com1 >> 2)&1)	);
	setPin(GPIO,DB7,	((com1 >> 3)&1)	);
	
	
	
	Pulse();
	
	// send lower command data (com2)
	//GPIOB->ODR &= 0xFFFFFF87;
	//GPIOB->ODR |= (com2>>1);
	setPin(GPIO,DB4,	((com2 >> 0)&1)	);
	setPin(GPIO,DB5,	((com2 >> 1)&1)	);
	setPin(GPIO,DB6,	((com2 >> 2)&1)	);
	setPin(GPIO,DB7,	((com2 >> 3)&1)	);
	
	Pulse();
	
	
	
									
}
void LCD_WriteData(unsigned char dat) {
	
	setPin(GPIO,RS,1);	//Set RS back to 1
	
	unsigned char dat1, dat2;
	//dat1= (dat&0xf0);
	//dat2= (dat&0x0f)<<4;
	dat1= (dat&0xf0)>>4;
	dat2= (dat&0x0f);
	
	
	setPin(GPIO,E,0);									// set E = 0;
	
	
	// send upper info data (dat1)
	//GPIOB->ODR &= 0xFFFFFF87;
	//GPIOB->ODR |= (dat1>>1);
	setPin(GPIO,DB4,	((dat1 >> 0)&1)	);
	setPin(GPIO,DB5,	((dat1 >> 1)&1)	);
	setPin(GPIO,DB6,	((dat1 >> 2)&1)	);
	setPin(GPIO,DB7,	((dat1 >> 3)&1)	);
	
	
	Pulse();
	
	
	// send lower info data (dat2)
	//GPIOB->ODR &= 0xFFFFFF87;
	//GPIOB->ODR |= (dat2>>1);
	setPin(GPIO,DB4,	((dat2 >> 0)&1)	);
	setPin(GPIO,DB5,	((dat2 >> 1)&1)	);
	setPin(GPIO,DB6,	((dat2 >> 2)&1)	);
	setPin(GPIO,DB7,	((dat2 >> 3)&1)	);
	
	
	Pulse();
}


void LCD_DisplayStringL(unsigned int line, unsigned char *ptr) {
	unsigned char i;
	
	if(line == 0)
	{
		LCD_WriteCom(0x80);					// write to line 1
		for (i=0; ptr[i]!= '\0'; i++)
		{
			LCD_WriteData(ptr[i]);
		}
	}else if(line == 1)
	{
		LCD_WriteCom(0xc0);				// write to line 2
		for (i=0; ptr[i]!= '\0'; i++)
		{
			LCD_WriteData(ptr[i]);
		}
	}



void LCD_DisplayString(unsigned char *ptr) {
	unsigned char i;
	
		for (i=0; ptr[i]!= '\0'; i++)
		{
			LCD_WriteData(ptr[i]);
		}
	
}

void LCD_DisplayTime(unsigned int min, unsigned int sec, unsigned int microsec)
{
	char TimeString[20]; //helps conver numbers to string
	
	//write on first line
	LCD_WriteCom(0x80);
	
	
	//display min
	sprintf(TimeString, "%02u:%02u:%01u", min,sec,microsec); // Convert integer to string
	TimeString[7] = '\0';
	LCD_DisplayString((unsigned char*) TimeString );
}

void Pulse(void)
{
	setPin(GPIO,E,1);									//set E=1;
	
	
	delay_us(40);
	setPin(GPIO,E,0);									//set E=0;
	delay_us(40);
}


	

