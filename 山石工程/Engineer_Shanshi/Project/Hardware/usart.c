#include "public.h"

//这个send是把数字由程序发送到串口显示器上
//receive是把串口显示器上发的接收到程序上




static uint8_t _USART1_DMA_RX_BUF[2][BSP_USART1_DMA_RX_BUF_LEN];
unsigned char sbus_rx_buffer[2][RC_FRAME_LENGTH];

void Usart1_Init(u32 baud_rate)
{
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2, ENABLE);
	
	GPIO_InitTypeDef 	gpio;
	USART_InitTypeDef 	usart1;
	NVIC_InitTypeDef    nvic;
	DMA_InitTypeDef 	dma;
	
//	GPIO_PinAFConfig(GPIOB, GPIO_PinSource6, GPIO_AF_USART1);//2---tx
	GPIO_PinAFConfig(GPIOB, GPIO_PinSource7, GPIO_AF_USART1);//3---rx
	
	gpio.GPIO_Mode= GPIO_Mode_AF;
	gpio.GPIO_OType=GPIO_OType_PP;
	gpio.GPIO_Pin=GPIO_Pin_7;
	gpio.GPIO_PuPd=GPIO_PuPd_UP;
	gpio.GPIO_Speed=GPIO_Speed_2MHz;
	GPIO_Init(GPIOB, &gpio);
	
	USART_DeInit(USART1);
    USART_StructInit(&usart1);
	usart1.USART_BaudRate=baud_rate;									//设置波特率100 000
	usart1.USART_HardwareFlowControl=USART_HardwareFlowControl_None;
	usart1.USART_Mode=USART_Mode_Rx;									//收发模式
	usart1.USART_Parity=USART_Parity_Even;								//有无奇偶校验位
	usart1.USART_StopBits=USART_StopBits_1;								//停止位长度
	usart1.USART_WordLength=USART_WordLength_8b;						//字长8位的数据					
	USART_Init(USART1,&usart1);
	
	
	USART_DMACmd(USART1, USART_DMAReq_Rx, ENABLE);
    
	DMA_DeInit(DMA2_Stream2);
    DMA_StructInit(&dma);
    dma.DMA_Channel = DMA_Channel_4;
    dma.DMA_PeripheralBaseAddr = (uint32_t)(&USART1->DR);
    dma.DMA_Memory0BaseAddr = (uint32_t)&_USART1_DMA_RX_BUF[0][0];
    dma.DMA_DIR = DMA_DIR_PeripheralToMemory;
    dma.DMA_BufferSize = sizeof(_USART1_DMA_RX_BUF)/2;
    dma.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    dma.DMA_MemoryInc = DMA_MemoryInc_Enable;
    dma.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
    dma.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
    dma.DMA_Mode = DMA_Mode_Circular;
    dma.DMA_Priority = DMA_Priority_Medium;
    dma.DMA_FIFOMode = DMA_FIFOMode_Disable;
    dma.DMA_FIFOThreshold = DMA_FIFOThreshold_1QuarterFull;
    dma.DMA_MemoryBurst = DMA_MemoryBurst_Single;
    dma.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;
    DMA_Init(DMA2_Stream2, &dma);
    
    DMA_DoubleBufferModeConfig(DMA2_Stream2, (uint32_t)&_USART1_DMA_RX_BUF[1][0], DMA_Memory_0);   //first used memory configuration
    DMA_DoubleBufferModeCmd(DMA2_Stream2, ENABLE);
    DMA_Cmd(DMA2_Stream2, ENABLE);
    
	
	nvic.NVIC_IRQChannel=USART1_IRQn;			//////////DMA1_Stream5_IRQn;
	nvic.NVIC_IRQChannelCmd=ENABLE;
	nvic.NVIC_IRQChannelPreemptionPriority=0;
	nvic.NVIC_IRQChannelSubPriority=0;
	NVIC_Init(&nvic);
	
	USART_ITConfig(USART1,USART_IT_IDLE,ENABLE);
	USART_Cmd(USART1,ENABLE);
}

