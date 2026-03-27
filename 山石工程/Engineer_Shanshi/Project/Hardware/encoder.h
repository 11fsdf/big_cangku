#ifndef __ENCODER_H__
#define __ENCODER_H__
#include <stm32f4xx.h>

typedef struct
{
//m3508 or mg6020
	int16_t angle;			//机械角度0~8191
	float angle_read;		//0-360
	float angle_last;		//0-360
	float angle_diff;		//用0-360
	float angle_cnt;		//总圈数角度
	int16_t speed;			//转速---单位rpm
	int16_t current;		//电流
	int16_t temperature;	//只有data6---C
	float round;			//转动圈数
	float off_set;
	int32_t speed_read;     //把传回的速度数据处理为  尾部转子转速 未加减速箱
	
//达妙
	float P_fdb;			//位置反馈
	float V_fdb;			//速度反馈
	float T_fdb;			//扭矩反馈
	
	float P_ref;			//位置当前
	float V_ref;			//速度当前
	float T_ref;			//扭矩当前
	
	float P_sed;			//位置发送
	float V_sed;			//速度发送
	
	int16_t err;			//达妙的err反馈
	int16_t T_MOS;			//mos温度
	int16_t T_Rotor;		//rorot温度
	float dm_offset;		//达妙初偏角
	int16_t dm_angle;       //可读角度
	
}Encoder_t;

//角组
typedef struct
{
	float angle1;
	float angle2;
	float angle3;
	float angle4;
	float angle5;
	float angle6;
	float angle7;
}Angle_t;

typedef struct
{
	float angle1;
	float angle2;
	float angle3;
	float angle4;
	float angle5;
	float angle6;
	float angle7;
	
}Angle_fdb;


extern Encoder_t dm_4310_1;
extern Encoder_t dm_4310_2;
extern Encoder_t dm_4310_3;

extern Encoder_t dm_8190_1;
extern Encoder_t dm_8190_2;

extern Encoder_t cra_r170_1;

extern Encoder_t m3508_1;
extern Encoder_t m3508_2;
extern Encoder_t m3508_3;
extern Encoder_t m3508_4;

extern Encoder_t gm6020_1;

extern Angle_t angle_num;
extern Angle_fdb angle_fdb;

extern Encoder_t M3508_Craw;

void Read_Angle(void);
void FDB_Angle(void);

#endif

