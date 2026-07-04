#ifndef __AD_H
#define __AD_H

extern uint8_t filter_Work_FLAG ;
extern uint16_t AD_Value[];
extern uint16_t Filter_FinalDATA[];		//滤波后得到的PH值，水温，浑浊度的滤波值

void AD_Init(void);

#endif
