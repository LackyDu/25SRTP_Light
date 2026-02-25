#include <Arduino.h>
#include "Encoder.h"
void setup() {
  Encoder_Init();
  // 启动串口通讯，波特率为115200
  Serial.begin(115200);
  Serial.println("Encoder test started. Please rotate the encoder.");
}

void loop() {
  static int16_t Count;
  // 当计数值发生变化时，才通过串口打印
  if (Count != Encoder_GetCounter()) {
    
    Count = Encoder_GetCounter();
    
    // 打印当前计数值
    Serial.print("Encoder Count: ");
    Serial.println(Count);
  }
}