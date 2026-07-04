#include "stm32f10x.h"
#include "Key.h"

static Key_Information_Type My_Key[Key_quantity];
static uint16_t Key_Command;
uint8_t Key_Long_Press_Flag;

#ifdef KEY0_GPIO_PIN
uint8_t Key_0_GetKey_GetPhysicalState(void)
{
	return GPIO_ReadInputDataBit(KEY_GPIO_PORT, KEY0_GPIO_PIN);
}
#endif

#ifdef KEY1_GPIO_PIN
uint8_t Key_1_GetKey_GetPhysicalState(void)
{
	return GPIO_ReadInputDataBit(KEY_GPIO_PORT, KEY1_GPIO_PIN);
}
#endif

#ifdef KEY2_GPIO_PIN
uint8_t Key_2_GetKey_GetPhysicalState(void)
{
	return GPIO_ReadInputDataBit(KEY_GPIO_PORT, KEY2_GPIO_PIN);
}
#endif

#ifdef KEY3_GPIO_PIN
uint8_t Key_3_GetKey_GetPhysicalState(void)
{
	return GPIO_ReadInputDataBit(KEY_GPIO_PORT, KEY3_GPIO_PIN);
}
#endif


uint16_t Key_Get_Command(void)
{
	uint16_t Key_Temp;
	Key_Temp = Key_Command;
	if ((Key_Command == 0x4000) || (Key_Command == 0x0400) || (Key_Command == 0x0040) || (Key_Command == 0x0004))
	{
		return Key_Command;
	}
	else
	{
		Key_Command = 0x0000;
		return Key_Temp;
	}
}

Key_Information_Type *Get_KEY_State(void)
{
	return My_Key;
}

uint8_t (*Key_GetPhysicalState[Key_quantity])(void);

void Key_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);
	
	RCC_APB2PeriphClockCmd(KEY_GPIO_RCC, ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	TIM_ITConfig(KEY_TIME, TIM_IT_Update, DISABLE);

	#ifdef KEY0_GPIO_PIN
	GPIO_InitStructure.GPIO_Pin = KEY0_GPIO_PIN;
	GPIO_Init(KEY_GPIO_PORT, &GPIO_InitStructure);
	GPIO_SetBits(KEY_GPIO_PORT, KEY0_GPIO_PIN);
	Key_GetPhysicalState[0] = Key_0_GetKey_GetPhysicalState;
	#endif

	#ifdef KEY1_GPIO_PIN
	GPIO_InitStructure.GPIO_Pin = KEY1_GPIO_PIN;
	GPIO_Init(KEY_GPIO_PORT, &GPIO_InitStructure);
	GPIO_SetBits(KEY_GPIO_PORT, KEY1_GPIO_PIN);
	Key_GetPhysicalState[1] = Key_1_GetKey_GetPhysicalState;
	#endif

	#ifdef KEY2_GPIO_PIN
	GPIO_InitStructure.GPIO_Pin = KEY2_GPIO_PIN;
	GPIO_Init(KEY_GPIO_PORT, &GPIO_InitStructure);
	GPIO_SetBits(KEY_GPIO_PORT, KEY2_GPIO_PIN);
	Key_GetPhysicalState[2] = Key_2_GetKey_GetPhysicalState;
	#endif

	#ifdef KEY3_GPIO_PIN
	GPIO_InitStructure.GPIO_Pin = KEY3_GPIO_PIN;
	GPIO_Init(KEY_GPIO_PORT, &GPIO_InitStructure);
	GPIO_SetBits(KEY_GPIO_PORT, KEY3_GPIO_PIN);
	Key_GetPhysicalState[3] = Key_3_GetKey_GetPhysicalState;
	#endif

	Key_Command = 0x00;
	for (uint8_t Key_i = 0; Key_i < Key_quantity; Key_i++)
	{
		My_Key[Key_i].Key_Double_Flag = 0;
		My_Key[Key_i].Key_Long_press_Flag = 0;
		My_Key[Key_i].Key_ID = Key_i;
		My_Key[Key_i].Key_Physical_State = Key_State_Idle;
		My_Key[Key_i].Key_State = Key_State_Idle;
		My_Key[Key_i].Key_State_Time_Tick = 0;
	}
}

void Key_Tick(void)
{
	static uint8_t Ergodic = 0;
	static uint8_t Tick_Key[Key_quantity];

	for (Ergodic = 0; Ergodic < Key_quantity; Ergodic++)
	{
		My_Key[Ergodic].Key_Physical_State = Key_GetPhysicalState[Ergodic]();

		switch (My_Key[Ergodic].Key_State)
		{
		case Key_State_Idle:
			if (!My_Key[Ergodic].Key_Physical_State)
			{
				My_Key[Ergodic].Key_State = Key_State_Eliminate_jitter_Down;
				Tick_Key[Ergodic] = 0;
			}
			else
			{
				My_Key[Ergodic].Key_Long_press_Flag = 0;
				My_Key[Ergodic].Key_Double_Flag = 0;
				Tick_Key[Ergodic] = 0;
			}
			break;

		case Key_State_Eliminate_jitter_Down:
			if (Tick_Key[Ergodic] > Key_Eliminate_Time)
			{
				if (!My_Key[Ergodic].Key_Physical_State)
				{
					My_Key[Ergodic].Key_State = Key_State_Confirm_Down;
				}
				else
				{
					My_Key[Ergodic].Key_State = Key_State_Idle;
					Tick_Key[Ergodic] = 0;
				}
			}
			break;

		case Key_State_Confirm_Down:
			if (Tick_Key[Ergodic] < Key_Long_Press_time)
			{
				if (My_Key[Ergodic].Key_Physical_State)
				{
					My_Key[Ergodic].Key_State = Key_State_Wait_Second;
					Tick_Key[Ergodic] = 0;
				}
				else
				{
					My_Key[Ergodic].Key_State = Key_State_Confirm_Down;
				}
			}
			else
			{
				My_Key[Ergodic].Key_State = Key_State_Long_press_Confirm;
				Tick_Key[Ergodic] = 0;
				Key_Command |= (Key_Command_Longpress << (4 * Ergodic));
				Key_Long_Press_Flag = 1;
			}
			break;

		case Key_State_Wait_Second:
			if (Tick_Key[Ergodic] > Key_Double_Time)
			{
				Key_Command |= (Key_Command_Click << (4 * Ergodic));
				My_Key[Ergodic].Key_State = Key_State_Idle;
			}
			else
			{
				if (!My_Key[Ergodic].Key_Physical_State)
				{
					My_Key[Ergodic].Key_State = Key_State_Doubnle_Wait;
					Tick_Key[Ergodic] = 0;
				}
			}
			break;

		case Key_State_Doubnle_Wait:
			if (My_Key[Ergodic].Key_Physical_State)
			{
				Key_Command |= (Key_Command_Double << (4 * Ergodic));
				My_Key[Ergodic].Key_State = Key_State_Idle;
				Tick_Key[Ergodic] = 0;
			}
			break;

		case Key_State_Long_press_Confirm:
			if (My_Key[Ergodic].Key_Physical_State)
			{
				My_Key[Ergodic].Key_State = Key_State_Idle;
				Key_Command = 0x0000;
				Tick_Key[Ergodic] = 0;
				Key_Long_Press_Flag = 0;
			}
			else
			{
				My_Key[Ergodic].Key_State = Key_State_Long_press_Confirm;
			}
			break;

		default:
			My_Key[Ergodic].Key_State = Key_State_Idle;
			Tick_Key[Ergodic] = 0;
			break;
		}
		Tick_Key[Ergodic]++;
	}
}

