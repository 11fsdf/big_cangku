#include "public.h"


void Can1_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_CAN1,ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef 		gpio_A;
	CAN_InitTypeDef 		can1;
	CAN_FilterInitTypeDef 	filter1;
	NVIC_InitTypeDef 		nvic;
	
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource11,GPIO_AF_CAN1);//rx
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource12,GPIO_AF_CAN1);//tx
	
	gpio_A.GPIO_Mode=GPIO_Mode_AF;
	gpio_A.GPIO_Pin=GPIO_Pin_11|GPIO_Pin_12;
	gpio_A.GPIO_OType=GPIO_OType_PP;
	gpio_A.GPIO_PuPd=GPIO_PuPd_UP;
	gpio_A.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&gpio_A);
	
	nvic.NVIC_IRQChannel=CAN1_RX0_IRQn;
	nvic.NVIC_IRQChannelCmd=ENABLE;
	nvic.NVIC_IRQChannelPreemptionPriority=0;
	nvic.NVIC_IRQChannelSubPriority=0;
	NVIC_Init(&nvic);

	CAN_DeInit(CAN1);
	CAN_StructInit(&can1);
	
	can1.CAN_ABOM=ENABLE;
	can1.CAN_AWUM=DISABLE;
	can1.CAN_NART=ENABLE;
	can1.CAN_RFLM=DISABLE;
	can1.CAN_TTCM=DISABLE;
	can1.CAN_TXFP=DISABLE;
	can1.CAN_BS1=CAN_BS1_9tq;
	can1.CAN_BS2=CAN_BS2_4tq;
	can1.CAN_SJW=CAN_SJW_1tq;
	can1.CAN_Mode=CAN_Mode_Normal;
	can1.CAN_Prescaler=3;//波特率：42/(1+9+4)/3=1Mbps
	CAN_Init(CAN1,&can1);
	
	
	filter1.CAN_FilterNumber=14;
	filter1.CAN_FilterIdHigh=0x0000;
	filter1.CAN_FilterIdLow=0x0000;
	filter1.CAN_FilterMaskIdHigh=0x0000;
	filter1.CAN_FilterMaskIdLow=0x0000;
	filter1.CAN_FilterActivation=ENABLE;
	filter1.CAN_FilterMode=CAN_FilterMode_IdMask;
	filter1.CAN_FilterScale=CAN_FilterScale_32bit;
	filter1.CAN_FilterFIFOAssignment=CAN_Filter_FIFO0;
	CAN_FilterInit(&filter1);
	CAN_ITConfig(CAN1,CAN_IT_FMP0,ENABLE);
	
}

void Can2_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_CAN2,ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef 		gpio_B;
	CAN_InitTypeDef 		can2;
	CAN_FilterInitTypeDef 	filter1;
	NVIC_InitTypeDef 		nvic;
	
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource12,GPIO_AF_CAN1);//rx
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource13,GPIO_AF_CAN1);//tx
	
	gpio_B.GPIO_Mode=GPIO_Mode_AF;
	gpio_B.GPIO_Pin=GPIO_Pin_12|GPIO_Pin_13;
	gpio_B.GPIO_OType=GPIO_OType_PP;
	gpio_B.GPIO_PuPd=GPIO_PuPd_UP;
	gpio_B.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&gpio_B);
	
	nvic.NVIC_IRQChannel=CAN2_RX0_IRQn;
	nvic.NVIC_IRQChannelCmd=ENABLE;
	nvic.NVIC_IRQChannelPreemptionPriority=0;
	nvic.NVIC_IRQChannelSubPriority=0;
	NVIC_Init(&nvic);

	CAN_DeInit(CAN2);
	CAN_StructInit(&can2);
	
	can2.CAN_ABOM=ENABLE;
	can2.CAN_AWUM=DISABLE;
	can2.CAN_NART=ENABLE;
	can2.CAN_RFLM=DISABLE;
	can2.CAN_TTCM=DISABLE;
	can2.CAN_TXFP=DISABLE;
	can2.CAN_BS1=CAN_BS1_9tq;
	can2.CAN_BS2=CAN_BS2_4tq;
	can2.CAN_SJW=CAN_SJW_1tq;
	can2.CAN_Mode=CAN_Mode_Normal;
	can2.CAN_Prescaler=3;//波特率：42/(1+9+4)/3=1Mbps
	CAN_Init(CAN2,&can2);
	
	
	filter1.CAN_FilterNumber=0;
	filter1.CAN_FilterIdHigh=0x0000;
	filter1.CAN_FilterIdLow=0x0000;
	filter1.CAN_FilterMaskIdHigh=0x0000;
	filter1.CAN_FilterMaskIdLow=0x0000;
	filter1.CAN_FilterActivation=ENABLE;
	filter1.CAN_FilterMode=CAN_FilterMode_IdMask;
	filter1.CAN_FilterScale=CAN_FilterScale_32bit;
	filter1.CAN_FilterFIFOAssignment=CAN_Filter_FIFO0;
	CAN_FilterInit(&filter1);
	CAN_ITConfig(CAN2,CAN_IT_FMP0,ENABLE);
	
}

void CAN1_RX0_IRQHandler(void) 
{
	CanRxMsg rx_message;
	if(CAN_GetITStatus(CAN1,CAN_IT_FMP0)!=RESET)
	{
		CAN_ClearITPendingBit(CAN1,CAN_IT_FF0);
 		CAN_ClearFlag(CAN1,CAN_FLAG_FF0);
		CAN_Receive(CAN1,CAN_FIFO0,&rx_message);
		
		//cra接收
		//CRA_R170_90_Information_Receive(&rx_message,&cra);
		//dm接收
		dm_CanBus(&rx_message);
		//可能加一个roll6020
	}
	
}

void CAN2_RX0_IRQHandler(void) 
{
	CanRxMsg rx_message;
	if(CAN_GetITStatus(CAN2,CAN_IT_FMP0)!=RESET)
	{
		CAN_ClearITPendingBit(CAN2,CAN_IT_FF0);
		CAN_ClearFlag(CAN2,CAN_FLAG_FF0);
		CAN_Receive(CAN2,CAN_FIFO0,&rx_message);
		
		if(rx_message.StdId == 1)
		CRA_R170_90_Information_Receive(&rx_message,&cra);
		else M3508_ReceiveData(&rx_message);
//		dm_CanBus(&rx_message);
	}
	
}
