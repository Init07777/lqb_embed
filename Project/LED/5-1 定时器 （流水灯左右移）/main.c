#include <REGX52.H>
#include "lcd1602.h"
#include "Timer0.h"
#include "MatrixKey.h"

typedef unsigned char u8;
typedef unsigned int u16;

u8 key = 0;
u8 is = 1;
u8 led = 0;

void main()
{
	
	Timer0_Init(); 
	while(1)
	{
		key = MatrixKey();
		if(key == 12)  
		{
			is = 0; // to the left
		}
		else if(key == 14)
		{
			is = 1;	  // to the right
		}
	}
}


void Timer0() interrupt 1
{
	static u16 i = 0;
	i++;
	TH0 = 0xFC;
	TL0 = 0x69;
	if(i == 50)
	{
		i = 0;
		P2 = 0xFF;
		if(is)
		{
			if(led == 0) led = 8;	// right
			else led--;
		}
		else
		{
			if(led == 8) led = 0; // left
			else led++;
		}
			P2 = ~ (P2 & (0x01 << led));
	}
}
