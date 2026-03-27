#include "stm32f4xx.h"                  // Device header

void Erelay_Init(void)
{
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE);
	
	GPIO_InitTypeDef gpio;
	
	gpio.GPIO_Mode=GPIO_Mode_OUT;
	gpio.GPIO_OType=GPIO_OType_PP;
	gpio.GPIO_Pin=GPIO_Pin_8;
	gpio.GPIO_PuPd=GPIO_PuPd_UP;
	gpio.GPIO_Speed=GPIO_High_Speed ;
	GPIO_Init(GPIOC,&gpio);
	
}

void Control_edelay(uint16_t num)
{
	static int8_t flag = 0,flag_last = 0,flag_set = 0;
	if(num > 500)
	{
		flag = 1;
	}
	else 
	{
		flag = 0;
	}
	if(flag - flag_last != 0)
	{
		
	}
	
	flag_last = flag;
	GPIO_WriteBit(GPIOC, GPIO_Pin_8, Bit_RESET);
}
//1
//3
//2
