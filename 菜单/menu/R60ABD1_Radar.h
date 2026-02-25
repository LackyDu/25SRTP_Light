#ifndef R60ABD1_RADAR_H
#define R60ABD1_RADAR_H

#include <Arduino.h>

// 雷达接收数据长度定义 (根据您的STM32代码中的数组大小)
#define RX_HEART_LEN     5
#define RX_BREATH_LEN    5
#define RX_DISTANCE_LEN  5
#define RX_ANGLE_LEN     6
#define RX_MOVE_LEN      5
#define RX_SPEED_LEN     5
#define RX_PERSON_LEN    5

// 接收状态机结构体
typedef struct 
{
    uint8_t Count;      // 计数器
    uint8_t High;       // 长度高位
    uint8_t Low;        // 长度低位
    uint16_t Num;       // 数据长度
    uint8_t RxState;    // 当前状态
    uint8_t pData;      // 数据索引
} RxParser_State;

// 接收数据缓冲区 (外部可见)
extern uint8_t Rx_Heart[RX_HEART_LEN];
extern uint8_t Rx_Breath[RX_BREATH_LEN];
extern uint8_t Rx_Distance[RX_DISTANCE_LEN];
extern uint8_t Rx_Angle[RX_ANGLE_LEN];
extern uint8_t Rx_Move[RX_MOVE_LEN];
extern uint8_t Rx_Speed[RX_SPEED_LEN];
extern uint8_t Rx_Person[RX_PERSON_LEN];

// 函数声明

/**
 * @brief 初始化雷达串口。
 * * @param baudRate 波特率 (默认为115200)
 */
void R60ABD1_Radar_Init(long baudRate = 115200);

/**
 * @brief 串口数据解析主函数，应在loop中调用或在串口事件中调用。
 */
void R60ABD1_Radar_Loop();

/**
 * @brief 计算雷达数据包的校验和。
 */
uint8_t CalculateSum(uint8_t Control, uint8_t Command, uint8_t Lenth_H, uint8_t Lenth_L, uint8_t Serial_TxPacket[], uint8_t n);

/**
 * @brief 发送雷达配置/查询数据包。
 */
void Serial_SendPacket(uint8_t Control,uint8_t Command,uint8_t Lenth_H,uint8_t Lenth_L,
						uint8_t Serial_TxPacket[],uint8_t n);

/**
 * @brief 各种数据的接收标志位获取函数。
 */
uint8_t Heart_GetRxFlag(void);
uint8_t Breath_GetRxFlag(void);
uint8_t Distance_GetRxFlag(void);
uint8_t Angle_GetRxFlag(void);
uint8_t Move_GetRxFlag(void);
uint8_t Speed_GetRxFlag(void);
uint8_t Person_GetRxFlag(void);

/**
 * @brief 根据雷达数据字节计算角度值 (原STM32代码中的Get_Angle函数)。
 * * @param Byte1 高位字节
 * @param Byte2 低位字节
 * @return int16_t 角度值
 */
int16_t Get_Angle(uint8_t Byte1, uint8_t Byte2);


#endif