void USART1_IRQHandler(void)
{
	static uint32_t this_time_rx_len = 0;
	if(USART_GetITStatus(USART1,USART_IT_IDLE)!=RESET)
	{
		(void)USART1->SR;
		(void)USART1->DR;
			
			if(DMA_GetCurrentMemoryTarget(DMA2_Stream2) == 0)
			{
				DMA_Cmd(DMA2_Stream2, DISABLE);
				DMA_ClearFlag(DMA2_Stream2, DMA_FLAG_TCIF2 | DMA_FLAG_HTIF2);	
				this_time_rx_len = BSP_USART1_DMA_RX_BUF_LEN - DMA_GetCurrDataCounter(DMA2_Stream2);
				DMA2_Stream2->NDTR = (uint16_t)BSP_USART1_DMA_RX_BUF_LEN;     //relocate the dma memory pointer to the beginning position
				DMA2_Stream2->CR |= (uint32_t)(DMA_SxCR_CT);                  //enable the current selected memory is Memory 1
				DMA_Cmd(DMA2_Stream2, ENABLE);
			 if(this_time_rx_len == RC_FRAME_LENGTH)
				{
					Remote_Receive(_USART1_DMA_RX_BUF[0]);
				}
			}
			else 
			{
				DMA_Cmd(DMA2_Stream2, DISABLE);
				DMA_ClearFlag(DMA2_Stream2, DMA_FLAG_TCIF2 | DMA_FLAG_HTIF2);
				this_time_rx_len = BSP_USART1_DMA_RX_BUF_LEN - DMA_GetCurrDataCounter(DMA2_Stream2);
				DMA2_Stream2->NDTR = (uint16_t)BSP_USART1_DMA_RX_BUF_LEN;      //relocate the dma memory pointer to the beginning position
				DMA2_Stream2->CR &= ~(uint32_t)(DMA_SxCR_CT);                  //enable the current selected memory is Memory 0
				DMA_Cmd(DMA2_Stream2, ENABLE);
				if(this_time_rx_len == RC_FRAME_LENGTH)
				{
					Remote_Receive(_USART1_DMA_RX_BUF[1]);
				}
			}
	}	
	
}

#define USART3_Data_Receive_Process         do{}while(0);

#define USART3_RX_BUF_LENGTH       50
#define USART3_TX_BUF_LENGTH       100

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

	#define CH100_RX_BUFF_SIZE 50

uint8_t _USART3_DMA_RX_BUF[USART3_RX_BUF_LENGTH];    
static uint8_t USART3_DMA_TX_BUF[USART3_TX_BUF_LENGTH];    

/*-----USART3_TX-----PB10-----*/
/*-----USART3_RX-----PB11-----*/
//void USART3_Init(u32 bound)
//{
//    USART_InitTypeDef usart3;
//    GPIO_InitTypeDef  gpio;
//    NVIC_InitTypeDef  nvic;

//    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
//    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);
//    GPIO_PinAFConfig(GPIOB, GPIO_PinSource10, GPIO_AF_USART3);
//    GPIO_PinAFConfig(GPIOB, GPIO_PinSource11, GPIO_AF_USART3);
//    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA1, ENABLE);

//    gpio.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11;
//    gpio.GPIO_Mode = GPIO_Mode_AF;
//    gpio.GPIO_OType = GPIO_OType_PP;
//    gpio.GPIO_Speed = GPIO_Speed_100MHz;
//    gpio.GPIO_PuPd = GPIO_PuPd_UP;
//    GPIO_Init(GPIOB, &gpio);

//    usart3.USART_BaudRate = bound;          // speed 10byte/ms
//    usart3.USART_WordLength = USART_WordLength_8b;
//    usart3.USART_StopBits = USART_StopBits_1;
//    usart3.USART_Parity = USART_Parity_No;
//    usart3.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
//    usart3.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
//    USART_Init(USART3, &usart3);

//    USART_DMACmd(USART3, USART_DMAReq_Rx, ENABLE);

//    DMA_InitTypeDef dma;
//    DMA_DeInit(DMA1_Stream1);  // USART3_RX uses DMA1 Stream1 Channel4
//    DMA_StructInit(&dma);
//    dma.DMA_Channel = DMA_Channel_4;
//    dma.DMA_PeripheralBaseAddr        = (uint32_t)(&USART3->DR);
//    dma.DMA_Memory0BaseAddr           = (uint32_t)USART3_RX_BUF_LENGTH;
//    dma.DMA_DIR                       = DMA_DIR_PeripheralToMemory;
//    dma.DMA_BufferSize                = USART3_RX_BUF_LENGTH;
//    dma.DMA_PeripheralInc             = DMA_PeripheralInc_Disable;
//    dma.DMA_MemoryInc                 = DMA_MemoryInc_Enable;
//    dma.DMA_PeripheralDataSize        = DMA_PeripheralDataSize_Byte;
//    dma.DMA_MemoryDataSize            = DMA_MemoryDataSize_Byte;
//    dma.DMA_Mode                      = DMA_Mode_Normal;
//    dma.DMA_Priority                  = DMA_Priority_Medium;
//    dma.DMA_FIFOMode                  = DMA_FIFOMode_Disable;
//    dma.DMA_FIFOThreshold             = DMA_FIFOThreshold_1QuarterFull;
//    dma.DMA_MemoryBurst               = DMA_MemoryBurst_Single;
//    dma.DMA_PeripheralBurst           = DMA_PeripheralBurst_Single;
//    DMA_Init(DMA1_Stream1, &dma);
//    DMA_Cmd(DMA1_Stream1, ENABLE);

