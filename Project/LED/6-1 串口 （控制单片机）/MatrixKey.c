#include <REGX52.H>
#include "Delaytime.h"

unsigned char MatrixKey()
{
	unsigned char col,row,key=0;   
	for(col = 0; col <= 3; col++)  
	{
		P1 = 0xFF;
		P1 = ~(1 << (3 - col));
		for(row = 0; row <=3; row++)
		{
			if(!((1 << (3-row)) & (P1 >> 4)))
			{
				Delaytime(20);
				
				while(!((1 << (3-row)) & (P1 >> 4)));
					
				Delaytime(20);
				key = row * 4 + col + 1;
				return key;  
			}
		}
	}
	return key;  
	/* when you relese the button, 
	the function will return 0 or the button-number*/
}

	

