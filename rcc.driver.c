#include "rcc_driver.h"
#ifndef SRC_RCC_DRIVER_C_
#define SRC_RCC_DRIVER_C_


Status_t RCC_ResetPeriph(RCC_Periph_t p)
{
    switch (p)
    {
        case RCC_PERIPH_I2C1:
            SET_BIT(RCC->APB1RSTR, RCC_AHB1ENR_I2C1EN); 
            CLEAR_BIT(RCC->APB1RSTR, RCC_AHB1ENR_I2C1EN);
            break;
        case RCC_PERIPH_USART2:
            SET_BIT(RCC->APB1RSTR, RCC_AHB1ENR_USART2EN);
            CLEAR_BIT(RCC->APB1RSTR, RCC_AHB1ENR_USART2EN);
            break;
        case RCC_PERIPH_TIM2:
            SET_BIT(RCC->APB1RSTR, RCC_AHB1ENR_TIM2EN);
            CLEAR_BIT(RCC->APB1RSTR, RCC_AHB1ENR_TIM2EN);
            break;
        default:
            return STATUS_INVALID_PARAM;
    }
    return STATUS_OK;
}

Status_t RCC_DisableClock(RCC_Periph_t periph)
{
    switch (periph)
    {
        case RCC_PERIPH_GPIOA:
            CLEAR_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOAEN);
            break;
        case RCC_PERIPH_GPIOB:
            CLEAR_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOBEN);
            break;
        case RCC_PERIPH_GPIOC:
            CLEAR_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOCEN);
            break;
        case RCC_PERIPH_TIM2:
            CLEAR_BIT(RCC->APB1ENR, RCC_APB1ENR_TIM2EN);
            break;
        case RCC_PERIPH_USART2:
            CLEAR_BIT(RCC->APB1ENR, RCC_APB1ENR_USART2EN);
            break;
        case RCC_PERIPH_I2C1:
            CLEAR_BIT(RCC->APB1ENR, RCC_APB1ENR_I2C1EN);
            break;
        case RCC_PERIPH_SYSCFG:
            CLEAR_BIT(RCC->APB2ENR, RCC_APB2ENR_SYSCFGEN);
            break;
        default:
            return STATUS_INVALID_PARAM;
    }

    return STATUS_OK;
}

Status_t RCC_EnableClock(RCC_Periph_t periph)
{
    switch (periph)
    {
        case RCC_PERIPH_GPIOA:
            SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOAEN);
            break;
        case RCC_PERIPH_GPIOB:
            SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOBEN);
            break;
        case RCC_PERIPH_GPIOC:
            SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOCEN);
            break;
        case RCC_PERIPH_TIM2:
            SET_BIT(RCC->APB1ENR, RCC_APB1ENR_TIM2EN);
            break;
        case RCC_PERIPH_USART2:
            SET_BIT(RCC->APB1ENR, RCC_APB1ENR_USART2EN);
            break;
        case RCC_PERIPH_I2C1:
            SET_BIT(RCC->APB1ENR, RCC_APB1ENR_I2C1EN);
            break;
        case RCC_PERIPH_SYSCFG:
            SET_BIT(RCC->APB2ENR, RCC_APB2ENR_SYSCFGEN);
            break;
        default:
            return STATUS_INVALID_PARAM;
    }

    // pipeline delay hack
    volatile uint32_t tmpVal = RCC->AHB1ENR;
    (void)tmpVal;

    return STATUS_OK;
}