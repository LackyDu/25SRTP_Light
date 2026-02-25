#include "oled_menu.h"
#include "key.h"
#include "oled.h"
#include "showtime.h"
#include "Encoder.h"
#include "WS2812B.h"
#include "GY302.h"
#include <time.h> 
#include "PID.h"
#include "R60ABD1_Radar.h"

extern void SetNextAlarm(void);  
extern void CheckAlarm(void);    
extern void ShowCurrentTime(void); 

// --- 全局标志位 ---
int flag_warm_light = 0;   // 0:冷光, 1:暖光
int flag_auto_adjust = 0;  // 0:关, 1:开 (自动调光)
int flag_auto_close = 0;   // 0:关, 1:开 (自动关灯) - 新增
int flag_alarm = 0;        // 0:关, 1:开 (闹钟)
int flag_showtime = 1;     // 控制显示时钟
int PID_flag;

// --- 声明闹钟变量 ---
extern int alarm_hour;
extern int alarm_minute;
extern int alarm_second;

//PID参数
PID_t LightPID = {
	.Target = 250.0,	    //目标光强值
	
	.Kp = 0.1,				//比例项权重
	.Ki = 0.5,				//积分项权重
	.Kd = 0.0,			    //微分项权重
	
	.OutMax = 250,			//输出限幅的最大值
	.OutMin = 10,			//输出限幅的最小值
};

// --- 辅助宏 ---
#define KEY_ADJUST(key) (Key_Check(key, KEY_SINGLE) || Key_Check(key, KEY_REPEAT))

// =================================================================
//                            辅助函数
// =================================================================

void Change_Flag(int *flag) {
    *flag = !(*flag);
}

// =================================================================
//                          时间设置子菜单 (用于解决链接错误)
// =================================================================

int OLED_Menu3_Sethour(void) {
    while (1) {
        if (KEY_ADJUST(LAST)) { alarm_hour++; if (alarm_hour > 23) alarm_hour = 0; }
        if (KEY_ADJUST(NEXT)) { alarm_hour--; if (alarm_hour < 0) alarm_hour = 23; }
        if (Key_Check(CONFIRM, KEY_SINGLE)) return 0;

        OLED_Printf(0, 0, OLED_8X16, "<-              ");
        OLED_Printf(0, 16, OLED_8X16, "时: %2d          ", alarm_hour);
        OLED_Printf(0, 32, OLED_8X16, "分: %2d          ", alarm_minute);
        OLED_Printf(0, 48, OLED_8X16, "秒: %2d          ", alarm_second);
        OLED_ReverseArea(0, 16, 128, 16);
        OLED_Update();
    }
}

int OLED_Menu3_Setminute(void) {
    while (1) {
        if (KEY_ADJUST(LAST)) { alarm_minute++; if (alarm_minute > 59) alarm_minute = 0; }
        if (KEY_ADJUST(NEXT)) { alarm_minute--; if (alarm_minute < 0) alarm_minute = 59; }
        if (Key_Check(CONFIRM, KEY_SINGLE)) return 0;

        OLED_Printf(0, 0, OLED_8X16, "<-              ");
        OLED_Printf(0, 16, OLED_8X16, "时: %2d          ", alarm_hour);
        OLED_Printf(0, 32, OLED_8X16, "分: %2d          ", alarm_minute);
        OLED_Printf(0, 48, OLED_8X16, "秒: %2d          ", alarm_second);
        OLED_ReverseArea(0, 32, 128, 16);
        OLED_Update();
    }
}

int OLED_Menu3_Setsecond(void) {
    while (1) {
        if (KEY_ADJUST(LAST)) { alarm_second++; if (alarm_second > 59) alarm_second = 0; }
        if (KEY_ADJUST(NEXT)) { alarm_second--; if (alarm_second < 0) alarm_second = 59; }
        if (Key_Check(CONFIRM, KEY_SINGLE)) return 0;

        OLED_Printf(0, 0, OLED_8X16, "<-              ");
        OLED_Printf(0, 16, OLED_8X16, "时: %2d          ", alarm_hour);
        OLED_Printf(0, 32, OLED_8X16, "分: %2d          ", alarm_minute);
        OLED_Printf(0, 48, OLED_8X16, "秒: %2d          ", alarm_second);
        OLED_ReverseArea(0, 48, 128, 16);
        OLED_Update();
    }
}

