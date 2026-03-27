#ifndef __PID_H__
#define __PID_H__

#include "stm32f4xx.h"                  // Device header
#include "encoder.h"

typedef struct
{
	float Target;
	float Actual;
	float Out;
	
	float Err0;
	float Err1;
	float ErrInt;					//int就是integral积分
	
	float ErrIntThreshold;			//积分误差阈值，用来界定积分作用何时启动，调整或停止，防止积分项过度累计造成系统的不稳定或超调
	
	float Kp;
	float Ki;
	float Kd;
	
	float OutMax;
	float OutMin;
	
	float output_deadband;
	float maxerr;
	float maxerrint;
	
}PID_t;

void PID_Clear(PID_t *p);
void PID_Update(PID_t *p);
void PID_Set(PID_t *p,float kp,float ki,float kd,float outmax,float outmin);

float PID_calc_speedloop(PID_t *p,Encoder_t *q);
float PID_calc_locateloop(PID_t *p,Encoder_t *q);
void PID_Init(void);

extern PID_t m3508_1_v,m3508_2_v,m3508_3_v,m3508_4_v;
extern PID_t m3508_1_p,m3508_2_p,m3508_3_p,m3508_4_p;
extern PID_t gm6020_1_v,gm6020_1_p;
extern PID_t M3508_Craw_Speed_PID;//夹爪pid
extern PID_t M3508_Craw_Angle_PID;


#endif
