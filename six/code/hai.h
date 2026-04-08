#ifndef _HAI_H
#define _HAI_H

extern uint8_t LED_ON; //1报警，0不报
extern uint8_t LED_FLAG; //1亮，0灭
RTC_TimeTypeDef extern sTime1;

uint8_t B1_KEYSCAN(void);
uint8_t B2_KEYSCAN(void);
uint8_t B3_KEYSCAN(void);
uint8_t B4_KEYSCAN(void);

float GET_VOL(void);
void LCD_SHOW1(void);
void LCD_SHOW2(void);

void eeprom_write(uint8_t address, uint8_t data);
uint8_t eeprom_read(uint8_t address);

void uart_rec(void);
extern uint8_t rec_flag, rec_data;

extern char tran_buff[];
extern float k;
#endif
