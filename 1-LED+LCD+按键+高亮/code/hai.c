#include "headfile.h"

void LED_SHOW(uint8_t led, uint8_t mode) //mode为0不亮
{
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
	if(mode)
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8 << (led - 1), GPIO_PIN_RESET);
	else
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8 << (led - 1), GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
}

uint8_t A0_STATE = 10, A0_LASTSTATE = 10, B0_STATE = 10, B0_LASTSTATE = 10, B1_STATE = 10, B1_LASTSTATE = 10, B2_STATE = 10, B2_LASTSTATE = 10, KEY_RESULT = 10;

uint8_t B4_KEY_SCAN() //PA0
{
	KEY_RESULT = 0;
	A0_STATE = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
	if(A0_STATE == 0 && A0_LASTSTATE == 1) 
		TIM3->CNT = 0;          //按下
	else if(A0_STATE == 0 && A0_LASTSTATE == 0)
	{
		if(TIM3->CNT >= 10000)  //判断长按
			KEY_RESULT = 2;
	}
	else if(A0_STATE == 1 && A0_LASTSTATE == 0)  //松开
	{
		if(TIM3->CNT < 10000)   //判断短按
			KEY_RESULT = 1;
	}
	A0_LASTSTATE = A0_STATE;
	return KEY_RESULT;
}
uint8_t B1_KEY_SCAN() //PB0
{
	KEY_RESULT = 0;
	B0_STATE = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0);
	if(B0_STATE == 0 && B0_LASTSTATE == 1) 
		TIM3->CNT = 0;          //按下
	else if(B0_STATE == 0 && B0_LASTSTATE == 0)
	{
		if(TIM3->CNT >= 10000)  //判断长按
			KEY_RESULT = 2;
	}
	else if(B0_STATE == 1 && B0_LASTSTATE == 0)  //松开
	{
		if(TIM3->CNT < 10000)   //判断短按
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
		TIM3->CNT = 0;
	} 
	else if(B1_STATE == 0 && B1_LASTSTATE == 0)  //长按
	{
		if(TIM3->CNT >= 10000) //判断长按
			KEY_RESULT = 2;
	}
	else if(B1_STATE == 1 && B1_LASTSTATE == 0)  //松开
	{
		if(TIM3->CNT < 10000)  //判断短按
			KEY_RESULT = 1;
	}
	B1_LASTSTATE = B1_STATE;
	return KEY_RESULT;
}
uint8_t B3_KEY_SCAN() //PB2
{
	KEY_RESULT = 0;
	B2_STATE = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2);
	if(B2_STATE == 0 && B2_LASTSTATE == 1) 
		TIM3->CNT = 0;          //按下
	else if(B2_STATE == 0 && B2_LASTSTATE == 0)
	{
		if(TIM3->CNT >= 10000)  //判断长按
			KEY_RESULT = 2;
	}
	else if(B2_STATE == 1 && B2_LASTSTATE == 0)  //松开
	{
		if(TIM3->CNT < 10000)   //判断短按
			KEY_RESULT = 1;
	}
	B2_LASTSTATE = B2_STATE;
	return KEY_RESULT;
}

char text[20]; int count; 
void LCD_LINE1_STRINGSHOW()
{
		sprintf(text, "  count=%d    ", count);
		LCD_DisplayStringLine(Line0, (uint8_t *)text);
}
void LCD_LINE2_STRINGSHOW()
{
		sprintf(text, "  bbbbbb   ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
}
void LCD_LINE3_STRINGSHOW()
{
		sprintf(text, "  cccccc   ");
		LCD_DisplayStringLine(Line2, (uint8_t *)text);
}		
void LCD_LINE4_STRINGSHOW()
{
		sprintf(text, "  dddddd   ");
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
}		




uint8_t ledmode = 0;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM2)
	{
		count++;
		ledmode = 1 - ledmode;
	}
}



	