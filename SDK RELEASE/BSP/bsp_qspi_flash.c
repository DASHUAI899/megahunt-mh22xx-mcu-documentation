/**
 * @file    bsp_qspi_flash.c
 * @brief   QSPI NOR Flash board driver implementation (Indirect + XIP) for MH22xx.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "bsp_qspi_flash.h"

#define QFLASH_CMD_WRITE_ENABLE     (0x06U)
#define QFLASH_CMD_READ_SR1         (0x05U)
#define QFLASH_CMD_READ_JEDEC_ID    (0x9FU)
#define QFLASH_CMD_FAST_READ        (0x0BU)
#define QFLASH_CMD_QUAD_IO_READ     (0xEBU)
#define QFLASH_CMD_PAGE_PROGRAM     (0x02U)
#define QFLASH_CMD_SECTOR_ERASE     (0x20U)

static void qflash_wait_busy(void)
{
    while (qspi_flag_get(QSPI_FLAG_BUSY)) {
    }
}

static void qflash_gpio_init(void)
{
    gpio_cfg_t gpio_cfg;

    rcc_apb2_clock_enable(RCC_APB2_GPIOB | RCC_APB2_AFIO);
    gpio_remap_enable(GPIO_REMAP_SWJ_JTAG_DISABLE);
    gpio_remap_enable(GPIO_REMAP_QSPI_AF2);

    /* PB2=CLK, PB10=CS, PB6=D0, PB5=D1, PB4=D2, PB3=D3 */
    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.mode  = GPIO_MODE_AF_PP;
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_cfg.pins  = GPIO_PIN_2 | GPIO_PIN_3 | GPIO_PIN_4 |
                     GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_10;
    gpio_init(GPIOB, &gpio_cfg);
}

static void qflash_write_enable(void)
{
    qspi_cmd_cfg_t cmd;

    qflash_wait_busy();
    qspi_cmd_cfg_default(&cmd);
    cmd.instruction = QFLASH_CMD_WRITE_ENABLE;
    cmd.instr_mode  = QSPI_LINE_1;
    cmd.fmode       = QSPI_FMODE_INDIRECT_WRITE;
    qspi_cmd_config(&cmd);
    qflash_wait_busy();
}

static void qflash_wait_wip_clear(void)
{
    qspi_cmd_cfg_t cmd;

    qflash_wait_busy();
    qspi_auto_polling_config(0x00UL, 0x01UL, QSPI_PMM_AND);
    qspi_auto_polling_interval_set(0x10U);
    qspi_auto_polling_stop_enable();
    qspi_data_length_set(0UL);

    qspi_cmd_cfg_default(&cmd);
    cmd.instruction = QFLASH_CMD_READ_SR1;
    cmd.instr_mode  = QSPI_LINE_1;
    cmd.data_mode   = QSPI_LINE_1;
    cmd.fmode       = QSPI_FMODE_AUTO_POLLING;
    qspi_cmd_config(&cmd);

    while (!qspi_flag_get(QSPI_FLAG_SM)) {
    }
    qspi_flag_clear(QSPI_FLAG_SM);
    qflash_wait_busy();
}

void bsp_qspi_flash_init(void)
{
    qspi_cfg_t qspi_cfg;

    qflash_gpio_init();

    rcc_ahb_clock_enable(RCC_AHB_QSPI);
    qspi_deinit();

    qspi_cfg_default(&qspi_cfg);
    qspi_cfg.sample_shift = QSPI_SSHIFT_HALFCYCLE;
    qspi_cfg.prescaler    = 3U;    /* 216 MHz / 4 = 54 MHz */
    qspi_cfg.flash_size   = 0x17U; /* 16 MiB: 2^(23 + 1) bytes */
    qspi_cfg.clock_mode   = QSPI_CKMODE_0;
    qspi_cfg.cs_high_time = 1U;
    qspi_init(&qspi_cfg);

    qspi_fifo_threshold_set(0U);
    qspi_enable();
}

