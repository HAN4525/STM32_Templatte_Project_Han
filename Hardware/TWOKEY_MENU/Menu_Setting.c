#include "Menu.h"
uint8_t Menu_FLAG = 0;

/*********************菜单门函数*********************/
void Menu_Gate(void)
{
	static uint16_t GEAT_TIME = 1000;
	uint16_t GATE_GetCommond =0;
	//检测到进入按键按下
	if(GPIO_ReadInputDataBit(KEY_GPIO_PORT,KEY0_GPIO_PIN)== 0){
		while(GEAT_TIME--){}			//消抖
			if(GPIO_ReadInputDataBit(KEY_GPIO_PORT,KEY0_GPIO_PIN)== 0){
				TIM_ITConfig(KEY_TIME,TIM_IT_Update,ENABLE);
				//为了防止连续触发长按进入指令,故而再次就清除长按的执行次数
				while(GATE_GetCommond != Menu_Enter){
						GATE_GetCommond = Key_Get_Command();

				// 根据按键事件进行相应操作,因需要直接对本函数进行操作，故无法使用嵌套函数封装，智能只用IF
				// 确认
					}
					Key_Long_Press_Flag = 0;		//已经触发一次长按指令
				
				Menu_Main_First();
			return ;
			}
	}


}
uint16_t Menu_GetKeyCommond(void)
{
    return Key_Get_Command();
}

