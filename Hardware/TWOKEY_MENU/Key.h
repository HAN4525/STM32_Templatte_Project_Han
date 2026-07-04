#ifndef __KEY_H
#define __KEY_H

#define Key_quantity 2

#define KEY_GPIO_RCC RCC_APB2Periph_GPIOB
#define KEY_GPIO_PORT GPIOB

#define KEY0_GPIO_PIN GPIO_Pin_3
#define KEY1_GPIO_PIN GPIO_Pin_4

#define KEY_TIME_CLOCK RCC_APB2Periph_TIM1
#define KEY_TIME TIM1
#define KEY_TIME_NVIC_IRQChannel TIM1_UP_IRQn

#define Key_Eliminate_Time 2
#define Key_Double_Time 30
#define Key_Long_Press_time 50

#define Key_Command_Click 0x0001
#define Key_Command_Double 0x0002
#define Key_Command_Longpress 0x0004

extern uint8_t Key_Long_Press_Flag;

typedef enum
{
    Key_s1,
    Key_s2,
    Key_s3,
    Key_s4
} Key_Name_Typedef;

typedef enum
{
    Key_State_Idle,
    Key_State_Eliminate_jitter_Down,
    Key_State_Confirm_Down,
    Key_State_Wait_Second,
    Key_State_Doubnle_Wait,
    Key_State_Click,
    Key_State_Long_press_Confirm
} Key_Stat_type;

typedef struct Botton_I
{
    Key_Stat_type Key_State;
    uint8_t Key_Physical_State;
    uint16_t Key_State_Time_Tick;
    uint8_t Key_ID;
    uint8_t Key_Double_Flag;
    uint8_t Key_Long_press_Flag;
} Key_Information_Type;

void Key_Init(void);
uint16_t Key_Get_Command(void);
void Key_Tick(void);
Key_Information_Type *Get_KEY_State(void);

#endif
