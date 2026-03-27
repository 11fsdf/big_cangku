#ifndef __CONTROL_H__
#define __CONTROL_H__

#include <stm32f4xx.h>

void Control_Task(void);
void Control_Init(void);
void Mode_Choose(int8_t s1,int8_t s2);
void Data_Send(int16_t flag_time);
void Limite_Angle(void);

extern volatile float Angle_Set_6;	

#endif
