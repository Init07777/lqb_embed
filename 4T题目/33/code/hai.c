#include "headfile.h"
#ifndef ir
#define ir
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
#endif
uint8_t page = 1, M_flag = 0, P, R = 1, K = 1, N = 0, R_K_flag = 1, is_5s_flag = 0, led2_state;
float V, MH, ML, Vo;
uint32_t f;
char text[20];
void V_get()
{
	HAL_ADC_Start(&hadc2);
	Vo = 3.3 * HAL_ADC_GetValue(&hadc2) / 4096;
	if(Vo > 3)
		P = 85;
	else if(Vo < 1)
		P = 10;
	else
		P = (uint8_t)(75 / 2.0 * (Vo - 1) + 10);
	TIM2->CCR2 = P;
}
void led_show()
{
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 1);
	if(page == 1) HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, 0);
	else HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, 1);
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, led2_state);
	if(is_5s_flag == 0) HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, 1);
	else if(is_5s_flag == 1)
	{
		if(TIM6->CNT >= 1000)
		{
			led2_state = 1 - led2_state;
			TIM6->CNT = 0;
			if(M_flag == 1) //低变高
				TIM2->PSC -= 2;
			else if(M_flag == 0) //高变低
				TIM2->PSC += 2;
		}
	}
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 0);
}
void lcd_show()
{
	V_get();
	led_show();
	if(B1_KEY() == 1)
	{
		if(page == 1)
			page = 2;
		else if(page == 2)
			page = 3;
		else if(page == 3)
			page = 1;
	}
	if(page == 1)
	{
		if(B2_KEY() == 1) //改变高低频
		{
			if(is_5s_flag == 0)
			{
				M_flag = 1 - M_flag;
				N++;
				is_5s_flag = 1; //在5S内
				TIM4->CNT = 0;
				TIM6->CNT = 0;
			}
		}
//		
		sprintf(text, "        DATA   ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		if(M_flag == 1)//显示H
			sprintf(text, "     M=H   ");
		else if(M_flag == 0)
			sprintf(text, "     M=L   ");
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "     P=%d%%   ", P);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		V = f * 2 * 3.14 * R / 100 / K;
		sprintf(text, "     V=%.1f   ", V);
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
	}
	else if(page == 2)
	{
		if(B2_KEY() == 1)
			R_K_flag = 3 - R_K_flag; //1为R，2为K
		if(R_K_flag == 1) //改R
		{
			if(B3_KEY() == 1)
			{
				if(R == 10) R = 1;
				else R++;
			}
			if(B4_KEY() == 1)
			{
				if(R == 1) R = 10;
				else R--;
			}
		}
		else if(R_K_flag == 2) //改K
		{
			if(B3_KEY() == 1)
			{
				if(K == 10) K = 1;
				else K++;
			}
			if(B4_KEY() == 1)
			{
				if(K == 1) K = 10;
				else K--;
			}
		}
		sprintf(text, "        PARA   ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "     R=%d   ", R);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "     K=%d   ", K);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		sprintf(text, "               ");
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
	}
	else if(page == 3)
	{
		sprintf(text, "        RECD   ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "     N=%d   ", N);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "     MH=%.1f   ", MH);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		sprintf(text, "     ML=%.1f   ", ML);
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
	}
}	

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM3)
	{
		TIM3->CNT = 0;
		uint32_t cap = TIM3->CCR2;
		f = 80000000 / 80 / cap;
	}
}
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM4)
	{
		if(is_5s_flag == 1)
			is_5s_flag = 0;
		
	}
}
