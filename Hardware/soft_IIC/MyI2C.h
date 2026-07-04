#ifndef __MYI2C_H
#define __MYI2C_H

#include "stm32f10x.h"                  // Device header
#include "Delay.h"



#define IIC_SCL_PORT                GPIOB
#define IIC_SCL_PIN                 GPIO_Pin_15
#define IIC_SCL_CLOCK               RCC_APB2Periph_GPIOB


#define IIC_SDA_CLOCK               RCC_APB2Periph_GPIOB
#define IIC_SDA_PORT                GPIOB
#define IIC_SDA_PIN                 GPIO_Pin_14



void MyI2C_Init(void);
void MyI2C_Start(void);
void MyI2C_Stop(void);
void MyI2C_SendByte(uint8_t Byte);
uint8_t MyI2C_ReceiveByte(void);
void MyI2C_SendAck(uint8_t AckBit);
uint8_t MyI2C_ReceiveAck(void);

#endif
