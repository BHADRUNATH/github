/*
 * usart_driver.c
 *
 *  Created on: 21-Dec-2026
 *      Author: Bhadrunath
 */

#include "usart_driver.h"
#include "rcc_driver.h"
#include <stddef.h>

static volatile uint8_t  rx_buf[USART2_RX_BUF_SIZE];
static volatile uint16_t rx_head = 0U;
static volatile uint16_t rx_tail = 0U;

Status_t USART2_Init(uint32_t pclk1_hz, uint32_t baudrate) {
    if ((pclk1_hz == 0UL) || (baudrate == 0UL)) {
        return STATUS_INVALID_PARAM;
    }

    RCC_EnableClock(RCC_PERIPH_USART2);

    CLEAR_BIT(USART2->CR1, USART_CR1_UE);

    uint32_t div_x16 = (pclk1_hz + (baudrate / 2UL)) / baudrate;
    USART2->BRR = div_x16;

    USART2->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_RXNEIE;

    NVIC_ISER1 = (1UL << (USART2_IRQn - 32U));

    SET_BIT(USART2->CR1, USART_CR1_UE);

    return STATUS_OK;
}

Status_t USART2_WriteByte(uint8_t byte) {
    uint32_t timeout = USART2_TX_TIMEOUT;

    while (!READ_BIT(USART2->SR, USART_SR_TXE)) {
        if (--timeout == 0UL) {
            return STATUS_TIMEOUT;
        }
    }
    USART2->DR = byte;
    return STATUS_OK;
}

Status_t USART2_WriteString(const char *str) {
    if (str == NULL) {
        return STATUS_INVALID_PARAM;
    }

    while (*str != '\0') {
        Status_t status = USART2_WriteByte((uint8_t)(*str++));
        if (status != STATUS_OK) {
            return status;
        }
    }
    return STATUS_OK;
}

uint16_t USART2_Available(void) {
    return (uint16_t)((rx_head - rx_tail) & USART2_RX_BUF_MASK);
}

Status_t USART2_ReadByte(uint8_t *out_byte) {
    if (out_byte == NULL) {
        return STATUS_INVALID_PARAM;
    }
    if (rx_head == rx_tail) {
        return STATUS_ERR;
    }

    *out_byte = rx_buf[rx_tail];
    rx_tail = (uint16_t)((rx_tail + 1U) & USART2_RX_BUF_MASK);
    return STATUS_OK;
}

void USART2_IRQHandler(void) {
    uint32_t sr = USART2->SR;

    if (sr & (USART_SR_RXNE | USART_SR_ORE)) {
        uint8_t data = (uint8_t)(USART2->DR & 0xFFU);
        uint16_t next_head = (uint16_t)((rx_head + 1U) & USART2_RX_BUF_MASK);

        if (next_head != rx_tail) {
            rx_buf[rx_head] = data;
            rx_head = next_head;
        }
    }
}
