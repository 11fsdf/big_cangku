#include "public.h"

PID_t m3508_1_v,m3508_2_v,m3508_3_v,m3508_4_v;
PID_t m3508_1_p,m3508_2_p,m3508_3_p,m3508_4_p;
PID_t gm6020_1_v,gm6020_1_p;
PID_t M3508_Craw_Speed_PID;//夹爪pid
PID_t M3508_Craw_Angle_PID;

void PID_Clear(PID_t *p)
{
	p->Err0=0;				
	p->Err1=0;
	p->ErrInt=0;
}

void PID_Set(PID_t *p,float kp,float ki,float kd,float outmax,float outmin)
{
	p->Kp = kp;
	p->Ki = ki;
	p->Kd = kd;
	
	p->OutMax = outmax;
	p->OutMin = outmin;
	
}

float PID_calc_speedloop(PID_t *p,Encoder_t *q)//p是环 q  是数据
{
	p->Err0 = p->Err1;
	p->Actual = q->speed;
	p->Err1 = p->Target - p->Actual;
	p->ErrInt+= p->Err1;
	p->Out = p->Kp*p->Err1 + p->Ki*p->ErrInt + p->Kd*(p->Err1 - p->Err0);
	
	if(p->Out > p->OutMax)		{p->Out = p->OutMax;}
	if(p->Out < p->OutMin)		{p->Out = p->OutMin;}

	if(p->ErrInt > 1000 )		{p->ErrInt =  1000;}
	if(p->ErrInt < -1000)		{p->ErrInt = -1000;}
	return p->Out;
}

float PID_calc_locateloop(PID_t *p,Encoder_t *q)//p是环 q  是数据
{
	p->Err0 = p->Err1;
	p->Actual = q->angle_cnt;
	p->Err1 = p->Target - p->Actual;
	p->ErrInt+= p->Err1;
	p->Out = p->Kp*p->Err1 + p->Ki*p->ErrInt + p->Kd*(p->Err1 - p->Err0);
	
	if(p->Out > p->OutMax)	{p->Out = p->OutMax;}
	if(p->Out < p->OutMin)	{p->Out = p->OutMin;}

	if(p->ErrInt > 200 )		{p->ErrInt =  200;}
	if(p->ErrInt < -200)		{p->ErrInt = -200;}
	return p->Out;
}

void PID_Init(void)
{
	PID_Set(&m3508_1_v,15.0f,0.0f,10.0f,16000.0f,-16000.0f);
	PID_Set(&m3508_2_v,15.0f,0.0f,10.0f,16000.0f,-16000.0f);
	PID_Set(&m3508_3_v,15.0f,0.0f,10.0f,16000.0f,-16000.0f);
	PID_Set(&m3508_4_v,15.0f,0.0f,10.0f,16000.0f,-16000.0f);
	
	PID_Set(&m3508_1_p,0.8f,0.05f,0.5f,400.0f,-400.0f);
	PID_Set(&m3508_2_p,0.8f,0.05f,0.5f,400.0f,-400.0f);
	PID_Set(&m3508_3_p,0.8f,0.05f,0.5f,400.0f,-400.0f);
	PID_Set(&m3508_4_p,0.8f,0.05f,0.5f,400.0f,-400.0f);
	
//	PID_Set(&gm6020_1_v,100.0f,0.0f,10.0f,25000.0f,-25000.0f);
//	PID_Set(&gm6020_1_p,0.5f,0.0f,0.01f,200.0f,-200.0f);
	
	PID_Set(&gm6020_1_v,40.0f,0.0f,10.0f,28000.0f,-28000.0f);
	PID_Set(&gm6020_1_p,20.0f,0.0f,0.01f,200.0f,-200.0f);
    
    
    PID_Set(&M3508_Craw_Speed_PID,15.0f,0.0f,0.0f,16384.0f,-16384.0f);//夹爪PID初始化
    PID_Set(&M3508_Craw_Angle_PID,0.0f,1.0f,0.0f,2000.0f,-2000.0f);
}
