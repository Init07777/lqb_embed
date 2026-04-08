#include <REGX52.H>
#include <INTRINS.H>

int shuzi[]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};
void Nixie(int,int);
void Delaytime(int);
void main()
{
	while(1)
	{
		Nixie(1,5);
		Nixie(2,2);
		Nixie(3,0);
		Nixie(4,1);
		Nixie(5,3);
		Nixie(6,1);
		Nixie(7,4);
	}
}

void Nixie(int position,int number)
{
	switch(position)
	{
		case 1:P2_4=1;P2_3=1;P2_2=1;break; //led8是第一个灯
		case 2:P2_4=1;P2_3=1;P2_2=0;break;
		case 3:P2_4=1;P2_3=0;P2_2=1;break;
		case 4:P2_4=1;P2_3=0;P2_2=0;break;
		case 5:P2_4=0;P2_3=1;P2_2=1;break;
		case 6:P2_4=0;P2_3=1;P2_2=0;break;
		case 7:P2_4=0;P2_3=0;P2_2=1;break;
		case 8:P2_4=0;P2_3=0;P2_2=0;break;
	}
	P0=shuzi[number];
	Delaytime(1);
	P0=0;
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