#include "headfile.h"
#ifndef ir
#define ir
uint8_t B1_state = 10, B1_laststate = 10, B2_state = 10, B2_laststate = 10, B3_state = 10, B3_laststate = 10, B4_state = 10, B4_laststate = 10, result = 10;
uint8_t B1_KEY()
{
	B1_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0);
	if(B1_state == 0 && B1_laststate == 1)
		result = 1;
	else 
		result = 0;
	B1_laststate = B1_state;
	return result;
}
uint8_t B2_KEY()
{
	B2_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1);
	if(B2_state == 0 && B2_laststate == 1)
		result = 1;
	else 
		result = 0;
	B2_laststate = B2_state;
	return result;
}
uint8_t B3_KEY()
{
	B3_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2);
	if(B3_state == 0 && B3_laststate == 1)
		result = 1;
	else 
		result = 0;
	B3_laststate = B3_state;
	return result;
}
uint8_t B4_KEY()
{
	B4_state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
	if(B4_state == 0 && B4_laststate == 1)
		result = 1;
	else 
		result = 0;
	B4_laststate = B4_state;
	return result;
}
#endif
float V;
uint32_t FRQ;
uint8_t page = 1, R = 4, led_flag = 1;
char text[20];
float V_get()
{
	HAL_ADC_Start(&hadc2);
	return HAL_ADC_GetValue(&hadc2) * 3.3 / 4096;
}
void led_show()
{
	if(led_flag == 1)
	{
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 1);
		if(page == 1)
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, 0);
		else
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, 1);
		if(page == 2)
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, 0);
		else
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, 1);
		if(V < 1 || V >= 3)
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_10, 1);
		else
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_10, 0);
		if(FRQ < 1000 || FRQ >= 5000)
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_11, 1);
		else
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_11, 0);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 0);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 1);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, 1);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, 1);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_10, 1);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_11, 1);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_12, 1);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, 1);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_14, 1);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, 1);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 0);
	}
}
void lcd_show()
{
	V = V_get();
	//根据V调占空比
	TIM3->CCR2 = (uint8_t)(100 * V / 3.3);
	//根据R调频率
	TIM3->PSC = 80000000 / 100 / (FRQ / R) - 1;
	led_show();
	if(B1_KEY() == 1)
		page = 3 - page;
	if(B4_KEY() == 1)
		led_flag = 1 - led_flag;
	if(page == 1)
	{
		sprintf(text, "       Data    ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "   FRQ:%dHz     ", FRQ);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "   R37:%.2fV     ", V);
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
	}
	else if(page == 2)
	{
		if(B2_KEY() == 1)
		{
			if(R == 10)
				R = 10;
			else 
				R = R + 2;
		}
		if(B3_KEY() == 1)
		{
			if(R == 0)
				R = 0;
			else 
				R = R - 2;
		}
		sprintf(text, "       Para    ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "      R:%d    ", R);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		
	}
}
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM2)
	{
		TIM2->CNT = 0;
		uint32_t cap = TIM2->CCR2;
		FRQ = 80000000 / cap / 80;
	}
}
