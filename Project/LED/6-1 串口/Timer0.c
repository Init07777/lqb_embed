#include <REGX52.H>

void Timer0_Init() 
{
	TMOD = 0x01;  // configure Timer 0 as Method 1
	
	TH0 = 0xFC;
	TL0 = 0x69;
	
	ET0 = 1;      // configure interrupt
	EA = 1;
	
	TR0 = 1;      // start the Timer0
}

/*
void Timer0() interrupt 1
{
	static u8 a = 0;
  static u16 i = 0;
	i++;
	TH0 = 0xFC;
	TL0 = 0x69;
	if(i == 1000)
	{
		i = 0;
		P2_0 = ~P2_0;
		LCD_ShowNum(1, 1, a, 3);
		a++;
	}
}
*/