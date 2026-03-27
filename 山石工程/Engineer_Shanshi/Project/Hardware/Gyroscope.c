#include "stm32f4xx.h"                  // Device header
#include "gyroscope.h"
#include "string.h"

float pitch_Angle, Yaw_Angle_Get, roll_Angle; 
float pitch_Gyro, yaw_Gyro, roll_Gyro;
float x_Acc, y_Acc, z_Acc;
int btl_USART2=921600;//230400,460800若干涉，可以改
int btl_USART3=921600/*115200*/;
//int btl_USART2=115200;
int btl_UART5 =115200;
int CNT[3];


void Gyroscope_Init(void)
{
	
}

//USART 3
CH100DATA_t CH100DATA;

float pitch_Angle,pitch_Gyro;
uint8_t ch100_Rx_Buffer[CH100_RX_BUFF_SIZE];
__align(4) id0x91_t dat; //结构体4对齐
__align(4) id0x91_t dat_last; //结构体4对齐



void CH100_USART_Config(void)
{
	USART_InitTypeDef USART_InitStructure;
  GPIO_InitTypeDef GPIO_InitStructure;
	DMA_InitTypeDef  DMA_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;

  RCC_AHB1PeriphClockCmd(USART_CH100_TX_GPIO_CLK | USART_CH100_RX_GPIO_CLK, ENABLE);//GPIOC6 7
  USART_CH100_CLK_INIT(USART_CH100_CLK, ENABLE);

  RCC_AHB1PeriphClockCmd(USART_CH100_DMAx_CLK, ENABLE);

  GPIO_PinAFConfig(USART_CH100_TX_GPIO_PORT, USART_CH100_TX_SOURCE, USART_CH100_TX_AF);
  GPIO_PinAFConfig(USART_CH100_RX_GPIO_PORT, USART_CH100_RX_SOURCE, USART_CH100_RX_AF);
  
  /* Configure USART Tx and Rx as alternate function push-pull */
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
  
	GPIO_InitStructure.GPIO_Pin = USART_CH100_TX_PIN;
  GPIO_Init(USART_CH100_TX_GPIO_PORT, &GPIO_InitStructure);
  
  GPIO_InitStructure.GPIO_Pin = USART_CH100_RX_PIN;
  GPIO_Init(USART_CH100_RX_GPIO_PORT, &GPIO_InitStructure);
 
 
	NVIC_InitStructure.NVIC_IRQChannel = USART_CH100_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority =1;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;

	NVIC_Init(&NVIC_InitStructure);

  /* Enable the USART OverSampling by 8 */
  USART_InitStructure.USART_BaudRate = btl_USART3;
  USART_InitStructure.USART_WordLength = USART_WordLength_8b;
  USART_InitStructure.USART_StopBits = USART_StopBits_1;
  /* When using Parity the word length must be configured to 9 bits */
  USART_InitStructure.USART_Parity = USART_Parity_No;
  USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
  USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
  USART_Init(USART_CH100, &USART_InitStructure);

	/*ê1?ü???D???D??*/
   USART_ITConfig(USART_CH100,USART_IT_IDLE,ENABLE);
	 USART_ClearFlag(USART_CH100,USART_FLAG_TC|USART_FLAG_IDLE);
  /* Configure DMA controller to manage USART TX and RX DMA request ----------*/ 

  DMA_InitStructure.DMA_BufferSize = CH100_RX_BUFF_SIZE ;
  DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable ;
  DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_1QuarterFull ;
  DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single ;
  DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
  DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
  DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;
  DMA_InitStructure.DMA_PeripheralBaseAddr =(uint32_t) (&(USART_CH100->DR));
  DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;
  DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
  DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
  DMA_InitStructure.DMA_Priority = DMA_Priority_High;
  /* Configure RX DMA */
  DMA_InitStructure.DMA_Channel = USART_CH100_RX_DMA_CHANNEL ;
  DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralToMemory ;
  DMA_InitStructure.DMA_Memory0BaseAddr =(uint32_t)ch100_Rx_Buffer ; 
  DMA_Init(USART_CH100_RX_DMA_STREAM,&DMA_InitStructure);
   /* Enable DMA USART RX Stream */
  DMA_Cmd(USART_CH100_RX_DMA_STREAM,ENABLE);
  /* Enable USART DMA RX Requsts */
  USART_DMACmd(USART_CH100, USART_DMAReq_Rx, ENABLE);
  /* Enable USART */
  USART_Cmd(USART_CH100, ENABLE);
}


