#include "R60ABD1_Radar.h"

void setup() {
    // 初始化用于调试和显示的串口 (USB CDC)
    Serial.begin(115200); 
    while (!Serial); // 等待Serial初始化完成 (仅用于有原生USB的板子如ESP32-S3)
    Serial.println("R60ABD1 Radar Receiver for ESP32-S3 Start!");

    R60ABD1_Radar_Init(115200);
}

void loop() {
    // 持续检查并解析雷达数据
    R60ABD1_Radar_Loop();
    
    
    // if(Angle_GetRxFlag() == 1)
    // {			
    //     // Rx_Angle[0], Rx_Angle[1] 是第一个角度数据
    //     int16_t angle1 = Get_Angle(Rx_Angle[0], Rx_Angle[1]);
    //     // Rx_Angle[2], Rx_Angle[3] 是第二个角度数据
    //     int16_t angle2 = Get_Angle(Rx_Angle[2], Rx_Angle[3]);
        
    //     Serial.print("Angle: (");
    //     Serial.print(angle1);
    //     Serial.print(", ");
    //     Serial.print(angle2);
    //     Serial.println(")");
    // }
    
    if(Heart_GetRxFlag() == 1)
    {
        // Rx_Heart[0] 是心跳值
        Serial.print("H: ");
        Serial.println(Rx_Heart[0]);
    }
    
    if(Breath_GetRxFlag() == 1)
    {
        // Rx_Breath[0] 是呼吸值
        Serial.print("B: ");
        Serial.println(Rx_Breath[0]);
    }
    
    // if(Person_GetRxFlag() == 1)
    // {
    //     if(Rx_Person[0] == 0x00)
    //     {
    //         Serial.println("Person: No Person");
    //     }
    //     else if(Rx_Person[0] == 0x01)
    //     {
    //         Serial.println("Person: Exist Person");
    //     }
    // }
    
    // 适当延迟，防止Loop运行过快占用过多CPU
    delay(10); 
}