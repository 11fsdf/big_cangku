#ifndef __MODE_H__
#define __MODE_H__

typedef enum
{
	Mode_Pos,
	Mode_Eular,
	Mode_Erelay
}Mode_Arm_e;

typedef enum
{
	Low,
	Fas,
	Stop
}Mode_UnderPan_e;


void Mode_Arm_Switch(Mode_Arm_e);
void Mode_Under_Switch(Mode_UnderPan_e);

#endif
