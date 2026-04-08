#include "headfile.h"

#ifndef KEY
#define KEY
uint8_t B1_state = 10, B1_laststate = 10, B2_state = 10, B2_laststate = 10, B3_state = 10, B3_laststate = 10, B4_state = 10, B4_laststate = 10, KEYRETURN = 10;
uint8_t B1_KEYSCAN()
{
	B1_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0);
	if(B1_state == 0 && B1_laststate == 1)
		KEYRETURN = 1;
	else
		KEYRETURN = 0;
	B1_laststate = B1_state;
	return KEYRETURN;
}
uint8_t B2_KEYSCAN()
{
	B2_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1);
	if(B2_state == 0 && B2_laststate == 1)
		KEYRETURN = 1;
	else
		KEYRETURN = 0;
	B2_laststate = B2_state;
	return KEYRETURN;
}
uint8_t B3_KEYSCAN()
{
	B3_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2);
	if(B3_state == 0 && B3_laststate == 1)
		KEYRETURN = 1;
	else
		KEYRETURN = 0;
	B3_laststate = B3_state;
	return KEYRETURN;
}
uint8_t B4_KEYSCAN()
{
	B4_state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
	if(B4_state == 0 && B4_laststate == 1)
		KEYRETURN = 1;
	else
		KEYRETURN = 0;
	B4_laststate = B4_state;
	return KEYRETURN;
}
#endif
#ifndef LED
#define LED
void LED_SHOW(uint8_t led, uint8_t mode)
{
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
	if(mode)  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8 << (led - 1), GPIO_PIN_RESET);
	else      HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8 << (led - 1), GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
}
uint8_t led_now_light = 5, yunxingzhuantai = 10;uint8_t lcdflowflag;
void LED_SHOW_FLOWING()  //流水灯
{
	if(led_now_light == 5)
	{
		LED_SHOW(6, 0);
		LED_SHOW(7, 0);
		LED_SHOW(8, 0);
	}
	else if(led_now_light == 6)
	{
		LED_SHOW(5, 0);
		LED_SHOW(7, 0);
		LED_SHOW(8, 0);
	}
	else if(led_now_light == 7)
	{
		LED_SHOW(5, 0);
		LED_SHOW(6, 0);
		LED_SHOW(8, 0);
	}
	else if(led_now_light == 8)
	{
		LED_SHOW(5, 0);
		LED_SHOW(6, 0);
		LED_SHOW(7, 0);
	}
	LED_SHOW(led_now_light, 1);
	if(yunxingzhuantai == up) //左向
	{
		led_now_light++;
		if(led_now_light == 9) led_now_light = 5;
	}
	else if(yunxingzhuantai == down) //右向
	{
		led_now_light--;
		if(led_now_light == 4) led_now_light = 8;
	}
	lcdflowflag = 0;
}
#endif

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM4)
			lcdflowflag = 1;
	


}

uint8_t dianti[] = {0, 0, 0, 0};uint8_t xianzailouceng = 1;
void diantizengjia()
{
	if(B1_KEYSCAN() == 1) 
	{
		LED_SHOW(1, 1);
		dianti[0] = 1;
	}
	if(B2_KEYSCAN() == 1) 
	{
		LED_SHOW(2, 1);
		dianti[1] = 1;
	}
	if(B3_KEYSCAN() == 1) 
	{
		LED_SHOW(3, 1);
		dianti[2] = 1;
	}
	if(B4_KEYSCAN() == 1) 
	{
		LED_SHOW(4, 1);
		dianti[3] = 1;
	}
}

void panduanzhuangtai()
{
	if(xianzailouceng == 4) yunxingzhuantai = down;
	if(xianzailouceng == 1) yunxingzhuantai = up;
}

void diantiyunxing()
{
	panduanzhuangtai();
	if(yunxingzhuantai == up)
	{
		xianzailouceng++;
	}
	else
	{
		xianzailouceng--;
	}
	
}
