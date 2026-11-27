//========================================================================
// 
// 2Dアクション[bg.cpp]
//
//========================================================================
#include "main.h"
#include "bg.h"
#include "color.h"

// マクロ定義
#define NUM_BG			(1)			// レイヤー数
#define WIDTH_MIN		(645.0f)	// 幅の最小
#define HEIGHT_MIN		(365.0f)	// 高さの最小
#define SIZE_SWITCH		(20)		// サイズの切り替え
#define ADD_WIDTH		(0.25f)			// サイズ変更の拡縮
#define ADD_HEIGHT		(0.25f)			// サイズ変更
#define DIS_WIDTH		(-0.25f)			// サイズ変更の拡縮
#define DIS_HEIGHT		(-0.25f)			// サイズ変更

// 背景の種類
typedef enum
{
	BGTYPE_MAIN = 0,	// メイン背景
	BGTYPE_MAX
}BGTYPE;

// タイトル演出の管理
typedef enum
{
	BGMODE_NONE = 0,	// 通常
	BGMODE_WIDTH,		// 横長
	BGMODE_HEIGHT,		// 縦長
	BGMODE_MAX
}BGMODE;

// 背景の構造体
typedef struct
{
	D3DXVECTOR3 pos;	// 位置
	BGMODE mode;		// 演出
	float fWidth;		// 幅
	float fHeight;		// 高さ
	int nCounterAnim;	// アニメーションカウンター
}BG;

// グローバル変数
LPDIRECT3DTEXTURE9 g_apTextureBG[NUM_BG] = {};	// テクスチャへのポインタ
LPDIRECT3DVERTEXBUFFER9 g_pVtxBuffBG = NULL; // 頂点バッファへのポインタ
BG g_aBG[NUM_BG];	// 背景の情報

//========================================================================
// 背景の初期化処理
//========================================================================
void InitBG(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// テクスチャの読み込み
	D3DXCreateTextureFromFile(pDevice,"data\\TEXTURE\\bg_000.png",&g_apTextureBG[BGTYPE_MAIN]);

	// 初期化
	for (int nCntBG = RESET_DATA; nCntBG < NUM_BG; nCntBG++)
	{
		g_aBG[nCntBG].pos = D3DXVECTOR3(WIDTH_MIN, HEIGHT_MIN, 0.0f);
		g_aBG[nCntBG].mode = BGMODE_WIDTH;
		g_aBG[nCntBG].nCounterAnim = RESET_DATA;
		g_aBG[nCntBG].fWidth = WIDTH_MIN;
		g_aBG[nCntBG].fHeight = HEIGHT_MIN;
	}

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_2D) * 4 * NUM_BG,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_2D,
		D3DPOOL_MANAGED,
		&g_pVtxBuffBG,
		NULL);

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffBG->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntBG = RESET_DATA; nCntBG < NUM_BG; nCntBG++)
	{
		// 頂点座標の設定
		pVtx[0].pos = D3DXVECTOR3(g_aBG[nCntBG].pos.x - g_aBG[nCntBG].fWidth, g_aBG[nCntBG].pos.y - g_aBG[nCntBG].fHeight, 0.0f);
		pVtx[1].pos = D3DXVECTOR3(g_aBG[nCntBG].pos.x + g_aBG[nCntBG].fWidth, g_aBG[nCntBG].pos.y - g_aBG[nCntBG].fHeight, 0.0f);
		pVtx[2].pos = D3DXVECTOR3(g_aBG[nCntBG].pos.x - g_aBG[nCntBG].fWidth, g_aBG[nCntBG].pos.y + g_aBG[nCntBG].fHeight, 0.0f);
		pVtx[3].pos = D3DXVECTOR3(g_aBG[nCntBG].pos.x + g_aBG[nCntBG].fWidth, g_aBG[nCntBG].pos.y + g_aBG[nCntBG].fHeight, 0.0f);

		// rhwの設定
		pVtx[0].rhw = 1.0f;
		pVtx[1].rhw = 1.0f;
		pVtx[2].rhw = 1.0f;
		pVtx[3].rhw = 1.0f;

		// 頂点カラーの設定
		pVtx[0].col = COLOR_WHITE;
		pVtx[1].col = COLOR_WHITE;
		pVtx[2].col = COLOR_WHITE;
		pVtx[3].col = COLOR_WHITE;

		// テクスチャ座標の設定
		pVtx[0].tex = D3DXVECTOR2(0.0f, 0.0f);
		pVtx[1].tex = D3DXVECTOR2(1.0f, 0.0f);
		pVtx[2].tex = D3DXVECTOR2(0.0f, 1.0f);
		pVtx[3].tex = D3DXVECTOR2(1.0f, 1.0f);

		pVtx += 4;
	}
	// 頂点バッファをアンロック
	g_pVtxBuffBG->Unlock();
}

