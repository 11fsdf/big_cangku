#include "public.h"

int Init_Flag = 0,DeInit_Flag = 0;			//失能或使能标记

float Angle_Set_0 = 0;					//6020
//float Angle_Set_1 = 1.1018;			//3	//第一关节		最内端		3.14f/4.0f是右摆 	-3.14*0.10居中
//float Angle_Set_2 = 1;//3.120;		//2	//第二关节
//float Angle_Set_3 = 1.256;			//1	//第三关节
//float Angle_Set_4 = -0.7075;		//4	//-3.14*0.8  0点是往后仰很多  不动是-3.14*0.9卡在一个电池上		//胳膊肘子
//float Angle_Set_5 = -2.512;			//6			//往左是正 往右是负 摆正是-3.14*0.7						//底盘
float Angle_Set_1 = 0.411f;
float Angle_Set_2 = 1.390f;//1.3903f;
float Angle_Set_3 = 1.730f;//2.0299f;
float Angle_Set_4 = -0.0954f;//-0.40566f;
float Angle_Set_5 = -2.512f;//-2.512f;
volatile float Angle_Set_6 = 0.0f;//Angle_Set_6 = -3.64f;				//5		//cra的初始角度		3.4*15靠后的好位置(	现在是-11.688
const int an6 = 0;

float M3508_Craw_Angle_Set = 0; //单位°

float DIY_Mode_Enter_Time;
float DIY_Mode_On = 0;

//控制任务
void Control_Task(void)
{	
static int16_t flag_time;
flag_time++;
	
	if(Init_Flag <100 && RC_CtrlData.rc.s1 !=2 && RC_CtrlData.rc.s2 !=2)Control_Init();
	
//模式选择
	Mode_Choose(RC_CtrlData.rc.s1,RC_CtrlData.rc.s2);
//限制
	Limite_Angle();
//消息发送
	Data_Send(flag_time);
//计数
	if(flag_time > 1001)flag_time = 0;
//角度读取函数
	Read_Angle();
	FDB_Angle();
}

//初始化
void Control_Init(void)
{
	//速度设置
	dm_4310_1.V_sed = 1 ; 
	dm_4310_2.V_sed = 1 ; 	
	dm_4310_3.V_sed = 1 ; 	
	dm_8190_1.V_sed = 0.8; 	
	dm_8190_2.V_sed = 0.8; 		
	
	//初始角度设置
	dm_4310_1.P_sed = Angle_Set_1;	//1.0  -2.0 J3
	dm_4310_2.P_sed = Angle_Set_2;	//0.4		5.8 J4
	dm_4310_3.P_sed = Angle_Set_3;	//-2.8	1.35 J5
	dm_8190_1.P_sed = Angle_Set_4;	//0.5 	-0.8 J2
	dm_8190_2.P_sed = Angle_Set_5;	//-1.8	-3.0 J0
//M3508_Craw.P_sed = M3508_Craw_Angle_Set;
    
	
	//三个4310 + 两个8009使能
	if(Init_Flag % 5 == 0)		dm_Enable(0x104);
	if(Init_Flag % 5 == 1)		dm_Enable(0x105);
	if(Init_Flag % 5 == 2)		dm_Enable(0x106);
	if(Init_Flag % 5 == 3)		dm_Enable(0x103);	
	if(Init_Flag % 5 == 4)		dm_Enable(0x101);
	
	if(Init_Flag % 7 == 0)dm_Position_Send(&dm_4310_1,0x004);	
	if(Init_Flag % 7 == 1)dm_Position_Send(&dm_4310_2,0x005);	
	if(Init_Flag % 7 == 2)dm_Position_Send(&dm_4310_3,0x006);	
	if(Init_Flag % 7 == 3)dm_Position_Send(&dm_8190_1,0x003);	
	if(Init_Flag % 7 == 4)dm_Position_Send(&dm_8190_2,0x001);	
	
    if(Init_Flag % 99 == 0) M3508_Craw.off_set = M3508_Craw.angle ;
	DaMiao_Exception_Clear(0x004);
	DaMiao_Exception_Clear(0x005);
	DaMiao_Exception_Clear(0x006);
	DaMiao_Exception_Clear(0x003);
	DaMiao_Exception_Clear(0x001);
	
	Init_Flag += 1;
}