void CH100_getDATA(void)
{
	volatile static float Last_yaw_temp, Yaw_temp,Pitch_temp,Last_pitch_temp;
	volatile static int Yaw_count,Pitch_count;
	
	CH100DATA.pitch_Angle =-dat.eul[0]-90;
	
	Last_yaw_temp = Yaw_temp;
	Yaw_temp = dat.eul[2];
	
//	Last_pitch_temp = Pitch_temp;
//	Pitch_temp = dat.eul[0];
	
	if(Yaw_temp-Last_yaw_temp>=324)  
	{
		Yaw_count--;
	}
	else if (Yaw_temp-Last_yaw_temp<=-324)
	{
		Yaw_count++;
	}
	CH100DATA.yaw_Angle_Get = -(Yaw_temp + Yaw_count*360); 
	
//	if(Pitch_temp-Last_pitch_temp>=330)  
//	{
//		Pitch_count--;
//	}
//	else if (Pitch_temp-Last_pitch_temp<=-330)
//	{
//		Pitch_count++;
//	}
//	pitch_Angle =-(Pitch_temp +Pitch_count*360); 
	
	CH100DATA.roll_Angle =dat.eul[1];
	CH100DATA.pitch_Gyro =-dat.gyr[0] * 0.1f;
	CH100DATA.yaw_Gyro =dat.gyr[2] * 0.1f;
	CH100DATA.roll_Gyro =dat.gyr[1] * 0.1f;

	CH100DATA.x_Acc =dat.acc[0];
	CH100DATA.y_Acc =dat.acc[2];
	CH100DATA.z_Acc =dat.acc[1];
	
	Yaw_Angle_Get=CH100DATA.yaw_Angle_Get;
	
	pitch_Gyro = -CH100DATA.pitch_Gyro;
	pitch_Angle = CH100DATA.pitch_Angle;
	
}


void USART_CH100_IRQHandler(void)
{
	if(USART_GetITStatus(USART_CH100,USART_IT_IDLE)!=RESET)
	{
	  USART_ReceiveData(USART_CH100);
		USART_ClearITPendingBit(USART_CH100,USART_IT_IDLE);
	  DMA_Cmd(USART_CH100_RX_DMA_STREAM,DISABLE);
	  USART_DMACmd(USART_CH100,USART_DMAReq_Rx,DISABLE);

	  memcpy(&dat, &ch100_Rx_Buffer[6], sizeof(id0x91_t));
		if(dat.tag != 0x91)
		{
			dat = dat_last;
		}
		dat_last = dat;
//		#if Board_ID==0//0号板上的陀螺仪数据处理，非0号板不编译以下文件。
					CH100_getDATA();//陀螺仪数据处理
			//Gimbal_Yaw_Fdb_Set(&Gimbal,CH100DATA.yaw_Angle_Get,CH100DATA.yaw_Gyro);//云台yaw轴反馈赋值
			//Gimbal_Pitch_Fdb_Set(&Gimbal,CH100DATA.pitch_Angle,CH100DATA.pitch_Gyro);//云台pitch轴反馈赋值
//			#endif
	  USART_DMACmd(USART_CH100,USART_DMAReq_Rx,ENABLE);
	  DMA_Cmd(USART_CH100_RX_DMA_STREAM,ENABLE);
		CNT[0]++;
	}
}






