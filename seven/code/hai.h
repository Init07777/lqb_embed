#ifndef _HAI_H
#define _HAI_H

void LCD_SHOW1(void);
void LCD_SHOW2(void);

double GET_VOL(void);
uint8_t B1_KEYSCAN(void);
uint8_t B2_KEYSCAN(void);
uint8_t B3_KEYSCAN(void);
uint8_t B4_KEYSCAN(void);

extern uint8_t led_flag1, led_flag2, led_flag3;
extern uint8_t level;
#endif
