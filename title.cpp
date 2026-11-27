//========================================================================
// 
// 2Dアクション[title.cpp]
//
//========================================================================
#include "main.h"
#include "fade.h"
#include "title.h"
#include "input.h"
#include "sound.h"
#include "ranking_num.h"
#include "score.h"
#include "color.h"

// タイトルの種類
typedef enum
{
	TITLETYPE_BG = RESET_DATA,	// タイトル背景
	TITLETYPE_FOOD1,			// 食べ物1
	TITLETYPE_FOOD2,			// 食べ物2
	TITLETYPE_FOOD3,			// 食べ物3
	TITLETYPE_FOOD4,			// 食べ物4
	TITLETYPE_FOOD5,			// 食べ物5
	TITLETYPE_FOOD6,			// 食べ物6
	TITLETYPE_FOOD7,			// 食べ物7
	TITLETYPE_LOGO,				// ロゴ
	TITLETYPE_ENTER,			// Press Enter
	TITLETYPE_CHARA,			// キャラクター
	TITLETYPE_CREDIT,			// クレジット
	TITLETYPE_FRAME,			// フレーム
	TITLETYPE_MAX
}TITLETYPE;

// タイトル演出の管理
typedef enum
{
	TITLEMODE_NONE = 0,		// 通常
	TITLEMODE_WIDTH,		// 横長
	TITLEMODE_HEIGHT,		// 縦長
	TITLEMODE_BLINKING,		// 点滅
	TITLEMODE_BLINKING1,	// 高速点滅
	TITLEMODE_MAX
}TITLEMODE;

// タイトルの状態
typedef enum
{
	TITLESTATE_APPEAR = 0,	// ロゴ出現状態
	TITLESTATE_NORMAL,		// 通常状態
	TITLESTATE_START,		// チュートリアルへの遷移待機
	TITLESTATE_MAX
}TITLESTATE;

// タイトルの構造体
typedef struct
{
	TITLETYPE type;		// 種類
	TITLEMODE mode;		// 演出
	D3DXVECTOR3 pos;	// 位置
	int nCntSize;		// 拡縮を管理
	float fWidth;		// 幅
	float fHeight;		// 高さ
	bool bDisp;			// 表示状態
}Title;

// マクロ定義
#define NUM_TITLE			(TITLETYPE_MAX)	// タイトルのレイヤー数
#define NEXT_MODE			(300)			// 次のモードへの遷移時間
#define ADD_WIDTH			(0.5f)			// サイズ変更の拡縮
#define ADD_HEIGHT			(0.5f)			// サイズ変更
#define DIS_WIDTH			(-0.5f)			// サイズ変更の拡縮
#define DIS_HEIGHT			(-0.5f)			// サイズ変更
#define WIDTH_SWITCH		(20)			// 縦長に切り替える
#define HEIGHT_SWITCH		(20)			// 横長に切り替える
#define BLINKING_SWITCH		(20)			// 点滅の切り替え
#define BLINKING1_SWITCH	(4)				// 点滅の切り替え(高速)
#define GAME_START			(60)			// ゲームスタート

