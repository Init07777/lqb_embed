#include "headfile.h"

uint8_t key1state = 10, key2state = 10, key1laststate = 10, key2laststate = 10;
uint8_t key1(){
	uint8_t r ;
	key1state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0);
	if(key1state == 0 && key1laststate == 1) r = 1;
	else r = 0;
	key1laststate = key1state;
	return r;
}

uint8_t key2(){
	uint8_t r ;
	key2state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1);
	if(key2state == 0 && key2laststate == 1) r = 1;
	else r = 0;
	key2laststate = key2state;
	return r;
}

void led_dismass(){
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 1);
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, 1);
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, 1);
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_10, 1);
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_11, 1);
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 0);	
}

#define led1 GPIO_PIN_8
#define led2 GPIO_PIN_9
#define led3 GPIO_PIN_10
#define led4 GPIO_PIN_11
/* 
1 :0001
2 :0010
3 :0011
4 :0100
5 :0101
6 :0110
7 :0111
8 :1000
9 :1001
10:1010
11:1011
12:1100
13:1101
14:1110
15:1111
*/
void led(uint8_t n){
	led_dismass();
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 1);
	
	if(n == 1){
		HAL_GPIO_WritePin(GPIOC, led1, 0);
	}else if(n == 2){
		HAL_GPIO_WritePin(GPIOC, led2, 0);
	}else if(n == 3){
		HAL_GPIO_WritePin(GPIOC, led1, 0);
		HAL_GPIO_WritePin(GPIOC, led2, 0);
	}else if(n == 4){
		HAL_GPIO_WritePin(GPIOC, led3, 0);
	}else if(n == 5){
		HAL_GPIO_WritePin(GPIOC, led3, 0);
		HAL_GPIO_WritePin(GPIOC, led1, 0);
	}else if(n == 6){
		HAL_GPIO_WritePin(GPIOC, led3, 0);
		HAL_GPIO_WritePin(GPIOC, led2, 0);
	}else if(n == 7){
		HAL_GPIO_WritePin(GPIOC, led3, 0);
		HAL_GPIO_WritePin(GPIOC, led2, 0);
		HAL_GPIO_WritePin(GPIOC, led1, 0);
	}else if(n == 8){
		HAL_GPIO_WritePin(GPIOC, led4, 0);
	}else if(n == 9){
		HAL_GPIO_WritePin(GPIOC, led4, 0);
		HAL_GPIO_WritePin(GPIOC, led1, 0);
	}else if(n == 10){
		HAL_GPIO_WritePin(GPIOC, led4, 0);
		HAL_GPIO_WritePin(GPIOC, led2, 0);
	}else if(n == 11){
		HAL_GPIO_WritePin(GPIOC, led4, 0);
		HAL_GPIO_WritePin(GPIOC, led2, 0);
		HAL_GPIO_WritePin(GPIOC, led1, 0);
	}else if(n == 12){
		HAL_GPIO_WritePin(GPIOC, led4, 0);
		HAL_GPIO_WritePin(GPIOC, led3, 0);
	}else if(n == 13){
		HAL_GPIO_WritePin(GPIOC, led4, 0);
		HAL_GPIO_WritePin(GPIOC, led3, 0);
		HAL_GPIO_WritePin(GPIOC, led1, 0);
	}else if(n == 14){
		HAL_GPIO_WritePin(GPIOC, led4, 0);
		HAL_GPIO_WritePin(GPIOC, led3, 0);
		HAL_GPIO_WritePin(GPIOC, led2, 0);
	}else if(n == 15){
		HAL_GPIO_WritePin(GPIOC, led4, 0);
		HAL_GPIO_WritePin(GPIOC, led3, 0);
		HAL_GPIO_WritePin(GPIOC, led2, 0);
		HAL_GPIO_WritePin(GPIOC, led1, 0);
	}
	
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 0);	
}