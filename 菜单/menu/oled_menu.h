#ifndef __OLED_MENU_H
#define __OLED_MENU_H

#include <Arduino.h>

// 主菜单项数量 (退出 + 色温 + 自动调光 + 自动关灯 + 闹钟 + 体征)
#define MENU1_COUNT 6

// --- 主界面函数 ---
int OLED_Menu0(void);           // 待机/时钟显示界面
int OLED_Menu1(void);           // 主功能选择列表 (包含开关控制)

// --- 子功能菜单函数 (仅保留需要进入二级页面的功能) ---
int OLED_Menu_Alarm(void);      // 设置闹钟
int OLED_Menu_Vitals(void);     // 生命体征

// --- 时间设置辅助函数 (供闹钟设置调用) ---
int OLED_Menu3_Sethour(void);
int OLED_Menu3_Setminute(void);
int OLED_Menu3_Setsecond(void);

// --- 辅助工具函数 ---
void Change_Flag(int *flag);

#endif