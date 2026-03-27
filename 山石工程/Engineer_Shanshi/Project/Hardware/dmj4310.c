#include "public.h"
//dm电机接收
void dm_CanBus(CanRxMsg *msg)
{
	switch (msg ->StdId)
	{
		case 0x14:dm4310DataReceive(&dm_4310_1,msg);break;
		case 0x15:dm4310DataReceive(&dm_4310_2,msg);break;
		case 0x16:dm4310DataReceive(&dm_4310_3,msg);break;
		case 0x13:dm4310DataReceive(&dm_8190_1,msg);break;
		case 0x10:dm4310DataReceive(&dm_8190_2,msg);break;
		default : break;
	}
	switch (msg ->StdId)
	{
		case 0x20B:M3508_TransData(msg,&gm6020_1);break;
        case 0x205:M3508_TransData(msg,&M3508_Craw);break;
		default : break;
	}
}

//dm电机数据转化
void dm4310DataReceive(Encoder_t *p,CanRxMsg *msg)//m3508传来数据处理
{
	p->err = msg->Data[0]>>4;
	
//	p->P_fdb = (float)((((int16_t)((msg->Data[1]<<8) | (msg->Data[2]))) -32767)/65535 * 360);   //+-32767   
//	p->V_fdb = ((float)(((int16_t)((msg->Data[3]<<4) | (msg->Data[4]>>4)))-2047)) *0.02198f;  //+-45r/s
//	p->T_fdb = ((float)(((int16_t)(((msg->Data[4]&0x0f)<<8) | (msg->Data[5])))-2047) )*0.000977f;
//	p->T_MOS = msg->Data[6];
//	p->T_Rotor = msg->Data[7];
//	
//	p->dm_angle = p->P_fdb *0.02186f;  //du
	
	p->P_fdb = (float)(((int16_t)((msg->Data[1]<<8) | (msg->Data[2]))) -32767);   //+-32767   
	p->V_fdb = ((float)(((int16_t)((msg->Data[3]<<4) | (msg->Data[4]>>4)))-2047)) *0.02198 ;  //+-45r/s
	p->T_fdb = ((float)(((int16_t)(((msg->Data[4]&0x0f)<<8) | (msg->Data[5])))-2047) )*0.000977;
	
	p->dm_angle = p->P_fdb *0.02186;  //du

}
//dm电机位置发送
void dm_Position_Send(Encoder_t *p,int16_t CAN_ID)
{
	CanTxMsg dm_tx;
	dm_tx.StdId = 0x100 + CAN_ID;
	dm_tx.IDE = CAN_Id_Standard;
	dm_tx.RTR = CAN_RTR_Data;
	dm_tx.DLC = 0x08;
	
	u8 *pos,*vel;
	pos=(uint8_t*)(&p->P_sed);
	vel=(uint8_t*)(&p->V_sed);
	
	dm_tx.Data[0] = *pos;
	dm_tx.Data[1] = *(pos+1);
	dm_tx.Data[2] = *(pos+2);
	dm_tx.Data[3] = *(pos+3);
	
	dm_tx.Data[4] = *vel;
	dm_tx.Data[5] = *(vel+1);
	dm_tx.Data[6] = *(vel+2);
	dm_tx.Data[7] = *(vel+3);
	
	while((CAN1->TSR&CAN_TSR_TME)==0);
	CAN_TransmitStatus(CAN1,CAN_Transmit(CAN1,&dm_tx));
}
//dm电机使能
void dm_Enable(int16_t CAN_ID)
{
	CanTxMsg Motor_DaMiao_Init_CanTxMsg;
	
	Motor_DaMiao_Init_CanTxMsg.StdId = CAN_ID;			//这里的can_id是已经由 偏转 加id得到的
	Motor_DaMiao_Init_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_DaMiao_Init_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_DaMiao_Init_CanTxMsg.DLC = 0x08;
		
	Motor_DaMiao_Init_CanTxMsg.Data[0] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[1] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[2] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[3] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[4] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[5] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[6] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[7] = 0xFC;
	
	while((CAN1->TSR&CAN_TSR_TME)==0);

	CAN_TransmitStatus(CAN2,CAN_Transmit(CAN1,&Motor_DaMiao_Init_CanTxMsg));
}
//dm电机失能
void dm_Disable(int16_t CAN_ID)
{
	
	CanTxMsg Motor_DaMiao_Init_CanTxMsg;
	
	Motor_DaMiao_Init_CanTxMsg.StdId = CAN_ID;
	Motor_DaMiao_Init_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_DaMiao_Init_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_DaMiao_Init_CanTxMsg.DLC = 0x08;
		
	Motor_DaMiao_Init_CanTxMsg.Data[0] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[1] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[2] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[3] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[4] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[5] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[6] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[7] = 0xFD;
	
	while((CAN1->TSR&CAN_TSR_TME)==0);

	CAN_TransmitStatus(CAN2,CAN_Transmit(CAN1,&Motor_DaMiao_Init_CanTxMsg));
}

//dm错误清除
void DaMiao_Exception_Clear(int16_t CAN_ID)
{		
	CanTxMsg Motor_DaMiao_Init_CanTxMsg;
	
	Motor_DaMiao_Init_CanTxMsg.StdId = CAN_ID;
	Motor_DaMiao_Init_CanTxMsg.IDE = CAN_Id_Standard;
	Motor_DaMiao_Init_CanTxMsg.RTR = CAN_RTR_Data;
	Motor_DaMiao_Init_CanTxMsg.DLC = 0x08;
	
	Motor_DaMiao_Init_CanTxMsg.Data[0] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[1] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[2] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[3] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[4] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[5] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[6] = 0xFF;
	Motor_DaMiao_Init_CanTxMsg.Data[7] = 0xFB;
	
	CAN_TransmitStatus(CAN2,CAN_Transmit(CAN1,&Motor_DaMiao_Init_CanTxMsg));
}
