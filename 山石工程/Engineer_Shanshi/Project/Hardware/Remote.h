#ifndef __REMOTE_H__
#define __REMOTE_H__

#include "public.h"
//遥控器按键偏移宏定义
#define KEY_PRESSED_OFFSET_W           ((uint32_t)0x01<<0)
#define KEY_PRESSED_OFFSET_S           ((uint32_t)0x01<<1)
#define KEY_PRESSED_OFFSET_A           ((uint32_t)0x01<<2)
#define KEY_PRESSED_OFFSET_D           ((uint32_t)0x01<<3)
#define KEY_PRESSED_OFFSET_SHIFT       ((uint32_t)0x01<<4)
#define KEY_PRESSED_OFFSET_CTRL        ((uint32_t)0x01<<5)
#define KEY_PRESSED_OFFSET_Q           ((uint32_t)0x01<<6)
#define KEY_PRESSED_OFFSET_E           ((uint32_t)0x01<<7)
#define KEY_PRESSED_OFFSET_R           ((uint32_t)0x01<<8)
#define KEY_PRESSED_OFFSET_F           ((uint32_t)0x01<<9)
#define KEY_PRESSED_OFFSET_G           ((uint32_t)0x01<<10)
#define KEY_PRESSED_OFFSET_Z           ((uint32_t)0x01<<11)
#define KEY_PRESSED_OFFSET_X           ((uint32_t)0x01<<12)
#define KEY_PRESSED_OFFSET_C           ((uint32_t)0x01<<13)
#define KEY_PRESSED_OFFSET_V           ((uint32_t)0x01<<14)
#define KEY_PRESSED_OFFSET_B           ((uint32_t)0x01<<15)
#define RC_FRAME_LENGTH 18u
///////*****没用到hhh***********/////////
//按键结构体定义
typedef enum
{
	W,
	S,
	A,
	D,
	SHIFT,
	CTRL,
	Q,
	E,
	R,
	F,
	G,
	Z,
	X,
	C,
	V,
	B,
	
	PRESS_L,	//鼠标左键
	PRESS_R		//鼠标右键
}Key_Mouse_e;
//按键状态类型结构体定义
typedef enum
{
	TAP_LONG,		//长按
	TAP_SHORT,		//短按
	TAP_KEEP,		//持续按
	TAP_PROTECT,	//误触保护
	TAP_TIMES		//状态按键次数
	
}STATUS_e;
//按键总结构体定义
typedef struct
{
	Key_Mouse_e kind;		//按键类型
	STATUS_e    status;		//按键状态
	int16_t cnt;			//按下持续时间
	int8_t flag;			//当前状态标志位
	int8_t flag_last;		//上次标志位
}Key_Mouse_t;

void Remote_Init(void);
void Remote_Receive(uint8_t *pData);
void Remote_Mouse_and_Key(RC_Ctl_t* RC,Key_Mouse_t* Key_Mouse);
void Remote_Single_Eetection(Key_Mouse_t* action,int status);

extern RC_Ctl_t RC_CtrlData;
extern Key_Mouse_t key_mouse[18];
#endif
