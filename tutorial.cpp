//========================================================================
// 
// 2Dアクション[tutorial.cpp]
//
//========================================================================
#include "main.h"
#include "fade.h"
#include "tutorial.h"
#include "input.h"
#include "sound.h"
#include "color.h"

// チュートリアルの種類
typedef enum
{
	TUTORIALTYPE_BG = RESET_DATA,	// チュートリアル背景
	TUTORIALTYPE_FOOD1,				// 食べ物1
	TUTORIALTYPE_FOOD2,				// 食べ物2
	TUTORIALTYPE_FOOD3,				// 食べ物3
	TUTORIALTYPE_FOOD4,				// 食べ物4
	TUTORIALTYPE_FOOD5,				// 食べ物5
	TUTORIALTYPE_FOOD6,				// 食べ物6
	TUTORIALTYPE_FOOD7,				// 食べ物7
	TUTORIALTYPE_TEXT,				// tutorialの文字
	TUTORIALTYPE_OBJECTIVE,			// 目標
	TUTORIALTYPE_GRAPHIC,			// グラフィカルな説明
	TUTORIALTYPE_BLOCK0,			// ブロックの説明
	TUTORIALTYPE_BLOCK1,			// ブロックの説明
	TUTORIALTYPE_BLOCK2,			// ブロックの説明
	TUTORIALTYPE_BLOCK3,			// ブロックの説明
	TUTORIALTYPE_BLOCK4,			// ブロックの説明
	TUTORIALTYPE_BLOCK5,			// ブロックの説明
	TUTORIALTYPE_ENTER,				// Enter
	TUTORIALTYPE_MAX
}TUTORIALTYPE;

// タイトル演出の管理
typedef enum
{
	TUTORIALMODE_NONE = 0,	// 通常
	TUTORIALMODE_WIDTH,		// 横長
	TUTORIALMODE_HEIGHT,	// 縦長
	TUTORIALMODE_BLINKING,	// 点滅
	TUTORIALMODE_BLINKING1,	// 高速点滅
	TUTORIALMODE_MAX
}TUTORIALMODE;

// チュートリアルの状態
typedef enum
{
	TUTORIALSTATE_NONE = 0,	// 通常状態
	TUTORIALSTATE_START,	// 開始待機状態
	TUTORIALSTATE_MAX
}TUTORIALSTATE;

// チュートリアルの構造体
typedef struct
{
	TUTORIALTYPE type;		// 種類
	TUTORIALMODE mode;		// 演出
	D3DXVECTOR3 pos;		// 位置
	D3DXCOLOR col;			// 色
	int nCntSize;			// 拡縮を管理
	float fWidth;			// 幅
	float fHeight;			// 高さ
	bool bDisp;				// 表示状態
}Tutorial;

// マクロ定義
#define NUM_TUTORIAL		(TUTORIALTYPE_MAX)	// チュートリアルのレイヤー数
#define ADD_WIDTH			(0.25f)			// サイズ変更の拡縮
#define ADD_HEIGHT			(0.25f)			// サイズ変更
#define DIS_WIDTH			(-0.25f)			// サイズ変更の拡縮
#define DIS_HEIGHT			(-0.25f)			// サイズ変更
#define WIDTH_SWITCH		(15)			// 縦長に切り替える
#define HEIGHT_SWITCH		(15)			// 横長に切り替える
#define BLINKING_SWITCH		(40)			// 点滅の切り替え
#define BLINKING1_SWITCH	(4)				// 点滅の切り替え(高速)
#define GAME_START			(60)			// ゲームスタート

