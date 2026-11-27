//========================================================================
// 
// 2Dアクション[block.cpp]
// 
//========================================================================
#include "main.h"
#include "block.h"
#include "player.h"
#include "item.h"
#include "particle.h"
#include "input.h"
#include "color.h"
#include "sound.h"

// マクロ定義
#define BLOCKS_FILE		"data\\FILE\\block.txt"			// ステージ情報の外部ファイル
#define NUM_BLOCK	(BLOCKTYPE_MAX)	// ブロックの種類数
#define BLOCK_NOTMOVE	(D3DXVECTOR3(0.0f, 0.0f, 0.0f))	// 移動しないブロックの移動量
#define BLOCK_MOVEX		(D3DXVECTOR3(2.0f, 0.0f, 0.0f))	// 移動ブロックXの移動量
#define BLOCK_MOVEY		(D3DXVECTOR3(0.0f, 1.0f, 0.0f))	// 移動ブロックYの移動量
#define RANGE_ZERO		(0)		// 移動間隔無し
#define MOVE_X			(60)	// 横移動間隔
#define MOVE_Y			(60)	// 横移動間隔
#define MARGIN			(1.0f)	// 上下左右の判定に入った場合の空白
#define TERAFFIC_CHANGE	(-1.0f)	// 移動方向の切り替え
#define ADD_SIZE		(0.5f)				// ブロックの拡大
#define MAX_SIZE_HEIGHT	(50.0f)				// 拡大時の最大
#define MAX_SIZE_WIDTH	(MAX_SIZE_HEIGHT)	// 拡大時の最大
#define DIS_SIZE		(-1.0f)				// ブロックの収縮
#define DIS_MOVE		(0.25f)				// 自然な拡縮の管理
#define FOODSCALE_ANIM	(0.125f)			// 計量器のアニメーション間隔
#define ANIM_INTERVAL	(9)				// アニメーション切り替え間隔
#define MAX_ANIM		(8)				// アニメーション最大数

// ブロック情報
typedef struct
{
	D3DXVECTOR3 pos;	// 位置
	D3DXVECTOR3 move;	// 移動量
	int nRange;			// 移動幅
	BLOCKTYPE type;		// 種類
	float fHeight;		// 高さ
	float fWidth;		// 幅
	float fTexSizeW;	// テクスチャの読み込み幅
	float fTexSizeH;	// テクスチャの読み込み高さ
}BlockInfo;

// グローバル変数
LPDIRECT3DTEXTURE9 g_apTextureBlock[NUM_BLOCK] = {};
LPDIRECT3DVERTEXBUFFER9 g_pVtxBuffBlock = NULL;
bool g_bClear;	// 計量器の条件を満たした場合、爆破ブロックを消滅
int g_nCounterCotton;	// 綿菓子再配置までの間隔を管理
Block g_aBlock[MAX_BLOCK];

