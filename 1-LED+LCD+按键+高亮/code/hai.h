#ifndef _HAI_H
#define _HAI_H

void LED_SHOW(uint8_t led, uint8_t mode); //mode为0不亮

uint8_t B1_KEY_SCAN();
uint8_t B2_KEY_SCAN();
uint8_t B3_KEY_SCAN();
uint8_t B4_KEY_SCAN();

void LCD_LINE1_STRINGSHOW();
void LCD_LINE2_STRINGSHOW();
void LCD_LINE3_STRINGSHOW();
void LCD_LINE4_STRINGSHOW();

#endif
