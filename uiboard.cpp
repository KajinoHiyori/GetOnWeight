//========================================================================
// 
// シューティングゲーム[uiboard.cpp]
//
//========================================================================
#include "main.h"
#include "uiboard.h"
#include "color.h"
#include "life.h"
#include "timer.h"

// スコアボードに表示するテクスチャの種類
typedef enum
{
	UITYPE_BOARD = RESET_DATA,	// 背景
	UITYPE_LIFE,				// 体力
	UITYPE_STOCK,				// 残機
	UITYPE_TIME,				// 時間
	UITYPE_SCORE,				// スコア
	UITYPE_MAX
}UITYPE;

// マクロ定義
#define NUM_UIBOARD		(UITYPE_MAX)	// スコアボードに表示するテクスチャ数
#define BOARD_HEIGHT	(160.0f)	// ボードの縦
#define TEXT_ABOVE		(6.0f)		// テキストの上端
#define TEXT_BELOW		(34.0f)		// テキストの下端
#define LIFE_LEFT		(414.0f)	// 体力左端
#define LIFE_RIGHT		(482.0f)	// 体力右端
#define STOCK_LEFT		(129.0f)	// 残機左端
#define STOCK_RIGHT		(222.0f)	// 残機右端
#define TIME_LEFT		(606.0f)	// 時間左端
#define TIME_RIGHT		(674.0f)	// 時間右端
#define SCORE_LEFT		(924.0f)	// スコア左端
#define SCORE_RIGHT		(1017.0f)	// スコア右端

// テクスチャの読み込み
const char* c_apFilenameUI[NUM_UIBOARD] =
{
	"data\\TEXTURE\\UI_Board.png",	// [UIBOARD_TYPE_BOARD]
	"data\\TEXTURE\\UI_Life.png",	// [UIBOARD_TYPE_LIFE]
	"data\\TEXTURE\\UI_Stock.png",	// [UITYPE_STOCK]
	"data\\TEXTURE\\UI_Time.png",	// [UITYPE_TIME]
	"data\\TEXTURE\\UI_Score.png"	// [UITYPE_SCORE]
};

// グローバル変数
LPDIRECT3DTEXTURE9 g_apTextureUIBoard[NUM_UIBOARD] = {};	// テクスチャへのポインタ
LPDIRECT3DVERTEXBUFFER9 g_pVtxBuffUIBoard = NULL; // 頂点バッファへのポインタ

