/**
 * @file    bsp_qspi_psram.h
 * @brief   QSPI PSRAM (2 MiB, XIP Memory-Mapped) board driver interface for MH22xx.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef BSP_QSPI_PSRAM_H
#define BSP_QSPI_PSRAM_H

#include <stdint.h>
#include "mh22xx.h"

#define BSP_QSPI_PSRAM_XIP_BASE     (0xB1000000UL)
#define BSP_QSPI_PSRAM_SIZE         (2UL * 1024UL * 1024UL)
#define BSP_QSPI_PSRAM_GUARD_ADDR   (0xB1100000UL)

void bsp_qspi_psram_init(uint8_t id_out[8]);
void bsp_qspi_psram_xip_guard_start(void);

#endif /* BSP_QSPI_PSRAM_H */
