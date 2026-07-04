#ifndef __KEY_H
#define __KEY_H



/*********************参数宏定义*********************/


/*********************END**********************/


/*********************接口层**********************/

#define Key_quantity 2              				// 按键数量

#define KEY_GPIO_RCC  RCC_APB2Periph_GPIOB			//按键时钟
#define KEY_GPIO_PORT  GPIOB						//按键所在组

#define KEY0_GPIO_PIN  GPIO_Pin_3
#define KEY1_GPIO_PIN  GPIO_Pin_4
//#define KEY2_GPIO_PIN  GPIO_Pin_14
//#define KEY3_GPIO_PIN  GPIO_Pin_15


/*********************结束**********************/

#define KEY_TIME_CLOCK RCC_APB2Periph_TIM1
#define KEY_TIME   TIM1
#define KEY_TIME_NVIC_IRQChannel TIM1_UP_IRQn

#define Key_Eliminate_Time 2         // 消抖时间
#define Key_Double_Time 30           // 双击间隔最长时间
#define Key_Long_Press_time 50      // 长按最短触发时间

#define Key_Command_Click 0x0001     // 按键命令——单击
#define Key_Command_Double 0x0002    // 双击
#define Key_Command_Longpress 0x0004 // 长按

extern uint8_t Key_Long_Press_Flag;

// 按键名称
typedef enum
{
    Key_s1,
    Key_s2,
    Key_s3,
    Key_s4
} Key_Name_Typedef;

// 按键出现的状态
typedef enum
{
    Key_State_Idle,                  // 按键空闲
    Key_State_Eliminate_jitter_Down, // 按下消抖
    Key_State_Confirm_Down,          // 确认按下
    Key_State_Wait_Second,           // 等待第二次按下
    Key_State_Doubnle_Wait,          // 双击待松手
    Key_State_Click,                 // 确认单击
    Key_State_Long_press_Confirm     // 确认长按

} Key_Stat_type;

//由于长按比较特殊。故采用长按标志位来展示长按命令。
//按键结构体储存按键所有信息
typedef struct Botton_I
{
    Key_Stat_type Key_State;      // 按键当前命令状态
    uint8_t Key_Physical_State;   // 案件当前物理状态
    uint16_t Key_State_Time_Tick; // 计数器
    uint8_t Key_ID;               // 按键ID（用于回调函数识别按键）
    uint8_t Key_Double_Flag;      // 双击标志位
    uint8_t Key_Long_press_Flag;  // 长按标志位

} Key_Information_Type;

void Key_Init(void);
uint16_t Key_Get_Command(void);
void Key_Tick(void);
Key_Information_Type *Get_KEY_State(void);

#endif
