#ifndef __CANN_H__
#define __CANN_H__

void Can1_Init(void);
void Can2_Init(void);








//void CAN1_SendMessage(Encoder_t *p,int16_t ID);
#endif

//void CAN1_SendMessage(Encoder_t *p,int16_t ID)
//{
//	CanTxMsg tx_message;
//	//tx_message.ExtId=0x00;
//	tx_message.StdId=0x1ff;
//	tx_message.DLC=0x08;
//	tx_message.IDE=CAN_Id_Standard;
//	tx_message.RTR=CAN_RTR_Data;
//	tx_message.Data[0]=(int8_t)p->P_ref>>8;
//	tx_message.Data[1]=(int8_t)p->P_ref;
//	tx_message.Data[2]=(int8_t)p->V_ref>>4;
//	tx_message.Data[3]=(int8_t)((p->V_ref&0x000f)<<4);
//	tx_message.Data[4]=(int8_t)
//	tx_message.Data[5]=(int8_t)
//	tx_message.Data[6]=(int8_t)
//	tx_message.Data[7]=(int8_t)
//	CAN_Transmit(CAN1,&tx_message);
//}
