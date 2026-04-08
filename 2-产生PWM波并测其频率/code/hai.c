#include "headfile.h"

#define Sys 80000000
uint32_t fre, capture_value;

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM3)
	{
		capture_value = TIM3->CCR2;
		TIM3->CNT = 0;
		fre = Sys / (80 * capture_value);
	}
} 

char text[20];
void LCD_SHOW()
{
	sprintf(text, "  fre = %d", fre);
	LCD_DisplayStringLine(Line2, (uint8_t *)text);
}