//========================================================================
// 背景の初期化処理
//========================================================================
void InitUIBoard(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// テクスチャの読み込み
	for (int nCntUI = RESET_DATA; nCntUI < NUM_UIBOARD; nCntUI++)
	{
		D3DXCreateTextureFromFile(pDevice, c_apFilenameUI[nCntUI], &g_apTextureUIBoard[nCntUI]);
	}

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_2D) * 4 * NUM_UIBOARD,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_2D,
		D3DPOOL_MANAGED,
		&g_pVtxBuffUIBoard,
		NULL);

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffUIBoard->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntUI = RESET_DATA; nCntUI < NUM_UIBOARD; nCntUI++, pVtx += 4)
	{
		switch (nCntUI)
		{
		case UITYPE_BOARD:	// 背景
			// 頂点座標の設定
			pVtx[0].pos = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
			pVtx[1].pos = D3DXVECTOR3(SCREEN_WIDTH, 0.0f, 0.0f);
			pVtx[2].pos = D3DXVECTOR3(0.0f, BOARD_HEIGHT, 0.0f);
			pVtx[3].pos = D3DXVECTOR3(SCREEN_WIDTH, BOARD_HEIGHT, 0.0f);
			// 頂点カラーの設定
			pVtx[0].col = COLOR_WHITE;
			pVtx[1].col = COLOR_WHITE;
			pVtx[2].col = COLOR_WHITE;
			pVtx[3].col = COLOR_WHITE;
			break;

		case UITYPE_LIFE:	// 体力
			// 頂点座標の設定
			pVtx[0].pos = D3DXVECTOR3(LIFE_LEFT, TEXT_ABOVE, 0.0f);
			pVtx[1].pos = D3DXVECTOR3(LIFE_RIGHT, TEXT_ABOVE, 0.0f);
			pVtx[2].pos = D3DXVECTOR3(LIFE_LEFT, TEXT_BELOW, 0.0f);
			pVtx[3].pos = D3DXVECTOR3(LIFE_RIGHT, TEXT_BELOW, 0.0f);
			// 頂点カラーの設定
			pVtx[0].col = COLOR_LETTUCE;
			pVtx[1].col = COLOR_LETTUCE;
			pVtx[2].col = COLOR_LETTUCE;
			pVtx[3].col = COLOR_LETTUCE;
			break;

		case UITYPE_STOCK:	// 残機
			// 頂点座標の設定
			pVtx[0].pos = D3DXVECTOR3(STOCK_LEFT, TEXT_ABOVE, 0.0f);
			pVtx[1].pos = D3DXVECTOR3(STOCK_RIGHT, TEXT_ABOVE, 0.0f);
			pVtx[2].pos = D3DXVECTOR3(STOCK_LEFT, TEXT_BELOW, 0.0f);
			pVtx[3].pos = D3DXVECTOR3(STOCK_RIGHT, TEXT_BELOW, 0.0f);
			// 頂点カラーの設定
			pVtx[0].col = COLOR_LETTUCE;
			pVtx[1].col = COLOR_LETTUCE;
			pVtx[2].col = COLOR_LETTUCE;
			pVtx[3].col = COLOR_LETTUCE;
			break;

		case UITYPE_TIME:	// 時間
			// 頂点座標の設定
			pVtx[0].pos = D3DXVECTOR3(TIME_LEFT, TEXT_ABOVE, 0.0f);
			pVtx[1].pos = D3DXVECTOR3(TIME_RIGHT, TEXT_ABOVE, 0.0f);
			pVtx[2].pos = D3DXVECTOR3(TIME_LEFT, TEXT_BELOW, 0.0f);
			pVtx[3].pos = D3DXVECTOR3(TIME_RIGHT, TEXT_BELOW, 0.0f);
			// 頂点カラーの設定
			pVtx[0].col = COLOR_LETTUCE;
			pVtx[1].col = COLOR_LETTUCE;
			pVtx[2].col = COLOR_LETTUCE;
			pVtx[3].col = COLOR_LETTUCE;
			break;

		case UITYPE_SCORE:	// スコア
		// 頂点座標の設定
			pVtx[0].pos = D3DXVECTOR3(SCORE_LEFT, TEXT_ABOVE, 0.0f);
			pVtx[1].pos = D3DXVECTOR3(SCORE_RIGHT, TEXT_ABOVE, 0.0f);
			pVtx[2].pos = D3DXVECTOR3(SCORE_LEFT, TEXT_BELOW, 0.0f);
			pVtx[3].pos = D3DXVECTOR3(SCORE_RIGHT, TEXT_BELOW, 0.0f);
			// 頂点カラーの設定
			pVtx[0].col = COLOR_LETTUCE;
			pVtx[1].col = COLOR_LETTUCE;
			pVtx[2].col = COLOR_LETTUCE;
			pVtx[3].col = COLOR_LETTUCE;
			break;
		}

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
	g_pVtxBuffUIBoard->Unlock();
}

//========================================================================
// 背景の終了処理
//========================================================================
void UninitUIBoard(void)
{
	// テクスチャの破棄
	
	for (int nCntUI = RESET_DATA; nCntUI < NUM_UIBOARD; nCntUI++)
	{
		if (g_apTextureUIBoard[nCntUI] != NULL)
		{
			g_apTextureUIBoard[nCntUI]->Release();
			g_apTextureUIBoard[nCntUI] = NULL;
		}
	}

	// 頂点バッファの破棄
	if (g_pVtxBuffUIBoard != NULL)
	{
		g_pVtxBuffUIBoard->Release();
		g_pVtxBuffUIBoard = NULL;
	}
}

//========================================================================
// 背景の更新処理
//========================================================================
void UpdateUIBoard(void)
{
	
}

//========================================================================
// 背景の描画処理
//========================================================================
void DrawUIBoard(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, g_pVtxBuffUIBoard, 0, sizeof(VERTEX_2D));

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_2D);

	for (int nCntUI = RESET_DATA; nCntUI < NUM_UIBOARD; nCntUI++)
	{
		// テクスチャの設定
		pDevice->SetTexture(0, g_apTextureUIBoard[nCntUI]);

		// ポリゴンの描画
		pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, nCntUI * 4, 2);
	}
}
