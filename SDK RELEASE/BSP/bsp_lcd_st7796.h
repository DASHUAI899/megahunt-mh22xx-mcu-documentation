/**
 * @file    bsp_lcd_st7796.h
 * @brief   ST7796 320x480 8080-parallel (FSMC 8-bit) LCD board support driver.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef BSP_LCD_ST7796_H
#define BSP_LCD_ST7796_H

#include <stdbool.h>
#include <stdint.h>
#include "mh22xx.h"
#include "bsp_lcd_fonts.h"

#ifdef __cplusplus
extern "C" {
#endif

/* FSMC Bank1 NORSRAM4 command and data addresses (A0 on PB13 selects DC) */
#define FSMC_Addr_ST7796_CMD        ((uint32_t)0x6C000000UL)
#define FSMC_Addr_ST7796_DATA       ((uint32_t)0x6C000001UL)
#define FSMC_Bank1_NORSRAMx         FSMC_BANK1_NORSRAM4

/* Control pins */
#define ST7796_CS_CLK               RCC_APB2_GPIOA
#define ST7796_CS_PORT              GPIOA
#define ST7796_CS_PIN               GPIO_PIN_7

#define ST7796_DC_CLK               RCC_APB2_GPIOB
#define ST7796_DC_PORT              GPIOB
#define ST7796_DC_PIN               GPIO_PIN_13

#define ST7796_WR_CLK               RCC_APB2_GPIOA
#define ST7796_WR_PORT              GPIOA
#define ST7796_WR_PIN               GPIO_PIN_6

#define ST7796_RD_CLK               RCC_APB2_GPIOA
#define ST7796_RD_PORT              GPIOA
#define ST7796_RD_PIN               GPIO_PIN_8

#ifndef ST7796_RST_PIN
#define ST7796_RST_CLK              RCC_APB2_GPIOC
#define ST7796_RST_PORT             GPIOC
#define ST7796_RST_PIN              GPIO_PIN_15
#endif

#ifndef ST7796_BK_PIN
#define ST7796_BK_CLK               RCC_APB2_GPIOC
#define ST7796_BK_PORT              GPIOC
#define ST7796_BK_PIN               GPIO_PIN_14
#endif

/* 8-bit parallel data pins D0..D7 */
#define ST7796_D0_CLK               RCC_APB2_GPIOB
#define ST7796_D0_PORT              GPIOB
#define ST7796_D0_PIN               GPIO_PIN_14

#define ST7796_D1_CLK               RCC_APB2_GPIOB
#define ST7796_D1_PORT              GPIOB
#define ST7796_D1_PIN               GPIO_PIN_15

#define ST7796_D2_CLK               RCC_APB2_GPIOA
#define ST7796_D2_PORT              GPIOA
#define ST7796_D2_PIN               GPIO_PIN_0

#define ST7796_D3_CLK               RCC_APB2_GPIOA
#define ST7796_D3_PORT              GPIOA
#define ST7796_D3_PIN               GPIO_PIN_1

#define ST7796_D4_CLK               RCC_APB2_GPIOA
#define ST7796_D4_PORT              GPIOA
#define ST7796_D4_PIN               GPIO_PIN_2

#define ST7796_D5_CLK               RCC_APB2_GPIOA
#define ST7796_D5_PORT              GPIOA
#define ST7796_D5_PIN               GPIO_PIN_3

#define ST7796_D6_CLK               RCC_APB2_GPIOA
#define ST7796_D6_PORT              GPIOA
#define ST7796_D6_PIN               GPIO_PIN_4

#define ST7796_D7_CLK               RCC_APB2_GPIOA
#define ST7796_D7_PORT              GPIOA
#define ST7796_D7_PIN               GPIO_PIN_5

/* Panel geometry */
#define ST7796_DispWindow_X_Star    0U
#define ST7796_DispWindow_Y_Star    0U
#define ST7796_LESS_PIXEL           320U
#define ST7796_MORE_PIXEL           480U
#define LCD_WIDTH                   320U
#define LCD_HEIGHT                  480U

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
#define BROWN                       0xBC40U
#define BRRED                       0xFC07U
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

extern lcd_dev_t lcddev;
extern uint16_t  LCD_X_LENGTH;
extern uint16_t  LCD_Y_LENGTH;
extern uint8_t   LCD_SCAN_MODE;
extern uint16_t  POINT_COLOR;
extern uint16_t  BACK_COLOR;

/* Low-level FSMC access */
void     st7796_write_cmd(uint8_t cmd);
void     st7796_write_data(uint8_t data);
uint8_t  st7796_read_data(void);

/* Initialization and control */
void     st7796_init(void);
void     st7796_rst(void);
void     st7796_back_led_control(bool enable);
void     lcd_scan_dir(uint8_t dir);
void     st7796_gram_scan(uint8_t option);
uint16_t st7796_read_id(uint8_t cmd);

/* DMA helper */
void     lcd_dma_init(void);
void     dma_send_data(uint16_t *data, uint32_t data_len);

/* Window and drawing primitives */
void     st7796_open_window(uint16_t x, uint16_t y, uint16_t width, uint16_t height);
void     st7796_open_window_xy(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
void     lcd_set_window(uint16_t sx, uint16_t sy, uint16_t width, uint16_t height);
void     st7796_fill_color(uint32_t count, uint16_t color);
void     st7796_clear(uint16_t x, uint16_t y, uint16_t width, uint16_t height);
void     lcd_clear(uint16_t color);
void     st7796_set_point_pixel(uint16_t x, uint16_t y);
uint16_t st7796_get_point_pixel(uint16_t x, uint16_t y);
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

#endif /* BSP_LCD_ST7796_H */
