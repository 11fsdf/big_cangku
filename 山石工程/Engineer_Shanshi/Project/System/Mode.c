#include "public.h"

//没什么用

Mode_Arm_e MODE_ARM;
Mode_UnderPan_e MODE_UNDER;

//模式选择
void Mode_Choose_(void)
{
	if(RC_CtrlData.rc.s1 == 1)MODE_ARM = Mode_Pos;
	if(RC_CtrlData.rc.s1 == 3)MODE_ARM = Mode_Eular;
	if(RC_CtrlData.rc.s1 == 2)MODE_ARM = Mode_Erelay;
	
	if(RC_CtrlData.rc.s2 == 1)MODE_UNDER = Low;
	if(RC_CtrlData.rc.s2 == 3)MODE_UNDER = Fas;
	if(RC_CtrlData.rc.s2 == 2)MODE_UNDER = Stop;
	
	Mode_Under_Switch(MODE_UNDER);
	Mode_Arm_Switch(MODE_ARM);
}

//模式切换机械臂
void Mode_Arm_Switch(Mode_Arm_e mode)
{
	switch(mode)
	{
		case Mode_Pos:break;
		case Mode_Eular:break;
		case Mode_Erelay:break;
	}
	
}
//切换
void Mode_Under_Switch(Mode_UnderPan_e mode)
{
	switch(mode)
	{
		case Low:break;
		case Fas:break;
		case Stop:break;
	}
}

