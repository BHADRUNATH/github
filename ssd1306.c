#include "ssd1306.h"
#include "i2c_driver.h"
#include <stddef.h>

typedef struct {
    char    ch;
    uint8_t cols[5];
} Glyph5x7_t;

static const Glyph5x7_t font_table[] = {
    {' ', {0x00, 0x00, 0x00, 0x00, 0x00}},
    {'-', {0x08, 0x08, 0x08, 0x08, 0x08}},
    {'.', {0x00, 0x60, 0x60, 0x00, 0x00}},
    {':', {0x00, 0x36, 0x36, 0x00, 0x00}},
    {'0', {0x3E, 0x41, 0x41, 0x41, 0x3E}},
    {'1', {0x00, 0x42, 0x7F, 0x40, 0x00}},
    {'2', {0x62, 0x51, 0x49, 0x49, 0x46}},
    {'3', {0x22, 0x41, 0x49, 0x49, 0x36}},
    {'4', {0x18, 0x14, 0x12, 0x7F, 0x10}},
    {'5', {0x27, 0x45, 0x45, 0x45, 0x39}},
    {'6', {0x3C, 0x4A, 0x49, 0x49, 0x30}},
    {'7', {0x01, 0x71, 0x09, 0x05, 0x03}},
    {'8', {0x36, 0x49, 0x49, 0x49, 0x36}},
    {'9', {0x06, 0x49, 0x49, 0x29, 0x1E}},
    {'A', {0x7E, 0x11, 0x11, 0x11, 0x7E}},
    {'C', {0x3E, 0x41, 0x41, 0x41, 0x22}},
    {'E', {0x7F, 0x49, 0x49, 0x49, 0x41}},
    {'F', {0x7F, 0x09, 0x09, 0x09, 0x01}},
    {'H', {0x7F, 0x08, 0x08, 0x08, 0x7F}},
    {'K', {0x7F, 0x08, 0x14, 0x22, 0x41}},
    {'L', {0x7F, 0x40, 0x40, 0x40, 0x40}},
    {'O', {0x3E, 0x41, 0x41, 0x41, 0x3E}},
    {'P', {0x7F, 0x09, 0x09, 0x09, 0x06}},
    {'R', {0x7F, 0x09, 0x19, 0x29, 0x46}},
    {'S', {0x26, 0x49, 0x49, 0x49, 0x32}},
    {'T', {0x01, 0x01, 0x7F, 0x01, 0x01}}
};

#define FONT_TABLE_LEN (sizeof(font_table) / sizeof(font_table[0]))

static Status_t SSD1306_WriteCmd(uint8_t cmd) {
    return I2C1_MemWrite(SSD1306_I2C_ADDR, SSD1306_CTRL_CMD, &cmd, 1U);
}

static const uint8_t *SSD1306_FindGlyph(char c) {

    if ((c >= 'a') && (c <= 'z')) {
        c = (char)(c - ('a' - 'A'));
    }
    for (uint32_t i = 0; i < FONT_TABLE_LEN; i++) {
        if (font_table[i].ch == c) {
            return font_table[i].cols;
        }
    }
    return font_table[0].cols;
}

Status_t SSD1306_Init(void) {
    static const uint8_t init_cmds[] = {
        0xAEU,
        0x20U, 0x02U,
        0xB0U,
        0xC8U,
        0x00U,
        0x10U,
        0x40U,
        0x81U, 0x7FU,
        0xA1U,
        0xA6U,
        0xA8U, 0x3FU,
        0xA4U,
        0xD3U, 0x00U,
        0xD5U, 0x80U,
        0xD9U, 0xF1U,
        0xDAU, 0x12U,
        0xDBU, 0x40U,
        0x8DU, 0x14U,
        0xAFU
    };

    for (uint32_t i = 0; i < sizeof(init_cmds); i++) {
        Status_t status = SSD1306_WriteCmd(init_cmds[i]);
        if (status != STATUS_OK) {
            return status;
        }
    }

    return SSD1306_Clear();
}

Status_t SSD1306_SetCursor(uint8_t page, uint8_t col) {
    if ((page >= SSD1306_PAGES) || (col >= SSD1306_WIDTH)) {
        return STATUS_INVALID_PARAM;
    }

    Status_t status;
    status = SSD1306_WriteCmd((uint8_t)(0xB0U | (page & 0x07U)));
    if (status != STATUS_OK) return status;

    status = SSD1306_WriteCmd((uint8_t)(0x00U | (col & 0x0FU)));
    if (status != STATUS_OK) return status;

    return SSD1306_WriteCmd((uint8_t)(0x10U | ((col >> 4) & 0x0FU)));
}

Status_t SSD1306_Clear(void) {
    static const uint8_t zeros[16] = {0};

    for (uint8_t page = 0; page < SSD1306_PAGES; page++) {
        Status_t status = SSD1306_SetCursor(page, 0U);
        if (status != STATUS_OK) return status;

        for (uint8_t chunk = 0; chunk < 8U; chunk++) {
            status = I2C1_MemWrite(SSD1306_I2C_ADDR, SSD1306_CTRL_DATA, zeros, 16U);
            if (status != STATUS_OK) return status;
        }
    }
    return STATUS_OK;
}

Status_t SSD1306_DrawString(uint8_t page, uint8_t col, const char *str) {
    if (str == NULL) {
        return STATUS_INVALID_PARAM;
    }

    Status_t status = SSD1306_SetCursor(page, col);
    if (status != STATUS_OK) return status;

    uint8_t glyph_buf[6];
    glyph_buf[5] = 0x00U;

    while ((*str != '\0') && (col <= (SSD1306_WIDTH - 6U))) {
        const uint8_t *cols = SSD1306_FindGlyph(*str++);
        for (uint8_t i = 0; i < 5U; i++) {
            glyph_buf[i] = cols[i];
        }


        status = I2C1_MemWrite(SSD1306_I2C_ADDR, SSD1306_CTRL_DATA, glyph_buf, 6U);
        if (status != STATUS_OK) return status;

        col += 6U;
    }
    return STATUS_OK;
}
