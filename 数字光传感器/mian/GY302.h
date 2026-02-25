#ifndef GY302_H
#define GY302_H

#include <Arduino.h>
#include <Wire.h>

// --- I2C Address ---
// 0x23 if ADDR pin is LOW (or floating)
// 0x5C if ADDR pin is HIGH
#define BH1750_ADDR  0x23

// --- Sensor Command Definitions (from original GY-302_Reg.h) ---
#define GY302_POWER_DOWN         0x00
#define GY302_POWER_ON           0x01
#define GY302_RESET              0x07
#define GY302_CONT_H_RES_MODE    0x10
#define GY302_CONT_H_RES_MODE2   0x11
#define GY302_CONT_L_RES_MODE    0x13
#define GY302_ONE_H_RES_MODE     0x20
#define GY302_ONE_H_RES_MODE2    0x21
#define GY302_ONE_L_RES_MODE     0x23

// --- Public Function Prototypes ---

/**
 * @brief Initializes the GY-302 sensor.
 * NOTE: This function assumes Wire.begin() has already been called in the main sketch.
 */
void GY302_Init(void);

/**
 * @brief Reads the ambient light level from the GY-302 sensor.
 * @return Light level in lux.
 */
uint16_t GY302_ReadLight(void);

#endif // GY302_H