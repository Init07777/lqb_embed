#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Timer.h"
#include "Rotary.h"
#include "PWM.h"

int i;

int main()
{
//	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	PWM_Init();
	while(1)
	{
		for(i = 0; i <= 100; i++)
		{
			PWM_SetCompare1(i);
			Delay_ms(10);
		}
		for(i = 100; i >= 0; i--)
		{
			PWM_SetCompare1(i);
			Delay_ms(10);
		}
	}
}
