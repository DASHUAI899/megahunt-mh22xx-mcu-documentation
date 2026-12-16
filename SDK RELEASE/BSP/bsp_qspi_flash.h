/**
 * @file    bsp_qspi_flash.h
 * @brief   QSPI NOR Flash board driver interface (Indirect + XIP) for MH22xx.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef BSP_QSPI_FLASH_H
#define BSP_QSPI_FLASH_H

#include <stdint.h>
#include "mh22xx.h"

#define BSP_QSPI_FLASH_XIP_BASE     (0xB1000000UL)
#define BSP_QSPI_FLASH_PAGE_SIZE    (256U)
#define BSP_QSPI_FLASH_SECTOR_SIZE  (4096U)

void     bsp_qspi_flash_init(void);
uint32_t bsp_qspi_flash_read_id(void);
void     bsp_qspi_flash_erase_sector(uint32_t addr);
void     bsp_qspi_flash_page_program(uint32_t addr, const uint8_t *buf, uint16_t len);
void     bsp_qspi_flash_read(uint32_t addr, uint8_t *buf, uint32_t len);
void     bsp_qspi_flash_xip_enable(void);

#endif /* BSP_QSPI_FLASH_H */
