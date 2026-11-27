//==========================================
// 
//シューティングゲーム[life.h]
// 
//==========================================
#ifndef _LIFE_H_
#define	_LIFE_H_

// 体力の状態
typedef enum
{
	LIFETYPE_FULL = 0,	// 全ハート
	LIFETYPE_HALF,		// 半ハート
	LIFETYPE_MAX
}LIFETYPE;

// プロトタイプ宣言
void InitLife(void);
void UninitLife(void);
void UpdateLife(void);
void DrawLife(void);

#endif