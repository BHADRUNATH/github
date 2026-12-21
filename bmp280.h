/*
 * bmp280.h
 *
 *  Created on: 21-Dec-2026
 *      Author: Bhadrunath
 */

#ifndef INC_BMP280_H_
#define INC_BMP280_H_



#include "stm32f401xx.h"

// 7-bit I2C Address: 0x76 when SDO=GND, 0x77 when SDO=VDD
#define BMP280_I2C_ADDR       0x76U
#define BMP280_CHIP_ID_VAL    0x58U

// Register Addresses
#define BMP280_REG_CALIB00    0x88U  /
#define BMP280_REG_ID         0xD0U
#define BMP280_REG_RESET      0xE0U
#define BMP280_REG_STATUS     0xF3U
#define BMP280_REG_CTRL_MEAS  0xF4U
#define BMP280_REG_CONFIG     0xF5U
#define BMP280_REG_PRESS_MSB  0xF7U

typedef struct {
    int32_t  temp_c_x100;     // Temperature in 0.01 degC
    uint32_t press_pa;        // Pressure in Pascals
} BMP280_Data_t;

Status_t BMP280_Init(void);
Status_t BMP280_ReadData(BMP280_Data_t *out);




#endif /* INC_BMP280_H_ */
