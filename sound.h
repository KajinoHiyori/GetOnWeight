//=============================================================================
//
// サウンド処理 [sound.h]
// Author : Kajino Hiyori
//
//=============================================================================
#ifndef _SOUND_H_
#define _SOUND_H_

#include "main.h"

//*****************************************************************************
// サウンド一覧
//*****************************************************************************
typedef enum
{
	BGM_TITLE = 0,	// タイトル
	BGM_TUTORIAL,	// チュートリアル
	BGM_GAME,		// ゲーム
	BGM_RANKING,	// ランキング
	BGM_GAMEOVER,	// ゲームオーバー
	BGM_CLEAR,		// クリア
	SE_JUMP,		// ジャンプ
	SE_SELECT,		// 選択
	SE_ENTER,		// 決定
	SE_EAT,			// 食事
	SE_SCALING,		// 計量器
	SE_FOODDEATH,	// 腐敗物による死亡
	SE_FORKDEATH,	// フォークによる死亡
	SE_COOKIE,		// クッキー破壊
	SE_DAMAGE,		// ダメージ
	SE_HUNGER,		// 空腹
	SE_GROWUP,		// 成長
	SE_FOODAPEEAR,	// 食事出現
	SE_ALLFOOD,		// 全て食べた
	SOUND_LABEL_MAX,
} SOUND_LABEL;

//*****************************************************************************
// プロトタイプ宣言
//*****************************************************************************
HRESULT InitSound(HWND hWnd);
void UninitSound(void);
HRESULT PlaySound(SOUND_LABEL label);
void StopSound(SOUND_LABEL label);
void StopSound(void);

#endif
