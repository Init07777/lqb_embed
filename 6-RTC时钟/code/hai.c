#include "headfile.h"


RTC_TimeTypeDef sTime = {0};
RTC_DateTypeDef sDate = {0};
char text[20];
uint8_t LED_MODE;
void LCD_SHOW()
{
	HAL_RTC_GetTime(&hrtc, &sTime, RTC_FORMAT_BIN);
	HAL_RTC_GetDate(&hrtc, &sDate, RTC_FORMAT_BIN);
	sprintf(text, "  %2d:%2d:%2d", sTime.Hours, sTime.Minutes, sTime.Seconds);
	LCD_DisplayStringLine(Line1, (uint8_t *)text);
	sprintf(text, "  %2d-%2d-%2d-%2d", sDate.Year, sDate.Month, sDate.Date, sDate.WeekDay);
	LCD_DisplayStringLine(Line3, (uint8_t *)text);
	
	LED_SHOW(1, LED_MODE);
}

void LED_SHOW(uint8_t led, uint8_t mode)
{
	if(mode == 1)
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8 << (led - 1), GPIO_PIN_RESET);
	else if(mode == 0)
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8 << (led - 1), GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
}

void              HAL_RTC_AlarmAEventCallback(RTC_HandleTypeDef *hrtc)
{
	LED_MODE = 1;
}

