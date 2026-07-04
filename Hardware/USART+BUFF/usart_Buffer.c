/**
 * @file    usart_Buffer.c
 * @brief   串口驱动（含中断接收缓冲区和指令解析）
 */
#include "usart_Buffer.h"

volatile uint8_t RxData[200];  /* 串口接收环形缓冲区 */
volatile uint8_t Read_Index;   /* 缓冲区读指针 */
volatile uint8_t Write_Index;  /* 缓冲区写指针 */

/**
 * @brief   USART1初始化（PA9-TX, PA10-RX）
 * @note    波特率9600，8位数据位，1位停止位，无校验，使能接收中断
 */
void usart_1_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);  /* 使能USART1时钟 */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);    /* 使能GPIOA时钟 */
	
	/* 配置PA9为复用推挽输出（TX） */
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	/* 配置PA10为上拉输入（RX） */
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	/* 配置USART参数 */
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate = 9600;                    /* 波特率 */
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;  /* 无硬件流控 */
	USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;  /* 收发模式 */
	USART_InitStructure.USART_Parity = USART_Parity_No;          /* 无校验 */
	USART_InitStructure.USART_StopBits = USART_StopBits_1;       /* 1位停止位 */
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;  /* 8位数据位 */
	USART_Init(USART1, &USART_InitStructure);
	
	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);  /* 使能接收中断 */
	
	/* 配置NVIC */
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);
	
	USART_Cmd(USART1, ENABLE);  /* 使能USART1 */
}

/**
 * @brief   USART2初始化（PA2-TX, PA3-RX）
 * @note    波特率9600，8位数据位，1位停止位，无校验，使能接收中断
 */
void usart_2_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);  /* 使能USART2时钟 */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);    /* 使能GPIOA时钟 */
	
	/* 配置PA2为复用推挽输出（TX） */
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	/* 配置PA3为上拉输入（RX） */
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	/* 配置USART参数 */
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate = 9600;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_Init(USART2, &USART_InitStructure);
	
	USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);  /* 使能接收中断 */
	
	/* 配置NVIC */
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);
	
	USART_Cmd(USART2, ENABLE);  /* 使能USART2 */
}

/**
 * @brief   USART3初始化（PB10-TX, PB11-RX）
 * @note    波特率9600，8位数据位，1位停止位，无校验，使能接收中断
 */
void usart_3_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStrue;
	USART_InitTypeDef USART_InitStrue;
	NVIC_InitTypeDef NVIC_InitStrue;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);
	USART_DeInit(USART3);
	
	GPIO_InitStrue.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStrue.GPIO_Pin = GPIO_Pin_10;
	GPIO_InitStrue.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStrue);
	
	GPIO_InitStrue.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStrue.GPIO_Pin = GPIO_Pin_11;
	GPIO_Init(GPIOB, &GPIO_InitStrue);
	
	USART_InitStrue.USART_BaudRate = 9600;
	USART_InitStrue.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStrue.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
	USART_InitStrue.USART_Parity = USART_Parity_No;
	USART_InitStrue.USART_StopBits = USART_StopBits_1;
	USART_InitStrue.USART_WordLength = USART_WordLength_8b;
	USART_Init(USART3, &USART_InitStrue);
	
	USART_Cmd(USART3, ENABLE);
	USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);
	
	NVIC_InitStrue.NVIC_IRQChannel = USART3_IRQn;
	NVIC_InitStrue.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStrue.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStrue.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStrue);
}
void Serial_SendByte(USART_TypeDef *USARTx, uint8_t Byte)
{
	USART_SendData(USARTx, Byte);
	while (USART_GetFlagStatus(USARTx, USART_FLAG_TXE) == RESET);
}
void USART1_IRQHandler(void)
{
	if (USART_GetITStatus(USART1, USART_IT_RXNE) == SET)
	{
		RxData[Write_Index] = USART_ReceiveData(USART1);
		Serial_SendByte(USART1, RxData[Write_Index]);
		USART_ClearITPendingBit(USART1, USART_IT_RXNE);
	}
}

void USART2_IRQHandler(void)
{
	if (USART_GetITStatus(USART2, USART_IT_RXNE) == SET)
	{
		RxData[Write_Index] = USART_ReceiveData(USART2);
		Serial_SendByte(USART2, RxData[Write_Index]);
		USART_ClearITPendingBit(USART2, USART_IT_RXNE);
	}
}

void USART3_IRQHandler(void)
{
	if (USART_GetITStatus(USART3, USART_IT_RXNE) == SET)
	{
		RxData[Write_Index] = USART_ReceiveData(USART3);
		Serial_SendByte(USART3, RxData[Write_Index]);
		USART_ClearITPendingBit(USART3, USART_IT_RXNE);
	}
}
/**
 * @brief   串口发送数组
 * @param   USARTx  串口外设指针
 * @param   Array   数组首地址
 * @param   Length  数组长度
 */
void Serial_SendArray(USART_TypeDef *USARTx, uint8_t *Array, uint16_t Length)
{
	uint16_t i;
	for (i = 0; i < Length; i++)
	{
		Serial_SendByte(USARTx, Array[i]);
	}
}

