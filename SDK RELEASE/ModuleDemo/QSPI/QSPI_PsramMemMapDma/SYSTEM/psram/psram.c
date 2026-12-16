/**
 * @file    psram.c
 * @brief   PSRAM DMA memory-mapped read/write test.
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

#define TEST_BUFF_SIZE (4096U)

static uint8_t  s_send_buf[TEST_BUFF_SIZE];
static uint8_t  s_recv8_buf[TEST_BUFF_SIZE];
static uint16_t s_recv16_buf[TEST_BUFF_SIZE / 2U];
static uint32_t s_recv32_buf[TEST_BUFF_SIZE / 4U];

static void psram_dma_xfer(uint32_t src, uint32_t dst, uint32_t count, dma_data_size_t size)
{
    dma_cfg_t dma_cfg;

    rcc_ahb_clock_enable(RCC_AHB_DMA1);
    dma_deinit(DMA1_CHANNEL3);
    dma_cfg_default(&dma_cfg);
    dma_cfg.periph_addr = src;
    dma_cfg.mem_addr    = dst;
    dma_cfg.dir         = DMA_DIR_PERIPH_TO_MEM;
    dma_cfg.periph_size = size;
    dma_cfg.mem_size    = size;
    dma_cfg.periph_inc  = true;
    dma_cfg.mem_inc     = true;
    dma_cfg.mode        = DMA_MODE_NORMAL;
    dma_cfg.buffer_size = count;
    dma_cfg.priority    = DMA_PRIO_HIGH;
    dma_cfg.mem_to_mem  = true;
    dma_init(DMA1_CHANNEL3, &dma_cfg);
    dma_enable(DMA1_CHANNEL3);

    while (!dma_flag_get(DMA1_FLAG_TC3)) {
    }
    dma_flag_clear(DMA1_FLAG_TC3);
    dma_disable(DMA1_CHANNEL3);
}

void psram_test(void)
{
    uint16_t i;

    bsp_qspi_psram_xip_guard_start();
    bsp_log_info("\r\n***PSRAM DMA Test***\r\n");

    for (i = 0U; i < sizeof(s_send_buf); i++) {
        s_send_buf[i] = (uint8_t)i;
    }

    psram_dma_xfer((uint32_t)s_send_buf, BSP_QSPI_PSRAM_XIP_BASE, sizeof(s_send_buf), DMA_DATA_SIZE_BYTE);
    bsp_log_info("DMA Write(Byte) 4K Success\n");

    while (1) {
        memset(s_recv8_buf, 0x00, sizeof(s_recv8_buf));
        psram_dma_xfer(BSP_QSPI_PSRAM_XIP_BASE, (uint32_t)s_recv8_buf, sizeof(s_recv8_buf), DMA_DATA_SIZE_BYTE);
        if (memcmp(s_send_buf, s_recv8_buf, sizeof(s_recv8_buf)) != 0) {
            bsp_log_info("DMA Read(Byte) Data Check Fault\r\n");
            while (1) {
            }
        }
        bsp_log_info("DMA Read(Byte) Data Check OK\r\n");

        memset(s_recv16_buf, 0x00, sizeof(s_recv16_buf));
        psram_dma_xfer(BSP_QSPI_PSRAM_XIP_BASE, (uint32_t)s_recv16_buf, sizeof(s_recv16_buf) / 2U, DMA_DATA_SIZE_HALF);
        if (memcmp(s_send_buf, s_recv16_buf, sizeof(s_recv16_buf)) != 0) {
            bsp_log_info("DMA Read(Halfword) Data Check Fault\r\n");
            while (1) {
            }
        }
        bsp_log_info("DMA Read(Halfword) Data Check OK\r\n");

        memset(s_recv32_buf, 0x00, sizeof(s_recv32_buf));
        psram_dma_xfer(BSP_QSPI_PSRAM_XIP_BASE, (uint32_t)s_recv32_buf, sizeof(s_recv32_buf) / 4U, DMA_DATA_SIZE_WORD);
        if (memcmp(s_send_buf, s_recv32_buf, sizeof(s_recv32_buf)) != 0) {
            bsp_log_info("DMA Read(Word) Data Check Fault\r\n");
            while (1) {
            }
        }
        bsp_log_info("DMA Read(Word) Data Check OK\r\n");
        delay_ms(500U);
    }
}
