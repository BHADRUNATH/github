#include "gpio_driver.h"
#include <stddef.h>

Status_t GPIO_Init(GPIO_RegDef_t *port, const GPIO_Config_t *cfg) {
    if ((port == NULL) || (cfg == NULL) || (cfg->pin > 15U)) {
        return STATUS_INVALID_PARAM;
    }

    uint32_t pin = cfg->pin;

    // 1. Configure Mode
    MODIFY_REG(port->MODER, (0x3UL << (pin * 2U)), ((uint32_t)cfg->mode << (pin * 2U)));

    // 2. Configure Output Type
    MODIFY_REG(port->OTYPER, (0x1UL << pin), ((uint32_t)cfg->otype << pin));

    // 3. Configure Output Speed
    MODIFY_REG(port->OSPEEDR, (0x3UL << (pin * 2U)), ((uint32_t)cfg->speed << (pin * 2U)));

    // 4. Configure Pull-Up / Pull-Down (2 bits per pin) */
    MODIFY_REG(port->PUPDR, (0x3UL << (pin * 2U)), ((uint32_t)cfg->pupd << (pin * 2U)));

    // 5. Configure Alternate Function
    if (cfg->mode == GPIO_MODE_AF) {
        if (cfg->alt_func > 15U) {
            return STATUS_INVALID_PARAM;
        }
        uint8_t reg_idx = pin / 8U;
        uint8_t bit_pos = (pin % 8U) * 4U;
        MODIFY_REG(port->AFR[reg_idx], (0xFUL << bit_pos), ((uint32_t)cfg->alt_func << bit_pos));
    }

    return STATUS_OK;
}

void GPIO_WritePin(GPIO_RegDef_t *port, uint8_t pin, uint8_t state) {
    if ((port == NULL) || (pin > 15U)) {
        return;
    }


    if (state) {
        port->BSRR = (1UL << pin);
    } else {
        port->BSRR = (1UL << (pin + 16U));
    }
}

void GPIO_TogglePin(GPIO_RegDef_t *port, uint8_t pin) {
    if ((port == NULL) || (pin > 15U)) {
        return;
    }
    TOGGLE_BIT(port->ODR, (1UL << pin));
}

uint8_t GPIO_ReadPin(const GPIO_RegDef_t *port, uint8_t pin) {
    if ((port == NULL) || (pin > 15U)) {
        return 0U;
    }
    return (uint8_t)((port->IDR >> pin) & 0x1UL);
}
