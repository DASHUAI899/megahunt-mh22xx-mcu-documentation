/**
 * @file    mh22xx_nvic.h
 * @brief   NVIC and SysTick helper driver interface for MH22xx series MCUs.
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

#ifndef MH22XX_NVIC_H
#define MH22XX_NVIC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/**
 * @brief NVIC priority grouping modes (PRIGROUP values for Cortex-M3).
 */
typedef enum {
    NVIC_PRIO_GROUP_0 = 7U, /*!< 0 bits preemption, 4 bits subpriority */
    NVIC_PRIO_GROUP_1 = 6U, /*!< 1 bit  preemption, 3 bits subpriority */
    NVIC_PRIO_GROUP_2 = 5U, /*!< 2 bits preemption, 2 bits subpriority */
    NVIC_PRIO_GROUP_3 = 4U, /*!< 3 bits preemption, 1 bit  subpriority */
    NVIC_PRIO_GROUP_4 = 3U  /*!< 4 bits preemption, 0 bits subpriority */
} nvic_prio_group_t;

/**
 * @brief SysTick clock source selection.
 */
typedef enum {
    SYSTICK_CLK_HCLK_DIV8 = 0U, /*!< AHB clock divided by 8 */
    SYSTICK_CLK_HCLK      = 1U  /*!< Processor AHB clock */
} systick_clk_src_t;

/**
 * @brief Low-power sleep control bits in SCB->SCR.
 */
typedef enum {
    NVIC_LP_SEVONPEND   = 0x10U,
    NVIC_LP_SLEEPDEEP   = 0x04U,
    NVIC_LP_SLEEPONEXIT = 0x02U
} nvic_lp_mode_t;

#define NVIC_PRIO_GROUP_VALID(x)                                                        \
    (((x) == NVIC_PRIO_GROUP_0) || ((x) == NVIC_PRIO_GROUP_1) ||                        \
     ((x) == NVIC_PRIO_GROUP_2) || ((x) == NVIC_PRIO_GROUP_3) ||                        \
     ((x) == NVIC_PRIO_GROUP_4))

#define SYSTICK_CLK_SRC_VALID(x)                                                        \
    (((x) == SYSTICK_CLK_HCLK_DIV8) || ((x) == SYSTICK_CLK_HCLK))

#define NVIC_LP_MODE_VALID(x)                                                           \
    (((x) == NVIC_LP_SEVONPEND) || ((x) == NVIC_LP_SLEEPDEEP) ||                        \
     ((x) == NVIC_LP_SLEEPONEXIT))

#define NVIC_VTOR_BASE_VALID(x)   (((x) == FLASH_BASE) || ((x) == SRAM_BASE))
#define NVIC_VTOR_OFFSET_VALID(x) ((x) <= 0x1FFFFF80UL)

/**
 * @brief  Set the NVIC priority grouping.
 * @param  group  Priority grouping mode.
 */
void nvic_priority_group_set(nvic_prio_group_t group);

/**
 * @brief  Configure priority and enable the specified peripheral interrupt.
 * @param  irqn          Peripheral interrupt number.
 * @param  preempt_prio  Preemption priority level.
 * @param  sub_prio      Subpriority level.
 */
void nvic_irq_enable(IRQn_Type irqn, uint8_t preempt_prio, uint8_t sub_prio);

/**
 * @brief  Disable the specified peripheral interrupt.
 * @param  irqn  Peripheral interrupt number.
 */
void nvic_irq_disable(IRQn_Type irqn);

/**
 * @brief  Relocate the vector table base address.
 * @param  base    Base address (FLASH_BASE or SRAM_BASE).
 * @param  offset  Byte offset from base (must be aligned).
 */
void nvic_vector_table_set(uint32_t base, uint32_t offset);

/**
 * @brief  Enable a Cortex-M3 low-power option in SCB->SCR.
 * @param  mode  Low-power mode bit.
 */
void nvic_low_power_enable(nvic_lp_mode_t mode);

/**
 * @brief  Disable a Cortex-M3 low-power option in SCB->SCR.
 * @param  mode  Low-power mode bit.
 */
void nvic_low_power_disable(nvic_lp_mode_t mode);

/**
 * @brief  Configure the SysTick timer clock source.
 * @param  source  Clock source selection.
 */
void systick_clock_source_set(systick_clk_src_t source);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_NVIC_H */
