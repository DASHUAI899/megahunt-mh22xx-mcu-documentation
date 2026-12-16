/**
 * @file    bsp_sdcard.h
 * @brief   Clean-room SDIO SD/SDHC/SDXC card driver interface for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 */

#ifndef BSP_SDCARD_H
#define BSP_SDCARD_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

#define BSP_SDCARD_BLOCK_SIZE (512UL)

typedef enum {
    BSP_SDCARD_TYPE_UNKNOWN = 0U,
    BSP_SDCARD_TYPE_SDSC_V1 = 1U,
    BSP_SDCARD_TYPE_SDSC_V2 = 2U,
    BSP_SDCARD_TYPE_SDHC    = 3U
} bsp_sdcard_type_t;

typedef struct {
    bsp_sdcard_type_t type;
    uint16_t          rca;
    uint32_t          block_size;
    uint32_t          block_count;
    uint64_t          capacity_bytes;
    uint32_t          cid[4];
    uint32_t          csd[4];
} bsp_sdcard_info_t;

/**
 * @brief  Initialize SDIO peripheral, GPIO, DMA, and enumerate the SD card.
 * @param  info  Optional pointer to receive parsed card information (may be NULL).
 * @return MH_OK on success, error status otherwise.
 */
mh_status_t bsp_sdcard_init(bsp_sdcard_info_t *info);

/**
 * @brief  Read one or more 512-byte sectors from the SD card via SDIO DMA.
 * @param  buf     Destination buffer (must be 4-byte aligned).
 * @param  sector  Starting logical block address (512-byte sector index).
 * @param  count   Number of sectors to read.
 * @return MH_OK on success, error status otherwise.
 */
mh_status_t bsp_sdcard_read_blocks(uint8_t *buf, uint32_t sector, uint32_t count);

/**
 * @brief  Write one or more 512-byte sectors to the SD card via SDIO DMA.
 * @param  buf     Source buffer (must be 4-byte aligned).
 * @param  sector  Starting logical block address (512-byte sector index).
 * @param  count   Number of sectors to write.
 * @return MH_OK on success, error status otherwise.
 */
mh_status_t bsp_sdcard_write_blocks(const uint8_t *buf, uint32_t sector, uint32_t count);

/**
 * @brief  Erase a contiguous range of sectors on the SD card.
 * @param  start_sector  First sector index to erase.
 * @param  end_sector    Last sector index to erase (inclusive).
 * @return MH_OK on success, error status otherwise.
 */
mh_status_t bsp_sdcard_erase(uint32_t start_sector, uint32_t end_sector);

/**
 * @brief  Return pointer to the cached card information structure.
 */
const bsp_sdcard_info_t *bsp_sdcard_info_get(void);

/**
 * @brief  Query whether the SD card is idle and ready for the next transfer.
 * @return true if ready, false if busy or error.
 */
bool bsp_sdcard_is_ready(void);

/**
 * @brief  SDIO global interrupt handler hook (invoke from SDIO_IRQHandler).
 */
void bsp_sdcard_irq_handler(void);

#ifdef __cplusplus
}
#endif

#endif /* BSP_SDCARD_H */
