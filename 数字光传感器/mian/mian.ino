#include "GY302.h" // 只需要包含我们自己创建的头文件
#include <Wire.h>

// Define the I2C pins for your ESP32 board
const int SDA_PIN = 5;
const int SCL_PIN = 6;

void setup() {
  // 启动串口通信
  Serial.begin(115200);
  
  // 增加一个短暂延时，确保串口监视器有时间连接上
  delay(2000); 
  
  // 打印程序开始标志
  Serial.println("\n--- Program Start ---");
  Serial.println("Attempting to initialize I2C bus...");
  
  // 初始化I2C总线
  Wire.begin(SDA_PIN, SCL_PIN);
  Serial.println("I2C bus initialization command sent.");

  // 初始化传感器
  Serial.println("Attempting to initialize GY-302 sensor...");
  GY302_Init();
  Serial.println("Sensor initialization command sent. Setup complete.");
}

void loop() {
  // 直接用gy320readlight就好
  uint16_t lux = GY302_ReadLight();

  // Print the result
  Serial.print("Ambient Light: ");
  Serial.print(lux);
  Serial.println(" lux");

  delay(1000);
}