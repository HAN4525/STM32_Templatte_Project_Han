#include "Menu.h"

uint16_t Menu_GetCommond_Show;
void (*Mode_Function_Choose)(void);

void Mode_Run(void (*Mode_Function)(void))
{
	Mode_Function();
}

void Menu_Main_First(void)
{
	Menu_Option_Typ Option_Main_List[] = {
		{"Mode_Choose", Menu_Main_List_One},
		{"LIST_2", Menu_Main_List_Two},
		{"速度设置", 0},
		{"LIST_4", Menu_Main_List_One},
		{"."}};
	uint8_t Menu_Gared = 1;
	Menu_RunMenu(Option_Main_List, Menu_Gared);
}

void Menu_Main_List_One(void)
{
	Menu_Option_Typ Option_List_One[] = {
		{"SECOND_1%d"},
		{"SECOND_2"},
		{"SECOND_3"},
		{"."}};
	uint8_t Menu_Gared = 2;
	Menu_RunMenu(Option_List_One, Menu_Gared);
}

void Menu_Main_List_Two(void)
{
	Menu_Option_Typ Option_List_Two[] = {
		{"二号次级列1"},
		{"二号次级2"},
		{"二号次3"},
		{"."}};
	uint8_t Menu_Gared = 2;
	Menu_RunMenu(Option_List_Two, Menu_Gared);
}

void Menu_Main_List_Three(void)
{
	Menu_Option_Typ Option_List_Three[] = {
		{"三号次级列表1"},
		{"三号次级列表2"},
		{"三号次级列表3"},
		{"."}};
	uint8_t Menu_Gared = 2;
	Menu_RunMenu(Option_List_Three, Menu_Gared);
}
