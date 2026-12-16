/**
 * @file    bsp_qspi_psram.c
 * @brief   QSPI PSRAM (2 MiB, XIP Memory-Mapped) board driver implementation for MH22xx.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "bsp_qspi_psram.h"

/* PSRAM command codes */
#define PSRAM_CMD_RESET_ENABLE      (0x66U)
#define PSRAM_CMD_RESET_MEMORY      (0x99U)
#define PSRAM_CMD_READ_ID           (0x9FU)
#define PSRAM_CMD_ENTER_QUAD        (0x35U)
#define PSRAM_CMD_EXIT_QUAD         (0xF5U)
#define PSRAM_CMD_QUAD_PROG         (0x38U)
#define PSRAM_CMD_QUAD_FAST_READ    (0xEBU)

static uint8_t s_guard_dummy_byte = 0x5AU;

static void psram_wait_busy(void)
{
    while (qspi_flag_get(QSPI_FLAG_BUSY)) {
    }
}

static void psram_gpio_init(void)
{
    gpio_cfg_t gpio_cfg;

    rcc_apb2_clock_enable(RCC_APB2_GPIOB | RCC_APB2_AFIO);
    gpio_remap_enable(GPIO_REMAP_SWJ_JTAG_DISABLE);
    gpio_remap_enable(GPIO_REMAP_QSPI_AF2);

    /* PB2=CLK, PB10=CS, PB6=D0, PB5=D1, PB4=D2, PB3=D3 */
    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.mode  = GPIO_MODE_AF_PP;
    gpio_cfg.speed = GPIO_SPEED_10MHZ;
    gpio_cfg.pins  = GPIO_PIN_2 | GPIO_PIN_3 | GPIO_PIN_4 |
                     GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_10;
    gpio_init(GPIOB, &gpio_cfg);
}

static void psram_send_simple_cmd(uint8_t opcode, qspi_line_mode_t instr_mode)
{
    qspi_cmd_cfg_t cmd;

    psram_wait_busy();
    qspi_cmd_cfg_default(&cmd);
    cmd.instruction   = opcode;
    cmd.instr_mode    = instr_mode;
    cmd.addr_size     = QSPI_SIZE_24B;
    cmd.ddr_hold_half = true;
    cmd.fmode         = QSPI_FMODE_INDIRECT_WRITE;
    qspi_cmd_config(&cmd);
    psram_wait_busy();
}

static void psram_read_id(uint8_t id_buf[8])
{
    qspi_cmd_cfg_t cmd;
    uint32_t       w0;
    uint32_t       w1;

    psram_wait_busy();
    qspi_data_length_set(7UL);

    qspi_cmd_cfg_default(&cmd);
    cmd.instruction   = PSRAM_CMD_READ_ID;
    cmd.instr_mode    = QSPI_LINE_1;
    cmd.addr_mode     = QSPI_LINE_1;
    cmd.addr_size     = QSPI_SIZE_24B;
    cmd.data_mode     = QSPI_LINE_1;
    cmd.ddr_hold_half = true;
    cmd.fmode         = QSPI_FMODE_INDIRECT_READ;
    qspi_cmd_config(&cmd);
    qspi_address_set(0UL);

    while (!qspi_flag_get(QSPI_FLAG_FT)) {
    }
    w0 = qspi_data32_recv();
    while (!qspi_flag_get(QSPI_FLAG_FT)) {
    }
    w1 = qspi_data32_recv();
    psram_wait_busy();

    if (id_buf != NULL) {
        id_buf[0] = (uint8_t)(w0 & 0xFFUL);
        id_buf[1] = (uint8_t)((w0 >> 8U) & 0xFFUL);
        id_buf[2] = (uint8_t)((w0 >> 16U) & 0xFFUL);
        id_buf[3] = (uint8_t)((w0 >> 24U) & 0xFFUL);
        id_buf[4] = (uint8_t)(w1 & 0xFFUL);
        id_buf[5] = (uint8_t)((w1 >> 8U) & 0xFFUL);
        id_buf[6] = (uint8_t)((w1 >> 16U) & 0xFFUL);
        id_buf[7] = (uint8_t)((w1 >> 24U) & 0xFFUL);
    }
}

