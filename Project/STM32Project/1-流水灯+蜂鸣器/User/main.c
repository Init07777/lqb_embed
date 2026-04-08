#include "stm32f10x.h"                  // Device header
#include "Delay.h"

int main()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);  //start the RCC clock

	GPIO_InitTypeDef GPIO_InitStructure;
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;  //choose the Push-Pull Output
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
//	GPIO_ResetBits(GPIOA, GPIO_Pin_0);    //low level
	GPIO_WriteBit(GPIOA, GPIO_Pin_0, Bit_SET);
	GPIO_WriteBit(GPIOA, GPIO_Pin_1, Bit_SET);
	GPIO_WriteBit(GPIOA, GPIO_Pin_2, Bit_SET);
	GPIO_WriteBit(GPIOA, GPIO_Pin_3, Bit_SET);
	GPIO_WriteBit(GPIOA, GPIO_Pin_4, Bit_SET);
	GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_SET);
	GPIO_WriteBit(GPIOA, GPIO_Pin_6, Bit_SET);
	GPIO_WriteBit(GPIOA, GPIO_Pin_7, Bit_SET);
	GPIO_WriteBit(GPIOA, GPIO_Pin_7, Bit_SET);
	
	while(1) //odd multiplied by two is even!
	{
		GPIO_WriteBit(GPIOA, GPIO_Pin_7, Bit_SET);    //1
		GPIO_WriteBit(GPIOA, GPIO_Pin_0, Bit_SET);
		GPIO_WriteBit(GPIOA, GPIO_Pin_1, Bit_RESET);
		Delay_ms(100);
		
		GPIO_WriteBit(GPIOA, GPIO_Pin_1, Bit_SET);    //2
		GPIO_WriteBit(GPIOA, GPIO_Pin_7, Bit_RESET);
		GPIO_WriteBit(GPIOA, GPIO_Pin_2, Bit_RESET);
		Delay_ms(100);
		
		GPIO_WriteBit(GPIOA, GPIO_Pin_2, Bit_SET);    //3
		GPIO_WriteBit(GPIOA, GPIO_Pin_3, Bit_RESET);
		GPIO_WriteBit(GPIOA, GPIO_Pin_7, Bit_SET);
		Delay_ms(100);
		
		GPIO_WriteBit(GPIOA, GPIO_Pin_3, Bit_SET);    //4
		GPIO_WriteBit(GPIOA, GPIO_Pin_7, Bit_RESET);
		GPIO_WriteBit(GPIOA, GPIO_Pin_4, Bit_RESET);
		Delay_ms(100);
		
		GPIO_WriteBit(GPIOA, GPIO_Pin_4, Bit_SET);    //5
		GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_RESET);
		GPIO_WriteBit(GPIOA, GPIO_Pin_7, Bit_SET);
		Delay_ms(100);
		
		GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_SET);    //6
		GPIO_WriteBit(GPIOA, GPIO_Pin_7, Bit_RESET);
		GPIO_WriteBit(GPIOA, GPIO_Pin_6, Bit_RESET);
		Delay_ms(100);
		
		GPIO_WriteBit(GPIOA, GPIO_Pin_6, Bit_SET);    //7
		GPIO_WriteBit(GPIOA, GPIO_Pin_7, Bit_SET);
		GPIO_WriteBit(GPIOA, GPIO_Pin_0, Bit_RESET);
		Delay_ms(100);
		
		GPIO_WriteBit(GPIOA, GPIO_Pin_0, Bit_SET);    //8
		GPIO_WriteBit(GPIOA, GPIO_Pin_1, Bit_RESET);
		GPIO_WriteBit(GPIOA, GPIO_Pin_7, Bit_RESET);
		Delay_ms(100);
		
		GPIO_WriteBit(GPIOA, GPIO_Pin_1, Bit_SET);    //9
		GPIO_WriteBit(GPIOA, GPIO_Pin_7, Bit_SET);
		GPIO_WriteBit(GPIOA, GPIO_Pin_2, Bit_RESET);
		Delay_ms(100);
		
		GPIO_WriteBit(GPIOA, GPIO_Pin_2, Bit_SET);    //10
		GPIO_WriteBit(GPIOA, GPIO_Pin_7, Bit_RESET);
		GPIO_WriteBit(GPIOA, GPIO_Pin_3, Bit_RESET);
		Delay_ms(100);
		
		GPIO_WriteBit(GPIOA, GPIO_Pin_3, Bit_SET);    //11
		GPIO_WriteBit(GPIOA, GPIO_Pin_7, Bit_SET);
		GPIO_WriteBit(GPIOA, GPIO_Pin_4, Bit_RESET);
		Delay_ms(100);
		
		GPIO_WriteBit(GPIOA, GPIO_Pin_4, Bit_SET);    //12
		GPIO_WriteBit(GPIOA, GPIO_Pin_7, Bit_RESET);
		GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_RESET);
		Delay_ms(100);
		
		GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_SET);    //13
		GPIO_WriteBit(GPIOA, GPIO_Pin_7, Bit_SET);
		GPIO_WriteBit(GPIOA, GPIO_Pin_6, Bit_RESET);
		Delay_ms(100);
		
		GPIO_WriteBit(GPIOA, GPIO_Pin_6, Bit_SET);    //14
		GPIO_WriteBit(GPIOA, GPIO_Pin_7, Bit_RESET);
		GPIO_WriteBit(GPIOA, GPIO_Pin_0, Bit_RESET);
		Delay_ms(100);
		
		
//		GPIO_Write(GPIOA);
	}
}
