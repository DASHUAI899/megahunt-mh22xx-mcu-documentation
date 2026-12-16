/**
 * @file    mh22xx_bkp.c
 * @brief   Backup registers (BKP) peripheral driver implementation for MH22xx series MCUs.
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

#include "mh22xx_bkp.h"
#include "mh22xx_rcc.h"

#define BKP_CR_TPE_MASK    ((uint16_t)MH_BIT(0U))
#define BKP_CR_TPAL_MASK   ((uint16_t)MH_BIT(1U))

#define BKP_CSR_CTE_MASK   ((uint16_t)MH_BIT(0U))
#define BKP_CSR_CTI_MASK   ((uint16_t)MH_BIT(1U))
#define BKP_CSR_TPIE_MASK  ((uint16_t)MH_BIT(2U))
#define BKP_CSR_TEF_MASK   ((uint16_t)MH_BIT(8U))
#define BKP_CSR_TIF_MASK   ((uint16_t)MH_BIT(9U))

#define BKP_RTCCR_CAL_MASK (0x007FU)
#define BKP_RTCCR_OUT_MASK (0x0380U)

void bkp_deinit(void)
{
    rcc_backup_reset_enable();
    rcc_backup_reset_disable();
}

void bkp_tamper_level_set(bkp_tamper_level_t level)
{
    MH_ASSERT(BKP_TAMPER_LEVEL_VALID(level));
    if (level == BKP_TAMPER_LEVEL_LOW) {
        BKP->cr |= BKP_CR_TPAL_MASK;
    } else {
        BKP->cr &= (uint16_t)(~BKP_CR_TPAL_MASK);
    }
}

void bkp_tamper_enable(void)
{
    BKP->cr |= BKP_CR_TPE_MASK;
}

void bkp_tamper_disable(void)
{
    BKP->cr &= (uint16_t)(~BKP_CR_TPE_MASK);
}

void bkp_it_enable(void)
{
    BKP->csr |= BKP_CSR_TPIE_MASK;
}

void bkp_it_disable(void)
{
    BKP->csr &= (uint16_t)(~BKP_CSR_TPIE_MASK);
}

void bkp_rtc_output_set(bkp_rtc_out_t src)
{
    uint16_t val;

    MH_ASSERT(BKP_RTC_OUT_VALID(src));
    val        = (uint16_t)(BKP->rtccr & (uint16_t)(~BKP_RTCCR_OUT_MASK));
    BKP->rtccr = (uint16_t)(val | (uint16_t)src);
}

void bkp_rtc_calibration_set(uint8_t value)
{
    uint16_t val;

    MH_ASSERT(BKP_RTC_CALIB_VALID(value));
    val        = (uint16_t)(BKP->rtccr & (uint16_t)(~BKP_RTCCR_CAL_MASK));
    BKP->rtccr = (uint16_t)(val | (uint16_t)(value & BKP_RTCCR_CAL_MASK));
}

void bkp_data_write(bkp_dr_t reg_offset, uint16_t data)
{
    volatile uint32_t *reg;

    MH_ASSERT(BKP_DR_VALID(reg_offset));
    reg  = (volatile uint32_t *)(BKP_BASE + (uint32_t)reg_offset);
    *reg = (uint32_t)data;
}

uint16_t bkp_data_read(bkp_dr_t reg_offset)
{
    const volatile uint32_t *reg;

    MH_ASSERT(BKP_DR_VALID(reg_offset));
    reg = (const volatile uint32_t *)(BKP_BASE + (uint32_t)reg_offset);
    return (uint16_t)(*reg);
}

bool bkp_flag_get(void)
{
    return (BKP->csr & BKP_CSR_TEF_MASK) != 0U;
}

void bkp_flag_clear(void)
{
    BKP->csr |= BKP_CSR_CTE_MASK;
}

bool bkp_it_flag_get(void)
{
    return (BKP->csr & BKP_CSR_TIF_MASK) != 0U;
}

void bkp_it_flag_clear(void)
{
    BKP->csr |= BKP_CSR_CTI_MASK;
}
