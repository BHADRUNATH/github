
#ifndef INC_EXTI_DRIVER_H_
#define INC_EXTI_DRIVER_H_



#include "stm32f401xx.h"

#define BUTTON_DEBOUNCE_MS    50UL

Status_t EXTI0_Init(void);
uint8_t  EXTI0_ConsumeButtonPress(void);




#endif /* INC_EXTI_DRIVER_H_ */
