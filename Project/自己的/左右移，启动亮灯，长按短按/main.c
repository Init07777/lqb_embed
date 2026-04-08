#include <REGX52.H>
#include <INTRINS.H>

void main()
{
	unsigned int num=0;
	void Delaytime(int);
	
	while(1)
	{
		if(P3_1==0)  
		{
			Delaytime(100);
			if(P3_1==0)  //³¤°´
			{
				while(P3_1==0)   
				{
					if(num==7)   //left shift
						{num=0;}
					else 
						{num++;}
					P2=~(0x01<<num);  
					Delaytime(200);
				}
			}
			else
			{
				if(num==7) 
					{num=0;}
				else 			
					{num++;}					
				P2=~(0x01<<num);		
			}
		}
		if(P3_0==0)
		{
			Delaytime(100);
			if(P3_0==0)
				{
					while(P3_0==0)
						{
							if(num==0)
								num=7;
							else
								num--;
							P2=~(0x01<<num);
							Delaytime(200);
						}
				}
			else
				{
					if(num==0)
						num=7;
					else
						num--;
					P2=~(0x01<<num);
				}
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