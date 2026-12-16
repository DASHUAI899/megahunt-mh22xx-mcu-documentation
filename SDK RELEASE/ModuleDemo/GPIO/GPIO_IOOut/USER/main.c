/**
 * @file    main.c
 * @brief   GPIO Output example for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"

#define GPIO_TEST_PORT GPIOA
#define GPIO_TEST_PIN1 GPIO_PIN_0
#define GPIO_TEST_PIN2 GPIO_PIN_1

static usart_reg_t *const s_usart_log = USART1;

static void bsp_clock_init(void);
static void bsp_usart_init(uint32_t baudrate);
static void bsp_gpio_init(void);

int main(void)
{
    rcc_clocks_t clocks;

    bsp_clock_init();
    delay_init();
    bsp_usart_init(115200UL);

    rcc_clocks_get(&clocks);
    bsp_log_info("\nSYSCLK: %3.1fMHz, HCLK: %3.1fMHz, PCLK1: %3.1fMHz, PCLK2: %3.1fMHz\n",
                 (float)clocks.sysclk / 1000000.0f, (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk1 / 1000000.0f, (float)clocks.pclk2 / 1000000.0f);
    bsp_log_info("GPIO IO Out Test.\n");

    bsp_gpio_init();

    while (1) {
        gpio_pin_set(GPIO_TEST_PORT, GPIO_TEST_PIN1);
        delay_ms(500U);
        gpio_pin_set(GPIO_TEST_PORT, GPIO_TEST_PIN2);
        delay_ms(500U);
        gpio_pin_reset(GPIO_TEST_PORT, GPIO_TEST_PIN1);
        delay_ms(500U);
        gpio_pin_reset(GPIO_TEST_PORT, GPIO_TEST_PIN2);
        delay_ms(500U);
    }
}

static void bsp_clock_init(void)
{
    rcc_deinit();

    rcc_hse_enable();
    rcc_flag_wait(RCC_FLAG_HSERDY, true);

    rcc_pll_disable();
    flash_latency_set(FLASH_LATENCY_2);
    rcc_pll_config(RCC_PLL_SRC_HSE_DIV1, RCC_PLL_MUL_27);

    rcc_pll_enable();
    rcc_flag_wait(RCC_FLAG_PLLRDY, true);

    rcc_sysclk_select(RCC_SYSCLK_PLL);
    rcc_hclk_div_set(RCC_HCLK_DIV1);
    rcc_pclk1_div_set(RCC_PCLK_DIV2);
    rcc_pclk2_div_set(RCC_PCLK_DIV1);

    rcc_lsi_enable();
    rcc_flag_wait(RCC_FLAG_LSIRDY, true);
    rcc_hsi_enable();
    rcc_flag_wait(RCC_FLAG_HSIRDY, true);
}

static void bsp_gpio_init(void)
{
    gpio_cfg_t cfg;

    rcc_apb2_clock_enable(RCC_APB2_GPIOA);

    gpio_cfg_default(&cfg);
    cfg.pins  = GPIO_TEST_PIN1 | GPIO_TEST_PIN2;
    cfg.speed = GPIO_SPEED_50MHZ;
    cfg.mode  = GPIO_MODE_OUT_PP;
    gpio_init(GPIO_TEST_PORT, &cfg);
}

static void bsp_usart_init(uint32_t baudrate)
{
    gpio_cfg_t  gpio_cfg;
    usart_cfg_t usart_cfg;

    rcc_apb2_clock_enable(RCC_APB2_USART1 | RCC_APB2_GPIOA);

    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_9;
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_cfg.mode  = GPIO_MODE_AF_PP;
    gpio_init(GPIOA, &gpio_cfg);

    gpio_cfg.pins = GPIO_PIN_10;
    gpio_cfg.mode = GPIO_MODE_IN_FLOATING;
    gpio_init(GPIOA, &gpio_cfg);

    usart_cfg_default(&usart_cfg);
    usart_cfg.baudrate = baudrate;
    usart_init(s_usart_log, &usart_cfg);
    usart_enable(s_usart_log);
}

static int ser_putchar(int ch)
{
    while (!usart_flag_get(s_usart_log, USART_FLAG_TC)) {
    }
    usart_data_send(s_usart_log, (uint8_t)ch);
    return ch;
}

int fputc(int c, FILE *f)
{
    (void)f;
    if (c == '\n') {
        ser_putchar('\r');
    }
    return ser_putchar(c);
}
