#ifndef __DMA_H
#define __DMA_H
#include "stm32f10x.h"


void SPI1_DMA_Configuration(void);
void SPI1_DMA_Send(uint8_t *tx_buf, uint16_t len);
void SPI1_DMA_Receive(uint8_t *rx_buf, uint16_t len);
void SPI1_DMA_TransmitReceive(uint8_t *tx_buf, uint8_t *rx_buf, uint16_t len);

#endif
