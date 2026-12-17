#ifndef RCC_DRIVER_H
#define RCC_DRIVER_H

#include "stm32f401_regs.h"

typedef enum {
    RCC_PERIPH_GPIOA = 0,
    RCC_PERIPH_GPIOB,
    RCC_PERIPH_GPIOC,
    RCC_PERIPH_TIM2,
    RCC_PERIPH_USART2,
    RCC_PERIPH_I2C1,
    RCC_PERIPH_SYSCFG
} RCC_Periph_t;

Status_t RCC_EnableClock(RCC_Periph_t periph);
Status_t RCC_DisableClock(RCC_Periph_t periph);
Status_t RCC_ResetPeriph(RCC_Periph_t periph);

#endif /* RCC_DRIVER_H */