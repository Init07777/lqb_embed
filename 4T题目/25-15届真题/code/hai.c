#include "headfile.h"
#ifndef KEY
#define KEY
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
uint8_t is_1s_flag, clear_flag;
uint8_t B3_KEY()
{
	B3_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2);
	if(B3_state == 0 && B3_laststate == 1) //刚按下
	{
		result = 1;
		is_1s_flag = 1;
		TIM4->CNT = 0;
	}
	else if(B3_state == 0 && B3_laststate == 0)  //一直按
	{
		  //一直按返回0
		if(TIM4->CNT >= 10000)
			clear_flag = 1;
	}
	else //不按
	{
		if(clear_flag == 1)
		{
			result = 2;  //长按超过一秒返回2
			clear_flag = 0;
		}
		else
		{
			is_1s_flag = 0;
			result = 0;
			clear_flag = 0;
		}
	}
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
uint8_t is_3s_flag = 0; //到3秒变一

uint8_t page = 1, page1_flag = 1, PD_PH_PX_flag = 1;
uint8_t NDA, NDB, NHA, NHB;
char text[20];
uint16_t A, B, PH = 5000, PD = 1000; 
int PX = 0, fA, fB, fA_last, fB_last, fAmax, fAmin, fBmax, fBmin;

void lcd_show()
{
	if(B4_KEY() == 1) //页面变化
	{
		LCD_Clear(Black);
		page = page % 3 + 1;
		if(page == 1)
			page1_flag = 1;
		if(page == 2)
			PD_PH_PX_flag = 1;
	}
	
	#ifndef NH_ND
	#define NH_ND
	fA = A + PX;  //NH
	fB = B + PX;
	if(fA > PH && fA_last < PH)
		NHA++;
	if(fB > PH && fB_last < PH)
		NHB++;
	fA_last = fA;
	fB_last = fB;
	
	if(is_3s_flag == 1)  //ND
	{
		is_3s_flag = 0;
		if(fAmax - fAmin > PD) NDA++;
		if(fBmax - fBmin > PD) NDB++;
		fAmax = fA;
		fAmin = fA;
		fBmax = fB;
		fBmin = fB;
	}
	else
	{
		if(fA > fAmax) fAmax = fA;
		else if(fA < fAmin) fAmin = fA;
		if(fB > fBmax) fBmax = fB;
		else if(fB < fBmin) fBmin = fB;
	}
	#endif
	if(page == 1)
	{
//		B3_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2);
		if(B3_KEY() == 1)
			page1_flag = 1 - page1_flag;
//		B3_laststate = B3_state;
		if(page1_flag == 1)
		{
			#ifndef PAGE1_Hz
			#define PAGE1_Hz
			sprintf(text, "        DATA   ");
			LCD_DisplayStringLine(Line1, (uint8_t *)text);
			if(fA >= 1000)
			{
				sprintf(text, "     A=%.2fKHz    ", fA / 1000.0);
				LCD_DisplayStringLine(Line3, (uint8_t *)text);
			}
			else if(fA < 0)
			{
				sprintf(text, "     A=NULL    ");
				LCD_DisplayStringLine(Line3, (uint8_t *)text);
			}
			else 
			{
				sprintf(text, "     A=%dHz    ", fA);
				LCD_DisplayStringLine(Line3, (uint8_t *)text);
			}
			if(fB >= 1000)
			{
				sprintf(text, "     B=%.2fKHz    ", fB / 1000.0);
				LCD_DisplayStringLine(Line4, (uint8_t *)text);
			}
			else if(fB< 0)
			{
				sprintf(text, "     B=NULL    ");
				LCD_DisplayStringLine(Line4, (uint8_t *)text);
			}
			else
			{
				sprintf(text, "     B=%dHz    ", fB);
				LCD_DisplayStringLine(Line4, (uint8_t *)text);
			}
			#endif
		}
		else if(page1_flag == 0)
		{
			#ifndef PAGE1_Period
			#define PAGE1_Period
			sprintf(text, "        DATA   ");
			LCD_DisplayStringLine(Line1, (uint8_t *)text);
			if(fA >= 1000) //周期单位为us
			{
				sprintf(text, "     A=%.0fuS    ", 1.0 / fA * 1000000);
				LCD_DisplayStringLine(Line3, (uint8_t *)text);
			}
			else if(fA < 0)
			{
				sprintf(text, "     A=NULL    ");
				LCD_DisplayStringLine(Line3, (uint8_t *)text);
			}
			else //ms
			{
				sprintf(text, "     A=%.2fmS    ", 1000.0 / fA);
				LCD_DisplayStringLine(Line3, (uint8_t *)text);
			}
			if(fB >= 1000) //周期单位为us
			{
				sprintf(text, "     B=%.0fuS    ", 1.0 / fB * 1000000);
				LCD_DisplayStringLine(Line4, (uint8_t *)text);
			}
			else if(fB < 0)
			{
				sprintf(text, "     B=NULL    ");
				LCD_DisplayStringLine(Line4, (uint8_t *)text);
			}
			else //ms
			{
				sprintf(text, "     B=%.2fmS    ", 1000.0 / fB);
				LCD_DisplayStringLine(Line4, (uint8_t *)text);
			}
			#endif
		}
	}
	else if(page == 2)
	{
		if(B3_KEY() == 1)
			PD_PH_PX_flag = PD_PH_PX_flag % 3 + 1;
		if(B1_KEY() == 1)
		{
			if(PD_PH_PX_flag == 1)
				PD = PD + 100;
			else if(PD_PH_PX_flag == 2)
				PH = PH + 100;
			else
				PX = PX + 100;
		}
		if(B2_KEY() == 1)
		{
			if(PD_PH_PX_flag == 1)
				PD = PD - 100;
			else if(PD_PH_PX_flag == 2)
				PH = PH - 100;
			else
				PX = PX - 100;
		}
		if(PD < 100) PD = 100;
		if(PD > 1000) PD = 1000;
		if(PH < 1000) PH = 1000;
		if(PH > 10000) PH = 10000;
		if(PX < -1000) PX = -1000;
		if(PX > 1000) PX = 1000;
		sprintf(text, "        PARA     ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "     PD=%dHz     ", PD);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "     PH=%dHz     ", PH);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		sprintf(text, "     PX=%dHz     ", PX);
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
	}
	else if(page == 3)
	{
		if(B3_KEY() == 2)
			clear();
		sprintf(text, "        RECD   ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "     NDA=%d     ", NDA);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "     NDB=%d     ", NDB);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		sprintf(text, "     NHA=%d     ", NHA);
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
		sprintf(text, "     NHB=%d     ", NHB);
		LCD_DisplayStringLine(Line6, (uint8_t *)text);
	}
}
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM15)
		is_3s_flag = 1;
}
uint32_t capA, capB;
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM2)
	{
		capA = TIM2->CCR1;
		A = 80000000 / 80 / capA;
		TIM2->CNT = 0;
	}
	if(htim->Instance == TIM3)
	{
		capB = TIM3->CCR1;
		B = 80000000 / 80 / capB;
		TIM3->CNT = 0;
	}
}

void clear()
{
	NDA = 0;
	NDB = 0;
	NHA = 0;
	NHB = 0;
}

void led()
{
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
	if(page == 1)
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_RESET);
	else
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_SET);
	if(fA > PH)
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, GPIO_PIN_RESET);
	else
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, GPIO_PIN_SET);
	if(fB > PH)
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_10, GPIO_PIN_RESET);
	else
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_10, GPIO_PIN_SET);
	if(NDA >= 3 || NDB >= 3)
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, GPIO_PIN_RESET);
	else
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
}

