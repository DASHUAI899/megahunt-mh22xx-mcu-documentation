/**
 * @file    mh22xx_crc.h
 * @brief   CRC calculation unit driver interface for MH22xx series MCUs.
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

#ifndef MH22XX_CRC_H
#define MH22XX_CRC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/**
 * @brief Hardware CRC polynomial and bit-order mode selection.
 */
typedef enum {
    CRC_MODE_16_IBM         = 1U,
    CRC_MODE_16_MAXIM       = 2U,
    CRC_MODE_16_USB         = 3U,
    CRC_MODE_16_MODBUS      = 4U,
    CRC_MODE_16_CCITT       = 5U,
    CRC_MODE_16_CCITT_FALSE = 6U,
    CRC_MODE_16_X25         = 7U,
    CRC_MODE_16_XMODEM      = 8U,
    CRC_MODE_32             = 9U,
    CRC_MODE_32_MPEG2       = 10U
} crc_mode_t;

#define CRC_MODE_VALID(x)                                                               \
    (((uint32_t)(x) >= (uint32_t)CRC_MODE_16_IBM) &&                                    \
     ((uint32_t)(x) <= (uint32_t)CRC_MODE_32_MPEG2))

/** @brief  Reset the CRC data register to the initial value (CR.RESET = 1). */
void crc_reset(void);

/**
 * @brief  Feed one 32-bit word into the CRC unit and return the updated CRC value.
 * @param  data  32-bit input word.
 * @return Updated CRC result.
 */
uint32_t crc_word_calc(uint32_t data);

/**
 * @brief  Compute the CRC over a buffer of 32-bit words using the selected CRC mode.
 * @param  mode  CRC algorithm selection (crc_mode_t).
 * @param  buf   Pointer to input 32-bit word buffer.
 * @param  len   Number of 32-bit words.
 * @return Computed 16-bit or 32-bit CRC value.
 */
uint32_t crc_block_calc(crc_mode_t mode, const uint32_t *buf, uint32_t len);

/**
 * @brief  Read the current CRC data register value.
 * @return Current CRC->dr value.
 */
uint32_t crc_value_get(void);

/**
 * @brief  Store an 8-bit scratch value in the CRC independent data register (IDR).
 * @param  value  8-bit value to store.
 */
void crc_idr_set(uint8_t value);

/**
 * @brief  Read the 8-bit scratch value from the CRC independent data register (IDR).
 * @return Stored 8-bit value.
 */
uint8_t crc_idr_get(void);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_CRC_H */
