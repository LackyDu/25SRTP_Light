#ifndef SHOWTIME_H
#define SHOWTIME_H

#include <time.h>
#define Buzzer_Pin 18 
// 原来的时间结构体
typedef struct {
  int year;
  int month;
  int date;
  int hour;
  int minute;
  int second;
} My_TimeTypedef;

// 声明全局变量（外部引用）
extern bool isTimeSynced;
extern unsigned long lastUpdate;

extern time_t nextAlarmTimestamp;
extern bool alarmTriggered;
extern int alarm_hour;   // 在其他地方定义
extern int alarm_minute; // 在其他地方定义
extern int alarm_second; // 在其他地方定义

// WiFi 初始化
void WiFi_Init(const char* ssid, const char* password);

// 时间同步（使用 ESP32 自带 SNTP）
void TimeClient_Init();

// 周期性更新时间（可选重同步）
void TimeUpdate();

// 显示当前时间
void ShowCurrentTime();

// 闹钟相关
void Alarm_Init();
void SetNextAlarm();
void TriggerAlarm();
void CheckAlarm();
void Alarm_Tick_Loop();

#endif