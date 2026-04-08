#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"

int A[] = {0x01, 0x02, 0x03, 0x04};
int B[4];

int main()
{
//	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	OLED_Init();
	while(1)
	{
		OLED_ShowNum(1, 1, i, 1);
		OLED_ShowHexNum(2, 1, (int)&i, 8);
		OLED_ShowNum(3, 1, i2, 1);
		OLED_ShowHexNum(4, 1, (int)&i2, 8);
	}
}
