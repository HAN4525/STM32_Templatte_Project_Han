#ifndef __TIME_H
#define __TIME_H

#include "stm32f10x.h"  


void Time_Init(TIM_TypeDef * TIMx,uint16_t ARR,uint16_t PSC);
void PWM_Init(void);

#endif
