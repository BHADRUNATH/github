#include "exti_driver.h"
#include "rcc_driver.h"
#include "gpio_driver.h"
#include "tim2_driver.h"

static volatile uint8_t  btn_pressed_flag = 0U;
static volatile uint32_t last_press_tick  = 0UL;

Status_t EXTI0_Init(void) {

    RCC_EnableClock(RCC_PERIPH_GPIOA);
    RCC_EnableClock(RCC_PERIPH_SYSCFG);

    GPIO_Config_t btn_cfg = {
        .pin = 0, .mode = GPIO_MODE_INPUT, .otype = GPIO_OTYPE_PP,
        .speed = GPIO_SPEED_LOW, .pupd = GPIO_PUPD_UP
    };
    GPIO_Init(GPIOA, &btn_cfg);

    MODIFY_REG(SYSCFG->EXTICR[0], 0xFUL, 0x0UL);

    SET_BIT(EXTI->IMR,  EXTI_LINE0);
    SET_BIT(EXTI->FTSR, EXTI_LINE0);
    CLEAR_BIT(EXTI->RTSR, EXTI_LINE0);

    EXTI->PR   = EXTI_LINE0;
    NVIC_ISER0 = (1UL << EXTI0_IRQn);

    return STATUS_OK;
}

uint8_t EXTI0_ConsumeButtonPress(void) {
    if (btn_pressed_flag) {
        btn_pressed_flag = 0U;
        return 1U;
    }
    return 0U;
}

void EXTI0_IRQHandler(void) {
    if (READ_BIT(EXTI->PR, EXTI_LINE0)) {

        EXTI->PR = EXTI_LINE0;

        uint32_t now = TIM2_GetTicks();
        if ((now - last_press_tick) >= BUTTON_DEBOUNCE_MS) {
            last_press_tick  = now;
            btn_pressed_flag = 1U;
        }
    }
}
