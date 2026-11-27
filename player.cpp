//========================================================================
// 
// 2Dアクションゲーム[player.cpp]
//
//========================================================================
#include "main.h"
#include "player.h"
#include "input.h"
#include "color.h"
#include "game.h"
#include "particle.h"
#include "sound.h"

// マクロ定義
#define PLAYER_HEIGHT	(40.0f)				// プレイヤーの高さ
#define PLAYER_WIDTH	(PLAYER_HEIGHT / 2)	// プレイヤーの幅
#define HEAVY_HEIGHT	(80.0f)				// プレイヤーの高さ(成長)
#define HEAVY_WIDTH		(HEAVY_HEIGHT / 2)	// プレイヤーの高さ(成長)
#define ADD_SIZE		(0.5f)				// 成長率
#define FORK_STUCK		(3.0f)				// フォークに刺さる
#define SLIM_START		(500)				// 減少し始めるまでの間隔
#define DIS_SIZE		(-1.0f)				// 減少率
#define FOODSCALE_BREAK	(8)					// 一定時間経過で計量器破壊
#define DISP_INTERVAL	(5)					// 表示非表示の切り替え
#define APPEAR_INTERVAL	(75)				// 出現間隔
#define APPEAR_LIFE		(60)				// 出現パーティクルの寿命
#define PLAYER_START		(D3DXVECTOR3(640.0f, 380.0f, 0.0f))	// プレイヤーの初期位置
#define RESET_MOVE			(D3DXVECTOR3(0.0f, 0.0f, 0.0f))		// 移動していない状態
#define INERTIA				(0.5f)		// プレイヤーの慣性(地上)
#define INERTIA_MIDAIR		(0.005f)	// プレイヤーの慣性(空中)
#define INERTIA_ICE			(0.05f)		// プレイヤーの慣性(空中)
#define PLAYER_JUMP_N		(-11.5f)	// 通常ジャンプの高さ
#define PLAYER_JUMP_H		(-11.5f)	// 成長ジャンプの高さ
#define PLAYER_SPEED_N		(4.5f)		// プレイヤーの移動速度
#define PLAYER_SPEED_H		(2.5f)		// プレイヤーの移動速度
#define PLAYER_MIDAIR		(2.0f)		// 空中での移動量(NH共通)
#define DAMAGE_MOVE			(3.0f)		// ダメージを受けた際の移動量
#define DAMAGE_COEFFICIENT	(0.05f)		// ダメージを受けた際の移動量を制限する係数
#define EXPLOSION_TIME		(30)		// 爆発にかかる時間
#define EXPLOSION_ADD		(1.5f)		// 爆発時の増加量
#define PARTICLELIFE		(20)		// パーティクル継続時間
#define DIS_DIS				(-0.75f)	// 収縮時の減少量
#define ANIM_INTERVAL		(10)		// アニメーション切り替え間隔
#define ANIM_PATTERN		(4)			// パターン数
#define LEFT_ANIM			(0.0f)		// 移動時のテクスチャ(左)
#define RIGHT_ANIM			(0.5f)		// 移動時のテクスチャ(右)
#define ANIM_WIDTH			(0.25f)		// アニメーションを管理(幅)
#define ANIM_HEIGHT			(0.5f)		// アニメーションを管理(高さ)

// グローバル変数
LPDIRECT3DTEXTURE9 g_pTexturePlayer = NULL;// テクスチャへのポインタ
LPDIRECT3DVERTEXBUFFER9 g_pVtxBuffPlayer = NULL; // 頂点バッファへのポインタ
Player g_player;