//模式选择
void Mode_Choose(int8_t s1,int8_t s2)
{
//    M3508_Craw_Angle_Set = 0;
    if(s1 == 3 & s2 == 3)
    {
        Angle_Set_6 = -3.64f;
    }
    
	if(DIY_Mode_Enter_Time >500)
	{
		DIY_Mode_On = !DIY_Mode_On;
		DIY_Mode_Enter_Time = 0;
	}
	
	if(DIY_Mode_On)
	{
		if(RC_CtrlData.rc.ch4 < -200)
		{
			DIY_Mode_Enter_Time ++;
		}
		dm_4310_1.V_sed = 2 ; 
		dm_4310_2.V_sed = 2 ; 	
		dm_4310_3.V_sed = 2 ; 	
		dm_8190_1.V_sed = 1.8; 	
		dm_8190_2.V_sed = 1.8; 		

		
		
		dm_8190_2.P_sed = judge_rece_mesg.robot_custon_controller_data.DIY_M_A_Joint_1;
		Angle_Set_6 = -judge_rece_mesg.robot_custon_controller_data.DIY_M_A_Joint_2;	//CRA_R170_90_1目标角度
		dm_8190_1.P_sed = -judge_rece_mesg.robot_custon_controller_data.DIY_M_A_Joint_3;
		dm_4310_1.P_sed = -judge_rece_mesg.robot_custon_controller_data.DIY_M_A_Joint_4 -1;
		dm_4310_2.P_sed = judge_rece_mesg.robot_custon_controller_data.DIY_M_A_Joint_5;
		dm_4310_3.P_sed = judge_rece_mesg.robot_custon_controller_data.DIY_M_A_Joint_6;
		Angle_Set_0 -= (judge_rece_mesg.robot_custon_controller_data.DIY_M_A_Joint_7 * 0.06);
		GM6020_Roll (Angle_Set_0);
//        M3508_Roll (M3508_Craw_Angle_Set );
//		M3508_Run(1);
	}
	else
	{
		dm_4310_1.V_sed = 1 ; 
		dm_4310_2.V_sed = 1 ; 	
		dm_4310_3.V_sed = 1 ; 	
		dm_8190_1.V_sed = 0.8; 	
		dm_8190_2.V_sed = 0.8; 		

		
		//几个模式选择
		if(s2 == 1)
		{
			if(s1 == 1)
			{
				dm_4310_1.P_sed += RC_CtrlData.rc.ch2/800000.0f;	
					dm_4310_2.P_sed -= RC_CtrlData.rc.ch3/800000.0f;	
	//					dm_4310_3.P_sed += RC_CtrlData.rc.ch4/800000.0f;
						Angle_Set_0 -= RC_CtrlData.rc.ch4/8000.0f;
							M3508_Run(2);//无w
							GM6020_Roll(Angle_Set_0);
			}
			else if(s1 == 3)
			{
				dm_8190_1.P_sed -= RC_CtrlData.rc.ch3/1500000.0f;	
					Angle_Set_6 += RC_CtrlData.rc.ch2/60000.0f;
						dm_8190_2.P_sed += RC_CtrlData.rc.ch4/1500000.0f;
							dm_4310_1.P_sed += RC_CtrlData.rc.ch4/1500000.0f;
							M3508_Run(1);//无左右	
							GM6020_Roll(Angle_Set_0);			
			}
			else if(s1 == 2)
			{
				dm_8190_1.P_sed += RC_CtrlData.rc.ch3/2200000.0f*1.5f;	
				Angle_Set_6 -= RC_CtrlData.rc.ch3/40000.0f*1.5f;
				
				dm_8190_1.P_sed -= RC_CtrlData.rc.ch2/3000000.0f;	
				dm_4310_3.P_sed -= RC_CtrlData.rc.ch2/2500000.0f;
				Angle_Set_6 -= RC_CtrlData.rc.ch2/55000.0f;
				
	//			Angle_Set_0 -= RC_CtrlData.rc.ch4/8000.0f;
				dm_4310_3.P_sed += RC_CtrlData.rc.ch4/800000.0f;
				M3508_Run(2);
				GM6020_Roll(Angle_Set_0);			
			}
		}
		//失能
		else if(s1 == 2 && s2 == 2)
		{
			static int flag_time;
				//三个4310电机失能
				if(flag_time % 6 == 0)dm_Disable(0x104);
				if(flag_time % 6 == 1)dm_Disable(0x105);
				if(flag_time % 6 == 2)dm_Disable(0x106);
			
				//两个8009电机失能
				if(flag_time % 6 == 3)dm_Disable(0x103);
				if(flag_time % 6 == 4)dm_Disable(0x101);
				
				//底盘轮子失能
				if(flag_time % 7 == 0)
				M3508_SendData(0,0,0,0);
				//roll失能
				if(flag_time % 7 == 1)
				GM6020_SendData(0);
				
				if(flag_time % 6 == 0)DaMiao_Exception_Clear(0x004);
				if(flag_time % 6 == 1)DaMiao_Exception_Clear(0x005);
				if(flag_time % 6 == 2)DaMiao_Exception_Clear(0x006);
				if(flag_time % 6 == 3)DaMiao_Exception_Clear(0x003);
				if(flag_time % 6 == 4)DaMiao_Exception_Clear(0x001);
			Init_Flag = 0;
				flag_time++;
				
			if(RC_CtrlData.rc.ch4 > 200)
			{
				DIY_Mode_Enter_Time ++;
			}			
			
			if(flag_time>1001)flag_time = 0;
		}
		//控制真空泵
		else if(s2 == 3)
		{
		static int flag_time;
			if(flag_time % 7 == 0)
			M3508_SendData(0,0,0,0);
			if(flag_time % 7 == 1)
			GM6020_SendData(0);
//            M3508_Craw_Angle_Set = 2000;
//            M3508_Roll(M3508_Craw_Angle_Set);
            
			
            
			 Control_edelay(RC_CtrlData.rc.s1);
			//连真空泵的继电器控制
			//Control_edelay(RC_CtrlData.rc.s2);
			
			if(RC_CtrlData.rc.s1 == 1)
			{
//				if(RC_CtrlData.rc.ch1 > 500)
//				{//吸盘向下取款
//					dm_4310_3.P_sed = 1.456f;
//					dm_4310_2.P_sed = 3.050f;
//					dm_4310_1.P_sed = -0.411f;
//					dm_8190_1.P_sed = -0.424f;
//					dm_8190_2.P_sed = -2.416f;
//				}
//				if(RC_CtrlData.rc.ch1 < -500)
//				{//吸盘向前兑矿
//					dm_4310_3.P_sed = -0.098f;
//					dm_4310_2.P_sed = 3.050f;
//					dm_4310_1.P_sed = -0.411f;
//					dm_8190_1.P_sed = -0.424f;
//					dm_8190_2.P_sed = -2.416f;
//				}
//				if(RC_CtrlData.rc.ch0 > 500)
//				{//去存矿点右摆
//	//				dm_4310_3.P_sed = 1.2924f;
//	//				dm_4310_2.P_sed = 2.8597f;
//	//				dm_4310_1.P_sed = 1.046f;
//	//				dm_8190_1.P_sed = -0.4276f;
//	//				dm_8190_2.P_sed = -2.718f;
//					
//					dm_4310_3.P_sed = -1.7639f;
//					dm_4310_2.P_sed = 5.848f;
//					dm_4310_1.P_sed = 1.046f;
//					dm_8190_1.P_sed = -0.4317f;
//					dm_8190_2.P_sed = -2.669f;
//				}
//				if(RC_CtrlData.rc.ch0 < -500)
//				{//去存矿点左摆
//					dm_4310_3.P_sed = 1.2813f;
//					dm_4310_2.P_sed = 3.232f;
//					dm_4310_1.P_sed = -2.047f;
//					dm_8190_1.P_sed = -0.439f;
//					dm_8190_2.P_sed = -2.080f;
//				}
    dm_4310_1.P_sed = 0.352f;	//1.0  -2.0 J3
	dm_4310_2.P_sed = 0.662f;	//0.4		5.8 J4
	dm_4310_3.P_sed = 3.408f;	//-2.8	1.35 J5
	dm_8190_1.P_sed = 0.473f;	//0.5 	-0.8 J2
	dm_8190_2.P_sed = -2.512f;	//-1.8	-3.0 J0
    Angle_Set_6 = -27.555f;


			}
		flag_time++;
		if(flag_time>1001)flag_time = 0;
		}
        
       if(s2 == 2 & s1 == 1)
        {
//            M3508_Craw_Angle_Set = -29990.0f;
            M3508_Craw_Angle_Set = RC_CtrlData.rc.ch2*5.4f;
            M3508_Roll (M3508_Craw_Angle_Set);
            dm_4310_2.P_sed += RC_CtrlData.rc.ch0/500000.0f;
            
        }
        else 
        {
//            M3508_Craw_Angle_Set = -180.0f;
            M3508_Craw_Speed_PID.Out = 0.0f;
            
        }
            
	}
    
}

