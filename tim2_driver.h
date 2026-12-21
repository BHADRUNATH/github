/*
 * tim2_driver.h
 *
 *  Created on: 21-Dec-2026
 *      Author: Bhadrunath
 */

#ifndef INC_TIM2_DRIVER_H_
#define INC_TIM2_DRIVER_H_



#include "stm32f401xx.h"

Status_t TIM2_Init(uint32_t pclk1_mhz);
uint32_t TIM2_GetTicks(void);
uint8_t  TIM2_ConsumeSampleFlag(void);


#endif /* INC_TIM2_DRIVER_H_ */
