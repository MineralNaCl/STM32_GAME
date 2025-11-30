#include "main.h"
#include "key.h"

//---------------------------------------------------------------------------
ST_KEY Key;


//---------------------------------------------------------------------------
void KeyInit(void)
{
	_Memset(&Key, 0x00, sizeof(ST_KEY));


}
//---------------------------------------------------------------------------
void KeyLoop(void)
{
	u8 cnt=0;

	if(HAL_GPIO_ReadPin(left_key_GPIO_Port, left_key_Pin)==0){
		cnt |= KEY_L;  
	} 
	if(HAL_GPIO_ReadPin(right_key_GPIO_Port, right_key_Pin)==0)
	{
		cnt |= KEY_R;  
	}		
	if(HAL_GPIO_ReadPin(up_key_GPIO_Port, up_key_Pin)==0)
	{ 
		cnt |= KEY_U;  
	}
	if(HAL_GPIO_ReadPin(down_key_GPIO_Port, down_key_Pin)==0)
	{
		cnt |= KEY_D;  
	}		
	if(HAL_GPIO_ReadPin(f1_key_GPIO_Port, f1_key_Pin)==0)
	{
		cnt |= KEY_A;  
	}		
	if(HAL_GPIO_ReadPin(f2_key_GPIO_Port, f2_key_Pin)==0)
	{
		cnt |= KEY_B;  
	}	
	
	

	Key.trg = (Key.trg ^ cnt) & ~Key.cnt;
	Key.off = ~cnt & Key.cnt;
	Key.cnt = cnt;


	if(Key.trg & DPAD || Key.repCnt == 0)
	{
		Key.rep = Key.cnt;
		Key.repCnt = KEY_REPEAT_CNT;
	}
	else
	{
		Key.rep = 0;
	}

	if(Key.cnt & DPAD)
	{
		if(Key.repCnt != 0) Key.repCnt--;
	}
	else
	{
		Key.repCnt = 0;
	}
}

u8 KeyGetCnt(void)
{
	return Key.cnt;
}

u8 KeyGetTrg(void)
{
	return Key.trg;
}

u8 KeyGetOff(void)
{
	return Key.off;
}

u8 KeyGetRep(void)
{
	return Key.rep;
}
