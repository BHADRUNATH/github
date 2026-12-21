/*
 * i2C_driver.c
 *
 *  Created on: 19-Dec-2026
 *      Author: Bhadrunath
 */
#include "i2c_driver.h"

#include "gpio_driver.h"
#include <stddef.h>

/* ============================================================================
 * Internal Helper
 * ========================================================================== */
static Status_t I2C1_WaitFlag(volatile uint32_t *reg, uint32_t mask, uint8_t expected) {
    uint32_t timeout = I2C1_TIMEOUT_CYCLES;

    while ((((*reg) & mask) ? 1U : 0U) != expected) {
        
        if (READ_BIT(I2C1->SR1, I2C_SR1_AF)) {
            CLEAR_BIT(I2C1->SR1, I2C_SR1_AF);
            SET_BIT(I2C1->CR1, I2C_CR1_STOP);
            return STATUS_NACK;
        }
       
        if (READ_BIT(I2C1->SR1, I2C_SR1_BERR | I2C_SR1_ARLO)) {
            CLEAR_BIT(I2C1->SR1, I2C_SR1_BERR | I2C_SR1_ARLO);
            SET_BIT(I2C1->CR1, I2C_CR1_STOP);
            return STATUS_BUS_ERR;
        }
        if (--timeout == 0UL) {
            SET_BIT(I2C1->CR1, I2C_CR1_STOP);
            return STATUS_TIMEOUT;
        }
    }
    return STATUS_OK;
}

static void I2C1_ClearADDR(void) {
    volatile uint32_t dummy = I2C1->SR1;
    dummy = I2C1->SR2;
    (void)dummy;
}

/* ============================================================================
 * Public APIs
 * ========================================================================== */
Status_t I2C1_Init(void) {
    RCC_EnableClock(RCC_PERIPH_I2C1);

    // Software reset I2C1 to clear any stale BUSY flag 
    SET_BIT(I2C1->CR1, I2C_CR1_SWRST);
    CLEAR_BIT(I2C1->CR1, I2C_CR1_SWRST);

    // Disable peripheral before configuring timing
    CLEAR_BIT(I2C1->CR1, I2C_CR1_PE);

    // 1. Peripheral input clock frequency (16 MHz)
    I2C1->CR2 = (I2C1_PCLK1_MHZ & 0x3FUL);

    // 2. Standard Mode (100 kHz): CCR = PCLK1 / (2 * 100kHz) = 80
    I2C1->CCR = (I2C1_PCLK1_MHZ * 1000000UL) / (2UL * 100000UL);

    // 3. Max Rise Time (1000 ns): TRISE = PCLK1_MHz + 1 = 17
    I2C1->TRISE = I2C1_PCLK1_MHZ + 1U;

    // 4. Enable I2C1 peripheral
    SET_BIT(I2C1->CR1, I2C_CR1_PE);

    return STATUS_OK;
}

Status_t I2C1_RecoverBus(void) {
    // Temporarily switch PB6 (SCL) to Open-Drain GPIO output
    CLEAR_BIT(I2C1->CR1, I2C_CR1_PE);

    GPIO_Config_t scl_gpio = {
        .pin = 6, .mode = GPIO_MODE_OUTPUT, .otype = GPIO_OTYPE_OD,
        .speed = GPIO_SPEED_FAST, .pupd = GPIO_PUPD_UP
    };
    GPIO_Init(GPIOB, &scl_gpio);

    //Clock 9 SCL pulses to force any stuck slave to release SDA
    for (uint8_t i = 0; i < 9U; i++) {
        GPIO_WritePin(GPIOB, 6, 0);
        for (volatile uint32_t d = 0; d < 100; d++) {}
        GPIO_WritePin(GPIOB, 6, 1);
        for (volatile uint32_t d = 0; d < 100; d++) {}
    }

    // Restore PB6 back to AF4 (I2C1_SCL) and re-init peripheral
    GPIO_Config_t scl_af = {
        .pin = 6, .mode = GPIO_MODE_AF, .otype = GPIO_OTYPE_OD,
        .speed = GPIO_SPEED_FAST, .pupd = GPIO_PUPD_UP, .alt_func = 4
    };
    GPIO_Init(GPIOB, &scl_af);

    RCC_ResetPeriph(RCC_PERIPH_I2C1);
    return I2C1_Init();
}

