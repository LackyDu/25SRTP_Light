// GY302.cpp

#include "GY302.h"

// 使用静态变量在函数调用之间保存状态
static enum {
  STATE_IDLE,
  STATE_WAITING_FOR_RESULT
} sensorState = STATE_IDLE;

static unsigned long measurementStartTime = 0;
const uint16_t MEASUREMENT_TIME_MS = 180;

// // 内部辅助函数
// static void sendCommand(uint8_t command) {
//   Wire.beginTransmission(BH1750_ADDR);
//   Wire.write(command);
//   Wire.endTransmission();
// }

// void GY302_Init(void) {
//   sendCommand(GY302_POWER_ON);
//   delay(10); // 启动时的短暂延时是可接受的
// }

// int16_t GY302_ReadLight(void) {
//   switch (sensorState) {
//     case STATE_IDLE: {
//       // 如果处于空闲状态，立即发起一次新的测量请求
//       sendCommand(GY302_ONE_H_RES_MODE);
//       measurementStartTime = millis(); // 记录请求时间
//       sensorState = STATE_WAITING_FOR_RESULT; // 切换到等待状态
//       return GY302_NO_DATA_READY; // 立刻返回，表示正在测量
//     }

//     case STATE_WAITING_FOR_RESULT: {
//       // 如果正在等待，检查时间是否已到
//       if (millis() - measurementStartTime >= MEASUREMENT_TIME_MS) {
//         // 时间已到，可以读取数据了
//         uint16_t rawValue = 0;
//         if (Wire.requestFrom(BH1750_ADDR, 2) == 2) {
//           uint8_t highByte = Wire.read();
//           uint8_t lowByte = Wire.read();
//           rawValue = (highByte << 8) | lowByte;
//         }
        
//         // 切换回空闲状态，为下一次测量做准备
//         sensorState = STATE_IDLE;
        
//         // 返回有效的光强值
//         return (int16_t)(rawValue / 1.2);
//       } else {
//         // 时间未到，继续等待
//         return GY302_NO_DATA_READY;
//       }
//     }
//   }
  
//   // 理论上不会执行到这里
//   return GY302_NO_DATA_READY;
// }


// 写SCL线电平
void GY302_W_SCL(uint8_t BitValue)
{
  digitalWrite(GY302_SCL_PIN, BitValue);
  delayMicroseconds(5);  // Arduino的微秒延时函数
}

// 写SDA线电平
void GY302_W_SDA(uint8_t BitValue)
{
  digitalWrite(GY302_SDA_PIN, BitValue);
  delayMicroseconds(5);
}

// 读SDA线电平
uint8_t GY302_R_SDA(void)
{
  uint8_t BitValue;
  BitValue = digitalRead(GY302_SDA_PIN);
  delayMicroseconds(5);
  return BitValue;
}

// 初始化I²C


// 发送起始信号
void GY302_Start(void)
{
  GY302_W_SDA(1);  // 保险起见先拉高SDA
  GY302_W_SCL(1);
  GY302_W_SDA(0);  // 在SCL高电平时拉低SDA
  GY302_W_SCL(0);  // 拉低SCL，准备发送数据
}

// 发送停止信号
void GY302_Stop(void)
{
  GY302_W_SDA(0);
  GY302_W_SCL(1);
  GY302_W_SDA(1);  // 在SCL高电平时拉高SDA
}

// 发送一个字节
void GY302_SendByte(uint8_t Byte)
{
  uint8_t i;
  for(i = 0; i < 8; i++)
  {
    GY302_W_SDA(Byte & (0x80 >> i));  // 从高位到低位发送
    GY302_W_SCL(1);                   // 拉高SCL，通知从机读取数据
    GY302_W_SCL(0);                   // 拉低SCL，准备下一位数据
  }
}