#define BG_WIDTH			(640.0f)	// 背景の幅
#define BG_HEIGHT			(360.0f)	// 背景の縦幅
#define BG_POS				(D3DXVECTOR3(640.0f, 360.0f, 0.0f))	// 背景の位置
#define FOOD_WIDTH			(640.0f)	// 食べ物の幅
#define FOOD_HEIGHT			(45.0f)		// 食べ物の高さ
#define FOOD1_POS			(D3DXVECTOR3(640.0f, 59.0f, 0.0f))	// 食べ物1の位置
#define FOOD2_POS			(D3DXVECTOR3(640.0f, 159.0f, 0.0f))	// 食べ物2の位置
#define FOOD3_POS			(D3DXVECTOR3(640.0f, 259.0f, 0.0f))	// 食べ物3の位置
#define FOOD4_POS			(D3DXVECTOR3(640.0f, 359.0f, 0.0f))	// 食べ物4の位置
#define FOOD5_POS			(D3DXVECTOR3(640.0f, 459.0f, 0.0f))	// 食べ物5の位置
#define FOOD6_POS			(D3DXVECTOR3(640.0f, 559.0f, 0.0f))	// 食べ物6の位置
#define FOOD7_POS			(D3DXVECTOR3(640.0f, 659.0f, 0.0f))	// 食べ物7の位置
#define TEXT_WIDTH			(239.0f)	// tutorialの文字の幅
#define TEXT_HEIGHT			(49.0f)	// tutorialの文字の縦幅
#define TEXT_POS			(D3DXVECTOR3(640.0f, 57.0f, 0.0f))	// tutorialの文字の位置

#define OBJECTIVE_WIDTH		(445.5f)	// 目標の幅
#define OBJECTIVE_HEIGHT	(60.5f)	// 目標の縦幅
#define OBJECTIVE_POS		(D3DXVECTOR3(640.0f, 175.0f, 0.0f))	// 目標の位置

#define GRAPHIC_WIDTH		(603.0f)	// 目標の幅
#define GRAPHIC_HEIGHT		(145.0f)	// 目標の縦幅
#define GRAPHIC_POS			(D3DXVECTOR3(640.0f, 352.0f, 0.0f))	// 目標の位置

#define BLOCK_WIDTH			(420.0f)		// ブロック説明の幅
#define BLOCK_HEIGHT		(102.0f)		// ブロック説明の縦幅
#define BLOCK0_POS			(D3DXVECTOR3(231.0f, 556.0f, 0.0f))	// 目標の位置
#define BLOCK1_POS			(D3DXVECTOR3(231.0f, 661.0f, 0.0f))	// 目標の位置
#define BLOCK2_POS			(D3DXVECTOR3(640.0f, 556.0f, 0.0f))	// 目標の位置
#define BLOCK3_POS			(D3DXVECTOR3(640.0f, 661.0f, 0.0f))	// 目標の位置
#define BLOCK4_POS			(D3DXVECTOR3(1055.0f,556.0f, 0.0f))	// 目標の位置
#define BLOCK5_POS			(D3DXVECTOR3(640.0f, 608.5f, 0.0f))	// 目標の位置

#define ENTER_WIDTH			(117.0f)	// ENTER
#define ENTER_HEIGHT		(51.0f)		// ENTER
#define ENTER_POS			(D3DXVECTOR3(1151.0f, 62.0f, 0.0f))	// ENTER

// テクスチャの読み込み
const char* c_apFilenameTutorial[NUM_TUTORIAL] =
{
	"data\\TEXTURE\\title_000.png",		// [TITLETYPE_BG]
	"data\\TEXTURE\\title_001.png",		// [TITLETYPE_FOOD1]
	"data\\TEXTURE\\title_002.png",		// [TITLETYPE_FOOD2]
	"data\\TEXTURE\\title_003.png",		// [TITLETYPE_FOOD3]
	"data\\TEXTURE\\title_004.png",		// [TITLETYPE_FOOD4]
	"data\\TEXTURE\\title_005.png",		// [TITLETYPE_FOOD5]
	"data\\TEXTURE\\title_006.png",		// [TITLETYPE_FOOD6]
	"data\\TEXTURE\\title_007.png",		// [TITLETYPE_FOOD7]
	"data\\TEXTURE\\tutorial_001.png",	// [TUTOLIALTYPE_TEXT]
	"data\\TEXTURE\\tutorial_002.png",	// [TUTORIALTYPE_OBJECTIVE]
	"data\\TEXTURE\\tutorial_003.png",	// [TUTORIALTYPE_GRAPHIC]
	"data\\TEXTURE\\tutorial_004.png",	// [TUTORIALTYPE_BLOCK0]
	"data\\TEXTURE\\tutorial_005.png",	// [TUTORIALTYPE_BLOCK1]
	"data\\TEXTURE\\tutorial_006.png",	// [TUTORIALTYPE_BLOCK2]
	"data\\TEXTURE\\tutorial_007.png",	// [TUTORIALTYPE_BLOCK3]
	"data\\TEXTURE\\tutorial_008.png",	// [TUTORIALTYPE_BLOCK4]
	"data\\TEXTURE\\tutorial_009.png",	// [TUTORIALTYPE_BLOCK5]
	"data\\TEXTURE\\tutorial_010.png",	// [TUTORIALTYPE_ENTER]
};

