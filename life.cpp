//========================================================================
// 
// シューティングゲーム[life.cpp]
// 
//========================================================================
#include "main.h"
#include "life.h"
#include "player.h"

// マクロ定義
#define LIFE_ABOVE		(35.0f)				// 体力の上端
#define LIFE_SIZE		(40)					// 体力のサイズ
#define LIFE_BELOW		(LIFE_ABOVE +LIFE_SIZE)	// 体力の下端575.0f
#define LIFE_LEFT		(365.0f)				// 体力の左端
#define NUM_LIFETYPE	(2)						// 体力状態
#define DISP_LIFE		(PLAYER_LIFE)		// 表示する体力
#define SET_LIFE		(0.5f)					// 体力の表示管理
#define SET_EVEN		(1.0f)					// 偶数における管理
#define SET_ODD_FULL	(1.5f)					// 奇数のフルを管理
#define SET_ODD_HALF	(0.5f)					// 奇数のハーフを管理

// 体力の構造体
typedef struct
{
	bool bDisp;	// 体力があるかどうか
}Life;

// グローバル変数
LPDIRECT3DTEXTURE9 g_pTextureLife = NULL;
LPDIRECT3DVERTEXBUFFER9 g_pVtxBuffLife = NULL;
D3DXVECTOR3 g_posLife;	// 体力の位置
Life g_Life[PLAYER_LIFE];

//========================================================================
// 体力の初期化処理
//========================================================================
void InitLife(void)
{
	LPDIRECT3DDEVICE9 pDevice;
	int nCntLife;

	// デバイスの取得
	pDevice = GetDevice();
	// テクスチャの読み込み
	D3DXCreateTextureFromFile(pDevice, "data\\TEXTURE\\LifeFull.png", &g_pTextureLife);
	
	g_posLife = D3DXVECTOR3(LIFE_LEFT, LIFE_ABOVE, 0.0f);
	
	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_2D) * 4 * DISP_LIFE,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_2D,
		D3DPOOL_MANAGED,
		&g_pVtxBuffLife,
		NULL);

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffLife->Lock(0, 0, (void**)&pVtx, 0);

	for (nCntLife = RESET_DATA; nCntLife < DISP_LIFE; nCntLife++)
	{
		// 位置の設定
		pVtx[0].pos.x = g_posLife.x + nCntLife * LIFE_SIZE;
		pVtx[0].pos.y = g_posLife.y;
		pVtx[0].pos.z = g_posLife.z;
		pVtx[1].pos.x = g_posLife.x + nCntLife * LIFE_SIZE + LIFE_SIZE;
		pVtx[1].pos.y = g_posLife.y;
		pVtx[1].pos.z = g_posLife.z;
		pVtx[2].pos.x = g_posLife.x + nCntLife * LIFE_SIZE;
		pVtx[2].pos.y = g_posLife.y + LIFE_SIZE;
		pVtx[2].pos.z = g_posLife.z;
		pVtx[3].pos.x = g_posLife.x + nCntLife * LIFE_SIZE + LIFE_SIZE;
		pVtx[3].pos.y = g_posLife.y + LIFE_SIZE;
		pVtx[3].pos.z = g_posLife.z;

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

		// 体力表示の初期化
		g_Life[nCntLife].bDisp = true;

		pVtx += 4;
	}
	// 頂点バッファをアンロック
	g_pVtxBuffLife->Unlock();
}

//========================================================================
// 体力の終了処理
//========================================================================
void UninitLife(void)
{
	// テクスチャの破棄
	if (g_pTextureLife != NULL)
	{
		g_pTextureLife->Release();
		g_pTextureLife = NULL;
	}

	// 頂点バッファの破棄
	if (g_pVtxBuffLife != NULL)
	{
		g_pVtxBuffLife->Release();
		g_pVtxBuffLife = NULL;
	}
}

//========================================================================
// 体力の更新処理
//========================================================================
void UpdateLife(void)
{
	Player* pPlayer = GetPlayer();
	for (int nCntLife = RESET_DATA; nCntLife < DISP_LIFE; nCntLife++)
	{
		if (nCntLife < pPlayer->nLife)
		{
			g_Life[nCntLife].bDisp = true;
		}
		else
		{
			g_Life[nCntLife].bDisp = false;
		}
		
	}
	// 体力がなくなった場合、全てを非表示にする
	if (pPlayer->nLife <= RESET_DATA)
	{
		for (int nCntLife = RESET_DATA; nCntLife < DISP_LIFE; nCntLife++)
		{
			g_Life[nCntLife].bDisp = false;
		}
	}
}

//========================================================================
// 体力の描画処理
//========================================================================
void DrawLife(void)
{
	Player* pPlayer = GetPlayer();

	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, g_pVtxBuffLife, 0, sizeof(VERTEX_2D));

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_2D);

	for (int nCntLife = 0; nCntLife < DISP_LIFE; nCntLife++)
	{ 
		if (g_Life[nCntLife].bDisp == true)
		{
			// テクスチャの設定
			pDevice->SetTexture(0, g_pTextureLife);
			// ポリゴンの描画
			pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, nCntLife * 4, 2);
		}
	}
}
