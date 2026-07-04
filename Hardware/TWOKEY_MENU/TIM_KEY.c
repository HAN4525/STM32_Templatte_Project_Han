#include "TIM_KEY.h"  


//需要进一步编辑
void PWM_Init(TIM_TypeDef * TIMx){
	
	GPIO_InitTypeDef GPIO_InitStructure;
	
	TIM_OCInitTypeDef TIM_OCInitStructure;	

	TIM_OCStructInit(&TIM_OCInitStructure); 
	
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
//    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
//    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
//    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//    GPIO_Init(GPIOC, &GPIO_InitStructure);
//    GPIO_SetBits(GPIOC,GPIO_Pin_13);
	
	
	
	//初始化PWM模式	 
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1; //选择定时器模式:TIM脉冲宽度调制模式2
 	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable; //比较输出使能
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High; //输出极性:TIM输出比较极性高
	TIM_OCInitStructure.TIM_Pulse = 0;
	TIM_OCInitStructure.TIM_OutputNState = TIM_OutputNState_Disable;
	
	TIM_OC1Init(TIMx, &TIM_OCInitStructure);  //根据T指定的参数初始化外设2

	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1; //选择定时器模式:TIM脉冲宽度调制模式2
 	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable; //比较输出使能
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High; //输出极性:TIM输出比较极性高
	TIM_OCInitStructure.TIM_Pulse = 0;
	
	TIM_OC4Init(TIMx, &TIM_OCInitStructure);  //根据T指定的参数初始化外设TIM1 OC2
	
		
	TIM_OC1PreloadConfig(TIMx, TIM_OCPreload_Enable);  //使能TIM1在CCR2上的预装载寄存器 
	TIM_OC4PreloadConfig(TIMx, TIM_OCPreload_Enable);  //使能TIM1在CCR2上的预装载寄存器 
	
}
//高级定时器TIM1定义,ARR = 20000,PSC = 72
void Time_Init(TIM_TypeDef * TIMx,uint16_t ARR,uint16_t PSC){
	
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_BDTRInitTypeDef TIM_BDTRInitStructure;
	
	if (TIMx == TIM1){
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
}
	else if(TIMx == TIM2){
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	
	}
	else if(TIMx == TIM3){
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
	
	}
	else if(TIMx == TIM4){
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
	
	}

    TIM_InternalClockConfig(TIMx);

    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInitStructure.TIM_Period = ARR - 1;
    TIM_TimeBaseInitStructure.TIM_Prescaler = PSC - 1;
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	
	TIM_TimeBaseInit(TIMx,&TIM_TimeBaseInitStructure);
    TIM_ClearFlag(TIMx,TIM_FLAG_Update);
	
	if (TIMx == TIM1){
		// 4. 配置BDTR寄存器（高级定时器必须配置，否则无输出）
		TIM_BDTRInitStructure.TIM_OSSIState = TIM_OSSIState_Disable; // 离线状态（默认）
		TIM_BDTRInitStructure.TIM_OSSRState = TIM_OSSRState_Disable; // 离线运行（默认）
		TIM_BDTRInitStructure.TIM_LOCKLevel = TIM_LOCKLevel_OFF; // 锁定级别（默认）
		TIM_BDTRInitStructure.TIM_DeadTime = 0; // 死区时间（0=无，若需则按手册计算）
		TIM_BDTRInitStructure.TIM_Break = TIM_Break_Disable; // 刹车功能（禁用）
		TIM_BDTRInitStructure.TIM_BreakPolarity = TIM_BreakPolarity_High; // 刹车电平（默认）
		TIM_BDTRInitStructure.TIM_AutomaticOutput = TIM_AutomaticOutput_Enable; // 自动输出使能（关键！必须开启）
		TIM_BDTRConfig(TIMx, &TIM_BDTRInitStructure);
		
		// 5. 使能定时器及PWM输出
		TIM_ARRPreloadConfig(TIMx, ENABLE); // 使能ARR预装载
		TIM_CtrlPWMOutputs(TIMx, ENABLE); // 高级定时器特有：使能PWM输出（必须调用）
	}
	
	TIM_ITConfig(TIMx,TIM_IT_Update,ENABLE);
	
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    NVIC_InitTypeDef NVIC_InitStructure;
	
	if(TIMx == TIM1){
	    NVIC_InitStructure.NVIC_IRQChannel = TIM1_UP_IRQn;
}
	else if(TIMx == TIM2){
		NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;	
	}
	else if(TIMx == TIM3){
		NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;	
	}
	else if(TIMx == TIM4){
		NVIC_InitStructure.NVIC_IRQChannel = TIM4_IRQn;	
	}
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_Init(&NVIC_InitStructure);

    TIM_Cmd(TIMx,ENABLE);
	TIM_ClearITPendingBit(TIMx,TIM_IT_Update);

}


