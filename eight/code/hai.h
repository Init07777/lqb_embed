#ifndef _HAI_H
#define _HAI_H

#define up 1
#define down 0

void LED_SHOW_FLOWING(void);
void LED_SHOW(uint8_t led, uint8_t mode);

uint8_t B1_KEYSCAN(void);
uint8_t B2_KEYSCAN(void);
uint8_t B3_KEYSCAN(void);
uint8_t B4_KEYSCAN(void);

void diantizengjia(void);
void panduanzhuangtai(void);
void diantiyunxing(void);
#endif

