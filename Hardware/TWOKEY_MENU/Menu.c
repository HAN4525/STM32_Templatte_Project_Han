#include "Menu.h"

uint8_t Menu_GetOptionStrLen(char *String)
{
	uint8_t i = 0, len = 0;
	while (String[i] != '\0')
	{
		if (String[i] > '~')
		{
			len += 2;
			i += 3;
		}
		else
		{
			len += 1;
			i += 1;
		}
	}
	return len;
}

void Menu_RunMenu(Menu_Option_Typ *Option, uint8_t Menu_Gared)
{
	uint8_t Disp_Head = 0;
	uint8_t Cap = 0;
	uint8_t Cursor;
	uint16_t Menu_GetCommond;
	uint8_t OPTION_NUM = 0;

	for (OPTION_NUM = 0; Option[OPTION_NUM].Option_NaME[0] != '.'; OPTION_NUM++)
	{
		Option[OPTION_NUM].Strlenc = Menu_GetOptionStrLen(Option[OPTION_NUM].Option_NaME);
	}
	
	OPTION_NUM--;

	Key_Long_Press_Flag = 0;

	while (1)
	{
		if (Option[Cap].Opre_Func)
		{
			Option[Cap].Opre_Func();
		}
		
		Cursor = Cap - Disp_Head;
		OLED_Clear();

		for (uint8_t OLED_Dispaly = 0; OLED_Dispaly < (OPTION_NUM + 1 - Disp_Head); OLED_Dispaly++)
		{
			OLED_Printf(0, 16 * OLED_Dispaly, OLED_8X16, Option[Disp_Head + OLED_Dispaly].Option_NaME,
						*Option[Disp_Head + OLED_Dispaly].Option_Data);
		}
		
		OLED_ReverseArea(0, 16 * Cursor, (Option[Cap].Strlenc) * 8, 16);

		OLED_Update();

		Menu_GetCommond = Key_Get_Command();

		if ((Menu_GetCommond == Menu_Enter) && (Key_Long_Press_Flag == 1))
		{
			if (Option[Cap].Option_Func)
			{
				Option[Cap].Option_Func();
			}
			else
			{
				return;
			}
		}

		if ((Menu_GetCommond == Menu_Back) && (Key_Long_Press_Flag == 1))
		{
			OLED_Clear();
			Key_Long_Press_Flag = 0;

			if (Menu_Gared == 1)
			{
				TIM_ITConfig(KEY_TIME, TIM_IT_Update, DISABLE);
				GPIO_WriteBit(GPIOC, GPIO_Pin_13, Bit_SET);
			}
			
			return;
		}

		if (Menu_GetCommond == Menu_Pre)
		{
			if (Cap > 0)
			{
				Cap--;
				if (Cap - Disp_Head < 0)
				{
					Disp_Head--;
				}
			}
			else
			{
				Cap = 0;
			}
		}

		if (Menu_GetCommond == Menu_Next)
		{
			if (Cap < OPTION_NUM)
			{
				Cap++;
				if (Cap - Disp_Head >= 4)
				{
					Disp_Head++;
				}
			}
			else
			{
				Cap = OPTION_NUM;
			}
		}
	}
}

