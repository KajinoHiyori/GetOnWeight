//==========================================
// 
// 2Dアクション[block.h]
// 
//==========================================
#ifndef _BLOCK_H_
#define	_BLOCK_H_

// マクロ定義
#define BLOCK_SIZE	(20.0f)			// ブロックの大きさ

#define LINE		(SCREEN_WIDTH / BLOCK_SIZE)			// ステージの縦幅[64]
#define ROW			(SCREEN_HEIGHT / BLOCK_SIZE)		// ステージの横幅[36]
#define MAX_BLOCK	(64 * 36)	// ブロックの最大数

// ブロックの種類
typedef enum
{
	BLOCKTYPE_NORMAL = 0,	// 通常ブロック
	BLOCKTYPE_MOVE_Y,		// 移動床(Y方向)
	BLOCKTYPE_MOVE_X,		// 移動床(X方向)
	BLOCKTYPE_FORK,			// フォークブロック(ダメージを受ける)
	BLOCKTYPE_ICE,			// アイスブロック(滑る)
	BLOCKTYPE_FOODSCALE,	// 計量器
	BLOCKTYPE_EXPLOSION,	// 計量器クリアで爆破
	BLOCKTYPE_COTTONCANDY,	// 綿菓子_横短(PLAYERMODE_HEAVYで乗ると消滅)
	BLOCKTYPE_MAX
}BLOCKTYPE;

// ブロックの大きさ変更
typedef enum
{
	BLOCKSIZE_NONE = 0,	// 通常状態
	BLOCKSIZE_DIS,		// 縮小状態
	BLOCKSIZE_MAX
}BLOCKSIZE;

// ブロック構造体の定義
typedef struct
{
	D3DXVECTOR3	pos;	// 位置
	D3DXVECTOR3	posOld;	// 過去の位置
	D3DXVECTOR3 move;	// 移動量
	int nRange;			// 移動ブロックの移動範囲
	int nCounterMove;	// 移動量のカウント
	bool bTraffic;		// 移動ブロックの往来を切り替え
	BLOCKTYPE type;		// ブロックの種類
	BLOCKSIZE size;		// 大きさ
	float fHeight;		// 高さ
	float fWidth;		// 幅
	int nCounterAnim;	// アニメーションカウンター
	int nPatternAnim;	// パターンナンバー
	bool bUse;			// 使用しているかどうか
}Block;

// プロトタイプ宣言
void InitBlock(void);
void UninitBlock(void);
void UpdateBlock(void);
void DrawBlock(void);
Block* GetBlock(void);
void SetBlock(D3DXVECTOR3 pos, D3DXVECTOR3 move,int nRange, BLOCKTYPE type, float fHeight, float fWidth, float nTexSizeH, float nTexSizeW);
void SetStageBlock(void);
bool CollisionBlock(D3DXVECTOR3* pPos, D3DXVECTOR3* pPosOld, D3DXVECTOR3* pMove, float fHeight,	float fWidth, Block **pBlock);	// g_player.pBlockの場所を渡す
void SetBClear(bool bClear);

#endif
