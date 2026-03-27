#ifndef __CRA_R170_90_H__
#define __CRA_R170_90_H__

//#include "stm32f4xx.h"                  // Device header
//#include "encoder.h"

//typedef struct
//{
//	int16_t CAN_ID;
////	Exception_State_e Exception;
////	
////	Operating_State_e Operating_State;//运行状态
//	int32_t Voltage;//电源电压
//	int32_t DTC;//故障码
//	int32_t DTC1;//故障码
//	
//	int32_t position; //位置
//	int32_t position_now; //位置,用于设置位置零点
//	int32_t position_ref; //位置
//	int32_t position_min; //位置
//	int32_t position_max; //位置

//	
//	float Angle;//单圈绝对值角度
//	int32_t Total_Angle;//多圈绝对值角度
//	int32_t Angle_ref;
//	int32_t Currents;//电流    mA	
//	int32_t Currents_ref;//目标电流    mA	
//	
//	int32_t Speed_out;  //电机输出电流
//	
//	int32_t V;//电机转速
//	int32_t V_ref;//电机目标转速

//	
//	int32_t Baud_rate; //波特率

//	int32_t I_max;
//	int32_t I_min;
//	int32_t Angle_max;
//	int32_t Angle_min;
//	int16_t Speed_max; //正向Vmax
//	int16_t Speed_min; //反向Vmin
//	
//	uint16_t Temperature;//温度
//	uint16_t Mode; //点击运行模式
//	
//	uint16_t speed_P;
//	uint16_t speed_I;
//	uint16_t speed_D;
//	uint16_t angle_P;
//	uint16_t angle_I;
//	uint16_t angle_D;
//	
//	int32_t Position_offset_get;//获取位置偏移
//	int32_t Position_offset_set;//设置位置偏移，设置零点
//	

//}CRA_R170_90_t;		

//void cra_DataReceive(CanRxMsg *msg,CRA_R170_90_t *CRA_R170_90);
//void cra_SetPosition(int ID,float set_angle);	//设置角度
//void cra_SetId(int ID,int32_t set_ID);			//设置ID
//void cra_SetPosMode(int ID,int32_t position);	//位置模式设置

//void cra_SetSpeed_Kp(int ID,int32_t kp);
//void cra_SetSpeed_Ki(int ID,int32_t ki);
//void cra_SetPos_Kp(int ID,int32_t kp);
//void cra_SetPos_Ki(int ID,int32_t ki);
//void cra_SetPos_Kd(int ID,int32_t kd);

//void cra_SendTest(int ID);

#endif
