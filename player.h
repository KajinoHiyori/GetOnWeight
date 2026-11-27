//==========================================
// 
// 2Dアクションゲーム[player.h]
// 
//==========================================
#ifndef _PLAYER_H_
#define	_PLAYER_H_

#include "block.h"

// マクロ定義
#define PLAYER_LIFE		(4)		// プレイヤーの体力
#define PLAYER_STOCK	(3)		// プレイヤーのストック
#define GRAVITY			(0.5f)	// 重力
#define DAMAGE_TIME		(60)	// ダメージを受ける時間
#define HEAVY_KCAL		(3000)	// 成長に必要なカロリー量

// プレイヤーの状態
typedef enum
{
	PLAYERSTATE_NORMAL = RESET_DATA,	// 通常状態
	PLAYERSTATE_DAMEGE,					// ダメージ状態
	PLAYERSTATE_EXPLOSION,				// 爆発
	PLAYERSTATE_DIS,					// 収縮
	PLAYERSTATE_TEMPORARY,				// 一時死亡
	PLAYERSTATE_APPEAR,					// 出現
	PLAYERSTATE_DEATH,					// 死亡状態
	PLAYERSTATE_GOAL,					// ゴール
	PLAYERSTATE_MAX
}PLAYERSTATE;

// プレイヤーのサイズ変更
typedef enum
{
	PLAYERSIZE_NONE = RESET_DATA,	// サイズ変更なし
	PLAYERSIZE_ADD,					// 肥大
	PLAYERSIZE_DIS,					// 減少
	PLAYERSIZE_MAX
}PLAYERSIZE;

// プレイヤーのモード
typedef enum
{
	PLAYERMODE_NORMAL = RESET_DATA,	// 通常状態
	PLAYERMODE_HEAVY,				// 成長状態
	PLAYERMODE_MAX
}PLAYERMODE;

// プレイヤー構造体
typedef struct
{
	D3DXVECTOR3 pos;		// 現在の位置
	D3DXVECTOR3 posOld;		// 前回の位置
	D3DXVECTOR3 move;		// 移動量
	D3DXVECTOR3 rot;		// 向き
	D3DXCOLOR col;			// 色
	PLAYERSTATE state;		// 状態
	PLAYERSIZE size;		// 大きさ
	PLAYERMODE mode;		// モード
	int nLife;				// 体力
	int nStock;				// 残基
	int nCounterAnim;		// アニメーションカウンター
	int nPatternAnim;		// パターンナンバー
	int nCounterState;		// 状態異常カウンター
	float fDirection;		// 移動方向
	float fHeight;			// 縦幅
	float fWidth;			// 横幅
	bool bJump1;			// ジャンプ状態のフラグ1
	bool bJump2;			// ジャンプ状態のフラグ2
	Block* pBlock;			// 現在乗っているブロックの情報
	int kcal;				// キロカロリー(成長に必要)
	int nCounterSlim;		// 一定時間経過すると痩せる
	bool bDisp;				// 表示されているか否か
}Player;

// プロトタイプ宣言
void InitPlayer(void);
void UninitPlayer(void);
void UpdatePlayer(void);
void DrawPlayer(void);
Player* GetPlayer(void);

#endif
