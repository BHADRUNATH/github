/*
 * ssd1306.h
 *
 *  Created on: 21-Dec-2026
 *      Author: Bhadrunath
 */

#ifndef INC_SSD1306_H_
#define INC_SSD1306_H_


#include "stm32f401xx.h"

#define SSD1306_I2C_ADDR      0x3CU
#define SSD1306_CTRL_CMD      0x00U
#define SSD1306_CTRL_DATA     0x40U
#define SSD1306_WIDTH         128U
#define SSD1306_PAGES         8U

Status_t SSD1306_Init(void);
Status_t SSD1306_Clear(void);
Status_t SSD1306_SetCursor(uint8_t page, uint8_t col);
Status_t SSD1306_DrawString(uint8_t page, uint8_t col, const char *str);





#endif /* INC_SSD1306_H_ */
