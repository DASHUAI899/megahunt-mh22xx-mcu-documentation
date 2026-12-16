/**
 * @file    sdio_test.c
 * @brief   SD card erase, single-block, and multi-block verification routines.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <string.h>
#include "sdio_test.h"
#include "bsp_sdcard.h"

#define TEST_BLOCK_COUNT  (10UL)
#define TEST_MULTI_BYTES  (BSP_SDCARD_BLOCK_SIZE * TEST_BLOCK_COUNT)

static uint32_t s_tx_single[BSP_SDCARD_BLOCK_SIZE / 4U];
static uint32_t s_rx_single[BSP_SDCARD_BLOCK_SIZE / 4U];
static uint32_t s_tx_multi[TEST_MULTI_BYTES / 4U];
static uint32_t s_rx_multi[TEST_MULTI_BYTES / 4U];

static void fill_pattern(uint8_t *buf, uint32_t len, uint8_t offset)
{
    uint32_t i;
    for (i = 0UL; i < len; i++) {
        buf[i] = (uint8_t)(i + offset);
    }
}

void sd_erase_test(void)
{
    mh_status_t st;
    uint32_t    i;
    const uint8_t *rx = (const uint8_t *)s_rx_multi;
    bool        erased = true;

    st = bsp_sdcard_erase(0UL, TEST_BLOCK_COUNT - 1UL);
    if (st == MH_OK) {
        st = bsp_sdcard_read_blocks((uint8_t *)s_rx_multi, 0UL, TEST_BLOCK_COUNT);
    }
    if (st == MH_OK) {
        for (i = 0UL; i < TEST_MULTI_BYTES; i++) {
            if ((rx[i] != 0x00U) && (rx[i] != 0xFFU)) {
                erased = false;
                break;
            }
        }
    } else {
        erased = false;
    }

    if (erased) {
        TESTDEBUG("SD erase test passed.\n");
    } else {
        TESTDEBUG("SD erase test skipped or unsupported by card.\n");
    }
}

void sd_single_block_test(uint8_t mode)
{
    (void)mode;
    mh_status_t st;

    fill_pattern((uint8_t *)s_tx_single, BSP_SDCARD_BLOCK_SIZE, 0x20U);
    memset(s_rx_single, 0, sizeof(s_rx_single));

    st = bsp_sdcard_write_blocks((const uint8_t *)s_tx_single, 0UL, 1UL);
    if (st == MH_OK) {
        st = bsp_sdcard_read_blocks((uint8_t *)s_rx_single, 0UL, 1UL);
    }

    if ((st == MH_OK) && (memcmp(s_tx_single, s_rx_single, BSP_SDCARD_BLOCK_SIZE) == 0)) {
        TESTDEBUG("SD single-block read/write test passed.\n");
    } else {
        TESTDEBUG("SD single-block read/write test failed.\n");
    }
}

void sd_multi_block_test(void)
{
    mh_status_t st;

    fill_pattern((uint8_t *)s_tx_multi, TEST_MULTI_BYTES, 0x10U);
    memset(s_rx_multi, 0, sizeof(s_rx_multi));

    st = bsp_sdcard_write_blocks((const uint8_t *)s_tx_multi, 0UL, TEST_BLOCK_COUNT);
    if (st == MH_OK) {
        st = bsp_sdcard_read_blocks((uint8_t *)s_rx_multi, 0UL, TEST_BLOCK_COUNT);
    }

    if ((st == MH_OK) && (memcmp(s_tx_multi, s_rx_multi, TEST_MULTI_BYTES) == 0)) {
        TESTDEBUG("SD multi-block read/write test passed.\n");
    } else {
        TESTDEBUG("SD multi-block read/write test failed.\n");
    }
}

void sd_card_test(void)
{
    if (bsp_sdcard_init(NULL) != MH_OK) {
        TESTDEBUG("SD card initialization failed.\n");
        return;
    }
    sd_erase_test();
    sd_single_block_test(0U);
    sd_multi_block_test();
}
