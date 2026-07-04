#include "Menu.h"

uint8_t Menu_GetOptionStrLen(char *String)
{
	uint8_t i = 0, len = 0;
	while (String[i] != '\0') // 遍历字符串的每个字符
	{
		if (String[i] > '~') // 如果不属于英文字符长度加2
		{
			len += 2;
			i += 3;
		}
		else // 属于英文字符长度加1
		{
			len += 1;
			i += 1;
		}
	}
	return len;
}
void Menu_RunMenu(Menu_Option_Typ *Option,uint8_t Menu_Gared)
{
    uint8_t Disp_Head = 0;           // 页的初始选项显示位置，当选项超过本页，初始选项向下增加
                                     // uint8_t Pre_Cap = 0; // 前一个状态
    uint8_t Cap = 0;                 // 捕获的选项
    uint8_t Cursor;                  // 光标位置
    uint16_t Menu_GetCommond;
	
	uint8_t OPTION_NUM = 0; // 选项总个数
  
    for (	OPTION_NUM = 0; 
			Option[OPTION_NUM].Option_NaME[0] != '.'; 
			OPTION_NUM++	)
		{
				
			Option[OPTION_NUM].Strlenc = 
				
			Menu_GetOptionStrLen(Option[OPTION_NUM].Option_NaME); // 顺手计算选项名字长度

		}
		
    OPTION_NUM--; // 减去结束符的选项才是菜单选项数量
	
	
    // 进入主循环，获取菜单改变的事件，并且显示菜单及其各种参数
	Key_Long_Press_Flag = 0;
	
    while (1)
    {
		//执行选项实时函数
		if(Option[Cap].Opre_Func){
			Option[Cap].Opre_Func();
		}
		
		Cursor = Cap - Disp_Head;//捕获选选项位置减去顶格选项位置即为屏幕中光标位置
        OLED_Clear(); // 每次读取按键后清屏

//		for(uint8_t sdfklj_I = 0;sdfklj_I < 4;sdfklj_I++){
//			OLED_ShowNum(100,sdfklj_I*16,Option[Disp_Head+ sdfklj_I].Strlenc,2,8);
//		
//		
//		}
        // 显示菜单
        for (uint8_t OLED_Dispaly = 0; OLED_Dispaly < (OPTION_NUM + 1 - Disp_Head); OLED_Dispaly++)
        {

            // 计算当前需要显示的选项的长度，普通字符为1，汉字为2，借由'~'判断
            //  Option[OLED_Head_Location].Strlenc =

            OLED_Printf(0, 16 * OLED_Dispaly, OLED_8X16, Option[Disp_Head + OLED_Dispaly].Option_NaME,
                        *Option[Disp_Head + OLED_Dispaly].Option_Data);
			
			
        }
		//选中光标暂时用取反
        OLED_ReverseArea(0, 16 * Cursor,(Option[Cap].Strlenc)*8, 16); // 暂时用区域取反标志被选取项

        OLED_Update();

        Menu_GetCommond = Key_Get_Command();
        // 根据按键事件进行相应操作,因需要直接对本函数进行操作，故无法使用嵌套函数封装，智能只用IF
        // 确认
        if ((Menu_GetCommond == Menu_Enter)&&(Key_Long_Press_Flag == 1))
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
        // 返回
        if ((Menu_GetCommond == Menu_Back)&&(Key_Long_Press_Flag == 1))
        {
            OLED_Clear();
			Key_Long_Press_Flag = 0;//长按执行位清零

			if(Menu_Gared == 1){
				Key_Long_Press_Flag = 0;//长按执行位清零
				TIM_ITConfig(KEY_TIME,TIM_IT_Update,DISABLE);
				GPIO_WriteBit(GPIOC,GPIO_Pin_13,Bit_SET);
				
			}
				
			
            return;//退出当前RUN函数
        }
        // 上一个
        if(Menu_GetCommond == Menu_Pre)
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
        // 下一个
        if(Menu_GetCommond == Menu_Next)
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

