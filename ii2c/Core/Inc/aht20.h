#ifndef AHT20_H_
#define AHT20_H_

#include "i2c.h"
void AHT20_Init(void);
void AHT20_Read(float* Temperrature,float* Humidity);
#endif