// グローバル変数
LPDIRECT3DTEXTURE9 g_apTextureTutorial[NUM_TUTORIAL] = {};	// テクスチャへのポインタ
LPDIRECT3DVERTEXBUFFER9 g_pVtxBuffTutorial = NULL; // 頂点バッファへのポインタ
Tutorial g_aTutoloal[NUM_TUTORIAL];	// チュートリアル構造体
TUTORIALSTATE g_tutorialState;
int g_nCounterState;

//========================================================================
// チュートリアルの初期化処理
//========================================================================
void InitTutorial(void)
{
	StopVibration();
	StopSound();

	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// テクスチャの読み込み
	for (int nCntTutorial = RESET_DATA; nCntTutorial < NUM_TUTORIAL; nCntTutorial++)
	{
		D3DXCreateTextureFromFile(pDevice, c_apFilenameTutorial[nCntTutorial], &g_apTextureTutorial[nCntTutorial]);
	}

	// 構造体の初期化
	for (int nCntTutorial = RESET_DATA; nCntTutorial < NUM_TUTORIAL; nCntTutorial++)
	{
		g_aTutoloal[nCntTutorial].type = TUTORIALTYPE_BG;
		g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_NONE;
		g_aTutoloal[nCntTutorial].pos = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
		g_aTutoloal[nCntTutorial].nCntSize = RESET_DATA;
		g_aTutoloal[nCntTutorial].fWidth = RESET_DATA;
		g_aTutoloal[nCntTutorial].fHeight = RESET_DATA;
		g_aTutoloal[nCntTutorial].col = COLOR_WHITE;
		g_aTutoloal[nCntTutorial].bDisp = false;
	}
	g_tutorialState = TUTORIALSTATE_NONE;
	g_nCounterState = RESET_DATA;

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_2D) * 4 * NUM_TUTORIAL,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_2D,
		D3DPOOL_MANAGED,
		&g_pVtxBuffTutorial,
		NULL);

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffTutorial->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntTutorial = RESET_DATA; nCntTutorial < NUM_TUTORIAL; nCntTutorial++, pVtx += 4)
	{
		switch (nCntTutorial)
		{
		case TUTORIALTYPE_BG:	// チュートリアル背景
			g_aTutoloal[nCntTutorial].type = TUTORIALTYPE_BG;
			g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_NONE;
			g_aTutoloal[nCntTutorial].pos = BG_POS;
			g_aTutoloal[nCntTutorial].fWidth = BG_WIDTH;
			g_aTutoloal[nCntTutorial].fHeight = BG_HEIGHT;
			g_aTutoloal[nCntTutorial].bDisp = true;
			break;

		case TUTORIALTYPE_FOOD1:	// 食べ物
			g_aTutoloal[nCntTutorial].type = TUTORIALTYPE_FOOD1;
			g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_HEIGHT;
			g_aTutoloal[nCntTutorial].pos = FOOD1_POS;
			g_aTutoloal[nCntTutorial].fWidth = FOOD_WIDTH;
			g_aTutoloal[nCntTutorial].fHeight = FOOD_HEIGHT;
			g_aTutoloal[nCntTutorial].bDisp = true;
			break;

		case TUTORIALTYPE_FOOD2:	// 食べ物
			g_aTutoloal[nCntTutorial].type = TUTORIALTYPE_FOOD2;
			g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_WIDTH;
			g_aTutoloal[nCntTutorial].pos = FOOD2_POS;
			g_aTutoloal[nCntTutorial].fWidth = FOOD_WIDTH;
			g_aTutoloal[nCntTutorial].fHeight = FOOD_HEIGHT;
			g_aTutoloal[nCntTutorial].bDisp = true;
			break;

		case TUTORIALTYPE_FOOD3:	// 食べ物
			g_aTutoloal[nCntTutorial].type = TUTORIALTYPE_FOOD3;
			g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_HEIGHT;
			g_aTutoloal[nCntTutorial].pos = FOOD3_POS;
			g_aTutoloal[nCntTutorial].fWidth = FOOD_WIDTH;
			g_aTutoloal[nCntTutorial].fHeight = FOOD_HEIGHT;
			g_aTutoloal[nCntTutorial].bDisp = true;
			break;

		case TUTORIALTYPE_FOOD4:	// 食べ物
			g_aTutoloal[nCntTutorial].type = TUTORIALTYPE_FOOD4;
			g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_WIDTH;
			g_aTutoloal[nCntTutorial].pos = FOOD4_POS;
			g_aTutoloal[nCntTutorial].fWidth = FOOD_WIDTH;
			g_aTutoloal[nCntTutorial].fHeight = FOOD_HEIGHT;
			g_aTutoloal[nCntTutorial].bDisp = true;
			break;

		case TUTORIALTYPE_FOOD5:	// 食べ物
			g_aTutoloal[nCntTutorial].type = TUTORIALTYPE_FOOD5;
			g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_HEIGHT;
			g_aTutoloal[nCntTutorial].pos = FOOD5_POS;
			g_aTutoloal[nCntTutorial].fWidth = FOOD_WIDTH;
			g_aTutoloal[nCntTutorial].fHeight = FOOD_HEIGHT;
			g_aTutoloal[nCntTutorial].bDisp = true;
			break;

		case TUTORIALTYPE_FOOD6:	// 食べ物
			g_aTutoloal[nCntTutorial].type = TUTORIALTYPE_FOOD6;
			g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_WIDTH;
			g_aTutoloal[nCntTutorial].pos = FOOD6_POS;
			g_aTutoloal[nCntTutorial].fWidth = FOOD_WIDTH;
			g_aTutoloal[nCntTutorial].fHeight = FOOD_HEIGHT;
			g_aTutoloal[nCntTutorial].bDisp = true;
			break;

		case TUTORIALTYPE_FOOD7:	// 食べ物
			g_aTutoloal[nCntTutorial].type = TUTORIALTYPE_FOOD7;
			g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_WIDTH;
			g_aTutoloal[nCntTutorial].pos = FOOD7_POS;
			g_aTutoloal[nCntTutorial].fWidth = FOOD_WIDTH;
			g_aTutoloal[nCntTutorial].fHeight = FOOD_HEIGHT;
			g_aTutoloal[nCntTutorial].bDisp = true;
			break;

		case TUTORIALTYPE_TEXT:	// tutorialの文字
			g_aTutoloal[nCntTutorial].type = TUTORIALTYPE_TEXT;
			g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_WIDTH;
			g_aTutoloal[nCntTutorial].pos = TEXT_POS;
			g_aTutoloal[nCntTutorial].fWidth = TEXT_WIDTH;
			g_aTutoloal[nCntTutorial].fHeight = TEXT_HEIGHT;
			g_aTutoloal[nCntTutorial].col = COLOR_CARROTLEAF;
			g_aTutoloal[nCntTutorial].bDisp = true;
			break;

		case TUTORIALTYPE_OBJECTIVE:	// 目標
			g_aTutoloal[nCntTutorial].type = TUTORIALTYPE_OBJECTIVE;
			g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_HEIGHT;
			g_aTutoloal[nCntTutorial].pos = OBJECTIVE_POS;
			g_aTutoloal[nCntTutorial].fWidth = OBJECTIVE_WIDTH;
			g_aTutoloal[nCntTutorial].fHeight = OBJECTIVE_HEIGHT;
			g_aTutoloal[nCntTutorial].col = COLOR_CARROT;
			g_aTutoloal[nCntTutorial].bDisp = true;
			break;

		case TUTORIALTYPE_GRAPHIC:	// 説明
			g_aTutoloal[nCntTutorial].type = TUTORIALTYPE_GRAPHIC;
			g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_WIDTH;
			g_aTutoloal[nCntTutorial].pos = GRAPHIC_POS;
			g_aTutoloal[nCntTutorial].fWidth = GRAPHIC_WIDTH;
			g_aTutoloal[nCntTutorial].fHeight = GRAPHIC_HEIGHT;
			g_aTutoloal[nCntTutorial].bDisp = true;
			break;

		case TUTORIALTYPE_BLOCK0:	// ブロック説明
			g_aTutoloal[nCntTutorial].type = TUTORIALTYPE_BLOCK0;
			g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_HEIGHT;
			g_aTutoloal[nCntTutorial].pos = BLOCK0_POS;
			g_aTutoloal[nCntTutorial].fWidth = BLOCK_WIDTH;
			g_aTutoloal[nCntTutorial].fHeight = BLOCK_HEIGHT;
			g_aTutoloal[nCntTutorial].bDisp = false;
			break;

		case TUTORIALTYPE_BLOCK1:	// ブロック説明
			g_aTutoloal[nCntTutorial].type = TUTORIALTYPE_BLOCK1;
			g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_HEIGHT;
			g_aTutoloal[nCntTutorial].pos = BLOCK1_POS;
			g_aTutoloal[nCntTutorial].fWidth = BLOCK_WIDTH;
			g_aTutoloal[nCntTutorial].fHeight = BLOCK_HEIGHT;
			g_aTutoloal[nCntTutorial].bDisp = false;
			break;

		case TUTORIALTYPE_BLOCK2:	// ブロック説明
			g_aTutoloal[nCntTutorial].type = TUTORIALTYPE_BLOCK2;
			g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_WIDTH;
			g_aTutoloal[nCntTutorial].pos = BLOCK2_POS;
			g_aTutoloal[nCntTutorial].fWidth = BLOCK_WIDTH;
			g_aTutoloal[nCntTutorial].fHeight = BLOCK_HEIGHT;
			g_aTutoloal[nCntTutorial].bDisp = false;
			break;

		case TUTORIALTYPE_BLOCK3:	// ブロック説明
			g_aTutoloal[nCntTutorial].type = TUTORIALTYPE_BLOCK3;
			g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_WIDTH;
			g_aTutoloal[nCntTutorial].pos = BLOCK3_POS;
			g_aTutoloal[nCntTutorial].fWidth = BLOCK_WIDTH;
			g_aTutoloal[nCntTutorial].fHeight = BLOCK_HEIGHT;
			g_aTutoloal[nCntTutorial].bDisp = false;
			break;

		case TUTORIALTYPE_BLOCK4:	// ブロック説明
			g_aTutoloal[nCntTutorial].type = TUTORIALTYPE_BLOCK4;
			g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_HEIGHT;
			g_aTutoloal[nCntTutorial].pos = BLOCK4_POS;
			g_aTutoloal[nCntTutorial].fWidth = BLOCK_WIDTH;
			g_aTutoloal[nCntTutorial].fHeight = BLOCK_HEIGHT;
			g_aTutoloal[nCntTutorial].bDisp = false;
			break;

		case TUTORIALTYPE_BLOCK5:	// ブロック説明
			g_aTutoloal[nCntTutorial].type = TUTORIALTYPE_BLOCK5;
			g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_HEIGHT;
			g_aTutoloal[nCntTutorial].pos = BLOCK5_POS;
			g_aTutoloal[nCntTutorial].fWidth = BLOCK_WIDTH;
			g_aTutoloal[nCntTutorial].fHeight = BLOCK_HEIGHT;
			g_aTutoloal[nCntTutorial].bDisp = true;
			break;

		case TUTORIALTYPE_ENTER:	// Enter
			g_aTutoloal[nCntTutorial].type = TUTORIALTYPE_ENTER;
			g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_BLINKING;
			g_aTutoloal[nCntTutorial].pos = ENTER_POS;
			g_aTutoloal[nCntTutorial].fWidth = ENTER_WIDTH;
			g_aTutoloal[nCntTutorial].fHeight = ENTER_HEIGHT;
			g_aTutoloal[nCntTutorial].bDisp = true;
			break;
		}
		// 頂点座標の設定
		pVtx[0].pos = D3DXVECTOR3(g_aTutoloal[nCntTutorial].pos.x - g_aTutoloal[nCntTutorial].fWidth, g_aTutoloal[nCntTutorial].pos.y - g_aTutoloal[nCntTutorial].fHeight, 0.0f);
		pVtx[1].pos = D3DXVECTOR3(g_aTutoloal[nCntTutorial].pos.x + g_aTutoloal[nCntTutorial].fWidth, g_aTutoloal[nCntTutorial].pos.y - g_aTutoloal[nCntTutorial].fHeight, 0.0f);
		pVtx[2].pos = D3DXVECTOR3(g_aTutoloal[nCntTutorial].pos.x - g_aTutoloal[nCntTutorial].fWidth, g_aTutoloal[nCntTutorial].pos.y + g_aTutoloal[nCntTutorial].fHeight, 0.0f);
		pVtx[3].pos = D3DXVECTOR3(g_aTutoloal[nCntTutorial].pos.x + g_aTutoloal[nCntTutorial].fWidth, g_aTutoloal[nCntTutorial].pos.y + g_aTutoloal[nCntTutorial].fHeight, 0.0f);
		
		// 頂点カラーの設定
		pVtx[0].col = g_aTutoloal[nCntTutorial].col;
		pVtx[1].col = g_aTutoloal[nCntTutorial].col;
		pVtx[2].col = g_aTutoloal[nCntTutorial].col;
		pVtx[3].col = g_aTutoloal[nCntTutorial].col;

		// rhwの設定
		pVtx[0].rhw = 1.0f;
		pVtx[1].rhw = 1.0f;
		pVtx[2].rhw = 1.0f;
		pVtx[3].rhw = 1.0f;

		// テクスチャ座標の設定
		pVtx[0].tex = D3DXVECTOR2(0.0f, 0.0f);
		pVtx[1].tex = D3DXVECTOR2(1.0f, 0.0f);
		pVtx[2].tex = D3DXVECTOR2(0.0f, 1.0f);
		pVtx[3].tex = D3DXVECTOR2(1.0f, 1.0f);
	}
	// 頂点バッファをアンロック
	g_pVtxBuffTutorial->Unlock();

	PlaySound(BGM_TUTORIAL);
}

