#include "stm32f10x.h"                  // Device header
#include "DELAY.h"                  // Device header

void LEDC13_Init(void){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
    GPIO_InitTypeDef GPIO_InitStructure;

    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure);
    GPIO_SetBits(GPIOC,GPIO_Pin_13);
}

void LED_C13_Breath(void){
	GPIO_SetBits(GPIOC,GPIO_Pin_13);
	delay_ms(1000);
    GPIO_ResetBits(GPIOC,GPIO_Pin_13);
 	delay_ms(1000);
}
void LED_Tick(void){
	static uint16_t LED_Tick_Timer;
	LED_Tick_Timer++;
	LED_Tick_Timer %= 100;
	if(LED_Tick_Timer >= 80){
		GPIO_ResetBits(GPIOC,GPIO_Pin_13);
	}
	else{
		GPIO_SetBits(GPIOC,GPIO_Pin_13);
	}
}
