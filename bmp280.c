/*
 * bmp280.c
 *
 *  Created on: 21-Dec-2026
 *      Author: Bhadrunath
 */


#include "bmp280.h"
#include "i2c_driver.h"
#include <stddef.h>

typedef struct {
    uint16_t dig_T1;
    int16_t  dig_T2;
    int16_t  dig_T3;
    uint16_t dig_P1;
    int16_t  dig_P2;
    int16_t  dig_P3;
    int16_t  dig_P4;
    int16_t  dig_P5;
    int16_t  dig_P6;
    int16_t  dig_P7;
    int16_t  dig_P8;
    int16_t  dig_P9;
} BMP280_Calib_t;

static BMP280_Calib_t calib;
static int32_t        t_fine = 0;

static Status_t BMP280_ReadCalibration(void) {
    uint8_t raw[24];
    Status_t status = I2C1_MemRead(BMP280_I2C_ADDR, BMP280_REG_PRESS_MSB, raw, 6U);
    if (status != STATUS_OK) {
        return status;
    }

    calib.dig_T1 = (uint16_t)((raw[1]  << 8) | raw[0]);
    calib.dig_T2 = (int16_t) ((raw[3]  << 8) | raw[2]);
    calib.dig_T3 = (int16_t) ((raw[5]  << 8) | raw[4]);
    calib.dig_P1 = (uint16_t)((raw[7]  << 8) | raw[6]);
    calib.dig_P2 = (int16_t) ((raw[9]  << 8) | raw[8]);
    calib.dig_P3 = (int16_t) ((raw[11] << 8) | raw[10]);
    calib.dig_P4 = (int16_t) ((raw[13] << 8) | raw[12]);
    calib.dig_P5 = (int16_t) ((raw[15] << 8) | raw[14]);
    calib.dig_P6 = (int16_t) ((raw[17] << 8) | raw[16]);
    calib.dig_P7 = (int16_t) ((raw[19] << 8) | raw[18]);
    calib.dig_P8 = (int16_t) ((raw[21] << 8) | raw[20]);
    calib.dig_P9 = (int16_t) ((raw[23] << 8) | raw[22]);

    return STATUS_OK;
}

static int32_t BMP280_CompensateTemp(int32_t adc_T) {
    int32_t var1 = ((((adc_T >> 3) - ((int32_t)calib.dig_T1 << 1))) *
                    ((int32_t)calib.dig_T2)) >> 11;
    int32_t var2 = (((((adc_T >> 4) - ((int32_t)calib.dig_T1)) *
                      ((adc_T >> 4) - ((int32_t)calib.dig_T1))) >> 12) *
                    ((int32_t)calib.dig_T3)) >> 14;

    t_fine = var1 + var2;
    return (t_fine * 5 + 128) >> 8;
}

static uint32_t BMP280_CompensatePress(int32_t adc_P) {
    int64_t var1 = ((int64_t)t_fine) - 128000;
    int64_t var2 = var1 * var1 * (int64_t)calib.dig_P6;
    var2 = var2 + ((var1 * (int64_t)calib.dig_P5) << 17);
    var2 = var2 + (((int64_t)calib.dig_P4) << 35);
    var1 = ((var1 * var1 * (int64_t)calib.dig_P3) >> 8) +
           ((var1 * (int64_t)calib.dig_P2) << 12);
    var1 = (((((int64_t)1) << 47) + var1)) * ((int64_t)calib.dig_P1) >> 33;

    if (var1 == 0) {
        return 0UL;
    }

    int64_t p = 1048576 - adc_P;
    p = (((p << 31) - var2) * 3125) / var1;
    var1 = (((int64_t)calib.dig_P9) * (p >> 13) * (p >> 13)) >> 25;
    var2 = (((int64_t)calib.dig_P8) * p) >> 19;
    p = ((p + var1 + var2) >> 8) + (((int64_t)calib.dig_P7) << 4);

    return (uint32_t)(p >> 8);
}

Status_t BMP280_Init(void) {
    uint8_t chip_id = 0U;
    Status_t status = I2C1_MemRead(BMP280_I2C_ADDR, BMP280_REG_ID, &chip_id, 1U);
    if (status != STATUS_OK) {
        return status;
    }
    if (chip_id != BMP280_CHIP_ID_VAL) {
        return STATUS_ERR;
    }

    status = BMP280_ReadCalibration();
    if (status != STATUS_OK) {
        return status;
    }

    uint8_t config_val = (0x04U << 5) | (0x02U << 2);
    status = I2C1_MemWrite(BMP280_I2C_ADDR, BMP280_REG_CONFIG, &config_val, 1U);
    if (status != STATUS_OK) {
        return status;
    }

    uint8_t ctrl_val = (0x02U << 5) | (0x03U << 2) | 0x03U;
    return I2C1_MemWrite(BMP280_I2C_ADDR, BMP280_REG_CTRL_MEAS, &ctrl_val, 1U);
}

Status_t BMP280_ReadData(BMP280_Data_t *out) {
    if (out == NULL) {
        return STATUS_INVALID_PARAM;
    }

    uint8_t raw[6];
    Status_t status = I2C1_MemRead(BMP280_I2C_ADDR, BMP280_REG_PRESS_MSB, raw, 6U);
    if (status != STATUS_OK) {
        return status;
    }

    int32_t adc_P = (int32_t)(((uint32_t)raw[0] << 12) | ((uint32_t)raw[1] << 4) | (raw[2] >> 4));
    int32_t adc_T = (int32_t)(((uint32_t)raw[3] << 12) | ((uint32_t)raw[4] << 4) | (raw[5] >> 4));

    out->temp_c_x100 = BMP280_CompensateTemp(adc_T);
    out->press_pa    = BMP280_CompensatePress(adc_P);

    return STATUS_OK;
}
