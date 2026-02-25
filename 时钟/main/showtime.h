#ifndef SHOWTIME_H
#define SHOWTIME_H

#include <time.h>

// 你原来的时间结构体
typedef struct {
  int year;
  int month;
  int date;
  int hour;
  int minute;
  int second;
} My_TimeTypedef;

// 一些状态变量（在 showtime.cpp 里定义）
extern bool isTimeSynced;
extern unsigned long lastUpdate;

extern time_t nextAlarmTimestamp;
extern bool alarmTriggered;
extern int alarm_hour;
extern int alarm_minute;
extern int alarm_second;

// WiFi 初始化
void WiFi_Init(const char* ssid, const char* password);

// 时间同步（现在内部用 configTime，而不是 NTPClient）
void TimeClient_Init();

// 周期性更新时间（可选重同步）
void TimeUpdate();

// 显示当前时间
void ShowCurrentTime();

// 闹钟相关
void SetNextAlarm();
void TriggerAlarm();
void CheckAlarm();

#endif
