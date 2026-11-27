//========================================================================
// 
// 2Dアクション[item.cpp]
// 
//========================================================================
#include "main.h"
#include "color.h"
#include "item.h"
#include "player.h"
#include "score.h"
#include "input.h"
#include "game.h"
#include "particle.h"
#include "timer.h"
#include "sound.h"
#include "result.h"

// マクロ定義
#define ITEM_SIZE		(20.0f)				// アイテム設置の大きさ
#define ITEM_SIZEHALF	(ITEM_SIZE / 2)		// アイテム設置の大きさ(半分)
#define	NUM_ITEM		(ITEMTYPE_MAX)		// アイテムの種類
#define ANIM_WIDTH		(0.25f)				// テクスチャの読み込み範囲
#define ANIM_NUM		(4)					// アニメーション数
#define ANIM_INTERVAL	(15)				// アニメーション切り替え間隔
#define ITEM_PARTICLE	(120)				// パーティクル継続時間
#define ITEM_SIZE2		(ITEM_SIZE * 2)		// アイテムの大きさ(2倍)
#define ITEM_SIZE3		(ITEM_SIZE * 3)		// アイテムの大きさ(3倍)
#define ITEM_SIZE4		(ITEM_SIZE * 4)		// アイテムの大きさ(4倍)
#define GOAL_PARTICLE	(60)				// ゴールパーティクルの寿命
#define PIZZA_KCAL			(2500)					// ピザスコア
#define RAMEN_KCAL			(4000)					// ラーメンスコア
#define CURRY_KCAL			(2000)					// カレースコア
#define SANDWICH_KCAL		(500)					// サンドイッチスコア
#define OMLETRICE_KCAL		(1000)					// オムライススコア
#define MEAT_KCAL			(1500)					// 肉スコア
#define CARROT_KCAL			(10)					// 人参スコア
#define TOMATO_KCAL			(5)						// トマトスコア
#define FOOD_DAMAGE			(1)						// ダメージ
#define DIS_SCORE			(500)					// スコアの減算
#define BONUS_SCORE			(10000000)				// 全て食べた時のボーナススコア

// アイテム情報
typedef struct
{
	D3DXVECTOR3	pos;	// 位置
	ITEMTYPE type;		// アイテムの種類
	ITEMSTATE state;	// 状態
	float fSize;		// サイズ
}ItemInfo;

typedef enum
{
	PHASE_1 = 0,	// フェーズ1
	PHASE_2 = 350,	// フェーズ2
	PHASE_3 = 700,	// フェーズ3
	PHASE_4 = 1200,	// フェーズ4
	PHASE_5 = 1500,	// フェーズ5
	PHASE_6 = 1750,	// フェーズ6
	PHASE_7 = 2000,	// フェーズ7
}PHASE;

