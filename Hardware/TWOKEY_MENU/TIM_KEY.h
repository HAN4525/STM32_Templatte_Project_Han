#ifndef __TIM_KEY_H
#define __TIM_KEY_H
#include "stm32f10x.h"  




void Time_Init(TIM_TypeDef * TIMx,uint16_t ARR,uint16_t PSC);
void PWM_Init(TIM_TypeDef * TIMx);

#endif