//消息发送
void Data_Send(int16_t flag_time)
{
//can1
//		if(flag_time % 6 == 0)
//		{
//			dm_Position_Send(&dm_4310_1,0x004);	
//		}
//		if(flag_time % 6 == 1)
//		{
//			dm_Position_Send(&dm_4310_2,0x005);	
//		}
//		if(flag_time % 6 == 2)
//		{
//			dm_Position_Send(&dm_4310_3,0x006 );	
//		}
//		if(flag_time % 6 == 3)
//		{
//			dm_Position_Send(&dm_8190_1,0x003);	
//		}
//		if(flag_time % 6 == 4)
//		{
//			dm_Position_Send(&dm_8190_2,0x001);	
//		}
//		if(flag_time % 6 == 5)
//		{
//			GM6020_SendData(gm6020_1_v.Out);
//		}
if(flag_time % 7 == 0)//新加夹爪3508
		{
			dm_Position_Send(&dm_4310_1,0x004);	
		}
		if(flag_time % 7 == 1)
		{
			dm_Position_Send(&dm_4310_2,0x005);	
		}
		if(flag_time % 7 == 2)
		{
			dm_Position_Send(&dm_4310_3,0x006 );	
		}
		if(flag_time % 7 == 3)
		{
			dm_Position_Send(&dm_8190_1,0x003);	
		}
		if(flag_time % 7 == 4)
		{
			dm_Position_Send(&dm_8190_2,0x001);	
		}
		if(flag_time % 7 == 5)
		{
			GM6020_SendData(gm6020_1_v.Out);
		}
        if(flag_time % 7 == 6)
        {
            M3508_Craw_SendData(M3508_Craw_Speed_PID.Out);
        }
		if((RC_CtrlData.rc.s1 !=2&&RC_CtrlData.rc.s2 != 2)||(DIY_Mode_On == 1))
		{
			if(flag_time % 15 == 0)
				dm_Enable(0x104);
			if(flag_time % 15 == 3)
				dm_Enable(0x105);
			if(flag_time % 15 == 5)
				dm_Enable(0x106);
			if(flag_time % 15 == 7)
				dm_Enable(0x103);	
			if(flag_time % 15 == 9)
				dm_Enable(0x101);
		}

//can2
		if(flag_time % 7 == 0)
		{
			CRA_R170_90_Position_Mode(CAN2,1,Angle_Set_6);		//0	90
			CRA_R170_I_Speed_Position_Get(CAN2,1);
//			CRA_R170_90_Position_Set(CAN2,1,Angle_Set_6);
//			CRA_R170_90_Position_Offset_Get(CAN2,1);
		
//			CRA_R170_90_Speed_Mode(CAN2,1,1);
		}
//		if(flag_time % 7 == 2)
//		{//cra电机错误标志位清除,我也不知道它为什么会有错误？
//			//CRA_R170_Exception_Get(CAN2,1);
//			//CRA_R170_Wrong_Clear(CAN2,1);  
//		}
//		if(flag_time % 7 == 5)
//		{
//			if(cra.DTC2 !=0)
//			{
//				//CRA_R170_Wrong_Clear(CAN2,1);
//			}
//		}
		if(flag_time % 5 == 1)
		{
			M3508_SendData(m3508_1_v.Out,m3508_2_v.Out,m3508_3_v.Out,m3508_4_v.Out);
		}
}
//软限
void Limite_Angle(void)
{
//6020
	if(Angle_Set_0 < -180)
	{
		Angle_Set_0 = -180;
	}
	if(Angle_Set_0 > 200)
	{
		Angle_Set_0 = 200;
	}
//4310_
	if(dm_4310_3.P_sed > 4.198f)
	{
		dm_4310_3.P_sed = 4.198f;
	}
	if(dm_4310_3.P_sed < -4.840f)
	{
		dm_4310_3.P_sed = -4.840f;
	}
//4310_
	if(dm_4310_2.P_sed < 0.4098f)
	{
		dm_4310_2.P_sed = 0.4098f;
	}
	if(dm_4310_2.P_sed > 5.848f)
	{
		dm_4310_2.P_sed = 5.848f;
	}	
//4310_
	if(dm_4310_1.P_sed > 1.0469f)
	{
		dm_4310_1.P_sed = 1.0469f;
	}
	if(dm_4310_1.P_sed < -2.0665f)
	{
		dm_4310_1.P_sed = -2.0665f;
	}	
//8009_1
	if(dm_8190_1.P_sed > 0.4953f)
	{
		dm_8190_1.P_sed = 0.4953f;
	}
	if(dm_8190_1.P_sed < -0.8120f)
	{
		dm_8190_1.P_sed = -0.8120f;
	}	
//8009_2
	if(dm_8190_2.P_sed > -1.877f)
	{
		dm_8190_2.P_sed = -1.877f;
	}
	if(dm_8190_2.P_sed < -3.0145f)
	{
		dm_8190_2.P_sed = -3.0145f;
	}	
	
}


//1	1   [4  3		1
//3	3		+2		+0
//2	2

//1&1	:机械臂先[使能]到初始位置 这个初始位置最好是折叠状态  再开始自由操作
//1&3   :与前者的区别是控的一个是底盘8009一个是cra 用ch4的不同
//1&2   :移动开关继电器
//2&1	:！@#￥%……??
//2&3	:静止
//2&2	:动
//3&3   :机械臂到折叠位置 失能


