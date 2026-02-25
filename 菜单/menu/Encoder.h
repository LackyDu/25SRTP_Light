#ifndef ENCODER_H
#define ENCODER_H

// -- 定义编码器连接的引脚 --
#define ENCODER_A_PIN 15
#define ENCODER_B_PIN 7

void Encoder_Init(void);
uint16_t Encoder_GetCounter(void);
#endif