void bsp_qspi_psram_init(uint8_t id_out[8])
{
    qspi_cfg_t     qspi_cfg;
    qspi_cmd_cfg_t cmd;

    psram_gpio_init();

    rcc_ahb_clock_enable(RCC_AHB_QSPI);
    qspi_deinit();

    qspi_cfg_default(&qspi_cfg);
    qspi_cfg.sample_shift = QSPI_SSHIFT_NONE;
    qspi_cfg.prescaler    = 2U;    /* 216 MHz / 3 = 72 MHz */
    qspi_cfg.flash_size   = 0x14U; /* 2 MiB: 2^(20 + 1) bytes */
    qspi_cfg.clock_mode   = QSPI_CKMODE_0;
    qspi_cfg.cs_high_time = 0U;
    qspi_init(&qspi_cfg);

    qspi_fifo_threshold_set(0U);
    qspi_enable();

    /* Reset PSRAM, read ID, and enter QPI mode */
    psram_send_simple_cmd(PSRAM_CMD_EXIT_QUAD, QSPI_LINE_4);
    psram_send_simple_cmd(PSRAM_CMD_RESET_ENABLE, QSPI_LINE_1);
    psram_send_simple_cmd(PSRAM_CMD_RESET_MEMORY, QSPI_LINE_1);
    psram_read_id(id_out);
    psram_send_simple_cmd(PSRAM_CMD_ENTER_QUAD, QSPI_LINE_1);

    /* Enable memory-mapped write and configure WR_CCR (0x38) + CCR (0xEB) */
    qspi_mmw_enable();

    qspi_cmd_cfg_default(&cmd);
    cmd.instruction   = PSRAM_CMD_QUAD_PROG;
    cmd.instr_mode    = QSPI_LINE_4;
    cmd.addr_mode     = QSPI_LINE_4;
    cmd.addr_size     = QSPI_SIZE_24B;
    cmd.data_mode     = QSPI_LINE_4;
    cmd.dummy_cycles  = 0U;
    cmd.ddr_hold_half = true;
    cmd.fmode         = QSPI_FMODE_MEMORY_MAPPED;
    qspi_write_cmd_config(&cmd);

    cmd.instruction   = PSRAM_CMD_QUAD_FAST_READ;
    cmd.dummy_cycles  = 6U;
    cmd.fmode         = QSPI_FMODE_MEMORY_MAPPED;
    qspi_cmd_config(&cmd);
}

void bsp_qspi_psram_xip_guard_start(void)
{
    rcc_clocks_t   clocks;
    tim_base_cfg_t tim_cfg;
    dma_cfg_t      dma_cfg;

    /* Periodic TIM2 -> DMA1_CHANNEL2 1-byte dummy write to guard PSRAM XIP continuous read */
    rcc_ahb_clock_enable(RCC_AHB_DMA1);
    dma_deinit(DMA1_CHANNEL2);
    dma_cfg_default(&dma_cfg);
    dma_cfg.periph_addr = (uint32_t)&s_guard_dummy_byte;
    dma_cfg.mem_addr    = BSP_QSPI_PSRAM_GUARD_ADDR;
    dma_cfg.dir         = DMA_DIR_PERIPH_TO_MEM;
    dma_cfg.periph_size = DMA_DATA_SIZE_BYTE;
    dma_cfg.mem_size    = DMA_DATA_SIZE_BYTE;
    dma_cfg.periph_inc  = true;
    dma_cfg.mem_inc     = false;
    dma_cfg.mode        = DMA_MODE_CIRCULAR;
    dma_cfg.buffer_size = 1UL;
    dma_cfg.priority    = DMA_PRIO_VERY_HIGH;
    dma_cfg.mem_to_mem  = false;
    dma_init(DMA1_CHANNEL2, &dma_cfg);
    dma_enable(DMA1_CHANNEL2);

    rcc_apb1_clock_enable(RCC_APB1_TIM2);
    rcc_clocks_get(&clocks);
    tim_base_cfg_default(&tim_cfg);
    tim_cfg.period       = 4U;
    tim_cfg.prescaler    = (uint16_t)(((clocks.pclk1 * 2UL) / 1000000UL) - 1UL);
    tim_cfg.clock_div    = TIM_CKD_DIV1;
    tim_cfg.counter_mode = TIM_CNT_UP;
    tim_base_init(TIM2, &tim_cfg);
    tim_dma_enable(TIM2, TIM_DMA_UPDATE);
    tim_enable(TIM2);
}
