#include "ST7789.h"



//static uint16_t Back_Color; // 汉字背景颜色
//static uint16_t Pen_Color;  // 汉字颜色
//// 发送8位数据为命令
void ST7_SendCommand(uint8_t Command)
{
    TFT_DC(0); // 切换为命令
//               while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) != SET);
     uint16_t retrun_time = 0;
     while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) != SET && retrun_time <= 2000)
     retrun_time++;
    SPI_I2S_SendData(SPI1, Command);
}
// 发送8位数据
void ST7_Send_8Data(uint8_t Data)
{
    TFT_DC(1); // 切换为数据
//    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) != SET);
    uint16_t retrun_time = 0;
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) != SET && retrun_time <= 2000)
    retrun_time++;
    SPI_I2S_SendData(SPI1, Data);
}
// 发送16位数据操作一个像素点
void ST7_Send_16Data(uint16_t Data)
{
    ST7_Send_8Data(Data>>8);
    ST7_Send_8Data(Data);
}

void ST7_Init(void)
{
    SPI1_DMA_Configuration(); // 在TFT中提前定义好SPI

    // 定义DC和RET
    //---------------------------------- DC,CS,RST------------------------------------
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    GPIO_ResetBits(GPIOB, GPIO_Pin_10 | GPIO_Pin_11);

    TFT_RST(0);
    for (int i = 0; i < 2000; i++)
        __NOP();
    TFT_RST(1);
    for (int i = 0; i < 2000; i++)
        __NOP();

    ST7_SendCommand(0x36);
    ST7_Send_8Data(0x00);

    ST7_SendCommand(0x3A);
    ST7_Send_8Data(0x05);

    ST7_SendCommand(0xB2);
    ST7_Send_8Data(0x0C);
    ST7_Send_8Data(0x0C);
    ST7_Send_8Data(0x00);
    ST7_Send_8Data(0x33);
    ST7_Send_8Data(0x33);

    ST7_SendCommand(0xB7);
    ST7_Send_8Data(0x35);

    ST7_SendCommand(0xBB);
    ST7_Send_8Data(0x19);

    ST7_SendCommand(0xC0);
    ST7_Send_8Data(0x2C);

    ST7_SendCommand(0xC2);
    ST7_Send_8Data(0x01);

    ST7_SendCommand(0xC3);
    ST7_Send_8Data(0x12);

    ST7_SendCommand(0xC4);
    ST7_Send_8Data(0x20);

    ST7_SendCommand(0xC6);
    ST7_Send_8Data(0x0F);

    ST7_SendCommand(0xD0);
    ST7_Send_8Data(0xA4);
    ST7_Send_8Data(0xA1);

    ST7_SendCommand(0xE0);
    ST7_Send_8Data(0xD0);
    ST7_Send_8Data(0x04);
    ST7_Send_8Data(0x0D);
    ST7_Send_8Data(0x11);
    ST7_Send_8Data(0x13);
    ST7_Send_8Data(0x2B);
    ST7_Send_8Data(0x3F);
    ST7_Send_8Data(0x54);
    ST7_Send_8Data(0x4C);
    ST7_Send_8Data(0x18);
    ST7_Send_8Data(0x0D);
    ST7_Send_8Data(0x0B);
    ST7_Send_8Data(0x1F);
    ST7_Send_8Data(0x23);

    ST7_SendCommand(0xE1);
    ST7_Send_8Data(0xD0);
    ST7_Send_8Data(0x04);
    ST7_Send_8Data(0x0C);
    ST7_Send_8Data(0x11);
    ST7_Send_8Data(0x13);
    ST7_Send_8Data(0x2C);
    ST7_Send_8Data(0x3F);
    ST7_Send_8Data(0x44);
    ST7_Send_8Data(0x51);
    ST7_Send_8Data(0x2F);
    ST7_Send_8Data(0x1F);
    ST7_Send_8Data(0x1F);
    ST7_Send_8Data(0x20);
    ST7_Send_8Data(0x23);

    ST7_SendCommand(0x21);

    ST7_SendCommand(0x11);
    for (int i = 0; i < 5000; i++)
        __NOP();

    ST7_SendCommand(0x29); // 开启显示
}

