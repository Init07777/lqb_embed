#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"

unsigned char a;

int main()
{
	OLED_Init();
//	OLED_ShowString(1, 1, "This a string!");
//	OLED_ShowNum(3, 1, 12, 2);
//	OLED_ShowNum(3, 4, 34, 2);
//	OLED_ShowNum(3, 7, 12 + 34, 2);
//	OLED_ShowChar(3, 3, '+');OLED_ShowChar(3, 6, '=');
//	OLED_ShowSignedNum(4, 1, -89, 2);
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_15;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	GPIO_WriteBit(GPIOB, GPIO_Pin_15, Bit_RESET);
	while(1)
	{
		a = GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_15);
		OLED_ShowNum(2, 1, a, 1);
	}
}
