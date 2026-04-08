#include "headfile.h"
uint8_t led_state = 0, is_5s_flag = 0, sum;

void led()
{
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 1);
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, 0);
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_10, 0);
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, led_state);
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 0);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM3)
	{
		if(is_5s_flag == 0 && sum <= 50)
		{
			led_state = 1 - led_state;
			sum++;
		}
	}
	if(htim->Instance == TIM4)
	{
//		is_5s_flag = 1;
	}
}
