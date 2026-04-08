#include <REGX52.H>
#include <INTRINS.H>
void main()
{
	void Delaytime(int);
	while(1)
	{
		if(P3_1==0)
		{
			Delaytime(20);
		  while(P3_1==0)
				P2=0;
			Delaytime(20);
				P2=0xFF;
		}
		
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