#ifndef __CH040_H
#define __CH040_H
#include "struct_typedef.h"
#include "stm32f4xx_hal.h"






/***************************结构体定义*****************************/
typedef __packed struct
{
    uint8_t     tag;              /* 数据包标签：0x91        */
    uint16_t    main_status;      /* 状态字*/
    int8_t      temperature;      /* 模块平均温度*/
    float       pressure;         /* 气压*/
    uint32_t    timestamp;        /* 时间戳             */
    float       acc[3];           /* 加速度，顺序为：XYZ轴       */
    float       gyr[3];           /* 角速度，顺序为：XYZ轴      */  
    float       mag[3];           /* 磁强度，顺序为：XYZ轴        */
    float       eul[3];           /* 欧拉角，顺序为roll，pitch，yaw */
    float       quat[4];          /* 节点四元数集合，顺序为WXYZ  */
    
    
}imu_data_typedef;            //陀螺仪原始数据结构体


typedef struct 
{
    float Yaw_Angle;         
    float Pitch_Angle;
    float Roll_Angle;
    
    float Yaw_Multi_Angle;
    
	float Pitch_Gyro_Omega;    //pitch 陀螺仪 角速度
	float Yaw_Gyro_Omega;
	float Roll_Gyro_Omega;  
    
    
	float X_Acc;
	float Y_Acc;
	float Z_Acc;
}CH040DATA_typedef;
/***************************结构体定义*****************************/





/***************************结构体外部声明*****************************/
extern imu_data_typedef imu_data;
extern CH040DATA_typedef CH040DATA;
/***************************结构体外部声明*****************************/


/*******************************函数声明********************************/
void CH040_Data_Get(imu_data_typedef* imu_data , CH040DATA_typedef* CH040DATA);
const float *get_CH040_gyro_data_point(void);
const float *get_CH040_INS_angle_point(void);









#endif
