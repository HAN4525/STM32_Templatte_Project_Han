#ifndef __USART_BUFFER_H
#define __USART_BUFFER_H
#include "stm32f10x.h"                  // Device header
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
void usart_Init(void);

void usart_1_Init(void);
void usart_2_Init(void);
void usart_3_Init(void);

void Serial_SendByte(USART_TypeDef * USARTx,uint8_t Byte);

uint8_t Serial_GetData(void);
void USART2_IRQHandler(void);
void USART1_IRQHandler(void);
void USART3_IRQHandler(void);
void Serial_Printf(char *format, ...);

void Serial_SendString(USART_TypeDef * USARTx,char *String);

void Serial_SendArray(USART_TypeDef * USARTx,uint8_t *Array, uint16_t Length);

void Serial_SendFloatData(USART_TypeDef * USARTx,float F_Data);

#endif
