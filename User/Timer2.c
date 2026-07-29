#include "stm32f10x.h"
#include "Timer2.h"

volatile unsigned char timer_flag = 0;

void Timer2_Init(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE); //开TIM2
    TIM_InternalClockConfig(TIM2);  //内置时钟
    
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;   //时基初始化结构体
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;  //
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;  //外部分频
    TIM_TimeBaseInitStructure.TIM_Period = 10000-1;  //自动重装  5000*0.1=500ms
    TIM_TimeBaseInitStructure.TIM_Prescaler = 7200-1; //预分频，72M/7200=10K，0.1ms
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0; //重复计数，通用定时器没有
    TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStructure);

    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);  //使能中断
    
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);  //贪吃蛇不需要

    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn; //中断通道
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; 
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0; //抢占优先级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0; //子优先级
    NVIC_Init(&NVIC_InitStructure);

    TIM_Cmd(TIM2,ENABLE);
}

void TIM2_IRQHandler(void)  //TIM2中断函数
{
    if(TIM_GetITStatus(TIM2,TIM_IT_Update) == SET) //中断标志位
    {
        timer_flag = 1;
        TIM_ClearITPendingBit(TIM2,TIM_IT_Update); //复位中断
    }
}



