#include "cra.h"

/****************** M_A 结构体定义*******************/
CRA_R170_90_t CRA_R170_90_1;
CRA_R170_90_t CRA_R170_90_2;
CRA_R170_90_t cra;
/***************************************************/

/*
注意：
电机CAN的发送ID
发送数据长度，第一位代码？

发送时
Data[1] = (uint8_t)数据;
Data[2] = (uint8_t)数据>>8;
Data[3] = (uint8_t)数据>>16;
Data[4] = (uint8_t)数据>>24;

用|或		CRA_R170_90_1->Mode=(msg->Data[1]+(msg->Data[2]<<8)+(msg->Data[3]<<16)+(msg->Data[4]<<24));

*/


//can1

//************************************__电机内置参数函数__********************************************//

/********************************
*@Brief： 机械臂各轴pid输出计算函数
*@Cal：   内部或外部
*@param:  机械臂结构体 ,msg,
*@Note:   无
*@RetVal: 无
********************************/

void CRA_R170_90_Information_Receive(CanRxMsg *msg,CRA_R170_90_t *CRA_R170_90)
{
	if(msg->DLC == 8)
	{
			CRA_R170_90->Currents =(msg->Data[0])|(msg->Data[1]<<8);
			CRA_R170_90->V			  =(msg->Data[2])|(msg->Data[3]<<8);
			CRA_R170_90->position	=(msg->Data[4])|(msg->Data[5]<<8)|(msg->Data[6]<<16)|(msg->Data[7]<<24);
	}
	else
	{
		switch(msg->Data[0])
	 { 
		case 0x03:
		{
			CRA_R170_90->Mode=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		
		case 0x04:
		{
			CRA_R170_90->Currents=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		
		case 0x05:
		{
			CRA_R170_90->Currents_ref=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		
		case 0x06:
		{
			CRA_R170_90->V=((msg->Data[1])|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;		
		
		case 0x43:
		{
			CRA_R170_90->V=((msg->Data[1])|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		
		case 0x07:
		{
			CRA_R170_90->V_ref=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		
		case 0x08:
		{ 
			CRA_R170_90->position_now=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		
		case 0x09:
		{           
			CRA_R170_90->position_ref=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		
		case 0x0A:
		{             
			CRA_R170_90->DTC2=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
			CRA_R170_90->DTC=msg->Data[1];
			CRA_R170_90->DTC1=msg->Data[3];
		}break;
		
		case 0x10:
		{             
			CRA_R170_90->speed_P=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		
		case 0x11:
		{             
			CRA_R170_90->speed_I=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
				
		case 0x18:
		{             
			CRA_R170_90->Speed_max=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		
		case 0x19:
		{             
			CRA_R170_90->Speed_min=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		
		case 0x33:
		{             
			CRA_R170_90->speed_D=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		
		case 0x12:
		{             
			CRA_R170_90->angle_P=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		
		case 0x34:
		{             
			CRA_R170_90->angle_I=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		
		case 0x13:
		{             
			CRA_R170_90->angle_D=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		
		case 0x35:
		{             
			CRA_R170_90->I_max=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		
		case 0x36:
		{             
			CRA_R170_90->I_min=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		
		case 0x1A:
		{
			CRA_R170_90->position_max=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		
		case 0x1B:
		{
			CRA_R170_90->position_min=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		
		case 0x31:
		{
			CRA_R170_90->Temperature=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		
		case 0x54:
		{
			CRA_R170_90->Position_offset_get=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		
		case 0x2E:
		{
			CRA_R170_90->CAN_ID=(msg->Data[1]|(msg->Data[2]<<8));
		}break;
		
		case 0x3F:
		{
			CRA_R170_90->Baud_rate=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
		}break;
		

		default:
		{
		}break;
	 }
	}

	
	CRA_R170_90->V 				 = (float)(CRA_R170_90->V)/100/80*360;//减速比80
	CRA_R170_90->V_ref		 = (float)(CRA_R170_90->V_ref)/100/80*360; //减速比80
	CRA_R170_90->Angle 		 = ((float)(CRA_R170_90->position))/65536/81*360;//减速比80
	CRA_R170_90->Angle_ref = ((float)(CRA_R170_90->position_ref))/65536/80*360;//减速比80
	CRA_R170_90->Angle_max = ((float)(CRA_R170_90->position_max))/65536/80*360;  //减速比80
	CRA_R170_90->Angle_min = ((float)(CRA_R170_90->position_min))/65536/80*360;  //减速比80;
	
}



/*******************************
*@Brief： 储存参数到Flash
*@Cal：   内部或外部  0E
*@param:  CANx ID
*@Note:   无
*@RetVal: 无
*******************************/	
void CRA_R170_Save_to_Flash(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x0E;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}


/*******************************
*@Brief： 获取 电流 速度 位置
*@Cal：   内部或外部
*@param:  CANx ID
*@Note:   无
*@RetVal: 无
*******************************/	
void CRA_R170_I_Speed_Position_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x41;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/*******************************
*@Brief： 获取 异常状态
*@Cal：   内部或外部
*@param:  CANx ID  0A
*@Note:   无
*@RetVal: 无
*******************************/	
void CRA_R170_Exception_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x0A;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/*******************************
*@Brief： 获取 编码器电池电压
*@Cal：   内部或外部
*@param:  CANx ID
*@Note:   无
*@RetVal: 无
*******************************/	
void CRA_R170_Encoder_cell_voltage_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x78;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}


/********************************
*@Brief： 获取电机温度
*@Cal：   内部或外部
*@param:  CANx，ID
*@Note:   无
*@RetVal: 无
********************************/	
void CRA_R170_Temp_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x31;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/********************************
*@Brief： 获取最小负向允许速度
*@Cal：   内部或外部
*@param:  CANx，ID
*@Note:   无
*@RetVal: 无
********************************/	
void CRA_R170_Speed_min_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x19;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/********************************
*@Brief： 获取最大正向允许速度
*@Cal：   内部或外部
*@param:  CANx，ID
*@Note:   无
*@RetVal: 无
********************************/	
void CRA_R170_Speed_max_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x18;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/********************************
*@Brief： 获取最小负电流
*@Cal：   内部或外部
*@param:  CANx，ID
*@Note:   无
*@RetVal: 无
********************************/	
void CRA_R170_I_min_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x36;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/********************************
*@Brief： 获取最大正电流
*@Cal：   内部或外部
*@param:  CANx，35
*@Note:   无
*@RetVal: 无
********************************/	
void CRA_R170_I_max_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x35;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/********************************
*@Brief： 获取最大位置
*@Cal：   内部或外部
*@param:  CANx，ID  1A
*@Note:   无
*@RetVal: 无
********************************/	
void CRA_R170_Position_max_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x1A;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/********************************
*@Brief： 获取最小负向位置
*@Cal：   内部或外部
*@param:  CANx，1A
*@Note:   无
*@RetVal: 无
********************************/	
void CRA_R170_Position_min_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x1B;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}


/********************************
*@Brief： 获取角度环微分
*@Cal：   内部或外部
*@param:  CANx，13
*@Note:   无
*@RetVal: 无
********************************/	
void CRA_R170_Angle_D_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x13;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/********************************
*@Brief： 获取角度环积分
*@Cal：   内部或外部
*@param:  CANx，34
*@Note:   无
*@RetVal: 无
********************************/	
void CRA_R170_Angle_I_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x34;
	
	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/********************************
*@Brief： 获取角度环比例
*@Cal：   内部或外部
*@param:  CANx，12
*@Note:   无
*@RetVal: 无
********************************/	
void CRA_R170_Angle_P_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x12;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/********************************
*@Brief： 获取速度环微分
*@Cal：   内部或外部
*@param:  CANx，33
*@Note:   无
*@RetVal: 无
********************************/	
void CRA_R170_Speed_D_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x33;
	
	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/********************************
*@Brief： 获取速度环积分
*@Cal：   内部或外部
*@param:  CANx，11
*@Note:   无
*@RetVal: 无
********************************/	
void CRA_R170_Speed_I_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x11;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/********************************
*@Brief： 获取速度环比例
*@Cal：   内部或外部
*@param:  CANx，10
*@Note:   无
*@RetVal: 无
********************************/	
void CRA_R170_Speed_P_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x10;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}


/********************************
*@Brief： 获取电机当前位置
*@Cal：   内部或外部
*@param:  CANx，08
*@Note:   无
*@RetVal: 无
********************************/	

void CRA_R170_Position_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x08;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}


/********************************
*@Brief： 获取电机目标转速
*@Cal：   内部或外部
*@param:  CANx，07
*@Note:   无
*@RetVal: 无
********************************/	
void CRA_R170_Speed_Ref_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x07;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/********************************
*@Brief： 获取电机速度
*@Cal：   内部或外部
*@param:  CANx，06
*@Note:   无
*@RetVal: 无
********************************/	
void CRA_R170_Speed_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x06;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}	

/********************************
*@Brief： 获取电机目标电流
*@Cal：   内部或外部
*@param:  CANx，05
*@Note:   无
*@RetVal: 无
********************************/	
void CRA_R170_I_Ref_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x05;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/********************************
*@Brief： 获取电机电流
*@Cal：   内部或外部
*@param:  CANx，04
*@Note:   无
*@RetVal: 无
********************************/	
void CRA_R170_I_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x04;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}


/********************************
*@Brief： 获取电机为停止模式
*@Cal：   内部或外部
*@param:  CANx，02
*@Note:   无
*@RetVal: 无
********************************/	
void CRA_R170_Stop_Mode(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x02;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}


/********************************
*@Brief： 获取电机运行模式
*@Cal：   内部或外部
*@param:  CANx，03
*@Note:   无
*@RetVal: 无
********************************/	
void CRA_R170_Mode_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x03;
	
	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}




/********************************
*@Brief： 电机模式为电流模式，设置目标电流
*@Cal：   内部或外部
*@param:  CANx，ID, I
*@Note:   无
*@RetVal: 无
********************************/
void CRA_R170_90_I_Mode(CAN_TypeDef *CANx,int ID,int32_t I)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x1C;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)I;
	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(I>>8);
	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(I>>16);
	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(I>>24);
	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}


/********************************
*@Brief： 电机模式为速度模式，设置目标速度
*@Cal：   内部或外部
*@param:  CANx，1D，速度值
*@Note:   无
*@RetVal: 无
********************************/
void CRA_R170_90_Speed_Mode(CAN_TypeDef *CANx,int ID,int32_t speed)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;

	speed=speed*81*100/360;  //减速比81
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x1D;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)speed;
	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(speed>>8);
	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(speed>>16);
	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(speed>>24);
	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/********************************
*@Brief： 电机模式为位置模式，设置目标位置
*@Cal：   内部或外部
*@param:  CANx，1E，位置值
*@Note:   无
*@RetVal: 无
********************************/
void CRA_R170_90_Position_Mode(CAN_TypeDef *CANx,int ID,int32_t position)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x1E;
	
	position=position*81*65536/360;  //减速比81
	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)position;
	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(position>>8);
	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(position>>16);
	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(position>>24);

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/********************************
*@Brief： 设置电流并获取电流速度位置
*@Cal：   内部或外部
*@param:  CANx，42，I
*@Note:   无                              //获取电流速度位置值
*@RetVal: 无
********************************/
void CRA_R170_90_I_Set(CAN_TypeDef *CANx,int ID,int32_t I)
{
	//测试代码一行I=0
	I=0;
	
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x42;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)I;
	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(I>>8);
	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(I>>16);
	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(I>>24);


	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}


/********************************
*@Brief： 设置速度并获取电流速度位置
*@Cal：   内部或外部
*@param:  CANx，43，speed
*@Note:   无                              //获取电流速度位置值
*@RetVal: 无
********************************/
void CRA_R170_90_Speed_Set(CAN_TypeDef *CANx,int ID,int32_t speed)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x43;
	
	speed=speed*81*100/360;  //减速比81
	
	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)speed;
	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(speed>>8);
	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(speed>>16);
	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(speed>>24);

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}


/********************************
*@Brief： 设置位置并获取速度速度位置
*@Cal：   内部或外部
*@param:  CANx，44，position
*@Note:   无                              //获取电流速度位置值
*@RetVal: 无
********************************/

void CRA_R170_90_Position_Set(CAN_TypeDef *CANx,int ID,float position)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;

	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x44;
	
	int32_t position_1 = (int32_t)(position*81*65536/360);  //减速比81

	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)position_1;
	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(position_1>>8);
	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(position_1>>16);
	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(position_1>>24);

//		while((CAN1->TSR&CAN_TSR_TME)==0);
	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/********************************
*@Brief： 设置最大正电流
*@Cal：   内部或外部
*@param:  CANx，20，Imax
*@Note:   无                       
*@RetVal: 无
********************************/
void CRA_R170_90_Imax_Set(CAN_TypeDef *CANx,int ID,int32_t Imax)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x20;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)Imax;
	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(Imax>>8);
	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(Imax>>16);
	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(Imax>>24);

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}


/********************************
*@Brief： 设置最小负向电流
*@Cal：   内部或外部
*@param:  CANx，21，Imin
*@Note:   无                           
*@RetVal: 无
********************************/
void CRA_R170_90_Imin_Set(CAN_TypeDef *CANx,int ID,int32_t Imin)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x21;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)Imin;
	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(Imin>>8);
	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(Imin>>16);
	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(Imin>>24);

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
	
	
}/********************************
*@Brief： 设置最大正向速度
*@Cal：   内部或外部
*@param:  CANx，24，Imax
*@Note:   无                       
*@RetVal: 无
********************************/
void CRA_R170_90_Speed_max_Set(CAN_TypeDef *CANx,int ID,int32_t Speed_max)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x24;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)Speed_max;
	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(Speed_max>>8);
	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(Speed_max>>16);
	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(Speed_max>>24);

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}


/********************************
*@Brief： 设置最小负向速度
*@Cal：   内部或外部
*@param:  CANx，25，Imin
*@Note:   无                           
*@RetVal: 无
********************************/
void CRA_R170_90_Speed_min_Set(CAN_TypeDef *CANx,int ID,int32_t Speed_min)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
	
	Speed_min=Speed_min*81*100/360;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x25;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)Speed_min;
	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(Speed_min>>8);
	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(Speed_min>>16);
	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(Speed_min>>24);

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}




/********************************
*@Brief： 设置速度环比例
*@Cal：   内部或外部
*@param:  CANx，29，Speed_P
*@Note:   无                           
*@RetVal: 无
********************************/
void CRA_R170_90_Speed_P_Set(CAN_TypeDef *CANx,int ID,int32_t Speed_P)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x29;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)Speed_P;
	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(Speed_P>>8);
	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(Speed_P>>16);
	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(Speed_P>>24);

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}