//========================================================================
// プレイヤーの初期化処理
//========================================================================
void InitPlayer(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// テクスチャの読み込み
	D3DXCreateTextureFromFile(pDevice, "data\\TEXTURE\\player_000.png", &g_pTexturePlayer);

	// プレイヤーの初期化
	g_player.pos			= PLAYER_START;			// 開始位置
	g_player.posOld			= PLAYER_START;			// 過去の座標を保存
	g_player.move			= RESET_MOVE;			// 移動量
	g_player.rot			= RESET_MOVE;			// 向き
	g_player.state			= PLAYERSTATE_APPEAR;	// 状態
	g_player.size			= PLAYERSIZE_NONE;		// 大きさ
	g_player.mode			= PLAYERMODE_NORMAL;	// モード
	g_player.col			= COLOR_WHITE;			// 色
	g_player.nLife			= PLAYER_LIFE;			// 体力
	g_player.nStock			= PLAYER_STOCK;			// 残基
	g_player.nCounterAnim	= RESET_DATA;			// アニメーションカウンター
	g_player.nPatternAnim	= RESET_DATA;			// パターンナンバー
	g_player.nCounterState	= APPEAR_INTERVAL;		// 状態異常カウンター
	g_player.fDirection		= RIGHT_ANIM;			// 移動方向

	g_player.fHeight		= PLAYER_HEIGHT;		// プレイヤーの高さ
	g_player.fWidth			= PLAYER_WIDTH;			// プレイヤーの幅
	g_player.bJump1			= false;				// ジャンプしていない
	g_player.bJump2			= false;				// ジャンプしていない
	g_player.pBlock			= NULL;					// 自身が乗っているブロックの情報
	g_player.kcal			= RESET_DATA;			// カロリー情報
	g_player.bDisp			= true;					// 表示されているか
	g_player.nCounterSlim	= RESET_DATA;			// 一定時間経過するとサイズの減少

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_2D) * 4,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_2D,
		D3DPOOL_MANAGED,
		&g_pVtxBuffPlayer,
		NULL);

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffPlayer->Lock(0, 0, (void**)&pVtx, 0);

	// 頂点座標の設定
	pVtx[0].pos.x = g_player.pos.x - g_player.fWidth;
	pVtx[0].pos.y = g_player.pos.y - g_player.fHeight;
	pVtx[0].pos.z = 0.0f;
	pVtx[1].pos.x = g_player.pos.x + g_player.fWidth;
	pVtx[1].pos.y = g_player.pos.y - g_player.fHeight;
	pVtx[1].pos.z = 0.0f;
	pVtx[2].pos.x = g_player.pos.x - g_player.fWidth;
	pVtx[2].pos.y = g_player.pos.y;
	pVtx[2].pos.z = 0.0f;
	pVtx[3].pos.x = g_player.pos.x + g_player.fWidth;
	pVtx[3].pos.y = g_player.pos.y;
	pVtx[3].pos.z = 0.0f;

	// rhwの設定
	pVtx[0].rhw = 1.0f;
	pVtx[1].rhw = 1.0f;
	pVtx[2].rhw = 1.0f;
	pVtx[3].rhw = 1.0f;

	// 頂点カラーの設定
	pVtx[0].col = g_player.col;
	pVtx[1].col = g_player.col;
	pVtx[2].col = g_player.col;
	pVtx[3].col = g_player.col;

	// テクスチャ座標の設定
	pVtx[0].tex = D3DXVECTOR2(0.0f, g_player.fDirection);
	pVtx[1].tex = D3DXVECTOR2(ANIM_WIDTH, g_player.fDirection);
	pVtx[2].tex = D3DXVECTOR2(0.0f, g_player.fDirection + ANIM_HEIGHT);
	pVtx[3].tex = D3DXVECTOR2(ANIM_WIDTH, g_player.fDirection + ANIM_HEIGHT);

	// 頂点バッファをアンロック
	g_pVtxBuffPlayer->Unlock();

	SetParticle(PARTICLETYPE_ITEMAPPEAR, g_player.pos, COLOR_BURGER, APPEAR_LIFE);
	SetParticle(PARTICLETYPE_ITEMAPPEAR, g_player.pos, COLOR_KETCHUP, APPEAR_LIFE);
}

//========================================================================
// プレイヤーの終了処理
//========================================================================
void UninitPlayer(void)
{
	// テクスチャの破棄
	if (g_pTexturePlayer != NULL)
	{
		g_pTexturePlayer->Release();
		g_pTexturePlayer = NULL;
	}
	
	// 頂点バッファの破棄
	if (g_pVtxBuffPlayer != NULL)
	{
		g_pVtxBuffPlayer->Release();
		g_pVtxBuffPlayer = NULL;
	}
}

