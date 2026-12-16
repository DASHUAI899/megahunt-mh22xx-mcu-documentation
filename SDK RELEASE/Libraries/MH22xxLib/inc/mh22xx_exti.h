/**
 * @file    mh22xx_exti.h
 * @brief   EXTI peripheral driver interface for MH22xx series MCUs.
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

#ifndef MH22XX_EXTI_H
#define MH22XX_EXTI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* EXTI line bitmasks (combinable with bitwise OR) */
#define EXTI_LINE_0  MH_BIT(0U)
#define EXTI_LINE_1  MH_BIT(1U)
#define EXTI_LINE_2  MH_BIT(2U)
#define EXTI_LINE_3  MH_BIT(3U)
#define EXTI_LINE_4  MH_BIT(4U)
#define EXTI_LINE_5  MH_BIT(5U)
#define EXTI_LINE_6  MH_BIT(6U)
#define EXTI_LINE_7  MH_BIT(7U)
#define EXTI_LINE_8  MH_BIT(8U)
#define EXTI_LINE_9  MH_BIT(9U)
#define EXTI_LINE_10 MH_BIT(10U)
#define EXTI_LINE_11 MH_BIT(11U)
#define EXTI_LINE_12 MH_BIT(12U)
#define EXTI_LINE_13 MH_BIT(13U)
#define EXTI_LINE_14 MH_BIT(14U)
#define EXTI_LINE_15 MH_BIT(15U)
#define EXTI_LINE_16 MH_BIT(16U) /*!< PVD output */
#define EXTI_LINE_17 MH_BIT(17U) /*!< RTC alarm event */
#define EXTI_LINE_18 MH_BIT(18U) /*!< USB wakeup event */
#define EXTI_LINE_19 MH_BIT(19U) /*!< Ethernet/extended wakeup event */
typedef uint32_t exti_line_mask_t;

/**
 * @brief EXTI signal mode (interrupt or event).
 */
typedef enum {
    EXTI_MODE_INTERRUPT = 0U,
    EXTI_MODE_EVENT     = 1U
} exti_mode_t;

/**
 * @brief EXTI trigger edge selection.
 */
typedef enum {
    EXTI_TRIGGER_RISING         = 0U,
    EXTI_TRIGGER_FALLING        = 1U,
    EXTI_TRIGGER_RISING_FALLING = 2U
} exti_trigger_t;

#define EXTI_LINE_VALID(x) (((x) != 0UL) && (((x) & ~0x000FFFFFUL) == 0UL))

#define EXTI_MODE_VALID(x)                                                              \
    (((x) == EXTI_MODE_INTERRUPT) || ((x) == EXTI_MODE_EVENT))

#define EXTI_TRIGGER_VALID(x)                                                           \
    (((x) == EXTI_TRIGGER_RISING) || ((x) == EXTI_TRIGGER_FALLING) ||                   \
     ((x) == EXTI_TRIGGER_RISING_FALLING))

/**
 * @brief EXTI line initialization configuration structure.
 */
typedef struct {
    exti_line_mask_t lines;   /*!< Bitwise OR of EXTI_LINE_0..EXTI_LINE_19 */
    exti_mode_t      mode;    /*!< Interrupt or event mode */
    exti_trigger_t   trigger; /*!< Trigger edge selection */
    bool             enable;  /*!< Enable or disable the selected lines */
} exti_cfg_t;

/** @brief  Reset EXTI registers to their default values and clear pending flags. */
void exti_deinit(void);

/**
 * @brief  Fill an exti_cfg_t structure with default configuration values.
 * @param  cfg  Pointer to the EXTI configuration structure.
 */
void exti_cfg_default(exti_cfg_t *cfg);

/**
 * @brief  Configure one or more EXTI lines according to cfg.
 * @param  cfg  Pointer to an initialized exti_cfg_t structure.
 */
void exti_init(const exti_cfg_t *cfg);

/**
 * @brief  Trigger software interrupt/event on one or more EXTI lines.
 * @param  lines  Bitwise OR of EXTI_LINE_* masks.
 */
void exti_sw_trigger(exti_line_mask_t lines);

/**
 * @brief  Check whether the pending flag for the specified EXTI line is set.
 * @param  line  EXTI_LINE_* mask.
 * @return true if pending, false otherwise.
 */
bool exti_flag_get(exti_line_mask_t line);

/**
 * @brief  Clear pending flags for one or more EXTI lines.
 * @param  lines  Bitwise OR of EXTI_LINE_* masks to clear.
 */
void exti_flag_clear(exti_line_mask_t lines);

/**
 * @brief  Check whether the specified EXTI line interrupt is enabled and pending.
 * @param  line  EXTI_LINE_* mask.
 * @return true if enabled in IMR and pending in PR.
 */
bool exti_it_flag_get(exti_line_mask_t line);

/**
 * @brief  Clear interrupt pending flags for one or more EXTI lines.
 * @param  lines  Bitwise OR of EXTI_LINE_* masks to clear.
 */
void exti_it_flag_clear(exti_line_mask_t lines);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_EXTI_H */
