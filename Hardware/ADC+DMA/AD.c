#include "stm32f10x.h"                  // Device header

uint16_t AD_Value[3];					//定义用于存放AD转换结果的全局数组

/**
  * 函    数：AD初始化
  * 参    数：无
  * 返 回 值：无
  */
void AD_Init(void)
{
	/*开启时钟*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);	//开启ADC1的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);	//开启GPIOA的时钟
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);		//开启DMA1的时钟
	
	/*设置ADC时钟*/
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);						//选择时钟6分频，ADCCLK = 72MHz / 6 = 12MHz
	
	/*GPIO初始化*/
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 ;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);					//将PA0、PA1、PA2和PA3引脚初始化为模拟输入
	
	/*规则组通道配置*/
	ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_55Cycles5);	//规则组序列1的位置，配置为通道0
	ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 2, ADC_SampleTime_55Cycles5);	//规则组序列2的位置，配置为通道1
	ADC_RegularChannelConfig(ADC1, ADC_Channel_2, 3, ADC_SampleTime_55Cycles5);	//规则组序列3的位置，配置为通道2
	
	/*ADC初始化*/
	ADC_InitTypeDef ADC_InitStructure;											//定义结构体变量
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;							//模式，选择独立模式，即单独使用ADC1
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;						//数据对齐，选择右对齐
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;			//外部触发，使用软件触发，不需要外部触发
	ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;							//连续转换，使能，每转换一次规则组序列后立刻开始下一次转换
	ADC_InitStructure.ADC_ScanConvMode = ENABLE;								//扫描模式，使能，扫描规则组的序列，扫描数量由ADC_NbrOfChannel确定
	ADC_InitStructure.ADC_NbrOfChannel = 3;										//通道数，为4，扫描规则组的前4个通道
	ADC_Init(ADC1, &ADC_InitStructure);											//将结构体变量交给ADC_Init，配置ADC1
	
	/*DMA初始化*/
	DMA_InitTypeDef DMA_InitStructure;											//定义结构体变量
	DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&ADC1->DR;				//外设基地址，给定形参AddrA
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;	//外设数据宽度，选择半字，对应16为的ADC数据寄存器
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;			//外设地址自增，选择失能，始终以ADC数据寄存器为源
	DMA_InitStructure.DMA_MemoryBaseAddr = (uint32_t)AD_Value;					//存储器基地址，给定存放AD转换结果的全局数组AD_Value
	DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;			//存储器数据宽度，选择半字，与源数据宽度对应
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;						//存储器地址自增，选择使能，每次转运后，数组移到下一个位置
	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;							//数据传输方向，选择由外设到存储器，ADC数据寄存器转到数组
	DMA_InitStructure.DMA_BufferSize = 3;										//转运的数据大小（转运次数），与ADC通道数一致
	DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;								//模式，选择循环模式，与ADC的连续转换一致
	DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;								//存储器到存储器，选择失能，数据由ADC外设触发转运到存储器
	DMA_InitStructure.DMA_Priority = DMA_Priority_Medium;						//优先级，选择中等
	DMA_Init(DMA1_Channel1, &DMA_InitStructure);								//将结构体变量交给DMA_Init，配置DMA1的通道1
	
		/*NVIC中断分组*/
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);			//配置NVIC为分组2
	
	/*NVIC配置*/
	NVIC_InitTypeDef NVIC_InitStructure;					//定义结构体变量
	NVIC_InitStructure.NVIC_IRQChannel = DMA1_Channel1_IRQn;		//选择配置NVIC的USART1线
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//指定NVIC线路使能
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;		//指定NVIC线路的抢占优先级为0
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;		//指定NVIC线路的响应优先级为0
	NVIC_Init(&NVIC_InitStructure);							//将结构体变量交给NVIC_Init，配置NVIC外设
	/*DMA使能*/

	DMA_ITConfig(DMA1_Channel1, DMA_IT_TC, ENABLE);
	
	/*DMA和ADC使能*/
	DMA_Cmd(DMA1_Channel1, ENABLE);							//DMA1的通道1使能
	ADC_DMACmd(ADC1, ENABLE);								//ADC1触发DMA1的信号使能
	ADC_Cmd(ADC1, ENABLE);									//ADC1使能
	
	/*ADC校准*/
	ADC_ResetCalibration(ADC1);								//固定流程，内部有电路会自动执行校准
	while (ADC_GetResetCalibrationStatus(ADC1) == SET);
	ADC_StartCalibration(ADC1);
	while (ADC_GetCalibrationStatus(ADC1) == SET);
	
	/*ADC触发*/
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);	//软件触发ADC开始工作，由于ADC处于连续转换模式，故触发一次后ADC就可以一直连续不断地工作
}

