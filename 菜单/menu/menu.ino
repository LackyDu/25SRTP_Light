#include "oled.h"
#include "key.h"
#include "oled_menu.h"
#include "cstring"
#include "Ticker.h"
#include "showtime.h"
#include "GY302.h"
#include "WS2812B.h"
#include <WiFi.h>
#include "Encoder.h"
#include "R60ABD1_Radar.h"

// ---声明中断中要修改的标志位---
extern int flag_Buzzer_Turn;
extern int PID_flag;

// ---声明显示菜单标志位---
extern int flag_showtime;

// ---定时器中断变量---
Ticker timer;
static int count1 = 0;
static int count2 = 0;

// 定时器中断函数
void IRAM_ATTR timerInterrupt1() {
  count1++;
  count2++;

  // 20ms触发按键读取/PID调节
  if (count1 >= 20) {
    count1 = 0;
    Key_Tick();
    PID_flag = !PID_flag;
  }

  //为闹钟响铃提供时基
  if (count2 >= 500) {
    count2 = 0;
    flag_Buzzer_Turn = !flag_Buzzer_Turn;
  }
}

void setup() {
  Alarm_Init();
  OLED_Init();
  Key_Init();
  Encoder_Init();
  GY302_Init();
  R60ABD1_Radar_Init(115200);
  WS2812B_Init();

  WS2812B_SetAll(150, 200, 255);
  WS2812B_Show();

  WiFi_Init("LackyDu", "du19771215");
  TimeClient_Init();

  timer.attach(0.001, timerInterrupt1);
}

void loop() {
  if (flag_showtime) {
    // 显示时钟
    OLED_Menu0();
  } else {
    // 显示功能列表 (包含 6 个选项的滚动菜单)
    OLED_Menu1();
  }
}