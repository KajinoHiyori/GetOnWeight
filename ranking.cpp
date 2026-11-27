//========================================================================
// 
// 2Dアクション[ranking.cpp]
//
//========================================================================
#include "main.h"
#include "ranking.h"
#include "ranking_num.h"
#include "ranking_txt.h"
#include "input.h"
#include "fade.h"
#include "sound.h"

// マクロ定義
#define SET_TITLE	(240)	// タイトル画面に遷移

// グローバル変数
int g_changeTitle;	// タイトル画面に遷移

//========================================================================
// ランキングの初期化処理
//========================================================================
void InitRanking(void)
{
	StopVibration();
	StopSound();

	// ランキングの初期化
	InitRankingNum();

	// ランキングのテキストの初期化
	InitRankingTxt();

	PlaySound(BGM_RANKING);

	// カウンターを初期化
	g_changeTitle = RESET_DATA;
}

//========================================================================
// ランキングの終了処理
//========================================================================
void UninitRanking(void)
{
	// BGMの停止
	StopSound();

	// ランキングの終了処理
	UnInitRankingNum();

	// ランキングのテキストの終了処理
	UninitRankingTxt();
}

//========================================================================
// ランキングの更新処理
//========================================================================
void UpdateRanking(void)
{
	FADE fade = GetFade();

	if (fade == FADE_NONE)
	{
		g_changeTitle++;		// タイトル画面に遷移するまでの間隔を計測
		if (g_changeTitle >= SET_TITLE)
		{// モード設定
			SetFade(MODE_TITLE);
		}
		if (GetKeyboardTrigger(DIK_RETURN) == true || GetJoypadTrigger(JOYKEY_START) == true || GetJoypadTrigger(JOYKEY_A) == true)
		{ // Enterキーが押された場合
			// モード設定
			SetFade(MODE_TITLE);
			SetVibration(10000, 100000, 10);

		}
	}

	// ランキングの更新処理
	UpdateRankingNum();

	// ランキングのテキストの更新処理
	UpdateRankingTxt();
}

//========================================================================
// ランキングの描画処理
//========================================================================
void DrawRanking(void)
{
	// ランキングのテキストの描画処理
	DrawRankingTxt();

	// ランキングの描画処理
	DrawRankingNum();
}
