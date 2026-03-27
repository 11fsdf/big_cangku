#ifndef __DMJ4310_H__
#define __DMJ4310_H__

#include "public.h"

void dm_CanBus(CanRxMsg *msg);
void dm4310DataReceive(Encoder_t *p,CanRxMsg *msg);
void dm_Position_Send(Encoder_t *p,int16_t CAN_ID);

void dm_Enable(int16_t CAN_ID);
void dm_Disable(int16_t CAN_ID);
void DaMiao_Exception_Clear(int16_t CAN_ID);

#endif

