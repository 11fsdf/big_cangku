#ifndef __USART_H__
#define __USART_H__

#define RC_CH_VALUE_MIN   	((uint16_t)364 ) 
#define RC_CH_VALUE_OFFSET 	((uint16_t)1024) 
#define RC_CH_VALUE_MAX 	((uint16_t)1684) 

#define RC_SW_UP 	((uint16_t)1) 
#define RC_SW_MID 	((uint16_t)3) 
#define RC_SW_DOWN 	((uint16_t)2) 

#define  RC_FRAME_LENGTH                          18u

typedef  struct //////////????
{ 
 struct 
 { 
 int16_t ch0; 
 int16_t ch1; 
 int16_t ch2; 
 int16_t ch3; 
 int16_t ch4;
 uint8_t s1; 
 uint8_t s2; 
 }rc; 			//½öÒ£¿ØÆ÷ 
 struct 
 { 
 int16_t x; 
 int16_t y; 
 int16_t z; 
 uint8_t press_l; 
 uint8_t press_r; 
 }mouse; 
 
 struct 
 { 
 uint16_t v; 
 }key; 
}RC_Ctl_t; 


void Usart1_Init(u32 baud_rate);
void USART3_Init(uint32_t baud_rate);
void Serial_SendByte(uint8_t Data);
void Serial_SendArray(uint8_t *Array,uint16_t Length);
u8 Serial_GetRxFlag(void);
u8 Serial_GetRxData(void);




#define  BSP_USART1_DMA_RX_BUF_LEN                64u                   
#define  BSP_USART1_RX_BUF_SIZE_IN_FRAMES         (BSP_USART1_RX_BUF_SIZE / RC_FRAME_LENGTH)

#endif

