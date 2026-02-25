#ifndef __POTENTIOMETER_H__
#define __POTENTIOMETER_H__

#include <Arduino.h>
#define Pot_Pin 19

void Pot_Init(void);
uint8_t Pot_ReadPercent(void);

#endif