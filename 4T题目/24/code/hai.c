#include "headfile.h"
#ifndef IRRELATIVE
#define IRRELATIVE
uint8_t B1_state = 10, B1_laststate = 10, B2_state = 10, B2_laststate = 10, B3_state = 10, B3_laststate = 10, B4_state = 10, B4_laststate = 10, result;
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
uint8_t alarm_value_judge()
{
	HAL_ADC_Start(&hadc2);
	float vol = HAL_ADC_GetValue(&hadc2) * 3.3 / 4096;
	if(vol < 1)
		return 60;
	else if(vol > 3)
		return 150;
	else
		return (uint8_t)(60 + (vol - 1) * 30);
}
void led_show(uint8_t led, uint8_t state)
{
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
	if(state == 1)
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8 << (led - 1), GPIO_PIN_RESET);
	else if(state == 0)
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8 << (led - 1), GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
}
#endif


uint8_t is_5s_flag = 0, last_over_flag = 0; //1是上一次大于，2是上一次小于
uint8_t rate = 0, con = 0, max = 0, min = 201, high, low;
uint8_t limit_alarm_flag = 1; //1为上限报警， 0为下限
uint8_t is_change_flag = 1;   //1为修改， 0为不修改
char text[20];
uint8_t page = 1;
void CON_add()
{
	con++;
	is_5s_flag = 1;
	TIM2->CNT = 0;
	led_show(6 ,1);
}
void CON()
{
	if(limit_alarm_flag == 1)
	{
		if(rate > high)
		{
			if(last_over_flag != 1)
			{
				CON_add();
				last_over_flag = 1;
			}
		}
	}
	else
	{
		if(rate < low)
		{
			if(last_over_flag != 2)
			{
				CON_add();
				last_over_flag = 2;
			}
		}
	}
}
void PAGE()
{
	if(B1_KEY() == 1) //切换界面
	{
		page++;
		if(page == 3)   //进入参数界面默认
		{
			is_change_flag = 1;
			limit_alarm_flag = 1;
		}
		
		if(page == 4)
			page = 1;
	}
}
void lcd_show()
{
	sprintf(text, "       fre    ");
	LCD_DisplayStringLine(Line1, (uint8_t *)text);
	CON();
	PAGE();
	if(rate < min) min = rate;
	if(rate > max) max = rate;
	if(page == 1)
	{	
		if(B4_KEY() == 1)
			con = 0;
		
		sprintf(text, "       HEART    ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "      Rate:%d    ", rate);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "       Con:%d    ", con);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		led_show(1, 1);
		led_show(2, 0);
		led_show(3, 0);
		led_show(4, 0);
		led_show(5, 0);
	}
	else if(page == 2)
	{
		sprintf(text, "       RECORD    ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "       Max:%d    ", max);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "       Min:%d    ", min);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		led_show(1, 0);
		led_show(2, 1);
		led_show(3, 0);
		led_show(4, 0);
		led_show(5, 0);
	}
	else if(page == 3)
	{
//		is_change_flag = 1;
		if(B2_KEY() == 1)
			limit_alarm_flag = 1 - limit_alarm_flag;
		if(B3_KEY() == 1)
		{
			is_change_flag = 1 - is_change_flag;
			if(is_change_flag == 0)
			{
				if(limit_alarm_flag == 1)      //修改上限
					high = alarm_value_judge();
				else if(limit_alarm_flag == 0) //修改下限
					low = alarm_value_judge();
			}
		}
		sprintf(text, "        PARA    ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "      High:%d    ", high);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "       Low:%d    ", low);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		led_show(1, 0);
		led_show(2, 0);
		led_show(3, 1);
		if(is_change_flag == 1)
		{
			if(limit_alarm_flag == 1)
			{
				led_show(4, 1);
				led_show(5, 0);
			}
			else
			{
				led_show(4, 0);
				led_show(5, 1);
			}
		}
		else  //不是修改状态时， led4,5全灭
		{
			led_show(4, 0);
			led_show(5, 0);
		}
	}
}
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM3)
	{
		uint32_t cap = TIM3->CCR1;
		TIM3->CNT = 0;
		uint32_t fre = 80000000 / 80 / cap;
		if(fre < 1000)
			rate = 30;
		else if(fre > 2000)
			rate = 200;
		else
			rate = (uint8_t)((fre - 1000) * 170.0 / 1000 + 30);
	}
}
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM2)
	{
		if(TIM2->CNT == 50000)
		{
			if(is_5s_flag == 1)
			{
				led_show(6 ,0);
				is_5s_flag = 0;
			}
		}
	}
}