// 显示区域设置函数
void ST7_SetCursor(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
    ST7_SendCommand(0x2a); // 发送8位数据为命令
    ST7_Send_16Data(x1);
    ST7_Send_16Data(x2);

    ST7_SendCommand(0x2b);
    ST7_Send_16Data(y1);
    ST7_Send_16Data(y2);

    ST7_SendCommand(0x2C); // 发送输入数据命令
}

uint8_t TFT_Line_Buff[480]; // 一行的缓冲区
//清屏
void ST7_Clear(uint16_t color)
{
    uint16_t BUFF_i;
     for(BUFF_i = 0;BUFF_i < 480;BUFF_i += 2){
         TFT_Line_Buff[BUFF_i] = color>>8;
         TFT_Line_Buff[BUFF_i+1] = color;//把每行的每个像素都使用颜色填满
     }
     ST7_SetCursor(0, 0, TFT_Width,TFT_High); // 设置显示区域为全屏
     for(BUFF_i  = 0;BUFF_i < 320;BUFF_i ++){
		 TFT_DC(1);
         SPI1_DMA_Send(TFT_Line_Buff,480);
     }
}

void ST7_ShowPoint(uint16_t x,uint16_t y,uint16_t Color){
    ST7_SetCursor(x,y,x,y);
    ST7_Send_16Data(Color);
}

// void ST7_
void ST7789_Show_SimpleImage(uint16_t x1,uint16_t y1,uint16_t wide,uint16_t high,uint16_t color,const uint8_t *NoBackImage)
{
    ST7_SetCursor(x1,y1,wide+x1-1,high+y1-1);//操作范围
	uint16_t Temp_Image_j,Byte_TI;
	uint16_t Data_Qu;
	Data_Qu = (high*wide)/8;
	for(Temp_Image_j = 0;Temp_Image_j<Data_Qu;Temp_Image_j++)
	{
        for(Byte_TI = 0;Byte_TI<8;Byte_TI++)
		{
            if((NoBackImage[Temp_Image_j] & (0x01<<Byte_TI))>0){
                ST7_Send_16Data(color);//点亮该像素
				
            }
            else{
                ST7_Send_16Data(ST7_BACK_COLOR);//暂时使用黑色为背景
            }
//			Delay_ms(1);
        }
    }
}

uint32_t ST7789_Pow(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;	//结果默认为1
	while (Y --)			//累乘Y次
	{
		Result *= X;		//每次把X累乘到结果上
	}
	return Result;
}