//========================================================================
// チュートリアルの終了処理
//========================================================================
void UninitTutorial(void)
{
	//// BGMの停止
	//StopSound();

	// バイブレーションの停止
	StopVibration();

	// テクスチャの破棄
	for (int nCntTutorial = RESET_DATA; nCntTutorial < NUM_TUTORIAL; nCntTutorial++)
	{
		if (g_apTextureTutorial[nCntTutorial] != NULL)
		{
			g_apTextureTutorial[nCntTutorial]->Release();
			g_apTextureTutorial[nCntTutorial] = NULL;
		}
	}

	// 頂点バッファの破棄
	if (g_pVtxBuffTutorial != NULL)
	{
		g_pVtxBuffTutorial->Release();
		g_pVtxBuffTutorial = NULL;
	}
}

//========================================================================
// チュートリアルの更新処理
//========================================================================
void UpdateTutorial(void)
{
	// 現在のフェードの状態を管理
	FADE fade = GetFade();

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffTutorial->Lock(0, 0, (void**)&pVtx, 0);
	
	for (int nCntTutorial = RESET_DATA; nCntTutorial < NUM_TUTORIAL; nCntTutorial++, pVtx += 4)
	{
		g_aTutoloal[nCntTutorial].nCntSize++;

		switch (g_aTutoloal[nCntTutorial].mode)
		{
		case TUTORIALMODE_NONE:	// 通常状態

			break;

		case TUTORIALMODE_WIDTH:	// 横長になる
			g_aTutoloal[nCntTutorial].fWidth += DIS_WIDTH;
			g_aTutoloal[nCntTutorial].fHeight += ADD_HEIGHT;
			if (g_aTutoloal[nCntTutorial].nCntSize >= WIDTH_SWITCH)
			{
				g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_HEIGHT;
				g_aTutoloal[nCntTutorial].nCntSize = RESET_DATA;
			}
			break;

		case TUTORIALMODE_HEIGHT:	// 縦長になる
			g_aTutoloal[nCntTutorial].fWidth += ADD_WIDTH;
			g_aTutoloal[nCntTutorial].fHeight += DIS_HEIGHT;
			if (g_aTutoloal[nCntTutorial].nCntSize >= HEIGHT_SWITCH)
			{
				g_aTutoloal[nCntTutorial].mode = TUTORIALMODE_WIDTH;
				g_aTutoloal[nCntTutorial].nCntSize = RESET_DATA;
			}
			break;

		case TUTORIALMODE_BLINKING:	// 点滅
			if (g_aTutoloal[nCntTutorial].nCntSize >= BLINKING_SWITCH)
			{
				g_aTutoloal[nCntTutorial].bDisp = g_aTutoloal[nCntTutorial].bDisp ^ XOR_ONE;
				g_aTutoloal[nCntTutorial].nCntSize = RESET_DATA;
			}
			break;

		case TUTORIALMODE_BLINKING1:	// 高速点滅
			if (g_aTutoloal[nCntTutorial].nCntSize >= BLINKING1_SWITCH && fade == FADE_NONE)
			{
				g_aTutoloal[nCntTutorial].bDisp = g_aTutoloal[nCntTutorial].bDisp ^ XOR_ONE;
				g_aTutoloal[nCntTutorial].nCntSize = RESET_DATA;
			}
			else if (fade != FADE_NONE)
			{
				g_aTutoloal[nCntTutorial].bDisp = true;
			}
			// 頂点カラーの設定
			pVtx[0].col = COLOR_CHEESE;
			pVtx[1].col = COLOR_CHEESE;
			pVtx[2].col = COLOR_CHEESE;
			pVtx[3].col = COLOR_CHEESE;
			break;
		}

		// 頂点座標の設定
		pVtx[0].pos = D3DXVECTOR3(g_aTutoloal[nCntTutorial].pos.x - g_aTutoloal[nCntTutorial].fWidth, g_aTutoloal[nCntTutorial].pos.y - g_aTutoloal[nCntTutorial].fHeight, 0.0f);
		pVtx[1].pos = D3DXVECTOR3(g_aTutoloal[nCntTutorial].pos.x + g_aTutoloal[nCntTutorial].fWidth, g_aTutoloal[nCntTutorial].pos.y - g_aTutoloal[nCntTutorial].fHeight, 0.0f);
		pVtx[2].pos = D3DXVECTOR3(g_aTutoloal[nCntTutorial].pos.x - g_aTutoloal[nCntTutorial].fWidth, g_aTutoloal[nCntTutorial].pos.y + g_aTutoloal[nCntTutorial].fHeight, 0.0f);
		pVtx[3].pos = D3DXVECTOR3(g_aTutoloal[nCntTutorial].pos.x + g_aTutoloal[nCntTutorial].fWidth, g_aTutoloal[nCntTutorial].pos.y + g_aTutoloal[nCntTutorial].fHeight, 0.0f);
	}
	// アンロック
	g_pVtxBuffTutorial->Unlock();

	if (fade == FADE_NONE && g_tutorialState == TUTORIALSTATE_NONE)
	{
		if ((GetKeyboardTrigger(DIK_RETURN) == true || GetJoypadTrigger(JOYKEY_A) == true || GetJoypadTrigger(JOYKEY_START) == true))
		{ // ENTERキー / Aボタン / STARTボタンが押された場合、ゲーム画面に遷移
			g_aTutoloal[TUTORIALTYPE_ENTER].mode = TUTORIALMODE_BLINKING1;
			g_tutorialState = TUTORIALSTATE_START;
			PlaySound(SE_ENTER);
			SetVibration(10000, 100000, 10);
		}
	}
	else if (fade == FADE_NONE && g_tutorialState == TUTORIALSTATE_START)
	{
		g_nCounterState++;
		if (g_nCounterState >= GAME_START)
		{
			SetFade(MODE_GAME);
		}
	}
}

//========================================================================
// チュートリアルの描画処理
//========================================================================
void DrawTutorial(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, g_pVtxBuffTutorial, 0, sizeof(VERTEX_2D));

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_2D);

	for (int nCntTutorial = RESET_DATA; nCntTutorial < NUM_TUTORIAL; nCntTutorial++)
	{
		if (g_aTutoloal[nCntTutorial].bDisp == true)
		{
			// テクスチャの設定
			pDevice->SetTexture(0, g_apTextureTutorial[nCntTutorial]);
			// ポリゴンの描画
			pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, nCntTutorial * 4, 2);
		}
	}
}
