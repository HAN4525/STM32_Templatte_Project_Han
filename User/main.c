#include "main.h"

	// 禁止使用半主机模式
#pragma import(__use_no_semihosting)

// 重定向标准库需要的文件句柄
struct __FILE {
    int handle;
};
FILE __stdout;
FILE __stdin;

// 必须实现，否则链接报错
void _sys_exit(int x) {
    x = x;
}

int main(void)
{
	
	delay_init(72);
	OLED_Init();
	LEDC13_Init();
	Key_Init();
	Time_Init(TIM1,20000,72);
	PWM_Init();
	usart_3_Init();
	ADCx_Init(ADC1);

	while (1)
	{
		
		AD[0] = ADC_GetValue(0);
		OLED_Printf(0,0,8,"你好");
		Menu_Gate();
		Serial_SendByte(USART3,0x77);
		OLED_Update();
	}
}

void TIM1_UP_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
	{
		Key_Tick();
		LED_Tick();										//闪烁提醒已经开启定时器中断
		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
	}
}