void ST7789_ShowChar(uint16_t X, uint16_t Y, char Char, uint16_t Color)
{
 	ST7789_Show_SimpleImage(X, Y, 16, 32, Color,TFT_16x32[Char - ' ']);
}

 void ST7789_ShowString(uint16_t X, uint16_t Y, char *String, uint16_t Color)
{
	uint16_t i = 0;
	char SingleChar[5];
	uint8_t CharLength = 0;
	uint16_t XOffset = 0;
	uint16_t pIndex;
	
	while (String[i] != '\0')	//遍历字符串
	{
		
#ifdef ST7789_CHARSET_UTF8						//定义字符集为UTF8
		/*此段代码的目的是，提取UTF8字符串中的一个字符，转存到SingleChar子字符串中*/
		/*判断UTF8编码第一个字节的标志位*/
		if ((String[i] & 0x80) == 0x00)			//第一个字节为0xxxxxxx
		{
			CharLength = 1;						//字符为1字节
			SingleChar[0] = String[i ++];		//将第一个字节写入SingleChar第0个位置，随后i指向下一个字节
			SingleChar[1] = '\0';				//为SingleChar添加字符串结束标志位
		}
		else if ((String[i] & 0xE0) == 0xC0)	//第一个字节为110xxxxx
		{
			CharLength = 2;						//字符为2字节
			SingleChar[0] = String[i ++];		//将第一个字节写入SingleChar第0个位置，随后i指向下一个字节
			if (String[i] == '\0') {break;}		//意外情况，跳出循环，结束显示
			SingleChar[1] = String[i ++];		//将第二个字节写入SingleChar第1个位置，随后i指向下一个字节
			SingleChar[2] = '\0';				//为SingleChar添加字符串结束标志位
		}
		else if ((String[i] & 0xF0) == 0xE0)	//第一个字节为1110xxxx
		{
			CharLength = 3;						//字符为3字节
			SingleChar[0] = String[i ++];
			if (String[i] == '\0') {break;}
			SingleChar[1] = String[i ++];
			if (String[i] == '\0') {break;}
			SingleChar[2] = String[i ++];
			SingleChar[3] = '\0';
		}
		else if ((String[i] & 0xF8) == 0xF0)	//第一个字节为11110xxx
		{
			CharLength = 4;						//字符为4字节
			SingleChar[0] = String[i ++];
			if (String[i] == '\0') {break;}
			SingleChar[1] = String[i ++];
			if (String[i] == '\0') {break;}
			SingleChar[2] = String[i ++];
			if (String[i] == '\0') {break;}
			SingleChar[3] = String[i ++];
			SingleChar[4] = '\0';
		}
		else
		{
			i ++;			//意外情况，i指向下一个字节，忽略此字节，继续判断下一个字节
			continue;
		}
#endif
		
#ifdef OLED_CHARSET_GB2312						//定义字符集为GB2312
		/*此段代码的目的是，提取GB2312字符串中的一个字符，转存到SingleChar子字符串中*/
		/*判断GB2312字节的最高位标志位*/
		if ((String[i] & 0x80) == 0x00)			//最高位为0
		{
			CharLength = 1;						//字符为1字节
			SingleChar[0] = String[i ++];		//将第一个字节写入SingleChar第0个位置，随后i指向下一个字节
			SingleChar[1] = '\0';				//为SingleChar添加字符串结束标志位
		}
		else									//最高位为1
		{
			CharLength = 2;						//字符为2字节
			SingleChar[0] = String[i ++];		//将第一个字节写入SingleChar第0个位置，随后i指向下一个字节
			if (String[i] == '\0') {break;}		//意外情况，跳出循环，结束显示
			SingleChar[1] = String[i ++];		//将第二个字节写入SingleChar第1个位置，随后i指向下一个字节
			SingleChar[2] = '\0';				//为SingleChar添加字符串结束标志位
		}
#endif
		
		/*显示上述代码提取到的SingleChar*/
		if (CharLength == 1)	//如果是单字节字符
		{
			/*使用OLED_ShowChar显示此字符*/
			ST7789_ShowChar(X + XOffset, Y, SingleChar[0], Color);
			XOffset += 16;
		}
		else					//否则，即多字节字符
		{
			/*遍历整个字模库，从字模库中寻找此字符的数据*/
			/*如果找到最后一个字符（定义为空字符串），则表示字符未在字模库定义，停止寻找*/
			for (pIndex = 0; strcmp(ST7789_32x32[pIndex].Index, "") != 0; pIndex ++)
			{
				/*找到匹配的字符*/
				if (strcmp(ST7789_32x32[pIndex].Index, SingleChar) == 0)
				{
					break;		//跳出循环，此时pIndex的值为指定字符的索引
				}
			}
				/*将字模库OLED_CF16x16的指定数据以16*16的图像格式显示*/
				ST7789_Show_SimpleImage(X + XOffset, Y, 32, 32,Color, ST7789_32x32[pIndex].Data);
				XOffset += 32;	
		}
	}
}

