#include "Potentiometer.h"
#include "OLED.h"
void setup() {
  OLED_Init();
  Pot_Init();
}

void loop() {
  uint8_t val = Pot_ReadPercent();
  OLED_Printf(0, 0, OLED_8X16, "Val=%d", val);
  OLED_Update();
  delay(20);
}