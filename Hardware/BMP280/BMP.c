#include "BMP.h"

#define BMP_ADDRESS 0xEC    //读写位为0时，为写入，从机地址融合为0xEC
                            //读写位为1时，为读取，从机地址融合为0xED
// 寄存器地址
#define BMP280_REG_TEMP_MSB 0xFA
#define BMP280_REG_PRESS_MSB 0xF7
#define BMP280_REG_CONFIG 0xF5
#define BMP280_REG_CTRL_MEAS 0xF4
#define BMP280_REG_RESET 0xE0
#define BMP280_REG_ID 0xD0
#define BMP280_REG_CALIB 0x88  // 校准参数起始地址



// 校准参数结构体
typedef struct {
  uint16_t dig_T1;
  int16_t  dig_T2;
  int16_t  dig_T3;
  uint16_t dig_P1;
  int16_t  dig_P2;
  int16_t  dig_P3;
  int16_t  dig_P4;
  int16_t  dig_P5;
  int16_t  dig_P6;
  int16_t  dig_P7;
  int16_t  dig_P8;
  int16_t  dig_P9;
} BMP280_CalibTypeDef;

// 数据结构体

/**
  * 函    数：BMP写寄存器
  * 参    数：RegAddress 寄存器地址，范围：参考BMP手册的寄存器描述
  * 参    数：Data 要写入寄存器的数据，范围：0x00~0xFF
  * 返 回 值：无
  */
void BMP_WriteReg(uint8_t RegAddress, uint8_t Data)
{
	MyI2C_Start();						//I2C起始
	MyI2C_SendByte(BMP_ADDRESS);	//发送从机地址，读写位为0，表示即将写入
	MyI2C_ReceiveAck();					//接收应答
	MyI2C_SendByte(RegAddress);			//发送寄存器地址
	MyI2C_ReceiveAck();					//接收应答
	MyI2C_SendByte(Data);				//发送要写入寄存器的数据
	MyI2C_ReceiveAck();					//接收应答
	MyI2C_Stop();						//I2C终止
}

/**
  * 函    数：BMP读寄存器
  * 参    数：RegAddress 寄存器地址，范围：参考BMP手册的寄存器描述
  * 返 回 值：读取寄存器的数据，范围：0x00~0xFF
  */
//
uint8_t BMP_ReadReg(uint8_t RegAddress)
{
	uint8_t Data;
	
	MyI2C_Start();						//I2C起始
	MyI2C_SendByte(BMP_ADDRESS);	//发送从机地址，读写位为0，表示即将写入
	MyI2C_ReceiveAck();					//接收应答
	MyI2C_SendByte(RegAddress);			//发送寄存器地址
	MyI2C_ReceiveAck();					//接收应答
	
	MyI2C_Start();						//I2C重复起始
	MyI2C_SendByte(BMP_ADDRESS | 0x01);	//发送从机地址，读写位为1，表示即将读取
	MyI2C_ReceiveAck();					//接收应答
	Data = MyI2C_ReceiveByte();			//接收指定寄存器的数据
	MyI2C_SendAck(1);					//发送应答，给从机非应答，终止从机的数据输出
	MyI2C_Stop();						//I2C终止
	
	return Data;
}

/**
  * 函    数：BMP初始化
  * 参    数：无
  * 返 回 值：无
  */
void BMP_Init(void)
{
	MyI2C_Init();									//先初始化底层的I2C
	uint8_t osrs_t = 1;             //Temperature oversampling x 1//温度采样率（0~3）
    uint8_t osrs_p = 1;             //Pressure oversampling x 1//压力采样率（0~3）
    uint8_t osrs_h = 1;             //Humidity oversampling x 1//湿度
    uint8_t mode = 3;               //Normal mode
    uint8_t t_sb = 5;               //Tstandby 1000ms
    uint8_t filter = 0;             //Filter off 
    uint8_t spi3w_en = 0;           //3-wire SPI Disable
    
    uint8_t ctrl_meas_reg = (osrs_t << 5) | (osrs_p << 2) | mode;
    uint8_t config_reg    = (t_sb << 5) | (filter << 2) | spi3w_en;
    uint8_t ctrl_hum_reg  = osrs_h;

    BMP_WriteReg(0xF2,ctrl_hum_reg);
    BMP_WriteReg(0xF4,ctrl_meas_reg);
    BMP_WriteReg(0xF5,config_reg);
}