// アイテム情報の設定[phase1]
ItemInfo g_aPhase1Info[] =
{
	// ゴール
	{D3DXVECTOR3(ITEM_SIZE * 32,					ITEM_SIZE * 35,	0.0f),	ITEMTYPE_GOAL,		ITEMSTATE_NORMAL,	ITEM_SIZE4},

	// 人参
	{D3DXVECTOR3(ITEM_SIZE * 29 + ITEM_SIZEHALF,	ITEM_SIZE * 13,	0.0f),	ITEMTYPE_CARROT,	ITEMSTATE_NORMAL,	ITEM_SIZE3},
	{D3DXVECTOR3(ITEM_SIZE * 34 + ITEM_SIZEHALF,	ITEM_SIZE * 13,	0.0f),	ITEMTYPE_CARROT,	ITEMSTATE_NORMAL,	ITEM_SIZE3},

	// トマト
	{D3DXVECTOR3(ITEM_SIZE * 2 + ITEM_SIZEHALF,		ITEM_SIZE * 19,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_NORMAL,	ITEM_SIZE},
	{D3DXVECTOR3(ITEM_SIZE * 7 + ITEM_SIZEHALF,		ITEM_SIZE * 19,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_NORMAL,	ITEM_SIZE},
	{D3DXVECTOR3(ITEM_SIZE * 56 + ITEM_SIZEHALF,	ITEM_SIZE * 19,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_NORMAL,	ITEM_SIZE},
	{D3DXVECTOR3(ITEM_SIZE * 61 + ITEM_SIZEHALF,	ITEM_SIZE * 19,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_NORMAL,	ITEM_SIZE},

	// 腐敗トマト
	{D3DXVECTOR3(ITEM_SIZE * 5 + ITEM_SIZEHALF,		ITEM_SIZE * 6,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_SPOIL,	ITEM_SIZE},
	{D3DXVECTOR3(ITEM_SIZE * 58 + ITEM_SIZEHALF,	ITEM_SIZE * 6,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_SPOIL,	ITEM_SIZE},
	{D3DXVECTOR3(ITEM_SIZE * 6 + ITEM_SIZEHALF,		ITEM_SIZE * 26,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_SPOIL,	ITEM_SIZE},
	{D3DXVECTOR3(ITEM_SIZE * 7 + ITEM_SIZEHALF,		ITEM_SIZE * 26,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_SPOIL,	ITEM_SIZE},
	{D3DXVECTOR3(ITEM_SIZE * 56 + ITEM_SIZEHALF,	ITEM_SIZE * 26,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_SPOIL,	ITEM_SIZE},
	{D3DXVECTOR3(ITEM_SIZE * 57 + ITEM_SIZEHALF,	ITEM_SIZE * 26,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_SPOIL,	ITEM_SIZE},

	// カレー
	{D3DXVECTOR3(ITEM_SIZE * 4,						ITEM_SIZE * 34,	0.0f),	ITEMTYPE_CURRY,		ITEMSTATE_NORMAL,	ITEM_SIZE2},
	{D3DXVECTOR3(ITEM_SIZE * 60,					ITEM_SIZE * 34,	0.0f),	ITEMTYPE_CURRY,		ITEMSTATE_NORMAL,	ITEM_SIZE2},

	// ラーメン
	{D3DXVECTOR3(ITEM_SIZE * 19,					ITEM_SIZE * 35,	0.0f),	ITEMTYPE_RAMEN,		ITEMSTATE_NORMAL,	ITEM_SIZE2},
	{D3DXVECTOR3(ITEM_SIZE * 45,					ITEM_SIZE * 35,	0.0f),	ITEMTYPE_RAMEN,		ITEMSTATE_NORMAL,	ITEM_SIZE2},

	// オムライス
	{D3DXVECTOR3(ITEM_SIZE * 16,					ITEM_SIZE * 35,	0.0f),	ITEMTYPE_OMLETRICE,	ITEMSTATE_NORMAL,	ITEM_SIZE2},
	{D3DXVECTOR3(ITEM_SIZE * 48,					ITEM_SIZE * 35,	0.0f),	ITEMTYPE_OMLETRICE,	ITEMSTATE_NORMAL,	ITEM_SIZE2},

	// 腐敗肉
	{D3DXVECTOR3(ITEM_SIZE * 26,					ITEM_SIZE * 35,	0.0f),	ITEMTYPE_MEAT,		ITEMSTATE_SPOIL,	ITEM_SIZE2},
	{D3DXVECTOR3(ITEM_SIZE * 38,					ITEM_SIZE * 35,	0.0f),	ITEMTYPE_MEAT,		ITEMSTATE_SPOIL,	ITEM_SIZE2},
};

// アイテム情報の設定[phase2]
ItemInfo g_aPhase2Info[] =
{
	// ピザ
	{D3DXVECTOR3(ITEM_SIZE * 17 + ITEM_SIZEHALF,	ITEM_SIZE * 31,	0.0f),	ITEMTYPE_PIZZA,		ITEMSTATE_NORMAL,	ITEM_SIZE3},
	{D3DXVECTOR3(ITEM_SIZE * 46 + ITEM_SIZEHALF,	ITEM_SIZE * 31,	0.0f),	ITEMTYPE_PIZZA,		ITEMSTATE_NORMAL,	ITEM_SIZE3},
};

// アイテム情報の設定[phase3]
ItemInfo g_aPhase3Info[] =
{
	// カレー
	{D3DXVECTOR3(ITEM_SIZE * 32,					ITEM_SIZE * 25,	0.0f),	ITEMTYPE_CURRY,		ITEMSTATE_NORMAL,	ITEM_SIZE2},

	// 肉
	{D3DXVECTOR3(ITEM_SIZE * 28,					ITEM_SIZE * 25,	0.0f),	ITEMTYPE_MEAT,		ITEMSTATE_NORMAL,	ITEM_SIZE2},
	{D3DXVECTOR3(ITEM_SIZE * 36,					ITEM_SIZE * 25,	0.0f),	ITEMTYPE_MEAT,		ITEMSTATE_NORMAL,	ITEM_SIZE2},

	// サンドイッチ
	{D3DXVECTOR3(ITEM_SIZE * 7,						ITEM_SIZE * 25,	0.0f),	ITEMTYPE_SANDWICH,	ITEMSTATE_NORMAL,	ITEM_SIZE2},
	{D3DXVECTOR3(ITEM_SIZE * 57,					ITEM_SIZE * 25,	0.0f),	ITEMTYPE_SANDWICH,	ITEMSTATE_NORMAL,	ITEM_SIZE2},

	// ラーメン
	{D3DXVECTOR3(ITEM_SIZE * 4 + ITEM_SIZEHALF,		ITEM_SIZE * 25,	0.0f),	ITEMTYPE_RAMEN,		ITEMSTATE_NORMAL,	ITEM_SIZE3},
	{D3DXVECTOR3(ITEM_SIZE * 59 + ITEM_SIZEHALF,	ITEM_SIZE * 25,	0.0f),	ITEMTYPE_RAMEN,		ITEMSTATE_NORMAL,	ITEM_SIZE3},

	// 腐敗トマト
	{D3DXVECTOR3(ITEM_SIZE * 2 + ITEM_SIZEHALF,		ITEM_SIZE * 25,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_SPOIL,	ITEM_SIZE},
	{D3DXVECTOR3(ITEM_SIZE * 61 + ITEM_SIZEHALF,	ITEM_SIZE * 25,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_SPOIL,	ITEM_SIZE},
};

// アイテム情報の設定[phase4]
ItemInfo g_aPhase4Info[] =
{
	// ラーメン
	{D3DXVECTOR3(ITEM_SIZE * 5,						ITEM_SIZE * 19,	0.0f),	ITEMTYPE_RAMEN,		ITEMSTATE_NORMAL,	ITEM_SIZE4},
	{D3DXVECTOR3(ITEM_SIZE * 59,					ITEM_SIZE * 19,	0.0f),	ITEMTYPE_RAMEN,		ITEMSTATE_NORMAL,	ITEM_SIZE4},

	// オムライス
	{D3DXVECTOR3(ITEM_SIZE * 14,					ITEM_SIZE * 19,	0.0f),	ITEMTYPE_OMLETRICE,		ITEMSTATE_NORMAL,	ITEM_SIZE2},
	{D3DXVECTOR3(ITEM_SIZE * 50,					ITEM_SIZE * 19,	0.0f),	ITEMTYPE_OMLETRICE,		ITEMSTATE_NORMAL,	ITEM_SIZE2},

	// 腐敗トマト
	{D3DXVECTOR3(ITEM_SIZE * 17 + ITEM_SIZEHALF,	ITEM_SIZE * 14,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_SPOIL,	ITEM_SIZE},
	{D3DXVECTOR3(ITEM_SIZE * 46 + ITEM_SIZEHALF,	ITEM_SIZE * 14,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_SPOIL,	ITEM_SIZE},
};

// アイテム情報の設定[phase5]
ItemInfo g_aPhase5Info[] =
{
	// カレー
	{D3DXVECTOR3(ITEM_SIZE * 11,	ITEM_SIZE * 25,	0.0f),	ITEMTYPE_CURRY,	ITEMSTATE_NORMAL,	ITEM_SIZE2},
	{D3DXVECTOR3(ITEM_SIZE * 53,	ITEM_SIZE * 25,	0.0f),	ITEMTYPE_CURRY,	ITEMSTATE_NORMAL,	ITEM_SIZE2},

	// オムライス
	{D3DXVECTOR3(ITEM_SIZE * 15,	ITEM_SIZE * 25,	0.0f),	ITEMTYPE_OMLETRICE,	ITEMSTATE_NORMAL,	ITEM_SIZE2},
	{D3DXVECTOR3(ITEM_SIZE * 49,	ITEM_SIZE * 25,	0.0f),	ITEMTYPE_OMLETRICE,	ITEMSTATE_NORMAL,	ITEM_SIZE2},
};

// アイテム情報の設定[phase6]
ItemInfo g_aPhase6Info[] =
{
	// ピザ
	{D3DXVECTOR3(ITEM_SIZE * 4 + ITEM_SIZEHALF,		ITEM_SIZE * 11,	0.0f),	ITEMTYPE_PIZZA,		ITEMSTATE_NORMAL,	ITEM_SIZE3},
	{D3DXVECTOR3(ITEM_SIZE * 59 + ITEM_SIZEHALF,	ITEM_SIZE * 11,	0.0f),	ITEMTYPE_PIZZA,		ITEMSTATE_NORMAL,	ITEM_SIZE3},
	
	// オムライス
	{D3DXVECTOR3(ITEM_SIZE * 12,					ITEM_SIZE * 11,	0.0f),	ITEMTYPE_OMLETRICE,	ITEMSTATE_NORMAL,	ITEM_SIZE2},
	{D3DXVECTOR3(ITEM_SIZE * 52,					ITEM_SIZE * 11,	0.0f),	ITEMTYPE_OMLETRICE,	ITEMSTATE_NORMAL,	ITEM_SIZE2},

	// 肉
	{D3DXVECTOR3(ITEM_SIZE * 19,					ITEM_SIZE * 11,	0.0f),	ITEMTYPE_MEAT,		ITEMSTATE_NORMAL,	ITEM_SIZE2},
	{D3DXVECTOR3(ITEM_SIZE * 45,					ITEM_SIZE * 11,	0.0f),	ITEMTYPE_MEAT,		ITEMSTATE_NORMAL,	ITEM_SIZE2},
};

// アイテム情報の設定[phase7]
ItemInfo g_aPhase7Info[] =
{
	// サンドイッチ
	{D3DXVECTOR3(ITEM_SIZE * 24,	ITEM_SIZE * 19,	0.0f),	ITEMTYPE_SANDWICH,	ITEMSTATE_NORMAL,	ITEM_SIZE2},
	{D3DXVECTOR3(ITEM_SIZE * 40,	ITEM_SIZE * 19,	0.0f),	ITEMTYPE_SANDWICH,	ITEMSTATE_NORMAL,	ITEM_SIZE2},

	// ラーメン
	{D3DXVECTOR3(ITEM_SIZE * 32,	ITEM_SIZE * 9,	0.0f),	ITEMTYPE_RAMEN,		ITEMSTATE_NORMAL,	ITEM_SIZE4},
};


// 人参の配置情報
ItemInfo g_aCarrotInfo[] =
{
	{D3DXVECTOR3(ITEM_SIZE * 29 + ITEM_SIZEHALF,	ITEM_SIZE * 13,	0.0f),	ITEMTYPE_CARROT,	ITEMSTATE_NORMAL,	ITEM_SIZE3},
	{D3DXVECTOR3(ITEM_SIZE * 34 + ITEM_SIZEHALF,	ITEM_SIZE * 13,	0.0f),	ITEMTYPE_CARROT,	ITEMSTATE_NORMAL,	ITEM_SIZE3},
	{D3DXVECTOR3(ITEM_SIZE * 2 + ITEM_SIZEHALF,		ITEM_SIZE * 29,	0.0f),	ITEMTYPE_CARROT,	ITEMSTATE_NORMAL,	ITEM_SIZE3},
	{D3DXVECTOR3(ITEM_SIZE * 61 + ITEM_SIZEHALF,	ITEM_SIZE * 29,	0.0f),	ITEMTYPE_CARROT,	ITEMSTATE_NORMAL,	ITEM_SIZE3},
};

// トマトの配置情報
ItemInfo g_aTomatoInfo[] =
{
	{D3DXVECTOR3(ITEM_SIZE * 2 + ITEM_SIZEHALF,		ITEM_SIZE * 19,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_NORMAL,	ITEM_SIZE},
	{D3DXVECTOR3(ITEM_SIZE * 7 + ITEM_SIZEHALF,		ITEM_SIZE * 19,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_NORMAL,	ITEM_SIZE},
	{D3DXVECTOR3(ITEM_SIZE * 56 + ITEM_SIZEHALF,	ITEM_SIZE * 19,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_NORMAL,	ITEM_SIZE},
	{D3DXVECTOR3(ITEM_SIZE * 61 + ITEM_SIZEHALF,	ITEM_SIZE * 19,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_NORMAL,	ITEM_SIZE},
};

// 腐敗トマトの配置情報
ItemInfo g_aSpoilInfo[] =
{
	// 腐敗トマト
	{D3DXVECTOR3(ITEM_SIZE * 6 + ITEM_SIZEHALF,		ITEM_SIZE * 26,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_SPOIL,	ITEM_SIZE},
	{D3DXVECTOR3(ITEM_SIZE * 7 + ITEM_SIZEHALF,		ITEM_SIZE * 26,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_SPOIL,	ITEM_SIZE},
	{D3DXVECTOR3(ITEM_SIZE * 56 + ITEM_SIZEHALF,	ITEM_SIZE * 26,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_SPOIL,	ITEM_SIZE},
	{D3DXVECTOR3(ITEM_SIZE * 57 + ITEM_SIZEHALF,	ITEM_SIZE * 26,	0.0f),	ITEMTYPE_TOMATO,	ITEMSTATE_SPOIL,	ITEM_SIZE},

};

// テクスチャの読み込み
const char* c_apFilenameItem[NUM_ITEM] =
{
	"data\\TEXTURE\\food_000.png",	// [ITEMTYPE_PIZZA]
	"data\\TEXTURE\\food_001.png",	// [ITEMTYPE_RAMEN]
	"data\\TEXTURE\\food_002.png",	// [ITEMTYPE_CURRY]
	"data\\TEXTURE\\food_003.png",	// [ITEMTYPE_SANDWICH]
	"data\\TEXTURE\\food_004.png",	// [ITEMTYPE_OMLETRICE]
	"data\\TEXTURE\\food_005.png",	// [ITEMTYPE_MEAT]
	"data\\TEXTURE\\food_006.png",	// [ITEMTYPE_CARROT]
	"data\\TEXTURE\\food_007.png",	// [ITEMTYPE_TOMATO]
	"data\\TEXTURE\\goal_000.png"	// [ITEMTYPE_GOAL]
};

// グローバル変数
LPDIRECT3DTEXTURE9 g_apTextureItem[NUM_ITEM] = {};
LPDIRECT3DVERTEXBUFFER9 g_pVtxBuffItem = NULL;
Item g_aItem[MAX_ITEM];
int g_nCounterItem;

//========================================================================
// アイテムの初期化処理
//========================================================================
void InitItem(void)
{
	LPDIRECT3DDEVICE9 pDevice;

	// デバイスの取得
	pDevice = GetDevice();
	// テクスチャの読み込み
	for (int nCntItem = RESET_DATA; nCntItem < NUM_ITEM; nCntItem++)
	{
		D3DXCreateTextureFromFile(pDevice, c_apFilenameItem[nCntItem], &g_apTextureItem[nCntItem]);
	}

	// アイテムの情報の初期化処理
	for (int nCntItem = RESET_DATA; nCntItem < MAX_ITEM; nCntItem++)
	{
		g_aItem[nCntItem].pos = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
		g_aItem[nCntItem].type = ITEMTYPE_PIZZA;
		g_aItem[nCntItem].state = ITEMSTATE_NORMAL;
		g_aItem[nCntItem].fHeight = ITEM_HEIGHT;
		g_aItem[nCntItem].fWidth = ITEM_WIDTH;
		g_aItem[nCntItem].nCounterAnim = RESET_DATA;
		g_aItem[nCntItem].nPatternAnim = RESET_DATA;
		g_aItem[nCntItem].bUse = false;	// 使用していない状態にする
	}

	// アイテムの自動配置を管理
	g_nCounterItem = RESET_DATA;

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_2D) * 4 * MAX_ITEM,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_2D,
		D3DPOOL_MANAGED,
		&g_pVtxBuffItem,
		NULL);

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffItem->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntItem = RESET_DATA; nCntItem < MAX_ITEM; nCntItem++, pVtx += 4)
	{
		// 位置の設定
		pVtx[0].pos.x = g_aItem[nCntItem].pos.x - g_aItem[nCntItem].fWidth;
		pVtx[0].pos.y = g_aItem[nCntItem].pos.y - g_aItem[nCntItem].fHeight;
		pVtx[0].pos.z = g_aItem[nCntItem].pos.z;
		pVtx[1].pos.x = g_aItem[nCntItem].pos.x + g_aItem[nCntItem].fWidth;
		pVtx[1].pos.y = g_aItem[nCntItem].pos.y - g_aItem[nCntItem].fHeight;
		pVtx[1].pos.z = g_aItem[nCntItem].pos.z;
		pVtx[2].pos.x = g_aItem[nCntItem].pos.x - g_aItem[nCntItem].fWidth;
		pVtx[2].pos.y = g_aItem[nCntItem].pos.y;
		pVtx[2].pos.z = g_aItem[nCntItem].pos.z;
		pVtx[3].pos.x = g_aItem[nCntItem].pos.x + g_aItem[nCntItem].fWidth;
		pVtx[3].pos.y = g_aItem[nCntItem].pos.y;
		pVtx[3].pos.z = g_aItem[nCntItem].pos.z;

		// rhwの設定
		pVtx[0].rhw = 1.0f;
		pVtx[1].rhw = 1.0f;
		pVtx[2].rhw = 1.0f;
		pVtx[3].rhw = 1.0f;

		// 色の設定
		pVtx[0].col = COLOR_WHITE;
		pVtx[1].col = COLOR_WHITE;
		pVtx[2].col = COLOR_WHITE;
		pVtx[3].col = COLOR_WHITE;

		// テクスチャ座標の設定
		pVtx[0].tex = D3DXVECTOR2(0.0f, 0.0f);
		pVtx[1].tex = D3DXVECTOR2(ANIM_WIDTH, 0.0f);
		pVtx[2].tex = D3DXVECTOR2(0.0f, 1.0f);
		pVtx[3].tex = D3DXVECTOR2(ANIM_WIDTH, 1.0f);
	}
	// 頂点バッファをアンロック
	g_pVtxBuffItem->Unlock();

}

//========================================================================
// アイテムの終了処理
//========================================================================
void UninitItem(void)
{
	for (int nCntItem = RESET_DATA; nCntItem < NUM_ITEM; nCntItem++)
	{
		// テクスチャの破棄
		if (g_apTextureItem[nCntItem] != NULL)
		{
			g_apTextureItem[nCntItem]->Release();
			g_apTextureItem[nCntItem] = NULL;
		}
	}

	// 頂点バッファの破棄
	if (g_pVtxBuffItem != NULL)
	{
		g_pVtxBuffItem->Release();
		g_pVtxBuffItem = NULL;
	}
}

//========================================================================
// アイテムの更新処理
//========================================================================
void UpdateItem(void)
{
	Player* pPlayer = GetPlayer();		// プレイヤー情報の取得
	int nCntFood = RESET_DATA;			// 全ての食品数をカウント
	int nCntSpoilTomato = RESET_DATA;	// 腐ったトマトのカウント

	 // アイテムの配置
	SetStageItem();

	// 頂点座標の更新
	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffItem->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntItem = RESET_DATA; nCntItem < MAX_ITEM; nCntItem++)
	{
		if (g_aItem[nCntItem].bUse == true)
		{
			if (pPlayer->state == PLAYERSTATE_NORMAL)
			{
				// プレイヤーとの当たり判定
				CollisionPlayer(&g_aItem[nCntItem]);
			}
			
			// 詰み防止
			if (g_aItem[nCntItem].state != ITEMSTATE_SPOIL && g_aItem[nCntItem].type != ITEMTYPE_GOAL)
			{
				nCntFood++;	// 食品の総数をカウント
			}

			else if (g_aItem[nCntItem].state == ITEMSTATE_SPOIL && g_aItem[nCntItem].type == ITEMTYPE_TOMATO)
			{
				nCntSpoilTomato++;	// 腐ったトマトをカウント
			}

			// アニメーションの切り替え
 			g_aItem[nCntItem].nCounterAnim++;
			if (g_aItem[nCntItem].nCounterAnim % ANIM_INTERVAL == RESET_DATA)
			{
				g_aItem[nCntItem].nPatternAnim++;
				g_aItem[nCntItem].nCounterAnim = RESET_DATA;
			}
			// テクスチャ座標の設定
			pVtx[0].tex = D3DXVECTOR2((float)g_aItem[nCntItem].nPatternAnim * ANIM_WIDTH, 0.0f);
			pVtx[1].tex = D3DXVECTOR2((float)g_aItem[nCntItem].nPatternAnim * ANIM_WIDTH + ANIM_WIDTH, 0.0f);
			pVtx[2].tex = D3DXVECTOR2((float)g_aItem[nCntItem].nPatternAnim * ANIM_WIDTH, 1.0f);
			pVtx[3].tex = D3DXVECTOR2((float)g_aItem[nCntItem].nPatternAnim * ANIM_WIDTH + ANIM_WIDTH, 1.0f);
		}
		pVtx += 4;
	}

	// 頂点バッファをアンロック
	g_pVtxBuffItem->Unlock();

	 // 食品が0になった場合、野菜を追加する
	 if (nCntFood == RESET_DATA)
	 {
		 PlaySound(SE_FOODAPEEAR);
		 PlaySound(SE_ALLFOOD);
		 AddScore(BONUS_SCORE);
		 SetCarrot();
		 SetTomato();
	 }

	 // 腐ったトマトが0になった場合、再配置する
	 if (nCntSpoilTomato == RESET_DATA)
	 {
		 PlaySound(SE_FOODAPEEAR);

		 SetSpoilTomato();
	 }

}

//========================================================================
// アイテムの描画処理
//========================================================================
void DrawItem(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, g_pVtxBuffItem, 0, sizeof(VERTEX_2D));

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_2D);

	for (int nCntItem = 0; nCntItem < MAX_ITEM; nCntItem++)
	{ // アイテムが使用されている場合
		if (g_aItem[nCntItem].bUse == true)
		{
			// テクスチャの設定
			pDevice->SetTexture(0, g_apTextureItem[g_aItem[nCntItem].type]);
			// ポリゴンの描画
			pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, nCntItem * 4, 2);
		}
	}
}

//========================================================================
// アイテムの設定処理
//========================================================================
void SetItem(D3DXVECTOR3 pos, ITEMTYPE type, ITEMSTATE state, float fsize)
{
	// 頂点座標の更新
	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffItem->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntItem = 0; nCntItem < MAX_ITEM; nCntItem++ , pVtx+=4)
	{
		if (g_aItem[nCntItem].bUse == false)
		{ // アイテムが使用されていない場合
			g_aItem[nCntItem].pos = pos;
			g_aItem[nCntItem].type = type;
			g_aItem[nCntItem].state = state;
			g_aItem[nCntItem].fHeight = fsize;
			
			// 通常状態
			if (g_aItem[nCntItem].state == ITEMSTATE_NORMAL)
			{
				switch (g_aItem[nCntItem].type)
				{
				case ITEMTYPE_PIZZA:	// ピザ
					SetParticle(PARTICLETYPE_ITEMAPPEAR, D3DXVECTOR3(g_aItem[nCntItem].pos.x, g_aItem[nCntItem].pos.y + (g_aItem[nCntItem].fHeight / 2), g_aItem[nCntItem].pos.z), COLOR_CHEESE, LIFE_EAT);		// チーズ
					SetParticle(PARTICLETYPE_ITEMAPPEAR, D3DXVECTOR3(g_aItem[nCntItem].pos.x, g_aItem[nCntItem].pos.y + (g_aItem[nCntItem].fHeight / 2), g_aItem[nCntItem].pos.z), COLOR_KETCHUP, LIFE_EAT);	// ケチャップ
					g_aItem[nCntItem].fWidth = fsize / 2;
					break;

				case ITEMTYPE_RAMEN:	// ラーメン
					SetParticle(PARTICLETYPE_ITEMAPPEAR, D3DXVECTOR3(g_aItem[nCntItem].pos.x, g_aItem[nCntItem].pos.y - (g_aItem[nCntItem].fHeight / 2), g_aItem[nCntItem].pos.z), COLOR_SOUP, LIFE_EAT);		// 塩
					SetParticle(PARTICLETYPE_ITEMAPPEAR, D3DXVECTOR3(g_aItem[nCntItem].pos.x, g_aItem[nCntItem].pos.y - (g_aItem[nCntItem].fHeight / 2), g_aItem[nCntItem].pos.z), COLOR_YOLK, LIFE_EAT);		// 煮卵の黄身
					g_aItem[nCntItem].fWidth = fsize / 2;
					break;

				case ITEMTYPE_CURRY:	// カレー
					SetParticle(PARTICLETYPE_ITEMAPPEAR, D3DXVECTOR3(g_aItem[nCntItem].pos.x, g_aItem[nCntItem].pos.y - (g_aItem[nCntItem].fHeight / 2), g_aItem[nCntItem].pos.z), COLOR_RICE, LIFE_EAT);		// 米
					SetParticle(PARTICLETYPE_ITEMAPPEAR, D3DXVECTOR3(g_aItem[nCntItem].pos.x, g_aItem[nCntItem].pos.y - (g_aItem[nCntItem].fHeight / 2), g_aItem[nCntItem].pos.z), COLOR_ROUX, LIFE_EAT);		// ルー
					g_aItem[nCntItem].fWidth = fsize / 2;
					break;

				case ITEMTYPE_SANDWICH:	// サンドイッチ
					SetParticle(PARTICLETYPE_ITEMAPPEAR, D3DXVECTOR3(g_aItem[nCntItem].pos.x, g_aItem[nCntItem].pos.y - (g_aItem[nCntItem].fHeight / 2), g_aItem[nCntItem].pos.z), COLOR_EGGSAND, LIFE_EAT);	// たまごサンド
					SetParticle(PARTICLETYPE_ITEMAPPEAR, D3DXVECTOR3(g_aItem[nCntItem].pos.x, g_aItem[nCntItem].pos.y - (g_aItem[nCntItem].fHeight / 2), g_aItem[nCntItem].pos.z), COLOR_BACONSAND, LIFE_EAT);	// ベーコンサンド
					g_aItem[nCntItem].fWidth = fsize / 2;
					break;

				case ITEMTYPE_OMLETRICE:	// オムライス
					SetParticle(PARTICLETYPE_ITEMAPPEAR, D3DXVECTOR3(g_aItem[nCntItem].pos.x, g_aItem[nCntItem].pos.y - (g_aItem[nCntItem].fHeight / 2), g_aItem[nCntItem].pos.z), COLOR_OMKETCHUP, LIFE_EAT);	// オムライスケチャップ
					SetParticle(PARTICLETYPE_ITEMAPPEAR, D3DXVECTOR3(g_aItem[nCntItem].pos.x, g_aItem[nCntItem].pos.y - (g_aItem[nCntItem].fHeight / 2), g_aItem[nCntItem].pos.z), COLOR_OMEGG, LIFE_EAT);		// オムライスたまご
					g_aItem[nCntItem].fWidth = fsize / 2;
					break;

				case ITEMTYPE_MEAT:	// 肉
					SetParticle(PARTICLETYPE_ITEMAPPEAR, D3DXVECTOR3(g_aItem[nCntItem].pos.x, g_aItem[nCntItem].pos.y - (g_aItem[nCntItem].fHeight / 2), g_aItem[nCntItem].pos.z), COLOR_MEAT, LIFE_EAT);		// 肉
					SetParticle(PARTICLETYPE_ITEMAPPEAR, D3DXVECTOR3(g_aItem[nCntItem].pos.x, g_aItem[nCntItem].pos.y - (g_aItem[nCntItem].fHeight / 2), g_aItem[nCntItem].pos.z), COLOR_BONE, LIFE_EAT);		// 骨
					g_aItem[nCntItem].fWidth = fsize / 2;
					break;

				case ITEMTYPE_CARROT:	// 人参
					SetParticle(PARTICLETYPE_ITEMAPPEAR, D3DXVECTOR3(g_aItem[nCntItem].pos.x, g_aItem[nCntItem].pos.y - (g_aItem[nCntItem].fHeight / 2), g_aItem[nCntItem].pos.z), COLOR_CARROTLEAF, LIFE_EAT);	// 人参の葉
					SetParticle(PARTICLETYPE_ITEMAPPEAR, D3DXVECTOR3(g_aItem[nCntItem].pos.x, g_aItem[nCntItem].pos.y - (g_aItem[nCntItem].fHeight / 2), g_aItem[nCntItem].pos.z), COLOR_CARROT, LIFE_EAT);		// 人参
					g_aItem[nCntItem].fWidth = ITEM_SIZE;
					break;

				case ITEMTYPE_TOMATO:	// トマト
					SetParticle(PARTICLETYPE_ITEMAPPEAR, D3DXVECTOR3(g_aItem[nCntItem].pos.x, g_aItem[nCntItem].pos.y - (g_aItem[nCntItem].fHeight / 2), g_aItem[nCntItem].pos.z), COLOR_TOMATOSTEM, LIFE_EAT);	// トマトの葉
					SetParticle(PARTICLETYPE_ITEMAPPEAR, D3DXVECTOR3(g_aItem[nCntItem].pos.x, g_aItem[nCntItem].pos.y - (g_aItem[nCntItem].fHeight / 2), g_aItem[nCntItem].pos.z), COLOR_TOMATO, LIFE_EAT);		// トマト
					g_aItem[nCntItem].fWidth = fsize / 2;
					break;

				case ITEMTYPE_GOAL:	// ゴール
					g_aItem[nCntItem].fWidth = fsize / 2;
					break;
				}

				// 色の設定
				pVtx[0].col = COLOR_WHITE;
				pVtx[1].col = COLOR_WHITE;
				pVtx[2].col = COLOR_WHITE;
				pVtx[3].col = COLOR_WHITE;
			}
			
			// 腐敗状態
			else if (g_aItem[nCntItem].state == ITEMSTATE_SPOIL)
			{
				switch (g_aItem[nCntItem].type)
				{
				case ITEMTYPE_CARROT:	// 人参の場合
					g_aItem[nCntItem].fWidth = ITEM_SIZE;
					break;

				default:	// その他
					g_aItem[nCntItem].fWidth = fsize / 2;
					break;
				}

				SetParticle(PARTICLETYPE_ITEMAPPEAR, D3DXVECTOR3(g_aItem[nCntItem].pos.x, g_aItem[nCntItem].pos.y - (g_aItem[nCntItem].fHeight / 2), g_aItem[nCntItem].pos.z), COLOR_SPOIL, LIFE_EAT);	// 腐敗色
				SetParticle(PARTICLETYPE_ITEMAPPEAR, D3DXVECTOR3(g_aItem[nCntItem].pos.x, g_aItem[nCntItem].pos.y - (g_aItem[nCntItem].fHeight / 2), g_aItem[nCntItem].pos.z), COLOR_SPOIL, LIFE_EAT);	// 腐敗色

				// 色の設定
				pVtx[0].col = COLOR_SPOIL;
				pVtx[1].col = COLOR_SPOIL;
				pVtx[2].col = COLOR_SPOIL;
				pVtx[3].col = COLOR_SPOIL;
			}
			g_aItem[nCntItem].nCounterAnim = RESET_DATA;
			g_aItem[nCntItem].nPatternAnim = rand() % ANIM_NUM;

			// 位置の設定
			pVtx[0].pos.x = g_aItem[nCntItem].pos.x - g_aItem[nCntItem].fWidth;
			pVtx[0].pos.y = g_aItem[nCntItem].pos.y - g_aItem[nCntItem].fHeight;
			pVtx[0].pos.z = g_aItem[nCntItem].pos.z;
			pVtx[1].pos.x = g_aItem[nCntItem].pos.x + g_aItem[nCntItem].fWidth;
			pVtx[1].pos.y = g_aItem[nCntItem].pos.y - g_aItem[nCntItem].fHeight;
			pVtx[1].pos.z = g_aItem[nCntItem].pos.z;
			pVtx[2].pos.x = g_aItem[nCntItem].pos.x - g_aItem[nCntItem].fWidth;
			pVtx[2].pos.y = g_aItem[nCntItem].pos.y;
			pVtx[2].pos.z = g_aItem[nCntItem].pos.z;
			pVtx[3].pos.x = g_aItem[nCntItem].pos.x + g_aItem[nCntItem].fWidth;
			pVtx[3].pos.y = g_aItem[nCntItem].pos.y;
			pVtx[3].pos.z = g_aItem[nCntItem].pos.z;

			g_aItem[nCntItem].bUse = true; // 使用している状態にする
			break;
		}
	}
	// 頂点バッファをアンロック
	g_pVtxBuffItem->Unlock();
}

//========================================================================
// ステージに人参を配置
//========================================================================
void SetCarrot(void)
{
	for (int nCntCarrot = RESET_DATA; nCntCarrot < sizeof g_aCarrotInfo / sizeof(ItemInfo); nCntCarrot++)
	{
		SetItem(g_aCarrotInfo[nCntCarrot].pos, g_aCarrotInfo[nCntCarrot].type, g_aCarrotInfo[nCntCarrot].state, g_aCarrotInfo[nCntCarrot].fSize);
	}
}

//========================================================================
// ステージにトマトを配置
//========================================================================
void SetTomato(void)
{
	for (int nCntTomato = RESET_DATA; nCntTomato < sizeof g_aTomatoInfo / sizeof(ItemInfo); nCntTomato++)
	{
		SetItem(g_aTomatoInfo[nCntTomato].pos, g_aTomatoInfo[nCntTomato].type, g_aTomatoInfo[nCntTomato].state, g_aTomatoInfo[nCntTomato].fSize);
	}
}

//========================================================================
// ステージに腐敗トマトを配置
//========================================================================
void SetSpoilTomato(void)
{
	for (int nCntSpoil = RESET_DATA; nCntSpoil < sizeof g_aSpoilInfo / sizeof(ItemInfo); nCntSpoil++)
	{
		SetItem(g_aSpoilInfo[nCntSpoil].pos, g_aSpoilInfo[nCntSpoil].type, g_aSpoilInfo[nCntSpoil].state, g_aSpoilInfo[nCntSpoil].fSize);
	}
}

//========================================================================
// ステージにアイテムを配置
//========================================================================
void SetStageItem(void)
{
	switch (g_nCounterItem)
	{
	case PHASE_1:
		for (int nCntItem = RESET_DATA; nCntItem < sizeof g_aPhase1Info / sizeof(ItemInfo); nCntItem++)
		{
			SetItem(g_aPhase1Info[nCntItem].pos, g_aPhase1Info[nCntItem].type, g_aPhase1Info[nCntItem].state, g_aPhase1Info[nCntItem].fSize);
		}
		break;

	case PHASE_2:
		for (int nCntItem = RESET_DATA; nCntItem < sizeof g_aPhase2Info / sizeof(ItemInfo); nCntItem++)
		{
			SetItem(g_aPhase2Info[nCntItem].pos, g_aPhase2Info[nCntItem].type, g_aPhase2Info[nCntItem].state, g_aPhase2Info[nCntItem].fSize);
			PlaySound(SE_FOODAPEEAR);
		}
		break;

	case PHASE_3:
		for (int nCntItem = RESET_DATA; nCntItem < sizeof g_aPhase3Info / sizeof(ItemInfo); nCntItem++)
		{
			SetItem(g_aPhase3Info[nCntItem].pos, g_aPhase3Info[nCntItem].type, g_aPhase3Info[nCntItem].state, g_aPhase3Info[nCntItem].fSize);
			PlaySound(SE_FOODAPEEAR);
		}
		break;

	case PHASE_4:
		for (int nCntItem = RESET_DATA; nCntItem < sizeof g_aPhase4Info / sizeof(ItemInfo); nCntItem++)
		{
			SetItem(g_aPhase4Info[nCntItem].pos, g_aPhase4Info[nCntItem].type, g_aPhase4Info[nCntItem].state, g_aPhase4Info[nCntItem].fSize);
			PlaySound(SE_FOODAPEEAR);
		}
		break;

	case PHASE_5:
		for (int nCntItem = RESET_DATA; nCntItem < sizeof g_aPhase5Info / sizeof(ItemInfo); nCntItem++)
		{
			SetItem(g_aPhase5Info[nCntItem].pos, g_aPhase5Info[nCntItem].type, g_aPhase5Info[nCntItem].state, g_aPhase5Info[nCntItem].fSize);
			PlaySound(SE_FOODAPEEAR);
		}
		break;

	case PHASE_6:
		for (int nCntItem = RESET_DATA; nCntItem < sizeof g_aPhase6Info / sizeof(ItemInfo); nCntItem++)
		{
			SetItem(g_aPhase6Info[nCntItem].pos, g_aPhase6Info[nCntItem].type, g_aPhase6Info[nCntItem].state, g_aPhase6Info[nCntItem].fSize);
			PlaySound(SE_FOODAPEEAR);
		}
		break;

	case PHASE_7:
		for (int nCntItem = RESET_DATA; nCntItem < sizeof g_aPhase7Info / sizeof(ItemInfo); nCntItem++)
		{
			SetItem(g_aPhase7Info[nCntItem].pos, g_aPhase7Info[nCntItem].type, g_aPhase7Info[nCntItem].state, g_aPhase7Info[nCntItem].fSize);
			PlaySound(SE_FOODAPEEAR);
		}
		break;
	}
	 g_nCounterItem++;	// カウンターの加算
}

//========================================================================
// プレイヤーとの当たり判定
//========================================================================
void CollisionPlayer(Item* pItem)
{
	Player* pPlayer = GetPlayer();			// プレイヤー情報の取得
	int timer = GetNowTime();				// 残り秒数を取得
	bool bUse = pItem->bUse;				// 変更前の表示状態を保存
	GAMESTATE gameState = GetGameState();	// ゲームの情報を取得

	if (pPlayer->bDisp == true && (pPlayer->state == PLAYERSTATE_NORMAL || pPlayer->state == PLAYERSTATE_DAMEGE))
	{ // プレイヤーがフィールドにいる場合
		if ((pItem->pos.x - pItem->fWidth < pPlayer->pos.x + pPlayer->fWidth && pPlayer->pos.x - pPlayer->fWidth < pItem->pos.x + pItem->fWidth) &&	// 横幅の判定
			(pItem->pos.y - pItem->fHeight < pPlayer->pos.y && pPlayer->pos.y - pPlayer->fHeight < pItem->pos.y))
		{ // プレイヤーとアイテムが当たった場合
			if (pItem->type == ITEMTYPE_GOAL)	// ゴール
			{
				if (gameState != GAMESTATE_END)
				{
					SetParticle(PARTICLETYPE_POPPER_L, D3DXVECTOR3(pItem->pos.x - pItem->fWidth, pItem->pos.y, 0.0f), COLOR_CHEESE, GOAL_PARTICLE);
					SetParticle(PARTICLETYPE_POPPER_L, D3DXVECTOR3(pItem->pos.x - pItem->fWidth, pItem->pos.y, 0.0f), COLOR_KETCHUP, GOAL_PARTICLE);
					SetParticle(PARTICLETYPE_POPPER_R, D3DXVECTOR3(pItem->pos.x + pItem->fWidth, pItem->pos.y, 0.0f), COLOR_CHEESE, GOAL_PARTICLE);
					SetParticle(PARTICLETYPE_POPPER_R, D3DXVECTOR3(pItem->pos.x + pItem->fWidth, pItem->pos.y, 0.0f), COLOR_KETCHUP, GOAL_PARTICLE);
					SetVibration(100000, 1000000, 60);
					AddScore(GOAL_SCORE + pPlayer->nStock * STOCK_BONUS + pPlayer->nLife * LIFE_BONUS + timer * TIME_BONUS);
					pPlayer->state = PLAYERSTATE_GOAL;
					pPlayer->move.x = RESET_DATA;
					SetGameState(GAMESTATE_END, FADE_INTERVAL);
					SetResultType(RESULTTYPE_CLEAR);
				}
			}
			else
			{
				switch (pItem->state)
				{
				case ITEMSTATE_NORMAL:	// 通常
					SetVibration(10000, 100000, 10);
					PlaySound(SE_EAT);
					switch (pItem->type)
					{
					case ITEMTYPE_PIZZA:	// ピザ
						AddScore(PIZZA_KCAL);
						SetParticle(PARTICLETYPE_EAT, D3DXVECTOR3(pItem->pos.x, pItem->pos.y - (pItem->fHeight / 2), pItem->pos.z), COLOR_KETCHUP, LIFE_EAT);	// ケチャップ
						SetParticle(PARTICLETYPE_EAT, D3DXVECTOR3(pItem->pos.x, pItem->pos.y - (pItem->fHeight / 2), pItem->pos.z), COLOR_CHEESE, LIFE_EAT);	// チーズ
						pPlayer->kcal += PIZZA_KCAL;
						pItem->bUse = false;
						break;

					case ITEMTYPE_RAMEN:	// ラーメン
						AddScore(RAMEN_KCAL);
						SetParticle(PARTICLETYPE_EAT, D3DXVECTOR3(pItem->pos.x, pItem->pos.y - (pItem->fHeight / 2), pItem->pos.z), COLOR_SOUP, LIFE_EAT);	// 塩
						SetParticle(PARTICLETYPE_EAT, D3DXVECTOR3(pItem->pos.x, pItem->pos.y - (pItem->fHeight / 2), pItem->pos.z), COLOR_YOLK, LIFE_EAT);	// 煮卵の黄身
						pPlayer->kcal += RAMEN_KCAL;
						pItem->bUse = false;
						break;

					case ITEMTYPE_CURRY:	// カレー
						AddScore(CURRY_KCAL);
						SetParticle(PARTICLETYPE_EAT, D3DXVECTOR3(pItem->pos.x, pItem->pos.y - (pItem->fHeight / 2), pItem->pos.z), COLOR_RICE, LIFE_EAT);	// 米
						SetParticle(PARTICLETYPE_EAT, D3DXVECTOR3(pItem->pos.x, pItem->pos.y - (pItem->fHeight / 2), pItem->pos.z), COLOR_ROUX, LIFE_EAT);	// ルー
						pPlayer->kcal += CURRY_KCAL;
						pItem->bUse = false;
						break;

					case ITEMTYPE_SANDWICH:	// サンドイッチ
						AddScore(SANDWICH_KCAL);
						SetParticle(PARTICLETYPE_EAT, D3DXVECTOR3(pItem->pos.x, pItem->pos.y - (pItem->fHeight / 2), pItem->pos.z), COLOR_EGGSAND, LIFE_EAT);	// たまごサンド
						SetParticle(PARTICLETYPE_EAT, D3DXVECTOR3(pItem->pos.x, pItem->pos.y - (pItem->fHeight / 2), pItem->pos.z), COLOR_BACONSAND, LIFE_EAT);	// ベーコンサンド
						pPlayer->kcal += SANDWICH_KCAL;
						pItem->bUse = false;
						break;

					case ITEMTYPE_OMLETRICE:	// オムライス
						AddScore(OMLETRICE_KCAL);
						SetParticle(PARTICLETYPE_EAT, D3DXVECTOR3(pItem->pos.x, pItem->pos.y - (pItem->fHeight / 2), pItem->pos.z), COLOR_OMKETCHUP, LIFE_EAT);	// オムライスケチャップ
						SetParticle(PARTICLETYPE_EAT, D3DXVECTOR3(pItem->pos.x, pItem->pos.y - (pItem->fHeight / 2), pItem->pos.z), COLOR_OMEGG, LIFE_EAT);	// オムライスたまご
						pPlayer->kcal += OMLETRICE_KCAL;
						pItem->bUse = false;
						break;

					case ITEMTYPE_MEAT:	// 肉
						AddScore(MEAT_KCAL);
						SetParticle(PARTICLETYPE_EAT, D3DXVECTOR3(pItem->pos.x, pItem->pos.y - (pItem->fHeight / 2), pItem->pos.z), COLOR_MEAT, LIFE_EAT);	// 肉
						SetParticle(PARTICLETYPE_EAT, D3DXVECTOR3(pItem->pos.x, pItem->pos.y - (pItem->fHeight / 2), pItem->pos.z), COLOR_BONE, LIFE_EAT);	// 骨
						pPlayer->kcal += MEAT_KCAL;
						pItem->bUse = false;
						break;

					case ITEMTYPE_CARROT:	// 人参
						AddScore(CARROT_KCAL);
						SetParticle(PARTICLETYPE_EAT, D3DXVECTOR3(pItem->pos.x, pItem->pos.y - (pItem->fHeight / 2), pItem->pos.z), COLOR_CARROTLEAF, LIFE_EAT);	// 人参の葉
						SetParticle(PARTICLETYPE_EAT, D3DXVECTOR3(pItem->pos.x, pItem->pos.y - (pItem->fHeight / 2), pItem->pos.z), COLOR_CARROT, LIFE_EAT);	// 人参
						pPlayer->kcal += CARROT_KCAL;
						pItem->bUse = false;
						break;

					case ITEMTYPE_TOMATO:	// トマト
						AddScore(TOMATO_KCAL);
						SetParticle(PARTICLETYPE_EAT, D3DXVECTOR3(pItem->pos.x, pItem->pos.y - (pItem->fHeight / 2), pItem->pos.z), COLOR_TOMATOSTEM, LIFE_EAT);	// トマトの葉
						SetParticle(PARTICLETYPE_EAT, D3DXVECTOR3(pItem->pos.x, pItem->pos.y - (pItem->fHeight / 2), pItem->pos.z), COLOR_TOMATO, LIFE_EAT);		// トマト
						pPlayer->kcal += TOMATO_KCAL;
						pItem->bUse = false;
						break;
					}

					// 一定以上のカロリーを越えると肥大化
					if (pPlayer->kcal >= HEAVY_KCAL && pPlayer->mode == PLAYERMODE_NORMAL)
					{
						PlaySound(SE_GROWUP);
						pPlayer->size = PLAYERSIZE_ADD;
						SetVibration(10000, 100000, 30);
					}
					break;

				case ITEMSTATE_SPOIL:	// 腐敗
					if (pPlayer->state == PLAYERSTATE_NORMAL)
					{
						PlaySound(SE_DAMAGE);
						SetVibration(10000, 100000, 30);
						pPlayer->state = PLAYERSTATE_DAMEGE;
						if (pPlayer->mode == PLAYERMODE_HEAVY)
						{
							pPlayer->size = PLAYERSIZE_DIS;
						}
						pPlayer->nCounterState = DAMAGE_TIME;
						pPlayer->nLife -= FOOD_DAMAGE;
						SetParticle(PARTICLETYPE_EAT, D3DXVECTOR3(pItem->pos.x, pItem->pos.y - (pItem->fHeight / 2), pItem->pos.z), COLOR_SPOIL, LIFE_EAT);	// 腐敗
						SetParticle(PARTICLETYPE_EAT, D3DXVECTOR3(pItem->pos.x, pItem->pos.y - (pItem->fHeight / 2), pItem->pos.z), COLOR_SPOIL, LIFE_EAT);	// 腐敗
						if (pPlayer->nLife <= RESET_DATA)
						{
							pPlayer->state = PLAYERSTATE_EXPLOSION;
							SetVibration(10000, 100000, 50);
							pPlayer->col = COLOR_SPOIL;
						}
						AddScore(-DIS_SCORE);
						pItem->bUse = false;
					}
					break;
				}

				if (bUse != pItem->bUse)
				{
					// 何か食べたら空腹による痩せをリセット
					pPlayer->nCounterSlim = RESET_DATA;
				}
			}
		}
	}
}

//========================================================================
// アイテムの取得
//========================================================================
Item* GetItem(void)
{
	return &g_aItem[RESET_DATA];	// アイテム情報の先頭アドレスを渡す
}