#ifndef __BMP_H
#define __BMP_H

#include "MyI2C.h"
#include "stm32f10x.h" 

typedef struct {
  float temp;  // ÎÂ¶È(¡æ)
  float press; // Ñ¹Á¦(Pa)
} BMP280_DataTypedef;


void BMP_Init(void);
uint8_t BMP_GetID(void);
uint8_t BMP_ReadReg(uint8_t RegAddress);
void BMP280_ReadPriData(uint32_t *Pre_data,uint32_t *Tim_data);
uint8_t BMP280_ReadData(BMP280_DataTypedef *data);

#endif