//    nvic.NVIC_IRQChannel = USART3_IRQn;
//    nvic.NVIC_IRQChannelPreemptionPriority = 3;
//    nvic.NVIC_IRQChannelSubPriority = 1;
//    nvic.NVIC_IRQChannelCmd = ENABLE;
//    NVIC_Init(&nvic);

//    USART_DMACmd(USART3, USART_DMAReq_Tx, ENABLE);

//    DMA_Cmd(DMA1_Stream3, DISABLE);  // USART3_TX uses DMA1 Stream3 Channel4
//    DMA_DeInit(DMA1_Stream3);
//    while(DMA_GetCmdStatus(DMA1_Stream3) != DISABLE) {}
//    dma.DMA_Channel = DMA_Channel_4;
//    dma.DMA_PeripheralBaseAddr    = (uint32_t)(&USART3->DR);
//    dma.DMA_Memory0BaseAddr       = (uint32_t)&USART3_DMA_TX_BUF[0];
//    dma.DMA_DIR                   = DMA_DIR_MemoryToPeripheral;
//    dma.DMA_BufferSize            = 0;
//    dma.DMA_PeripheralInc         = DMA_PeripheralInc_Disable;
//    dma.DMA_MemoryInc             = DMA_MemoryInc_Enable;
//    dma.DMA_PeripheralDataSize    = DMA_PeripheralDataSize_Byte;
//    dma.DMA_MemoryDataSize        = DMA_MemoryDataSize_Byte;
//    dma.DMA_Mode                  = DMA_Mode_Normal;
//    dma.DMA_Priority              = DMA_Priority_Medium;
//    dma.DMA_FIFOMode              = DMA_FIFOMode_Disable;
//    dma.DMA_FIFOThreshold         = DMA_FIFOThreshold_Full;
//    dma.DMA_MemoryBurst           = DMA_MemoryBurst_Single;
//    dma.DMA_PeripheralBurst       = DMA_PeripheralBurst_Single;
//    DMA_Init(DMA1_Stream3, &dma);

//    USART_ITConfig(USART3, USART_IT_IDLE, ENABLE);
//    USART_Cmd(USART3, ENABLE);
//}
void USART3_Init(uint32_t baud_rate)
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
  USART_InitStructure.USART_BaudRate = baud_rate;
  USART_InitStructure.USART_WordLength = USART_WordLength_8b;
  USART_InitStructure.USART_StopBits = USART_StopBits_1;
  /* When using Parity the word length must be configured to 9 bits */
  USART_InitStructure.USART_Parity = USART_Parity_No;
  USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
  USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
  USART_Init(USART_CH100, &USART_InitStructure);
	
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
  DMA_InitStructure.DMA_Memory0BaseAddr =(uint32_t)_USART3_DMA_RX_BUF ; 
  DMA_Init(USART_CH100_RX_DMA_STREAM,&DMA_InitStructure);
   /* Enable DMA USART RX Stream */
  DMA_Cmd(USART_CH100_RX_DMA_STREAM,ENABLE);
  /* Enable USART DMA RX Requsts */
  USART_DMACmd(USART_CH100, USART_DMAReq_Rx, ENABLE);
  /* Enable USART */
  USART_Cmd(USART_CH100, ENABLE);
}

uint8_t Length_Show;
uint8_t Header_Length_Show;
void USART3_IRQHandler(void)
{
    uint8_t length = 0;
    if(USART_GetITStatus(USART3, USART_IT_IDLE) != RESET)    //接收中断
    {
        (void)USART3->SR;
        (void)USART3->DR;
        DMA_Cmd(DMA1_Stream1, DISABLE);
        DMA_ClearFlag(DMA1_Stream1, DMA_FLAG_TCIF1 | DMA_FLAG_HTIF1);
        length = USART3_RX_BUF_LENGTH - DMA_GetCurrDataCounter(DMA1_Stream1);
        
        USART3_Data_Receive_Process
        DMA_SetCurrDataCounter(DMA1_Stream1, USART3_RX_BUF_LENGTH);
        
        // 这里添加您的数据处理逻辑
         if((length > (HEADER_LEN + CMD_LEN + CRC_LEN)) && _USART3_DMA_RX_BUF[5] == 0x02)
             judgement_data_handle(_USART3_DMA_RX_BUF, length);
        
        // VTM_Reomte_Data_Handle(_USART3_DMA_RX_BUF, 21);
        
        DMA_Cmd(DMA1_Stream1, ENABLE);
    }
}

