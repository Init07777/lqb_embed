#include "headfile.h"


char text[20];
void LCD_SHOWLINE1()  //adc1对应引脚PB12，电阻R38
{
	sprintf(text, " R38_VOL = %.2f", VOL_GET(&hadc1));
	LCD_DisplayStringLine(Line1, (uint8_t *)text);
}
void LCD_SHOWLINE2()  //adc2对应引脚PB15, 电阻R37
{
	sprintf(text, " R37_VOL = %.2f", VOL_GET(&hadc2));
	LCD_DisplayStringLine(Line3, (uint8_t *)text);
}

double VOL_GET(ADC_HandleTypeDef *hadc)
{
	HAL_ADC_Start(hadc);
	uint32_t ADC_value = HAL_ADC_GetValue(hadc);
	return 3.3 * ADC_value / 4096;
}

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
void LCD_SHOWLINE3()
{
	sprintf(text, " R40_fre1 = %d", fre1);
	LCD_DisplayStringLine(Line5, (uint8_t *)text);
}
void LCD_SHOWLINE4()
{
	sprintf(text, " R39_fre2 = %d", fre2);
	LCD_DisplayStringLine(Line7, (uint8_t *)text);
}

uint8_t A0_STATE = 10, A0_LASTSTATE = 10, B0_STATE = 10, B0_LASTSTATE = 10, B1_STATE = 10, B1_LASTSTATE = 10, B2_STATE = 10, B2_LASTSTATE = 10, KEY_RESULT = 10;

uint8_t B1_KEY_SCAN() //PB0
{
	KEY_RESULT = 0;
	B0_STATE = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0);
	if(B0_STATE == 0 && B0_LASTSTATE == 1) 
		TIM4->CNT = 0;          //按下
	else if(B0_STATE == 0 && B0_LASTSTATE == 0)
	{
		if(TIM4->CNT >= 10000)  //判断长按
			KEY_RESULT = 2;
	}
	else if(B0_STATE == 1 && B0_LASTSTATE == 0)  //松开
	{
		if(TIM4->CNT < 10000)   //判断短按
			KEY_RESULT = 1;
	}
	B0_LASTSTATE = B0_STATE;
	return KEY_RESULT;
}
uint8_t B2_KEY_SCAN() //PB1
{
	KEY_RESULT = 0;
	B1_STATE = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1);
	if(B1_STATE == 0 && B1_LASTSTATE == 1)   //按下
	{
		TIM4->CNT = 0;
	} 
	else if(B1_STATE == 0 && B1_LASTSTATE == 0)  //长按
	{
		if(TIM4->CNT >= 10000) //判断长按
			KEY_RESULT = 2;
	}
	else if(B1_STATE == 1 && B1_LASTSTATE == 0)  //松开
	{
		if(TIM4->CNT < 10000)  //判断短按
			KEY_RESULT = 1;
	}
	B1_LASTSTATE = B1_STATE;
	return KEY_RESULT;
}
