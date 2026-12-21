/*
 * usart_driver.h
 *
 *  Created on: 21-Dec-2026
 *      Author: Bhadrunath
 */

#ifndef INC_USART_DRIVER_H_
#define INC_USART_DRIVER_H_

#ifndef USART_DRIVER_H
#define USART_DRIVER_H

#include "stm32f401xx.h"

#define USART2_RX_BUF_SIZE    64U          // Must be a power of 2 
#define USART2_RX_BUF_MASK    (USART2_RX_BUF_SIZE - 1U)
#define USART2_TX_TIMEOUT     50000UL

Status_t USART2_Init(uint32_t pclk1_hz, uint32_t baudrate);
Status_t USART2_WriteByte(uint8_t byte);
Status_t USART2_WriteString(const char *str);
uint16_t USART2_Available(void);
Status_t USART2_ReadByte(uint8_t *out_byte);




#endif /* INC_USART_DRIVER_H_ */
