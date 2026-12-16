/**
 * @file    mh22xx_iwdg.h
 * @brief   Independent Watchdog (IWDG) driver interface for MH22xx series MCUs.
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

#ifndef MH22XX_IWDG_H
#define MH22XX_IWDG_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* IWDG status flags (in IWDG->sr) */
#define IWDG_FLAG_PVU MH_BIT(0U)
#define IWDG_FLAG_RVU MH_BIT(1U)
typedef uint32_t iwdg_flag_mask_t;

/**
 * @brief IWDG LSI clock prescaler divider.
 */
typedef enum {
    IWDG_PRESCALER_4   = 0U,
    IWDG_PRESCALER_8   = 1U,
    IWDG_PRESCALER_16  = 2U,
    IWDG_PRESCALER_32  = 3U,
    IWDG_PRESCALER_64  = 4U,
    IWDG_PRESCALER_128 = 5U,
    IWDG_PRESCALER_256 = 6U
} iwdg_prescaler_t;

#define IWDG_FLAG_VALID(x)                                                              \
    (((x) != 0UL) && (((x) & ~(IWDG_FLAG_PVU | IWDG_FLAG_RVU)) == 0UL))

#define IWDG_PRESCALER_VALID(x) ((uint32_t)(x) <= (uint32_t)IWDG_PRESCALER_256)

#define IWDG_RELOAD_VALID(x)    ((x) <= 0x0FFFU)

/** @brief  Unlock write access to IWDG->pr and IWDG->rlr (key 0x5555). */
void iwdg_write_access_enable(void);

/** @brief  Lock write access to IWDG->pr and IWDG->rlr. */
void iwdg_write_access_disable(void);

/**
 * @brief  Set the IWDG clock prescaler divider.
 * @param  prescaler  Prescaler selection (IWDG_PRESCALER_4..IWDG_PRESCALER_256).
 */
void iwdg_prescaler_set(iwdg_prescaler_t prescaler);

/**
 * @brief  Set the 12-bit IWDG reload counter value (0..4095).
 * @param  reload  12-bit reload value.
 */
void iwdg_reload_set(uint16_t reload);

/** @brief  Reload the IWDG down-counter from RLR (key 0xAAAA). */
void iwdg_reload_counter(void);

/** @brief  Start the IWDG countdown timer (key 0xCCCC). */
void iwdg_enable(void);

/**
 * @brief  Check whether the specified IWDG register update flag is set.
 * @param  flag  IWDG_FLAG_PVU or IWDG_FLAG_RVU.
 * @return true if update is ongoing, false otherwise.
 */
bool iwdg_flag_get(iwdg_flag_mask_t flag);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_IWDG_H */
