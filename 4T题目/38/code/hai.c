#include "headfile.h"

uint8_t 	B1_state = 10, B1_laststate = 10;
uint8_t B1_KEY()
{
	uint8_t result;
	B1_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0);
	if(B1_state == 0 && B1_laststate == 1) result = 1;
	else result = 0;
	B1_laststate = B1_state;
	return result;
}

float get_vol()
{
	HAL_ADC_Start(&hadc2);
	return HAL_ADC_GetValue(&hadc2) * 3.3 / 4096;
}
