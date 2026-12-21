/*
 * iwdg_driver.h
 *
 *  Created on: 21-Dec-2026
 *      Author: Bhadrunath
 */

#ifndef INC_IWDG_DRIVER_H_
#define INC_IWDG_DRIVER_H_


#include "stm32f401xx.h"

#define IWDG_SYNC_TIMEOUT     50000UL

Status_t IWDG_Init(uint16_t timeout_ms);
void     IWDG_Refresh(void);
uint8_t  IWDG_WasResetByWatchdog(void);





#endif /* INC_IWDG_DRIVER_H_ */
