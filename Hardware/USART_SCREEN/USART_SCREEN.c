#include "USART_SCREEN.h" 
#include "main.h" 
#include "usart_Buffer.h"

//sprintf(TJC_String,
//"Debug.t0.txt=\"data1 = %d\r\ndata2 = %d\"\xff\xff\xff",
//RTC_GetCounter(),RTC_Flag);//使用sprintf，把格式化字符串打印到字符数组
//Serial_SendString(USART1,TJC_String);			//串口发送字符数组（字符串）

void Screen_SendInformation(USART_TypeDef * USARTx,char *format, ...)
{
	char String[512];						//定义字符数组
	va_list arg;							//定义可变参数列表数据类型的变量arg
	va_start(arg, format);					//从format开始，接收参数列表到arg变量
	vsprintf(String, format, arg);			//使用vsprintf打印格式化字符串和参数列表到字符数组中
	va_end(arg);							//结束变量arg
	Serial_SendString(USARTx,String);			//串口发送字符数组（字符串）
}

