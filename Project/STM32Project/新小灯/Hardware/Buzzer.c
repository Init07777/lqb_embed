#include "stm32f10x.h"                  // Device header

void Buzzer_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);  //start the RCC clock

	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;  //choose the IPU Output
	GPIO_InitStructure.GPIO_Pin =GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOB, &GPIO_InitStructure);
}

void Buzzer_Work(unsigned char i)
{
	switch(i)
	{
		case 0:GPIO_WriteBit(GPIOB, GPIO_Pin_12, Bit_SET);  break;
		case 1:GPIO_WriteBit(GPIOB, GPIO_Pin_12, Bit_RESET);break;
	}
}