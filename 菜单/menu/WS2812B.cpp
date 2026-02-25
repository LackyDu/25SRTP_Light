#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "WS2812B.h"

Adafruit_NeoPixel strip(WS2812B_LED_COUNT, WS2812B_PIN, NEO_GRB + NEO_KHZ800);

void WS2812B_Init(void) {
  strip.begin();
  strip.show(); // 推荐在begin后调用一次show来清空灯带
}
void WS2812B_SetPixel(uint16_t index, uint8_t r, uint8_t g, uint8_t b) {
  if (index < WS2812B_LED_COUNT) {
    strip.setPixelColor(index, strip.Color(r, g, b));
  }
}

void WS2812B_SetAll(uint8_t r, uint8_t g, uint8_t b) {
  for (uint16_t i = 0; i < WS2812B_LED_COUNT; i++) {
    WS2812B_SetPixel(i, r, g, b);
  }
}

void WS2812B_SetBrightness(uint8_t brightness) {
  strip.setBrightness(brightness);
}

void WS2812B_Show(void) {
  strip.show();
}

void WS2812B_Clear(void) {
  strip.clear();
  strip.show();
}