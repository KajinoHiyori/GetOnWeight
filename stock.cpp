//========================================================================
// 
// シューティングゲーム[stock.cpp]
// 
//========================================================================
#include "main.h"
#include "stock.h"
#include "player.h"

// マクロ定義
#define STOCK_ABOVE		(35.0f)						// 残基の上端
#define STOCK_SIZE		(40)						// 残基のサイズ
#define STOCK_BELOW		(STOCK_ABOVE +STOCK_SIZE)	// 残基の下端575.0f
#define STOCK_LEFT		(135.0f)					// 残基の左端
#define DISP_STOCK		(PLAYER_STOCK - 1)			// 残基数
#define ANIM_WIDTH		(0.5f)						// アニメーションの幅
#define ANIM_INTERVAL	(19)						// アニメーション切り替え間隔

// 残機構造体
typedef struct
{
	bool g_bDisp;	// 表示状態の切り替え
	int nCounterAnim;			// アニメーションカウンター
	int nPatternAnim;			// パターンナンバー
}Stock;

// グローバル変数
LPDIRECT3DTEXTURE9 g_pTextureStock = NULL;
LPDIRECT3DVERTEXBUFFER9 g_pVtxBuffStock = NULL;
D3DXVECTOR3 g_posStock;		// 残機の位置
Stock g_aStock[DISP_STOCK];

//========================================================================
// 残機の初期化処理
//========================================================================
void InitStock(void)
{
	LPDIRECT3DDEVICE9 pDevice;

	// デバイスの取得
	pDevice = GetDevice();
	// テクスチャの読み込み
	D3DXCreateTextureFromFile(pDevice, "data\\TEXTURE\\stock_000.png", &g_pTextureStock);
	
	g_posStock = D3DXVECTOR3(STOCK_LEFT, STOCK_ABOVE, 0.0f);
	
	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_2D) * 4 * DISP_STOCK,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_2D,
		D3DPOOL_MANAGED,
		&g_pVtxBuffStock,
		NULL);

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffStock->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntStock = RESET_DATA; nCntStock < DISP_STOCK; nCntStock++)
	{
		g_aStock[nCntStock].nCounterAnim = RESET_DATA;
		g_aStock[nCntStock].nPatternAnim = nCntStock;
		g_aStock[nCntStock].g_bDisp = true;
	}

	for (int nCntStock = RESET_DATA; nCntStock < DISP_STOCK; nCntStock++)
	{
		// 位置の設定
		pVtx[0].pos.x = g_posStock.x + nCntStock * STOCK_SIZE;
		pVtx[0].pos.y = g_posStock.y;
		pVtx[0].pos.z = g_posStock.z;
		pVtx[1].pos.x = g_posStock.x + nCntStock * STOCK_SIZE + STOCK_SIZE;
		pVtx[1].pos.y = g_posStock.y;
		pVtx[1].pos.z = g_posStock.z;
		pVtx[2].pos.x = g_posStock.x + nCntStock * STOCK_SIZE;
		pVtx[2].pos.y = g_posStock.y + STOCK_SIZE;
		pVtx[2].pos.z = g_posStock.z;
		pVtx[3].pos.x = g_posStock.x + nCntStock * STOCK_SIZE + STOCK_SIZE;
		pVtx[3].pos.y = g_posStock.y + STOCK_SIZE;
		pVtx[3].pos.z = g_posStock.z;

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
		pVtx[0].tex = D3DXVECTOR2(nCntStock * ANIM_WIDTH, 0.0f);
		pVtx[1].tex = D3DXVECTOR2(nCntStock * ANIM_WIDTH + ANIM_WIDTH, 0.0f);
		pVtx[2].tex = D3DXVECTOR2(nCntStock * ANIM_WIDTH, 1.0f);
		pVtx[3].tex = D3DXVECTOR2(nCntStock * ANIM_WIDTH + ANIM_WIDTH, 1.0f);

		pVtx += 4;
	}
	// 頂点バッファをアンロック
	g_pVtxBuffStock->Unlock();
}

//========================================================================
// 残機の終了処理
//========================================================================
void UninitStock(void)
{
	// テクスチャの破棄
	if (g_pTextureStock != NULL)
	{
		g_pTextureStock->Release();
		g_pTextureStock = NULL;
	}
	
	// 頂点バッファの破棄
	if (g_pVtxBuffStock != NULL)
	{
		g_pVtxBuffStock->Release();
		g_pVtxBuffStock = NULL;
	}
}

//========================================================================
// 残機の更新処理
//========================================================================
void UpdateStock(void)
{
	Player* pPlayer = GetPlayer();
	
	switch (pPlayer->nStock)
	{
	case PLAYER_STOCK:	// ストックがある
		g_aStock[0].g_bDisp = true;
		g_aStock[1].g_bDisp = true;
		break;

	case PLAYER_STOCK - 1:	// 残基1
		g_aStock[0].g_bDisp = true;
		g_aStock[1].g_bDisp = false;
		break;

	case 1:	// 残機0
		g_aStock[0].g_bDisp = false;
		g_aStock[1].g_bDisp = false;
		break;
	}	
	// 残機がなくなった場合、全てを非表示にする
	if (pPlayer->nStock <= 1)
	{
		g_aStock[0].g_bDisp = false;
		g_aStock[1].g_bDisp = false;
	}
	
	// アニメーションを管理
	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffStock->Lock(0, 0, (void**)&pVtx, 0);
	for (int nCntStock = RESET_DATA; nCntStock < DISP_STOCK; nCntStock++, pVtx += 4)
	{

		// アニメーションの切り替え
		g_aStock[nCntStock].nCounterAnim++;
		if (g_aStock[nCntStock].nCounterAnim % ANIM_INTERVAL == RESET_DATA)
		{
			g_aStock[nCntStock].nPatternAnim++;
			g_aStock[nCntStock].nCounterAnim = RESET_DATA;
		}
		// テクスチャ座標の設定
		pVtx[0].tex = D3DXVECTOR2((float)g_aStock[nCntStock].nPatternAnim * ANIM_WIDTH, 0.0f);
		pVtx[1].tex = D3DXVECTOR2((float)g_aStock[nCntStock].nPatternAnim * ANIM_WIDTH + ANIM_WIDTH, 0.0f);
		pVtx[2].tex = D3DXVECTOR2((float)g_aStock[nCntStock].nPatternAnim * ANIM_WIDTH, 1.0f);
		pVtx[3].tex = D3DXVECTOR2((float)g_aStock[nCntStock].nPatternAnim * ANIM_WIDTH + ANIM_WIDTH, 1.0f);

	}
	// 頂点バッファをアンロック
	g_pVtxBuffStock->Unlock();

}

//========================================================================
// 残機の描画処理
//========================================================================
void DrawStock(void)
{
	Player* pPlayer = GetPlayer();

	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, g_pVtxBuffStock, 0, sizeof(VERTEX_2D));

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_2D);

	for (int nCntStock = 0; nCntStock < DISP_STOCK; nCntStock++)
	{ 
		if (g_aStock[nCntStock].g_bDisp == true)
		{
			// テクスチャの設定
			pDevice->SetTexture(0, g_pTextureStock);
			// ポリゴンの描画
			pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, nCntStock * 4, 2);
		}
	}
}