/**
  * 函    数：BMP获取ID号
  * 参    数：无
  * 返 回 值：BMP的ID号
  */
uint8_t BMP_GetID(void)
{
	return BMP_ReadReg(0xD0);		//返回WHO_AM_I寄存器的值
}

/**
  * 函    数：BMP获取数据
  * 参    数：AccX AccY AccZ 加速度计X、Y、Z轴的数据，使用输出参数的形式返回，范围：-32768~32767
  * 参    数：GyroX GyroY GyroZ 陀螺仪X、Y、Z轴的数据，使用输出参数的形式返回，范围：-32768~32767
  * 返 回 值：无
  */

//static BMP280_CalibTypeDef bmp280_calib;  // 存储校准参数
//读取元数据
void BMP280_ReadPriData(uint32_t *Pre_data,uint32_t *Tim_data) {
	uint8_t buf[6];
	
	for(uint8_t DLD_Temp = 0;DLD_Temp < 6;DLD_Temp ++){
		buf[DLD_Temp] = BMP_ReadReg(0xF7 + 0x01*DLD_Temp);
	}
	*Pre_data = ((uint32_t)buf[0] <<12 )|((uint32_t)buf[1] << 4) |((uint32_t)buf[2] >> 4);
	*Tim_data = ((uint32_t)buf[3] <<12 )|((uint32_t)buf[4] << 4) |((uint32_t)buf[5] >> 4);

}

