/**
 * @file    main.c
 * @brief   主程序入口
 * @note    包含系统初始化、主循环和定时器中断处理
 */
#include "main.h"

/* 禁止使用半主机模式 */
#pragma import(__use_no_semihosting)

/* 重定向标准库需要的文件句柄 */
struct __FILE {
    int handle;
};
FILE __stdout;
FILE __stdin;

/* 必须实现，否则链接报错 */
void _sys_exit(int x) {
    x = x;
}

/**
 * @brief   主程序入口
 * @note    初始化所有外设，进入主循环处理业务逻辑
 */
int main(void)
{
	delay_init(72);         /* 延时函数初始化（72MHz系统时钟） */
	OLED_Init();            /* OLED显示屏初始化 */
	LEDC13_Init();          /* PC13 LED初始化 */
	Key_Init();             /* 按键初始化 */
	Time_Init(TIM1, 20000, 72);  /* TIM1定时器初始化（1ms中断） */
	PWM_Init();             /* PWM输出初始化 */
	usart_3_Init();         /* USART3串口初始化 */
	ADCx_Init(ADC1);        /* ADC1模拟采集初始化 */

	while (1)
	{
		AD[0] = ADC_GetValue(0);        /* 采集ADC通道0数据 */
		OLED_Printf(0, 0, 8, "你好");   /* OLED显示欢迎信息 */
		Menu_Gate();                    /* 菜单系统入口 */
		Serial_SendByte(USART3, 0x77);  /* 串口发送测试数据 */
		OLED_Update();                  /* 更新OLED显示 */
	}
}

/**
 * @brief   TIM1更新中断处理函数
 * @note    1ms定时中断，用于按键扫描和LED状态更新
 */
void TIM1_UP_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
	{
		Key_Tick();                    /* 按键状态机扫描 */
		LED_Tick();                    /* LED状态更新 */
		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);  /* 清除中断标志 */
	}
}
