#include "oled.h"
#include "cstring"
#include "Ticker.h"
#include "showtime.h"
#include <WiFi.h>

extern int flag_showtime;
float light;

// 创建Ticker对象
Ticker timer;

// 定时器计数
static int count2 = 0;

// 中断标志位（volatile 必须要）
volatile bool g_flag_1s = false;

//-------------------- 中断函数 --------------------//
void IRAM_ATTR timerInterrupt1() {
  count2++;

  // 每 1 秒触发一次
  if (count2 >= 1000) {
    count2 = 0;
    g_flag_1s = true;  // 只设置标志位，不做任何显示/串口操作
  }
}

void setup() {
  // 初始化串口
  Serial.begin(115200);

  // 初始化 OLED
  OLED_Init();

  // 初始化 WiFi
  WiFi_Init("LackyDu", "du19771215");

  // 初始化 NTP 时间同步
  TimeClient_Init();

  // 设置 1ms 定时器
  timer.attach(0.001, timerInterrupt1);
}

void loop() {

  // WiFi 断线后自动重连
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi 已断开，正在尝试重新连接...");
    WiFi_Init("LackyDu", "du19771215");

    // WiFi 重新连接成功 → 重新做一次时间同步
    if (WiFi.status() == WL_CONNECTED) {
      TimeClient_Init();
    }
  }

  // 定期更新时间（比如每小时）
  TimeUpdate();

  // -------------------------
  //   每秒显示时间（安全地在 loop 中执行）
  // -------------------------
  if (g_flag_1s) {
    g_flag_1s = false;  // 清除标志
    ShowCurrentTime();  // 显示当前时间
  }

  delay(5);  // 轻微延时避免空转
}