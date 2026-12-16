/**
 * @file    mh22xx_dbgmcu.c
 * @brief   DBGMCU peripheral driver implementation for MH22xx series MCUs.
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

#include "mh22xx_dbgmcu.h"

#define DBGMCU_IDCODE_DEV_ID_MASK (0x0FFFUL)
#define DBGMCU_IDCODE_REV_ID_POS  (16U)

uint32_t dbgmcu_rev_id_get(void)
{
    return (DBGMCU->idcode >> DBGMCU_IDCODE_REV_ID_POS);
}

uint32_t dbgmcu_dev_id_get(void)
{
    return (DBGMCU->idcode & DBGMCU_IDCODE_DEV_ID_MASK);
}

void dbgmcu_enable(dbgmcu_ctrl_mask_t mask)
{
    MH_ASSERT(DBGMCU_CTRL_VALID(mask));
    if (DBGMCU_CTRL_VALID(mask)) {
        DBGMCU->cr |= mask;
    }
}

void dbgmcu_disable(dbgmcu_ctrl_mask_t mask)
{
    MH_ASSERT(DBGMCU_CTRL_VALID(mask));
    if (DBGMCU_CTRL_VALID(mask)) {
        DBGMCU->cr &= ~mask;
    }
}
