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
  encoder.setCount(0);
}

uint16_t Encoder_GetCounter(void)
{
  int16_t Count = encoder.getCount();

  if (Count > 100) {
    Count = 100;
    encoder.setCount(100); // 将库内的计数值也重置为100
  }
  if (Count < 0) {
    Count = 0;
    encoder.setCount(0); // 将库内的计数值也重置为0
  }

    delay(10);
    return Count;
}