void ST7789_ShowNum(uint16_t X, uint16_t Y, uint32_t Number, uint8_t Length, uint16_t Color)
{
	uint8_t i;
	for (i = 0; i < Length; i++)		//遍历数字的每一位							
	{
		/*调用OLED_ShowChar函数，依次显示每个数字*/
		/*Number / OLED_Pow(10, Length - i - 1) % 10 可以十进制提取数字的每一位*/
		/*+ '0' 可将数字转换为字符格式*/
		ST7789_ShowChar(X + i * 16, Y, Number / ST7789_Pow(10, Length - i - 1) % 10 + '0', Color);
	}
}
void ST7789_ShowSignedNum(uint16_t X, uint16_t Y, int32_t Number, uint8_t Length, uint16_t Color)
{
	uint8_t i;
	uint32_t Number1;
	
	if (Number >= 0)						//数字大于等于0
	{
		ST7789_ShowChar(X, Y, '+', Color);	//显示+号
		Number1 = Number;					//Number1直接等于Number
	}
	else									//数字小于0
	{
		ST7789_ShowChar(X, Y, '-', Color);	//显示-号
		Number1 = -Number;					//Number1等于Number取负
	}
	
	for (i = 0; i < Length; i++)			//遍历数字的每一位								
	{
		/*调用OLED_ShowChar函数，依次显示每个数字*/
		/*Number1 / OLED_Pow(10, Length - i - 1) % 10 可以十进制提取数字的每一位*/
		/*+ '0' 可将数字转换为字符格式*/
		ST7789_ShowChar(X + (i + 1) * ST7789_FontSize, Y, Number1 / ST7789_Pow(10, Length - i - 1) % 10 + '0', Color);
	}
}
void ST7789_ShowHexNum(uint16_t X, uint16_t Y, uint32_t Number, uint8_t Length, uint16_t Color)
{
	uint8_t i, SingleNumber;
	for (i = 0; i < Length; i++)		//遍历数字的每一位
	{
		/*以十六进制提取数字的每一位*/
		SingleNumber = Number / ST7789_Pow(16, Length - i - 1) % 16;
		
		if (SingleNumber < 10)			//单个数字小于10
		{
			/*调用OLED_ShowChar函数，显示此数字*/
			/*+ '0' 可将数字转换为字符格式*/
			ST7789_ShowChar(X + i * ST7789_FontSize, Y, SingleNumber + '0', Color);
		}
		else							//单个数字大于10
		{
			/*调用OLED_ShowChar函数，显示此数字*/
			/*+ 'A' 可将数字转换为从A开始的十六进制字符*/
			ST7789_ShowChar(X + i * ST7789_FontSize, Y, SingleNumber - 10 + 'A', Color);
		}
	}
}

void ST7789_ShowBinNum(uint16_t X, uint16_t Y, uint32_t Number, uint8_t Length, uint16_t Color)
{
	uint8_t i;
	for (i = 0; i < Length; i++)		//遍历数字的每一位	
	{
		/*调用OLED_ShowChar函数，依次显示每个数字*/
		/*Number / OLED_Pow(2, Length - i - 1) % 2 可以二进制提取数字的每一位*/
		/*+ '0' 可将数字转换为字符格式*/
		ST7789_ShowChar(X + i * ST7789_FontSize, Y, Number / ST7789_Pow(2, Length - i - 1) % 2 + '0', Color);
	}
}
void ST7789_ShowFloatNum(uint16_t X, uint16_t Y, double Number, uint8_t IntLength, uint8_t FraLength,uint16_t Color)
{
	uint32_t PowNum, IntNum, FraNum;
	
	if (Number >= 0)						//数字大于等于0
	{
		ST7789_ShowChar(X, Y, '+', Color);	//显示+号
	}
	else									//数字小于0
	{
		ST7789_ShowChar(X, Y, '-', Color);	//显示-号
		Number = -Number;					//Number取负
	}
	
	/*提取整数部分和小数部分*/
	IntNum = Number;						//直接赋值给整型变量，提取整数
	Number -= IntNum;						//将Number的整数减掉，防止之后将小数乘到整数时因数过大造成错误
	PowNum = ST7789_Pow(10, FraLength);		//根据指定小数的位数，确定乘数
	FraNum = round(Number * PowNum);		//将小数乘到整数，同时四舍五入，避免显示误差
	IntNum += FraNum / PowNum;				//若四舍五入造成了进位，则需要再加给整数
	
	/*显示整数部分*/
	ST7789_ShowNum(X + ST7789_FontSize, Y, IntNum, IntLength, Color);
	
	/*显示小数点*/
	ST7789_ShowChar(X + (IntLength + 1) * ST7789_FontSize, Y, '.', Color);
	
	/*显示小数部分*/
	ST7789_ShowNum(X + (IntLength + 2) * ST7789_FontSize, Y, FraNum, FraLength, Color);
}
void ST7789_Printf(uint16_t X, uint16_t Y,uint16_t Color, char *format, ...)
{
	char String[256];						//定义字符数组
	va_list arg;							//定义可变参数列表数据类型的变量arg
	va_start(arg, format);					//从format开始，接收参数列表到arg变量
	vsprintf(String, format, arg);			//使用vsprintf打印格式化字符串和参数列表到字符数组中
	va_end(arg);							//结束变量arg
	ST7789_ShowString(X, Y, String, Color);//OLED显示字符数组（字符串）
}
