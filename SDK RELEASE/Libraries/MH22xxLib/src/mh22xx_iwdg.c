/**
 * @file    mh22xx_iwdg.c
 * @brief   Independent Watchdog (IWDG) driver implementation for MH22xx series MCUs.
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

#include "mh22xx_iwdg.h"

#define IWDG_KEY_WRITE_ENABLE  (0x5555UL)
#define IWDG_KEY_WRITE_DISABLE (0x0000UL)
#define IWDG_KEY_RELOAD        (0xAAAAUL)
#define IWDG_KEY_ENABLE        (0xCCCCUL)
#define IWDG_RLR_MASK          (0x0FFFU)

void iwdg_write_access_enable(void)
{
    IWDG->kr = IWDG_KEY_WRITE_ENABLE;
}

void iwdg_write_access_disable(void)
{
    IWDG->kr = IWDG_KEY_WRITE_DISABLE;
}

void iwdg_prescaler_set(iwdg_prescaler_t prescaler)
{
    MH_ASSERT(IWDG_PRESCALER_VALID(prescaler));
    IWDG->pr = (uint32_t)prescaler;
}

void iwdg_reload_set(uint16_t reload)
{
    MH_ASSERT(IWDG_RELOAD_VALID(reload));
    IWDG->rlr = (uint32_t)(reload & IWDG_RLR_MASK);
}

void iwdg_reload_counter(void)
{
    IWDG->kr = IWDG_KEY_RELOAD;
}

void iwdg_enable(void)
{
    IWDG->kr = IWDG_KEY_ENABLE;
}

bool iwdg_flag_get(iwdg_flag_mask_t flag)
{
    MH_ASSERT(IWDG_FLAG_VALID(flag));
    return (IWDG->sr & flag) != 0UL;
}
