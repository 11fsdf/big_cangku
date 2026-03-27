#include "public.h"

//3508数据接收
void M3508_ReceiveData(CanRxMsg *p)
{
	u32 ID = p->StdId;
	if(ID == 0x201)
	{
		M3508_TransData(p,&m3508_1);
	}
	if(ID == 0x202)
	{
		M3508_TransData(p,&m3508_2);
	}
	if(ID == 0x203)
	{
		M3508_TransData(p,&m3508_3);
	}
	if(ID == 0x204)
	{
		M3508_TransData(p,&m3508_4);
	}
}
//3508数据转化
void M3508_TransData(CanRxMsg *msg,Encoder_t *q)
{
	q->angle = (int16_t)(msg->Data[0]<<8)|msg->Data[1]; //
	q->speed = (int16_t)(msg->Data[2]<<8)|msg->Data[3]; //
	q->current = (int16_t)(msg->Data[4]<<8)|msg->Data[5];
	q->temperature = (int16_t)msg->Data[6];
	
	q->angle_last = q->angle_read;
	q->angle_read = q->angle / 22.75f;
	q->angle_diff = q->angle_read - q->angle_last;
	
	
	if(q->angle_diff >  180)q->round--;
	if(q->angle_diff < -180)q->round++;
	
	q->angle_cnt = q->angle_read + 360*q->round + q->off_set;//angle_cnt是多圈角度
}
//3508数据发送
void M3508_SendData(int16_t motor1,int16_t motor2,int16_t motor3,int16_t motor4)
{
	CanTxMsg tx_message;
	//tx_message.ExtId=0x00;
	tx_message.StdId=0x200;
	tx_message.DLC=0x08;
	tx_message.IDE=CAN_Id_Standard;
	tx_message.RTR=CAN_RTR_Data;
	tx_message.Data[0]=(int8_t)(motor1>>8);
	tx_message.Data[1]=(int8_t)motor1;
	tx_message.Data[2]=(int8_t)(motor2>>8);
	tx_message.Data[3]=(int8_t)motor2;
	tx_message.Data[4]=(int8_t)(motor3>>8);
	tx_message.Data[5]=(int8_t)motor3;
	tx_message.Data[6]=(int8_t)(motor4>>8);
	tx_message.Data[7]=(int8_t)motor4;
	CAN_Transmit(CAN2,&tx_message);
	
}

//夹爪M3508
void M3508_Craw_SendData(int16_t motor1)
{
	CanTxMsg tx_message;
	//tx_message.ExtId=0x00;
	tx_message.StdId=0x1FF;
	tx_message.DLC=0x08;
	tx_message.IDE=CAN_Id_Standard;
	tx_message.RTR=CAN_RTR_Data;
	tx_message.Data[0]=(int8_t)(motor1>>8);
	tx_message.Data[1]=(int8_t)motor1;
	tx_message.Data[2]=0;
	tx_message.Data[3]=0;
	tx_message.Data[4]=0;
	tx_message.Data[5]=0;
	tx_message.Data[6]=(int8_t)(motor1>>8);
	tx_message.Data[7]=(int8_t)motor1;
	CAN_Transmit(CAN1,&tx_message);
	
}
//3508跑动
void M3508_Run(uint8_t mode)
{
	if(mode == 1)//全向轮
	{
		m3508_1_v.Target =  -RC_CtrlData.rc.ch1*5 + RC_CtrlData.rc.ch0*0 + RC_CtrlData.rc.ch0*3;
		m3508_2_v.Target = 	 RC_CtrlData.rc.ch1*5 + RC_CtrlData.rc.ch0*0 + RC_CtrlData.rc.ch0*3;
		m3508_3_v.Target =   RC_CtrlData.rc.ch1*5 - RC_CtrlData.rc.ch0*0 + RC_CtrlData.rc.ch0*3;
		m3508_4_v.Target =  -RC_CtrlData.rc.ch1*5 - RC_CtrlData.rc.ch0*0 + RC_CtrlData.rc.ch0*3;
	}
	if(mode == 3)//陀螺仪
	{
		m3508_1_v.Target =  -RC_CtrlData.rc.ch1*5 + RC_CtrlData.rc.ch0*3 + RC_CtrlData.rc.ch4*3;
		m3508_2_v.Target = 	 RC_CtrlData.rc.ch1*5 + RC_CtrlData.rc.ch0*3 + RC_CtrlData.rc.ch4*3;
		m3508_3_v.Target =   RC_CtrlData.rc.ch1*5 - RC_CtrlData.rc.ch0*3 + RC_CtrlData.rc.ch4*3;
		m3508_4_v.Target =  -RC_CtrlData.rc.ch1*5 - RC_CtrlData.rc.ch0*3 + RC_CtrlData.rc.ch4*3;
	}
	if(mode == 2)//McNamara
	{
		m3508_1_v.Target =  -RC_CtrlData.rc.ch1*5 + RC_CtrlData.rc.ch0*3 + RC_CtrlData.rc.ch2*0;
		m3508_2_v.Target = 	 RC_CtrlData.rc.ch1*5 + RC_CtrlData.rc.ch0*3 + RC_CtrlData.rc.ch2*0;
		m3508_3_v.Target =   RC_CtrlData.rc.ch1*5 - RC_CtrlData.rc.ch0*3 + RC_CtrlData.rc.ch2*0;
		m3508_4_v.Target =  -RC_CtrlData.rc.ch1*5 - RC_CtrlData.rc.ch0*3 + RC_CtrlData.rc.ch2*0;
	}
	PID_calc_speedloop(&m3508_1_v,&m3508_1);
		PID_calc_speedloop(&m3508_2_v,&m3508_2);
			PID_calc_speedloop(&m3508_3_v,&m3508_3);
				PID_calc_speedloop(&m3508_4_v,&m3508_4);
}

//GM6020转动
void GM6020_Roll(float angle)
{
	gm6020_1_p.Target = angle;
	PID_calc_locateloop(&gm6020_1_p,&gm6020_1);
	gm6020_1_v.Target = gm6020_1_p.Out;
	PID_calc_speedloop(&gm6020_1_v,&gm6020_1);
}

//GM6020消息发送
void GM6020_SendData(int16_t motor1)
{
	CanTxMsg tx_message;
	//tx_message.ExtId=0x00;
	tx_message.StdId=0x2FF;
	tx_message.DLC=0x06;
	tx_message.IDE=CAN_Id_Standard;
	tx_message.RTR=CAN_RTR_Data;
//	tx_message.Data[0]=(int8_t)(motor1>>8);
//	tx_message.Data[1]=(int8_t)motor1;
//	tx_message.Data[2]=(int8_t)(motor1>>8);
//	tx_message.Data[3]=(int8_t)motor1;
	tx_message.Data[4]=(int8_t)(motor1>>8);
	tx_message.Data[5]=(int8_t)motor1;
	CAN_Transmit(CAN1,&tx_message);
}


//夹爪M3508转动
void M3508_Roll(float angle)
{
//	M3508_Craw_Angle_PID.Target = angle;
//	PID_calc_locateloop(&M3508_Craw_Angle_PID,&M3508_Craw);
//	M3508_Craw_Speed_PID.Target = M3508_Craw_Speed_PID.Out;
    M3508_Craw_Speed_PID.Target = angle;
	PID_calc_speedloop(&M3508_Craw_Speed_PID,&M3508_Craw);
}



