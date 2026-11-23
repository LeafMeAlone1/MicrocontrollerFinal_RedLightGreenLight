#include "stm32l476xx.h"
//void motor(unsigned int m, unsigned int six_degrees);
void step1(void);
void step2(void);
void step3(void);
void step1_r(uint32_t N);
void step2_r(uint32_t N);
void step3_r(uint32_t N);
void delay_ms(unsigned int ms);
volatile unsigned int count_1=0;
volatile unsigned int count_2=0;
volatile unsigned int count_3=0;