// =================================================================
//                       功能3：设置闹钟 
// =================================================================
int OLED_Menu_Alarm(void) {
    
    int menu_idx = 1;
    int top_line = 1;
    int flag_exec = 0;
    const int MAX_LINES = 4;

    time_t now;
    struct tm timeinfo;

    time(&now); localtime_r(&now, &timeinfo);
    
    // 闹钟初始化为当前时间
    alarm_hour = timeinfo.tm_hour;
    alarm_minute = timeinfo.tm_min;

    while (1) {
        for (int i = 0; i < MAX_LINES; i++) {
            int item = top_line + i;
            int y = i * 16;
            switch (item) {
                case 1: OLED_Printf(0, y, OLED_8X16, "<-              "); break;
                case 2: OLED_Printf(0, y, OLED_8X16, "时: %2d          ", alarm_hour); break;
                case 3: OLED_Printf(0, y, OLED_8X16, "分: %2d          ", alarm_minute); break;
                case 4: OLED_Printf(0, y, OLED_8X16, "秒: %2d          ", alarm_second); break;
                case 5: 
                    if(flag_alarm) OLED_Printf(0, y, OLED_8X16, "闹钟: 开        ");
                    else           OLED_Printf(0, y, OLED_8X16, "闹钟: 关        ");
                    break;
                default: OLED_Printf(0, y, OLED_8X16, "                "); break;
            }
            if (item == menu_idx) OLED_ReverseArea(0, y, 128, 16);
        }
        OLED_Update();

        if (Key_Check(NEXT, KEY_SINGLE)) {
            menu_idx++;
            if (menu_idx > 5) { menu_idx = 1; top_line = 1; }
            else if (menu_idx >= top_line + MAX_LINES) top_line++;
        }
        if (Key_Check(LAST, KEY_SINGLE)) {
            menu_idx--;
            if (menu_idx < 1) { menu_idx = 5; top_line = 5 - MAX_LINES + 1; }
            else if (menu_idx < top_line) top_line--;
        }
        if (Key_Check(CONFIRM, KEY_SINGLE)) flag_exec = menu_idx;

        if (flag_exec == 1) { 
            OLED_Clear(); OLED_Update(); return 0; 
        }
        
        // 修改时间后立即重置闹钟逻辑
        else if (flag_exec == 2) {
            OLED_Menu3_Sethour();
            SetNextAlarm(); 
        }
        else if (flag_exec == 3) {
            OLED_Menu3_Setminute();
            SetNextAlarm(); 
        }
        else if (flag_exec == 4) {
            OLED_Menu3_Setsecond();
            SetNextAlarm();
        }
        else if (flag_exec == 5) {
            Change_Flag(&flag_alarm);
            if (flag_alarm) SetNextAlarm();
        }
        flag_exec = 0;
    }
}

// =================================================================
//                       功能4：生命体征 
// =================================================================
int OLED_Menu_Vitals(void) {
    OLED_Clear();
    while (1) {
        R60ABD1_Radar_Loop();
        OLED_Printf(0, 0, OLED_8X16, "<-              ");
        OLED_Printf(0, 16, OLED_8X16, "心率: ");
        OLED_Printf(0, 32, OLED_8X16, "呼吸: ");
        OLED_Printf(0, 48, OLED_8X16, "体动: ");
        if(Heart_GetRxFlag()==1)
        {
            OLED_Printf(48, 16, OLED_8X16, "%2d        ", Rx_Heart[0]);
        }
        if(Breath_GetRxFlag()==1)
        {
            OLED_Printf(48, 32, OLED_8X16, "%2d        ", Rx_Breath[0]);
        }
        if(Move_GetRxFlag()==1)
        {
            OLED_Printf(48, 48, OLED_8X16, "%2d        ", Rx_Speed[0]);
        }
        
        OLED_ReverseArea(0, 0, 128, 16);
        OLED_Update();

        if (Key_Check(CONFIRM, KEY_SINGLE)) {
            OLED_Clear(); OLED_Update(); return 0;
        }
    }
}

// =================================================================
//                            主菜单逻辑
// =================================================================

// 硬件逻辑统一处理函数 -- 除了 OLED 显示以外的所有事情
void Hardware_Handler() {
    // 1. 时间更新
    TimeUpdate();

    // 2. 闹钟滴答逻辑 (非阻塞)
    Alarm_Tick_Loop(); 
    if (flag_alarm) CheckAlarm();
    
    // 3. 亮度控制逻辑 (互斥)
    uint8_t final_brightness = 0;

    if (flag_auto_adjust) 
    {
        // ====================================================
        //               模式 A: 自动调光 (PID)
        // ====================================================
        //40ms调节一次
        if(PID_flag)
        {
          LightPID.Actual = GY302_ReadLight();
          PID_Update(&LightPID);
        }
        final_brightness = (uint8_t)LightPID.Out;
        
        //PID串口调试
        //Serial.printf("%f,%f,%f\n",LightPID.Actual,LightPID.Target,LightPID.Out);

    } else {
        // ====================================================
        //               模式 B: 手动调光 (编码器)
        // ====================================================
        // 直接使用编码器的值 (10-250)
        final_brightness = (uint8_t)Encoder_GetCounter();
    }

    //雷达更新数据
    R60ABD1_Radar_Loop();

    // 4. 自动关灯逻辑 (最高优先级，覆盖以上所有亮度)
    if (flag_auto_close) {
        if (Rx_Person[0]==0x00) {
            final_brightness = 0;
        }
    }

    // 5. 应用灯光
    // 设置颜色 (根据色温标志)
    if (flag_warm_light) {
        WS2812B_SetAll(255, 180, 80); // 暖光
    } else {
        WS2812B_SetAll(150, 200, 255); // 冷光
    }
    
    // 设置最终亮度
    WS2812B_SetBrightness(final_brightness);
    WS2812B_Show();
}


