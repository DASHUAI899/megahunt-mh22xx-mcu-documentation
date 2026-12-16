/**
 * @file    bsp_lcd_st7796.c
 * @brief   ST7796 320x480 8080-parallel (FSMC 8-bit) LCD board support driver.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "bsp_lcd_st7796.h"
#include "bsp_delay.h"

lcd_dev_t lcddev;
uint16_t  LCD_X_LENGTH  = ST7796_LESS_PIXEL;
uint16_t  LCD_Y_LENGTH  = ST7796_MORE_PIXEL;
uint8_t   LCD_SCAN_MODE = 0U;
uint16_t  POINT_COLOR   = BLACK;
uint16_t  BACK_COLOR    = WHITE;

static uint8_t  s_dft_scan_dir = D2U_R2L;
static sFONT   *s_current_font = &Font8x16;
static uint16_t s_text_color   = BLACK;
static uint16_t s_back_color   = WHITE;
static bool     s_dma_ready    = false;
static uint16_t s_dma_buf[1024];

void st7796_write_cmd(uint8_t cmd)
{
    *(volatile uint8_t *)FSMC_Addr_ST7796_CMD = cmd;
}

void st7796_write_data(uint8_t data)
{
    *(volatile uint8_t *)FSMC_Addr_ST7796_DATA = data;
}

uint8_t st7796_read_data(void)
{
    return *(volatile uint8_t *)FSMC_Addr_ST7796_DATA;
}

static void st7796_gpio_config(void)
{
    gpio_cfg_t gpio_cfg;

    rcc_apb2_clock_enable(
        ST7796_CS_CLK | ST7796_DC_CLK | ST7796_WR_CLK |
        ST7796_RD_CLK | ST7796_BK_CLK | ST7796_RST_CLK |
        ST7796_D0_CLK | ST7796_D1_CLK | ST7796_D2_CLK |
        ST7796_D3_CLK | ST7796_D4_CLK | ST7796_D5_CLK |
        ST7796_D6_CLK | ST7796_D7_CLK);

    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_cfg.mode  = GPIO_MODE_AF_PP;

    gpio_cfg.pins = ST7796_D0_PIN;
    gpio_init(ST7796_D0_PORT, &gpio_cfg);
    gpio_cfg.pins = ST7796_D1_PIN;
    gpio_init(ST7796_D1_PORT, &gpio_cfg);
    gpio_cfg.pins = ST7796_D2_PIN;
    gpio_init(ST7796_D2_PORT, &gpio_cfg);
    gpio_cfg.pins = ST7796_D3_PIN;
    gpio_init(ST7796_D3_PORT, &gpio_cfg);
    gpio_cfg.pins = ST7796_D4_PIN;
    gpio_init(ST7796_D4_PORT, &gpio_cfg);
    gpio_cfg.pins = ST7796_D5_PIN;
    gpio_init(ST7796_D5_PORT, &gpio_cfg);
    gpio_cfg.pins = ST7796_D6_PIN;
    gpio_init(ST7796_D6_PORT, &gpio_cfg);
    gpio_cfg.pins = ST7796_D7_PIN;
    gpio_init(ST7796_D7_PORT, &gpio_cfg);

    gpio_cfg.pins = ST7796_RD_PIN;
    gpio_init(ST7796_RD_PORT, &gpio_cfg);
    gpio_cfg.pins = ST7796_WR_PIN;
    gpio_init(ST7796_WR_PORT, &gpio_cfg);
    gpio_cfg.pins = ST7796_CS_PIN;
    gpio_init(ST7796_CS_PORT, &gpio_cfg);
    gpio_cfg.pins = ST7796_DC_PIN;
    gpio_init(ST7796_DC_PORT, &gpio_cfg);

    gpio_cfg.mode  = GPIO_MODE_OUT_PP;
    gpio_cfg.speed = GPIO_SPEED_50MHZ;

    gpio_cfg.pins = ST7796_RST_PIN;
    gpio_init(ST7796_RST_PORT, &gpio_cfg);

    gpio_cfg.pins = ST7796_BK_PIN;
    gpio_init(ST7796_BK_PORT, &gpio_cfg);

    gpio_cfg.pins = GPIO_PIN_11;
    gpio_init(GPIOA, &gpio_cfg);

    gpio_pin_set(ST7796_BK_PORT, ST7796_BK_PIN);
}

static void st7796_fsmc_config(void)
{
    fsmc_norsram_cfg_t        fsmc_cfg;
    fsmc_norsram_timing_cfg_t rw_timing;

    rcc_ahb_clock_enable(RCC_AHB_FSMC);
    rcc_apb2_clock_enable(RCC_APB2_AFIO);

    gpio_remap_enable(GPIO_REMAP_SWJ_JTAG_DISABLE);
    gpio_remap_enable(GPIO_REMAP_LCD_AF3);

    rw_timing.address_setup_time = 0x01U;
    rw_timing.address_hold_time  = 0x00U;
    rw_timing.data_setup_time    = 0x03U;
    rw_timing.bus_turn_around    = 0x00U;
    rw_timing.clk_division       = 0x00U;
    rw_timing.data_latency       = 0x00U;
    rw_timing.access_mode        = FSMC_ACCESS_MODE_B;

    fsmc_cfg.bank                     = FSMC_Bank1_NORSRAMx;
    fsmc_cfg.data_addr_mux            = false;
    fsmc_cfg.mem_type                 = FSMC_MEM_TYPE_NOR;
    fsmc_cfg.mem_width                = FSMC_MEM_WIDTH_8B;
    fsmc_cfg.burst_access             = false;
    fsmc_cfg.wait_polarity_high       = false;
    fsmc_cfg.wrap_mode                = false;
    fsmc_cfg.wait_signal_active_during = false;
    fsmc_cfg.write_enable             = true;
    fsmc_cfg.wait_signal_enable       = false;
    fsmc_cfg.extended_mode            = false;
    fsmc_cfg.write_burst              = false;
    fsmc_cfg.read_write_timing        = &rw_timing;
    fsmc_cfg.write_timing             = &rw_timing;

    fsmc_norsram_init(&fsmc_cfg);
    fsmc_norsram_enable(FSMC_Bank1_NORSRAMx);
}

static void st7796_reg_config(void)
{
    st7796_write_cmd(0x11U);
    delay_ms(120U);

    st7796_write_cmd(0xF0U);
    st7796_write_data(0xC3U);

    st7796_write_cmd(0xF0U);
    st7796_write_data(0x96U);

    st7796_write_cmd(0x36U);
    st7796_write_data(0x48U);

    st7796_write_cmd(0x3AU);
    st7796_write_data(0x05U);

    st7796_write_cmd(0xB4U);
    st7796_write_data(0x01U);

    st7796_write_cmd(0xE6U);
    st7796_write_data(0x0FU);
    st7796_write_data(0xF2U);
    st7796_write_data(0x3FU);
    st7796_write_data(0x4FU);
    st7796_write_data(0x4FU);
    st7796_write_data(0x28U);
    st7796_write_data(0x0EU);
    st7796_write_data(0x00U);

    st7796_write_cmd(0xC5U);
    st7796_write_data(0x20U);

    st7796_write_cmd(0xE0U);
    st7796_write_data(0xF0U);
    st7796_write_data(0x03U);
    st7796_write_data(0x0AU);
    st7796_write_data(0x11U);
    st7796_write_data(0x14U);
    st7796_write_data(0x1CU);
    st7796_write_data(0x3BU);
    st7796_write_data(0x55U);
    st7796_write_data(0x4AU);
    st7796_write_data(0x0AU);
    st7796_write_data(0x13U);
    st7796_write_data(0x14U);
    st7796_write_data(0x1CU);
    st7796_write_data(0x1FU);

    st7796_write_cmd(0xE1U);
    st7796_write_data(0xF0U);
    st7796_write_data(0x03U);
    st7796_write_data(0x0AU);
    st7796_write_data(0x0CU);
    st7796_write_data(0x0CU);
    st7796_write_data(0x09U);
    st7796_write_data(0x36U);
    st7796_write_data(0x54U);
    st7796_write_data(0x49U);
    st7796_write_data(0x0FU);
    st7796_write_data(0x1BU);
    st7796_write_data(0x18U);
    st7796_write_data(0x1BU);
    st7796_write_data(0x1FU);

    st7796_write_cmd(0xF0U);
    st7796_write_data(0x3CU);

    st7796_write_cmd(0xF0U);
    st7796_write_data(0x69U);
    delay_ms(120U);

    st7796_write_cmd(0x29U);
}

void st7796_init(void)
{
    st7796_gpio_config();
    st7796_fsmc_config();
    st7796_rst();
    st7796_reg_config();
    st7796_gram_scan(LCD_SCAN_MODE);
}

void st7796_back_led_control(bool enable)
{
    if (enable) {
        gpio_pin_reset(ST7796_BK_PORT, ST7796_BK_PIN);
    } else {
        gpio_pin_set(ST7796_BK_PORT, ST7796_BK_PIN);
    }
}

void st7796_rst(void)
{
    gpio_pin_set(ST7796_RST_PORT, ST7796_RST_PIN);
    delay_ms(10U);
    gpio_pin_reset(ST7796_RST_PORT, ST7796_RST_PIN);
    delay_ms(20U);
    gpio_pin_set(ST7796_RST_PORT, ST7796_RST_PIN);
    delay_ms(20U);
}

void lcd_scan_dir(uint8_t dir)
{
    uint16_t regval = 0U;

    switch (dir) {
    case 0U: dir = 6U; break;
    case 1U: dir = 7U; break;
    case 2U: dir = 4U; break;
    case 3U: dir = 5U; break;
    case 4U: dir = 1U; break;
    case 5U: dir = 0U; break;
    case 6U: dir = 3U; break;
    case 7U: dir = 2U; break;
    default: break;
    }

    switch (dir) {
    case L2R_U2D: regval |= (0U << 7) | (0U << 6) | (0U << 5); break;
    case L2R_D2U: regval |= (1U << 7) | (0U << 6) | (0U << 5); break;
    case R2L_U2D: regval |= (0U << 7) | (1U << 6) | (0U << 5); break;
    case R2L_D2U: regval |= (1U << 7) | (1U << 6) | (0U << 5); break;
    case U2D_L2R: regval |= (0U << 7) | (0U << 6) | (1U << 5); break;
    case U2D_R2L: regval |= (0U << 7) | (1U << 6) | (1U << 5); break;
    case D2U_L2R: regval |= (1U << 7) | (0U << 6) | (1U << 5); break;
    case D2U_R2L: regval |= (1U << 7) | (1U << 6) | (1U << 5); break;
    default: break;
    }

    regval |= COLORORDER;
    st7796_write_cmd(0x36U);
    st7796_write_data((uint8_t)regval);

    st7796_write_cmd(lcddev.setxcmd);
    st7796_write_data(0U);
    st7796_write_data(0U);
    st7796_write_data((uint8_t)((lcddev.width - 1U) >> 8));
    st7796_write_data((uint8_t)((lcddev.width - 1U) & 0xFFU));

    st7796_write_cmd(lcddev.setycmd);
    st7796_write_data(0U);
    st7796_write_data(0U);
    st7796_write_data((uint8_t)((lcddev.height - 1U) >> 8));
    st7796_write_data((uint8_t)((lcddev.height - 1U) & 0xFFU));
}

void st7796_gram_scan(uint8_t option)
{
    LCD_SCAN_MODE = option;
    if (option == 0U) {
        lcddev.dir     = 0U;
        lcddev.width   = LCD_WIDTH;
        lcddev.height  = LCD_HEIGHT;
        LCD_X_LENGTH   = LCD_WIDTH;
        LCD_Y_LENGTH   = LCD_HEIGHT;
        lcddev.wramcmd = CMD_SetPixel;
        lcddev.setxcmd = CMD_SetCoordinateX;
        lcddev.setycmd = CMD_SetCoordinateY;
        s_dft_scan_dir = D2U_R2L;
    } else {
        lcddev.dir     = 1U;
        lcddev.width   = LCD_HEIGHT;
        lcddev.height  = LCD_WIDTH;
        LCD_X_LENGTH   = LCD_HEIGHT;
        LCD_Y_LENGTH   = LCD_WIDTH;
        lcddev.wramcmd = CMD_SetPixel;
        lcddev.setxcmd = CMD_SetCoordinateX;
        lcddev.setycmd = CMD_SetCoordinateY;
        s_dft_scan_dir = L2R_D2U;
    }
    lcd_scan_dir(s_dft_scan_dir);
}

uint16_t st7796_read_id(uint8_t cmd)
{
    uint16_t value;

    st7796_write_cmd(cmd);
    (void)st7796_read_data();
    (void)st7796_read_data();
    value = st7796_read_data();
    value = (uint16_t)((value << 8) | st7796_read_data());
    return value;
}

void st7796_open_window_xy(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    st7796_write_cmd(CMD_SetCoordinateX);
    st7796_write_data((uint8_t)(x0 >> 8));
    st7796_write_data((uint8_t)(x0 & 0xFFU));
    st7796_write_data((uint8_t)(x1 >> 8));
    st7796_write_data((uint8_t)(x1 & 0xFFU));

    st7796_write_cmd(CMD_SetCoordinateY);
    st7796_write_data((uint8_t)(y0 >> 8));
    st7796_write_data((uint8_t)(y0 & 0xFFU));
    st7796_write_data((uint8_t)(y1 >> 8));
    st7796_write_data((uint8_t)(y1 & 0xFFU));
}

void st7796_open_window(uint16_t x, uint16_t y, uint16_t width, uint16_t height)
{
    uint16_t x1 = (uint16_t)(x + width - 1U);
    uint16_t y1 = (uint16_t)(y + height - 1U);

    st7796_open_window_xy(x, y, x1, y1);
}

void lcd_set_window(uint16_t sx, uint16_t sy, uint16_t width, uint16_t height)
{
    st7796_open_window(sx, sy, width, height);
}

static void st7796_set_cursor(uint16_t x, uint16_t y)
{
    st7796_open_window(x, y, 1U, 1U);
}

void st7796_fill_color(uint32_t count, uint16_t color)
{
    uint32_t i;
    uint8_t  hi = (uint8_t)(color >> 8);
    uint8_t  lo = (uint8_t)(color & 0xFFU);

    st7796_write_cmd(CMD_SetPixel);
    for (i = 0U; i < count; i++) {
        st7796_write_data(hi);
        st7796_write_data(lo);
    }
}

void st7796_clear(uint16_t x, uint16_t y, uint16_t width, uint16_t height)
{
    st7796_open_window(x, y, width, height);
    st7796_fill_color((uint32_t)width * (uint32_t)height, s_back_color);
}

void lcd_clear(uint16_t color)
{
    st7796_open_window(0U, 0U, lcddev.width, lcddev.height);
    st7796_fill_color((uint32_t)lcddev.width * (uint32_t)lcddev.height, color);
}

void st7796_set_point_pixel(uint16_t x, uint16_t y)
{
    if ((x < LCD_X_LENGTH) && (y < LCD_Y_LENGTH)) {
        st7796_set_cursor(x, y);
        st7796_fill_color(1U, s_text_color);
    }
}

static uint16_t st7796_read_pixel_data(void)
{
    uint16_t r;
    uint16_t g;
    uint16_t b;

    st7796_write_cmd(0x2EU);
    (void)st7796_read_data();
    r = st7796_read_data();
    g = st7796_read_data();
    b = st7796_read_data();

    return (uint16_t)(((r & 0xF8U) << 8) | ((g & 0xFCU) << 3) | ((b & 0xF8U) >> 3));
}

uint16_t st7796_get_point_pixel(uint16_t x, uint16_t y)
{
    st7796_set_cursor(x, y);
    return st7796_read_pixel_data();
}

uint16_t st7796_read_point(uint16_t x, uint16_t y)
{
    (void)x;
    (void)y;
    return 0U;
}

void st7796_fast_draw_point(uint16_t x, uint16_t y, uint16_t color)
{
    st7796_set_cursor(x, y);
    st7796_fill_color(1U, color);
}

void st7796_fill(uint16_t sx, uint16_t sy, uint16_t ex, uint16_t ey, uint16_t color)
{
    uint16_t w = (ex >= sx) ? (uint16_t)(ex - sx + 1U) : 0U;
    uint16_t h = (ey >= sy) ? (uint16_t)(ey - sy + 1U) : 0U;

    if ((w > 0U) && (h > 0U)) {
        st7796_open_window_xy(sx, sy, ex, ey);
        st7796_fill_color((uint32_t)w * (uint32_t)h, color);
    }
}

void st7796_draw_line(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
    int32_t dx = (int32_t)x2 - (int32_t)x1;
    int32_t dy = (int32_t)y2 - (int32_t)y1;
    int32_t inc_x = (dx > 0) ? 1 : ((dx < 0) ? -1 : 0);
    int32_t inc_y = (dy > 0) ? 1 : ((dy < 0) ? -1 : 0);
    int32_t x_err = 0;
    int32_t y_err = 0;
    int32_t dist;
    int32_t cur_x = (int32_t)x1;
    int32_t cur_y = (int32_t)y1;
    int32_t i;

    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }

    dist = (dx > dy) ? dx : dy;
    for (i = 0; i <= dist + 1; i++) {
        st7796_set_point_pixel((uint16_t)cur_x, (uint16_t)cur_y);
        x_err += dx;
        y_err += dy;
        if (x_err > dist) {
            x_err -= dist;
            cur_x += inc_x;
        }
        if (y_err > dist) {
            y_err -= dist;
            cur_y += inc_y;
        }
    }
}

void st7796_draw_rectangle(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t filled)
{
    if (filled != 0U) {
        st7796_open_window(x, y, width, height);
        st7796_fill_color((uint32_t)width * (uint32_t)height, s_text_color);
    } else {
        st7796_draw_line(x, y, (uint16_t)(x + width - 1U), y);
        st7796_draw_line(x, (uint16_t)(y + height - 1U),
                         (uint16_t)(x + width - 1U), (uint16_t)(y + height - 1U));
        st7796_draw_line(x, y, x, (uint16_t)(y + height - 1U));
        st7796_draw_line((uint16_t)(x + width - 1U), y,
                         (uint16_t)(x + width - 1U), (uint16_t)(y + height - 1U));
    }
}

void st7796_draw_circle(uint16_t x_center, uint16_t y_center, uint16_t radius, uint8_t filled)
{
    int16_t cur_x = 0;
    int16_t cur_y = (int16_t)radius;
    int16_t err   = (int16_t)(3 - (radius << 1));

    while (cur_x <= cur_y) {
        if (filled != 0U) {
            int16_t cy;
            for (cy = cur_x; cy <= cur_y; cy++) {
                st7796_set_point_pixel((uint16_t)(x_center + cur_x), (uint16_t)(y_center + cy));
                st7796_set_point_pixel((uint16_t)(x_center - cur_x), (uint16_t)(y_center + cy));
                st7796_set_point_pixel((uint16_t)(x_center - cy),    (uint16_t)(y_center + cur_x));
                st7796_set_point_pixel((uint16_t)(x_center - cy),    (uint16_t)(y_center - cur_x));
                st7796_set_point_pixel((uint16_t)(x_center - cur_x), (uint16_t)(y_center - cy));
                st7796_set_point_pixel((uint16_t)(x_center + cur_x), (uint16_t)(y_center - cy));
                st7796_set_point_pixel((uint16_t)(x_center + cy),    (uint16_t)(y_center - cur_x));
                st7796_set_point_pixel((uint16_t)(x_center + cy),    (uint16_t)(y_center + cur_x));
            }
        } else {
            st7796_set_point_pixel((uint16_t)(x_center + cur_x), (uint16_t)(y_center + cur_y));
            st7796_set_point_pixel((uint16_t)(x_center - cur_x), (uint16_t)(y_center + cur_y));
            st7796_set_point_pixel((uint16_t)(x_center - cur_y), (uint16_t)(y_center + cur_x));
            st7796_set_point_pixel((uint16_t)(x_center - cur_y), (uint16_t)(y_center - cur_x));
            st7796_set_point_pixel((uint16_t)(x_center - cur_x), (uint16_t)(y_center - cur_y));
            st7796_set_point_pixel((uint16_t)(x_center + cur_x), (uint16_t)(y_center - cur_y));
            st7796_set_point_pixel((uint16_t)(x_center + cur_y), (uint16_t)(y_center - cur_x));
            st7796_set_point_pixel((uint16_t)(x_center + cur_y), (uint16_t)(y_center + cur_x));
        }

        cur_x++;
        if (err < 0) {
            err = (int16_t)(err + 4 * cur_x + 6);
        } else {
            err = (int16_t)(err + 10 + 4 * (cur_x - cur_y));
            cur_y--;
        }
    }
}

void lcd_dma_init(void)
{
    dma_cfg_t dma_cfg;

    rcc_ahb_clock_enable(RCC_AHB_DMA1);
    dma_disable(DMA1_CHANNEL1);
    dma_deinit(DMA1_CHANNEL1);

    dma_cfg.periph_addr = FSMC_Addr_ST7796_DATA;
    dma_cfg.periph_size = DMA_DATA_SIZE_BYTE;
    dma_cfg.periph_inc  = false;
    dma_cfg.mem_addr    = 0UL;
    dma_cfg.mem_size    = DMA_DATA_SIZE_BYTE;
    dma_cfg.mem_inc     = true;
    dma_cfg.dir         = DMA_DIR_MEM_TO_PERIPH;
    dma_cfg.buffer_size = 0UL;
    dma_cfg.mode        = DMA_MODE_NORMAL;
    dma_cfg.mem_to_mem  = true;
    dma_cfg.priority    = DMA_PRIO_MEDIUM;
    dma_init(DMA1_CHANNEL1, &dma_cfg);

    s_dma_ready = true;
}

void dma_send_data(uint16_t *data, uint32_t data_len)
{
    dma_disable(DMA1_CHANNEL1);
    DMA1_CHANNEL1->cmar  = (uint32_t)data;
    DMA1_CHANNEL1->cpar  = FSMC_Addr_ST7796_DATA;
    DMA1_CHANNEL1->cndtr = data_len;
    dma_enable(DMA1_CHANNEL1);

    while (!dma_flag_get(DMA1_FLAG_TC1)) {
    }
    dma_flag_clear(DMA1_FLAG_TC1);
}

void st7796_disp_char_en(uint16_t x, uint16_t y, const char ch)
{
    uint32_t       byte_idx;
    uint32_t       bit_idx;
    uint32_t       font_len;
    uint16_t       rel_pos;
    const uint8_t *font_ptr;

    rel_pos  = (uint16_t)((uint8_t)ch - (uint8_t)' ');
    font_len = ((uint32_t)s_current_font->Width * (uint32_t)s_current_font->Height) / 8UL;
    font_ptr = &s_current_font->table[rel_pos * font_len];

    st7796_open_window(x, y, s_current_font->Width, s_current_font->Height);
    st7796_write_cmd(CMD_SetPixel);

    if (s_dma_ready && ((font_len * 8UL) <= 1024UL)) {
        uint32_t idx = 0UL;
        uint16_t fg_swapped = (uint16_t)(((s_text_color >> 8) & 0xFFU) | ((s_text_color & 0xFFU) << 8));
        uint16_t bg_swapped = (uint16_t)(((s_back_color >> 8) & 0xFFU) | ((s_back_color & 0xFFU) << 8));

        for (byte_idx = 0UL; byte_idx < font_len; byte_idx++) {
            for (bit_idx = 0UL; bit_idx < 8UL; bit_idx++) {
                if ((font_ptr[byte_idx] & (0x80U >> bit_idx)) != 0U) {
                    s_dma_buf[idx++] = fg_swapped;
                } else {
                    s_dma_buf[idx++] = bg_swapped;
                }
            }
        }
        dma_send_data(s_dma_buf, font_len * 16UL);
    } else {
        uint8_t fg_hi = (uint8_t)(s_text_color >> 8);
        uint8_t fg_lo = (uint8_t)(s_text_color & 0xFFU);
        uint8_t bg_hi = (uint8_t)(s_back_color >> 8);
        uint8_t bg_lo = (uint8_t)(s_back_color & 0xFFU);

        for (byte_idx = 0UL; byte_idx < font_len; byte_idx++) {
            for (bit_idx = 0UL; bit_idx < 8UL; bit_idx++) {
                if ((font_ptr[byte_idx] & (0x80U >> bit_idx)) != 0U) {
                    st7796_write_data(fg_hi);
                    st7796_write_data(fg_lo);
                } else {
                    st7796_write_data(bg_hi);
                    st7796_write_data(bg_lo);
                }
            }
        }
    }
}

void st7796_disp_string_line_en(uint16_t line, char *str)
{
    uint16_t x = 0U;

    while (*str != '\0') {
        if ((x - ST7796_DispWindow_X_Star + s_current_font->Width) > LCD_X_LENGTH) {
            x     = ST7796_DispWindow_X_Star;
            line  = (uint16_t)(line + s_current_font->Height);
        }
        if ((line - ST7796_DispWindow_Y_Star + s_current_font->Height) > LCD_Y_LENGTH) {
            x    = ST7796_DispWindow_X_Star;
            line = ST7796_DispWindow_Y_Star;
        }
        st7796_disp_char_en(x, line, *str);
        str++;
        x = (uint16_t)(x + s_current_font->Width);
    }
}

void st7796_disp_string_en(uint16_t x, uint16_t y, char *str)
{
    while (*str != '\0') {
        if ((x - ST7796_DispWindow_X_Star + s_current_font->Width) > LCD_X_LENGTH) {
            x = ST7796_DispWindow_X_Star;
            y = (uint16_t)(y + s_current_font->Height);
        }
        if ((y - ST7796_DispWindow_Y_Star + s_current_font->Height) > LCD_Y_LENGTH) {
            x = ST7796_DispWindow_X_Star;
            y = ST7796_DispWindow_Y_Star;
        }
        st7796_disp_char_en(x, y, *str);
        str++;
        x = (uint16_t)(x + s_current_font->Width);
    }
}

void st7796_disp_string_en_y_dir(uint16_t x, uint16_t y, char *str)
{
    while (*str != '\0') {
        if ((y - ST7796_DispWindow_Y_Star + s_current_font->Height) > LCD_Y_LENGTH) {
            y = ST7796_DispWindow_Y_Star;
            x = (uint16_t)(x + s_current_font->Width);
        }
        if ((x - ST7796_DispWindow_X_Star + s_current_font->Width) > LCD_X_LENGTH) {
            x = ST7796_DispWindow_X_Star;
            y = ST7796_DispWindow_Y_Star;
        }
        st7796_disp_char_en(x, y, *str);
        str++;
        y = (uint16_t)(y + s_current_font->Height);
    }
}

void lcd_set_font(sFONT *fonts)
{
    s_current_font = fonts;
}

sFONT *lcd_get_font(void)
{
    return s_current_font;
}

void lcd_set_colors(uint16_t text_color, uint16_t back_color)
{
    s_text_color = text_color;
    s_back_color = back_color;
}

void lcd_get_colors(uint16_t *text_color, uint16_t *back_color)
{
    *text_color = s_text_color;
    *back_color = s_back_color;
}

void lcd_set_text_color(uint16_t color)
{
    s_text_color = color;
}

void lcd_set_back_color(uint16_t color)
{
    s_back_color = color;
}

void lcd_clear_line(uint16_t line)
{
    st7796_clear(0U, line, LCD_X_LENGTH, s_current_font->Height);
}