uint32_t bsp_qspi_flash_read_id(void)
{
    qspi_cmd_cfg_t cmd;
    uint32_t       id = 0UL;

    qflash_wait_busy();
    qspi_data_length_set(2UL); /* 3 bytes */

    qspi_cmd_cfg_default(&cmd);
    cmd.instruction = QFLASH_CMD_READ_JEDEC_ID;
    cmd.instr_mode  = QSPI_LINE_1;
    cmd.data_mode   = QSPI_LINE_1;
    cmd.fmode       = QSPI_FMODE_INDIRECT_READ;
    qspi_cmd_config(&cmd);

    while (!qspi_flag_get(QSPI_FLAG_FT)) {
    }
    id |= (uint32_t)qspi_data8_recv() << 16U;
    while (!qspi_flag_get(QSPI_FLAG_FT)) {
    }
    id |= (uint32_t)qspi_data8_recv() << 8U;
    while (!qspi_flag_get(QSPI_FLAG_FT)) {
    }
    id |= (uint32_t)qspi_data8_recv();
    qflash_wait_busy();
    return id;
}

void bsp_qspi_flash_erase_sector(uint32_t addr)
{
    qspi_cmd_cfg_t cmd;

    qflash_write_enable();
    qflash_wait_busy();

    qspi_cmd_cfg_default(&cmd);
    cmd.instruction = QFLASH_CMD_SECTOR_ERASE;
    cmd.instr_mode  = QSPI_LINE_1;
    cmd.addr_mode   = QSPI_LINE_1;
    cmd.addr_size   = QSPI_SIZE_24B;
    cmd.fmode       = QSPI_FMODE_INDIRECT_WRITE;
    qspi_cmd_config(&cmd);
    qspi_address_set(addr);

    qflash_wait_wip_clear();
}

void bsp_qspi_flash_page_program(uint32_t addr, const uint8_t *buf, uint16_t len)
{
    qspi_cmd_cfg_t cmd;
    uint16_t       i;

    if ((buf == NULL) || (len == 0U)) {
        return;
    }

    qflash_write_enable();
    qflash_wait_busy();
    qspi_data_length_set((uint32_t)len - 1UL);

    qspi_cmd_cfg_default(&cmd);
    cmd.instruction = QFLASH_CMD_PAGE_PROGRAM;
    cmd.instr_mode  = QSPI_LINE_1;
    cmd.addr_mode   = QSPI_LINE_1;
    cmd.addr_size   = QSPI_SIZE_24B;
    cmd.data_mode   = QSPI_LINE_1;
    cmd.fmode       = QSPI_FMODE_INDIRECT_WRITE;
    qspi_cmd_config(&cmd);
    qspi_address_set(addr);

    for (i = 0U; i < len; i++) {
        while (!qspi_flag_get(QSPI_FLAG_FT)) {
        }
        qspi_data8_send(buf[i]);
    }
    qflash_wait_wip_clear();
}

void bsp_qspi_flash_read(uint32_t addr, uint8_t *buf, uint32_t len)
{
    qspi_cmd_cfg_t cmd;
    uint32_t       i;

    if ((buf == NULL) || (len == 0UL)) {
        return;
    }

    qflash_wait_busy();
    qspi_data_length_set(len - 1UL);

    qspi_cmd_cfg_default(&cmd);
    cmd.instruction  = QFLASH_CMD_FAST_READ;
    cmd.instr_mode   = QSPI_LINE_1;
    cmd.addr_mode    = QSPI_LINE_1;
    cmd.addr_size    = QSPI_SIZE_24B;
    cmd.data_mode    = QSPI_LINE_1;
    cmd.dummy_cycles = 8U;
    cmd.fmode        = QSPI_FMODE_INDIRECT_READ;
    qspi_cmd_config(&cmd);
    qspi_address_set(addr);

    for (i = 0UL; i < len; i++) {
        while (!qspi_flag_get(QSPI_FLAG_FT)) {
        }
        buf[i] = qspi_data8_recv();
    }
    qflash_wait_busy();
}

void bsp_qspi_flash_xip_enable(void)
{
    qspi_cmd_cfg_t cmd;

    qflash_wait_busy();
    qspi_cmd_cfg_default(&cmd);
    cmd.instruction  = QFLASH_CMD_FAST_READ;
    cmd.instr_mode   = QSPI_LINE_1;
    cmd.addr_mode    = QSPI_LINE_1;
    cmd.addr_size    = QSPI_SIZE_24B;
    cmd.data_mode    = QSPI_LINE_1;
    cmd.dummy_cycles = 8U;
    cmd.fmode        = QSPI_FMODE_MEMORY_MAPPED;
    qspi_cmd_config(&cmd);
}
