//==========================================
// 
// 2Dアクション[item.h]
// 
//==========================================
#ifndef _ITEM_H_
#define	_ITEM_H_

// マクロ定義
#define ITEM_HEIGHT		(20.0f)				// アイテムの高さ
#define ITEM_WIDTH		(ITEM_HEIGHT / 2)	// アイテムの横幅
#define MAX_ITEM		(128)				// アイテムの最大数
#define GOAL_SCORE			(10000)					// ゴール時のスコア
#define STOCK_BONUS			(1000)					// ボーナス(stock*STOCK_BONUS)
#define LIFE_BONUS			(500)					// ボーナス(life*LIFE_BONUS)
#define TIME_BONUS			(100)					// タイムボーナス(Time*TIME_BONUS)

// アイテムの種類
typedef enum
{
	ITEMTYPE_PIZZA = 0,		// ピザ
	ITEMTYPE_RAMEN,			// ラーメン
	ITEMTYPE_CURRY,			// カレー
	ITEMTYPE_SANDWICH,		// サンドイッチ
	ITEMTYPE_OMLETRICE,		// オムライス
	ITEMTYPE_MEAT,			// 肉
	ITEMTYPE_CARROT,		// 人参
	ITEMTYPE_TOMATO,		// トマト
	ITEMTYPE_GOAL,			// ゴール
	ITEMTYPE_MAX
}ITEMTYPE;

// アイテムの状態
typedef enum
{
	ITEMSTATE_NORMAL = 0,	// 通常状態
	ITEMSTATE_SPOIL,		// 腐敗状態
	ITEMSTATE_MAX
}ITEMSTATE;

// アイテム構造体の定義
typedef struct
{
	D3DXVECTOR3	pos;	// 位置
	ITEMTYPE type;		// アイテムの種類
	ITEMSTATE state;	// 状態
	float fWidth;		// 幅
	float fHeight;		// 高さ
	int nCounterAnim;	// アニメーションカウンター
	int nPatternAnim;	// パターンナンバー
	bool bUse;			// 使用しているかどうか
}Item;

// プロトタイプ宣言
void InitItem(void);
void UninitItem(void);
void UpdateItem(void);
void DrawItem(void);
void SetItem(D3DXVECTOR3 pos, ITEMTYPE type, ITEMSTATE state, float fsize);
void SetCarrot(void);
void SetTomato(void);
void SetSpoilTomato(void);
void SetStageItem(void);
void CollisionPlayer(Item * pItem);
Item* GetItem(void);
#endif
