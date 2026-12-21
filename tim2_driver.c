/*
 * tim2_driver.c
 *
 *  Created on: 21-Dec-2026
 *      Author: Bhadrunath
 */

#include "tim2_driver.h"
#include "rcc_driver.h"

static volatile uint32_t ms_ticks    = 0UL;
static volatile uint8_t  sample_flag = 0U;

Status_t TIM2_Init(uint32_t pclk1_mhz) {
    if (pclk1_mhz == 0UL) {
        return STATUS_INVALID_PARAM;
    }

    RCC_EnableClock(RCC_PERIPH_TIM2);

    // Stop counter before configuration 
    CLEAR_BIT(TIM2->CR1, TIM_CR1_CEN);

    // 1. Prescaler -> 1 MHz timer clock (1 us per tick) 
    TIM2->PSC = pclk1_mhz - 1UL;

    // 2. Auto-reload -> 1000 ticks = 1 ms interrupt period 
    TIM2->ARR = 1000UL - 1UL;
    TIM2->CNT = 0UL;

    // 3. Force update event to load shadow registers, then clear UIF 
    SET_BIT(TIM2->EGR, TIM_EGR_UG);
    CLEAR_BIT(TIM2->SR, TIM_SR_UIF);

    // 4. Enable Update Interrupt & NVIC IRQ 28 
    SET_BIT(TIM2->DIER, TIM_DIER_UIE);
    NVIC_ISER0 = (1UL << TIM2_IRQn);

    // 5. Start Timer 
    SET_BIT(TIM2->CR1, TIM_CR1_CEN);

    return STATUS_OK;
}

uint32_t TIM2_GetTicks(void) {
    return ms_ticks;
}

uint8_t TIM2_ConsumeSampleFlag(void) {
    if (sample_flag) {
        sample_flag = 0U;
        return 1U;
    }
    return 0U;
}

/* ============================================================================
 * TIM2 Interrupt Service Routine (Overrides Weak Startup Vector)
 * ========================================================================== */
void TIM2_IRQHandler(void) {
    if (READ_BIT(TIM2->SR, TIM_SR_UIF)) {
        CLEAR_BIT(TIM2->SR, TIM_SR_UIF);

        ms_ticks++;
        if ((ms_ticks % 1000UL) == 0UL) {
            sample_flag = 1U;
        }
    }
}

