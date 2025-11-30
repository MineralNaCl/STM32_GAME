#include "main.h"
#include "game.h"
#include "OLED.h"
#include "key.h"

#include "frame.h"
#include "panel.h"
#include "score.h"
#include "anime.h"
#include "sprite.h"

//---------------------------------------------------------------------------
ST_GAME Game;


//---------------------------------------------------------------------------
void GameInit(void)
{
	_Memset(&Game, 0x00, sizeof(ST_GAME));
}
//---------------------------------------------------------------------------
void GameLoop(void)
{
	switch(Game.act)
	{
		case GAME_EXEC_RESET: GameExecReset(); break;
		case GAME_EXEC_ANIME: GameExecAnime(); break;
		case GAME_EXEC_PLAY:  GameExecPlay();  break;
		case GAME_EXEC_JUDGE: GameExecJudge(); break;
		case GAME_EXEC_OVER:  GameExecOver();  break;

		default:
			_SystemError("[Game act=%x]", Game.act);
			break;
	}
}
//---------------------------------------------------------------------------
void GameExecReset(void)
{
	AnimeInit();

	PanelInit();
	ScoreInit();
	SpriteInit();

	PanelMakeCell();
	PanelMakeCell();

	GameSetAct(GAME_EXEC_ANIME);
}
//---------------------------------------------------------------------------
void GameExecAnime(void)
{
	PanelDraw();
	ScoreDraw();
	SpriteDraw();


	AnimeExec();

	if(AnimeIsEnd() == FALSE)
	{
		return;
	}

	if(ScoreIs10() == TRUE || PanelIsGameOver() == TRUE)
	{
		GameSetAct(GAME_EXEC_OVER);
	}
	else
	{
		GameSetAct(GAME_EXEC_PLAY);
	}
}
//---------------------------------------------------------------------------

void GameExecPlay(void)
{
	PanelDraw();
	ScoreDraw();
	SpriteDraw();


	u8 trg = KeyGetTrg();
	u8 cnt = KeyGetCnt();

	if(trg & KEY_U)
	{
		PanelMoveUp();
		GameSetAct(GAME_EXEC_JUDGE);
	}
	else if(trg & KEY_R)
	{
		PanelMoveRight();
		GameSetAct(GAME_EXEC_JUDGE);
	}
	else if(trg & KEY_D)
	{
		PanelMoveDown();
		GameSetAct(GAME_EXEC_JUDGE);
	}
	else if(trg & KEY_L)
	{
		PanelMoveLeft();
		GameSetAct(GAME_EXEC_JUDGE);
	}

	if(cnt & KEY_A && cnt & KEY_B)
	{
		ScoreSaveBest();
		GameSetAct(GAME_EXEC_RESET);
	}
}
//---------------------------------------------------------------------------
void GameExecJudge(void)
{
	PanelDraw();
	ScoreDraw();
	SpriteDraw();


	if(AnimeIsDispOnly() == FALSE)
	{
		PanelMakeCell();
	}

	GameSetAct(GAME_EXEC_ANIME);
}
//---------------------------------------------------------------------------
void GameExecOver(void)
{
	PanelDraw();
	ScoreDraw();
	SpriteDraw();

	OLED_ShowString(0, 48, "GAME", OLED_6X8);

	if(ScoreIs10() == TRUE)
	{
		OLED_ShowString(0, 56, "WIN!!", OLED_6X8);
	}
	else
	{
		OLED_ShowString(0, 56, "OVER", OLED_6X8);
	}

	if(KeyGetTrg() & KEY_B)
	{
		ScoreSaveBest();
		GameSetAct(GAME_EXEC_RESET);
	}
}
//---------------------------------------------------------------------------
void GameSetAct(u8 act)
{
	Game.act = act;
}
