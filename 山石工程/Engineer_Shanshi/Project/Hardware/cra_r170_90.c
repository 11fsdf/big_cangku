//#include "stm32f4xx.h"                  // Device header
//#include "encoder.h"
//#include "cra_r170_90.h"

////需要设置并读取两环pid	设置id 设置位置模式 消息接收
//CRA_R170_90_t cra;
//void cra_DataReceive(CanRxMsg *msg,CRA_R170_90_t *CRA_R170_90)
//{
//	if(msg->DLC == 8)
//	{
//			CRA_R170_90->Currents =(msg->Data[0])|(msg->Data[1]<<8);
//			CRA_R170_90->V			  =(msg->Data[2])|(msg->Data[3]<<8);
//			CRA_R170_90->position	=(msg->Data[4])|(msg->Data[5]<<8)|(msg->Data[6]<<16)|(msg->Data[7]<<24);
//	}
//	else
//	{
//		switch(msg->Data[0])
//	 { 
//		case 0x03:
//		{
//			CRA_R170_90->Mode=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		
//		case 0x04:
//		{
//			CRA_R170_90->Currents=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		
//		case 0x05:
//		{
//			CRA_R170_90->Currents_ref=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		
//		case 0x06:
//		{
//			CRA_R170_90->V=((msg->Data[1])|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;		
//		
//		case 0x43:
//		{
//			CRA_R170_90->V=((msg->Data[1])|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		
//		case 0x07:
//		{
//			CRA_R170_90->V_ref=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		
//		case 0x08:
//		{ 
//			CRA_R170_90->position_now=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		
//		case 0x09:
//		{           
//			CRA_R170_90->position_ref=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		
//		case 0x0A:
//		{             
//			//CRA_R170_90->DTC=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//			CRA_R170_90->DTC=msg->Data[1];
//			CRA_R170_90->DTC1=msg->Data[3];
//		}break;
//		
//		case 0x10:
//		{             
//			CRA_R170_90->speed_P=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		
//		case 0x11:
//		{             
//			CRA_R170_90->speed_I=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//				
//		case 0x18:
//		{             
//			CRA_R170_90->Speed_max=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		
//		case 0x19:
//		{             
//			CRA_R170_90->Speed_min=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		
//		case 0x33:
//		{             
//			CRA_R170_90->speed_D=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		
//		case 0x12:
//		{             
//			CRA_R170_90->angle_P=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		
//		case 0x34:
//		{             
//			CRA_R170_90->angle_I=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		
//		case 0x13:
//		{             
//			CRA_R170_90->angle_D=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		
//		case 0x35:
//		{             
//			CRA_R170_90->I_max=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		
//		case 0x36:
//		{             
//			CRA_R170_90->I_min=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		
//		case 0x1A:
//		{
//			CRA_R170_90->position_max=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		
//		case 0x1B:
//		{
//			CRA_R170_90->position_min=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		
//		case 0x31:
//		{
//			CRA_R170_90->Temperature=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		
//		case 0x54:
//		{
//			CRA_R170_90->Position_offset_get=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		
//		case 0x2E:
//		{
//			CRA_R170_90->CAN_ID=(msg->Data[1]|(msg->Data[2]<<8));
//		}break;
//		
//		case 0x3F:
//		{
//			CRA_R170_90->Baud_rate=(msg->Data[1]|(msg->Data[2]<<8)|(msg->Data[3]<<16)|(msg->Data[4]<<24));
//		}break;
//		

//		default:
//		{
//		}break;
//	 }
//	}

//	
//	CRA_R170_90->V 				 = (float)(CRA_R170_90->V)/100/80*360;//减速比80
//	CRA_R170_90->V_ref		 = (float)(CRA_R170_90->V_ref)/100/80*360; //减速比80
//	CRA_R170_90->Angle 		 = ((float)(CRA_R170_90->position))/65536/81*360;//减速比80
//	CRA_R170_90->Angle_ref = ((float)(CRA_R170_90->position_ref))/65536/80*360;//减速比80
//	CRA_R170_90->Angle_max = ((float)(CRA_R170_90->position_max))/65536/80*360;  //减速比80
//	CRA_R170_90->Angle_min = ((float)(CRA_R170_90->position_min))/65536/80*360;  //减速比80;
//	
//	
////	v->ecd_angle = CRA_R170_90->Total_Angle;
////	v->filter_rate = = CRA_R170_90->V;
//}

//void cra_SetPosition(int ID,float set_angle)//设置位置
//{
//	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;

//	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
//	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
//	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
//	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x44;
//	
//	int32_t position_1 = (int32_t)(set_angle*81*65536/360);  //减速比81

//	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)position_1;
//	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(position_1>>8);
//	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(position_1>>16);
//	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(position_1>>24);

////		while((CAN1->TSR&CAN_TSR_TME)==0);
////	CAN_TransmitStatus(CAN1,CAN_Transmit(CAN1,&Motor_HCRA_R170_90_CanTxMsg));
//	CAN_Transmit(CAN1,&Motor_HCRA_R170_90_CanTxMsg);
//	
//	
//}

//void cra_SetId(int ID,int32_t set_ID)//设置ID
//{
//	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
//	
//	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
//	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
//	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
//	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x2E;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)set_ID;
//	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(set_ID>>8);
//	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(set_ID>>16);
//	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(set_ID>>24);

//	CAN_TransmitStatus(CAN1,CAN_Transmit(CAN1,&Motor_HCRA_R170_90_CanTxMsg));
//}

