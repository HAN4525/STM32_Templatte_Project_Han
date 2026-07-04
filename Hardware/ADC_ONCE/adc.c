/**
 * @file    adc.c
 * @brief   ADC模拟信号采集驱动
 * @note    支持单次转换模式，提供原始值读取和均值滤波功能
 */
#include "adc.h"
#include "Delay.h"

float AD[2];          /* ADC原始采集数据 */
float AD_Percent[2];  /* ADC转换后的百分比数据 */

/**
 * @brief   ADC初始化（固定使用ADC1）
 * @note    配置ADC1为独立模式、单次转换、软件触发
 *          ADC时钟分频为PCLK2/6（72MHz/6=12MHz）
 */
void Adc_Init(void)
{ 	
	ADC_InitTypeDef ADC_InitStructure; 
	

	
 

	RCC_ADCCLKConfig(RCC_PCLK2_Div6);  /* ADC时钟分频：72MHz/6=12MHz */

	ADC_DeInit(ADC1);  /* 复位ADC1寄存器 */

	/* 配置ADC工作模式 */
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;       /* 独立模式 */
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;            /* 非扫描模式 */
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;      /* 单次转换模式 */
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;  /* 软件触发 */
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;   /* 数据右对齐 */
	ADC_InitStructure.ADC_NbrOfChannel = 1;                  /* 单通道 */
	ADC_Init(ADC1, &ADC_InitStructure);

	ADC_Cmd(ADC1, ENABLE);  /* 使能ADC1 */

	/* ADC校准流程 */
	ADC_ResetCalibration(ADC1);
	while (ADC_GetResetCalibrationStatus(ADC1));  /* 等待复位校准完成 */

	ADC_StartCalibration(ADC1);
	while (ADC_GetCalibrationStatus(ADC1));  /* 等待校准完成 */
}

/**
 * @brief   获取ADC单次转换结果
 * @param   ch  ADC通道号（0~17）
 * @return  ADC转换结果（0~4095，12位精度）
 */
u16 ADC_GetValue(u8 ch)
{
	ADC_RegularChannelConfig(ADC1, ch, 1, ADC_SampleTime_239Cycles5);  /* 配置规则通道 */

	ADC_SoftwareStartConvCmd(ADC1, ENABLE);  /* 软件触发转换 */
	while (!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC));  /* 等待转换完成 */

	return ADC_GetConversionValue(ADC1);  /* 返回转换结果 */
}


/**
 * @brief   冒泡排序（从小到大）
 * @param   pbuf    待排序数组指针
 * @param   len     数组长度
 */
void BubbleSort(uint16_t *pbuf, uint8_t len)
{
	uint16_t i = 0, j = 0, temp = 0;
	for (i = 0; i < len - 1; i++)
	{
		for (j = i + 1; j < len; j++)
		{
			if (pbuf[i] > pbuf[j])
			{
				temp = pbuf[i];
				pbuf[i] = pbuf[j];
				pbuf[j] = temp;
			}
		}
	}
}

/**
 * @brief   获取ADC均值滤波结果（去除首尾各20个极值）
 * @param   ch      ADC通道号
 * @param   times   采样次数（建议大于40）
 * @return  滤波后的ADC平均值
 * @note    采用中值滤波思想，去除前20%和后20%的采样值，减少极端值影响
 */
u16 Get_Adc_Average(u8 ch, u8 times)
{
	uint16_t buf[100];  /* 采样数据缓冲区 */
	u32 temp_val = 0;   /* 累加和 */
	u8 t;

	/* 采集times次数据 */
	for (t = 0; t < times; t++)
	{
		buf[t] = ADC_GetValue(ch);
		delay_us(100);  /* 采样间隔 */
	}

	BubbleSort(buf, times);  /* 排序 */

	/* 去除首尾各20个极值，计算中间部分的平均值 */
	for (t = 20; t < times - 20; t++)
	{
		temp_val += buf[t];
	}

	return temp_val / (times - 40);  /* 返回平均值 */
}

/**
 * @brief   通用ADC初始化函数（支持任意ADC外设）
 * @param   ADCx    ADC外设指针（ADC1/ADC2/ADC3）
 * @note    配置PA0、PA1为模拟输入，ADC为独立模式、单次转换、软件触发
 */
void ADCx_Init(ADC_TypeDef *ADCx)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);  /* 使能GPIOA时钟 */

	/* 配置PA0、PA1为模拟输入 */
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	RCC_APB2PeriphClockCmd(ADC_CLK, ENABLE);  /* 使能ADC时钟 */

	RCC_ADCCLKConfig(RCC_PCLK2_Div6);  /* ADC时钟分频：72MHz/6=12MHz */

	/* 配置ADC工作模式 */
	ADC_InitTypeDef ADC_InitStructure;
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;       /* 独立模式 */
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;   /* 数据右对齐 */
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;  /* 软件触发 */
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;      /* 单次转换模式 */
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;            /* 非扫描模式 */
	ADC_InitStructure.ADC_NbrOfChannel = 1;                  /* 单通道 */
	ADC_Init(ADCx, &ADC_InitStructure);

	ADC_Cmd(ADCx, ENABLE);  /* 使能ADC */

	/* ADC校准流程 */
	ADC_ResetCalibration(ADCx);
	while (ADC_GetResetCalibrationStatus(ADCx) == SET);  /* 等待复位校准完成 */
	ADC_StartCalibration(ADCx);
	while (ADC_GetCalibrationStatus(ADCx) == SET);  /* 等待校准完成 */
}





























