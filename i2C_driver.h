#ifndef INC_I2C_DRIVER_C_
#define INC_I2C_DRIVER_C_

#include "stm32f401_regs.h"


#define I2C1_PCLK1_MHZ        16U
#define I2C1_TIMEOUT_CYCLES   50000UL

Status_t I2C1_Init(void);
Status_t I2C1_RecoverBus(void);
Status_t I2C1_MemWrite(uint8_t dev_addr, uint8_t reg_addr, const uint8_t *data, uint16_t len);
Status_t I2C1_MemRead(uint8_t dev_addr, uint8_t reg_addr, uint8_t *buf, uint16_t len);

#endif /* I2C_DRIVER_H */
