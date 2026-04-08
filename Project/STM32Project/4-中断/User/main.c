#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "ROTARY ENCODER.h"

int num;

int main()
{
	OLED_Init();
	ROTARYENCODER_Init();
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);  //start the RCC clock
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
//	
//	GPIO_InitTypeDef GPIO_InitStructure;  //1 GPIO
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;  //choose the IPU Output
//	GPIO_InitStructure.GPIO_Pin =GPIO_Pin_14;
//	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//	GPIO_Init(GPIOB, &GPIO_InitStructure);
//	
//	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource14);
//	
//	EXTI_InitTypeDef EXTI_InitStructure;  //2 EXTI
//	EXTI_InitStructure.EXTI_Line = EXTI_Line14;
//	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
//	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
//	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
//	EXTI_Init(&EXTI_InitStructure);
//	
//	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);  //3 AFIO
//	
//	NVIC_InitTypeDef NVIC_InitStructure;  //4 NVIC
//	NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn;
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
//	NVIC_Init(&NVIC_InitStructure);
	
	while(1)
	{
		num += RotaryEncoder_count_Get();
		OLED_ShowSignedNum(1, 1, num, 3);
	}
}

