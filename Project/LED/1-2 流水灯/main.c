#include <REGX52.H>
#include <INTRINS.H>

void main()
{
	void Delaytime(int);
	while(1)
	{
		P2=0xFE;
		Delaytime(500);
		P2=0xFD;
		Delaytime(885);
		P2=0xFB;
		Delaytime(1234);
		P2=0xF7;
		Delaytime(123);
		P2=0xEF;
		Delaytime(600);
		P2=0xDF;
		Delaytime(700);
		P2=0xBF;
		Delaytime(2000);
		P2=0x7F;
		Delaytime(500);
	}
	
}

void Delaytime(int time)		//@11030MHz
{
	unsigned char i, j;
  while(time!=0)
	{
		_nop_();
		i = 2;
		j = 198;
		do
		{
			while (--j);
		} while (--i);
		time--;
	}
	
}



