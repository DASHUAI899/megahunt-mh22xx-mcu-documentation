/**
 * @file    mh22xx_wwdg.h
 * @brief   Window Watchdog (WWDG) driver interface for MH22xx series MCUs.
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

#ifndef MH22XX_WWDG_H
#define MH22XX_WWDG_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/**
 * @brief WWDG time-base prescaler from PCLK1 / 4096.
 */
typedef enum {
    WWDG_PRESCALER_1 = 0x0000UL,
    WWDG_PRESCALER_2 = 0x0080UL,
    WWDG_PRESCALER_4 = 0x0100UL,
    WWDG_PRESCALER_8 = 0x0180UL
} wwdg_prescaler_t;

#define WWDG_PRESCALER_VALID(x)                                                         \
    (((x) == WWDG_PRESCALER_1) || ((x) == WWDG_PRESCALER_2) ||                          \
     ((x) == WWDG_PRESCALER_4) || ((x) == WWDG_PRESCALER_8))

#define WWDG_WINDOW_VALID(x)  (((x) >= 0x40U) && ((x) <= 0x7FU))
#define WWDG_COUNTER_VALID(x) (((x) >= 0x40U) && ((x) <= 0x7FU))

/** @brief  Reset the WWDG peripheral registers to their default values. */
void wwdg_deinit(void);

/**
 * @brief  Configure the WWDG time-base prescaler (CFR.WDGTB).
 * @param  prescaler  WWDG_PRESCALER_1..WWDG_PRESCALER_8.
 */
void wwdg_prescaler_set(wwdg_prescaler_t prescaler);

/**
 * @brief  Set the 7-bit upper window threshold value (0x40..0x7F).
 * @param  window  7-bit window value.
 */
void wwdg_window_set(uint8_t window);

/** @brief  Enable the Early Wakeup Interrupt (CFR.EWI). */
void wwdg_it_enable(void);

/**
 * @brief  Refresh the 7-bit WWDG down-counter (0x40..0x7F).
 * @param  counter  7-bit counter value.
 */
void wwdg_counter_set(uint8_t counter);

/**
 * @brief  Enable the WWDG with the specified initial 7-bit counter value (0x40..0x7F).
 * @param  counter  Initial 7-bit counter value.
 */
void wwdg_enable(uint8_t counter);

/**
 * @brief  Check whether the Early Wakeup Interrupt flag (SR.EWIF) is set.
 * @return true if set, false otherwise.
 */
bool wwdg_flag_get(void);

/** @brief  Clear the Early Wakeup Interrupt flag (SR.EWIF). */
void wwdg_flag_clear(void);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_WWDG_H */
