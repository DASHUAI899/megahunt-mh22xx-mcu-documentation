/**
 * @file    bsp_lcd_fonts.h
 * @brief   Shared ASCII bitmap fonts (8x16, 16x24, 24x32) for MH22xx LCD demos.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef BSP_LCD_FONTS_H
#define BSP_LCD_FONTS_H

#include <stdint.h>

typedef struct {
    const uint8_t *table;
    uint16_t       Width;
    uint16_t       Height;
} bsp_font_t;

typedef bsp_font_t sFONT;

extern bsp_font_t Font24x32;
extern bsp_font_t Font16x24;
extern bsp_font_t Font8x16;

#define LINE(x)   ((x) * (((sFONT *)lcd_get_font())->Height))
#define LINEY(x)  ((x) * (((sFONT *)lcd_get_font())->Width))
#define GetGBKCode(ucBuffer, usChar)

#endif /* BSP_LCD_FONTS_H */