//========================================================================
// 背景の終了処理
//========================================================================
void UninitBG(void)
{
	// テクスチャの破棄
	for (int nCntBG = RESET_DATA; nCntBG < NUM_BG; nCntBG++)
	{
		if (g_apTextureBG[nCntBG] != NULL)
		{
			g_apTextureBG[nCntBG]->Release();
			g_apTextureBG[nCntBG] = NULL;
		}
	}

	// 頂点バッファの破棄
	if (g_pVtxBuffBG != NULL)
	{
		g_pVtxBuffBG->Release();
		g_pVtxBuffBG = NULL;
	}
}

//========================================================================
// 背景の更新処理
//========================================================================
void UpdateBG(void)
{
	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffBG->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntBG = RESET_DATA; nCntBG < NUM_BG; nCntBG++, pVtx+= 4)
	{
		g_aBG[nCntBG].nCounterAnim++;
	
		switch (g_aBG[nCntBG].mode)
		{
		case BGMODE_NONE:	// 通常状態

			break;

		case BGMODE_WIDTH:	// 横長になる
			g_aBG[nCntBG].fWidth += DIS_WIDTH;
			g_aBG[nCntBG].fHeight += ADD_HEIGHT;
			if (g_aBG[nCntBG].nCounterAnim >= SIZE_SWITCH)
			{
				g_aBG[nCntBG].mode = BGMODE_HEIGHT;
				g_aBG[nCntBG].nCounterAnim = RESET_DATA;
			}
			break;

		case BGMODE_HEIGHT:	// 縦長になる
			g_aBG[nCntBG].fWidth += ADD_WIDTH;
			g_aBG[nCntBG].fHeight += DIS_HEIGHT;
			if (g_aBG[nCntBG].nCounterAnim >= SIZE_SWITCH)
			{
				g_aBG[nCntBG].mode = BGMODE_WIDTH;
				g_aBG[nCntBG].nCounterAnim = RESET_DATA;
			}
			break;
		}

		// 頂点座標の設定
		pVtx[0].pos = D3DXVECTOR3(g_aBG[nCntBG].pos.x - g_aBG[nCntBG].fWidth, g_aBG[nCntBG].pos.y - g_aBG[nCntBG].fHeight, 0.0f);
		pVtx[1].pos = D3DXVECTOR3(g_aBG[nCntBG].pos.x + g_aBG[nCntBG].fWidth, g_aBG[nCntBG].pos.y - g_aBG[nCntBG].fHeight, 0.0f);
		pVtx[2].pos = D3DXVECTOR3(g_aBG[nCntBG].pos.x - g_aBG[nCntBG].fWidth, g_aBG[nCntBG].pos.y + g_aBG[nCntBG].fHeight, 0.0f);
		pVtx[3].pos = D3DXVECTOR3(g_aBG[nCntBG].pos.x + g_aBG[nCntBG].fWidth, g_aBG[nCntBG].pos.y + g_aBG[nCntBG].fHeight, 0.0f);
	}
	// 頂点バッファをアンロック
	g_pVtxBuffBG->Unlock();
}

//========================================================================
// 背景の描画処理
//========================================================================
void DrawBG(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, g_pVtxBuffBG, 0, sizeof(VERTEX_2D));

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_2D);

	for (int nCntBG = RESET_DATA; nCntBG < NUM_BG; nCntBG++)
	{
		// テクスチャの設定
		pDevice->SetTexture(0, g_apTextureBG[nCntBG]);

		// ポリゴンの描画
		pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, nCntBG * 4, 2);
	}
}
