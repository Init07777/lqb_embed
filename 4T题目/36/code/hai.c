#include "headfile.h"

uint32_t fre1, fre2;
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim){
	if(htim->Instance == TIM2)  //R40
		{
			uint32_t cap1 = TIM2->CCR1;
			TIM2->CNT = 0;
			fre1 = 80000000 / 80 / cap1;
		}
	if(htim->Instance == TIM3)  //R39
	{
		uint32_t cap2 = TIM3->CCR1;
			TIM3->CNT = 0;
			fre2 = 80000000 / 80 / cap2;
	}
}

void led()
{
	if(fre2 > fre1){
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 1);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, 0);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 0);
	}else{
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 1);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, 1);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 0);
	}
}
