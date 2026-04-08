#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Rotary.h"

unsigned char lightnum = 0;   //the number n light is lighting
extern int count;

int main()
{
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	OLED_Init();
	Rotary_Init();
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);  //start the RCC clock
	
	GPIO_InitTypeDef GPIO_InitStructure;  //1 GPIO
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	GPIO_WriteBit(GPIOA, GPIO_Pin_0, Bit_SET);
	GPIO_WriteBit(GPIOA, GPIO_Pin_1, Bit_SET);
	GPIO_WriteBit(GPIOA, GPIO_Pin_2, Bit_SET);
	GPIO_WriteBit(GPIOA, GPIO_Pin_3, Bit_SET);
	GPIO_WriteBit(GPIOA, GPIO_Pin_4, Bit_SET);
	GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_SET);
	GPIO_WriteBit(GPIOA, GPIO_Pin_6, Bit_SET);
//	OLED_ShowString(1, 1, "Light  ");
	OLED_ShowString(1, 1, "count:");
	while(1)
	{
		OLED_ShowSignedNum(2, 1, count, 4);
//		lightnum = 1;
//		GPIO_WriteBit(GPIOA, GPIO_Pin_6, Bit_SET);
//		GPIO_WriteBit(GPIOA, GPIO_Pin_0, Bit_RESET);
//		OLED_ShowNum(1, 7, lightnum++, 1);
//		Delay_ms(300);
//		GPIO_WriteBit(GPIOA, GPIO_Pin_0, Bit_SET);
//		GPIO_WriteBit(GPIOA, GPIO_Pin_1, Bit_RESET);
//		OLED_ShowNum(1, 7, lightnum++, 1);
//		Delay_ms(300);
//		GPIO_WriteBit(GPIOA, GPIO_Pin_1, Bit_SET);
//		GPIO_WriteBit(GPIOA, GPIO_Pin_2, Bit_RESET);
//		OLED_ShowNum(1, 7, lightnum++, 1);
//		Delay_ms(300);
//		GPIO_WriteBit(GPIOA, GPIO_Pin_2, Bit_SET);
//		GPIO_WriteBit(GPIOA, GPIO_Pin_3, Bit_RESET);
//		OLED_ShowNum(1, 7, lightnum++, 1);
//		Delay_ms(300);
//		GPIO_WriteBit(GPIOA, GPIO_Pin_3, Bit_SET);
//		GPIO_WriteBit(GPIOA, GPIO_Pin_4, Bit_RESET);
//		OLED_ShowNum(1, 7, lightnum++, 1);
//		Delay_ms(300);
//		GPIO_WriteBit(GPIOA, GPIO_Pin_4, Bit_SET);
//		GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_RESET);
//		OLED_ShowNum(1, 7, lightnum++, 1);
//		Delay_ms(300);
//		GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_SET);
//		GPIO_WriteBit(GPIOA, GPIO_Pin_6, Bit_RESET);
//		OLED_ShowNum(1, 7, lightnum++, 1);
//		Delay_ms(300);
	}
}