/********************************
*@Brief： 设置速度环积分
*@Cal：   内部或外部
*@param:  CANx，2A，Speed_I
*@Note:   无                           
*@RetVal: 无
********************************/
void CRA_R170_90_Speed_I_Set(CAN_TypeDef *CANx,int ID,int32_t Speed_I)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x2A;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)Speed_I;
	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(Speed_I>>8);
	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(Speed_I>>16);
	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(Speed_I>>24);

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/********************************
*@Brief： 设置位置环比例
*@Cal：   内部或外部
*@param:  CANx，2B，Angle_P
*@Note:   无                           
*@RetVal: 无
********************************/
void CRA_R170_90_Angle_P_Set(CAN_TypeDef *CANx,int ID,int32_t Angle_P)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x2B;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)Angle_P;
	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(Angle_P>>8);
	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(Angle_P>>16);
	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(Angle_P>>24);

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/********************************
*@Brief： 设置位置环积分
*@Cal：   内部或外部
*@param:  CANx，2C，Angle_I
*@Note:   无                           
*@RetVal: 无
********************************/
void CRA_R170_90_Angle_I_Set(CAN_TypeDef *CANx,int ID,int32_t Angle_I)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x2C;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)Angle_I;
	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(Angle_I>>8);
	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(Angle_I>>16);
	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(Angle_I>>24);

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}

