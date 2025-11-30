#include <stdlib.h>
#include "rnd.h"


u32 Rnd32(void)
{
	return rand();
}
//---------------------------------------------------------------------------
u32 Rnd(u32 num)
{
	s32 ret = Rnd32() % num;

	if(ret < 0)
	{
		ret *= -1;
	}

	return ret;
}
