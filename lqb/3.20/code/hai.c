#include "headfile.h"

void led_show(uint8_t led, uint8_t state){
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 1);
	
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8 << (led - 1), 1 - state);
	
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 0);
}
uint8_t key1_state = 10, key2_state = 10, key3_state = 10, key4_state = 10, key1_last_state = 10, key2_last_state = 10,key3_last_state = 10,key4_last_state = 10;

uint8_t key_1(){
	key1_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0);
	uint8_t r;
	if(key1_state == 0 && key1_last_state == 1)
		r = 1;
	else 
		r = 0;
	key1_last_state = key1_state;
	return r;
}

uint8_t key_2(){
	key2_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1);
	uint8_t r;
	if(key2_state == 0 && key2_last_state == 1)
		r = 1;
	else 
		r = 0;
	key2_last_state = key2_state;
	return r;
}

uint8_t key_3(){
	key3_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2);
	uint8_t r;
	if(key3_state == 0 && key3_last_state == 1)
		r = 1;
	else 
		r = 0;
	key3_last_state = key3_state;
	return r;
}

uint8_t key_4(){
	key4_state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
	uint8_t r;
	if(key4_state == 0 && key4_last_state == 1)
		r = 1;
	else 
		r = 0;
	key4_last_state = key4_state;
	return r;
}