#define BG_WIDTH		(640.0f)	// 背景の幅
#define BG_HEIGHT		(360.0f)	// 背景の縦幅
#define BG_POS			(D3DXVECTOR3(640.0f, 360.0f, 0.0f))	// 背景の位置
#define FOOD_WIDTH		(640.0f)	// 食べ物の幅
#define FOOD_HEIGHT		(45.0f)		// 食べ物の高さ
#define FOOD1_POS		(D3DXVECTOR3(640.0f, 59.0f, 0.0f))	// 食べ物1の位置
#define FOOD2_POS		(D3DXVECTOR3(640.0f, 159.0f, 0.0f))	// 食べ物2の位置
#define FOOD3_POS		(D3DXVECTOR3(640.0f, 259.0f, 0.0f))	// 食べ物3の位置
#define FOOD4_POS		(D3DXVECTOR3(640.0f, 359.0f, 0.0f))	// 食べ物4の位置
#define FOOD5_POS		(D3DXVECTOR3(640.0f, 459.0f, 0.0f))	// 食べ物5の位置
#define FOOD6_POS		(D3DXVECTOR3(640.0f, 559.0f, 0.0f))	// 食べ物6の位置
#define FOOD7_POS		(D3DXVECTOR3(640.0f, 659.0f, 0.0f))	// 食べ物7の位置
#define LOGO_WIDTH		(396.0f)	// ロゴの幅
#define LOGO_HEIGHT		(186.0f)	// ロゴの縦幅
#define LOGO_POS		(D3DXVECTOR3(640.0f, 220.0f, 0.0f))	// ロゴの位置
#define ENTER_WIDTH		(357.0f)	// Enterの幅
#define ENTER_HEIGHT	(51.0f)		// Enterの縦幅
#define ENTER_POS		(D3DXVECTOR3(640.0f, 484.0f, 0.0f))	// Enterの位置
#define CHARA_WIDTH		(128.0f)	// キャラクターの幅
#define CHARA_HEIGHT	(153.0f)	// キャラクターの縦幅
#define CHARA_POS		(D3DXVECTOR3(145.0f, 538.0f, 0.0f))	// キャラクターの位置
#define CREDIT_WIDTH	(213.0f)	// クレジットの幅
#define CREDIT_HEIGHT	(72.5f)	// クレジットの縦幅
#define CREDIT_POS		(D3DXVECTOR3(1050.0f, 620.0f, 0.0f))	// クレジットの位置
#define FRAME_WIDTH		(640.0f)	// フレームの幅
#define FRAME_HEIGHT	(360.0f)	// フレームの縦幅
#define FRAME_POS		(D3DXVECTOR3(640.0f, 360.0f, 0.0f))	// フレームの位置

// テクスチャの読み込み
const char* c_apFilenameTitle[NUM_TITLE] =
{
	"data\\TEXTURE\\title_000.png",	// [TITLETYPE_BG]
	"data\\TEXTURE\\title_001.png",	// [TITLETYPE_FOOD1]
	"data\\TEXTURE\\title_002.png",	// [TITLETYPE_FOOD2]
	"data\\TEXTURE\\title_003.png",	// [TITLETYPE_FOOD3]
	"data\\TEXTURE\\title_004.png",	// [TITLETYPE_FOOD4]
	"data\\TEXTURE\\title_005.png",	// [TITLETYPE_FOOD5]
	"data\\TEXTURE\\title_006.png",	// [TITLETYPE_FOOD6]
	"data\\TEXTURE\\title_007.png",	// [TITLETYPE_FOOD7]
	"data\\TEXTURE\\title_008.png",	// [TITLETYPE_LOGO]	
	"data\\TEXTURE\\title_009.png",	// [TITLETYPE_ENTER]
	"data\\TEXTURE\\title_010.png",	// [TITLETYPE_CHARA]
	"data\\TEXTURE\\title_011.png",	// [TITLETYPE_CREDIT]
	"data\\TEXTURE\\title_012.png"	// [TITLETYPE_FRAME]
};

// グローバル変数
LPDIRECT3DTEXTURE9 g_apTextureTitle[NUM_TITLE] = {};	// テクスチャへのポインタ
LPDIRECT3DVERTEXBUFFER9 g_pVtxBuffTitle = NULL; // 頂点バッファへのポインタ
TITLESTATE g_titleState;	// タイトル状態の保存
Title g_aTitle[NUM_TITLE];	// 構造体
int g_nModeResult;			// リザルト画面への遷移
bool g_bEnter;				// ENTERを押せるかを管理

