#include "public.h"



void TimeN_Init(uint32_t arr,uint32_t psc)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	TIM_InternalClockConfig(TIM2);
	
	TIM_TimeBaseInitTypeDef tim2;
	NVIC_InitTypeDef nvic;
	
	tim2.TIM_ClockDivision=0;
	tim2.TIM_CounterMode=TIM_CounterMode_Up;
	tim2.TIM_Period=arr;
	tim2.TIM_Prescaler=psc;
	tim2.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM2, &tim2);
	
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);
	
	nvic.NVIC_IRQChannel=TIM2_IRQn;
	nvic.NVIC_IRQChannelCmd=ENABLE;
	nvic.NVIC_IRQChannelPreemptionPriority=0;
	nvic.NVIC_IRQChannelSubPriority=0;
	NVIC_Init(&nvic);
	
	TIM_Cmd(TIM2,ENABLE);
}

extern Encoder_t dm_4310_1;

void TIM2_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM2,TIM_IT_Update)!=RESET)
	{
		
		Control_Task();
		
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
	}
}



