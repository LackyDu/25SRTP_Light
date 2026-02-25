// GY302.h

#ifndef GY302_H
#define GY302_H

#include <Arduino.h>

// --- I2C Address and Commands (unchanged) ---
#define BH1750_ADDR              0x46
#define GY302_POWER_ON           0x01
#define GY302_CON_H_RES_MODE     0x10
#define GY302_SCL_PIN 6
#define GY302_SDA_PIN 5

// /**
//  * @brief 特殊返回值，表示传感器正在测量中，没有新的有效数据。
//  */
// #define GY302_NO_DATA_READY      -1 

// // --- Public Function Prototypes ---

// /**
//  * @brief Initializes the GY-302 sensor.
//  */
// void GY302_Init(void);

// /**
//  * @brief (非阻塞) 读取环境光。
//  * @return 
//  * - 如果测量完成，返回有效的光强值 (Lux)。
//  * - 如果正在测量中，返回 GY302_NO_DATA_READY (-1)。
//  */
// int16_t GY302_ReadLight(void);

void GY302_Init(void);
float GY302_ReadLight(void);

#endif // GY302_H