/**
 * @brief   串口发送浮点数（4字节二进制）
 * @param   USARTx  串口外设指针
 * @param   F_Data  浮点数
 */
void Serial_SendFloatData(USART_TypeDef *USARTx, float F_Data)
{
	uint8_t F_Buff[4];
	memcpy(F_Buff, &F_Data, sizeof(float));
	Serial_SendArray(USARTx, F_Buff, 4);
}

/**
 * @brief   串口发送字符串
 * @param   USARTx  串口外设指针
 * @param   String  字符串首地址
 */
void Serial_SendString(USART_TypeDef *USARTx, char *String)
{
	uint8_t i;
	for (i = 0; String[i] != '\0'; i++)
	{
		Serial_SendByte(USARTx, String[i]);
	}
}

/**
 * @brief   幂运算（内部使用）
 * @param   X       底数
 * @param   Y       指数
 * @return  X^Y
 */
uint32_t Serial_Pow(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;
	while (Y--)
	{
		Result *= X;
	}
	return Result;
}

/**
 * @brief   串口发送数字（十进制）
 * @param   USARTx  串口外设指针
 * @param   Number  数字（0~4294967295）
 * @param   Length  数字长度
 */
void Serial_SendNumber(USART_TypeDef *USARTx, uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for (i = 0; i < Length; i++)
	{
		Serial_SendByte(USARTx, Number / Serial_Pow(10, Length - i - 1) % 10 + '0');
	}
}


/* 指令解析相关定义 */
#define COMMAND_MIN_LENGTH 4    /* 指令最小长度（包头+长度+数据+校验） */
#define BUFFER_SIZE 128         /* 指令缓冲区大小 */

uint8_t buffer[BUFFER_SIZE];   /* 指令环形缓冲区 */
uint8_t readIndex = 0;         /* 缓冲区读指针 */
uint8_t writeIndex = 0;        /* 缓冲区写指针 */

/**
 * @brief   增加读指针
 * @param   length  要增加的长度
 */
void Command_AddReadIndex(uint8_t length)
{
	readIndex += length;
	readIndex %= BUFFER_SIZE;
}

/**
 * @brief   读取缓冲区数据（支持循环读取）
 * @param   i   数据索引
 * @return  数据值
 */
uint8_t Command_Read(uint8_t i)
{
	uint8_t index = i % BUFFER_SIZE;
	return buffer[index];
}

/**
 * @brief   获取缓冲区未处理数据长度
 * @return  未处理数据长度
 */
uint8_t Command_GetLength(void)
{
	return (writeIndex + BUFFER_SIZE - readIndex) % BUFFER_SIZE;
}

/**
 * @brief   获取缓冲区剩余空间
 * @return  剩余空间大小
 */
uint8_t Command_GetRemain(void)
{
	return BUFFER_SIZE - Command_GetLength();
}

/**
 * @brief   向缓冲区写入数据
 * @param   data    数据指针
 * @param   length  数据长度
 * @return  实际写入长度（0表示空间不足）
 */
uint8_t Command_Write(uint8_t *data, uint8_t length)
{
	if (Command_GetRemain() < length)
	{
		return 0;  /* 空间不足，写入失败 */
	}
	
	if (writeIndex + length < BUFFER_SIZE)
	{
		memcpy(buffer + writeIndex, data, length);
		writeIndex += length;
	}
	else
	{
		uint8_t firstLength = BUFFER_SIZE - writeIndex;
		memcpy(buffer + writeIndex, data, firstLength);
		memcpy(buffer, data + firstLength, length - firstLength);
		writeIndex = length - firstLength;
	}
	
	return length;
}

/**
 * @brief   从缓冲区获取一条完整指令
 * @param   command 指令输出缓冲区
 * @return  指令长度（0表示未获取到完整指令）
 * @note    指令格式：[0xAA][长度][数据...][校验和]
 *          校验和 = 包头+长度+数据 的累加和
 */
uint8_t Command_GetCommand(uint8_t *command)
{
	while (1)
	{
		if (Command_GetLength() < COMMAND_MIN_LENGTH)
		{
			return 0;  /* 数据不足，无法组成完整指令 */
		}
		
		if (Command_Read(readIndex) != 0xAA)
		{
			Command_AddReadIndex(1);  /* 不是包头，跳过 */
			continue;
		}
		
		uint8_t length = Command_Read(readIndex + 1);
		if (Command_GetLength() < length)
		{
			return 0;  /* 数据长度不足，等待更多数据 */
		}
		
		/* 计算校验和 */
		uint8_t sum = 0;
		for (uint8_t i = 0; i < length - 1; i++)
		{
			sum += Command_Read(readIndex + i);
		}
		
		if (sum != Command_Read(readIndex + length - 1))
		{
			Command_AddReadIndex(1);  /* 校验失败，跳过 */
			continue;
		}
		
		/* 提取完整指令 */
		for (uint8_t i = 0; i < length; i++)
		{
			command[i] = Command_Read(readIndex + i);
		}
		
		Command_AddReadIndex(length);
		return length;
	}
}



