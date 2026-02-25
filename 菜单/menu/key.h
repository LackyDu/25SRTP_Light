#ifndef __KEY_H
#define __KEY_H

#include "Arduino.h"

// 按键状态定义
#define KEY_PRESSED 1
#define KEY_UNPRESSED 0

// 按键事件标志
#define KEY_HOLD   0x01
#define KEY_DOWN   0x02
#define KEY_UP     0x04
#define KEY_SINGLE 0x08
#define KEY_DOUBLE 0x10
#define KEY_LONG   0x20
#define KEY_REPEAT 0x40

// 时间参数(ms)
#define KEY_TIME_LONG   2000
#define KEY_TIME_DOUBLE 200
#define KEY_TIME_REPEAT 100

// 按键数量及ID定义
#define KEY_COUNT 3
#define LAST    10
#define CONFIRM 11
#define NEXT    12

// 函数声明
void    Key_Init(void);
uint8_t Key_GetState(uint8_t KeyID);
uint8_t Key_Check(uint8_t KeyID, uint8_t Flag);
void    Key_Tick(void);

#endif