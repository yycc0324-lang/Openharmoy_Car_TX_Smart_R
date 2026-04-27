#include "stm32f10x.h"                  // Device header
#include "PWM.h"

/**
  * 函    数：直流电机初始化
  * 参    数：无
  * 返 回 值：无
  */
void Motor_Init(void)
{
	/*开启时钟*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);		//开启GPIOA的时钟
	//c初始化电机的两个角（A4和A5，A6和A7）
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);						
	
	PWM_Init();													//初始化直流电机的底层PWM
}

/**
  * 函    数：直流电机设置速度
  * 参    数：Speed 要设置的速度，范围：-100~100
  * 返 回 值：无
  */
void LeftMotor_Speed(int8_t Speed)
{
	if (Speed > 0)							
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_4);	
		GPIO_ResetBits(GPIOA, GPIO_Pin_5);	
		PWM_SetCompare2(Speed);				
	}
	else if (Speed == 0)
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_4);	
		GPIO_SetBits(GPIOA, GPIO_Pin_5);	
		PWM_SetCompare2(Speed);				
	}	
	else									
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_4);	
		GPIO_SetBits(GPIOA, GPIO_Pin_5);	
		PWM_SetCompare2(-Speed);			
	}
}

void RightMotor_Speed(int8_t Speed)
{
	if (Speed > 0)							
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_6);	
		GPIO_ResetBits(GPIOA, GPIO_Pin_7);	
		PWM_SetCompare3(Speed);				
	}
	else if (Speed == 0)
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_6);	
		GPIO_SetBits(GPIOA, GPIO_Pin_7);	
		PWM_SetCompare3(Speed);				
	}	
	else									
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_6);	
		GPIO_SetBits(GPIOA, GPIO_Pin_7);	
		PWM_SetCompare3(-Speed);			
	}
}