// ブロック情報の設定
BlockInfo g_aBlockInfo[] =
{
	// 外枠
	{D3DXVECTOR3(0.0f,				0.0f,				0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_NORMAL,		BLOCK_SIZE * 36,	BLOCK_SIZE * 2,	36.0f,	2.0f},	// 右端
	{D3DXVECTOR3(BLOCK_SIZE * 62,	0.0f,				0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_NORMAL,		BLOCK_SIZE * 36,	BLOCK_SIZE * 2,	36.0f,	2.0f},	// 左端
	
	// 外枠
	{D3DXVECTOR3(BLOCK_SIZE * 2,	0.0f,				0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_NORMAL,		BLOCK_SIZE * 4,	BLOCK_SIZE * 60,	4.0f,	60.0f},	// 上端(UIエリア)

	// 計量器
	{D3DXVECTOR3(BLOCK_SIZE * 30,	BLOCK_SIZE * 9,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_FOODSCALE,		BLOCK_SIZE * 4,	BLOCK_SIZE * 4,		1.0f,	1.0f},

	 // 上部アイス/フォーク左
	 {D3DXVECTOR3(BLOCK_SIZE * 2,	BLOCK_SIZE * 11,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_ICE,			BLOCK_SIZE,		BLOCK_SIZE * 5,		1.0f,	5.0f},
	 {D3DXVECTOR3(BLOCK_SIZE * 7,	BLOCK_SIZE * 11,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_FORK,			BLOCK_SIZE,		BLOCK_SIZE * 2,		1.0f,	2.0f},
	 {D3DXVECTOR3(BLOCK_SIZE * 9,	BLOCK_SIZE * 11,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_ICE,			BLOCK_SIZE,		BLOCK_SIZE * 6,		1.0f,	6.0f},
	 {D3DXVECTOR3(BLOCK_SIZE * 15,	BLOCK_SIZE * 11,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_FORK,			BLOCK_SIZE,		BLOCK_SIZE * 2,		1.0f,	2.0f},
	 {D3DXVECTOR3(BLOCK_SIZE * 17,	BLOCK_SIZE * 11,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_NORMAL,		BLOCK_SIZE,		BLOCK_SIZE * 4,		1.0f,	4.0f},

	// 上部アイス/フォーク右
	{D3DXVECTOR3(BLOCK_SIZE * 43,	BLOCK_SIZE * 11,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_NORMAL,		BLOCK_SIZE,		BLOCK_SIZE * 4,		1.0f,	4.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 47,	BLOCK_SIZE * 11,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_FORK,			BLOCK_SIZE,		BLOCK_SIZE * 2,		1.0f,	2.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 49,	BLOCK_SIZE * 11,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_ICE,			BLOCK_SIZE,		BLOCK_SIZE * 6,		1.0f,	6.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 55,	BLOCK_SIZE * 11,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_FORK,			BLOCK_SIZE,		BLOCK_SIZE * 2,		1.0f,	2.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 57,	BLOCK_SIZE * 11,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_ICE,			BLOCK_SIZE,		BLOCK_SIZE * 5,		1.0f,	5.0f},

	// 計量器周辺
	{D3DXVECTOR3(BLOCK_SIZE * 28,	BLOCK_SIZE * 13,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_NORMAL,		BLOCK_SIZE,		BLOCK_SIZE * 8,		1.0f,	8.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 26,	BLOCK_SIZE * 16,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_ICE,			BLOCK_SIZE,		BLOCK_SIZE * 3,		1.0f,	3.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 35,	BLOCK_SIZE * 16,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_ICE,			BLOCK_SIZE,		BLOCK_SIZE * 3,		1.0f,	3.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 20,	BLOCK_SIZE * 18,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_NORMAL,		BLOCK_SIZE,		BLOCK_SIZE * 2,		1.0f,	2.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 42,	BLOCK_SIZE * 18,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_NORMAL,		BLOCK_SIZE,		BLOCK_SIZE * 2,		1.0f,	2.0f},

	 // 中部アイス左
	 {D3DXVECTOR3(BLOCK_SIZE * 2,	BLOCK_SIZE * 19,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_NORMAL,		BLOCK_SIZE,		BLOCK_SIZE * 7,		1.0f,	7.0f},
	 {D3DXVECTOR3(BLOCK_SIZE * 9,	BLOCK_SIZE * 19,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_ICE,			BLOCK_SIZE,		BLOCK_SIZE * 5,		1.0f,	7.0f},

	// 綿菓子→リス地
	{D3DXVECTOR3(BLOCK_SIZE * 21,	BLOCK_SIZE * 19,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_COTTONCANDY,	BLOCK_SIZE,		BLOCK_SIZE * 7,		1.0f,	1.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 30,	BLOCK_SIZE * 19,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_NORMAL,		BLOCK_SIZE,		BLOCK_SIZE * 4,		1.0f,	4.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 36,	BLOCK_SIZE * 19,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_COTTONCANDY,	BLOCK_SIZE,		BLOCK_SIZE * 7,		1.0f,	1.0f},

	// 中部アイス右
	{D3DXVECTOR3(BLOCK_SIZE * 50,	BLOCK_SIZE * 19,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_ICE,			BLOCK_SIZE,		BLOCK_SIZE * 5,		1.0f,	7.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 55,	BLOCK_SIZE * 19,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_NORMAL,		BLOCK_SIZE,		BLOCK_SIZE * 7,		1.0f,	7.0f},

	 // 通常/腐敗の交錯左
	 {D3DXVECTOR3(BLOCK_SIZE * 2,	BLOCK_SIZE * 25,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_ICE,			BLOCK_SIZE,		BLOCK_SIZE * 4,		1.0f,	4.0f},
	 {D3DXVECTOR3(BLOCK_SIZE * 8,	BLOCK_SIZE * 25,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_ICE,			BLOCK_SIZE,		BLOCK_SIZE * 2,		1.0f,	2.0f},
	 {D3DXVECTOR3(BLOCK_SIZE * 12,	BLOCK_SIZE * 25,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_ICE,			BLOCK_SIZE,		BLOCK_SIZE * 2,		1.0f,	2.0f},
	 {D3DXVECTOR3(BLOCK_SIZE * 16,	BLOCK_SIZE * 25,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_ICE,			BLOCK_SIZE,		BLOCK_SIZE * 4,		1.0f,	4.0f},
	
	// 中部通常足場
	{D3DXVECTOR3(BLOCK_SIZE * 26,	BLOCK_SIZE * 25,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_NORMAL,		BLOCK_SIZE,		BLOCK_SIZE * 12,	1.0f,	12.0f},

	// 通常/腐敗の交錯右
	{D3DXVECTOR3(BLOCK_SIZE * 44,	BLOCK_SIZE * 25,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_ICE,			BLOCK_SIZE,		BLOCK_SIZE * 4,		1.0f,	4.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 50,	BLOCK_SIZE * 25,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_ICE,			BLOCK_SIZE,		BLOCK_SIZE * 2,		1.0f,	2.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 54,	BLOCK_SIZE * 25,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_ICE,			BLOCK_SIZE,		BLOCK_SIZE * 2,		1.0f,	2.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 58,	BLOCK_SIZE * 25,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_ICE,			BLOCK_SIZE,		BLOCK_SIZE * 4,		1.0f,	4.0f},

	// 退避足場左
	{D3DXVECTOR3(BLOCK_SIZE * 2,	BLOCK_SIZE * 29,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_NORMAL,		BLOCK_SIZE,		BLOCK_SIZE * 2,		1.0f,	2.0f},

	// ゴール前爆破エリア縦
	{D3DXVECTOR3(BLOCK_SIZE * 27,	BLOCK_SIZE * 29,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_EXPLOSION,		BLOCK_SIZE * 6,	BLOCK_SIZE * 2,		6.0f,	2.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 29,	BLOCK_SIZE * 29,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_EXPLOSION,		BLOCK_SIZE,		BLOCK_SIZE * 6,		1.0f,	6.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 35,	BLOCK_SIZE * 29,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_EXPLOSION,		BLOCK_SIZE * 6,	BLOCK_SIZE * 2,		6.0f,	2.0f},
	
	// 退避足場左
	{D3DXVECTOR3(BLOCK_SIZE * 60,	BLOCK_SIZE * 29,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_NORMAL,		BLOCK_SIZE,		BLOCK_SIZE * 2,		1.0f,	2.0f},

	// ゴール付近足場
	{D3DXVECTOR3(BLOCK_SIZE * 25,	BLOCK_SIZE * 30,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_NORMAL,		BLOCK_SIZE,		BLOCK_SIZE * 2,		1.0f,	2.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 37,	BLOCK_SIZE * 30,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_NORMAL,		BLOCK_SIZE,		BLOCK_SIZE * 2,		1.0f,	2.0f},

	// ご褒美爆破エリア左
	{D3DXVECTOR3(BLOCK_SIZE * 13,	BLOCK_SIZE * 31,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_EXPLOSION,		BLOCK_SIZE * 4,	BLOCK_SIZE,			4.0f,	1.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 14,	BLOCK_SIZE * 31,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_EXPLOSION,		BLOCK_SIZE,		BLOCK_SIZE * 7,		1.0f,	7.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 21,	BLOCK_SIZE * 31,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_EXPLOSION,		BLOCK_SIZE * 4,	BLOCK_SIZE,			4.0f,	1.0f},

	// ご褒美爆破エリア右
	{D3DXVECTOR3(BLOCK_SIZE * 42,	BLOCK_SIZE * 31,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_EXPLOSION,		BLOCK_SIZE * 4,	BLOCK_SIZE,			4.0f,	1.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 43,	BLOCK_SIZE * 31,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_EXPLOSION,		BLOCK_SIZE,		BLOCK_SIZE * 7,		1.0f,	7.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 50,	BLOCK_SIZE * 31,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_EXPLOSION,		BLOCK_SIZE * 4,	BLOCK_SIZE,			4.0f,	1.0f},

	// 下部綿菓子ブロック
	{D3DXVECTOR3(BLOCK_SIZE * 2,	BLOCK_SIZE * 34,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_COTTONCANDY,	BLOCK_SIZE,		BLOCK_SIZE * 7,		1.0f,	1.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 55,	BLOCK_SIZE * 34,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_COTTONCANDY,	BLOCK_SIZE,		BLOCK_SIZE * 7,		1.0f,	1.0f},

	// 最下層ブロック
	{D3DXVECTOR3(BLOCK_SIZE * 2,	BLOCK_SIZE * 35,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_FORK,			BLOCK_SIZE,		BLOCK_SIZE * 7,		1.0f,	7.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 9,	BLOCK_SIZE * 35,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_NORMAL,		BLOCK_SIZE,		BLOCK_SIZE * 46,	1.0f,	46.0f},
	{D3DXVECTOR3(BLOCK_SIZE * 55,	BLOCK_SIZE * 35,	0.0f),	BLOCK_NOTMOVE, RANGE_ZERO, BLOCKTYPE_FORK,			BLOCK_SIZE,		BLOCK_SIZE * 7,		1.0f,	7.0f},
};

// テクスチャの読み込み
const char* c_apFilenameBlock[NUM_BLOCK] =
{
	"data\\TEXTURE\\block_000.png",	// 通常ブロック
	"data\\TEXTURE\\block_001.png",	// 移動床(Y方向)
	"data\\TEXTURE\\block_002.png",	// 移動床(X方向)
	"data\\TEXTURE\\block_003.png",	// フォークブロック(ダメージを受ける)
	"data\\TEXTURE\\block_004.png",	// アイスブロック(滑る)
	"data\\TEXTURE\\block_005.png",	// 計量器(PLAYERMODE_HEAVYで一定時間乗ると消滅)
	"data\\TEXTURE\\block_006.png",	// 計量器クリアで爆破
	"data\\TEXTURE\\block_007.png",	// 綿菓子_横短(PLAYERMODE_HEAVYで乗ると消滅)
};

//========================================================================
// ブロックの初期化処理
//========================================================================
void InitBlock(void)
{
	LPDIRECT3DDEVICE9 pDevice;

	// デバイスの取得
	pDevice = GetDevice();
	// テクスチャの読み込み
	for (int nCntItem = RESET_DATA; nCntItem < NUM_BLOCK; nCntItem++)
	{
		D3DXCreateTextureFromFile(pDevice, c_apFilenameBlock[nCntItem], &g_apTextureBlock[nCntItem]);
	}

	g_bClear = false;	// 爆破条件を満たしていない状態にする
	g_nCounterCotton = RESET_DATA;	// 綿菓子再配置までの間隔をリセット

	// ブロックの情報の初期化処理
	for (int nCntBlock = RESET_DATA; nCntBlock < MAX_BLOCK; nCntBlock++)
	{
		g_aBlock[nCntBlock].pos = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
		g_aBlock[nCntBlock].move = BLOCK_NOTMOVE;
		g_aBlock[nCntBlock].nRange = RESET_DATA;
		g_aBlock[nCntBlock].nCounterMove = RESET_DATA;
		g_aBlock[nCntBlock].bTraffic = true;
		g_aBlock[nCntBlock].type = BLOCKTYPE_NORMAL;
		g_aBlock[nCntBlock].size = BLOCKSIZE_NONE;
		g_aBlock[nCntBlock].fHeight = BLOCK_SIZE;
		g_aBlock[nCntBlock].fWidth = BLOCK_SIZE;
		g_aBlock[nCntBlock].nCounterAnim = 1;
		g_aBlock[nCntBlock].nPatternAnim = RESET_DATA;
		g_aBlock[nCntBlock].bUse = false;	// 使用していない状態にする
	}
	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_2D) * 4 * MAX_BLOCK,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_2D,
		D3DPOOL_MANAGED,
		&g_pVtxBuffBlock,
		NULL);

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffBlock->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntBlock = RESET_DATA; nCntBlock < MAX_BLOCK; nCntBlock++, pVtx += 4)
	{
		// 位置の設定
		pVtx[0].pos.x = g_aBlock[nCntBlock].pos.x;
		pVtx[0].pos.y = g_aBlock[nCntBlock].pos.y;
		pVtx[0].pos.z = g_aBlock[nCntBlock].pos.z;
		pVtx[1].pos.x = g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth;
		pVtx[1].pos.y = g_aBlock[nCntBlock].pos.y;
		pVtx[1].pos.z = g_aBlock[nCntBlock].pos.z;
		pVtx[2].pos.x = g_aBlock[nCntBlock].pos.x;
		pVtx[2].pos.y = g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight;
		pVtx[2].pos.z = g_aBlock[nCntBlock].pos.z;
		pVtx[3].pos.x = g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth;
		pVtx[3].pos.y = g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight;
		pVtx[3].pos.z = g_aBlock[nCntBlock].pos.z;

		// rhwの設定
		pVtx[0].rhw = 1.0f;
		pVtx[1].rhw = 1.0f;
		pVtx[2].rhw = 1.0f;
		pVtx[3].rhw = 1.0f;

		// 色の設定
		pVtx[0].col = D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f);
		pVtx[1].col = D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f);
		pVtx[2].col = D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f);
		pVtx[3].col = D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f);

		// テクスチャ座標の設定
		pVtx[0].tex = D3DXVECTOR2(0.0f, 0.0f);
		pVtx[1].tex = D3DXVECTOR2(1.0f, 0.0f);
		pVtx[2].tex = D3DXVECTOR2(0.0f, 1.0f);
		pVtx[3].tex = D3DXVECTOR2(1.0f, 1.0f);
	}
	// 頂点バッファをアンロック
	g_pVtxBuffBlock->Unlock();

}

//========================================================================
// ブロックの終了処理
//========================================================================
void UninitBlock(void)
{
	
	// テクスチャの破棄
	for (int nCntBlock = RESET_DATA; nCntBlock < NUM_BLOCK; nCntBlock++)
	{
		if (g_apTextureBlock[nCntBlock] != NULL)
		{
			g_apTextureBlock[nCntBlock]->Release();
			g_apTextureBlock[nCntBlock] = NULL;
		}
	}

	// 頂点バッファの破棄
	if (g_pVtxBuffBlock != NULL)
	{
		g_pVtxBuffBlock->Release();
		g_pVtxBuffBlock = NULL;
	}
}

//========================================================================
// ブロックの更新処理
//========================================================================
void UpdateBlock(void)
{
	// 頂点座標の更新
	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffBlock->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntBlock = 0; nCntBlock < MAX_BLOCK; nCntBlock++, pVtx += 4)
	{
		if (g_aBlock[nCntBlock].bUse == true)
		{
			// 前回の位置を保存
			g_aBlock[nCntBlock].posOld = g_aBlock[nCntBlock].pos;

			// 種類ごとの管理
			switch (g_aBlock[nCntBlock].type)
			{
				// 移動床の処理
#if 0
			case BLOCKTYPE_MOVE_X:	// X方向の移動床
				// 移動量の更新
				if (g_aBlock[nCntBlock].bTraffic == true)	// 移動方向が右
				{
					g_aBlock[nCntBlock].nCounterMove++;
					if (g_aBlock[nCntBlock].nCounterMove >= g_aBlock[nCntBlock].nRange)
					{
						g_aBlock[nCntBlock].bTraffic = false;
						g_aBlock[nCntBlock].move = g_aBlock[nCntBlock].move * TERAFFIC_CHANGE;
					}
				}
				else if (g_aBlock[nCntBlock].bTraffic == false)	// 移動方向が左
				{
					g_aBlock[nCntBlock].nCounterMove--;
					if (g_aBlock[nCntBlock].nCounterMove <= RESET_DATA)
					{
						g_aBlock[nCntBlock].bTraffic = true;
						g_aBlock[nCntBlock].move = g_aBlock[nCntBlock].move * TERAFFIC_CHANGE;

					}
				}
				// 移動量の更新
				g_aBlock[nCntBlock].pos += g_aBlock[nCntBlock].move;
				break;

			case BLOCKTYPE_MOVE_Y:	// Y方向の移動床
				// 移動量の更新
				if (g_aBlock[nCntBlock].bTraffic == true)	// 移動方向が下
				{
					g_aBlock[nCntBlock].nCounterMove++;
					if (g_aBlock[nCntBlock].nCounterMove >= g_aBlock[nCntBlock].nRange)
					{
						g_aBlock[nCntBlock].bTraffic = false;
						g_aBlock[nCntBlock].move = g_aBlock[nCntBlock].move * TERAFFIC_CHANGE;
					}
				}
				else if (g_aBlock[nCntBlock].bTraffic == false)	// 移動方向が上
				{
					g_aBlock[nCntBlock].nCounterMove--;
					if (g_aBlock[nCntBlock].nCounterMove <= RESET_DATA)
					{
						g_aBlock[nCntBlock].bTraffic = true;
						g_aBlock[nCntBlock].move = g_aBlock[nCntBlock].move * TERAFFIC_CHANGE;

					}
				}
				// 移動量の更新
				g_aBlock[nCntBlock].pos += g_aBlock[nCntBlock].move;
				break;
#endif
			case BLOCKTYPE_FOODSCALE:	// 計量器
				// アニメーションの切り替え
				if (g_aBlock[nCntBlock].nCounterAnim % ANIM_INTERVAL == RESET_DATA)
				{
					g_aBlock[nCntBlock].nPatternAnim++;
					if (g_aBlock[nCntBlock].nPatternAnim >= MAX_ANIM)
					{
						g_aBlock[nCntBlock].nPatternAnim = MAX_ANIM;
					}
					else
					{
						SetVibration(15000, 15000, 5);
					}
					g_aBlock[nCntBlock].nCounterAnim = 1;
				}
				pVtx[0].tex = D3DXVECTOR2((float)g_aBlock[nCntBlock].nPatternAnim * FOODSCALE_ANIM, 0.0f);
				pVtx[1].tex = D3DXVECTOR2((float)g_aBlock[nCntBlock].nPatternAnim * FOODSCALE_ANIM + FOODSCALE_ANIM, 0.0f);
				pVtx[2].tex = D3DXVECTOR2((float)g_aBlock[nCntBlock].nPatternAnim * FOODSCALE_ANIM, 1.0f);
				pVtx[3].tex = D3DXVECTOR2((float)g_aBlock[nCntBlock].nPatternAnim * FOODSCALE_ANIM + FOODSCALE_ANIM, 1.0f);
				break;

			case BLOCKTYPE_EXPLOSION:	// 爆破ブロック
				if (g_bClear == true)
				{
					PlaySound(SE_COOKIE);
					SetParticle(PARTICLETYPE_BLOCK, D3DXVECTOR3(g_aBlock[nCntBlock].pos.x + (g_aBlock[nCntBlock].fWidth / 2), g_aBlock[nCntBlock].pos.y + (g_aBlock[nCntBlock].fWidth / 2), 0.0f), COLOR_COOKIE, LIFE_BLOCK);
					SetParticle(PARTICLETYPE_BLOCK, D3DXVECTOR3(g_aBlock[nCntBlock].pos.x + (g_aBlock[nCntBlock].fWidth / 2), g_aBlock[nCntBlock].pos.y + (g_aBlock[nCntBlock].fWidth / 2), 0.0f), COLOR_CHOCOLATE, LIFE_BLOCK);
					g_aBlock[nCntBlock].bUse = false;
				}
				break;

			default:

				break;
			}

			// 大きさの管理
			switch (g_aBlock[nCntBlock].size)
			{
			case BLOCKSIZE_NONE:	// 通常状態

				break;

			case BLOCKSIZE_DIS:	// 収縮状態
				g_aBlock[nCntBlock].pos.x += DIS_MOVE;
				g_aBlock[nCntBlock].fHeight += DIS_SIZE;
				g_aBlock[nCntBlock].fWidth += DIS_SIZE / 2;
				if (g_aBlock[nCntBlock].fHeight <= RESET_DATA || g_aBlock[nCntBlock].fWidth <= RESET_DATA)
				{
					SetParticle(PARTICLETYPE_BLOCK, D3DXVECTOR3(g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth / 2, g_aBlock[nCntBlock].pos.y + (g_aBlock[nCntBlock].fHeight / 2), 0.0f), COLOR_COTTON, LIFE_BLOCK);
					g_aBlock[nCntBlock].bUse = false;
				}


			}

			// 位置の設定
			pVtx[0].pos.x = g_aBlock[nCntBlock].pos.x;
			pVtx[0].pos.y = g_aBlock[nCntBlock].pos.y;
			pVtx[0].pos.z = g_aBlock[nCntBlock].pos.z;
			pVtx[1].pos.x = g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth;
			pVtx[1].pos.y = g_aBlock[nCntBlock].pos.y;
			pVtx[1].pos.z = g_aBlock[nCntBlock].pos.z;
			pVtx[2].pos.x = g_aBlock[nCntBlock].pos.x;
			pVtx[2].pos.y = g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight;
			pVtx[2].pos.z = g_aBlock[nCntBlock].pos.z;
			pVtx[3].pos.x = g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth;
			pVtx[3].pos.y = g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight;
			pVtx[3].pos.z = g_aBlock[nCntBlock].pos.z;
		}
	}
	// 頂点バッファをアンロック
	g_pVtxBuffBlock->Unlock();
}

//========================================================================
// ブロックの描画処理
//========================================================================
void DrawBlock(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, g_pVtxBuffBlock, 0, sizeof(VERTEX_2D));

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_2D);

	for (int nCntBlock = 0; nCntBlock < MAX_BLOCK; nCntBlock++)
	{ // ブロックが使用されている場合
		if (g_aBlock[nCntBlock].bUse == true)
		{
			// テクスチャの設定
			pDevice->SetTexture(0, g_apTextureBlock[g_aBlock[nCntBlock].type]);
			// ポリゴンの描画
			pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, nCntBlock * 4, 2);
		}
	}
}

//========================================================================
// ブロック情報の受け渡し
//========================================================================
Block* GetBlock(void)
{
	return &g_aBlock[RESET_DATA];
}

//========================================================================
// ブロックの設定処理
//========================================================================
void SetBlock(D3DXVECTOR3 pos, D3DXVECTOR3 move, int nRange, BLOCKTYPE type, float fHeight, float fWidth, float nTexSizeW, float nTexSizeH)
{
	// 頂点座標の更新
	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffBlock->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntBlock = 0; nCntBlock < MAX_BLOCK; nCntBlock++, pVtx += 4)
	{
		if (g_aBlock[nCntBlock].bUse == false)
		{
			g_aBlock[nCntBlock].pos = pos;
			g_aBlock[nCntBlock].move = move;
			g_aBlock[nCntBlock].nRange = nRange;
			g_aBlock[nCntBlock].type = type;
			g_aBlock[nCntBlock].fHeight = fHeight;
			g_aBlock[nCntBlock].fWidth = fWidth;

			// 位置の設定
			pVtx[0].pos.x = g_aBlock[nCntBlock].pos.x;
			pVtx[0].pos.y = g_aBlock[nCntBlock].pos.y;
			pVtx[0].pos.z = g_aBlock[nCntBlock].pos.z;
			pVtx[1].pos.x = g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth;
			pVtx[1].pos.y = g_aBlock[nCntBlock].pos.y;
			pVtx[1].pos.z = g_aBlock[nCntBlock].pos.z;
			pVtx[2].pos.x = g_aBlock[nCntBlock].pos.x;
			pVtx[2].pos.y = g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight;
			pVtx[2].pos.z = g_aBlock[nCntBlock].pos.z;
			pVtx[3].pos.x = g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth;
			pVtx[3].pos.y = g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight;
			pVtx[3].pos.z = g_aBlock[nCntBlock].pos.z;

			// 色の設定
			pVtx[0].col = COLOR_WHITE;
			pVtx[1].col = COLOR_WHITE;
			pVtx[2].col = COLOR_WHITE;
			pVtx[3].col = COLOR_WHITE;

			switch (g_aBlock[nCntBlock].type)
			{
			case BLOCKTYPE_FOODSCALE:	// 計量器
				// テクスチャ座標の設定
				pVtx[0].tex = D3DXVECTOR2(0.0f, 0.0f);
				pVtx[1].tex = D3DXVECTOR2(FOODSCALE_ANIM, 0.0f);
				pVtx[2].tex = D3DXVECTOR2(0.0f, 1.0f);
				pVtx[3].tex = D3DXVECTOR2(FOODSCALE_ANIM, 1.0f);
				g_aBlock[nCntBlock].bTraffic = true;
				g_aBlock[nCntBlock].bUse = true;
				break;

			default:
				// テクスチャ座標の設定
				pVtx[0].tex = D3DXVECTOR2(0.0f, 0.0f);
				pVtx[1].tex = D3DXVECTOR2(nTexSizeW, 0.0f);
				pVtx[2].tex = D3DXVECTOR2(0.0f, nTexSizeH);
				pVtx[3].tex = D3DXVECTOR2(nTexSizeW, nTexSizeH);

				g_aBlock[nCntBlock].bTraffic = true;
				g_aBlock[nCntBlock].bUse = true;
				break;
			}

			break;
		}
	}
	// 頂点バッファをアンロック
	g_pVtxBuffBlock->Unlock();
}

//========================================================================
// ステージの配置
//========================================================================
void SetStageBlock(void)
{
	//// 外部ファイルからの読み込み
	//FILE *pFile;
	//pFile = fopen(BLOCKS_FILE, "r");



	for (int nCntBlock = RESET_DATA; nCntBlock < (sizeof g_aBlockInfo / sizeof(BlockInfo)); nCntBlock++)
	{
		SetBlock(g_aBlockInfo[nCntBlock].pos, g_aBlockInfo[nCntBlock].move, g_aBlockInfo[nCntBlock].nRange, g_aBlockInfo[nCntBlock].type, g_aBlockInfo[nCntBlock].fHeight, g_aBlockInfo[nCntBlock].fWidth, g_aBlockInfo[nCntBlock].fTexSizeH, g_aBlockInfo[nCntBlock].fTexSizeW);
	}

}

//========================================================================
// ブロックとの当たり判定
//========================================================================
bool CollisionBlock(D3DXVECTOR3* pPos, D3DXVECTOR3* pPosOld, D3DXVECTOR3* pMove, float fHeight, float fWidth, Block** pBlock)
{
	bool bLand = false;			// 着地状態(trueでぶつかる)
	bool bHitHead = false;		// 対象の頭がぶつかった場合(trueでぶつかる)
	bool bHitHeadMove = false;	// 移動床に頭をぶつけた場合(trueでぶつかる)
	bool bHitLeft = false;		// 対象の左側がぶつかった場合
	bool bHitRight = false;		// 対象の右側がぶつかった場合
	D3DXVECTOR3 LocalPos;		// 位置情報の保存

	if (pBlock != NULL)
	{ // 前回の情報が残っている場合
		*pBlock = NULL;	// どこにも乗っていない状態にする
	}

	for (int nCntBlock = RESET_DATA; nCntBlock < MAX_BLOCK; nCntBlock++)
	{
		if (g_aBlock[nCntBlock].bUse == true)	// 使用されている場合
		{
			switch (g_aBlock[nCntBlock].type)
			{
			case BLOCKTYPE_MOVE_X:	// 移動床X
				// 上下の当たり判定
				if ((pPos->x + fWidth > g_aBlock[nCntBlock].pos.x) && (pPos->x - fWidth < g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth))	// 横幅の判定
				{
					// 対象が上から落ちてきた
					if ((pPosOld->y <= g_aBlock[nCntBlock].pos.y) &&	// 前回の位置がブロック上端より上にある
						(pPos->y >= g_aBlock[nCntBlock].pos.y))	// ブロックにめり込んでいる
					{
						LocalPos.y = g_aBlock[nCntBlock].pos.y;
						bLand = true;	// 接地

						if (pBlock != NULL)
						{ // ブロックにポインタ情報を渡す
							*pBlock = &g_aBlock[nCntBlock];
						}
					}
					// 対象が下にぶつかった
					else if ((pPosOld->y - fHeight >= g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight) &&	// 前回の位置がブロック下端より下にある
						(pPos->y - fHeight <= g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight))		// ブロックにめり込んでいる
					{
						LocalPos.y = g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight + fHeight;	// ブロックの下にぶつかる
						bHitHead = true;
					}
				}

				// 左右の当たり判定
				if ((pPos->y - fHeight > g_aBlock[nCntBlock].pos.y) && (pPos->y - fHeight < g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight) ||	// 対象の下端がブロックに埋まっている
					(pPos->y > g_aBlock[nCntBlock].pos.y) && (pPos->y < g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight) ||						// 対象の上端がブロックに埋まっている
					(pPos->y - fHeight <= g_aBlock[nCntBlock].pos.y && pPos->y >= g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight))				// 全体がブロックに侵入
				{
					if (g_aBlock[nCntBlock].bTraffic == true)	// 移動方向が正のとき(右移動)
					{
						// 対象が左にぶつかった
						if (pPosOld->x + fWidth <= g_aBlock[nCntBlock].pos.x &&	// 前回の位置がブロック左端より左にある
							pPos->x + fWidth >= g_aBlock[nCntBlock].pos.x)		// ブロックにめり込んでいる
						{
							pPos->x = g_aBlock[nCntBlock].pos.x - fWidth;	// 左端に沿う
							pMove->x = 0.0f;
							bHitLeft = true;
							// HitHead情報をリセット→ついていない状態にする
							if (bHitHead == true)
							{
								bHitHead = false;
							}
							// Land情報をリセット
							if (bLand == true)
							{
								bLand = false;
							}
						}

						// 対象が右にぶつかった
						if (pPosOld->x - fWidth >= g_aBlock[nCntBlock].posOld.x + g_aBlock[nCntBlock].fWidth &&	// 前回の位置が前回のブロック右端より右にある
							pPos->x - fWidth <= g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth)
						{
							pPos->x = g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth + fWidth;	// 右側に沿う
							pMove->x = 0.0f;
							bHitRight = true;
							// HitHead情報をリセット→ついていない状態にする
							if (bHitHead == true)
							{
								bHitHead = false;
							}
							// Land情報をリセット
							if (bLand == true)
							{
								bLand = false;
							}
						}
					}

					else if (g_aBlock[nCntBlock].bTraffic == false)	// 移動方向が負のとき(左方向)
					{
						// 対象が左にぶつかった
						if (pPosOld->x + fWidth <= g_aBlock[nCntBlock].posOld.x &&	// 前回の位置が前回のブロック左端より左にある
							pPos->x + fWidth >= g_aBlock[nCntBlock].pos.x)		// ブロックにめり込んでいる
						{
							pPos->x = g_aBlock[nCntBlock].pos.x - fWidth;	// 左端に沿う
							pMove->x = 0.0f;
							bHitLeft = true;
							// HitHead情報をリセット→ついていない状態にする
							if (bHitHead == true)
							{
								bHitHead = false;
							}
							// Land情報をリセット
							if (bLand == true)
							{
								bLand = false;
							}
						}

						// 対象が右にぶつかった
						if (pPosOld->x - fWidth >= g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth &&	// 前回の位置がブロック右端より右にある
							pPos->x - fWidth <= g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth)
						{
							pPos->x = g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth + fWidth;	// 右側に沿う
							pMove->x = 0.0f;
							bHitRight = true;
							// HitHead情報をリセット→ついていない状態にする
							if (bHitHead == true)
							{
								bHitHead = false;
							}
							// Land情報をリセット
							if (bLand == true)
							{
								bLand = false;
							}
						}
					}
				}
				break;

			case BLOCKTYPE_MOVE_Y:	// 移動床Y
				// 上下の当たり判定
				if ((pPos->x + fWidth > g_aBlock[nCntBlock].pos.x) && (pPos->x - fWidth < g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth))
				{
					if (g_aBlock[nCntBlock].bTraffic == true)	// 下移動のとき
					{
						// 対象が上から落ちてきた
						if ((pPosOld->y <= g_aBlock[nCntBlock].pos.y) &&	// 前回の位置がブロック上端より上にある
							(pPos->y >= g_aBlock[nCntBlock].pos.y))	// ブロックにめり込んでいる
						{
							LocalPos.y = g_aBlock[nCntBlock].pos.y;
							bLand = true;	// 接地

							if (pBlock != NULL)
							{ // ブロックにポインタ情報を渡す
								*pBlock = &g_aBlock[nCntBlock];
							}
						}
						// 対象が下にぶつかった
						else if ((pPosOld->y - fHeight >= g_aBlock[nCntBlock].posOld.y + g_aBlock[nCntBlock].fHeight) &&	// 前回の位置が前回のブロック下端より下にある
							(pPos->y - fHeight <= g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight))		// ブロックにめり込んでいる
						{
							LocalPos.y = g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight + fHeight;	// ブロックの下にぶつかる
							bHitHead = true;
							bHitHeadMove = true;
						}
						
					}
					else if (g_aBlock[nCntBlock].bTraffic == false)	// 上移動のとき
					{
						if ((pPosOld->y <= g_aBlock[nCntBlock].posOld.y) &&	// 前回の位置が前回のブロック上端より上にある
							(pPos->y >= g_aBlock[nCntBlock].pos.y))	// ブロックにめり込んでいる
						{
							LocalPos.y = g_aBlock[nCntBlock].pos.y;
							bLand = true;	// 接地

							if (pBlock != NULL)
							{ // ブロックにポインタ情報を渡す
								*pBlock = &g_aBlock[nCntBlock];
							}
						}
						// 対象が下にぶつかった
						else if ((pPosOld->y - fHeight >= g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight) &&	// 前回の位置がブロック下端より下にある
							(pPos->y - fHeight <= g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight))		// ブロックにめり込んでいる
						{
							LocalPos.y = g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight + fHeight;	// ブロックの下にぶつかる
							bHitHead = true;
						}
					}
				}


				// 左右の当たり判定
				if ((pPos->y - fHeight > g_aBlock[nCntBlock].pos.y) && (pPos->y - fHeight < g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight) ||	// 対象の下端がブロックに埋まっている
					(pPos->y > g_aBlock[nCntBlock].pos.y) && (pPos->y < g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight) ||						// 対象の上端がブロックに埋まっている
					(pPos->y - fHeight <= g_aBlock[nCntBlock].pos.y && pPos->y >= g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight))				// 全体がブロックに侵入
				{
					// 対象が左にぶつかった
					if (pPosOld->x + fWidth <= g_aBlock[nCntBlock].pos.x &&	// 前回の位置がブロック左端より左にある
						pPos->x + fWidth > g_aBlock[nCntBlock].pos.x)		// ブロックにめり込んでいる
					{
						pPos->x = g_aBlock[nCntBlock].pos.x - fWidth;	// 左端に沿う
						pMove->x = 0.0f;
						bHitLeft = true;
						// Land情報をリセット
						if (bLand == true)
						{
							bLand = false;
						}
					}
					// 対象が右にぶつかった
					if (pPosOld->x - fWidth >= g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth &&	// 前回の位置がブロック右端より右にある
						pPos->x - fWidth < g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth)
					{
						pPos->x = g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth + fWidth;	// 右側に沿う
						pMove->x = 0.0f;
						bHitRight = true;
						// HitHead情報をリセット→ついていない状態にする
						if (bHitHead == true)
						{
							bHitHead = false;
						}
						// Land情報をリセット
						if (bLand == true)
						{
							bLand = false;
						}
					}
				}
				
				break;

			default:	// 通常床 / 針床 / アイスブロック
			// 上下の当たり判定
				if ((pPos->x + fWidth > g_aBlock[nCntBlock].pos.x) && (pPos->x - fWidth < g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth))	// 横幅の判定
				{
					// 対象が上から落ちてきた
					if ((pPosOld->y <= g_aBlock[nCntBlock].pos.y) &&	// 前回の位置がブロック上端より上にある
						(pPos->y > g_aBlock[nCntBlock].pos.y))	// ブロックにめり込んでいる
					{
						LocalPos.y = g_aBlock[nCntBlock].pos.y;
						bLand = true;	// 接地

						if (pBlock != NULL)
						{ // ブロックにポインタ情報を渡す
							*pBlock = &g_aBlock[nCntBlock];
						}
					}
					// 対象が下にぶつかった
					else if ((pPosOld->y - fHeight >= g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight) &&	// 前回の位置がブロック下端より下にある
						(pPos->y - fHeight < g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight))		// ブロックにめり込んでいる
					{
						LocalPos.y = g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight + fHeight;	// ブロックの下にぶつかる
						bHitHead = true;
					}
				}

				// 左右の当たり判定
				if ((pPos->y - fHeight > g_aBlock[nCntBlock].pos.y) && (pPos->y - fHeight < g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight) ||	// 対象の下端がブロックに埋まっている
					(pPos->y > g_aBlock[nCntBlock].pos.y) && (pPos->y < g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight) ||						// 対象の上端がブロックに埋まっている
					(pPos->y - fHeight <= g_aBlock[nCntBlock].pos.y && pPos->y >= g_aBlock[nCntBlock].pos.y + g_aBlock[nCntBlock].fHeight))				// 全体がブロックに侵入
				{
					// 対象が左にぶつかった
					if (pPosOld->x + fWidth <= g_aBlock[nCntBlock].pos.x &&	// 前回の位置がブロック左端より左にある
						pPos->x + fWidth > g_aBlock[nCntBlock].pos.x)		// ブロックにめり込んでいる
					{
						pPos->x = g_aBlock[nCntBlock].pos.x - fWidth;	// 左端に沿う
						pMove->x = 0.0f;
						bHitLeft = true;
						// HitHead情報をリセット→ついていない状態にする
						if (bHitHead == true)
						{
							bHitLeft = false;
							bHitHead = false;
						}
						// Land情報をリセット
						if (bLand == true)
						{
							bHitLeft = false;
						}
					}
					// 対象が右にぶつかった
					if (pPosOld->x - fWidth >= g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth &&	// 前回の位置がブロック右端より右にある
						pPos->x - fWidth < g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth)
					{
						pPos->x = g_aBlock[nCntBlock].pos.x + g_aBlock[nCntBlock].fWidth + fWidth;	// 右側に沿う
						pMove->x = 0.0f;
						bHitRight = true;
						// HitHead情報をリセット→ついていない状態にする
						if (bHitHead == true)
						{
							bHitLeft = false;
							bHitHead = false;
						}
						// Land情報をリセット
						if (bLand == true)
						{
							bHitLeft = false;
						}
					}
				}

				break;
			}	
		}
	}

	// 上方向の座標更新
	if (bLand == true)
	{
		if (bHitHeadMove == false)	// 移動床に頭をぶつけた場合
		{
			pPos->y = LocalPos.y;	// ブロックの上に立つ
		}
		pMove->y = 0.0f;	// 移動量を0にする
	}
	// 下方向の座標更新
	else if ((bHitLeft == false || bHitRight == false) && bHitHead == true)
	{
		pPos->y = LocalPos.y;	// ブロックの下にぶつかる
		pMove->y = GRAVITY;	// 重力に従う
	}

	return bLand;
}

//========================================================================
// 計量器の状態設定
//========================================================================
void SetBClear(bool bClear)
{
	g_bClear = bClear;
}