//========================================================================
// タイトルの初期化処理
//========================================================================
void InitTitle(void)
{
	StopVibration();
	StopSound();

	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// テクスチャの読み込み
	for (int nCntTitle = RESET_DATA; nCntTitle < NUM_TITLE; nCntTitle++)
	{
		D3DXCreateTextureFromFile(pDevice, c_apFilenameTitle[nCntTitle], &g_apTextureTitle[nCntTitle]);
	}

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_2D) * 4 * NUM_TITLE,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_2D,
		D3DPOOL_MANAGED,
		&g_pVtxBuffTitle,
		NULL);

	// 構造体の初期化
	for (int nCntTitle = RESET_DATA; nCntTitle < NUM_TITLE; nCntTitle++)
	{
		g_aTitle[nCntTitle].type = TITLETYPE_BG;
		g_aTitle[nCntTitle].mode = TITLEMODE_NONE;
		g_aTitle[nCntTitle].pos = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
		g_aTitle[nCntTitle].nCntSize = RESET_DATA;
		g_aTitle[nCntTitle].fWidth = RESET_DATA;
		g_aTitle[nCntTitle].fHeight = RESET_DATA;
		g_aTitle[nCntTitle].bDisp = false;
	}

	g_nModeResult = RESET_DATA;		// リザルト画面への遷移
	g_bEnter = false;		 		// ENTERを押せるかを管理

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffTitle->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntTitle = RESET_DATA; nCntTitle < NUM_TITLE; nCntTitle++, pVtx += 4)
	{
		switch (nCntTitle)
		{
		case TITLETYPE_BG:	// タイトル背景
			g_aTitle[nCntTitle].type = TITLETYPE_BG;
			g_aTitle[nCntTitle].mode = TITLEMODE_NONE;
			g_aTitle[nCntTitle].pos = BG_POS;
			g_aTitle[nCntTitle].fWidth = BG_WIDTH;
			g_aTitle[nCntTitle].fHeight = BG_HEIGHT;
			g_aTitle[nCntTitle].bDisp = true;
			break;

		case TITLETYPE_FOOD1:	// 食べ物
			g_aTitle[nCntTitle].type = TITLETYPE_FOOD1;
			g_aTitle[nCntTitle].mode = TITLEMODE_WIDTH;
			g_aTitle[nCntTitle].pos = FOOD1_POS;
			g_aTitle[nCntTitle].fWidth = FOOD_WIDTH;
			g_aTitle[nCntTitle].fHeight = FOOD_HEIGHT;
			g_aTitle[nCntTitle].bDisp = true;
			break;

		case TITLETYPE_FOOD2:	// 食べ物
			g_aTitle[nCntTitle].type = TITLETYPE_FOOD2;
			g_aTitle[nCntTitle].mode = TITLEMODE_HEIGHT;
			g_aTitle[nCntTitle].pos = FOOD2_POS;
			g_aTitle[nCntTitle].fWidth = FOOD_WIDTH;
			g_aTitle[nCntTitle].fHeight = FOOD_HEIGHT;
			g_aTitle[nCntTitle].bDisp = true;
			break;

		case TITLETYPE_FOOD3:	// 食べ物
			g_aTitle[nCntTitle].type = TITLETYPE_FOOD3;
			g_aTitle[nCntTitle].mode = TITLEMODE_WIDTH;
			g_aTitle[nCntTitle].pos = FOOD3_POS;
			g_aTitle[nCntTitle].fWidth = FOOD_WIDTH;
			g_aTitle[nCntTitle].fHeight = FOOD_HEIGHT;
			g_aTitle[nCntTitle].bDisp = true;
			break;

		case TITLETYPE_FOOD4:	// 食べ物
			g_aTitle[nCntTitle].type = TITLETYPE_FOOD4;
			g_aTitle[nCntTitle].mode = TITLEMODE_HEIGHT;
			g_aTitle[nCntTitle].pos = FOOD4_POS;
			g_aTitle[nCntTitle].fWidth = FOOD_WIDTH;
			g_aTitle[nCntTitle].fHeight = FOOD_HEIGHT;
			g_aTitle[nCntTitle].bDisp = true;
			break;

		case TITLETYPE_FOOD5:	// 食べ物
			g_aTitle[nCntTitle].type = TITLETYPE_FOOD5;
			g_aTitle[nCntTitle].mode = TITLEMODE_WIDTH;
			g_aTitle[nCntTitle].pos = FOOD5_POS;
			g_aTitle[nCntTitle].fWidth = FOOD_WIDTH;
			g_aTitle[nCntTitle].fHeight = FOOD_HEIGHT;
			g_aTitle[nCntTitle].bDisp = true;
			break;

		case TITLETYPE_FOOD6:	// 食べ物
			g_aTitle[nCntTitle].type = TITLETYPE_FOOD6;
			g_aTitle[nCntTitle].mode = TITLEMODE_HEIGHT;
			g_aTitle[nCntTitle].pos = FOOD6_POS;
			g_aTitle[nCntTitle].fWidth = FOOD_WIDTH;
			g_aTitle[nCntTitle].fHeight = FOOD_HEIGHT;
			g_aTitle[nCntTitle].bDisp = true;
			break;

		case TITLETYPE_FOOD7:	// 食べ物
			g_aTitle[nCntTitle].type = TITLETYPE_FOOD7;
			g_aTitle[nCntTitle].mode = TITLEMODE_WIDTH;
			g_aTitle[nCntTitle].pos = FOOD7_POS;
			g_aTitle[nCntTitle].fWidth = FOOD_WIDTH;
			g_aTitle[nCntTitle].fHeight = FOOD_HEIGHT;
			g_aTitle[nCntTitle].bDisp = true;
			break;

		case TITLETYPE_LOGO:	// タイトルロゴ
			g_aTitle[nCntTitle].type = TITLETYPE_LOGO;
			g_aTitle[nCntTitle].mode = TITLEMODE_WIDTH;
			g_aTitle[nCntTitle].pos = LOGO_POS;
			g_aTitle[nCntTitle].fWidth = LOGO_WIDTH;
			g_aTitle[nCntTitle].fHeight = LOGO_HEIGHT;
			g_aTitle[nCntTitle].bDisp = true;
			break;

		case TITLETYPE_ENTER:	// ENTER
			g_aTitle[nCntTitle].type = TITLETYPE_ENTER;
			g_aTitle[nCntTitle].mode = TITLEMODE_BLINKING;
			g_aTitle[nCntTitle].pos = ENTER_POS;
			g_aTitle[nCntTitle].fWidth = ENTER_WIDTH;
			g_aTitle[nCntTitle].fHeight = ENTER_HEIGHT;
			g_aTitle[nCntTitle].bDisp = true;
			break;

		case TITLETYPE_CHARA:	// キャラクター
			g_aTitle[nCntTitle].type = TITLETYPE_CHARA;
			g_aTitle[nCntTitle].mode = TITLEMODE_WIDTH;
			g_aTitle[nCntTitle].pos = CHARA_POS;
			g_aTitle[nCntTitle].fWidth = CHARA_WIDTH;
			g_aTitle[nCntTitle].fHeight = CHARA_HEIGHT;
			g_aTitle[nCntTitle].bDisp = true;
			break;

		case TITLETYPE_CREDIT:	// クレジット
			g_aTitle[nCntTitle].type = TITLETYPE_CREDIT;
			g_aTitle[nCntTitle].mode = TITLEMODE_WIDTH;
			g_aTitle[nCntTitle].pos = CREDIT_POS;
			g_aTitle[nCntTitle].fWidth = CREDIT_WIDTH;
			g_aTitle[nCntTitle].fHeight = CREDIT_HEIGHT;
			g_aTitle[nCntTitle].bDisp = true;
			break;

		case TITLETYPE_FRAME:	// フレーム
			g_aTitle[nCntTitle].type = TITLETYPE_FRAME;
			g_aTitle[nCntTitle].mode = TITLEMODE_NONE;
			g_aTitle[nCntTitle].pos = FRAME_POS;
			g_aTitle[nCntTitle].fWidth = FRAME_WIDTH;
			g_aTitle[nCntTitle].fHeight = FRAME_HEIGHT;
			g_aTitle[nCntTitle].bDisp = true;
		}
		
		// 頂点座標の設定
		pVtx[0].pos = D3DXVECTOR3(g_aTitle[nCntTitle].pos.x - g_aTitle[nCntTitle].fWidth, g_aTitle[nCntTitle].pos.y - g_aTitle[nCntTitle].fHeight, 0.0f);
		pVtx[1].pos = D3DXVECTOR3(g_aTitle[nCntTitle].pos.x + g_aTitle[nCntTitle].fWidth, g_aTitle[nCntTitle].pos.y - g_aTitle[nCntTitle].fHeight, 0.0f);
		pVtx[2].pos = D3DXVECTOR3(g_aTitle[nCntTitle].pos.x - g_aTitle[nCntTitle].fWidth, g_aTitle[nCntTitle].pos.y + g_aTitle[nCntTitle].fHeight, 0.0f);
		pVtx[3].pos = D3DXVECTOR3(g_aTitle[nCntTitle].pos.x + g_aTitle[nCntTitle].fWidth, g_aTitle[nCntTitle].pos.y + g_aTitle[nCntTitle].fHeight, 0.0f);

		// 頂点カラーの設定
		pVtx[0].col = COLOR_WHITE;
		pVtx[1].col = COLOR_WHITE;
		pVtx[2].col = COLOR_WHITE;
		pVtx[3].col = COLOR_WHITE;
		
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
	g_pVtxBuffTitle->Unlock();

	PlaySound(BGM_TITLE);

	// 前回のスコアをクリア
	GetScore(RESET_DATA);
}

