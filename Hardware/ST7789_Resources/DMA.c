#include "DMA.h"
#include "stm32f10x.h"                  // Device header

/**
 * @brief SPI1和DMA配置函数
 * 配置SPI1使用DMA进行数据发送和接收
 * SPI1引脚: SCK - PA5, MOSI - PA7, MISO - PA6
 * DMA通道: SPI1_TX - DMA1_Channel3, SPI1_RX - DMA1_Channel2
 */
void SPI1_DMA_Configuration(void) {
    GPIO_InitTypeDef GPIO_InitStructure;
    SPI_InitTypeDef SPI_InitStructure;
    DMA_InitTypeDef DMA_InitStructure;
    
    // 使能外设时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_SPI1 | RCC_APB2Periph_AFIO, ENABLE);
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);
    
    // 配置SPI1引脚
    // SCK - PA5, MOSI - PA7 推挽复用输出
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    // MISO - PA6 浮空输入
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    // 配置SPI1
    SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;  // 全双工模式
    SPI_InitStructure.SPI_Mode = SPI_Mode_Master;                     // 主机模式
    SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;                 // 8位数据
    SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;                       // 时钟极性，根据外设调整
    SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;                      // 时钟相位，根据外设调整
    SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;                         // 软件控制片选
    SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_2; // 分频，72MHz/2=36MHz
    SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;                // 高位在前
    SPI_InitStructure.SPI_CRCPolynomial = 7;                          // CRC多项式，不使用CRC时随意
    SPI_Init(SPI1, &SPI_InitStructure);
    
    // 配置DMA1通道3用于SPI1发送
    DMA_DeInit(DMA1_Channel3);
    DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&SPI1->DR;    // 外设地址：SPI1数据寄存器
    DMA_InitStructure.DMA_MemoryBaseAddr = 0;                          // 内存地址将在传输时设置
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralDST;                 // 方向：内存到外设
    DMA_InitStructure.DMA_BufferSize = 0;                              // 缓冲区大小将在传输时设置
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;   // 外设地址不递增
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;            // 内存地址递增
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte; // 外设数据宽度：8位
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;     // 内存数据宽度：8位
    DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;                      // 正常模式，非循环
    DMA_InitStructure.DMA_Priority = DMA_Priority_High;                // 高优先级
    DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;                       // 非内存到内存模式
    DMA_Init(DMA1_Channel3, &DMA_InitStructure);
    
    // 配置DMA1通道2用于SPI1接收
    DMA_DeInit(DMA1_Channel2);
    DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&SPI1->DR;    // 外设地址：SPI1数据寄存器
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;                 // 方向：外设到内存
    DMA_Init(DMA1_Channel2, &DMA_InitStructure);
    
    // 使能SPI1的DMA发送和接收
    SPI_I2S_DMACmd(SPI1, SPI_I2S_DMAReq_Tx, ENABLE);
    SPI_I2S_DMACmd(SPI1, SPI_I2S_DMAReq_Rx, ENABLE);
    
    // 使能SPI1
    SPI_Cmd(SPI1, ENABLE);
}

/**
 * @brief 使用DMA通过SPI1发送数据
 * @param tx_buf 发送数据缓冲区指针
 * @param len 发送数据长度
 */
void SPI1_DMA_Send(uint8_t *tx_buf, uint16_t len) {
    // 关闭DMA通道，准备配置
    DMA_Cmd(DMA1_Channel3, DISABLE);
    
    // 设置发送缓冲区地址和长度
    DMA1_Channel3->CMAR = (uint32_t)tx_buf;
    DMA1_Channel3->CNDTR = len;
    
    // 清除DMA发送完成标志
    DMA_ClearFlag(DMA1_FLAG_TC3);
    
    // 启动DMA发送
    DMA_Cmd(DMA1_Channel3, ENABLE);
    
    // 等待DMA发送完成
    while(DMA_GetFlagStatus(DMA1_FLAG_TC3) == RESET);
}

/**
 * @brief 使用DMA通过SPI1接收数据
 * @param rx_buf 接收数据缓冲区指针
 * @param len 接收数据长度
 */
void SPI1_DMA_Receive(uint8_t *rx_buf, uint16_t len) {
    // 关闭DMA通道，准备配置
    DMA_Cmd(DMA1_Channel2, DISABLE);
    
    // 设置接收缓冲区地址和长度
    DMA1_Channel2->CMAR = (uint32_t)rx_buf;
    DMA1_Channel2->CNDTR = len;
    
    // 清除DMA接收完成标志
    DMA_ClearFlag(DMA1_FLAG_TC2);
    
    // 启动DMA接收
    DMA_Cmd(DMA1_Channel2, ENABLE);
    
    // 等待DMA接收完成
    while(DMA_GetFlagStatus(DMA1_FLAG_TC2) == RESET);
}

/**
 * @brief 使用DMA通过SPI1同时发送和接收数据
 * @param tx_buf 发送数据缓冲区指针
 * @param rx_buf 接收数据缓冲区指针
 * @param len 数据长度
 */
void SPI1_DMA_TransmitReceive(uint8_t *tx_buf, uint8_t *rx_buf, uint16_t len) {
    // 关闭DMA通道
    DMA_Cmd(DMA1_Channel2, DISABLE);
    DMA_Cmd(DMA1_Channel3, DISABLE);
    
    // 设置缓冲区地址和长度
    DMA1_Channel2->CMAR = (uint32_t)rx_buf;
    DMA1_Channel2->CNDTR = len;
    DMA1_Channel3->CMAR = (uint32_t)tx_buf;
    DMA1_Channel3->CNDTR = len;
    
    // 清除标志
    DMA_ClearFlag(DMA1_FLAG_TC2 | DMA1_FLAG_TC3);
    
    // 启动DMA接收和发送
    DMA_Cmd(DMA1_Channel2, ENABLE);
    DMA_Cmd(DMA1_Channel3, ENABLE);
    
    // 等待传输完成
    while(DMA_GetFlagStatus(DMA1_FLAG_TC2) == RESET || 
          DMA_GetFlagStatus(DMA1_FLAG_TC3) == RESET);
}
