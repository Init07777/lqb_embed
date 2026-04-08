#ifndef __DS1302_H__
#define __DS1302_H__

extern unsigned char DS1302_Time[];

void DS1302_Init();
void DS1302_WriteByte(unsigned char, unsigned char );
unsigned char DS1302_ReadByte(unsigned char);
void DS1302_ReadTime();
void DS1302_SetTime();
#endif