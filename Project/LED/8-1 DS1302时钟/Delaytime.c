#include <INTRINS.H>

void Delaytime(unsigned int time)		//@11030MHz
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