#include "stm32f10x.h"
#include "Key.h"


static Key_Information_Type My_Key[Key_quantity]; // 定义按键结构体数组
static uint16_t Key_Command;
uint8_t Key_Long_Press_Flag;

// 定义读取电平函数的别名函数，方便使用函数指针数组进行遍历

#ifdef KEY0_GPIO_PIN
	uint8_t Key_0_GetKey_GetPhysicalState()
	{
		uint8_t Key_One_Ste;
		Key_One_Ste = GPIO_ReadInputDataBit(KEY_GPIO_PORT, KEY0_GPIO_PIN);
		return Key_One_Ste;
	}
#endif
	
#ifdef KEY1_GPIO_PIN
	uint8_t Key_1_GetKey_GetPhysicalState()
	{
		uint8_t Key_One_Ste;
		Key_One_Ste = GPIO_ReadInputDataBit(KEY_GPIO_PORT, KEY1_GPIO_PIN);
		return Key_One_Ste;
	}
#endif
	
#ifdef KEY2_GPIO_PIN
	uint8_t Key_2_GetKey_GetPhysicalState()
	{
		uint8_t Key_One_Ste;
		Key_One_Ste = GPIO_ReadInputDataBit(KEY_GPIO_PORT, KEY2_GPIO_PIN);
		return Key_One_Ste;
	}
#endif

