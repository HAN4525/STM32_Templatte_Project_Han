#ifndef __ADC_H
#define __ADC_H	
#include "sys.h"
//本程序只供学习使用，未经作者许可，不得用于其它任何用途
//ALIENTEK战舰STM32开发板
//ADC 代码	   
//正点原子@ALIENTEK
//技术论坛:www.openedv.com
//修改日期:2012/9/7
//版本：V1.0
//版权所有，盗版必究。
//Copyright(C) 广州市星翼电子科技有限公司 2009-2019
//All rights reserved									  
////////////////////////////////////////////////////////////////////////////////// 


#define ADC_CLK RCC_APB2Periph_ADC1


extern float AD[];					//AD数据采集数组
extern float AD_Percent[];			//强度百分比

//#define ADCx ADC1

void ADCx_Init(ADC_TypeDef * ADCx);

void Adc_Init(void);

u16 ADC_GetValue(u8 ch); 

u16 Get_Adc_Average(u8 ch,u8 times); 
 
#endif 
