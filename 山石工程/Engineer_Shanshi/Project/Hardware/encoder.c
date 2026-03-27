#include "public.h"

Encoder_t dm_4310_1;
Encoder_t dm_4310_2;
Encoder_t dm_4310_3;

Encoder_t dm_8190_1;
Encoder_t dm_8190_2;

Encoder_t cra_r170_1;

Encoder_t m3508_1;
Encoder_t m3508_2;
Encoder_t m3508_3;
Encoder_t m3508_4;

Encoder_t gm6020_1;

Encoder_t M3508_Craw;//夹爪3508

Angle_t angle_num;
Angle_fdb angle_fdb;

//角度读取
void Read_Angle(void)
{
	angle_num.angle1 = 0;
	angle_num.angle2 = dm_4310_3.P_sed ;
	angle_num.angle3 = dm_4310_2.P_sed ;
	angle_num.angle4 = dm_4310_1.P_sed ;
	angle_num.angle5 = dm_8190_1.P_sed ;
	angle_num.angle6 = Angle_Set_6;
	angle_num.angle7 = dm_8190_2.P_sed ;
}

//角度回馈
void FDB_Angle(void)
{
	angle_fdb.angle1 = 0;
	angle_fdb.angle2 = dm_4310_3.dm_angle ;
	angle_fdb.angle3 = dm_4310_2.dm_angle ;
	angle_fdb.angle4 = dm_4310_1.dm_angle ;
	angle_fdb.angle5 = dm_8190_1.dm_angle ;
	angle_fdb.angle6 = cra.Angle_ref;
	angle_fdb.angle7 = dm_8190_2.dm_angle ;
}