#ifdef KEY3_GPIO_PIN
   uint8_t Key_3_GetKey_GetPhysicalState()
	{
		uint8_t Key_One_Ste;
		Key_One_Ste = GPIO_ReadInputDataBit(KEY_GPIO_PORT, KEY3_GPIO_PIN);
		return Key_One_Ste;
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

// 使用指向函数的指针数组，方便循环遍历按键的实时物理状态,成员皆为指向函数的指针，即函数名或函数名取地址的指针
uint8_t (*Key_GetPhysicalState[Key_quantity])(void);
	
//= {
//    Key_0_GetKey_GetPhysicalState,
//    Key_1_GetKey_GetPhysicalState};
//    Key_2_GetKey_GetPhysicalState,
//    Key_3_GetKey_GetPhysicalState};

/*按键GPIO初始化*/
void Key_Init(void)
{
	

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable,ENABLE);
	
    RCC_APB2PeriphClockCmd(KEY_GPIO_RCC, ENABLE);
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	TIM_ITConfig(KEY_TIME,TIM_IT_Update,DISABLE);

	
	#ifdef KEY0_GPIO_PIN
	    GPIO_InitStructure.GPIO_Pin = KEY0_GPIO_PIN;
		GPIO_Init(KEY_GPIO_PORT, &GPIO_InitStructure);
		GPIO_SetBits(KEY_GPIO_PORT,KEY0_GPIO_PIN);
		Key_GetPhysicalState[0] = Key_0_GetKey_GetPhysicalState;

	#endif
	
	#ifdef KEY1_GPIO_PIN
	    GPIO_InitStructure.GPIO_Pin = KEY1_GPIO_PIN;
		GPIO_Init(KEY_GPIO_PORT, &GPIO_InitStructure);
		GPIO_SetBits(KEY_GPIO_PORT,KEY1_GPIO_PIN);
		Key_GetPhysicalState[1] = Key_1_GetKey_GetPhysicalState;
	#endif
	
	#ifdef KEY2_GPIO_PIN
	    GPIO_InitStructure.GPIO_Pin = KEY2_GPIO_PIN;
		GPIO_Init(KEY_GPIO_PORT, &GPIO_InitStructure);
		GPIO_SetBits(KEY_GPIO_PORT,KEY2_GPIO_PIN);
		Key_GetPhysicalState[2] = Key_2_GetKey_GetPhysicalState;

	#endif
	
	#ifdef KEY3_GPIO_PIN
	    GPIO_InitStructure.GPIO_Pin = KEY3_GPIO_PIN;
		GPIO_Init(KEY_GPIO_PORT, &GPIO_InitStructure);
		GPIO_SetBits(KEY_GPIO_PORT,KEY3_GPIO_PIN);
		Key_GetPhysicalState[3] = Key_3_GetKey_GetPhysicalState;

	#endif

    Key_Command = 0x00; // 按键命令初始化
    // 按键单个结构体初始化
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

/*将KEY的函数在MAIN中的定时中断中使用，方便封装，此函数获取按键当前状态*/
void Key_Tick(void)
{
    static uint8_t Ergodic = 0;
    static uint8_t Tick_Key[Key_quantity];
    // 使用for循环遍历所有按键

    for (Ergodic = 0; Ergodic < Key_quantity; Ergodic++)
    {

        My_Key[Ergodic].Key_Physical_State = Key_GetPhysicalState[Ergodic](); // 获取物理按键状态

        // OLED_ShowNum(0, 0 + Ergodic * 10, My_Key[Ergodic].Key_Physical_State, 2, 6);

        // 根据按键不同状态机的状态进入不同执行程序
        switch (My_Key[Ergodic].Key_State)
        {
        // 空闲
        case Key_State_Idle:
            if (!My_Key[Ergodic].Key_Physical_State) // 获取物理状态
            {
                My_Key[Ergodic].Key_State = Key_State_Eliminate_jitter_Down; // 按下后进入消抖状态
                Tick_Key[Ergodic] = 0;                                       // 重置状态计数器
            }
            else
            {
                My_Key[Ergodic].Key_Long_press_Flag = 0; // 重置长按命令触发标志位
                My_Key[Ergodic].Key_Double_Flag = 0;     // 重置双击命令触发标志位
                Tick_Key[Ergodic] = 0;                   // 重置状态计数器
            }
            break;
        // 进入按下消抖状态
        case Key_State_Eliminate_jitter_Down:

            if (Tick_Key[Ergodic] > Key_Eliminate_Time)
            {
                if (!My_Key[Ergodic].Key_Physical_State)
                {
                    My_Key[Ergodic].Key_State = Key_State_Confirm_Down; // 按键进入稳定按下状态
                }
                else
                {
                    My_Key[Ergodic].Key_State = Key_State_Idle; // 回到空闲态
                    Tick_Key[Ergodic] = 0;                      // 重置状态计数器
                }
            }
            break;
        // 确认按下，等待判断第二次按下或长按
        case Key_State_Confirm_Down:

            if (Tick_Key[Ergodic] < Key_Long_Press_time)
            {
                if (My_Key[Ergodic].Key_Physical_State)
                {
                    My_Key[Ergodic].Key_State = Key_State_Wait_Second; // 进去等待第二次按下触发态
                    Tick_Key[Ergodic] = 0;                             // 重置状态计数器
                }
                else
                {
                    My_Key[Ergodic].Key_State = Key_State_Confirm_Down;
                }
            }
            else
            {
                My_Key[Ergodic].Key_State = Key_State_Long_press_Confirm; // 进入长按持续激活状态
                Tick_Key[Ergodic] = 0;                                    // 重置状态计数器
                // Key_Command = 1 + 10 * Ergodic;   // 命令设置为长按
                Key_Command |= (Key_Command_Longpress << (4 * Ergodic));
				Key_Long_Press_Flag = 1;//长按执行
            }
            break;
        // 等待二次按下
        case Key_State_Wait_Second:
            if (Tick_Key[Ergodic] > Key_Double_Time)
            {
                Key_Command |= (Key_Command_Click << (4 * Ergodic)); // 确认单机命令
                My_Key[Ergodic].Key_State = Key_State_Idle;          // 回归空闲态
            }
            else
            {
                if (!My_Key[Ergodic].Key_Physical_State)
                {
                    My_Key[Ergodic].Key_State = Key_State_Doubnle_Wait; // 进入第二次按下的稳定按下状态
                    Tick_Key[Ergodic] = 0;                              // 重置状态计数器
                }
            }
            break;
        case Key_State_Doubnle_Wait:
            if (My_Key[Ergodic].Key_Physical_State)
            {
                Key_Command |= (Key_Command_Double << (4 * Ergodic)); // 确认双击命令
                My_Key[Ergodic].Key_State = Key_State_Idle;           // 回归空闲态
                Tick_Key[Ergodic] = 0;                                // 重置状态计数器
            }
            break;
			  // 长按后松手，回归空闲
        case Key_State_Long_press_Confirm:
            if (My_Key[Ergodic].Key_Physical_State)
            {
                My_Key[Ergodic].Key_State = Key_State_Idle;
                Key_Command = 0x0000;
                Tick_Key[Ergodic] = 0; // 重置状态计数器
				Key_Long_Press_Flag = 0;//长按执行位清零
            }
            else
            {
                My_Key[Ergodic].Key_State = Key_State_Long_press_Confirm;
            }
            break;
        default:
        {
            My_Key[Ergodic].Key_State = Key_State_Idle;
            Tick_Key[Ergodic] = 0; // 重置状态计数器
        }
        break;
        }
        Tick_Key[Ergodic]++;
    }
}

