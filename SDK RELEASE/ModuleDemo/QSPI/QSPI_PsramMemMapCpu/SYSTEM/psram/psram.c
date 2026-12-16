/**
 * @file    psram.c
 * @brief   PSRAM CPU memory-mapped read/write test.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdlib.h>
#include <string.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "psram.h"

#define TEST_BUFF_SIZE (1024U)

static uint8_t  s_send_buf[TEST_BUFF_SIZE];
static uint8_t  s_recv8_buf[TEST_BUFF_SIZE];
static uint16_t s_recv16_buf[TEST_BUFF_SIZE / 2U];
static uint32_t s_recv32_buf[TEST_BUFF_SIZE / 4U];

void psram_test(void)
{
    uint16_t i;

    bsp_qspi_psram_xip_guard_start();
    bsp_log_info("\r\n***PSRAM Test***\r\n");

    for (i = 0U; i < sizeof(s_send_buf); i++) {
        s_send_buf[i] = (uint8_t)i;
    }

    for (i = 0U; i < sizeof(s_send_buf); i++) {
        *(volatile uint8_t *)(BSP_QSPI_PSRAM_XIP_BASE + i) = s_send_buf[i];
    }
    bsp_log_info("CPU Write(Byte) 1K Success\n");

    while (1) {
        memset(s_recv8_buf, 0x00, sizeof(s_recv8_buf));
        for (i = 0U; i < sizeof(s_recv8_buf); i++) {
            s_recv8_buf[i] = *(volatile uint8_t *)(BSP_QSPI_PSRAM_XIP_BASE + i);
            if (s_send_buf[i] != s_recv8_buf[i]) {
                bsp_log_info("Read(Byte) Fault at %u: 0x%02X != 0x%02X\r\n", i, s_send_buf[i], s_recv8_buf[i]);
                while (1) {
                }
            }
        }
        bsp_log_info("Read(Byte) Data Check OK\r\n");

        memset(s_recv16_buf, 0x00, sizeof(s_recv16_buf));
        for (i = 0U; i < (sizeof(s_recv16_buf) / 2U); i++) {
            s_recv16_buf[i] = *(volatile uint16_t *)(BSP_QSPI_PSRAM_XIP_BASE + ((uint32_t)i * 2UL));
        }
        if (memcmp(s_send_buf, s_recv16_buf, sizeof(s_recv16_buf)) != 0) {
            bsp_log_info("Read(Halfword) Data Check Fault\r\n");
            while (1) {
            }
        }
        bsp_log_info("Read(Halfword) Data Check OK\r\n");

        memset(s_recv32_buf, 0x00, sizeof(s_recv32_buf));
        for (i = 0U; i < (sizeof(s_recv32_buf) / 4U); i++) {
            s_recv32_buf[i] = *(volatile uint32_t *)(BSP_QSPI_PSRAM_XIP_BASE + ((uint32_t)i * 4UL));
        }
        if (memcmp(s_send_buf, s_recv32_buf, sizeof(s_recv32_buf)) != 0) {
            bsp_log_info("Read(Word) Data Check Fault\r\n");
            while (1) {
            }
        }
        bsp_log_info("Read(Word) Data Check OK\r\n");

        {
            uint32_t idx = (uint32_t)(rand() % TEST_BUFF_SIZE);
            if (s_send_buf[idx] != *(volatile uint8_t *)(BSP_QSPI_PSRAM_XIP_BASE + idx)) {
                bsp_log_info("Random Read(Byte) Data Check Fault\r\n");
                while (1) {
                }
            }
            bsp_log_info("Random Read(Byte) Data Check OK\r\n");
        }
        delay_ms(500U);
    }
}
