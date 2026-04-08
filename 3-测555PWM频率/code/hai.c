#include "headfile.h"

uint32_t fre1, fre2, capture1_value, capture2_value;
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM2)
	{
		capture1_value = TIM2->CCR1;
		TIM2->CNT = 0;
		fre1 = 80000000 / (80 * capture1_value);
		
	}
	else if(htim->Instance == TIM3)
	{
		capture2_value = TIM3->CCR1;
		TIM3->CNT = 0;
		fre2 = 80000000 / (80 * capture2_value);
		
	}
}


char text[20];
void LCD_SHOWLINE1()
{
	sprintf(text, "R40_fre1 = %d", fre1);
	LCD_DisplayStringLine(Line2, (uint8_t *)text);
}
void LCD_SHOWLINE2()
{
	sprintf(text, "R39_fre2 = %d", fre2);
	LCD_DisplayStringLine(Line4, (uint8_t *)text);
}