#define Filter_Timer 3

uint16_t PH_BUFFER[Filter_Timer],TEMP_BUFFER[Filter_Timer],MUDDY_BUFFER[Filter_Timer];	//定义三个数组存放ADC转换来的数据，以供给滤波使用
uint16_t (*Filter_DATA[3])[Filter_Timer] = {&PH_BUFFER,&TEMP_BUFFER,&MUDDY_BUFFER};		//指向三个数组的指针的数组


uint16_t Filter_FinalDATA[3];		//滤波后得到的PH值，水温，浑浊度的滤波值

uint16_t PH_ADC_DATA,TEMP_ADC_DATA,MUDDY_ADC_DATA;										//

void filter(void){ 
//	uint8_t Arr_Num;
	uint8_t i,j;
	uint16_t temp;
	for (j=0;j<Filter_Timer-1;j++)
		{
			 for(i=0;i<Filter_Timer-j;i++)
			 {
				if(PH_BUFFER[i] >  PH_BUFFER[i+1])
				{
				 temp = PH_BUFFER[i];
				PH_BUFFER[i]=PH_BUFFER[i+1]; 
				 PH_BUFFER[i+1] = temp;
					
				}
			 }
		}
	Filter_FinalDATA[0] = PH_BUFFER[(Filter_Timer-1)/2];
	for (j=0;j<Filter_Timer-1;j++)
		{
			 for(i=0;i<Filter_Timer-j;i++)
			 {
				if(TEMP_BUFFER[i] >  TEMP_BUFFER[i+1])
				{
				 temp = TEMP_BUFFER[i];
				TEMP_BUFFER[i]=TEMP_BUFFER[i+1]; 
				 TEMP_BUFFER[i+1] = temp;
					
				}
			 }
		}
	Filter_FinalDATA[1] = TEMP_BUFFER[(Filter_Timer-1)/2];
		
	for (j=0;j<Filter_Timer-1;j++)
		{
			 for(i=0;i<Filter_Timer-j;i++)
			 {
				if(MUDDY_BUFFER[i] >  MUDDY_BUFFER[i+1])
				{
				 temp = MUDDY_BUFFER[i];
				MUDDY_BUFFER[i]=MUDDY_BUFFER[i+1]; 
				 MUDDY_BUFFER[i+1] = temp;
					
				}
			 }
		}
	Filter_FinalDATA[2] = MUDDY_BUFFER[(Filter_Timer-1)/2];
//	for(Arr_Num = 0;Arr_Num < 3;Arr_Num++){
//		
//		for (j=0;j<Filter_Timer-1;j++)
//		{
//			 for(i=0;i<Filter_Timer-j;i++)
//			 {
//				if((*Filter_DATA[Arr_Num])[i] >  (*Filter_DATA[Arr_Num])[i+1])
//				{
//				 temp = (*Filter_DATA[Arr_Num])[i];
//				 (*Filter_DATA[Arr_Num])[i]= (*Filter_DATA[Arr_Num])[i+1]; 
//				 (*Filter_DATA[Arr_Num])[i+1] = temp;
//					
//				}
//			 }
//			 
//		}
//		Filter_FinalDATA[Arr_Num] = (*Filter_DATA[Arr_Num])[(Filter_Timer-1)/2];
//	}
}
uint8_t count = 0;
uint8_t filter_Work_FLAG = 0;
void DMA1_Channel1_IRQHandler(void){


	//精确判断传输完成标志位
	if(DMA_GetITStatus(DMA1_IT_TC1) != RESET){
		
		//填充缓存数组
		
		PH_BUFFER   [count] 	= AD_Value[0];
		TEMP_BUFFER [count] 	= AD_Value[1];
		MUDDY_BUFFER[count]     = AD_Value[2];
//		PH_BUFFER[count] 	= 6666;
//		TEMP_BUFFER[count] 	= 6666;
//		MUDDY_BUFFER[count] = 6666;
		count++;
		
		//填充三次后滤波
		if(count == 2){
			filter_Work_FLAG = 1;//滤波完成，可以调试发送
		}
		count %=3;
		DMA_ClearITPendingBit(DMA1_IT_TC1);
		
	}	
//	if(DMA_GetITStatus(DMA1_IT_HT2) != RESET){
//		//传输完成，子中断触发全局中断，将数据转移置串口命令缓冲区
//		U1_Buffer[Write_Index] = (uint8_t)DMA_DATA_BUFFER;
//		Write_Index++;
//		DMA_ClearITPendingBit(DMA1_IT_HT2);
//		
//	}

}