// 待机/时钟界面 (Menu 0)
int OLED_Menu0(void) {
    while (1) {
        Hardware_Handler(); // 【关键】必须在循环里调用硬件处理
        ShowCurrentTime();

        if (Key_Check(CONFIRM, KEY_DOUBLE)) {
            OLED_Clear(); OLED_Update();
            flag_showtime = 0;
            return 0;
        }
    }
}

// -----------------------------------------------------------------
//  功能选择界面 (Menu 1) 
// -----------------------------------------------------------------
int OLED_Menu1(void) {
    int index = 1;           // 当前选中项 (1-6)
    int top_line = 1;        // 视窗顶部项
    int flag_exec = 0;       // 执行指令
    const int MAX_LINES = 4; // 屏幕可视行数
    const int MENU_COUNT = 6; // 总菜单项数量 (MENU1_COUNT)

    while (1) {
        Hardware_Handler(); //循环里调用硬件处理
        // 1. 滚动渲染列表
        for (int i = 0; i < MAX_LINES; i++) {
            int item = top_line + i;
            int y = i * 16;

            switch (item) {
                case 1: // 退出
                    OLED_Printf(0, y, OLED_8X16, "<-                "); 
                    break;
                
                case 2: // 调节色温 (直接显示状态)
                    if(flag_warm_light)  OLED_Printf(0, y, OLED_8X16, "色温调节    暖  ");
                    else                 OLED_Printf(0, y, OLED_8X16, "色温调节    冷  ");
                    break;

                case 3: // 自动调光 (直接显示状态)
                    if(flag_auto_adjust) OLED_Printf(0, y, OLED_8X16, "自动调光    开  ");
                    else                 OLED_Printf(0, y, OLED_8X16, "自动调光    关  ");
                    break;

                case 4: // 自动关灯 (直接显示状态)
                    if(flag_auto_close)  OLED_Printf(0, y, OLED_8X16, "自动关灯    开  ");
                    else                 OLED_Printf(0, y, OLED_8X16, "自动关灯    关  ");
                    break;

                case 5: // 设置闹钟
                    OLED_Printf(0, y, OLED_8X16, "设置闹钟    >>  "); 
                    break;

                case 6: // 生命体征
                    OLED_Printf(0, y, OLED_8X16, "生命体征    >>  "); 
                    break;

                default: 
                    OLED_Printf(0, y, OLED_8X16, "                "); 
                    break;
            }

            // 反转选中项
            if (item == index) OLED_ReverseArea(0, y, 128, 16);
        }
        OLED_Update();

        // 2. 导航处理 (滚动逻辑)
        if (Key_Check(NEXT, KEY_SINGLE)) { // 下一个
            index++;
            // 循环到底部回滚到顶部
            if (index > MENU_COUNT) { 
                index = 1; 
                top_line = 1; 
            }
            // 视窗下移
            else if (index >= top_line + MAX_LINES) { 
                top_line++; 
            }
        }

        if (Key_Check(LAST, KEY_SINGLE)) { // 上一个
            index--;
            // 循环到顶部回滚到底部
            if (index < 1) { 
                index = MENU_COUNT; 
                top_line = MENU_COUNT - MAX_LINES + 1; 
                if(top_line < 1) top_line = 1; 
            }
            // 视窗上移
            else if (index < top_line) { 
                top_line--; 
            }
        }

        // 3. 确认键处理
        if (Key_Check(CONFIRM, KEY_SINGLE)) {
            flag_exec = index;
        }

        // 4. 执行逻辑
        switch (flag_exec) {
            case 1: // 返回时钟
                OLED_Clear();
                OLED_Update();
                flag_showtime = 1;
                return 0; 

            case 2: // 切换色温 (直接取反)
                Change_Flag(&flag_warm_light);
                // TODO: 在这里添加硬件控制代码，例如: Set_LED_Temp(flag_warm_light);
                break;

            case 3: // 切换自动调光 (直接取反)
                Change_Flag(&flag_auto_adjust);
                // TODO: 在这里添加开启/关闭自动调光传感器的代码
                break;

            case 4: // 切换自动关灯 (直接取反)
                Change_Flag(&flag_auto_close);
                // TODO: 在这里添加自动关灯逻辑的开关代码
                break;

            case 5: // 进入闹钟菜单 (进入子菜单前清屏)
                OLED_Clear(); OLED_Update();
                OLED_Menu_Alarm();
                OLED_Clear(); // 返回后清屏
                break;

            case 6: // 进入体征菜单
                OLED_Clear(); OLED_Update();
                OLED_Menu_Vitals();
                OLED_Clear(); // 返回后清屏
                break;
        }
        
        flag_exec = 0; // 清除指令
    }
}