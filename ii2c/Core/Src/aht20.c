#include "aht20.h"
#include "i2c.h"
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_def.h"
#include "stm32f1xx_hal_i2c.h"
#include <stdint.h>
#define AHT20_ADDRESS 0x70
void AHT20_Init(void){
    uint8_t readBuffer;
    HAL_Delay(40);
    HAL_I2C_Master_Receive_IT(&hi2c1, AHT20_ADDRESS, &readBuffer, 1);
    if((readBuffer & 0x08) == 0x00){
        uint8_t sendBuffer[3]={0xBE,0x08,0x00};
        HAL_I2C_Master_Transmit_IT(&hi2c1, AHT20_ADDRESS, sendBuffer, 3);   
    }
}
void AHT20_Read(float* Temperrature,float* Humidity){
    uint8_t sendBuffer[3]={0xAC,0X33,0X00};
    HAL_I2C_Master_Transmit_IT(&hi2c1, AHT20_ADDRESS, sendBuffer, 3);
    HAL_Delay(75);
    uint8_t receiveBuffer[6];
    HAL_I2C_Master_Receive_IT(&hi2c1, AHT20_ADDRESS, receiveBuffer, 6);
    if((receiveBuffer[0] & 0x80)==0x00){
        uint32_t data=0;
        data=((uint32_t)receiveBuffer[3]>>4)+((uint32_t)receiveBuffer[2]<<4)+((uint32_t)receiveBuffer[1]<<12);
        *Humidity=data*100.0f/(1<<20);

        data=(((uint32_t)receiveBuffer[3] & 0x0F)<<16)+((uint32_t)receiveBuffer[4]<<8)+(uint32_t)receiveBuffer[5];
        *Temperrature=(data*200.0f/(1<<20))-50;
    }
}