 #include "adc.h"
 #include "Delay.h"

float AD[2];					//AD数据采集数组
float AD_Percent[2];			//强度百分比

		   
//初始化ADC
//这里我们仅以规则通道为例
//我们默认将开启通道0~1																	   
void  Adc_Init(void)
{ 	
	ADC_InitTypeDef ADC_InitStructure; 
	

	
 

	RCC_ADCCLKConfig(RCC_PCLK2_Div6);   //设置ADC分频因子6 72M/6=12,ADC最大时间不能超过14M

	//PB0 (温度)和PB1(PH) 作为模拟通道输入引脚                         


	ADC_DeInit(ADC1);  //复位ADC1 

	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;	//ADC工作模式:ADC1和ADC2工作在独立模式
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;	//模数转换工作在单通道模式
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;	//模数转换工作在单次转换模式
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;	//转换由软件而不是外部触发启动
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;	//ADC数据右对齐
	ADC_InitStructure.ADC_NbrOfChannel = 1;	//顺序进行规则转换的ADC通道的数目
	ADC_Init(ADC1, &ADC_InitStructure);	//根据ADC_InitStruct中指定的参数初始化外设ADCx的寄存器   

  
	ADC_Cmd(ADC1, ENABLE);	//使能指定的ADC1
	
	ADC_ResetCalibration(ADC1);	//使能复位校准  
	 
	while(ADC_GetResetCalibrationStatus(ADC1));	//等待复位校准结束
	
	ADC_StartCalibration(ADC1);	 //开启AD校准
 
	while(ADC_GetCalibrationStatus(ADC1));	 //等待校准结束

}				  
/**
  * @brief  获取ADC转换后的数据
  * @param  ch 	选择需要采集的ADC通道
  * @retval 返回转换后的模拟信号数值
  */

u16 ADC_GetValue(u8 ch)   
{
  	//设置指定ADC的规则组通道，一个序列，采样时间
	ADC_RegularChannelConfig(ADC1, ch, 1, ADC_SampleTime_239Cycles5 );	//ADC1,ADC通道,采样时间为239.5周期	  			    
  
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);		//使能指定的ADC1的软件转换启动功能	
	 
	while(!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC ));//等待转换结束

	return ADC_GetConversionValue(ADC1);	//返回最近一次ADC1规则组的转换结果
}


void BubbleSort(uint16_t *pbuf, uint8_t len)      // 冒泡排序程序 从小到大排序函数
{
    uint16_t i = 0, j = 0, temp = 0;
    for (i = 0; i < len - 1; i++)
    {
        // 定义内部数据变量
        for (j = i + 1; j < len; j++)                         // 数据循环比较
        {
            if (pbuf[i] > pbuf[j])
            {
                temp = pbuf[i];
                pbuf[i] = pbuf[j];                                // 实现数据从小到大排列
                pbuf[j] = temp;
            }
        }
    }
}
u16 Get_Adc_Average(u8 ch,u8 times)
{
	uint16_t buf[100];
	u32 temp_val=0;
	u8 t;
	for(t=0;t<times;t++)
	{
		//temp_val+=Get_Adc(ch);
		buf[t]=ADC_GetValue(ch);
		delay_us(100);
	}
	BubbleSort(buf,times);
	for(t=20;t<times-20;t++)
	temp_val+=buf[t];
	return temp_val/(times-40);
} 	 

void ADCx_Init(ADC_TypeDef * ADCx)
{
	
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE );	  //使能ADC1通道时钟	GPIO_InitStructure.GPIO_Pin =GPIO_Pin_1;
	/*GPIO初始化*/
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 ;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);					//将PA0、PA1引脚初始化为模拟输入/*GPIO初始化*/

	//开启ADC时钟
	RCC_APB2PeriphClockCmd(ADC_CLK, ENABLE);
	
	//ADC频率进行6分频
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);
	
	//配置ADC结构体
	ADC_InitTypeDef ADC_InitStructure;
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;	//独立模式
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;	//数据右对齐
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;	//软件触发
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;	//单次转换
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;	//非扫描模式
	ADC_InitStructure.ADC_NbrOfChannel = 1;	//总通道数
	ADC_Init(ADCx, &ADC_InitStructure);	//初始化ADC1
	
	//开启ADCx
	ADC_Cmd(ADCx, ENABLE);
	
	//进行ADC校准
	ADC_ResetCalibration(ADCx);
	while(ADC_GetResetCalibrationStatus(ADCx) == SET);
	ADC_StartCalibration(ADCx);
	while(ADC_GetCalibrationStatus(ADCx) == SET);	
	
	
	
}





























