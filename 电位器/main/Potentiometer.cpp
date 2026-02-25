#include "potentiometer.h"

void Pot_Init(void)
{
    pinMode(Pot_Pin, INPUT);
}

/**
 * @brief 读取电位器的百分比值（0~100）
 */
uint8_t Pot_ReadPercent(void)
{
    int raw = analogRead(Pot_Pin);   // ESP32 默认返回 0~4095
    if (raw < 0) raw = 0;
    if (raw > 4095) raw = 4095;

    // 映射到 0~100
    uint8_t percent = map(raw, 0, 4095, 0, 100);
    return percent;
}