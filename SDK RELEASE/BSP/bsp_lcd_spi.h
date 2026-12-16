/**
 * @file    bsp_lcd_spi.h
 * @brief   ST7796 320x480 SPI2 LCD board support driver.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef BSP_LCD_SPI_H
#define BSP_LCD_SPI_H

#include <stdbool.h>
#include <stdint.h>
#include "mh22xx.h"
#include "bsp_lcd_fonts.h"

#ifdef __cplusplus
extern "C" {
#endif

/* SPI LCD control pin macros (BK=PC14, RST=PC15, CS=PB12, DC=PA6) */
#define BK_H                        do { GPIOC->bsrr = (1UL << 14); } while (0);
#define BK_L                        do { GPIOC->brr  = (1UL << 14); } while (0);
#define RST_H                       do { GPIOC->bsrr = (1UL << 15); } while (0);
#define RST_L                       do { GPIOC->brr  = (1UL << 15); } while (0);
#define CS_H                        do { GPIOB->bsrr = (1UL << 12); } while (0);
#define CS_L                        do { GPIOB->brr  = (1UL << 12); } while (0);
#define DC_H                        do { GPIOA->bsrr = (1UL << 6);  } while (0);
#define DC_L                        do { GPIOA->brr  = (1UL << 6);  } while (0);

/* Panel geometry */
#define ST7796_DispWindow_X_Star    0U
#define ST7796_DispWindow_Y_Star    0U
#define ST7796_LESS_PIXEL           320U
#define ST7796_MORE_PIXEL           480U
#define LCD_WIDTH                   320U
#define LCD_HEIGHT                  480U
#define OLED_COLUMN_OFFSET          0U

/* Scan directions */
#define L2R_U2D                     0U
#define L2R_D2U                     1U
#define R2L_U2D                     2U
#define R2L_D2U                     3U
#define U2D_L2R                     4U
#define U2D_R2L                     5U
#define D2U_L2R                     6U
#define D2U_R2L                     7U

/* Common RGB565 colors */
#define WHITE                       0xFFFFU
#define BLACK                       0x0000U
#define GREY                        0xF7DEU
#define GRAY                        0x8430U
#define BLUE                        0x001FU
#define BLUE2                       0x051FU
#define RED                         0xF800U
#define MAGENTA                     0xF81FU
#define GREEN                       0x07E0U
#define CYAN                        0x7FFFU
#define YELLOW                      0xFFE0U
#define BRED                        0xF81FU
#define GRED                        0xFFE0U
#define GBLUE                       0x07FFU
#define BACKGROUND                  BLACK

/* Color order (0x08 = BGR, 0x00 = RGB) */
#define BGR                         0x08U
#define COLORORDER                  BGR

/* ST7796 common commands */
#define CMD_SetCoordinateX          0x2AU
#define CMD_SetCoordinateY          0x2BU
#define CMD_SetPixel                0x2CU

/* LCD device descriptor */
typedef struct {
    uint16_t width;
    uint16_t height;
    uint16_t id;
    uint8_t  dir;
    uint8_t  wramcmd;
    uint8_t  setxcmd;
    uint8_t  setycmd;
} lcd_dev_t;

extern lcd_dev_t  lcddev;
extern spi_reg_t *SPI_TEST;
extern uint16_t   LCD_X_LENGTH;
extern uint16_t   LCD_Y_LENGTH;

/* Low-level SPI access */
void     spi_configuration(void);
void     st7796_write_cmd(uint8_t cmd);
void     st7796_write_data(uint8_t data);

/* Initialization and control */
void     st7796_init(void);
void     st7796_rst(void);
void     st7796_reg_config(void);
void     lcd_scan_dir(uint8_t dir);
void     lcd_display_dir(uint8_t dir);
void     ili9488_gram_scan(uint8_t option);

/* DMA helper */
void     lcd_dma_init(void);
void     dma_send_data(uint16_t *data, uint32_t data_len);

/* Window and drawing primitives */
void     st7796_open_window(uint16_t x, uint16_t y, uint16_t width, uint16_t height);
void     st7796_open_window_xy(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
void     lcd_set_window(uint16_t sx, uint16_t sy, uint16_t width, uint16_t height);
void     st7796_set_cursor(uint16_t x, uint16_t y);
void     st7796_fill_color(uint32_t count, uint16_t color);
void     st7796_clear(uint16_t x, uint16_t y, uint16_t width, uint16_t height);
void     lcd_clear(uint16_t color);
void     st7796_set_point_pixel(uint16_t x, uint16_t y);
uint16_t st7796_read_point(uint16_t x, uint16_t y);
void     st7796_fast_draw_point(uint16_t x, uint16_t y, uint16_t color);
void     st7796_fill(uint16_t sx, uint16_t sy, uint16_t ex, uint16_t ey, uint16_t color);
void     st7796_draw_line(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2);
void     st7796_draw_rectangle(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t filled);
void     st7796_draw_circle(uint16_t x_center, uint16_t y_center, uint16_t radius, uint8_t filled);

/* Text rendering and color/font state */
void     st7796_disp_char_en(uint16_t x, uint16_t y, const char ch);
void     st7796_disp_string_line_en(uint16_t line, char *str);
void     st7796_disp_string_en(uint16_t x, uint16_t y, char *str);
void     st7796_disp_string_en_y_dir(uint16_t x, uint16_t y, char *str);
void     lcd_set_font(sFONT *fonts);
sFONT   *lcd_get_font(void);
void     lcd_clear_line(uint16_t line);
void     lcd_set_back_color(uint16_t color);
void     lcd_set_text_color(uint16_t color);
void     lcd_set_colors(uint16_t text_color, uint16_t back_color);
void     lcd_get_colors(uint16_t *text_color, uint16_t *back_color);

#define LCD_GetFont                 lcd_get_font
#define st7796_open_window1         st7796_open_window_xy

#ifdef __cplusplus
}
#endif

#endif /* BSP_LCD_SPI_H */
