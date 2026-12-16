/**
 * @file    bsp_i2c_eeprom.h
 * @brief   I2C EEPROM driver interface (AT24C02 / ZD24C1M) for MH22xx.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef BSP_I2C_EEPROM_H
#define BSP_I2C_EEPROM_H

#include <stdint.h>
#include "mh22xx.h"

typedef struct {
    i2c_reg_t *i2c;        /*!< I2C peripheral instance (e.g. I2C1) */
    uint32_t   clock_hz;   /*!< I2C SCL clock in Hz (e.g. 400000) */
    uint8_t    dev_addr;   /*!< 8-bit base device address (e.g. 0xA0) */
    uint8_t    addr_bytes; /*!< Memory address width: 1 (AT24C02) or 2 (24C64..24C1M) */
    uint16_t   page_size;  /*!< Write page size in bytes (e.g. 8 or 256) */
} bsp_eeprom_cfg_t;

void        bsp_eeprom_init(const bsp_eeprom_cfg_t *cfg);
mh_status_t bsp_eeprom_wait_ready(uint32_t addr);
mh_status_t bsp_eeprom_write(uint32_t addr, const uint8_t *buf, uint32_t len);
mh_status_t bsp_eeprom_read(uint32_t addr, uint8_t *buf, uint32_t len);

#endif /* BSP_I2C_EEPROM_H */