// 接收一个字节
uint8_t GY302_ReceiveByte(void)
{
  uint8_t Byte = 0x00;
  GY302_W_SDA(1);  // 释放SDA线，由从机控制
  
  // 修正了原代码中的循环范围问题
  for(int i = 7; i >= 0; i--)
  {
    GY302_W_SCL(1);                  // 拉高SCL，读取数据
    Byte |= (GY302_R_SDA() << i);    // 从高位到低位接收
    GY302_W_SCL(0);                  // 拉低SCL，准备下一位数据
  }
  return Byte;
}

// 发送应答信号
void GY302_SendAck(uint8_t AckBit)
{
  GY302_W_SDA(AckBit);  // 0表示应答，1表示非应答
  GY302_W_SCL(1);       // 拉高SCL，通知从机读取应答位
  GY302_W_SCL(0);       // 拉低SCL
}

// 接收应答信号
uint8_t GY302_ReceiveAck(void)
{
  uint8_t AckBit;
  GY302_W_SDA(1);       // 释放SDA线
  GY302_W_SCL(1);       // 拉高SCL，读取应答位
  AckBit = GY302_R_SDA();
  GY302_W_SCL(0);       // 拉低SCL
  return AckBit;
}

void GY302_SendCommand(uint8_t Cmd)
{
  GY302_Start();
  GY302_SendByte(BH1750_ADDR);
  GY302_ReceiveAck();
  GY302_SendByte(Cmd);
  GY302_ReceiveAck();
  GY302_Stop();
}

void GY302_Init(void)
{
  // 初始化前延时，等待设备稳定
  delay(10);  // 替换原来的嵌套循环延时，更可靠
  
  // 设置引脚模式为输出
  pinMode(GY302_SCL_PIN, OUTPUT);
  pinMode(GY302_SDA_PIN, OUTPUT);
  
  // 初始状态：拉高SCL和SDA
  GY302_W_SCL(1);
  GY302_W_SDA(1);

  GY302_SendCommand(GY302_POWER_ON);
  delay(10);

  GY302_SendCommand(GY302_CON_H_RES_MODE);
  delay(10);
}

float GY302_ReadLight(void) {
  GY302_Start();
  GY302_SendByte(BH1750_ADDR+1);
  GY302_ReceiveAck();
  uint8_t data_h = GY302_ReceiveByte();
  GY302_SendAck(0);
  uint8_t data_l = GY302_ReceiveByte();
  GY302_SendAck(1);
  GY302_Stop();

  uint16_t value = (data_h << 8) | data_l;
  return (float)value/1.2f;
  // switch (sensorState) {
  //   case STATE_IDLE: {
  //     // 如果处于空闲状态，立即发起一次新的测量请求
  //     GY302_SendCommand(GY302_ONE_H_RES_MODE);
  //     measurementStartTime = millis(); // 记录请求时间
  //     sensorState = STATE_WAITING_FOR_RESULT; // 切换到等待状态
  //     return GY302_NO_DATA_READY; // 立刻返回，表示正在测量
  //   }

  //   case STATE_WAITING_FOR_RESULT: {
  //     // 如果正在等待，检查时间是否已到
  //     if (millis() - measurementStartTime >= MEASUREMENT_TIME_MS) {
  //       // 时间已到，可以读取数据了
  //       uint16_t rawValue = 0;
  //       if (Wire.requestFrom(BH1750_ADDR, 2) == 2) {
  //         uint8_t highByte = Wire.read();
  //         uint8_t lowByte = Wire.read();
  //         rawValue = (highByte << 8) | lowByte;
  //       }
        
  //       // 切换回空闲状态，为下一次测量做准备
  //       sensorState = STATE_IDLE;
        
  //       // 返回有效的光强值
  //       return (int16_t)(rawValue / 1.2);
  //     } else {
  //       // 时间未到，继续等待
  //       return GY302_NO_DATA_READY;
  //     }
  //   }
  
  
  // 理论上不会执行到这里

}