//========================================================================
// タイトルの終了処理
//========================================================================
void UninitTitle(void)
{
	//// BGMの停止
	//StopSound();

	// バイブレーションの停止
	StopVibration();

	// テクスチャの破棄
	for (int nCntTitle = RESET_DATA; nCntTitle < NUM_TITLE; nCntTitle++)
	{
		if (g_apTextureTitle[nCntTitle] != NULL)
		{
			g_apTextureTitle[nCntTitle]->Release();
			g_apTextureTitle[nCntTitle] = NULL;
		}
	}

	// 頂点バッファの破棄
	if (g_pVtxBuffTitle != NULL)
	{
		g_pVtxBuffTitle->Release();
		g_pVtxBuffTitle = NULL;
	}
}

//========================================================================
// タイトルの更新処理
//========================================================================
void UpdateTitle(void)
{
	// 現在のフェードの状態を管理
	FADE fade = GetFade();

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffTitle->Lock(0, 0, (void**)&pVtx, 0);
	
	for (int nCntTitle = RESET_DATA; nCntTitle < NUM_TITLE; nCntTitle++, pVtx += 4)
	{
		g_aTitle[nCntTitle].nCntSize++;

		switch (g_aTitle[nCntTitle].mode)
		{
		case TITLEMODE_NONE:	// 通常状態

			break;

		case TITLEMODE_WIDTH:	// 横長になる
			g_aTitle[nCntTitle].fWidth += DIS_WIDTH;
			g_aTitle[nCntTitle].fHeight += ADD_HEIGHT;
			if (g_aTitle[nCntTitle].nCntSize >= WIDTH_SWITCH)
			{
				g_aTitle[nCntTitle].mode = TITLEMODE_HEIGHT;
				g_aTitle[nCntTitle].nCntSize = RESET_DATA;
			}
			break;

		case TITLEMODE_HEIGHT:	// 縦長になる
			g_aTitle[nCntTitle].fWidth += ADD_WIDTH;
			g_aTitle[nCntTitle].fHeight += DIS_HEIGHT;
			if (g_aTitle[nCntTitle].nCntSize >= HEIGHT_SWITCH)
			{
				g_aTitle[nCntTitle].mode = TITLEMODE_WIDTH;
				g_aTitle[nCntTitle].nCntSize = RESET_DATA;
			}
			break;

		case TITLEMODE_BLINKING:	// 点滅
			if (g_aTitle[nCntTitle].nCntSize >= BLINKING_SWITCH)
			{
				g_aTitle[nCntTitle].bDisp = g_aTitle[nCntTitle].bDisp ^ XOR_ONE;
				g_aTitle[nCntTitle].nCntSize = RESET_DATA;
			}
			break;

		case TITLEMODE_BLINKING1:	// 高速点滅
			// 頂点カラーの設定
			pVtx[0].col = COLOR_CHEESE;
			pVtx[1].col = COLOR_CHEESE;
			pVtx[2].col = COLOR_CHEESE;
			pVtx[3].col = COLOR_CHEESE;
			if (g_nModeResult >= GAME_START && fade == FADE_NONE)
			{
				g_aTitle[nCntTitle].bDisp = true;
				SetFade(MODE_TUTORIAL);
			}
			else if(g_aTitle[nCntTitle].nCntSize >= BLINKING1_SWITCH && fade == FADE_NONE)
			{
				g_aTitle[nCntTitle].bDisp = g_aTitle[nCntTitle].bDisp ^ XOR_ONE;
				g_aTitle[nCntTitle].nCntSize = RESET_DATA;
			}
			break;
		}

		// 頂点座標の設定
		pVtx[0].pos = D3DXVECTOR3(g_aTitle[nCntTitle].pos.x - g_aTitle[nCntTitle].fWidth, g_aTitle[nCntTitle].pos.y - g_aTitle[nCntTitle].fHeight, 0.0f);
		pVtx[1].pos = D3DXVECTOR3(g_aTitle[nCntTitle].pos.x + g_aTitle[nCntTitle].fWidth, g_aTitle[nCntTitle].pos.y - g_aTitle[nCntTitle].fHeight, 0.0f);
		pVtx[2].pos = D3DXVECTOR3(g_aTitle[nCntTitle].pos.x - g_aTitle[nCntTitle].fWidth, g_aTitle[nCntTitle].pos.y + g_aTitle[nCntTitle].fHeight, 0.0f);
		pVtx[3].pos = D3DXVECTOR3(g_aTitle[nCntTitle].pos.x + g_aTitle[nCntTitle].fWidth, g_aTitle[nCntTitle].pos.y + g_aTitle[nCntTitle].fHeight, 0.0f);

	}
	// アンロック
	g_pVtxBuffTitle->Unlock();

	if (fade == FADE_NONE)	// フェードをしていない場合
	{
		g_nModeResult++;
		if (g_nModeResult >= NEXT_MODE)
		{
			SetFade(MODE_RANKING);
		}
		else if ((GetKeyboardTrigger(DIK_RETURN) == true || GetJoypadTrigger(JOYKEY_A) == true || GetJoypadTrigger(JOYKEY_START) == true) && g_bEnter == false)
		{ // ENTERキー / Aボタン / STARTボタンが押された場合、ゲーム画面に遷移
			PlaySound(SE_ENTER);
			SetVibration(10000, 100000, 10);
			g_aTitle[TITLETYPE_ENTER].mode = TITLEMODE_BLINKING1;
			g_bEnter = true;
			g_nModeResult = RESET_DATA;
		}
	}
}

//========================================================================
// タイトルの描画処理
//========================================================================
void DrawTitle(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, g_pVtxBuffTitle, 0, sizeof(VERTEX_2D));

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_2D);

	for (int nCntTitle = RESET_DATA; nCntTitle < NUM_TITLE; nCntTitle++)
	{
		if (g_aTitle[nCntTitle].bDisp == true)
		{
			// テクスチャの設定
			pDevice->SetTexture(0, g_apTextureTitle[nCntTitle]);
			// ポリゴンの描画
			pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, nCntTitle * 4, 2);
		}
	}
}
