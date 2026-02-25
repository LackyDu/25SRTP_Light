#include "GY302.h"

/**
 * @brief Sends a single command byte to the sensor.
 * This is an internal helper function.
 * @param command The command byte to send.
 */
static void sendCommand(uint8_t command) {
  Wire.beginTransmission(BH1750_ADDR);
  Wire.write(command);
  Wire.endTransmission();
}

/**
 * @brief Initializes the GY-302 sensor logic.
 */
void GY302_Init(void) {
  // Power on the sensor
  sendCommand(GY302_POWER_ON);
  delay(10);

  // Set to continuous high-resolution measurement mode
  sendCommand(GY302_CONT_H_RES_MODE);
}

/**
 * @brief Reads the light level from the sensor.
 */
uint16_t GY302_ReadLight(void) {
  uint16_t rawValue = 0;

  // Wait for measurement to complete (max 180ms for H-Res mode)
  delay(180);

  // Request 2 bytes from the sensor
  if (Wire.requestFrom(BH1750_ADDR, 2) == 2) {
    // Read the two bytes
    uint8_t highByte = Wire.read();
    uint8_t lowByte = Wire.read();
    rawValue = (highByte << 8) | lowByte;
  }

  // Convert raw value to lux
  float lux = rawValue / 1.2;
  return (uint16_t)lux;
}