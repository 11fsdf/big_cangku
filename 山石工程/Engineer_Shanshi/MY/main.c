#include "public.h"


int main(void)
{
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	TimeN_Init(1000-1,84-1);//84 1050  //100 168  //1000 720
	Can1_Init();
	Can2_Init();
	Usart1_Init(100000);
	Erelay_Init();
	PID_Init();
	UART5_Init(115200);				//电管
	USART3_Init(921600);
	
	//靠后是值加
	//靠前是值减
	
	//CRA_R170_90_Position_Set(CAN2,1,30);
	//CRA_R170_90_Position_Mode(CAN2,1,0);
	//CRA_R170_90_Position_Set(CAN2,1,10);
//	CRA_R170_Wrong_Clear(CAN2,1);
//	CRA_R170_90_Position_Mode(CAN2,1,Angle_Set_6);
	while (1)
	{
		
	}

}

//D:\我的代码\rps队内工程\车（山石工程车）\1-GPIO


