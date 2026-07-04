#ifndef __ST7789_H
#define __ST7789_H

#include "DMA.h"
#include "ST7789_Data.h"
#include "stm32f10x.h"                  // Device header
#include <string.h>
#include <math.h>
#include <stdio.h>
#include <stdarg.h>

#define ST7_BACK_COLOR BLACK
#define ST7789_FontSize 16  //单个字符尺寸

#define TFT_High  320
#define TFT_Width 240
#define TFT_16x16 16
#define TFT_32x32 32
#define TFT_8x16  8

#define TFT_DC(x) GPIO_WriteBit(GPIOB, GPIO_Pin_10, (BitAction)x)
#define TFT_RST(x) GPIO_WriteBit(GPIOB, GPIO_Pin_11, (BitAction)x)

// 画笔颜色
#define WHITE 0xFFFF
#define BLACK 0x0000
#define BLUE 0x001F
#define BRED 0XF81F
#define GRED 0XFFE0
#define GBLUE 0X07FF
#define RED 0xF800
#define MAGENTA 0xF81F
#define GREEN 0x07E0
#define CYAN 0x7FFF
#define YELLOW 0xFFE0
#define BROWN 0XBC40
#define BRRED 0XFC07
#define GRAY 0X8430

void ST7_Init(void);

void ST7_SendCommand(uint8_t Command); // 发送8位数据为命令
void ST7_Send_16Data(uint16_t Data);
void ST7_Send_8Data(uint8_t Data);
void ST7_SetCursor(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2);
void ST7_Clear(uint16_t color);
void ST7_ShowPoint(uint16_t x,uint16_t y,uint16_t Color);
void ST7789_Show_SimpleImage(uint16_t x1,uint16_t y1,uint16_t wide,uint16_t high,uint16_t color,const uint8_t *NoBackImage);
uint32_t ST7789_Pow(uint32_t X, uint32_t Y);

void ST7789_ShowChar(uint16_t X, uint16_t Y, char Char, uint16_t Color);

 void ST7789_ShowString(uint16_t X, uint16_t Y, char *String, uint16_t Color);
void ST7789_ShowSignedNum(uint16_t X, uint16_t Y, int32_t Number, uint8_t Length, uint16_t Color);
void ST7789_ShowBinNum(uint16_t X, uint16_t Y, uint32_t Number, uint8_t Length, uint16_t Color);
void ST7789_ShowFloatNum(uint16_t X, uint16_t Y, double Number, uint8_t IntLength, uint8_t FraLength,uint16_t Color);
void ST7789_Printf(uint16_t X, uint16_t Y,uint16_t Color, char *format, ...);

#endif



