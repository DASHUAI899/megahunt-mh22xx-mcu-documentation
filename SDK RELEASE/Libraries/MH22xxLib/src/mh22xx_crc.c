/**
 * @file    mh22xx_crc.c
 * @brief   CRC calculation unit driver implementation for MH22xx series MCUs.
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

#include "mh22xx_crc.h"

#define CRC_CR_RESET_MASK  MH_BIT(0U)
#define CRC_CSR_POLY_SEL   (0x01UL)
#define CRC_CSR_TYPE_SEL   (0x02UL)
#define CRC_CSR_REV_IN     (0x04UL)
#define CRC_CSR_REV_OUT    (0x10UL)
#define CRC_CSR_XOR_OUT    (0x20UL)
#define CRC_CSR_MODE_MASK  (CRC_CSR_POLY_SEL | CRC_CSR_TYPE_SEL | CRC_CSR_REV_IN | \
                            CRC_CSR_REV_OUT | CRC_CSR_XOR_OUT)

void crc_reset(void)
{
    CRC->cr = CRC_CR_RESET_MASK;
}

uint32_t crc_word_calc(uint32_t data)
{
    CRC->dr = data;
    return CRC->dr;
}

uint32_t crc_block_calc(crc_mode_t mode, const uint32_t *buf, uint32_t len)
{
    uint32_t csr_bits = 0UL;
    uint32_t init_val = 0UL;
    bool     is_crc32 = false;
    uint32_t i;

    MH_ASSERT(CRC_MODE_VALID(mode));
    MH_ASSERT((buf != NULL) || (len == 0UL));

    switch (mode) {
    case CRC_MODE_16_IBM:
        init_val = 0x0000UL;
        csr_bits = CRC_CSR_REV_IN | CRC_CSR_REV_OUT;
        break;
    case CRC_MODE_16_MAXIM:
        init_val = 0x0000UL;
        csr_bits = CRC_CSR_REV_IN | CRC_CSR_REV_OUT | CRC_CSR_XOR_OUT;
        break;
    case CRC_MODE_16_USB:
        init_val = 0xFFFFUL;
        csr_bits = CRC_CSR_REV_IN | CRC_CSR_REV_OUT | CRC_CSR_XOR_OUT;
        break;
    case CRC_MODE_16_MODBUS:
        init_val = 0xFFFFUL;
        csr_bits = CRC_CSR_REV_IN | CRC_CSR_REV_OUT;
        break;
    case CRC_MODE_16_CCITT:
        init_val = 0x0000UL;
        csr_bits = CRC_CSR_REV_IN | CRC_CSR_REV_OUT | CRC_CSR_POLY_SEL;
        break;
    case CRC_MODE_16_CCITT_FALSE:
        init_val = 0xFFFFUL;
        csr_bits = CRC_CSR_POLY_SEL;
        break;
    case CRC_MODE_16_X25:
        init_val = 0xFFFFUL;
        csr_bits = CRC_CSR_REV_IN | CRC_CSR_REV_OUT | CRC_CSR_XOR_OUT | CRC_CSR_POLY_SEL;
        break;
    case CRC_MODE_16_XMODEM:
        init_val = 0x0000UL;
        csr_bits = CRC_CSR_POLY_SEL;
        break;
    case CRC_MODE_32:
        init_val = 0xFFFFFFFFUL;
        csr_bits = CRC_CSR_REV_IN | CRC_CSR_REV_OUT | CRC_CSR_XOR_OUT | CRC_CSR_TYPE_SEL;
        is_crc32 = true;
        break;
    case CRC_MODE_32_MPEG2:
        init_val = 0xFFFFFFFFUL;
        csr_bits = CRC_CSR_TYPE_SEL;
        is_crc32 = true;
        break;
    default:
        return 0UL;
    }

    CRC->ini = init_val;
    CRC->cr  = CRC_CR_RESET_MASK;
    MH_REG_MOD(CRC->csr, CRC_CSR_MODE_MASK, csr_bits);

    for (i = 0UL; i < len; i++) {
        CRC->dr = buf[i];
    }

    return is_crc32 ? CRC->dr : (CRC->dr & 0xFFFFUL);
}

uint32_t crc_value_get(void)
{
    return CRC->dr;
}

void crc_idr_set(uint8_t value)
{
    CRC->idr = value;
}

uint8_t crc_idr_get(void)
{
    return CRC->idr;
}
