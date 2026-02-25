#include "Key.h"

// 在按键扫描（中断）和主循环之间共享的事件标志
volatile uint8_t Key_Flag[KEY_COUNT];

// Key_Tick 被调用的周期（毫秒）
// 20ms 扫描周期调用 Key_Tick()
#define KEY_SCAN_PERIOD_MS 20

// 把毫秒时间换算成“扫描周期数”
#define KEY_TICKS_LONG   (KEY_TIME_LONG   / KEY_SCAN_PERIOD_MS)
#define KEY_TICKS_DOUBLE (KEY_TIME_DOUBLE / KEY_SCAN_PERIOD_MS)
#define KEY_TICKS_REPEAT (KEY_TIME_REPEAT / KEY_SCAN_PERIOD_MS)

//----------------- 基础函数 -----------------//
void Key_Init(void) {
  pinMode(LAST,    INPUT_PULLUP);
  pinMode(CONFIRM, INPUT_PULLUP);
  pinMode(NEXT,    INPUT_PULLUP);
}

// 获取某个按键的当前电平状态
uint8_t Key_GetState(uint8_t KeyID) {
  switch (KeyID) {
    case LAST:
      return (digitalRead(LAST) == LOW) ? KEY_PRESSED : KEY_UNPRESSED;
    case CONFIRM:
      return (digitalRead(CONFIRM) == LOW) ? KEY_PRESSED : KEY_UNPRESSED;
    case NEXT:
      return (digitalRead(NEXT) == LOW) ? KEY_PRESSED : KEY_UNPRESSED;
    default:
      // 防止传入非法 ID 时出现未定义行为
      return KEY_UNPRESSED;
  }
}

// 查询某个按键是否产生指定事件（单击/双击/...）
uint8_t Key_Check(uint8_t KeyID, uint8_t Flag) {
  // LAST=10, CONFIRM=11, NEXT=12 -> 索引 0/1/2
  int8_t index = (int8_t)KeyID - LAST;
  if (index < 0 || index >= KEY_COUNT) return 0;

  uint8_t mask = Key_Flag[index];
  if (mask & Flag) {
    // 除了 HOLD 以外，事件读一次就清掉
    if (Flag != KEY_HOLD) {
      Key_Flag[index] = (uint8_t)(mask & ~Flag);
    }
    return 1;
  }
  return 0;
}

//----------------- 非阻塞状态机扫描 -----------------//
// 说明：假定 Key_Tick() 以固定周期调用（现在是 20ms 一次）
void Key_Tick(void) {
  static uint8_t  current_state[KEY_COUNT] = {0};
  static uint8_t  previous_state[KEY_COUNT] = {0};
  static uint8_t  S[KEY_COUNT] = {0};          // 状态机状态
  static uint16_t Time[KEY_COUNT] = {0};       // 计数器（单位：扫描周期数）

  // 每次调用先更新超时计数
  for (uint8_t i = 0; i < KEY_COUNT; i++) {
    if (Time[i] > 0) {
      Time[i]--;
    }
  }

  // 逐个按键处理
  for (uint8_t i = 0; i < KEY_COUNT; i++) {
    // LAST, CONFIRM, NEXT 依次对应 i = 0,1,2
    uint8_t keyId = (uint8_t)(LAST + i);   // 10,11,12

    previous_state[i] = current_state[i];
    current_state[i]  = Key_GetState(keyId);

    // HOLD 状态：只要按着就一直为 1
    if (current_state[i] == KEY_PRESSED) {
      Key_Flag[i] |= KEY_HOLD;
    } else {
      Key_Flag[i] &= (uint8_t)~KEY_HOLD;
    }

    // UP 事件：由按下变为未按
    if (current_state[i] == KEY_UNPRESSED && previous_state[i] == KEY_PRESSED) {
      Key_Flag[i] |= KEY_UP;
    }

    // DOWN 事件：由未按变为按下
    if (current_state[i] == KEY_PRESSED && previous_state[i] == KEY_UNPRESSED) {
      Key_Flag[i] |= KEY_DOWN;
    }

    // 单击 / 双击 / 长按 / 连发 状态机
    switch (S[i]) {
      case 0: // 空闲，等待按下
        if (current_state[i] == KEY_PRESSED) {
          Time[i] = KEY_TICKS_LONG;  // 准备检测长按
          S[i] = 1;
        }
        break;

      case 1: // 已按下，等待抬起或长按
        if (current_state[i] == KEY_UNPRESSED) {
          Time[i] = KEY_TICKS_DOUBLE; // 双击时间窗口
          S[i] = 2;
        } else if (Time[i] == 0) {    // 到时间还按着 -> 长按成立
          Time[i] = KEY_TICKS_REPEAT;
          Key_Flag[i] |= KEY_LONG;
          S[i] = 4;
        }
        break;

      case 2: // 第一次按下已松开，等待第二次按下（双击）或单击确认
        if (current_state[i] == KEY_PRESSED) {
          Key_Flag[i] |= KEY_DOUBLE;
          S[i] = 3;
        } else if (Time[i] == 0) {    // 双击时间窗口结束 -> 单击事件
          Key_Flag[i] |= KEY_SINGLE;
          S[i] = 0;
        }
        break;

      case 3: // 第二次按下，等松开结束双击
        if (current_state[i] == KEY_UNPRESSED) {
          S[i] = 0;
        }
        break;

      case 4: // 长按中，按 KEY_TIME_REPEAT 做重复触发
        if (current_state[i] == KEY_UNPRESSED) {
          S[i] = 0;
        } else if (Time[i] == 0) {
          Time[i] = KEY_TICKS_REPEAT;
          Key_Flag[i] |= KEY_REPEAT;
        }
        break;
    }
  }
}