#include "stm32f10x.h"                  // Device header

void Rotary_Init()
{
	//EXTI 和NVIC不需要开启时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);  //start the RCC clock
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7 | GPIO_Pin_8;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;   //These two pins are at a high level by default, and if the level drops, it can be detected.
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource7);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource8);
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE); //引脚复用
	EXTI_InitTypeDef EXTI_InitStructure;
	EXTI_InitStructure.EXTI_Line = EXTI_Line7 | EXTI_Line8; //GPIO和EXTI的引脚要对应
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
	EXTI_Init(&EXTI_InitStructure);
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn ;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);
	
}

int count = 0;

void EXTI9_5_IRQHandler ()
{                                           //左转，逆时针
	if(EXTI_GetITStatus(EXTI_Line8) == SET) //满足触发条件后标志位会置1，所以要获取标志位是否为1
	{
		if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_7) == 1)
			count ++;
		EXTI_ClearITPendingBit(EXTI_Line8);
	}
	if(EXTI_GetITStatus(EXTI_Line7) == SET) //右转，顺时针
	{
		if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_8) == 1)
			count --;
		EXTI_ClearITPendingBit(EXTI_Line7);
	}
}

