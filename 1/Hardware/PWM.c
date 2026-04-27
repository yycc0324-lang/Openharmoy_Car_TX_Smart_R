#include "stm32f10x.h"                  // Device header


void PWM_Init(void)
{
	//1.初始化TIM2,3还有GPIOA,B的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE); 
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	//2.初始化GPIO的引脚
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1|GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);			
																	
	
	//3.选择时钟源
	TIM_InternalClockConfig(TIM1);
	TIM_InternalClockConfig(TIM2);//72MHz
	TIM_InternalClockConfig(TIM3);
	TIM_InternalClockConfig(TIM4);
	//4.配置时基单元
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;				
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;     
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; 
	TIM_TimeBaseInitStructure.TIM_Period = 100 - 1;                 
	TIM_TimeBaseInitStructure.TIM_Prescaler = 36 - 1;               
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;            
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);   
	
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;     
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; 
	TIM_TimeBaseInitStructure.TIM_Period = 20000 - 1;                 
	TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;               
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM1, &TIM_TimeBaseInitStructure); 	
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStructure);     
	TIM_TimeBaseInit(TIM4,&TIM_TimeBaseInitStructure);
	
	//5.初始化输出比较单元
	TIM_OCInitTypeDef TIM_OCInitStructure;							
	TIM_OCStructInit(&TIM_OCInitStructure);                                                                                      
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;               
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;       
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;   
	TIM_OCInitStructure.TIM_Pulse = 1500;	
	
	TIM_OCInitStructure.TIM_OutputNState = TIM_OutputNState_Disable;
	TIM_OC4Init(TIM1, &TIM_OCInitStructure);
	
	TIM_OC1Init(TIM2,&TIM_OCInitStructure);//TIM2通道1初始化完成(可输出PWM波型)
	TIM_OC3Init(TIM2, &TIM_OCInitStructure);	
	TIM_OC2Init(TIM2, &TIM_OCInitStructure);
	TIM_OC4Init(TIM3, &TIM_OCInitStructure);
	TIM_OC4Init(TIM4,&TIM_OCInitStructure);//TIM4通道4初始化完成(可输出PWM波型)
	
	//6.启动定时器
	
    TIM_Cmd(TIM1, ENABLE);	
	TIM_Cmd(TIM2, ENABLE);
	TIM_Cmd(TIM3, ENABLE);
	TIM_Cmd(TIM4, ENABLE);
	
	TIM_CtrlPWMOutputs(TIM1, ENABLE);
}

void PWM_SetCompare2(uint16_t Compare)
{
	TIM_SetCompare2(TIM2, Compare);		
}

void PWM_SetCompare3(uint16_t Compare)
{
	TIM_SetCompare3(TIM2, Compare);		
}

//void PWM_SetCompare4(uint16_t Compare)
//{
//	TIM_SetCompare4(TIM3, Compare);		
//}

//void PWM2_SetCompare1(uint16_t Compare)//单独更改TIM2通道1的CCR值
//{
//	TIM_SetCompare1(TIM2,Compare);//CCR封装
//}

void PWM3_SetCompare4(uint16_t Compare)//单独更改TIM3通道4的CCR值
{
	TIM_SetCompare4(TIM3,Compare);//CCR封装
}

void PWM4_SetCompare4(uint16_t Compare)//单独更改TIM4通道4的CCR值
{
	TIM_SetCompare4(TIM4,Compare);//CCR封装
}


void PWM1_SetCompare4(uint16_t Compare)  // 设置TIM1通道4的CCR值（PA11）
{
    TIM_SetCompare4(TIM1, Compare);
}
