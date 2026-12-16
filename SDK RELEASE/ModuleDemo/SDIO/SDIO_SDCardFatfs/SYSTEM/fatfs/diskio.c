/**
 * @file    diskio.c
 * @brief   FatFs low-level disk I/O layer backed by BSP SDIO SD card driver.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <string.h>
#include "diskio.h"
#include "mh22xx.h"
#include "bsp_sdcard.h"

#define DEV_SDCARD 0U

DSTATUS disk_status(BYTE pdrv)
{
    if (pdrv == DEV_SDCARD) {
        return 0U;
    }
    return STA_NOINIT;
}

DSTATUS disk_initialize(BYTE pdrv)
{
    if (pdrv == DEV_SDCARD) {
        if (bsp_sdcard_init(NULL) == MH_OK) {
            return 0U;
        }
    }
    return STA_NOINIT;
}

DRESULT disk_read(BYTE pdrv, BYTE *buff, DWORD sector, UINT count)
{
    if ((pdrv != DEV_SDCARD) || (count == 0U)) {
        return RES_PARERR;
    }

    if (((uintptr_t)buff & 3U) != 0U) {
        uint32_t scratch[BSP_SDCARD_BLOCK_SIZE / 4U];
        while (count-- > 0U) {
            if (bsp_sdcard_read_blocks((uint8_t *)scratch, (uint32_t)sector, 1UL) != MH_OK) {
                return RES_ERROR;
            }
            memcpy(buff, scratch, BSP_SDCARD_BLOCK_SIZE);
            buff += BSP_SDCARD_BLOCK_SIZE;
            sector++;
        }
        return RES_OK;
    }

    if (bsp_sdcard_read_blocks(buff, (uint32_t)sector, (uint32_t)count) != MH_OK) {
        return RES_ERROR;
    }
    return RES_OK;
}

#if _USE_WRITE
DRESULT disk_write(BYTE pdrv, const BYTE *buff, DWORD sector, UINT count)
{
    if ((pdrv != DEV_SDCARD) || (count == 0U)) {
        return RES_PARERR;
    }

    if (((uintptr_t)buff & 3U) != 0U) {
        uint32_t scratch[BSP_SDCARD_BLOCK_SIZE / 4U];
        while (count-- > 0U) {
            memcpy(scratch, buff, BSP_SDCARD_BLOCK_SIZE);
            if (bsp_sdcard_write_blocks((const uint8_t *)scratch, (uint32_t)sector, 1UL) != MH_OK) {
                return RES_ERROR;
            }
            buff += BSP_SDCARD_BLOCK_SIZE;
            sector++;
        }
        return RES_OK;
    }

    if (bsp_sdcard_write_blocks(buff, (uint32_t)sector, (uint32_t)count) != MH_OK) {
        return RES_ERROR;
    }
    return RES_OK;
}
#endif

#if _USE_IOCTL
DRESULT disk_ioctl(BYTE pdrv, BYTE cmd, void *buff)
{
    const bsp_sdcard_info_t *info;

    if (pdrv != DEV_SDCARD) {
        return RES_PARERR;
    }

    info = bsp_sdcard_info_get();
    switch (cmd) {
    case GET_SECTOR_SIZE:
        *(WORD *)buff = (WORD)BSP_SDCARD_BLOCK_SIZE;
        return RES_OK;
    case GET_BLOCK_SIZE:
        *(DWORD *)buff = 1UL;
        return RES_OK;
    case GET_SECTOR_COUNT:
        *(DWORD *)buff = (DWORD)info->block_count;
        return RES_OK;
    case CTRL_SYNC:
        return bsp_sdcard_is_ready() ? RES_OK : RES_NOTRDY;
    default:
        return RES_PARERR;
    }
}
#endif

__weak DWORD get_fattime(void)
{
    return ((DWORD)(2026U - 1980U) << 25U) | ((DWORD)1U << 21U) | ((DWORD)1U << 16U);
}
