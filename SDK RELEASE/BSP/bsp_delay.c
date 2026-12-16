/**
 * @file    bsp_delay.c
 * @brief   SysTick-based blocking delay helper implementation.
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

#include "bsp_delay.h"

#define SYSTICK_MAX_LOAD (0x00FFFFFFUL)

static uint32_t s_ticks_per_us = 1UL;
static uint32_t s_ticks_per_ms = 1000UL;

static void delay_ticks(uint32_t ticks)
{
    uint32_t ctrl;

    while (ticks > 0UL) {
        uint32_t step = (ticks > (SYSTICK_MAX_LOAD + 1UL)) ? (SYSTICK_MAX_LOAD + 1UL) : ticks;
        SysTick->LOAD = step - 1UL;
        SysTick->VAL  = 0UL;
        SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
        do {
            ctrl = SysTick->CTRL;
        } while (((ctrl & SysTick_CTRL_ENABLE_Msk) != 0UL) &&
                 ((ctrl & SysTick_CTRL_COUNTFLAG_Msk) == 0UL));
        SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
        SysTick->VAL = 0UL;
        ticks -= step;
    }
}

void delay_init(void)
{
    rcc_clocks_t clocks;

    rcc_clocks_get(&clocks);
    systick_clock_source_set(SYSTICK_CLK_HCLK_DIV8);
    s_ticks_per_us = clocks.hclk / 8000000UL;
    if (s_ticks_per_us == 0UL) {
        s_ticks_per_us = 1UL;
    }
    s_ticks_per_ms = clocks.hclk / 8000UL;
    if (s_ticks_per_ms == 0UL) {
        s_ticks_per_ms = 1UL;
    }
}

void delay_us(uint32_t us)
{
    while (us > 0UL) {
        uint32_t step = (us > 500000UL) ? 500000UL : us;
        delay_ticks(step * s_ticks_per_us);
        us -= step;
    }
}

void delay_ms(uint16_t ms)
{
    while (ms > 0U) {
        uint32_t step = (ms > 500U) ? 500U : ms;
        delay_ticks(step * s_ticks_per_ms);
        ms -= (uint16_t)step;
    }
}

void delay_s(uint16_t s)
{
    while (s > 0U) {
        delay_ms(1000U);
        s--;
    }
}
