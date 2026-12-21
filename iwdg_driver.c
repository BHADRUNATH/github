/*
 * iwdg_driver.c
 *
 *  Created on: 21-Dec-2026
 *      Author: Bhadrunath
 */
#include "iwdg_driver.h"

Status_t IWDG_Init(uint16_t timeout_ms) 
    // LSI (~32 kHz) / 32 prescaler = 1 kHz (1 ms per tick). Max 12-bit RLR = 4095 ms 
    if ((timeout_ms == 0U) || (timeout_ms > 4095U)) {
        return STATUS_INVALID_PARAM;
    }

    // 1. Start IWDG (also enables LSI automatically) 
    IWDG->KR = IWDG_KEY_ENABLE;

    // 2. Unlock PR and RLR registers 
    IWDG->KR = IWDG_KEY_WRITE_ACCESS;

    // 3. Set Prescaler = /32 (PR = 0x03) and Reload Value 
    IWDG->PR  = 0x03UL;
    IWDG->RLR = (uint32_t)(timeout_ms - 1U);

    // 4. Wait for registers to synchronize with LSI domain 
    uint32_t timeout = IWDG_SYNC_TIMEOUT;
    while (READ_BIT(IWDG->SR, IWDG_SR_PVU | IWDG_SR_RVU)) {
        if (--timeout == 0UL) {
            return STATUS_TIMEOUT;
        }
    }

    //* 5. Reload counter to start fresh 
    IWDG->KR = IWDG_KEY_RELOAD;

    return STATUS_OK;
}

void IWDG_Refresh(void) {
    IWDG->KR = IWDG_KEY_RELOAD;
}

uint8_t IWDG_WasResetByWatchdog(void) {
    uint8_t was_iwdg = READ_BIT(RCC_CSR, RCC_CSR_IWDGRSTF) ? 1U : 0U;
    // Clear all reset flags so the next boot reads cleanly 
    SET_BIT(RCC_CSR, RCC_CSR_RMVF);
    return was_iwdg;
}


