#include "Menu.h"
uint8_t Menu_FLAG = 0;

void Menu_Gate(void)
{
	static uint16_t GEAT_TIME = 1000;
	uint16_t GATE_GetCommond = 0;

	if (GPIO_ReadInputDataBit(KEY_GPIO_PORT, KEY0_GPIO_PIN) == 0)
	{
		while (GEAT_TIME--){}
		if (GPIO_ReadInputDataBit(KEY_GPIO_PORT, KEY0_GPIO_PIN) == 0)
		{
			TIM_ITConfig(KEY_TIME, TIM_IT_Update, ENABLE);

			while (GATE_GetCommond != Menu_Enter)
			{
				GATE_GetCommond = Key_Get_Command();
			}

			Key_Long_Press_Flag = 0;
			Menu_Main_First();
			return;
		}
	}
}

uint16_t Menu_GetKeyCommond(void)
{
	return Key_Get_Command();
}