Status_t I2C1_MemWrite(uint8_t dev_addr, uint8_t reg_addr, const uint8_t *data, uint16_t len) {
    if ((data == NULL) && (len > 0U)) {
        return STATUS_INVALID_PARAM;
    }

    Status_t status = I2C1_WaitFlag(&I2C1->SR2, I2C_SR2_BUSY, 0U);
    if (status != STATUS_OK) return status;

    //1. Generate START
    SET_BIT(I2C1->CR1, I2C_CR1_START);
    status = I2C1_WaitFlag(&I2C1->SR1, I2C_SR1_SB, 1U);
    if (status != STATUS_OK) return status;

    // 2. Send 7-bit Slave Address + Write (0)
    I2C1->DR = (uint32_t)(dev_addr << 1);
    status = I2C1_WaitFlag(&I2C1->SR1, I2C_SR1_ADDR, 1U);
    if (status != STATUS_OK) return status;
    I2C1_ClearADDR();

    // 3. Send Target Register Address
    status = I2C1_WaitFlag(&I2C1->SR1, I2C_SR1_TXE, 1U);
    if (status != STATUS_OK) return status;
    I2C1->DR = reg_addr;

    // 4. Send Payload Bytes
    for (uint16_t i = 0; i < len; i++) {
        status = I2C1_WaitFlag(&I2C1->SR1, I2C_SR1_TXE, 1U);
        if (status != STATUS_OK) return status;
        I2C1->DR = data[i];
    }

    // 5. Wait for Byte Transfer Finished & Generate STOP
    status = I2C1_WaitFlag(&I2C1->SR1, I2C_SR1_BTF, 1U);
    SET_BIT(I2C1->CR1, I2C_CR1_STOP);

    return status;
}

Status_t I2C1_MemRead(uint8_t dev_addr, uint8_t reg_addr, uint8_t *buf, uint16_t len) {
    if ((buf == NULL) || (len == 0U)) {
        return STATUS_INVALID_PARAM;
    }

    Status_t status = I2C1_WaitFlag(&I2C1->SR2, I2C_SR2_BUSY, 0U);
    if (status != STATUS_OK) return status;

    // 1. START -> Send Slave Address (Write) -> Send Register Address
    SET_BIT(I2C1->CR1, I2C_CR1_START);
    status = I2C1_WaitFlag(&I2C1->SR1, I2C_SR1_SB, 1U);
    if (status != STATUS_OK) return status;

    I2C1->DR = (uint32_t)(dev_addr << 1);
    status = I2C1_WaitFlag(&I2C1->SR1, I2C_SR1_ADDR, 1U);
    if (status != STATUS_OK) return status;
    I2C1_ClearADDR();

    status = I2C1_WaitFlag(&I2C1->SR1, I2C_SR1_TXE, 1U);
    if (status != STATUS_OK) return status;
    I2C1->DR = reg_addr;

    status = I2C1_WaitFlag(&I2C1->SR1, I2C_SR1_BTF, 1U);
    if (status != STATUS_OK) return status;

    //2. Repeated START -> Send Slave Address
    SET_BIT(I2C1->CR1, I2C_CR1_START);
    status = I2C1_WaitFlag(&I2C1->SR1, I2C_SR1_SB, 1U);
    if (status != STATUS_OK) return status;

    I2C1->DR = (uint32_t)((dev_addr << 1) | 0x01U);
    status = I2C1_WaitFlag(&I2C1->SR1, I2C_SR1_ADDR, 1U);
    if (status != STATUS_OK) return status;

    // 3. Read Data (Single-byte vs Multi-byte ACK/STOP sequence per RM0368)
    if (len == 1U) {
        CLEAR_BIT(I2C1->CR1, I2C_CR1_ACK);
        I2C1_ClearADDR();
        SET_BIT(I2C1->CR1, I2C_CR1_STOP);

        status = I2C1_WaitFlag(&I2C1->SR1, I2C_SR1_RXNE, 1U);
        if (status != STATUS_OK) return status;
        buf[0] = (uint8_t)I2C1->DR;
    } else {
        SET_BIT(I2C1->CR1, I2C_CR1_ACK);
        I2C1_ClearADDR();

        for (uint16_t i = 0; i < len; i++) {
            if (i == (len - 1U)) {
                // Disable ACK and issue STOP before reading the final byte
                CLEAR_BIT(I2C1->CR1, I2C_CR1_ACK);
                SET_BIT(I2C1->CR1, I2C_CR1_STOP);
            }
            status = I2C1_WaitFlag(&I2C1->SR1, I2C_SR1_RXNE, 1U);
            if (status != STATUS_OK) return status;
            buf[i] = (uint8_t)I2C1->DR;
        }
    }

    return STATUS_OK;
}


