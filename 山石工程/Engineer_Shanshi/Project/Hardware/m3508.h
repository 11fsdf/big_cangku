#ifndef __M3508_H__
#define __M3508_H__
#include "encoder.h"
#include "pid.h"

void M3508_ReceiveData(CanRxMsg *p);
void M3508_SendData(int16_t motor1,int16_t motor2,int16_t motor3,int16_t motor4);
void M3508_TransData(CanRxMsg *msg,Encoder_t *q);
void M3508_Run(uint8_t mode);
void GM6020_Roll(float angle);
void GM6020_SendData(int16_t motor1);

void M3508_Roll(float angle);//夹爪3508转动
void M3508_Craw_SendData(int16_t motor1);//夹爪3508消息发送

    

#endif