//========================================================================
// プレイヤーの更新処理
//========================================================================
void UpdatePlayer(void)
{
	Block *pBlock = GetBlock();

	// 前回の位置を保存
	g_player.posOld = g_player.pos;

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffPlayer->Lock(0, 0, (void**)&pVtx, 0);

	// 痩せるまでのカウント
	 g_player.nCounterSlim++;

	// プレイヤーがブロックに乗っている
	if (g_player.pBlock != NULL)
	{
		switch (g_player.pBlock->type)
		{
		case BLOCKTYPE_MOVE_X:	// 移動床X
			g_player.pos += g_player.pBlock->move;	// ブロックが移動した分だけ、プレイヤーの移動量を更新する
			break;

		case BLOCKTYPE_MOVE_Y:	// 移動床Y
			g_player.pos += g_player.pBlock->move;	// ブロックが移動した分だけ、プレイヤーの移動量を更新する
			break;
			
		case BLOCKTYPE_FORK:	// 針床
			if (g_player.state != PLAYERSTATE_EXPLOSION && g_player.state != PLAYERSTATE_TEMPORARY &&
				g_player.pBlock->pos.x < g_player.pos.x && g_player.pos.x < g_player.pBlock->pos.x + g_player.pBlock->fWidth)
			{
				SetVibration(10000, 100000, 50);
				g_player.nLife = RESET_DATA;
				g_player.state = PLAYERSTATE_DIS;
				g_player.col = COLOR_RED;
			}
			break;

		case BLOCKTYPE_FOODSCALE:	// 計量器
			if (g_player.mode == PLAYERMODE_HEAVY)
			{
				if (g_player.pBlock->nPatternAnim == 0)
				{
					PlaySound(SE_SCALING);
				}
				g_player.pBlock->nCounterAnim++;
				if (g_player.pBlock->nPatternAnim >= FOODSCALE_BREAK)
				{
					SetBClear(true);
				}
			}
			else
			{
				g_player.pBlock->nCounterAnim = 1;
				g_player.pBlock->nPatternAnim = RESET_DATA;
			}
			break;

		case BLOCKTYPE_COTTONCANDY:	// 綿菓子
			if (g_player.mode == PLAYERMODE_HEAVY)
			{
				g_player.pBlock->size = BLOCKSIZE_DIS;
			}
			break;
		}

		if (g_player.pBlock->type != BLOCKTYPE_FOODSCALE)
		{ // 計量器でなければカウンターのクリア
			for (int nCntBlock = RESET_DATA; nCntBlock < MAX_BLOCK; nCntBlock++, pBlock++)
			{
				pBlock->nCounterAnim = 1;
				pBlock->nPatternAnim = RESET_DATA;
			}
		}
	}
	
	// 体力が0になったらそれ以上減らないようにする
	if (g_player.nLife <= RESET_DATA)
	{
		g_player.nLife = RESET_DATA;
	}

	// 状態管理
	switch (g_player.state)
	{
	case PLAYERSTATE_NORMAL:	// 通常状態
		g_player.col = COLOR_WHITE;
		switch (g_player.mode)
		{
		case PLAYERMODE_NORMAL:	// 通常状態
			// 押された瞬間足を踏み出す
			if (GetKeyboardTrigger(DIK_A) == true || GetKeyboardTrigger(DIK_D) == true || 
				GetJoypadTrigger(JOYKEY_LEFT) == true || GetJoypadTrigger(JOYKEY_RIGHT) == true || 
				GetJoypadLeftStickTrigger(JOYKEY_LEFT) == true || GetJoypadLeftStickTrigger(JOYKEY_RIGHT) == true)
			{
				g_player.nPatternAnim++;
			}

			// 移動処理(空中)
			if (g_player.bJump1 == true || g_player.bJump2 == true)
			{ // 空中の移動処理
				if (GetKeyboardPress(DIK_D) == true || GetJoypadPress(JOYKEY_RIGHT) == true || GetJoypadLeftStick(JOYKEY_LSTICK_RIGHT) == true)
				{
					g_player.move.x = PLAYER_MIDAIR;
					g_player.fDirection = LEFT_ANIM;
				}
				else if (GetKeyboardPress(DIK_A) == true || GetJoypadPress(JOYKEY_LEFT) == true || GetJoypadLeftStick(JOYKEY_LSTICK_LEFT) == true)
				{
					g_player.move.x = -PLAYER_MIDAIR;
					g_player.fDirection = RIGHT_ANIM;
				}
			}

			// 移動処理(地上)
			else
			{ // 地上の移動処理
				if (GetKeyboardPress(DIK_D) == true || GetJoypadPress(JOYKEY_RIGHT) == true || GetJoypadLeftStick(JOYKEY_LSTICK_RIGHT) == true)
				{
					g_player.move.x = PLAYER_SPEED_N;
					g_player.fDirection = LEFT_ANIM;
				}
				else if (GetKeyboardPress(DIK_A) == true || GetJoypadPress(JOYKEY_LEFT) == true || GetJoypadLeftStick(JOYKEY_LSTICK_LEFT) == true)
				{
					g_player.move.x = -PLAYER_SPEED_N;
					g_player.fDirection = RIGHT_ANIM;
				}
			}
			
			// ジャンプ処理
			if (GetKeyboardTrigger(DIK_SPACE) == true || GetJoypadTrigger(JOYKEY_A) == true)
			{
				if (g_player.bJump1 == false)
				{
					g_player.move.y = PLAYER_JUMP_N;
					SetVibration(10000, 100000, 10);
					SetParticle(PARTICLETYPE_JUMP, g_player.pos, COLOR_CHEESE, PARTICLELIFE);
					SetParticle(PARTICLETYPE_JUMP, g_player.pos, COLOR_BURGER, PARTICLELIFE);
					PlaySound(SE_JUMP);
					g_player.bJump1 = true;
				}
				else if (g_player.bJump1 == true && g_player.bJump2 == false)
				{
					g_player.move.y = PLAYER_JUMP_N;
					SetVibration(10000, 100000, 10);
					SetParticle(PARTICLETYPE_JUMP, g_player.pos, COLOR_CHEESE, PARTICLELIFE);
					SetParticle(PARTICLETYPE_JUMP, g_player.pos, COLOR_BURGER, PARTICLELIFE);
					PlaySound(SE_JUMP);
					g_player.bJump2 = true;
				}

			}
			break;

		case PLAYERMODE_HEAVY:	// 成長状態
			g_player.col = COLOR_WHITE;

			// 押された瞬間足を踏み出す
			if (GetKeyboardTrigger(DIK_A) == true || GetKeyboardTrigger(DIK_D) == true ||
				GetJoypadTrigger(JOYKEY_LEFT) == true || GetJoypadTrigger(JOYKEY_RIGHT) == true ||
				GetJoypadLeftStickTrigger(JOYKEY_LEFT) == true || GetJoypadLeftStickTrigger(JOYKEY_RIGHT) == true)
			{
				g_player.nPatternAnim++;
			}
			
			// 移動処理(空中)
			if (g_player.bJump1 == true)
			{
				if (GetKeyboardPress(DIK_D) == true || GetJoypadPress(JOYKEY_RIGHT) == true || GetJoypadLeftStick(JOYKEY_LSTICK_RIGHT) == true)
				{
					g_player.move.x = PLAYER_MIDAIR;
					g_player.fDirection = LEFT_ANIM;
				}
				else if (GetKeyboardPress(DIK_A) == true || GetJoypadPress(JOYKEY_LEFT) == true || GetJoypadLeftStick(JOYKEY_LSTICK_LEFT) == true)
				{
					g_player.move.x = -PLAYER_MIDAIR;
					g_player.fDirection = RIGHT_ANIM;
				}
			}

			// 移動処理(地上)
			else
			{
				if (GetKeyboardPress(DIK_D) == true || GetJoypadPress(JOYKEY_RIGHT) == true || GetJoypadLeftStick(JOYKEY_LSTICK_RIGHT) == true)
				{
					g_player.move.x = PLAYER_SPEED_H;
					g_player.fDirection = LEFT_ANIM;
				}
				else if (GetKeyboardPress(DIK_A) == true || GetJoypadPress(JOYKEY_LEFT) == true || GetJoypadLeftStick(JOYKEY_LSTICK_LEFT) == true)
				{
					g_player.move.x = -PLAYER_SPEED_H;
					g_player.fDirection = RIGHT_ANIM;
				}
			}	

			// ジャンプ処理
			if (GetKeyboardTrigger(DIK_SPACE) == true || GetJoypadTrigger(JOYKEY_A) == true)
			{
				if (g_player.bJump1 == false)
				{
					g_player.move.y = PLAYER_JUMP_H;
					SetVibration(10000, 100000, 10);
					SetParticle(PARTICLETYPE_JUMP, g_player.pos, COLOR_CHEESE, PARTICLELIFE);
					SetParticle(PARTICLETYPE_JUMP, g_player.pos, COLOR_BURGER, PARTICLELIFE);
					PlaySound(SE_JUMP);
					g_player.bJump1 = true;
				}
				else if (g_player.bJump1 == true && g_player.bJump2 == false)
				{
					g_player.bJump2 = true;
				}
			}
			break;
		}
	
		break;

	case PLAYERSTATE_DAMEGE:	// ダメージ状態
		if (g_player.nCounterState == DAMAGE_TIME)
		{ // ダメージを受けたら飛び上がる
			g_player.move.y = PLAYER_JUMP_N;
		}
		g_player.col = COLOR_SPOIL;
		g_player.nCounterState--;
		g_player.move.x = -(DAMAGE_MOVE - g_player.nCounterState * DAMAGE_COEFFICIENT);
		// 一定時間経過後に元に戻す
		if (g_player.nCounterState <= RESET_DATA)	
		{
			g_player.state = PLAYERSTATE_NORMAL;
			g_player.move.x = 0.0f;
			g_player.col = COLOR_WHITE;
		}
		break;

	case PLAYERSTATE_EXPLOSION:	// 爆発状態
		g_player.nCounterState--;
		g_player.fHeight += EXPLOSION_ADD*2;
		g_player.fWidth += EXPLOSION_ADD;

		if (g_player.nCounterState <= RESET_DATA)
		{
			PlaySound(SE_FOODDEATH);
			g_player.bDisp = false;
			SetParticle(PARTICLETYPE_DEATH, D3DXVECTOR3(g_player.pos.x, g_player.pos.y - (g_player.fHeight / 2), g_player.pos.z), COLOR_BURGER, PARTICLELIFE);
			SetParticle(PARTICLETYPE_DEATH, D3DXVECTOR3(g_player.pos.x, g_player.pos.y - (g_player.fHeight / 2), g_player.pos.z), COLOR_KETCHUP,PARTICLELIFE);
			g_player.state = PLAYERSTATE_TEMPORARY;
		}
		break;

	case PLAYERSTATE_DIS:	// 収縮
		g_player.fHeight += DIS_DIS * 2;
		g_player.fWidth += DIS_DIS;
		g_player.pos.y += FORK_STUCK;
		if (g_player.fHeight <= RESET_DATA || g_player.fWidth <= RESET_DATA)
		{
			PlaySound(SE_FORKDEATH);
			g_player.bDisp = false;
			SetParticle(PARTICLETYPE_DEATH, D3DXVECTOR3(g_player.pos.x, g_player.pos.y - (g_player.fHeight / 2), g_player.pos.z), COLOR_BURGER, PARTICLELIFE);
			SetParticle(PARTICLETYPE_DEATH, D3DXVECTOR3(g_player.pos.x, g_player.pos.y - (g_player.fHeight / 2), g_player.pos.z), COLOR_KETCHUP, PARTICLELIFE);
			g_player.state = PLAYERSTATE_TEMPORARY;
		}
		break;

	case PLAYERSTATE_TEMPORARY:	// 一時死亡
		// 残基を減らす
		g_player.nStock--;

		g_player.pos = PLAYER_START;			// 開始位置
		g_player.posOld = PLAYER_START;			// 過去の座標を保存
		g_player.move = RESET_MOVE;				// 移動量
		g_player.rot = RESET_MOVE;				// 向き
		g_player.state = PLAYERSTATE_APPEAR;	// 状態
		g_player.size = PLAYERSIZE_NONE;		// 大きさ
		g_player.mode = PLAYERMODE_NORMAL;		// モード
		g_player.col = COLOR_WHITE;				// 色

		g_player.nCounterAnim = RESET_DATA;		// アニメーションカウンター
		g_player.nPatternAnim = RESET_DATA;		// パターンナンバー
		g_player.nCounterState = APPEAR_INTERVAL;	// 状態異常カウンター
		g_player.fDirection = RIGHT_ANIM;		// 移動方向

		g_player.fHeight = PLAYER_HEIGHT;		// プレイヤーの高さ
		g_player.fWidth = PLAYER_WIDTH;			// プレイヤーの幅
		g_player.bJump1 = false;				// ジャンプしていない
		g_player.bJump2 = false;				// ジャンプしていない
		g_player.pBlock = NULL;					// 自身が乗っているブロックの情報
		g_player.bDisp = false;					// 表示されているか
		g_player.nCounterSlim = RESET_DATA;		// 一定時間経過するとサイズの減少

		if (g_player.nStock <= RESET_DATA)
		{
			g_player.state = PLAYERSTATE_DEATH;
		}
		else
		{
			SetParticle(PARTICLETYPE_ITEMAPPEAR, g_player.pos, COLOR_BURGER, APPEAR_LIFE);
			SetParticle(PARTICLETYPE_ITEMAPPEAR, g_player.pos, COLOR_KETCHUP, APPEAR_LIFE);
		}

		break;

	case PLAYERSTATE_APPEAR:	// 出現
		g_player.nCounterState--;
		g_player.nLife = PLAYER_LIFE;			// 体力

		if (g_player.nCounterState % DISP_INTERVAL == RESET_DATA)
		{
			g_player.bDisp = g_player.bDisp ^ XOR_ONE;
		}
		if (g_player.nCounterState <= RESET_DATA)
		{
			g_player.bDisp = true;
			g_player.state = PLAYERSTATE_NORMAL;
		}
		break;

	case PLAYERSTATE_DEATH:	// 死亡状態
		g_player.bDisp = false;
		// 頂点バッファをアンロック
		g_pVtxBuffPlayer->Unlock();
		return;
		break;

	case PLAYERSTATE_GOAL:	// ゴール状態
		if (g_player.bJump1 == false)
		{
			g_player.move.y = PLAYER_JUMP_N;
			g_player.bJump1 = true;
		}

		break;
	}

	// サイズ管理
	if (g_player.state != PLAYERSTATE_DIS)
	{
		switch (g_player.size)
		{
		case PLAYERSIZE_NONE:	// 通常
			if (g_player.mode == PLAYERMODE_HEAVY && g_player.nCounterSlim >= SLIM_START)
			{
				PlaySound(SE_HUNGER);
				SetVibration(10000, 100000, 30);
				g_player.size = PLAYERSIZE_DIS;
			}
			break;

		case PLAYERSIZE_ADD:	// 肥大
			g_player.fHeight += ADD_SIZE * 2;
			g_player.fWidth += ADD_SIZE;
			g_player.move = RESET_MOVE;
			if (g_player.fHeight >= HEAVY_HEIGHT)
			{
				g_player.fHeight = HEAVY_HEIGHT;
			}
			if (g_player.fWidth >= HEAVY_WIDTH)
			{
				g_player.fWidth = HEAVY_WIDTH;
			}
			if (g_player.fHeight == HEAVY_HEIGHT && g_player.fWidth == HEAVY_WIDTH)
			{
				g_player.state = PLAYERSTATE_NORMAL;
				g_player.mode = PLAYERMODE_HEAVY;
				g_player.size = PLAYERSIZE_NONE;
			}
			break;

		case PLAYERSIZE_DIS:	// 減少
			if (g_player.state != PLAYERSTATE_DIS)
			{
				g_player.fHeight += DIS_SIZE * 2;
				g_player.fWidth += DIS_SIZE;
				g_player.move = RESET_MOVE;

				if (g_player.fHeight <= PLAYER_HEIGHT)
				{
					g_player.fHeight = PLAYER_HEIGHT;
				}
				if (g_player.fWidth <= PLAYER_WIDTH)
				{
					g_player.fWidth = PLAYER_WIDTH;
				}
				if (g_player.fHeight == PLAYER_HEIGHT && g_player.fWidth == PLAYER_WIDTH)
				{
					g_player.state = PLAYERSTATE_NORMAL;
					g_player.mode = PLAYERMODE_NORMAL;
					g_player.size = PLAYERSIZE_NONE;
				}
			}
			break;
		}
	}
	// アニメーションの切り替え
	g_player.nCounterAnim++;
	if (g_player.nCounterAnim % ANIM_INTERVAL == RESET_DATA)
	{
		g_player.nPatternAnim++;
		g_player.nCounterAnim = RESET_DATA;
	}

	// 慣性中のアニメーション
	if (g_player.move.x >= -ANIM_WIDTH && g_player.move.x <= ANIM_WIDTH)
	{
		if (g_player.nPatternAnim % ANIM_PATTERN == RESET_DATA)
		{
			g_player.nPatternAnim = RESET_DATA;
			g_player.nCounterAnim = RESET_DATA;
		}
	}

	// 移動量の更新
	g_player.pos += g_player.move;

	if (g_player.bJump1 == true || g_player.bJump2 == true)
	{ // 空中の慣性
		g_player.move.x += (0.0f - g_player.move.x) * INERTIA_MIDAIR;
	}
	else if (g_player.pBlock != NULL)
	{
		if (g_player.pBlock->type == BLOCKTYPE_ICE)
		{ // アイスブロック
			g_player.move.x += (0.0f - g_player.move.x) * INERTIA_ICE;
		}
		else
		{ // 地上の慣性
			g_player.move.x += (0.0f - g_player.move.x) * INERTIA;
		}
	}
	
	// 重力の設定
	g_player.move.y += GRAVITY;

	// ブロックとの当たり判定
	if (CollisionBlock(&g_player.pos, &g_player.posOld, &g_player.move, g_player.fHeight, g_player.fWidth, &g_player.pBlock) == true)
	{
		g_player.bJump1 = false;
		g_player.bJump2 = false;
	}
	else
	{
	}

	// 画面外に出るのを防ぐ
	if (g_player.pos.x - g_player.fWidth <= 0.0f)	// 左端
	{
		g_player.pos.x = g_player.fWidth;
	}
	if (g_player.pos.x + g_player.fWidth >= SCREEN_WIDTH)	// 右端
	{
		g_player.pos.x = SCREEN_WIDTH - g_player.fWidth;
	}
	if (g_player.pos.y - PLAYER_HEIGHT <= 0.0f)	// 上端
	{
		g_player.pos.y = PLAYER_HEIGHT;
	}
	if (g_player.pos.y >= SCREEN_HEIGHT)	// 下端
	{
		g_player.pos.y = SCREEN_HEIGHT;
		g_player.move.y = 0.0f;
		g_player.bJump1 = false;
		g_player.bJump2 = false;
	}

#ifdef _DEBUG

	if (GetKeyboardTrigger(DIK_H) == true)
	{
		g_player.mode = PLAYERMODE_HEAVY;
		g_player.fHeight = HEAVY_HEIGHT;
		g_player.fWidth = HEAVY_WIDTH;
	}
	else if (GetKeyboardTrigger(DIK_N) == true)
	{
		g_player.mode = PLAYERMODE_NORMAL;
		g_player.fHeight = PLAYER_HEIGHT;
		g_player.fWidth = PLAYER_WIDTH;
	}


#endif
	// 頂点座標の更新
	pVtx[0].pos.x = g_player.pos.x - g_player.fWidth;
	pVtx[0].pos.y = g_player.pos.y - g_player.fHeight;
	pVtx[0].pos.z = 0.0f;
	pVtx[1].pos.x = g_player.pos.x + g_player.fWidth;
	pVtx[1].pos.y = g_player.pos.y - g_player.fHeight;
	pVtx[1].pos.z = 0.0f;
	pVtx[2].pos.x = g_player.pos.x - g_player.fWidth;
	pVtx[2].pos.y = g_player.pos.y;
	pVtx[2].pos.z = 0.0f;
	pVtx[3].pos.x = g_player.pos.x + g_player.fWidth;
	pVtx[3].pos.y = g_player.pos.y;
	pVtx[3].pos.z = 0.0f;

	// テクスチャ座標の設定
	pVtx[0].tex = D3DXVECTOR2((float)g_player.nPatternAnim * ANIM_WIDTH,				g_player.fDirection);
	pVtx[1].tex = D3DXVECTOR2((float)g_player.nPatternAnim * ANIM_WIDTH + ANIM_WIDTH,	g_player.fDirection);
	pVtx[2].tex = D3DXVECTOR2((float)g_player.nPatternAnim * ANIM_WIDTH,				g_player.fDirection + ANIM_HEIGHT);
	pVtx[3].tex = D3DXVECTOR2((float)g_player.nPatternAnim * ANIM_WIDTH + ANIM_WIDTH,	g_player.fDirection + ANIM_HEIGHT);

	// 色の変更
	pVtx[0].col = g_player.col;
	pVtx[1].col = g_player.col;
	pVtx[2].col = g_player.col;
	pVtx[3].col = g_player.col;

	// 頂点バッファをアンロック
	g_pVtxBuffPlayer->Unlock();
}

//========================================================================
// プレイヤーの描画処理
//========================================================================
void DrawPlayer(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, g_pVtxBuffPlayer, 0, sizeof(VERTEX_2D));

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_2D);

	// テクスチャの設定
	pDevice->SetTexture(0, g_pTexturePlayer);
	if (g_player.bDisp == true)
	{
		// ポリゴンの描画
		pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, 0, 2);
	}
}

//========================================================================
// プレイヤー情報の取得
//========================================================================
Player* GetPlayer(void)
{
	return &g_player;
}
