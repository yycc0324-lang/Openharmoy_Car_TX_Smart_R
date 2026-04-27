#include "stm32f10x.h"                  // Device header
#include "PWM.h"

void Servo_Init(void)
{
	PWM_Init();
}

void Servo1_SetAngle4(float Angle1)//设置TIM2通道1舵机脚度	封装
{
	if(Angle1 < 0) Angle1 = 0;
    if(Angle1 > 180) Angle1 = 180;
    PWM1_SetCompare4(Angle1/180*2000+500);
}

void Servo3_SetAngle4(float Angle)//设置TIM3通道4舵机脚度	封装
{
	PWM3_SetCompare4(Angle/180*2000+500);//CCR 0~180到500~2500的映射(+500:偏移)	方便直接给脚度
}

void Servo4_SetAngle4(float Angle2)//设置TIM4通道4舵机脚度	封装
{
	if(Angle2 < 0) Angle2 = 0;
    if(Angle2 > 180) Angle2 = 180;
    PWM4_SetCompare4(Angle2/180*2000+500);//CCR 0~180到500~2500的映射(+500:偏移)	方便直接给脚度
}
