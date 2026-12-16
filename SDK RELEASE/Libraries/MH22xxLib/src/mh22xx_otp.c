/**
 * @file    mh22xx_otp.c
 * @brief   OTP memory peripheral driver implementation for MH22xx series MCUs.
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

#include "mh22xx_otp.h"

#define SYSCFG_UNLOCK_KEY (0x308684D1UL)

void otp_power_on(uint32_t ldo_time)
{
    RCC->syscfg_config |= MH_BIT(0U);
    SYSCFG->lock = SYSCFG_UNLOCK_KEY;
    OTP->ldo     = (ldo_time > OTP_POWERON_TIME) ? ldo_time : OTP_POWERON_TIME;
}

void otp_power_off(void)
{
    SYSCFG->lock = SYSCFG_UNLOCK_KEY;
    RCC->syscfg_config &= ~MH_BIT(0U);
}

void otp_timing_set(uint16_t t10ns)
{
    OTP->t10ns |= (uint32_t)t10ns;
}

void otp_byte_write(uint8_t addr, uint8_t data)
{
    MH_ASSERT(OTP_ADDR_VALID(addr));

    OTP->wr   = ((uint32_t)addr << 8U) | (uint32_t)data;
    OTP->ctrl = MH_BIT(0U);
    while ((OTP->ctrl & MH_BIT(2U)) != 0UL) {
    }
}
