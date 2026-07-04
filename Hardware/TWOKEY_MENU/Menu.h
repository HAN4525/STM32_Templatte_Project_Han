#ifndef __MENU_H
#define __MENU_H

#include "stm32f10x.h"
#include "KEY.h"
#include "OLED.h"
#include "Delay.h"
#include "main.h"

extern uint8_t Menu_FLAG;

// 菜单命令
#define Menu_Enter              0x0004
#define Menu_Back               0x0040

#define Menu_Pre                0x0001
#define Menu_Next               0x0010

#define Menu_Double_Next          0x0020
#define Menu_Double_Pre           0x0002

#define Menu_Margin             2 // 页边距

#define Menu_Option_Quantity    8 // 选项个数
#define Menu_Grade_Quantity     2  // 菜单级数
// 定义菜单选项
typedef struct Menu_Option
{

    char *Option_NaME;				// 选项名字，定义只读
    void (*Option_Func)(void);		// 选项下一级操作函数
	void (*Opre_Func)(void); 		// 选项执行操作函数
	
	uint16_t *Option_Data;     		// 可选变量
	
    uint8_t Strlenc;           		// 选项名字长度
	
    
	

} Menu_Option_Typ;

void Loop_Data(uint16_t *Data);

uint16_t Menu_GetKeyCommond(void);

void Menu_Gate(void);

void Menu_RunMenu(Menu_Option_Typ *Option,uint8_t Menu_Gared);

void Menu_Main_First(void);
void Menu_Main_List_One(void);
void Menu_Main_List_Two(void);
void Menu_Main_List_Three(void);


void Mode_Run(void (*Mode_Function)(void));

#endif
