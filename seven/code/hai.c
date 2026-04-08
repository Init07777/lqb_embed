#include "headfile.h"


char text[20]; double ADC_VALUE; uint8_t level;
uint8_t Threshold1 = 30, Threshold2 = 50, Threshold3 = 70;
#ifndef _LCDSHOW_
#define _LCDSHOW_
void LCD_SHOW1()
{
	sprintf(text, "    Liquid Level");
	LCD_DisplayStringLine(Line1, (uint8_t *)text);
	
	sprintf(text, "    Height:%.2fcm", ADC_VALUE / 3.3 * 100);
	LCD_DisplayStringLine(Line3, (uint8_t *)text);
	
	sprintf(text, "    ADC: %.2f V", ADC_VALUE);
	LCD_DisplayStringLine(Line5, (uint8_t *)text);
	
	if(ADC_VALUE / 3.3 * 100 <= Threshold1) level = 0;
	else if(ADC_VALUE / 3.3 * 100 <= Threshold2) level = 1;
	else if(ADC_VALUE / 3.3 * 100 <= Threshold3) level = 2;
	else                             level = 3;
	sprintf(text, "    Level: %d", level);
	LCD_DisplayStringLine(Line7, (uint8_t *)text);
}

uint8_t highlight = 1; //突出显示，也是要修改的
void LCD_SHOW2()
{
	sprintf(text, "    Parameter Setup");
	LCD_DisplayStringLine(Line1, (uint8_t *)text);
	
	if(B2_KEYSCAN() == 1) highlight++;
	if(highlight == 4) highlight = 1;
	
	if(highlight == 1)
	{
		LCD_SetTextColor(Green);
		sprintf(text, "  Threshold1: %2d cm", Threshold1);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		LCD_SetTextColor(White);
	
		sprintf(text, "  Threshold2: %2d cm", Threshold2);
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
	
		sprintf(text, "  Threshold3: %2d cm", Threshold3);
		LCD_DisplayStringLine(Line7, (uint8_t *)text);
	}
	else if(highlight == 2)
	{
		sprintf(text, "  Threshold1: %2d cm", Threshold1);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		
		LCD_SetTextColor(Green);
		sprintf(text, "  Threshold2: %2d cm", Threshold2);
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
		LCD_SetTextColor(White);
		
		sprintf(text, "  Threshold3: %2d cm", Threshold3);
		LCD_DisplayStringLine(Line7, (uint8_t *)text);
	}
	else if(highlight == 3)
	{
		sprintf(text, "  Threshold1: %2d cm", Threshold1);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		
		sprintf(text, "  Threshold2: %2d cm", Threshold2);
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
		
		LCD_SetTextColor(Green);
		sprintf(text, "  Threshold3: %2d cm", Threshold3);
		LCD_DisplayStringLine(Line7, (uint8_t *)text);
		LCD_SetTextColor(White);
	}
	
	if(B3_KEYSCAN() == 1)
	{
		if(highlight == 1) Threshold1 += 5;
		else if(highlight == 2) Threshold2 += 5;
		else if(highlight == 3) Threshold3 += 5;
		if(Threshold1 >= 95) Threshold1 = 95;
		if(Threshold2 >= 95) Threshold2 = 95;
		if(Threshold3 >= 95) Threshold3 = 95;
	}
	if(B4_KEYSCAN() == 1)
	{
		if(highlight == 1) Threshold1 -= 5;
		else if(highlight == 2) Threshold2 -= 5;
		else if(highlight == 3) Threshold3 -= 5;
		if(Threshold1 <= 5) Threshold1 = 5;
		if(Threshold2 <= 5) Threshold2 = 5;
		if(Threshold3 <= 5) Threshold3 = 5;
	}
}
#endif


#ifndef _KEYSCAN_
#define _KEYSCAN_
uint8_t B1_state = 10, B1_laststate = 10, B2_state = 10, B2_laststate = 10, B3_state = 10, B3_laststate = 10, B4_state = 10, B4_laststate = 10, KEY_RESULT = 10;
uint8_t B1_KEYSCAN()  //PB0
{
	B1_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0);
	if(B1_state == 0 && B1_laststate == 1)
		KEY_RESULT = 1;
	else KEY_RESULT = 0;
	B1_laststate = B1_state;
	return KEY_RESULT;
}
uint8_t B2_KEYSCAN()  //PB1
{
	B2_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1);
	if(B2_state == 0 && B2_laststate == 1)
		KEY_RESULT = 1;
	else KEY_RESULT = 0;
	B2_laststate = B2_state;
	return KEY_RESULT;
}
uint8_t B3_KEYSCAN()  //PB2
{
	B3_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2);
	if(B3_state == 0 && B3_laststate == 1)
		KEY_RESULT = 1;
	else KEY_RESULT = 0;
	B3_laststate = B3_state;
	return KEY_RESULT;
}
uint8_t B4_KEYSCAN()  //PA0
{
	B4_state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
	if(B4_state == 0 && B4_laststate == 1)
		KEY_RESULT = 1;
	else KEY_RESULT = 0;
	B4_laststate = B4_state;
	return KEY_RESULT;
}
#endif






double GET_VOL()
{
	HAL_ADC_Start(&hadc2);
	return 3.3 / 4096 * HAL_ADC_GetValue(&hadc2);
}


uint8_t led_flag1 = 1, led_flag2 = 1, led_flag3 = 1;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM2)
	{
		led_flag1 = 1- led_flag1;
		ADC_VALUE = GET_VOL();
	}
	
	
}