// 读取温度和压力数据
uint8_t BMP280_ReadData(BMP280_DataTypedef *data) {
	
	uint8_t buf[6];
	
	uint8_t Calib[24];//校准值共12个16进制数字，需要依次读取24次
	int32_t raw_temp, raw_press;
	int32_t t_fine;  // 温度补偿中间值
	//读取原始值
	for(uint8_t DLD_Temp = 0;DLD_Temp < 6;DLD_Temp ++){
		buf[DLD_Temp] = BMP_ReadReg(0xF7 + 0x01*DLD_Temp);
	}
	//读取校准数据值，T有3个，P有9个,先贮存在数组里，后续再次融合
	for(uint8_t Calib_Temp = 0;Calib_Temp<24;Calib_Temp ++){
		Calib[Calib_Temp] = BMP_ReadReg(BMP280_REG_CALIB + 0x01*Calib_Temp);
	}
	BMP280_CalibTypeDef bmp280_calib;
	bmp280_calib.dig_T1 = (Calib[1]<<8)|(Calib[0]);
	bmp280_calib.dig_T2 = (Calib[3]<<8)|(Calib[2]);
	bmp280_calib.dig_T3 = (Calib[5]<<8)|(Calib[4]);
	
	bmp280_calib.dig_P1 = (Calib[7]<<8)|(Calib[6]);
	bmp280_calib.dig_P2 = (Calib[9]<<8)|(Calib[8]);
	bmp280_calib.dig_P3 = (Calib[11]<<8)|(Calib[10]);
	bmp280_calib.dig_P4 = (Calib[13]<<8)|(Calib[12]);
	bmp280_calib.dig_P5 = (Calib[15]<<8)|(Calib[14]);
	bmp280_calib.dig_P6 = (Calib[17]<<8)|(Calib[16]);
	bmp280_calib.dig_P7 = (Calib[19]<<8)|(Calib[18]);
	bmp280_calib.dig_P8 = (Calib[21]<<8)|(Calib[20]);
	bmp280_calib.dig_P9 = (Calib[23]<<8)|(Calib[22]);
	
  // 读取原始数据（压力3字节+温度3字节）

  // 组合原始压力值（20位）
  raw_press = ((uint32_t)buf[0] << 12) | ((uint32_t)buf[1] << 4) | (buf[2] >> 4);
  // 组合原始温度值（20位）
  raw_temp = ((uint32_t)buf[3] << 12) | ((uint32_t)buf[4] << 4) | (buf[5] >> 4);
  
  // 计算温度（公式来自数据手册）
   int32_t var1, var2;
   
   var1 = ((((raw_temp >> 3) - ((int32_t)bmp280_calib.dig_T1 << 1))) * 
          ((int32_t)bmp280_calib.dig_T2)) >> 11;
   var2 = (((((raw_temp >> 4) - ((int32_t)bmp280_calib.dig_T1)) * 
          ((raw_temp >> 4) - ((int32_t)bmp280_calib.dig_T1))) >> 12) * 
          ((int32_t)bmp280_calib.dig_T3)) >> 14;
   t_fine = var1 + var2;
   data->temp = (t_fine * 5 + 128) >> 8;  // 单位：0.01℃，转为℃需除以100
   data->temp /= 100.0f;
   
  // 计算压力（公式来自数据手册）

    signed long int  p_var1,  p_var2;
    unsigned long int p;
//	
//     p_var1 = (((signed long int)t_fine)>>1) - (signed long int)64000;
//     p_var2 = ((( p_var1>>2) * ( p_var1>>2)) >> 11) * ((signed long int)bmp280_calib.dig_P6);
//     p_var2 =  p_var2 + (( p_var1*((signed long int)bmp280_calib.dig_P5))<<1);
//     p_var2 = ( p_var2>>2)+(((signed long int)bmp280_calib.dig_P4)<<16);
//     p_var1 = (((bmp280_calib.dig_P3 * ((( p_var1>>2)*( p_var1>>2)) >> 13)) >>3) + ((((signed long int)bmp280_calib.dig_P2) *  p_var1)>>1))>>18;
//     p_var1 = ((((32768+ p_var1))*((signed long int)bmp280_calib.dig_P1))>>15);
//	 
//    if ( p_var1 == 0)
//    {
//        return 0;
//    }    
//	
//    P = (((unsigned long int)(((signed long int)1048576)-raw_press)-( p_var2>>12)))*3125;
//    if(P<0x80000000)
//    {
//       P = (P << 1) / ((unsigned long int)  p_var1);   
//    }
//    else
//    {
//        P = (P / (unsigned long int) p_var1) * 2;    
//    }
//     p_var1 = (((signed long int)bmp280_calib.dig_P9) * ((signed long int)(((P>>3) * (P>>3))>>13)))>>12;
//     p_var2 = (((signed long int)(P>>2)) * ((signed long int)bmp280_calib.dig_P8))>>13;
//    P = (unsigned long int)((signed long int)P + (( p_var1 +  p_var2 + bmp280_calib.dig_P7) >> 4));
//  

	p_var1 = (t_fine / 2) - 64000;
	p_var2 = p_var1 * p_var1 * bmp280_calib.dig_P6 / 32768;
	p_var2 = p_var2 + p_var1 * bmp280_calib.dig_P5 * 2;
	p_var2 = (p_var2 / 4) + (bmp280_calib.dig_P4 * 65536);
	p_var1 = (bmp280_calib.dig_P3 * p_var1 * p_var1 / 524288 + bmp280_calib.dig_P2 * p_var1) / 524288;
	p_var1 = (1 + p_var1 / 32768) * bmp280_calib.dig_P1;

	if (p_var1 == 0)
		p = 0  ;// 避免除以0
	else{
		p = (1048576 -raw_press) * 3125;
		if( p < 0x80000000)
			p = (p * 2) / p_var1;
		else{
			p = (p / p_var1) * 2;
		p_var1 = bmp280_calib.dig_P9 * p * p / 2147483648;
		p_var2 = p * bmp280_calib.dig_P8 / 32768;
		p = p + (p_var1 + p_var2 + bmp280_calib.dig_P7) / 16;}
	}
		data->press =p / 100;
 //   data->press = p / 256.0f;  // 单位：Pa
  
  return 0;
}



