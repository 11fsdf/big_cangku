#ifndef __CRA_H__
#define __CRA_H__



#include "stm32f4xx.h" 
/************************************************** 结构体定义 *****************************************************************/

typedef enum
{ 
	Software_error			,                 //软件错误，如电机运行时写入FLASH等
	U_big								,
	U_small							,
	Startup_error				,                 //启动错误
	Velocity_feedback_error   ,           //速度反馈错误
	I_big											,
  Encoder_communication_error  ,				//编码器通讯错误
  motor_temperature_high       ,
	Board_temperature_high       ,       //电路板温度
	
} Exception_State_e;  //异常状态枚举

typedef struct
{
	int16_t CAN_ID;

	int32_t Voltage;//电源电压
	int32_t DTC;//故障码
	int32_t DTC1;//故障码
	int32_t DTC2;//故障码
	
	int32_t position; //位置
	int32_t position_now; //位置,用于设置位置零点
	int32_t position_ref; //位置
	int32_t position_min; //位置
	int32_t position_max; //位置

	
	float Angle;//单圈绝对值角度
	int32_t Total_Angle;//多圈绝对值角度
	int32_t Angle_ref;
	int32_t Currents;//电流    mA	
	int32_t Currents_ref;//目标电流    mA	
	
	int32_t Speed_out;  //电机输出电流
	
	int32_t V;//电机转速
	int32_t V_ref;//电机目标转速

	
	int32_t Baud_rate; //波特率

	int32_t I_max;
	int32_t I_min;
	int32_t Angle_max;
	int32_t Angle_min;
	int16_t Speed_max; //正向Vmax
	int16_t Speed_min; //反向Vmin
	
	uint16_t Temperature;//温度
	uint16_t Mode; //点击运行模式
	
	uint16_t speed_P;
	uint16_t speed_I;
	uint16_t speed_D;
	uint16_t angle_P;
	uint16_t angle_I;
	uint16_t angle_D;
	
	int32_t Position_offset_get;//获取位置偏移
	int32_t Position_offset_set;//设置位置偏移，设置零点
	

}CRA_R170_90_t;		
											
/********************************************************************************************************************************/


/******************* 结构体or变量的声明 **********/
extern CRA_R170_90_t CRA_R170_90_1;
extern CRA_R170_90_t CRA_R170_90_2;


/***********************************************/


/****************** 函 数 声 明 ********************************/
void CRA_R170_90_Information_Receive(CanRxMsg * msg,CRA_R170_90_t *CRA_R170_90);

void CRA_R170_I_Speed_Position_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_Encoder_cell_voltage_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_Exception_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_Save_to_Flash(CAN_TypeDef *CANx,int ID);

void CRA_R170_Temp_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_Speed_min_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_Speed_max_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_I_min_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_I_max_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_Angle_D_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_Angle_I_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_Angle_P_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_Speed_D_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_Speed_I_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_Speed_P_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_Position_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_Speed_Ref_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_Speed_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_I_Ref_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_I_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_Stop_Mode(CAN_TypeDef *CANx,int ID);
void CRA_R170_Mode_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_Position_min_Get(CAN_TypeDef *CANx,int ID);
void CRA_R170_Position_max_Get(CAN_TypeDef *CANx,int ID);

void CRA_R170_90_I_Mode(CAN_TypeDef *CANx,int ID,int32_t I);                //控制模式设置
void CRA_R170_90_Speed_Mode(CAN_TypeDef *CANx,int ID,int32_t speed);
void CRA_R170_90_Position_Mode(CAN_TypeDef *CANx,int ID,int32_t position);

void CRA_R170_90_I_Set(CAN_TypeDef *CANx,int ID,int32_t I);                 //目标 电流、速度、角度 设置
void CRA_R170_90_Speed_Set(CAN_TypeDef *CANx,int ID,int32_t speed);
void CRA_R170_90_Position_Set(CAN_TypeDef *CANx,int ID,float position);

void CRA_R170_90_Imax_Set(CAN_TypeDef *CANx,int ID,int32_t Imax);           //最大最小值设置
void CRA_R170_90_Imin_Set(CAN_TypeDef *CANx,int ID,int32_t Imin_);
void CRA_R170_90_Speed_max_Set(CAN_TypeDef *CANx,int ID,int32_t Speed_max);
void CRA_R170_90_Speed_min_Set(CAN_TypeDef *CANx,int ID,int32_t Speed_min);

void CRA_R170_90_Speed_P_Set(CAN_TypeDef *CANx,int ID,int32_t Speed_P);     // PID内环设置
void CRA_R170_90_Speed_I_Set(CAN_TypeDef *CANx,int ID,int32_t Speed_I);
void CRA_R170_90_Angle_P_Set(CAN_TypeDef *CANx,int ID,int32_t Angle_P);
void CRA_R170_90_Angle_I_Set(CAN_TypeDef *CANx,int ID,int32_t Angle_I);
void CRA_R170_90_Angle_D_Set(CAN_TypeDef *CANx,int ID,int32_t Angle_D);

void CRA_R170_90_Baud_rate_Set(CAN_TypeDef *CANx,int ID,int32_t baud_rate); //波特率
void CRA_R170_90_Position_protection(CAN_TypeDef *CANx,int ID,int32_t on); 


void CRA_R170_90_CAN_ID_Set(CAN_TypeDef *CANx,int ID,int32_t CAN_ID);       //设置 ID

void CRA_R170_90_Position_Offset_Get(CAN_TypeDef *CANx,int ID);							//获取位置偏移
void CRA_R170_90_Position_Offset_Set(CAN_TypeDef *CANx,int ID,int32_t position_offset_set); //设定位置偏移
void CRA_R170_90_ZERO_Set(CAN_TypeDef *CANx,int ID);											  //设为零点函数（供调用）	

/***************************************************************/
void CRA_R170_Wrong_Clear(CAN_TypeDef *CANx,int ID);
extern CRA_R170_90_t cra;

#endif



