#ifndef __GYROSCOPE_H__
#define __GYROSCOPE_H__

#include "stm32f4xx.h" 

#define CH100_RX_BUFF_SIZE 100

__packed typedef struct
{
	uint8_t tag; //数据包标签0x91
	uint8_t id; 
	uint8_t rev[2];//保留
	float prs; //气压
	uint32_t ts; //时间戳信息，从系统开机开始累加，每毫秒增加1
	float acc[3]; 
	float gyr[3]; 
	float mag[3]; 
	float eul[3]; //节点欧拉角
	float quat[4];//节点四元数集合
}id0x91_t;

extern float pitch_Angle, Yaw_Angle_Get, roll_Angle; 
extern float pitch_Gyro, yaw_Gyro, roll_Gyro;
extern float x_Acc, y_Acc, z_Acc;

extern __align(4) id0x91_t dat; //结构体4对齐

extern __align(4) id0x91_t dat_last; //结构体4对齐


typedef struct 
{
	float pitch_Angle_bias;//初始pitch角度值
	
	float pitch_Angle;
	float yaw_Angle_Get;
	float roll_Angle;
	float pitch_Gyro;
	float yaw_Gyro;
	float roll_Gyro;
	float x_Acc;
	float y_Acc;
	float z_Acc;
}CH100DATA_t;





//usart3陀螺仪
/* Definition for USART_CH100 resources ******************************************/
  #define USART_CH100                           USART3
  #define USART_CH100_CLK                       RCC_APB1Periph_USART3
  #define USART_CH100_CLK_INIT                  RCC_APB1PeriphClockCmd
  #define USART_CH100_IRQn                      USART3_IRQn
  #define USART_CH100_IRQHandler                USART3_IRQHandler

  #define USART_CH100_TX_PIN                    GPIO_Pin_10
  #define USART_CH100_TX_GPIO_PORT              GPIOB
  #define USART_CH100_TX_GPIO_CLK               RCC_AHB1Periph_GPIOB
  #define USART_CH100_TX_SOURCE                 GPIO_PinSource10
  #define USART_CH100_TX_AF                     GPIO_AF_USART3

  #define USART_CH100_RX_PIN                    GPIO_Pin_11
  #define USART_CH100_RX_GPIO_PORT              GPIOB                   
  #define USART_CH100_RX_GPIO_CLK               RCC_AHB1Periph_GPIOB
  #define USART_CH100_RX_SOURCE                 GPIO_PinSource11
  #define USART_CH100_RX_AF                     GPIO_AF_USART3

  /* Definition for DMAx resources ********************************************/
  #define USART_CH100_DR_ADDRESS                ((uint32_t)USART3 + 0x04) 

  #define USART_CH100_DMA                       DMA1
  #define USART_CH100_DMAx_CLK                  RCC_AHB1Periph_DMA1
     
  #define USART_CH100_TX_DMA_CHANNEL            DMA_Channel_4  //usart3_tx
  #define USART_CH100_TX_DMA_STREAM             DMA1_Stream3
  #define USART_CH100_TX_DMA_FLAG_FEIF          DMA_FLAG_FEIF3
  #define USART_CH100_TX_DMA_FLAG_DMEIF         DMA_FLAG_DMEIF3
  #define USART_CH100_TX_DMA_FLAG_TEIF          DMA_FLAG_TEIF3
  #define USART_CH100_TX_DMA_FLAG_HTIF          DMA_FLAG_HTIF3
  #define USART_CH100_TX_DMA_FLAG_TCIF          DMA_FLAG_TCIF3
              
  #define USART_CH100_RX_DMA_CHANNEL            DMA_Channel_4		//usart3_rx
  #define USART_CH100_RX_DMA_STREAM             DMA1_Stream1
  #define USART_CH100_RX_DMA_FLAG_FEIF          DMA_FLAG_FEIF1
  #define USART_CH100_RX_DMA_FLAG_DMEIF         DMA_FLAG_DMEIF1
  #define USART_CH100_RX_DMA_FLAG_TEIF          DMA_FLAG_TEIF1
  #define USART_CH100_RX_DMA_FLAG_HTIF          DMA_FLAG_HTIF1
  #define USART_CH100_RX_DMA_FLAG_TCIF          DMA_FLAG_TCIF1





extern void CH100_USART_Config(void);
extern void CH100_getDATA(void);

extern CH100DATA_t CH100DATA;


#endif
