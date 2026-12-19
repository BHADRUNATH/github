/*
 * gpio_driver.h
 *
 *  Created on: 19-Dec-2026
 *      Author: Bhadrunath
 */

#ifndef INC_GPIO_DRIVER_H_
#define INC_GPIO_DRIVER_H_



#include "stm32f401_regs.h"

typedef enum {
    GPIO_MODE_INPUT  = 0x00U,
    GPIO_MODE_OUTPUT = 0x01U,
    GPIO_MODE_AF     = 0x02U,
    GPIO_MODE_ANALOG = 0x03U
} GPIO_Mode_t;

typedef enum {
    GPIO_OTYPE_PP = 0x00U,    // Push-Pull 
    GPIO_OTYPE_OD = 0x01U     //Open-Drain 
} GPIO_OType_t;

typedef enum {
    GPIO_SPEED_LOW    = 0x00U,
    GPIO_SPEED_MEDIUM = 0x01U,
    GPIO_SPEED_FAST   = 0x02U,
    GPIO_SPEED_HIGH   = 0x03U
} GPIO_Speed_t;

typedef enum {
    GPIO_PUPD_NONE = 0x00U,
    GPIO_PUPD_UP   = 0x01U,
    GPIO_PUPD_DOWN = 0x02U
} GPIO_PuPd_t;

typedef struct {
    uint8_t      pin;      
    GPIO_Mode_t  mode;
    GPIO_OType_t otype;
    GPIO_Speed_t speed;
    GPIO_PuPd_t  pupd;
    uint8_t      alt_func;    
} GPIO_Config_t;

Status_t GPIO_Init(GPIO_RegDef_t *port, const GPIO_Config_t *cfg);
void     GPIO_WritePin(GPIO_RegDef_t *port, uint8_t pin, uint8_t state);
void     GPIO_TogglePin(GPIO_RegDef_t *port, uint8_t pin);
uint8_t  GPIO_ReadPin(const GPIO_RegDef_t *port, uint8_t pin);

#endif /* GPIO_DRIVER_H */



