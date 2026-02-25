#ifndef WS2812B_H
#define WS2812B_H

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

extern Adafruit_NeoPixel strip;
#define WS2812B_PIN 4
#define WS2812B_LED_COUNT 16

void WS2812B_Init(void);
void WS2812B_SetPixel(uint16_t index, uint8_t r, uint8_t g, uint8_t b);
void WS2812B_SetAll(uint8_t r, uint8_t g, uint8_t b);
void WS2812B_SetBrightness(uint8_t brightness);
void WS2812B_Show(void);
void WS2812B_Clear(void);

#endif