//void cra_SetPosMode(int ID,int32_t position)//设置位置模式
//{
//	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
//	
//	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
//	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
//	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
//	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x1E;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)position;
//	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(position>>8);
//	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(position>>16);
//	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(position>>24);
//	CAN_TransmitStatus(CAN1,CAN_Transmit(CAN1,&Motor_HCRA_R170_90_CanTxMsg));
//}

//void cra_SetSpeed_Kp(int ID,int32_t kp)
//{
//	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
//	
//	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
//	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
//	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
//	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x29;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)kp;
//	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(kp>>8);
//	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(kp>>16);
//	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(kp>>24);

//	CAN_TransmitStatus(CAN1,CAN_Transmit(CAN1,&Motor_HCRA_R170_90_CanTxMsg));
//}
//void cra_SetSpeed_Ki(int ID,int32_t ki)
//{
//	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
//	
//	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
//	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
//	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
//	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x2A;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)ki;
//	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(ki>>8);
//	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(ki>>16);
//	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(ki>>24);

//	CAN_TransmitStatus(CAN1,CAN_Transmit(CAN1,&Motor_HCRA_R170_90_CanTxMsg));
//}
///*
//void cra_SetSpeed_Kd(int ID,int32_t kd)
//{
////速度环没有微分
//}
//*/
//void cra_SetPos_Kp(int ID,int32_t kp)
//{
//	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
//	
//	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
//	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
//	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
//	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x2B;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)kp;
//	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(kp>>8);
//	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(kp>>16);
//	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(kp>>24);

//	CAN_TransmitStatus(CAN1,CAN_Transmit(CAN1,&Motor_HCRA_R170_90_CanTxMsg));
//}
//void cra_SetPos_Ki(int ID,int32_t ki)
//{
//	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
//	
//	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
//	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
//	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
//	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x2C;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)ki;
//	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(ki>>8);
//	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(ki>>16);
//	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(ki>>24);

//	CAN_TransmitStatus(CAN1,CAN_Transmit(CAN1,&Motor_HCRA_R170_90_CanTxMsg));
//}
//void cra_SetPos_Kd(int ID,int32_t kd)
//{
//	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
//	
//	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
//	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
//	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
//	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x2D;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[1]=(uint8_t)kd;
//	Motor_HCRA_R170_90_CanTxMsg.Data[2]=(uint8_t)(kd>>8);
//	Motor_HCRA_R170_90_CanTxMsg.Data[3]=(uint8_t)(kd>>16);
//	Motor_HCRA_R170_90_CanTxMsg.Data[4]=(uint8_t)(kd>>24);

//	CAN_TransmitStatus(CAN1,CAN_Transmit(CAN1,&Motor_HCRA_R170_90_CanTxMsg));
//}

//void cra_GetSpeed_Kp(int ID)
//{
//	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
//	
//	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
//	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
//	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
//	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x10;

//	CAN_TransmitStatus(CAN1,CAN_Transmit(CAN1,&Motor_HCRA_R170_90_CanTxMsg));
//}

//void cra_GetSpeed_Ki(int ID)
//{
//	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
//	
//	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
//	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
//	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
//	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x11;

//	CAN_TransmitStatus(CAN1,CAN_Transmit(CAN1,&Motor_HCRA_R170_90_CanTxMsg));
//}

//void cra_GetSpeed_Kd(int ID)
//{
//	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
//	
//	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
//	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
//	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
//	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x33;

//	CAN_TransmitStatus(CAN1,CAN_Transmit(CAN1,&Motor_HCRA_R170_90_CanTxMsg));
//}

//void cra_GetPos_Kp(int ID)
//{
//	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
//	
//	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
//	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
//	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
//	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x12;

//	CAN_TransmitStatus(CAN1,CAN_Transmit(CAN1,&Motor_HCRA_R170_90_CanTxMsg));
//}

//void cra_GetPos_Ki(int ID)
//{
//	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
//	
//	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
//	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
//	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
//	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x34;

//	CAN_TransmitStatus(CAN1,CAN_Transmit(CAN1,&Motor_HCRA_R170_90_CanTxMsg));
//}

//void cra_GetPos_Kd(int ID)
//{
//	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
//	
//	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
//	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
//	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
//	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x01;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x13;

//	CAN_TransmitStatus(CAN1,CAN_Transmit(CAN1,&Motor_HCRA_R170_90_CanTxMsg));
//}

//void cra_SendTest(int ID)
//{
//	CanTxMsg Motor_HCRA_R170_90_CanTxMsg;
//	
//	Motor_HCRA_R170_90_CanTxMsg.StdId = ID;
//	Motor_HCRA_R170_90_CanTxMsg.IDE = CAN_Id_Standard;
//	Motor_HCRA_R170_90_CanTxMsg.RTR = CAN_RTR_Data;
//	Motor_HCRA_R170_90_CanTxMsg.DLC = 0x05;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[0]=0x1D;
//	
//	Motor_HCRA_R170_90_CanTxMsg.Data[1]=0xE8;
//	Motor_HCRA_R170_90_CanTxMsg.Data[2]=0x03;
//	Motor_HCRA_R170_90_CanTxMsg.Data[3]=0x00;
//	Motor_HCRA_R170_90_CanTxMsg.Data[4]=0x00;

//	CAN_TransmitStatus(CAN1,CAN_Transmit(CAN1,&Motor_HCRA_R170_90_CanTxMsg));
//}



