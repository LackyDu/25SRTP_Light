#include "WS2812B.h"
#include "Encoder.h"
void setup() {
  Serial.begin(115200);
  WS2812B_Init();
  Encoder_Init();
}

void loop() {
  static uint8_t r = 255, g = 180, b = 100;
  static int16_t Count;

  if (Count != Encoder_GetCounter()) {
  Count = Encoder_GetCounter();
    
  // 打印当前计数值
  Serial.print("Encoder Count: ");
  Serial.println(Count);
  }
  
  //修改RGB值
  WS2812B_SetAll(r, g, b);

  //修改亮度
  WS2812B_SetBrightness(Count);

  //显示
  WS2812B_Show();
}