/********************************
*@Brief： 设置位置环微分
*@Cal：   内部或外部
*@param:  CANx，2D，Angle_D
*@Note:   无                           
*@RetVal: 无
********************************/
void CRA_R170_90_Angle_D_Set(CAN_TypeDef *CANx,int ID,int32_t Angle_D)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x2D;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)Angle_D;
	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(Angle_D>>8);
	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(Angle_D>>16);
	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(Angle_D>>24);

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}


/********************************
*@Brief： 设置CAN  ID
*@Cal：   内部或外部
*@param:  CANx，2E，CAN_ID
*@Note:   ID在1~127之间             
*@RetVal: 无
********************************/
void CRA_R170_90_CAN_ID_Set(CAN_TypeDef *CANx,int ID,int32_t CAN_ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x2E;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)CAN_ID;
	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(CAN_ID>>8);
	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(CAN_ID>>16);
	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(CAN_ID>>24);

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}


/********************************
*@Brief： 设置波特率
*@Cal：   内部或外部
*@param:  CANx，3F，Baud rate
*@Note:   只能选择：1000、500、250、125、100、50
*@RetVal: 无
********************************/
void CRA_R170_90_Baud_rate_Set(CAN_TypeDef *CANx,int ID,int32_t baud_rate)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x3F;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)baud_rate;
	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(baud_rate>>8);
	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(baud_rate>>16);
	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(baud_rate>>24);

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}


