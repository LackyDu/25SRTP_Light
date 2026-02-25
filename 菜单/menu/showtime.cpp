#include "showtime.h"
#include <WiFi.h>
#include <time.h>
#include "OLED.h"

bool isTimeSynced = false;
unsigned long lastUpdate = 0;

// --- 闹钟时间变量 ---
int alarm_hour = 0;
int alarm_minute = 0;
int alarm_second = 0;
int flag_Buzzer_Turn;

// --- 闹钟状态机变量 ---
bool is_alarming = false;      // 是否正在响铃
int alarm_duration_count = 0;  // 响铃计数器
int last_buzzer_flag = 0;      // 记录上一次的标志位状态

time_t nextAlarmTimestamp = 0;
bool alarmTriggered = false;


// 时区：东八区
static const long gmtOffset_sec = 8 * 3600;
static const int daylightOffset_sec = 0;

//-------------------- WiFi --------------------//
void WiFi_Init(const char* ssid, const char* password) {
  WiFi.begin(ssid, password);
  unsigned long startMillis = millis();

  Serial.println("开始连接 WiFi...");

  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - startMillis > 10000) {  // 超过10秒就不再等待
      Serial.println("WiFi连接超时");
      break;
    }
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi连接成功");
    Serial.print("IP地址: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("WiFi连接失败");
  }
}

//-------------------- 时间同步（使用 ESP32 自带 SNTP） --------------------//
void TimeClient_Init() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("TimeClient_Init: WiFi 未连接，无法同步时间");
    isTimeSynced = false;
    return;
  }

  // 可以配置多个 NTP 服务器，任一可用即可
  configTime(
    gmtOffset_sec,
    daylightOffset_sec,
    "ntp.aliyun.com",
    "cn.pool.ntp.org",
    "time1.google.com");

  Serial.println("开始通过 NTP 同步时间...");

  struct tm timeinfo;
  unsigned long start = millis();
  isTimeSynced = false;

  // 最多等 15 秒
  while (!getLocalTime(&timeinfo)) {
    if (millis() - start > 15000) {
      Serial.println("NTP 同步超时，获取本地时间失败");
      isTimeSynced = false;
      return;
    }
    Serial.println("等待 NTP 服务器响应...");
    delay(500);
  }

  // 同步成功
  isTimeSynced = true;
  Serial.printf("NTP 同步成功: %04d-%02d-%02d %02d:%02d:%02d\n",
                timeinfo.tm_year + 1900,
                timeinfo.tm_mon + 1,
                timeinfo.tm_mday,
                timeinfo.tm_hour,
                timeinfo.tm_min,
                timeinfo.tm_sec);
}

// 每 1 小时重新同步一次
void TimeUpdate() {
  if (!isTimeSynced) return;
  if (WiFi.status() != WL_CONNECTED) return;

  // 每 1 小时重同步一次
  if (millis() - lastUpdate > 3600000UL) {
    Serial.println("一小时已过，重新进行 NTP 同步...");
    TimeClient_Init();
    lastUpdate = millis();
  }
}

//-------------------- 显示当前时间 --------------------//
void ShowCurrentTime() {
  time_t now;
  struct tm timeinfo;
  time(&now);

  // 如果系统时间还没同步好，timeinfo 里就是 1970 年
  localtime_r(&now, &timeinfo);

  My_TimeTypedef mytime;
  mytime.year = timeinfo.tm_year + 1900;
  mytime.month = timeinfo.tm_mon + 1;
  mytime.date = timeinfo.tm_mday;
  mytime.hour = timeinfo.tm_hour;
  mytime.minute = timeinfo.tm_min;
  mytime.second = timeinfo.tm_sec;

  // OLED 显示
  OLED_Printf(0, 16, OLED_8X16, "   %04d-%02d-%02d   ",
              mytime.year, mytime.month, mytime.date);
  OLED_Printf(0, 32, OLED_8X16, "    %02d:%02d:%02d    ",
              mytime.hour, mytime.minute, mytime.second);
  OLED_Update();
}

//-------------------- 闹钟相关 --------------------//
void SetNextAlarm() {
  time_t now;
  time(&now);
  struct tm* currentTime = localtime(&now);

  struct tm alarmTime = *currentTime;
  alarmTime.tm_hour = alarm_hour;
  alarmTime.tm_min = alarm_minute;
  alarmTime.tm_sec = alarm_second;

  nextAlarmTimestamp = mktime(&alarmTime);

  if (nextAlarmTimestamp <= now) {
    nextAlarmTimestamp += 86400;  // 加一天
  }

  alarmTriggered = false;
}

//初始化闹钟
void Alarm_Init(){
  pinMode(Buzzer_Pin, OUTPUT);
  digitalWrite(Buzzer_Pin, HIGH);
}

// 触发闹钟（仅作为启动信号）
void TriggerAlarm() {
  is_alarming = true;        // 开启响铃状态
  alarm_duration_count = 0;  // 重置计数
  Serial.println("闹钟触发！");
}

//在主循环中调用的非阻塞响铃函数
void Alarm_Tick_Loop() {
  // 1. 如果没触发闹钟，直接退出，不占用资源
  if (!is_alarming) return;

  // 2. 检测中断标志位是否翻转 (每 500ms 翻转一次)
  if (flag_Buzzer_Turn != last_buzzer_flag) {

    // 更新历史状态
    last_buzzer_flag = flag_Buzzer_Turn;

    // 3. 计数增加
    alarm_duration_count++;

    // 4. 响铃逻辑 (根据标志位高低电平切换)
    if (alarm_duration_count < 10) {  // 响铃约 5 秒 (10 * 500ms)
      if (flag_Buzzer_Turn) {
        digitalWrite(Buzzer_Pin, LOW);
      } else {
        digitalWrite(Buzzer_Pin, HIGH);
      }
    } else {
      // 5. 超时结束
      is_alarming = false;
      digitalWrite(Buzzer_Pin, HIGH);  // 确保关闭
      // 响铃彻底结束允许系统去准备下一次检查
      alarmTriggered = false;
      Serial.println("闹钟结束。");
    }
  }
}

void CheckAlarm() {
  time_t now;
  time(&now);

  // 检查是否到达闹钟时间 (使用 >= 防止错过那一秒)
  if (now >= nextAlarmTimestamp && !alarmTriggered) {
    alarmTriggered = true;
    TriggerAlarm();  // 只负责启动状态

    // 自动推迟到明天，防止重复触发
    nextAlarmTimestamp += 86400;
  }
}