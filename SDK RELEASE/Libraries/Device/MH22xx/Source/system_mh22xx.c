/**
 * @file    system_mh22xx.c
 * @brief   CMSIS Cortex-M3 system initialization implementation for MH22xx series MCUs.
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

#include "mh22xx.h"

#ifndef VECT_TAB_OFFSET
#define VECT_TAB_OFFSET (0x00UL) /*!< Must be a multiple of 0x200 */
#endif

static const uint8_t s_ahb_presc_shift[16] = {
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
    1U, 2U, 3U, 4U, 6U, 7U, 8U, 9U
};

uint32_t SystemCoreClock = HSI_VALUE;

void SystemInit(void)
{
    /* Enable HSI */
    RCC->cr |= RCC_CR_HSION_MASK;

    /* Reset SW, HPRE, PPRE1, PPRE2, ADCPRE and MCO bits */
    RCC->cfgr &= 0xF8FF0000UL;

    /* Reset HSEON, CSSON and PLLON bits */
    RCC->cr &= ~(RCC_CR_HSEON_MASK | RCC_CR_CSSON_MASK | RCC_CR_PLLON_MASK);

    /* Reset HSEBYP bit */
    RCC->cr &= ~RCC_CR_HSEBYP_MASK;

    /* Reset PLLSRC, PLLXTPRE, PLLMUL and USBPRE bits */
    RCC->cfgr &= 0xFF80FFFFUL;

    /* Disable all clock interrupts and clear pending bits */
    RCC->cir = 0x009F0000UL;

#ifdef VECT_TAB_SRAM
    SCB->VTOR = SRAM_BASE | VECT_TAB_OFFSET;
#else
    SCB->VTOR = FLASH_BASE | VECT_TAB_OFFSET;
#endif
}

void SystemCoreClockUpdate(void)
{
    uint32_t cfgr = RCC->cfgr;
    uint32_t sws  = (cfgr & RCC_CFGR_SWS_MASK) >> RCC_CFGR_SWS_POS;
    uint32_t hpre_idx;

    switch (sws) {
    case 0U: /* HSI */
        SystemCoreClock = HSI_VALUE;
        break;
    case 1U: /* HSE */
        SystemCoreClock = HSE_VALUE;
        break;
    case 2U: /* PLL */
    {
        uint32_t pllmul = (cfgr & RCC_CFGR_PLLMUL_MASK) >> RCC_CFGR_PLLMUL_POS;

        if ((cfgr & RCC_CFGR_PLLMUL_EXT_MASK) != 0UL) {
            pllmul = (0x10UL | pllmul) + 1UL;
        } else {
            pllmul = pllmul + 2UL;
        }

        if ((cfgr & RCC_CFGR_PLLSRC_MASK) != 0UL) {
            if ((cfgr & RCC_CFGR_PLLXTPRE_MASK) != 0UL) {
                SystemCoreClock = (HSE_VALUE >> 1U) * pllmul;
            } else {
                SystemCoreClock = HSE_VALUE * pllmul;
            }
        } else if ((cfgr & RCC_CFGR_PLLSRC_HSI_NODIV_MASK) != 0UL) {
            SystemCoreClock = HSI_VALUE * pllmul;
        } else {
            SystemCoreClock = (HSI_VALUE >> 1U) * pllmul;
        }
        break;
    }
    default:
        SystemCoreClock = HSI_VALUE;
        break;
    }

    hpre_idx = (cfgr & RCC_CFGR_HPRE_MASK) >> RCC_CFGR_HPRE_POS;
    SystemCoreClock >>= s_ahb_presc_shift[hpre_idx];
}
