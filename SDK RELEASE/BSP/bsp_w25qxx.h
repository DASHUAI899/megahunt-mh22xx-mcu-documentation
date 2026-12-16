/**
 * @file    bsp_w25qxx.h
 * @brief   W25Qxx SPI NOR Flash driver interface for MH22xx.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef BSP_W25QXX_H
#define BSP_W25QXX_H

#include <stdint.h>
#include "mh22xx.h"

/* W25Qxx Manufacturer / Device IDs */
#define W25QXX_ID_W25Q80    (0xEF13U)
#define W25QXX_ID_W25Q16    (0xEF14U)
#define W25QXX_ID_W25Q32    (0xEF15U)
#define W25QXX_ID_W25Q64    (0xEF16U)
#define W25QXX_ID_W25Q128   (0xEF17U)

/* W25Qxx Geometry */
#define W25QXX_PAGE_SIZE    (256U)
#define W25QXX_SECTOR_SIZE  (4096U)

/* W25Qxx Command Codes */
#define W25QXX_CMD_WRITE_ENABLE         (0x06U)
#define W25QXX_CMD_WRITE_DISABLE        (0x04U)
#define W25QXX_CMD_READ_STATUS_REG      (0x05U)
#define W25QXX_CMD_WRITE_STATUS_REG     (0x01U)
#define W25QXX_CMD_READ_DATA            (0x03U)
#define W25QXX_CMD_FAST_READ_DATA       (0x0BU)
#define W25QXX_CMD_PAGE_PROGRAM         (0x02U)
#define W25QXX_CMD_BLOCK_ERASE          (0xD8U)
#define W25QXX_CMD_SECTOR_ERASE         (0x20U)
#define W25QXX_CMD_CHIP_ERASE           (0xC7U)
#define W25QXX_CMD_POWER_DOWN           (0xB9U)
#define W25QXX_CMD_RELEASE_POWER_DOWN   (0xABU)
#define W25QXX_CMD_MANUFACT_DEVICE_ID   (0x90U)
#define W25QXX_CMD_JEDEC_ID             (0x9FU)

void     w25qxx_init(void);
uint16_t w25qxx_read_id(void);
uint8_t  w25qxx_read_sr(void);
void     w25qxx_write_sr(uint8_t sr);
void     w25qxx_write_enable(void);
void     w25qxx_write_disable(void);
void     w25qxx_wait_busy(void);
void     w25qxx_read(uint8_t *buf, uint32_t addr, uint16_t len);
void     w25qxx_write_no_check(const uint8_t *buf, uint32_t addr, uint16_t len);
void     w25qxx_write(const uint8_t *buf, uint32_t addr, uint16_t len);
void     w25qxx_erase_chip(void);
void     w25qxx_erase_sector(uint32_t sector_idx);
void     w25qxx_power_down(void);
void     w25qxx_wakeup(void);

#endif /* BSP_W25QXX_H */
