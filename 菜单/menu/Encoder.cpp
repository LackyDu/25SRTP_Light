#include <Arduino.h>
#include "ESP32Encoder.h"
#include "Encoder.h"

// 创建编码器对象
ESP32Encoder encoder;

void Encoder_Init(void)
{
  // -- 配置编码器 --
  // 启用ESP32内部的上拉电阻
  ESP32Encoder::useInternalWeakPullResistors = puType::up;

  // 将编码器对象附加到GPIO引脚
  encoder.attachHalfQuad(ENCODER_A_PIN, ENCODER_B_PIN);
  
  // 设置编码器的初始计数值
  encoder.setCount(250);
}

uint16_t Encoder_GetCounter(void)
{
  int16_t Count = encoder.getCount()*5;

  if (Count >= 250) {
    Count = 250;
    encoder.setCount(50); // 将库内的计数值也重置为250
  }
  if (Count <= 10) {
    Count = 10;
    encoder.setCount(2); // 将库内的计数值也重置为10
  }
    return Count;
}