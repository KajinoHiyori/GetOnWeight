//========================================================================
// 
// 2Dアクション[game.cpp]
// 
//========================================================================
#include "game.h"
#include "fade.h"
#include "player.h"
#include "input.h"
#include "item.h"
#include "pause.h"
#include "score.h"
#include "timer.h"
#include "bg.h"
#include "effect.h"
#include "particle.h"
#include "life.h"
#include "stock.h"
#include "uiboard.h"
#include "sound.h"
#include "result.h"

// マクロ定義
#define VIBRATION_POWER	(500)	// バイブレーションの強度
#define VIBRATION_TIME	(10)	// バイブレーションの継続時間

// グローバル変数
GAMESTATE g_gameState = GAMESTATE_NONE;	// ゲームの状態
int g_nCounterGameState = RESET_DATA;	// 状態管理カウンター
bool g_bPause = false;	// ポーズ状態のon/offを切り替え
bool g_bDisp = true;	// ポーズの表示を切り替え	

//========================================================================
// ゲーム画面の初期化処理
//========================================================================
void InitGame(void)
{
	StopVibration();
	StopSound();

	// エフェクトの初期化処理
	InitEffect();

	// パーティクルの初期化処理
	InitParticle();

	// 背景の初期化処理
	InitBG();

	// 体力の初期化処理
	InitLife();

	// タイマーの初期化処理
	InitTimer();

	// スコアの初期化
	InitScore();

	// ストックの初期化処理
	InitStock();

	// UIエリアの初期化処理
	InitUIBoard();

	// ポーズの初期化
	InitPause();

	// アイテムの初期化
	InitItem();

	// ブロックの初期化
	InitBlock();

	// プレイヤーの初期化処理
	InitPlayer();

	// ステージのセット
	SetStageBlock();

	g_gameState = GAMESTATE_NORMAL;	// 通常状態に設定
	g_nCounterGameState = RESET_DATA;

	g_bPause = false;	// ポーズ状態の解除
	g_bDisp = true;		// ポーズ状態の表示

	// BGMの再生
	PlaySound(BGM_GAME);

	// バイブレーションの停止
	StopVibration();
}
	
//========================================================================
// ゲーム画面の終了処理
//========================================================================
void UninitGame(void)
{
	// エフェクトの終了処理
	UninitEffect();

	// パーティクルの終了処理
	UninitParticle();

	// 背景の終了処理
	UninitBG();

	// 体力の終了処理
	UninitLife();

	// タイマーの終了処理
	UninitTimer();

	// スコアの終了処理
	UninitScore();

	// ストックの終了処理
	UninitStock();

	// UIエリアの終了処理
	UninitUIBoard();

	// ポーズの終了処理
	UninitPause();

	// プレイヤーの終了処理
	UninitPlayer();

	// ブロックの終了処理
	UninitBlock();

	// アイテムの終了処理
	UninitItem();
	
	// バイブレーションの停止
	StopVibration();
}

//========================================================================
// ゲーム画面の更新処理
//========================================================================
void UpdateGame(void)
{
	Player* pPlayer = GetPlayer();
	FADE fade = GetFade();
	TIMER timer = GetTimer();

	g_nCounterGameState--;

	// ポーズ機能
	if ((GetKeyboardTrigger(DIK_P) == true || GetJoypadTrigger(JOYKEY_START) == true) && g_gameState != GAMESTATE_END)
	{
		SetVibration(VIBRATION_POWER, VIBRATION_POWER, VIBRATION_TIME);
		g_bPause = g_bPause ? false : true;
		PlaySound(SE_ENTER);
	}
	// ポーズの表示非表示
	if (g_bPause == true && GetKeyboardTrigger(DIK_F4) == true)
	{
		g_bDisp = g_bDisp ? false : true;
	}

	// 各種更新処理
	if (g_bPause == true)
	{
		// ポーズの更新処理
		UpdatePause();
	}
	else if (g_bPause == false)
	{
		// エフェクトの更新処理
		UpdateEffect();

		// パーティクルの更新処理
		UpdateParticle();

		// 体力の更新処理
		UpdateLife();

		// タイマーの更新処理
		UpdateTimer();

		 // ストックの更新処理
		UpdateStock();

		// UIエリアの更新処理
		UpdateUIBoard();

		// 背景の更新処理
		UpdateBG();

		// スコアの更新処理
		UpdateScore();

		// アイテムの更新処理
		UpdateItem();

		// ブロックの更新処理
		UpdateBlock();

		// プレイヤーの更新処理
		UpdatePlayer();

		// デバッグ用
#ifdef _DEBUG
		if (GetKeyboardTrigger(DIK_RETURN) == true)
		{
			SetGameState(GAMESTATE_END, FADE_INTERVAL);
		}
#endif
		if (g_gameState != GAMESTATE_END && fade == FADE_NONE)
		{
			// ゲーム終了条件
			if (pPlayer->state == PLAYERSTATE_DEATH || timer == TIMER_STOP)
			{
				AddScore(pPlayer->nStock * STOCK_BONUS + pPlayer->nLife * LIFE_BONUS);
				SetGameState(GAMESTATE_END, FADE_INTERVAL);
				SetResultType(RESULTTYPE_GAMEOVER);
			}
		}
		
	}

	// ゲーム終了条件
	if (g_gameState == GAMESTATE_END && g_nCounterGameState == RESET_DATA)
	{
		SetFade(MODE_RESULT);
	}
}

//========================================================================
// ゲーム画面の描画処理
//========================================================================
void DrawGame(void)
{		
	// 背景の描画処理
	DrawBG();

	// アイテムの描画処理
	DrawItem();

	// ブロックの描画処理
	DrawBlock();

	// パーティクルの描画処理
	DrawParticle();

	// エフェクトの描画処理
	DrawEffect();

	// プレイヤーの描画処理
	DrawPlayer();

	// UIエリアの描画処理
	DrawUIBoard();

	// スコアの描画処理
	DrawScore();

	// 体力の描画処理
	DrawLife();

	// タイマーの描画処理
	DrawTimer();

	// ストックの描画処理
	DrawStock();

	// ポーズの描画処理
	if (g_bPause == true && g_bDisp == true)
	{
		DrawPause();
	}

}

//========================================================================
// ポーズ状態の変更
//========================================================================
void SetEnablePause(bool bPause)
{
	g_bPause = bPause;
}

//========================================================================
// ゲーム状態の設定
//========================================================================
void SetGameState(GAMESTATE state, int nCounter)
{
	g_gameState = state;
	g_nCounterGameState = nCounter;
}

//========================================================================
// ゲーム状態の取得
//========================================================================
GAMESTATE GetGameState(void)
{
	return g_gameState;
}