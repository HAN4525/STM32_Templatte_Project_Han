/**
 * @file    TIME.c
 * @brief   定时器驱动（含PWM和定时器中断功能）
 */
#include "TIME.h"

/**
 * @brief   PWM初始化（使用TIM3通道3，PB0输出）
 * @note    配置TIM3为PWM模式1，ARR=20000, PSC=72，频率=50Hz
 */
void PWM_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);  /* 使能TIM3时钟 */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);  /* 使能GPIOB时钟 */

	/* 配置PB0为复用推挽输出 */
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	TIM_InternalClockConfig(TIM3);  /* 选择内部时钟 */

	/* 配置时基单元 */
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;  /* 时钟分频 */
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;  /* 向上计数 */
	TIM_TimeBaseInitStructure.TIM_Period = 20000 - 1;  /* ARR自动重装值 */
	TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;  /* PSC预分频器 */
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;  /* 重复计数器 */
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStructure);

	/* 配置输出比较通道3 */
	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_OCStructInit(&TIM_OCInitStructure);  /* 结构体初始化 */
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;  /* PWM模式1 */
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;  /* 输出极性高 */
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;  /* 输出使能 */
	TIM_OCInitStructure.TIM_Pulse = 0;  /* CCR初始值 */
	TIM_OC3Init(TIM3, &TIM_OCInitStructure);

	TIM_Cmd(TIM3, ENABLE);  /* 使能TIM3 */
}

/**
 * @brief   通用定时器中断初始化
 * @param   TIMx    定时器外设指针（TIM1/TIM2/TIM3/TIM4）
 * @param   ARR     自动重装值
 * @param   PSC     预分频器值
 * @note    配置定时器为向上计数、更新中断使能、NVIC优先级为(1,1)
 *          TIM1为高级定时器，需额外配置BDTR寄存器
 */
void Time_Init(TIM_TypeDef *TIMx, uint16_t ARR, uint16_t PSC)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_BDTRInitTypeDef TIM_BDTRInitStructure;

	/* 根据定时器类型使能对应时钟 */
	if (TIMx == TIM1)
	{
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);  /* TIM1在APB2总线上 */
	}
	else if (TIMx == TIM2)
	{
		RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);  /* TIM2在APB1总线上 */
	}
	else if (TIMx == TIM3)
	{
		RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);  /* TIM3在APB1总线上 */
	}
	else if (TIMx == TIM4)
	{
		RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);  /* TIM4在APB1总线上 */
	}

	TIM_InternalClockConfig(TIMx);  /* 选择内部时钟 */

	/* 配置时基单元 */
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;  /* 时钟分频 */
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;  /* 向上计数 */
	TIM_TimeBaseInitStructure.TIM_Period = ARR - 1;  /* ARR自动重装值 */
	TIM_TimeBaseInitStructure.TIM_Prescaler = PSC - 1;  /* PSC预分频器 */
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;  /* 重复计数器 */

	TIM_TimeBaseInit(TIMx, &TIM_TimeBaseInitStructure);
	TIM_ClearFlag(TIMx, TIM_FLAG_Update);  /* 清除更新标志 */

	/* TIM1为高级定时器，需额外配置BDTR寄存器 */
	if (TIMx == TIM1)
	{
		TIM_BDTRInitStructure.TIM_OSSIState = TIM_OSSIState_Disable;
		TIM_BDTRInitStructure.TIM_OSSRState = TIM_OSSRState_Disable;
		TIM_BDTRInitStructure.TIM_LOCKLevel = TIM_LOCKLevel_OFF;
		TIM_BDTRInitStructure.TIM_DeadTime = 0;
		TIM_BDTRInitStructure.TIM_Break = TIM_Break_Disable;
		TIM_BDTRInitStructure.TIM_BreakPolarity = TIM_BreakPolarity_High;
		TIM_BDTRInitStructure.TIM_AutomaticOutput = TIM_AutomaticOutput_Enable;  /* 关键：使能自动输出 */
		TIM_BDTRConfig(TIMx, &TIM_BDTRInitStructure);

		TIM_ARRPreloadConfig(TIMx, ENABLE);  /* 使能ARR预装载 */
		TIM_CtrlPWMOutputs(TIMx, ENABLE);  /* 高级定时器特有：使能PWM输出 */
	}

	TIM_ITConfig(TIMx, TIM_IT_Update, ENABLE);  /* 使能更新中断 */

	/* 配置NVIC */
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);  /* 优先级分组2：2位抢占优先级，2位子优先级 */
	NVIC_InitTypeDef NVIC_InitStructure;

	/* 根据定时器类型选择对应的中断通道 */
	if (TIMx == TIM1)
	{
		NVIC_InitStructure.NVIC_IRQChannel = TIM1_UP_IRQn;
	}
	else if (TIMx == TIM2)
	{
		NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
	}
	else if (TIMx == TIM3)
	{
		NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;
	}
	else if (TIMx == TIM4)
	{
		NVIC_InitStructure.NVIC_IRQChannel = TIM4_IRQn;
	}

	/* 配置中断优先级和使能 */
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;  /* 使能中断通道 */
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;  /* 抢占优先级1 */
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;  /* 子优先级1 */
	NVIC_Init(&NVIC_InitStructure);

	TIM_Cmd(TIMx, ENABLE);  /* 使能定时器 */
	TIM_ClearITPendingBit(TIMx, TIM_IT_Update);  /* 清除中断挂起标志 */
}


