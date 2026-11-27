//========================================================================
// 
// 2Dアクション[result.cpp]
//
//========================================================================
#include "main.h"
#include "fade.h"
#include "result.h"
#include "input.h"
#include "sound.h"
#include "ranking_num.h"
#include "score.h"
#include "color.h"

// マクロ定義
#define NUM_RESULT			(RESULTTYPE_MAX)	// リザルトのレイヤー数
#define NEXT_MODE			(300)			// 次のモードへの遷移時間
#define SWICHING		(15)		// 拡縮の切り替え間隔
#define SIZE_CHANGE		(0.5f)		// サイズ変更
#define WIDTH			(650.0f)	// 幅
#define HEIGHT			(370.0f)	// 高さ

// テクスチャの読み込み
const char* c_apFilenameResult[NUM_RESULT] =
{
	"data\\TEXTURE\\result_000.png",	// [RESULTTYPE_GAMEOVER]
	"data\\TEXTURE\\result_001.png",	// [RESULTTYPE_CLEAR]
};

// グローバル変数
LPDIRECT3DTEXTURE9 g_apTextureResult[NUM_RESULT] = {};	// テクスチャへのポインタ
LPDIRECT3DVERTEXBUFFER9 g_pVtxBuffResult = NULL; // 頂点バッファへのポインタ
RESULTTYPE  g_resultType;	// リザルトに表示するテクスチャ
D3DXVECTOR3 g_Pos;	// 位置
int g_nSizeChange;	// サイズ変更
bool g_bSwiching;	// サイズ切り替え
float g_fWidth;		// 幅
float g_fHeight;	// 高さ
int g_nNextMode;	// ランキング画面への遷移

//========================================================================
// リザルトの初期化処理
//========================================================================
void InitResult(void)
{
	StopVibration();
	StopSound();

	// サイズ変更を管理
	g_Pos = D3DXVECTOR3(640.0f, 360.0f, 0.0f);
	g_nSizeChange = RESET_DATA;
	g_bSwiching = true;	// trueで横長に、falseで縦長に
	g_fWidth = WIDTH;
	g_fHeight = HEIGHT;

	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// テクスチャの読み込み
	for (int nCntResult = RESET_DATA; nCntResult < NUM_RESULT; nCntResult++)
	{
		D3DXCreateTextureFromFile(pDevice, c_apFilenameResult[nCntResult], &g_apTextureResult[nCntResult]);
	}

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_2D) * 4,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_2D,
		D3DPOOL_MANAGED,
		&g_pVtxBuffResult,
		NULL);

	// 初期化
	g_nNextMode = RESET_DATA;			// リザルト画面への遷移

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffResult->Lock(0, 0, (void**)&pVtx, 0);

	// 頂点座標の設定
	pVtx[0].pos = D3DXVECTOR3(g_Pos.x - g_fWidth, g_Pos.y - g_fHeight, 0.0f);
	pVtx[1].pos = D3DXVECTOR3(g_Pos.x + g_fWidth, g_Pos.y - g_fHeight, 0.0f);
	pVtx[2].pos = D3DXVECTOR3(g_Pos.x - g_fWidth, g_Pos.y + g_fHeight, 0.0f);
	pVtx[3].pos = D3DXVECTOR3(g_Pos.x + g_fWidth, g_Pos.y + g_fHeight, 0.0f);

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

	// 頂点カラーの設定
	pVtx[0].col = COLOR_WHITE;
	pVtx[1].col = COLOR_WHITE;
	pVtx[2].col = COLOR_WHITE;
	pVtx[3].col = COLOR_WHITE;

	// 頂点バッファをアンロック
	g_pVtxBuffResult->Unlock();

	if (g_resultType == RESULTTYPE_CLEAR)
	{
		PlaySound(BGM_CLEAR);
	}
	else
	{
		PlaySound(BGM_GAMEOVER);
	}
}

//========================================================================
// リザルトの終了処理
//========================================================================
void UninitResult(void)
{
	// BGMの停止
	StopSound();

	// バイブレーションの停止
	StopVibration();

	// テクスチャの破棄
	for (int nCntResult = RESET_DATA; nCntResult < NUM_RESULT; nCntResult++)
	{
		if (g_apTextureResult[nCntResult] != NULL)
		{
			g_apTextureResult[nCntResult]->Release();
			g_apTextureResult[nCntResult] = NULL;
		}
	}

	// 頂点バッファの破棄
	if (g_pVtxBuffResult != NULL)
	{
		g_pVtxBuffResult->Release();
		g_pVtxBuffResult = NULL;
	}
}

//========================================================================
// リザルトの更新処理
//========================================================================
void UpdateResult(void)
{
	// 頂点座標の更新
	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffResult->Lock(0, 0, (void**)&pVtx, 0);

	g_nSizeChange++;

	switch (g_bSwiching)
	{
	case true:	// 横長
		g_fWidth += SIZE_CHANGE;
		g_fHeight -= SIZE_CHANGE;
		break;

	case false:	// 横長
		g_fWidth -= SIZE_CHANGE;
		g_fHeight += SIZE_CHANGE;
		break;
	}

	if (g_nSizeChange >= SWICHING)
	{
		g_bSwiching = g_bSwiching ^ XOR_ONE;
		g_nSizeChange = RESET_DATA;
	}
	// 頂点座標の設定
	pVtx[0].pos = D3DXVECTOR3(g_Pos.x - g_fWidth, g_Pos.y - g_fHeight, 0.0f);
	pVtx[1].pos = D3DXVECTOR3(g_Pos.x + g_fWidth, g_Pos.y - g_fHeight, 0.0f);
	pVtx[2].pos = D3DXVECTOR3(g_Pos.x - g_fWidth, g_Pos.y + g_fHeight, 0.0f);
	pVtx[3].pos = D3DXVECTOR3(g_Pos.x + g_fWidth, g_Pos.y + g_fHeight, 0.0f);

	g_pVtxBuffResult->Unlock();

	// 現在のフェードの状態を管理
	FADE fade = GetFade();

	if (fade == FADE_NONE)	// フェードをしていない場合
	{
		g_nNextMode++;
		if (g_nNextMode >= NEXT_MODE)
		{
			SetFade(MODE_RANKING);
		}
		else if ((GetKeyboardTrigger(DIK_RETURN) == true || GetJoypadTrigger(JOYKEY_A) == true || GetJoypadTrigger(JOYKEY_START) == true))
		{ // ENTERキー / Aボタン / STARTボタンが押された場合、ゲーム画面に遷移
			PlaySound(SE_ENTER);
			SetFade(MODE_RANKING);
			SetVibration(10000, 100000, 10);
		}
	}
}

//========================================================================
// リザルトの描画処理
//========================================================================
void DrawResult(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, g_pVtxBuffResult, 0, sizeof(VERTEX_2D));

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_2D);

	// テクスチャの設定
	pDevice->SetTexture(0, g_apTextureResult[g_resultType]);
	// ポリゴンの描画
	pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, 0, 2);	
	
}

//========================================================================
// リザルトの種類を設定
//========================================================================
void SetResultType(RESULTTYPE type)
{
	g_resultType = type;
}