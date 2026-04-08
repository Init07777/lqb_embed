#include <REGX52.H>
#include "Delaytime.h"

typedef unsigned int u16;
typedef unsigned char u8;

sbit RCK = P3^5;   //RCLK
sbit SCK = P3^6;   //SRCLK
sbit SER = P3^4;   //SER

void _74HC595_WriteByte(u8 Byte)
{
	u8 i;
	for(i = 0; i < 8; i++)
	{
		SER = Byte & (0x80 >> i);  //取Byte的每一位.若该位非0,SER即为1;反之
		SCK = 1;  //将数据移下去
		SCK = 0;  
	}
	RCK = 1;  //将数据送过去
	RCK = 0;
}

void MatrixLED(u8 col, u8 num)
{
	_74HC595_WriteByte(num);
	P0 = ~(0x01 << (7 - col));
}

void main()
{
	SCK = 0;
	RCK = 0;
	MatrixLED(0, 0xAA);
	while(1)
	{
		
	}
}
