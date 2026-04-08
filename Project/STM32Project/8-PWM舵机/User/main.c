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
	OLED_Init();
	float angle;
	while(1)
	{ 	
		PWM_SetCompare2(500);
		Delay_ms(500);
		
		PWM_SetCompare2(1000);
		Delay_ms(500);
		
		PWM_SetCompare2(1500);
		Delay_ms(500);
		
		PWM_SetCompare2(2000);
		Delay_ms(500);
		
		PWM_SetCompare2(2500);
		Delay_ms(500);
		
		PWM_SetCompare2(2000);
		Delay_ms(500);
		
		PWM_SetCompare2(1500);
		Delay_ms(500);
		
		PWM_SetCompare2(1000);
		Delay_ms(500);
		
		PWM_SetCompare2(500);
		Delay_ms(500);
		
	}
}
