#include "CH040.h"




/**
  ******************************************************************************
  * @file    CH040.c
  * @author  
  * @version V1.0.0
  * @date    2026-02-01
  * @brief   从原始陀螺仪结构体中，获取CH040的数据
  ******************************************************************************
 **/
 
float Last_Yaw_Angle = 0 , Diff = 0;
int16_t Yaw_Circle_Count=0;
float CH040_INS_angle[3];       //欧拉角，0 yaw ， 1 pitch ， 2 roll 
float CH040_INS_gyro[3];        //角速度，
imu_data_typedef imu_data;
CH040DATA_typedef CH040DATA;

void CH040_Data_Get(imu_data_typedef* imu_data , CH040DATA_typedef* CH040DATA)
{
    CH040DATA->Roll_Angle = imu_data->eul[0];
    CH040DATA->Pitch_Angle = imu_data->eul[1];
    CH040DATA->Yaw_Angle = imu_data->eul[2];
    
    CH040DATA->X_Acc = imu_data->acc[0];
    CH040DATA->Y_Acc = imu_data->acc[1];
    CH040DATA->Z_Acc = imu_data->acc[2];
    
    CH040DATA->Roll_Gyro_Omega = imu_data->gyr[0];
    CH040DATA->Pitch_Gyro_Omega = imu_data->gyr[1];
    CH040DATA->Yaw_Gyro_Omega = imu_data->gyr[2];
    
    Diff=CH040DATA->Yaw_Angle - Last_Yaw_Angle;
    if(Diff<-180.0f) Yaw_Circle_Count++;
    else if(Diff>180.0f) Yaw_Circle_Count--;
    
    CH040DATA->Yaw_Multi_Angle = CH040DATA->Yaw_Angle + Yaw_Circle_Count * 360.0f;
    Last_Yaw_Angle = CH040DATA->Yaw_Angle;
    
//和原来的代码对接 
    CH040_INS_angle[0] = CH040DATA->Yaw_Multi_Angle;
    CH040_INS_angle[1] = CH040DATA->Pitch_Angle;
    CH040_INS_angle[2] = CH040DATA->Roll_Angle;
    
    CH040_INS_gyro[0] = CH040DATA->Yaw_Gyro_Omega/180.0f*3.14f;
    CH040_INS_gyro[1] = CH040DATA->Pitch_Gyro_Omega/180.0f*3.14f;
    CH040_INS_gyro[2] = CH040DATA->Roll_Gyro_Omega/180.0f*3.14f;//转换成弧度制
    
    
    
}

/********************************************************************************************/





/**
  ******************************************************************************
  * @file    CH040.c
  * @author  
  * @version V1.0.0
  * @date    2026-02-01
  * @brief   获取欧拉角，0:yaw, 1:pitch, 2:roll 单位 rad
  * @retval  CH040_INS_angle的指针
  ******************************************************************************
 **/

const float *get_CH040_INS_angle_point(void)
{
    return CH040_INS_angle;
}
/***********************************************************************************/




/**
  ******************************************************************************
  * @file    CH040.c
  * @author  
  * @version V1.0.0
  * @date    2026-02-01
  * @brief   获取角速度，0:x, 1:y, 2:z 单位 rad/s
  * @retval  CH040_INS_gyro的指针
  ******************************************************************************
 **/

extern const fp32 *get_CH040_gyro_data_point(void)
{
    return CH040_INS_gyro;
}



