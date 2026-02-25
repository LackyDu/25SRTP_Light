#include "WS2812B.h"

void setup() {
  Serial.begin(9600);
  WS2812B_Init();
}

void loop() {
  static uint8_t r = 255, g = 180, b = 100;

  //修改RGB值
  WS2812B_SetAll(r, g, b);

  //修改亮度
  WS2812B_SetBrightness(50);

  //显示
  WS2812B_Show();

  Serial.println("Color: R=");
  Serial.println(r);
  Serial.println(" G=");
  Serial.println(g);
  Serial.println(" B=");
  Serial.println(b);

  delay(1000);
}