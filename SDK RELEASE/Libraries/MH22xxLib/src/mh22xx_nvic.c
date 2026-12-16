/**
 * @file    mh22xx_nvic.c
 * @brief   NVIC and SysTick helper driver implementation for MH22xx series MCUs.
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

#include "mh22xx_nvic.h"

void nvic_priority_group_set(nvic_prio_group_t group)
{
    MH_ASSERT(NVIC_PRIO_GROUP_VALID(group));
    NVIC_SetPriorityGrouping((uint32_t)group);
}

void nvic_irq_enable(IRQn_Type irqn, uint8_t preempt_prio, uint8_t sub_prio)
{
    uint32_t group   = NVIC_GetPriorityGrouping();
    uint32_t encoded = NVIC_EncodePriority(group, (uint32_t)preempt_prio, (uint32_t)sub_prio);

    NVIC_SetPriority(irqn, encoded);
    NVIC_EnableIRQ(irqn);
}

void nvic_irq_disable(IRQn_Type irqn)
{
    NVIC_DisableIRQ(irqn);
}

void nvic_vector_table_set(uint32_t base, uint32_t offset)
{
    MH_ASSERT(NVIC_VTOR_BASE_VALID(base));
    MH_ASSERT(NVIC_VTOR_OFFSET_VALID(offset));
    SCB->VTOR = base | (offset & 0x1FFFFF80UL);
}

void nvic_low_power_enable(nvic_lp_mode_t mode)
{
    MH_ASSERT(NVIC_LP_MODE_VALID(mode));
    SCB->SCR |= (uint32_t)mode;
}

void nvic_low_power_disable(nvic_lp_mode_t mode)
{
    MH_ASSERT(NVIC_LP_MODE_VALID(mode));
    SCB->SCR &= ~(uint32_t)mode;
}

void systick_clock_source_set(systick_clk_src_t source)
{
    MH_ASSERT(SYSTICK_CLK_SRC_VALID(source));
    if (source == SYSTICK_CLK_HCLK) {
        SysTick->CTRL |= SysTick_CTRL_CLKSOURCE_Msk;
    } else {
        SysTick->CTRL &= ~SysTick_CTRL_CLKSOURCE_Msk;
    }
}
