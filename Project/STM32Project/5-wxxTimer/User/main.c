#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Timer.h"
#include "Rotary.h"

extern int Timer_count;

int main()
{
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	OLED_Init();
	Timer_Init();
	Rotary_Init();
	//	OLED_ShowString(1, 1, "Light  ");
	OLED_ShowString(1, 1, "count:");
	while(1)
	{
		OLED_ShowNum(1, 7, Timer_count, 3);

	}
}
