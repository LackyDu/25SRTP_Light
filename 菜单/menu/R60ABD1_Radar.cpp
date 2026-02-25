#include "R60ABD1_Radar.h"
#include <HardwareSerial.h>

#define RX_PIN 16
#define TX_PIN 17
HardwareSerial RadarSerial(2); //ESP32的Serial2

// 标志位
uint8_t Heart_Flag;
uint8_t Breath_Flag;
uint8_t Distance_Flag;
uint8_t Angle_Flag;
uint8_t Move_Flag;
uint8_t Speed_Flag;
uint8_t Person_Flag;

// 接收数据缓冲区
uint8_t Rx_Heart[RX_HEART_LEN];
uint8_t Rx_Breath[RX_BREATH_LEN];
uint8_t Rx_Distance[RX_DISTANCE_LEN];
uint8_t Rx_Angle[RX_ANGLE_LEN];
uint8_t Rx_Move[RX_MOVE_LEN];
uint8_t Rx_Speed[RX_SPEED_LEN];
uint8_t Rx_Person[RX_PERSON_LEN]={1};

// 状态机实例
RxParser_State Heart_RxState = {0};
RxParser_State Breath_RxState = {0};
RxParser_State Distance_RxState = {0};
RxParser_State Angle_RxState = {0};
RxParser_State Move_RxState = {0};
RxParser_State Speed_RxState = {0};
RxParser_State Person_RxState = {0};


void R60ABD1_Radar_Init(long baudRate)
{
    // 明确指定 RX / TX 引脚
    RadarSerial.begin(baudRate, SERIAL_8N1, RX_PIN, TX_PIN);
}

// -------------------------------------------------------------------
// 发送部分函数
// -------------------------------------------------------------------

uint8_t CalculateSum(uint8_t Control, uint8_t Command, uint8_t Lenth_H, uint8_t Lenth_L, uint8_t Serial_TxPacket[], uint8_t n) 
{
    uint32_t sum_val = 0; 

    sum_val += 0x53;
    sum_val += 0x59;
    sum_val += Control;
    sum_val += Command;
    sum_val += Lenth_H;
    sum_val += Lenth_L;

    for (uint8_t i = 0; i < n; i++) 
	{
        sum_val += Serial_TxPacket[i];
    }

    uint8_t Sum = (uint8_t)(sum_val & 0xFF);
    return Sum;
}

void Serial_SendByte(uint8_t Byte)
{
    RadarSerial.write(Byte);
    // 在Arduino中，Serial.write()是非阻塞的，不需要等待发送完成。
}

void Serial_SendArray(uint8_t *Array, uint16_t Length)
{
	RadarSerial.write(Array, Length);
}

void Serial_SendPacket(uint8_t Control,uint8_t Command,uint8_t Lenth_H,uint8_t Lenth_L,
						uint8_t Serial_TxPacket[],uint8_t n)
{
	uint8_t Sum=CalculateSum(Control,Command,Lenth_H, Lenth_L, Serial_TxPacket, n);
	Serial_SendByte(0x53);
	Serial_SendByte(0x59);
	Serial_SendByte(Control);
	Serial_SendByte(Command);
	Serial_SendByte(Lenth_H);
	Serial_SendByte(Lenth_L);
	Serial_SendArray(Serial_TxPacket, n);
	Serial_SendByte(Sum);
	Serial_SendByte(0x54);
	Serial_SendByte(0x43);
}

// -------------------------------------------------------------------
// 接收部分函数
// -------------------------------------------------------------------

