/**
 * @file    main.c
 * @brief   SPI1 W25Q64 NOR Flash read/write example for MH22xx.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>
#include <stdint.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"
#include "bsp_w25qxx.h"

#define TEST_USART          USART1
#define W25Q64_FLASH_SIZE   (8UL * 1024UL * 1024UL) /* 8 MB (64 Mbit) */

static const uint8_t s_test_data[] = "MEGAHUNT MH22xx SPI FLASH TEST";

static void rcc_clk_config(void);
static void uart_config(uint32_t baudrate);

int main(void)
{
    rcc_clocks_t clocks;
    uint32_t     test_addr = W25Q64_FLASH_SIZE - 100UL;
    uint8_t      rx_buf[sizeof(s_test_data)];

    rcc_clk_config();
    delay_init();
    uart_config(115200UL);

    rcc_clocks_get(&clocks);
    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n",
                 (float)clocks.sysclk / 1000000.0f, (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk1 / 1000000.0f, (float)clocks.pclk2 / 1000000.0f);
    bsp_log_info("SPI FLASH Test.\n");

    w25qxx_init();
    while (w25qxx_read_id() != W25QXX_ID_W25Q64) {
        bsp_log_info("W25Q64 Check Failed! Read ID: 0x%04X\n", w25qxx_read_id());
        delay_ms(2000U);
    }

    bsp_log_info("W25Q64 Ready!\n");

    while (1) {
        bsp_log_info("Start Write W25Q64...\n");
        w25qxx_write(s_test_data, test_addr, (uint16_t)sizeof(s_test_data));
        bsp_log_info("W25Q64 Write Finished!\n");
        delay_ms(2000U);

        bsp_log_info("Start Read W25Q64...\n");
        w25qxx_read(rx_buf, test_addr, (uint16_t)sizeof(rx_buf));
        bsp_log_info("Read Data: %s\n", rx_buf);
        delay_ms(2000U);
    }
}

static void rcc_clk_config(void)
{
    rcc_deinit();

    rcc_hse_enable();
    while (!rcc_flag_get(RCC_FLAG_HSERDY)) {
    }

    rcc_pll_disable();
    flash_latency_set(FLASH_LATENCY_2);
    rcc_pll_config(RCC_PLL_SRC_HSE_DIV1, RCC_PLL_MUL_27);

    rcc_pll_enable();
    while (!rcc_flag_get(RCC_FLAG_PLLRDY)) {
    }

    rcc_sysclk_select(RCC_SYSCLK_PLL);
    rcc_hclk_div_set(RCC_HCLK_DIV1);
    rcc_pclk1_div_set(RCC_PCLK_DIV2);
    rcc_pclk2_div_set(RCC_PCLK_DIV1);

    rcc_lsi_enable();
    while (!rcc_flag_get(RCC_FLAG_LSIRDY)) {
    }
    rcc_hsi_enable();
    while (!rcc_flag_get(RCC_FLAG_HSIRDY)) {
    }
}

static void uart_config(uint32_t baudrate)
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
    usart_cfg.baudrate  = baudrate;
    usart_cfg.word_len  = USART_WORD_LEN_8B;
    usart_cfg.stop_bits = USART_STOP_BITS_1;
    usart_cfg.parity    = USART_PARITY_NONE;
    usart_cfg.flow_ctrl = USART_FLOW_NONE;
    usart_cfg.mode      = USART_MODE_TX_RX;
    usart_init(TEST_USART, &usart_cfg);
    usart_enable(TEST_USART);
}

static int uart_putc(int ch)
{
    while (!usart_flag_get(TEST_USART, USART_FLAG_TC)) {
    }
    usart_data_send(TEST_USART, (uint8_t)ch);
    return ch;
}

int fputc(int c, FILE *f)
{
    (void)f;
    if (c == '\n') {
        (void)uart_putc('\r');
    }
    return uart_putc(c);
}
