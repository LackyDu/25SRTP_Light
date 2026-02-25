#include "OLED.h"

void setup() {
  OLED_Init();
}

void loop() {
  OLED_Printf(0, 0, OLED_8X16, "Seven Person");
  OLED_ShowChar(0, 16, 'A', OLED_8X16);
  OLED_ShowString(0, 32, "C&C++Butterfly", OLED_8X16);
  OLED_ShowNum(0, 48, 666, 3, OLED_8X16);

  OLED_Update();
}