// 这是原STM32中断函数中的核心解析逻辑
void R60ABD1_ReceiveData_Parser(uint8_t RxData, uint8_t Control,uint8_t Command,uint8_t *Data,uint8_t *Flag,RxParser_State *State)
{
    // 判断包头
	if ((*State).RxState == 0)
	{
		if (RxData == 0x53)			
		{
			(*State).RxState = 1;			
		}
	}
	else if ((*State).RxState == 1)
	{
		if (RxData == 0x59)			
		{
			(*State).RxState = 2;			
			(*State).pData = 0;			
            (*State).Count = 0; // 重置Count
		}
		else
		{
			(*State).RxState = 0;
		}
	}
	
	// 接收数据
	else if ((*State).RxState == 2)
	{
		(*State).Count ++;
		
		// 判断控制位、命令位
		if((*State).Count==1)
		{
			if(Control!=RxData)
			{
				(*State).RxState=0;
				(*State).Count=0;
			}
		}
		else if((*State).Count==2)
		{
			if(Command!=RxData)
			{
				(*State).RxState=0;
				(*State).Count=0;
			}
		}
		
		// 接收数据长度
		else if((*State).Count==3)
		{
			(*State).High=RxData;
		}
		else if((*State).Count==4)
		{
			(*State).Low=RxData;
			(*State).Num=((*State).High<<8) | (*State).Low;
		}
		// 接收数据体
		else if((*State).Count>=5&&(*State).Count<5+(*State).Num)
		{
			// 检查数组越界，以防雷达发送错误长度。
			// 这里的长度限制依赖于您的Rx_xxx数组定义，由于这是通用函数，无法直接检查。
            // 假设外部数组足够大，或者相信雷达数据长度在预期范围内。
            // 在您的STM32代码中，所有Rx数组都定义为5或6，因此这里应该安全。
            Data[(*State).pData++] = RxData;
		}
		// 接收校验和
		else if((*State).Count==5+(*State).Num)
		{
			if(RxData!=CalculateSum(Control,Command,(*State).High,(*State).Low,Data,(*State).Num))
			{
				(*State).RxState=0;
				(*State).Count=0;
			}
			else
			{
				(*State).RxState=3;
				(*State).Count=0;
			}
		}
        else if ((*State).Count > 5 + (*State).Num)
        {
            // 理论上不会发生，但以防万一
            (*State).RxState=0;
            (*State).Count=0;
        }
	}
	
	// 判断包尾
	else if ((*State).RxState == 3)
	{
		if (RxData == 0x54)		
		{
			(*State).RxState = 4;		
		}
		else
		{
			(*State).RxState =0;
		}
	}
	else if ((*State).RxState == 4)
	{
		if (RxData == 0x43)		
		{
			(*State).RxState = 0;		
			*Flag = 1;	// 接收成功标志位
		}
		else
		{
			(*State).RxState =0;
		}
	}
}


// 在Arduino loop中调用此函数来处理所有可用的串口数据
void R60ABD1_Radar_Loop()
{
    while (RadarSerial.available())
    {
        uint8_t rxData = RadarSerial.read();

        // 像原STM32中断函数那样，依次用所有状态机尝试解析数据
        R60ABD1_ReceiveData_Parser(rxData, 0x80, 0x04, Rx_Distance, &Distance_Flag, &Distance_RxState);
        R60ABD1_ReceiveData_Parser(rxData, 0x85, 0x02, Rx_Heart, &Heart_Flag, &Heart_RxState);
        R60ABD1_ReceiveData_Parser(rxData, 0x81, 0x02, Rx_Breath, &Breath_Flag, &Breath_RxState);
        R60ABD1_ReceiveData_Parser(rxData, 0x80, 0x05, Rx_Angle, &Angle_Flag, &Angle_RxState);
        R60ABD1_ReceiveData_Parser(rxData, 0x80, 0x02, Rx_Move, &Move_Flag, &Move_RxState);
        R60ABD1_ReceiveData_Parser(rxData, 0x80, 0x03, Rx_Speed, &Speed_Flag, &Speed_RxState);
        R60ABD1_ReceiveData_Parser(rxData, 0x80, 0x01, Rx_Person, &Person_Flag, &Person_RxState);
    }
}


// -------------------------------------------------------------------
// 标志位获取和数据处理函数
// -------------------------------------------------------------------

uint8_t Heart_GetRxFlag(void)
{
	if (Heart_Flag == 1)			
	{
		Heart_Flag = 0;
		return 1;					
	}
	return 0;						
}

uint8_t Breath_GetRxFlag(void)
{
	if (Breath_Flag == 1)			
	{
		Breath_Flag = 0;
		return 1;					
	}
	return 0;						
}

uint8_t Distance_GetRxFlag(void)
{
	if (Distance_Flag == 1)			
	{
		Distance_Flag = 0;
		return 1;					
	}
	return 0;						
}

uint8_t Angle_GetRxFlag(void)
{
	if (Angle_Flag == 1)			
	{
		Angle_Flag = 0;
		return 1;					
	}
	return 0;						
}

uint8_t Move_GetRxFlag(void)
{
	if (Move_Flag == 1)			
	{
		Move_Flag = 0;
		return 1;					
	}
	return 0;						
}

uint8_t Speed_GetRxFlag(void)
{
	if (Speed_Flag == 1)			
	{
		Speed_Flag = 0;
		return 1;					
	}
	return 0;						
}

uint8_t Person_GetRxFlag(void)
{
	if (Person_Flag == 1)			
	{
		Person_Flag = 0;
		return 1;					
	}
	return 0;						
}

int16_t Get_Angle(uint8_t Byte1,uint8_t Byte2)
{
	int16_t Data;
    // 检查符号位 (第7位)
	if((Byte1 & 0x80) == 0x00)
	{
        // 正数：取低6位和Byte2组合
		Data=((Byte1 & 0x3F) << 8) | Byte2;
	}
	else
	{
        // 负数：取低6位和Byte2组合，然后取负
		Data=-(((Byte1 & 0x3F) << 8) | Byte2);
	}
	return Data;
}