/********************************
*@Brief： 设置电流环速度环位置限制开启
*@Cal：   内部或外部
*@param:  CANx，55，on
*@Note:   1开启位置保护，0关闭位置保护
*@RetVal: 无
********************************/
void CRA_R170_90_Position_protection(CAN_TypeDef *CANx,int ID,int32_t on)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x02;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x55;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[1]=on;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}


/********************************
*@Brief： 获取当前的位置偏移
*@Cal：   内部或外部
*@param:  CANx，54，position_offset_get
*@Note:   无             
*@RetVal: 无
********************************/
void CRA_R170_90_Position_Offset_Get(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x54;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
	
}


/********************************
*@Brief： 设置位置偏移
*@Cal：   内部或外部
*@param:  CANx，53，position_offset_set
*@Note:   无             读取08和54，下发参数两个值加起来就是把当前位置设置成0点              
*@RetVal: 无
********************************/
void CRA_R170_90_Position_Offset_Set(CAN_TypeDef *CANx,int ID,int32_t position_offset_set)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x53;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)position_offset_set;
	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(position_offset_set>>8);
	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(position_offset_set>>16);
	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(position_offset_set>>24);

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}



/********************************
*@Brief： 设置电机零点函数
*@Cal：   内部或外部
*@param:  无
*@Note:   无             读取08和54，下发参数两个值加起来就是把当前位置设置成0点              
*@RetVal: 无
********************************/
void CRA_R170_90_ZERO_Set(CAN_TypeDef *CANx,int ID)
{
	int static Timer_CRA_ZERO=0;
	Timer_CRA_ZERO++;
	int32_t position_offset_set;

	if(Timer_CRA_ZERO % 5 == 0)
	{
		CRA_R170_Position_Get(CANx,ID);  //ID为1、2
	}
	
	if(Timer_CRA_ZERO % 5 == 1 )
	{
		CRA_R170_90_Position_Offset_Get(CANx,ID);	//ID为1、2
	}
	
	if(Timer_CRA_ZERO % 5 == 2 )
	{	
			if(ID == 1)
			{
				position_offset_set = CRA_R170_90_1.Position_offset_get + CRA_R170_90_1.position_now;
			}
			if(ID == 2)
			{
				position_offset_set = CRA_R170_90_2.Position_offset_get + CRA_R170_90_2.position_now;
			}
	}
	
	if(Timer_CRA_ZERO % 5 == 3 )
	{
		CRA_R170_90_Position_Offset_Set(CANx,ID,position_offset_set);
	}
	
}

/*******************************
*@Brief： 清除 异常状态
*@Cal：   内部或外部
*@param:  CANx ID  0B
*@Note:   无
*@RetVal: 无
*******************************/	
void CRA_R170_Wrong_Clear(CAN_TypeDef *CANx,int ID)
{
	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
	
	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
	
	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x0B;

	CAN_TransmitStatus(CANx,CAN_Transmit(CANx,&Motor_HCRA_R170_90_CanTxMsg));
}
