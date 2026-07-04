#include "Menu.h"

uint16_t Menu_GetCommond_Show;
void (*Mode_Function_Choose)(void);			//工作模式的函数指针


void Mode_Run(void (*Mode_Function)(void)){
	Mode_Function();

}

//void Temp_G_1_Threshold_set(void)
//{
// 	uint8_t Menu_GetCommond;
//	OLED_Clear(); 
//	OLED_Printf(16,0,8,"温度阈值设置");
//	
//	while(1){
//		
//		OLED_Printf(50,32,8,"%0.1f",Temp_Threshold_Gade_1);
//		OLED_Update();
//        Menu_GetCommond = Key_Get_Command();
//        // 根据按键事件进行相应操作,因需要直接对本函数进行操作，故无法使用嵌套函数封装，智能只用IF
//        // KEY1长按返回
//        if ((Menu_GetCommond == Menu_Back)&&(Key_Long_Press_Flag == 1))
//        {
//			Key_Long_Press_Flag = 0;//长按执行位清零
//            return;//退出当前RUN函数
//        }
//        // KEY0单击
//        if(Menu_GetCommond == Menu_Pre)
//        {
//			Temp_Threshold_Gade_1	+= 1;
//			if(Temp_Threshold_Gade_1 >= 100){
//				Temp_Threshold_Gade_1 =100;
//				
//			}
//			
//        }
//        // KEY1单击
//        if(Menu_GetCommond == Menu_Next)
//        {
//			
//			if(Temp_Threshold_Gade_1 == 0){
//				Temp_Threshold_Gade_1 = 0;
//			}
//			else{
//				Temp_Threshold_Gade_1	-= 1;
//			}
//        }
//	}

//}

void Menu_Main_First(void)
{
    Menu_Option_Typ Option_Main_List[] = {
        {"Mode_Choose", Menu_Main_List_One},
        {"LIST_2", Menu_Main_List_Two},
        {"速度设置", 0},
        {"LIST_4", Menu_Main_List_One}, 

        {"."}}; 								// 结束判断
		uint8_t Menu_Gared = 1;
    Menu_RunMenu(Option_Main_List,Menu_Gared);	//Run包含显示，判断是否进入下一级，是否返回上一级
}
void Menu_Main_List_One(void)
{
    Menu_Option_Typ Option_List_One[] = {
        {"SECOND_1%d"},
        {"SECOND_2"},
        {"SECOND_3"},
        {"."}}; // 结束判断
	uint8_t Menu_Gared = 2;
    Menu_RunMenu(Option_List_One,Menu_Gared);
}
void Menu_Main_List_Two(void)
{
    Menu_Option_Typ Option_List_Two[] = {
        {"二号次级列1"},
        {"二号次级2"},
        {"二号次3"},
        {"."}}; // 结束判断
uint8_t Menu_Gared = 2;
    Menu_RunMenu(Option_List_Two,Menu_Gared);
}
void Menu_Main_List_Three(void)
{
    Menu_Option_Typ Option_List_Three[] = {
        {"三号次级列表1"},
        {"三号次级列表2"},
        {"三号次级列表3"},
        {"."}}; // 结束判断
uint8_t Menu_Gared = 2;
    Menu_RunMenu(Option_List_Three,Menu_Gared);
}
