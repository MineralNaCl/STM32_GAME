#ifndef KEY_H
#define KEY_H
#ifdef __cplusplus
extern "C" {
#endif


#include "common.h"

//---------------------------------------------------------------------------
#define KEY_REPEAT_CNT			10
#define _BV(bit) (1 << (bit))
	
//---------------------------------------------------------------------------

enum {
	KEY_U = _BV(7),
	KEY_R = _BV(6),
	KEY_L = _BV(5),
	KEY_D = _BV(4),
	KEY_A = _BV(3),
	KEY_B = _BV(2),

	DPAD  = (KEY_U | KEY_D | KEY_L | KEY_R),
};

//---------------------------------------------------------------------------
typedef struct {
	u8 cnt;
	u8 trg;
	u8 off;
	u8 rep;
	s8 repCnt;

} ST_KEY;

//---------------------------------------------------------------------------
void KeyInit(void);
void KeyLoop(void);

u8   KeyGetCnt(void);
u8   KeyGetTrg(void);
u8   KeyGetOff(void);
u8   KeyGetRep(void);


#ifdef __cplusplus
}
#endif
#endif
