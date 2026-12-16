/**
 * @file    mh22xx_pwr.c
 * @brief   PWR peripheral driver implementation for MH22xx series MCUs.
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

#include "mh22xx_pwr.h"
#include "mh22xx_rcc.h"

#define PWR_CR_CLR_FLAG_SHIFT   (2U)
#define PWR_FLAG_CLEARABLE_MASK (PWR_FLAG_WU | PWR_FLAG_SB)

void pwr_deinit(void)
{
    rcc_apb1_reset_enable(RCC_APB1_PWR);
    rcc_apb1_reset_disable(RCC_APB1_PWR);
}

void pwr_backup_access_enable(void)
{
    PWR->cr |= PWR_CR_DBP_MASK;
}

void pwr_backup_access_disable(void)
{
    PWR->cr &= ~PWR_CR_DBP_MASK;
}

void pwr_pvd_level_set(pwr_pvd_level_t level)
{
    MH_ASSERT(PWR_PVD_LEVEL_VALID(level));
    MH_REG_MOD(PWR->cr, PWR_CR_PLS_MASK, MH_FIELD_PREP(PWR_CR_PLS_MASK, PWR_CR_PLS_POS, level));
}

void pwr_pvd_enable(void)
{
    PWR->cr |= PWR_CR_PVDE_MASK;
}

void pwr_pvd_disable(void)
{
    PWR->cr &= ~PWR_CR_PVDE_MASK;
}

void pwr_wakeup_pin_enable(pwr_wakeup_pin_mask_t pin)
{
    MH_ASSERT(PWR_WAKEUP_PIN_VALID(pin));
    if ((pin == PWR_WAKEUP_PIN_1) || (pin == PWR_WAKEUP_PIN_2)) {
        PWR->csr |= pin;
    } else {
        PWR->csr2 |= pin;
    }
}

void pwr_wakeup_pin_disable(pwr_wakeup_pin_mask_t pin)
{
    MH_ASSERT(PWR_WAKEUP_PIN_VALID(pin));
    if ((pin == PWR_WAKEUP_PIN_1) || (pin == PWR_WAKEUP_PIN_2)) {
        PWR->csr &= ~pin;
    } else {
        PWR->csr2 &= ~pin;
    }
}

void pwr_stop_mode_enter(pwr_regulator_t regulator, pwr_stop_entry_t entry)
{
    MH_ASSERT(PWR_REGULATOR_VALID(regulator));
    MH_ASSERT(PWR_STOP_ENTRY_VALID(entry));
    MH_REG_MOD(PWR->cr, PWR_CR_PDDS_MASK | PWR_CR_LPDS_MASK,
               (regulator == PWR_REGULATOR_LOWPOWER) ? PWR_CR_LPDS_MASK : 0UL);
    SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;

    if (entry == PWR_STOP_ENTRY_WFI) {
        __WFI();
    } else {
        __WFE();
    }

    SCB->SCR &= ~SCB_SCR_SLEEPDEEP_Msk;
}

void pwr_standby_mode_enter(void)
{
    PWR->cr  |= (PWR_CR_CWUF_MASK | PWR_CR_PDDS_MASK);
    SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;
    __WFI();
}

bool pwr_flag_get(pwr_flag_mask_t flag)
{
    MH_ASSERT(PWR_FLAG_VALID(flag));
    return (PWR->csr & flag) != 0UL;
}

void pwr_flag_clear(pwr_flag_mask_t flags)
{
    MH_ASSERT(PWR_FLAG_VALID(flags));
    PWR->cr |= ((flags & PWR_FLAG_CLEARABLE_MASK) << PWR_CR_CLR_FLAG_SHIFT);
}
